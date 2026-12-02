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

unzFile unzOpen(const char* path);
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
