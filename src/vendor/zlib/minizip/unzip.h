/* unzip.h -- IO for uncompress .zip files using zlib 
   Version 0.15 beta, Mar 19th, 1998,

   Copyright (C) 1998 Gilles Vollant

   This is minizip's unzip 0.15 as TrackMania DS has it: the game's developers changed it to read
   through the NitroSDK file system (FSFile) and cut it down. See unzip.c for what was changed.
   The original is contrib/minizip of zlib 1.1.3.

  This software is provided 'as-is', without any express or implied
  warranty.  In no event will the authors be held liable for any damages
  arising from the use of this software.

  Permission is granted to anyone to use this software for any purpose,
  including commercial applications, and to alter it and redistribute it
  freely, subject to the following restrictions:

  1. The origin of this software must not be misrepresented; you must not
     claim that you wrote the original software. If you use this software
     in a product, an acknowledgment in the product documentation would be
     appreciated but is not required.
  2. Altered source versions must be plainly marked as such, and must not be
     misrepresented as being the original software.
  3. This notice may not be removed or altered from any source distribution.
*/

#ifndef _unz_H
#define _unz_H

#ifdef __cplusplus
extern "C" {
#endif

#ifndef _ZLIB_H
#include "zlib.h"
#endif

typedef voidp unzFile;

#define UNZ_OK                                  (0)
#define UNZ_END_OF_LIST_OF_FILE (-100)
#define UNZ_ERRNO               (Z_ERRNO)
#define UNZ_EOF                 (0)
#define UNZ_PARAMERROR                  (-102)
#define UNZ_BADZIPFILE                  (-103)
#define UNZ_INTERNALERROR               (-104)
#define UNZ_CRCERROR                    (-105)

/* unz_global_info structure contain global data about the ZIPfile
   These data comes from the end of central dir */
typedef struct unz_global_info_s
{
	uLong number_entry;         /* total number of entries in
				       the central dir on this disk */
	uLong size_comment;         /* size of the global comment of the zipfile */
} unz_global_info;


/* unz_file_info contain information about a file in the zipfile.
   The game keeps five fields of the original's fifteen (20 bytes). */
typedef struct unz_file_info_s
{
    uLong flag;                 /* general purpose bit flag        2 bytes */
    unsigned short compression_method; /* compression method       2 bytes */
    uLong compressed_size;      /* compressed size                 4 bytes */ 
    uLong uncompressed_size;    /* uncompressed size               4 bytes */ 
    uLong size_variable;        /* filename + extra field + comment lengths */
} unz_file_info;

/* The names of the functions the original does not have are this project's, not the game's. */

extern unzFile ZEXPORT unzOpen OF((const char *path));
/*
  Open a Zip file of the ROM file system. Unlike the original, the first file is not made current:
  the caller picks one with unzLocateFileMy.
*/

extern unzFile ZEXPORT unzOpenCopy OF((void));
/*
  A second handle on the zipfile unzOpen opened last (a copy of its state, sharing its FSFile).
  Close it with unzCloseCopy.
*/

extern int ZEXPORT unzClose OF((unzFile file));
extern int ZEXPORT unzCloseCopy OF((unzFile file));

extern int ZEXPORT unzGetCurrentFileInfoMy OF((unzFile file,
					     unz_file_info *pfile_info,
					     char *szFileName,
					     uLong fileNameBufferSize,
					     void *extraField,
					     uLong extraFieldBufferSize,
					     char *szComment,
					     uLong commentBufferSize,
					     uLong *poffset_curfile));
/*
  unzGetCurrentFileInfo, and the offset of the file's local header in *poffset_curfile.
*/

extern int ZEXPORT unzLocateFileMy OF((unzFile file, uLong pos_in_central_dir, uLong num_file));
/*
  Make the file whose central directory record is at pos_in_central_dir the current file.
*/

extern int ZEXPORT unzOpenCurrentFile OF((unzFile file));
extern int ZEXPORT unzCloseCurrentFile OF((unzFile file));
extern int ZEXPORT unzReadCurrentFile OF((unzFile file, 
					  voidp buf,
					  unsigned len));

extern uLong ZEXPORT unzGetOffsetCentralDir OF((unzFile file));

#ifdef __cplusplus
}
#endif

#endif /* _unz_H */
