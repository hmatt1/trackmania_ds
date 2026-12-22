// The game's minizip functions (src/vendor/zlib/minizip/unzip.h) for game code: that header includes "zlib.h",
// which the game code's include paths do not reach, so the declarations the game's files use are repeated here.
#ifndef GAME_UNZIP_H
#define GAME_UNZIP_H

extern "C" {

typedef void* unzFile;
typedef unsigned long uLong;

typedef struct unz_file_info_s {
    uLong flag;
    unsigned short compression_method;
    uLong compressed_size;
    uLong uncompressed_size;
    uLong size_variable;
} unz_file_info;

// EVIDENCE: the game's call (FileSystem::openZip, 0x02075f38) sets r1 to 0 before calling unzOpen, so the game's
// header declared a second parameter (minizip's unzOpen2 has one: its zlib_filefunc_def). The library's definition
// (src/vendor/zlib/minizip/unzip.c, K&R) reads only path.
// NOTE: filefunc is a placeholder name; only 0 is ever passed.
unzFile unzOpen(const char* path, void* filefunc);
unzFile unzOpenCopy(void);
int unzClose(unzFile file);
int unzCloseCopy(unzFile file);
int unzGetCurrentFileInfoMy(unzFile file, unz_file_info* pfile_info, char* szFileName, uLong fileNameBufferSize,
                            void* extraField, uLong extraFieldBufferSize, char* szComment, uLong commentBufferSize,
                            uLong* poffset_curfile);
int unzLocateFileMy(unzFile file, uLong pos_in_central_dir, uLong num_file);
int unzOpenCurrentFile(unzFile file);
int unzReadCurrentFile(unzFile file, void* buf, unsigned len);
uLong unzGetOffsetCentralDir(unzFile file);

}

#endif
