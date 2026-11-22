// Parses the C headers the manifest names into a data type archive, and gives the program's
// functions their prototypes. Each [lib.NAME] table of manifest.toml with a `types` key is one unit:
//   types          headers to parse
//   types_include  folders for this parse only, searched before the library's `include`
//   types_prefix   a header put in front of the unit (mwccarm -prefix), path from the project root
//   types_defines  -D flags for this unit
// `import` fragments are not read. Runs only when Sync DSD has loaded a config.yaml in this project.
// mwccarm.exe does the preprocessing: directly on Windows, through tools/wibo everywhere else.
//@author Claude
//@category dsd
//@menupath Analysis.Parse ATC Headers

import ghidra.app.cmd.function.ApplyFunctionSignatureCmd;
import ghidra.app.script.GhidraScript;
import ghidra.app.script.GhidraState;
import ghidra.app.util.cparser.C.CParserUtils;
import ghidra.app.util.cparser.C.CParserUtils.CParseResults;
import ghidra.framework.model.Project;
import ghidra.framework.model.ProjectData;
import ghidra.framework.model.ProjectLocator;
import ghidra.program.model.data.DataType;
import ghidra.program.model.data.DataTypeConflictHandler;
import ghidra.program.model.data.DataTypeManager;
import ghidra.program.model.data.FileDataTypeManager;
import ghidra.program.model.data.FunctionDefinition;
import ghidra.program.model.listing.Function;
import ghidra.program.model.symbol.SourceType;

import java.io.File;
import java.io.FileInputStream;
import java.io.InputStream;
import java.nio.file.Files;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.Iterator;
import java.util.LinkedHashMap;
import java.util.List;
import java.util.Map;
import java.util.Properties;
import java.util.regex.Matcher;
import java.util.regex.Pattern;

public class ParseAtcHeaders extends GhidraScript {

    private static final String CONFIG_KEY = "DsdConfigChooserLastConfig";
    private static final String LANGUAGE = "ARM:LE:32:v5t";
    private static final String COMPILER = "default";
    private static final String ARCHIVE = "atc-headers.gdt";
    private static final boolean WINDOWS = System.getProperty("os.name").toLowerCase().startsWith("windows");
    // Printed first, so a console log shows which copy of the script ran. Change it with the script.
    private static final String VERSION = "2026-11-22 (replaces stale types)";

    @Override
    protected void run() throws Exception {
        println("Parse ATC Headers, script version " + VERSION);
        println("  script file: " + getSourceFile());
        println("  system: " + System.getProperty("os.name") + " " + System.getProperty("os.arch")
            + ", java " + System.getProperty("java.version") + ", runs mwccarm "
            + (WINDOWS ? "directly" : "through tools/wibo"));
        println("  program: " + (currentProgram == null ? "none open" : currentProgram.getName() + ", "
            + currentProgram.getLanguageID() + ", " + currentProgram.getCompilerSpec().getCompilerSpecID()));
        println("  Ghidra project folder: " + loadedProjectDir());
        println("  SyncDsd.properties there: " + new File(loadedProjectDir(), "SyncDsd.properties").isFile());
        File config = loadedDsdConfig();
        println("  dsd config Sync DSD loaded: " + config);
        if (config == null || !config.getName().equals("config.yaml") || !config.isFile()) {
            printerr("Not active: Sync DSD has not loaded a config.yaml in this project.");
            return;
        }

        File manifest = findManifest(config.getParentFile());
        if (manifest == null) {
            printerr("No manifest.toml above " + config.getPath());
            return;
        }
        File root = manifest.getParentFile();
        println("  manifest: " + manifest);

        String toml = Files.readString(manifest.toPath());
        Map<String, Map<String, List<String>>> libs = libTables(toml);
        println("Libraries in the manifest: " + libs.size());
        for (String lib : libs.keySet()) {
            Map<String, List<String>> table = libs.get(lib);
            String state = !table.containsKey("types") ? "skipped, no `types` key"
                : List.of("false").equals(table.get("enable")) ? "skipped, enable = false"
                : table.get("types").size() + " header(s) to parse";
            println("  [lib." + lib + "] " + state);
        }

        if (currentProgram == null) {
            printerr("Open a program first, so the parser has a data type manager.");
            return;
        }

        // Ghidra's parser drops parts of NitroSDK's headers, so mwccarm (the project's own compiler,
        // from tools/bootstrap/get_mwcc_wibo.py) expands each library's headers first.
        File mwcc = new File(root, "tools/mwccarm/" + profileCompiler(toml) + "/mwccarm.exe");
        if (!mwcc.isFile()) {
            printerr("No compiler at " + mwcc.getPath() + ". Run tools/bootstrap/get_mwcc_wibo.py first.");
            return;
        }
        println("Compiler: " + mwcc.getPath() + " (" + mwcc.length() + " bytes)");
        // mwccarm is a Windows program: off Windows, wibo runs it.
        List<String> launcher = new ArrayList<>();
        if (!WINDOWS) {
            File wibo = new File(root, "tools/wibo");
            if (!wibo.isFile()) {
                printerr("No wibo at " + wibo.getPath() + ". Run tools/bootstrap/get_mwcc_wibo.py first.");
                return;
            }
            if (!wibo.canExecute()) {
                printerr(wibo.getPath() + " is not executable. Run: chmod +x " + wibo.getPath());
                return;
            }
            println("wibo: " + wibo.getPath() + " (" + wibo.length() + " bytes, executable)");
            launcher.add(toolPath(root, wibo));
        }
        launcher.add(toolPath(root, mwcc));

        List<String> headers = new ArrayList<>();
        for (String lib : libs.keySet()) {
            Map<String, List<String>> table = libs.get(lib);
            if (!table.containsKey("types") || List.of("false").equals(table.get("enable"))) {
                continue;
            }
            File preprocessed = preprocess(launcher, root, lib, libs);
            if (preprocessed != null) {
                headers.add(preprocessed.getPath());
            }
        }
        if (headers.isEmpty()) {
            printerr("Nothing to parse: no [lib.*] table of " + manifest.getPath() + " gave a `types` unit."
                + " If no library above has a `types` key, the manifest is older than this script: update the checkout.");
            return;
        }
        println("Units to parse: " + headers.size() + " " + headers);

        File archiveFile = new File(loadedProjectDir(), ARCHIVE);
        Files.deleteIfExists(archiveFile.toPath());  // left over from a failed run
        FileDataTypeManager archive = FileDataTypeManager.createFileArchive(archiveFile);
        try {
            CParseResults results = CParserUtils.parseHeaderFiles(
                new DataTypeManager[] { currentProgram.getDataTypeManager() },
                headers.toArray(new String[0]),
                new String[0],  // include folders and defines: mwccarm has used them already
                new String[0],
                archive,
                LANGUAGE,
                COMPILER,
                monitor);
            println(results.cParseMessages());
            println(results.cppParseMessages());
            if (!results.successful()) {
                printerr("Parse failed. Nothing was saved.");
                return;
            }
            archive.save();
            println("Saved " + archiveFile.getPath() + " (" + archiveFile.length() + " bytes)");
            logArchive(archive);
            int before = currentProgram.getDataTypeManager().getDataTypeCount(true);
            replaceStaleTypes(archive);
            println("Applied " + applySignatures(archive) + " function signatures");
            int after = currentProgram.getDataTypeManager().getDataTypeCount(true);
            println("Data types in the program: " + before + " before, " + after + " after");
            println("Where the types are: a signature brings the types it uses into the program, under"
                + " Data Type Manager > " + currentProgram.getName() + ". The rest stay in the archive file:"
                + " Data Type Manager > Open File Archive > " + archiveFile.getPath());
        } finally {
            archive.close();
        }
    }

    // Expands one library's `types` headers with mwccarm into atc-<lib>.i in the Ghidra project
    // folder. Null if the library could not be preprocessed; the reason is printed.
    private File preprocess(List<String> launcher, File root, String lib,
            Map<String, Map<String, List<String>>> libs) throws Exception {
        Map<String, List<String>> table = libs.get(lib);

        // This library's folders first, so its own copy of a header wins; then every other library's
        // `include`, e.g. the MSL folders of [lib.MW] that NitroSDK's headers need.
        List<String> paths = new ArrayList<>(table.getOrDefault("types_include", List.of()));
        paths.addAll(table.getOrDefault("include", List.of()));
        for (String other : libs.keySet()) {
            if (!other.equals(lib) && !List.of("false").equals(libs.get(other).get("enable"))) {
                paths.addAll(libs.get(other).getOrDefault("include", List.of()));
            }
        }

        File unit = new File(loadedProjectDir(), "atc-" + lib + ".c");
        List<String> lines = new ArrayList<>();
        for (String header : table.get("types")) {
            lines.add("#include <" + header + ">");
        }
        Files.write(unit.toPath(), lines);
        // Where each header is first found, in the order mwccarm searches.
        for (String header : table.get("types")) {
            String found = "NOT FOUND in the include folders";
            for (String path : paths) {
                if (new File(new File(root, path), header).isFile()) {
                    found = path;
                    break;
                }
            }
            println("[lib." + lib + "] " + header + ": " + found);
        }

        File preprocessed = new File(loadedProjectDir(), "atc-" + lib + ".i");
        // -EP preprocesses and leaves out most #line/#pragma directives.
        // -nostdinc: the C library headers come from the manifest's MSL include folders.
        List<String> command = new ArrayList<>(launcher);
        command.addAll(List.of("-EP", "-nostdinc", "-gccinc", "-proc", "arm946e", "-enc", "SJIS",
            // MSL says __typeof__(sizeof(0)) and __typeof__((char*)0-(char*)0), which Ghidra's parser cannot read
            "-D_MSL_SIZE_T_TYPE=unsigned int", "-D_MSL_PTRDIFF_T_TYPE=int"));
        command.addAll(table.getOrDefault("types_defines", List.of()));
        for (String prefix : table.getOrDefault("types_prefix", List.of())) {
            File file = new File(root, prefix);
            if (!file.isFile()) {
                printerr("[lib." + lib + "] types_prefix missing, library skipped: " + prefix);
                return null;
            }
            // mwccarm opens the prefix as #include "<what -prefix says>", and does not find a relative
            // path with folders in it. So: the bare file name, and its folder first on the include path.
            command.add("-prefix");
            command.add(file.getName());
            command.add("-I" + toolPath(root, file.getParentFile()));
        }
        for (String path : paths) {
            File dir = new File(root, path);
            if (dir.isDirectory()) {
                command.add("-I" + toolPath(root, dir));
            } else {
                printerr("[lib." + lib + "] include folder missing, skipped: " + path);
            }
        }
        command.add(toolPath(root, unit));
        command.add("-o");
        command.add(toolPath(root, preprocessed));
        println("[lib." + lib + "] " + String.join(" ", command));
        Process mwccarm = new ProcessBuilder(command).directory(root).redirectErrorStream(true).start();
        String mwccLog = new String(mwccarm.getInputStream().readAllBytes());
        int exit = mwccarm.waitFor();
        println("[lib." + lib + "] exit code " + exit + ", output file "
            + (preprocessed.isFile() ? preprocessed.length() + " bytes" : "not written"));
        // mwccarm -EP exits with 0 after an error such as a header it cannot open, and writes the
        // rest of the unit: types that parse, but are wrong. Its report has a "#   Error:" line.
        boolean errors = mwccLog.lines().anyMatch(line -> line.startsWith("#   Error:"));
        if (exit == 0 && !errors && !mwccLog.isBlank()) {
            println("[lib." + lib + "] mwccarm said:\n" + mwccLog);
        }
        if (exit != 0 || errors) {
            printerr("[lib." + lib + "] mwccarm failed, library skipped:\n" + mwccLog);
            return null;
        }
        // Ghidra's lexer fails on the directives that survive preprocessing: the #line and
        // #pragma lines mwccarm writes at the top, and any compiler pragmas.
        List<String> kept = new ArrayList<>();
        int all = 0;
        int code = 0;
        for (String line : Files.readAllLines(preprocessed.toPath())) {
            all++;
            if (!line.trim().startsWith("#")) {
                kept.add(line);
                if (!line.isBlank()) {
                    code++;
                }
            }
        }
        Files.write(preprocessed.toPath(), kept);
        println("Preprocessed " + preprocessed.getPath() + ": " + all + " lines, " + (all - kept.size())
            + " directive lines removed, " + code + " lines of declarations");
        if (code == 0) {
            printerr("[lib." + lib + "] the preprocessed file has no declarations: no types will come from it.");
        }
        return preprocessed;
    }

    // A path as the preprocessing command names it; the command runs from the project root. On
    // Windows the path as it is. Elsewhere relative to the root with forward slashes, the form
    // src/vendor/lua/Makefile gives mwccarm under wibo: an absolute path there starts with "/".
    private static String toolPath(File root, File file) {
        if (WINDOWS) {
            return file.getPath();
        }
        return root.toPath().toAbsolutePath().normalize()
            .relativize(file.toPath().toAbsolutePath().normalize()).toString();
    }

    // A type an earlier run left in the program, at the same path as an archive type but with
    // another body (the unit was preprocessed wrongly then, or its headers have changed since), is
    // replaced by the archive's. Left alone, the new signatures would use copies named
    // "<name>.conflict" next to the old types.
    private void replaceStaleTypes(DataTypeManager archive) {
        DataTypeManager program = currentProgram.getDataTypeManager();
        List<DataType> fresh = new ArrayList<>();
        archive.getAllDataTypes(fresh);
        List<String> replaced = new ArrayList<>();
        for (DataType dt : fresh) {
            DataType old = program.getDataType(dt.getCategoryPath(), dt.getName());
            if (old != null && !old.isEquivalent(dt)) {
                replaced.add(dt.getPathName() + " (" + old.getLength() + " -> " + dt.getLength() + " bytes)");
                program.resolve(dt, DataTypeConflictHandler.REPLACE_HANDLER);
            }
        }
        println("Types in the program that differed from the archive, replaced: " + replaced.size());
        replaced.stream().limit(20).forEach(name -> println("  " + name));
    }

    // Prints how many types and function prototypes each unit put in the archive.
    private void logArchive(DataTypeManager archive) {
        Map<String, int[]> counts = new LinkedHashMap<>();  // unit -> {types, prototypes}
        Iterator<DataType> all = archive.getAllDataTypes();
        while (all.hasNext()) {
            DataType dt = all.next();
            String[] parts = dt.getCategoryPath().getPath().split("/");
            int[] count = counts.computeIfAbsent(parts.length > 1 ? parts[1] : "/", k -> new int[2]);
            count[dt instanceof FunctionDefinition ? 1 : 0]++;
        }
        println("In the archive: " + archive.getDataTypeCount(true) + " data types");
        counts.forEach((unit, count) ->
            println("  " + unit + ": " + count[0] + " types, " + count[1] + " function prototypes"));
    }

    // Gives each function in the program the prototype of the archive function with the same name.
    private int applySignatures(DataTypeManager archive) throws Exception {
        Map<String, FunctionDefinition> prototypes = new HashMap<>();
        Iterator<DataType> all = archive.getAllDataTypes();
        while (all.hasNext()) {
            DataType dt = all.next();
            if (dt instanceof FunctionDefinition fd) {
                prototypes.putIfAbsent(fd.getName(), fd);
            }
        }
        int functions = 0;
        int unnamed = 0;  // still FUN_...: no symbol name, so nothing to match
        int applied = 0;
        Map<String, Integer> appliedPerUnit = new LinkedHashMap<>();
        List<String> examples = new ArrayList<>();
        List<String> failed = new ArrayList<>();
        for (Function function : currentProgram.getFunctionManager().getFunctions(true)) {
            functions++;
            if (function.getSymbol().getSource() == SourceType.DEFAULT) {
                unnamed++;
            }
            FunctionDefinition prototype = prototypes.get(function.getName());
            if (prototype == null) {
                continue;
            }
            ApplyFunctionSignatureCmd cmd = new ApplyFunctionSignatureCmd(
                function.getEntryPoint(), prototype, SourceType.USER_DEFINED);
            if (cmd.applyTo(currentProgram, monitor)) {
                applied++;
                String[] parts = prototype.getCategoryPath().getPath().split("/");
                appliedPerUnit.merge(parts.length > 1 ? parts[1] : "/", 1, Integer::sum);
                if (examples.size() < 5) {
                    examples.add(function.getEntryPoint() + " " + function.getPrototypeString(false, false));
                }
            } else {
                failed.add(function.getName() + " at " + function.getEntryPoint() + ": " + cmd.getStatusMsg());
            }
        }
        println("Functions in the program: " + functions + ", of them without a name (FUN_...): " + unnamed);
        println("Prototypes in the archive: " + prototypes.size());
        println("Functions whose name has a prototype: " + (applied + failed.size())
            + ", applied: " + applied + " " + appliedPerUnit + ", failed: " + failed.size());
        examples.forEach(example -> println("  e.g. " + example));
        failed.stream().limit(20).forEach(failure -> printerr("  failed: " + failure));
        if (applied == 0 && failed.isEmpty()) {
            printerr("No function in the program has the name of a prototype. Has Sync DSD given the"
                + " functions their names in this program?");
        }
        return applied;
    }

    // The config Sync DSD last loaded, from the project's SyncDsd.properties. Null if none.
    private File loadedDsdConfig() throws Exception {
        File properties = new File(loadedProjectDir(), "SyncDsd.properties");
        if (!properties.isFile()) {
            return null;
        }
        Properties values = new Properties();
        try (InputStream in = new FileInputStream(properties)) {
            values.load(in);
        }
        String path = values.getProperty(CONFIG_KEY);
        return path == null ? null : new File(path);
    }

    private File loadedProjectDir() {
        GhidraState state = getState();
        Project project = state.getProject();
        ProjectData projectData = project.getProjectData();
        ProjectLocator projectLocator = projectData.getProjectLocator();
        return projectLocator.getProjectDir();
    }

    private static File findManifest(File from) {
        for (File dir = from; dir != null; dir = dir.getParentFile()) {
            File manifest = new File(dir, "manifest.toml");
            if (manifest.isFile()) {
                return manifest;
            }
        }
        return null;
    }

    // Every [lib.NAME] table, in manifest order: key -> its quoted strings (an array's elements, or
    // the one string), or the bare text of an unquoted value such as `enable = false`.
    static Map<String, Map<String, List<String>>> libTables(String toml) {
        Map<String, Map<String, List<String>>> libs = new LinkedHashMap<>();
        Map<String, List<String>> table = null;
        String key = null;
        StringBuilder value = new StringBuilder();
        for (String raw : toml.split("\n")) {
            String line = stripComment(raw).trim();
            if (key == null) {
                if (line.startsWith("[")) {
                    Matcher header = Pattern.compile("^\\[lib\\.([^\\]]+)\\]$").matcher(line);
                    table = header.find() ? libs.computeIfAbsent(header.group(1), k -> new LinkedHashMap<>()) : null;
                    continue;
                }
                Matcher assignment = Pattern.compile("^([A-Za-z0-9_-]+)\\s*=\\s*(.*)$").matcher(line);
                if (table == null || !assignment.find()) {
                    continue;
                }
                key = assignment.group(1);
                value.setLength(0);
                value.append(assignment.group(2));
            } else {
                value.append(' ').append(line);
            }
            if (!value.toString().startsWith("[") || isClosed(value)) {
                List<String> strings = new ArrayList<>();
                Matcher m = Pattern.compile("\"([^\"]*)\"").matcher(value);
                while (m.find()) {
                    strings.add(m.group(1));
                }
                if (strings.isEmpty() && !value.toString().startsWith("[")) {
                    strings.add(value.toString().trim());
                }
                table.put(key, strings);
                key = null;
            }
        }
        return libs;
    }

    // The first compiler = "<dsversion>/<sp>" in the manifest, a folder under tools/mwccarm.
    static String profileCompiler(String toml) {
        for (String raw : toml.split("\n")) {
            Matcher m = Pattern.compile("^compiler\\s*=\\s*\"([^\"]+)\"").matcher(stripComment(raw).trim());
            if (m.find()) {
                return m.group(1);
            }
        }
        return "2.0/sp1p5";
    }

    private static boolean isClosed(CharSequence text) {
        int depth = 0;
        boolean seen = false;
        for (int i = 0; i < text.length(); i++) {
            char c = text.charAt(i);
            if (c == '[') {
                depth++;
                seen = true;
            } else if (c == ']') {
                depth--;
            }
        }
        return seen && depth == 0;
    }

    // Removes a TOML comment, ignoring # inside quotes.
    private static String stripComment(String line) {
        boolean quoted = false;
        for (int i = 0; i < line.length(); i++) {
            char c = line.charAt(i);
            if (c == '"') {
                quoted = !quoted;
            } else if (c == '#' && !quoted) {
                return line.substring(0, i);
            }
        }
        return line;
    }
}
