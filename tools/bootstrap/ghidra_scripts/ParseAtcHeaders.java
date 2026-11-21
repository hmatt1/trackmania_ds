// Parses the C headers from manifest.toml [source] include into a data type archive.
// Runs only when Sync DSD has loaded a config.yaml in this project.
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
    private static final String PREPROCESSED = "atc-nitro.i";
    private static final String[] ENTRY_HEADERS = { "src/vendor/NitroSDK/include/nitro.h" };

    @Override
    protected void run() throws Exception {
        println("DEBUG project dir: " + loadedProjectDir());
        println("DEBUG SyncDsd.properties: " + new File(loadedProjectDir(), "SyncDsd.properties")
            + " exists=" + new File(loadedProjectDir(), "SyncDsd.properties").isFile());
        File config = loadedDsdConfig();
        println("DEBUG config from properties: " + config);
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
        println("DEBUG manifest: " + manifest + "  root: " + root);

        List<File> includes = new ArrayList<>();
        for (String path : sourceIncludes(Files.readString(manifest.toPath()))) {
            File dir = new File(root, path);
            if (dir.isDirectory()) {
                includes.add(dir);
            } else {
                printerr("Include folder missing, skipped: " + path);
            }
        }

        println("DEBUG includes found in manifest: " + includes);
        List<String> defines = profileDefines(Files.readString(manifest.toPath()));
        println("DEBUG defines from [profile.nitro]: " + defines);
        if (defines.isEmpty()) {
            // No [profile.nitro] here: the ARM9 defines of NitroSDK's meson.build, which the headers need.
            defines = List.of("-DSDK_CW_FORCE_EXPORT_SUPPORT", "-DSDK_TS", "-DSDK_4M", "-DSDK_ARM9", "-DSDK_CW",
                              "-DSDK_FINALROM", "-DSDK_CODE_ARM", "-DNNS_FINALROM");
        }

        if (currentProgram == null) {
            printerr("Open a program first, so the parser has a data type manager.");
            return;
        }

        // Ghidra's parser drops parts of NitroSDK's headers, so mwccarm (the project's own compiler,
        // from tools/bootstrap/get_mwcc_wibo.py) expands the entry header first, with the manifest's
        // defines and include folders. -EP preprocesses and leaves out most #line/#pragma directives.
        File mwcc = new File(root, "tools/mwccarm/" + profileCompiler(Files.readString(manifest.toPath()))
            + "/mwccarm.exe");
        if (!mwcc.isFile()) {
            printerr("No compiler at " + mwcc.getPath() + ". Run tools/bootstrap/get_mwcc_wibo.py first.");
            return;
        }
        File preprocessed = new File(loadedProjectDir(), PREPROCESSED);
        // -nostdinc: the C library headers come from the manifest's MSL include folders.
        List<String> command = new ArrayList<>(List.of(mwcc.getPath(), "-EP", "-nostdinc", "-gccinc",
            "-proc", "arm946e", "-enc", "SJIS",
            "-D_MSL_SIZE_T_TYPE=unsigned int"));  // MSL says __typeof__(sizeof(0)), which Ghidra's parser cannot read
        command.addAll(defines);
        includes.forEach(dir -> command.add("-I" + dir.getPath()));
        command.add(new File(root, ENTRY_HEADERS[0]).getPath());
        command.add("-o");
        command.add(preprocessed.getPath());
        println("DEBUG entry header: " + new File(root, ENTRY_HEADERS[0]) + " exists=" + new File(root, ENTRY_HEADERS[0]).isFile());
        println("DEBUG mwccarm command: " + String.join(" ", command));
        Process mwccarm = new ProcessBuilder(command).redirectErrorStream(true).start();
        String mwccLog = new String(mwccarm.getInputStream().readAllBytes());
        if (mwccarm.waitFor() != 0) {
            printerr("mwccarm failed:\n" + mwccLog);
            return;
        }
        // Ghidra's lexer fails on the directives that survive preprocessing: the #line and
        // #pragma lines mwccarm writes at the top, and any compiler pragmas.
        List<String> kept = new ArrayList<>();
        for (String line : Files.readAllLines(preprocessed.toPath())) {
            if (!line.trim().startsWith("#")) {
                kept.add(line);
            }
        }
        Files.write(preprocessed.toPath(), kept);
        println("Preprocessed " + preprocessed.getPath());
        List<String> headers = List.of(preprocessed.getPath());

        File archiveFile = new File(loadedProjectDir(), ARCHIVE);
        Files.deleteIfExists(archiveFile.toPath());  // left over from a failed run
        FileDataTypeManager archive = FileDataTypeManager.createFileArchive(archiveFile);
        try {
            CParseResults results = CParserUtils.parseHeaderFiles(
                new DataTypeManager[] { currentProgram.getDataTypeManager() },
                headers.toArray(new String[0]),
                includes.stream().map(File::getPath).toArray(String[]::new),
                defines.toArray(new String[0]),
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
            println("Saved " + archiveFile.getPath());
            println("Applied " + applySignatures(archive) + " function signatures");
        } finally {
            archive.close();
        }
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
        int applied = 0;
        for (Function function : currentProgram.getFunctionManager().getFunctions(true)) {
            FunctionDefinition prototype = prototypes.get(function.getName());
            if (prototype == null) {
                continue;
            }
            ApplyFunctionSignatureCmd cmd = new ApplyFunctionSignatureCmd(
                function.getEntryPoint(), prototype, SourceType.USER_DEFINED);
            if (cmd.applyTo(currentProgram, monitor)) {
                applied++;
            }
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

    // The quoted paths in the include arrays of the [source] table and every [lib.*] table.
    static List<String> sourceIncludes(String toml) {
        List<String> paths = new ArrayList<>();
        StringBuilder value = new StringBuilder();
        boolean inTable = false;
        boolean inInclude = false;
        for (String raw : toml.split("\n")) {
            String line = stripComment(raw).trim();
            if (!inInclude) {
                if (line.startsWith("[")) {
                    inTable = line.equals("[source]") || line.startsWith("[lib.");
                    continue;
                }
                if (!inTable || !line.matches("include\\s*=.*")) {
                    continue;
                }
                inInclude = true;
                value.setLength(0);
                value.append(line.substring(line.indexOf('=') + 1));
            } else {
                value.append(' ').append(line);
            }
            if (isClosed(value)) {
                Matcher m = Pattern.compile("\"([^\"]*)\"").matcher(value);
                while (m.find()) {
                    paths.add(m.group(1));
                }
                inInclude = false;
            }
        }
        return paths;
    }

    // The -D flags in the cflags of [profile.nitro], the ARM9 NitroSDK profile.
    static List<String> profileDefines(String toml) {
        StringBuilder section = new StringBuilder();
        boolean inSection = false;
        for (String raw : toml.split("\n")) {
            String line = stripComment(raw).trim();
            if (line.startsWith("[")) {
                inSection = line.equals("[profile.nitro]");
            } else if (inSection) {
                section.append(' ').append(line);
            }
        }
        List<String> defines = new ArrayList<>();
        Matcher m = Pattern.compile("\"(-D[^\"]*)\"").matcher(section);
        while (m.find()) {
            defines.add(m.group(1));
        }
        return defines;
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
