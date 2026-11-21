/* unzip.c -- IO on .zip files using zlib
   Version 0.15 beta, Mar 19th, 1998,

   Read unzip.h for more info
*/

/* This is unzip.c as TrackMania DS has it, rebuilt from the game's code: every function here
   compiles to the bytes in the ROM (0x020351b8-0x02035d28). The base is the original 0.15 of
   zlib 1.1.3 (contrib/minizip); unzlocal_getShort and unzlocal_getLong are untouched.

   What the game's developers changed:
   - the zipfile is an FSFile of the NitroSDK file system, held inside unz_s, not a FILE*;
   - all reads go through unz_read, which keeps one UNZ_CACHESIZE block of the file in memory,
     and all seeks through unz_seek, which only sets the position unz_read reads at;
   - no CRC is computed or checked;
   - unz_file_info keeps five fields; dates, attributes and the crc are read and dropped;
   - an end of central directory record may start with "SM" in place of "PK";
   - unzOpen does not go to the first file, and keeps a copy of its state for unzOpenCopy;
   - unzOpenCopy, unzCloseCopy, unzGetCurrentFileInfoMy, unzLocateFileMy and
     unzGetOffsetCentralDir are new (their names, and those of unz_read, unz_seek and the
     variables below, are this project's: the ROM has no names);
   - the functions the ROM does not have are left out. */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/* os.h first: fs/archive.h of SDK 4.1 uses OSThreadQueue without including its header
   (fixed in 4.2 PR, Note 49-28). The include lines are a reconstruction, not the developers'. */
#include <nitro/os.h>
#include <nitro/fs.h>
#include "zlib.h"
#include "unzip.h"


#ifndef local
#  define local static
#endif
/* compile with -Dlocal if your debugger can't find static symbols */


#ifndef UNZ_BUFSIZE
#define UNZ_BUFSIZE (1024)
#endif

#define UNZ_CACHESIZE (1024)

/* The game's own allocator (0x02077210 and 0x02077200; the names are this project's). */
extern void *game_malloc OF((unsigned size));
extern void game_free OF((void *p));

#ifndef ALLOC
# define ALLOC(size) (game_malloc(size))
#endif
#ifndef TRYFREE
# define TRYFREE(p) {if (p) game_free(p);}
#endif

#define SIZECENTRALDIRITEM (0x2e)
#define SIZEZIPLOCALHEADER (0x1e)


#ifndef SEEK_CUR
#define SEEK_CUR    1
#endif

#ifndef SEEK_END
#define SEEK_END    2
#endif

#ifndef SEEK_SET
#define SEEK_SET    0
#endif

const char unz_copyright[] =
   " unzip 0.15 Copyright 1998 Gilles Vollant ";

/* unz_file_info_interntal contain internal info about a file in zipfile*/
typedef struct unz_file_info_internal_s
{
    uLong offset_curfile;/* relative offset of local header 4 bytes */
} unz_file_info_internal;


/* file_in_zip_read_info_s contain internal information about a file in zipfile,
    when reading and decompress it */
typedef struct
{
	char  *read_buffer;         /* internal buffer for compressed data */
	z_stream stream;            /* zLib stream structure for inflate */

	uLong pos_in_zipfile;       /* position in byte on the zipfile, for fseek*/
	uLong stream_initialised;   /* flag set if stream structure is initialised*/

	uLong offset_local_extrafield;/* offset of the local extra field */
	uInt  size_local_extrafield;/* size of the local extra field */
	uLong pos_local_extrafield;   /* position in the local extra field in read*/

	uLong crc32;                /* crc32 of all data uncompressed */
	uLong crc32_wait;           /* crc32 we must obtain after decompress all */
	uLong rest_read_compressed; /* number of byte to be decompressed */
	uLong rest_read_uncompressed;/*number of byte to be obtained after decomp*/
	FSFile* file;               /* io structore of the zipfile */
	uLong compression_method;   /* compression method (0==store) */
	uLong byte_before_the_zipfile;/* byte before the zipfile, (>0 for sfx)*/
} file_in_zip_read_info_s;


/* unz_s contain internal information about the zipfile
*/
typedef struct
{
	FSFile file;                /* io structore of the zipfile */
	unz_global_info gi;       /* public global information */
	uLong byte_before_the_zipfile;/* byte before the zipfile, (>0 for sfx)*/
	uLong num_file;             /* number of the current file in the zipfile*/
	uLong pos_in_central_dir;   /* pos of the current file in the central dir*/
	uLong current_file_ok;      /* flag about the usability of the current file*/
	uLong central_pos;          /* position of the beginning of the central dir*/

	uLong size_central_dir;     /* size of the central directory  */
	uLong offset_central_dir;   /* offset of start of central directory with
								   respect to the starting disk number */

	unz_file_info cur_file_info; /* public info about the current file in zip*/
	unz_file_info_internal cur_file_info_internal; /* private info about it*/
    file_in_zip_read_info_s* pfile_in_zip_read; /* structure about the current
	                                    file if we are decompressing it */
} unz_s;


/* The game has these five in DTCM (0x027e03e8-0x027e0480). With UNZ_DTCM_EXTERN they are only
   declared: dsd cannot give one file sections in both the main module and DTCM, so for the
   project's link they stay in the delinked DTCM object, under these names. */
#ifdef UNZ_DTCM_EXTERN
#define UNZ_DTCM extern
#else
#define UNZ_DTCM
#include <nitro/dtcm_begin.h>
#endif
UNZ_DTCM char *unz_cache;       /* UNZ_CACHESIZE bytes of the zipfile */
UNZ_DTCM int unz_pos;           /* position in the zipfile, set by unz_seek */
UNZ_DTCM int unz_cache_end;     /* position in the zipfile of the end of the cache */
UNZ_DTCM int unz_cache_start;   /* position in the zipfile of the start of the cache */
UNZ_DTCM unz_s unz_last_opened; /* what unzOpen returned last */
#ifndef UNZ_DTCM_EXTERN
#include <nitro/dtcm_end.h>
#endif

local unzFile unz_last_read;    /* the zipfile unzReadCurrentFile read last */


/* ===========================================================================
     Set the position unz_read reads at. Nothing is done on the file itself.
*/
local int unz_seek(fin,offset,origin)
	FSFile *fin;
	long offset;
	int origin;
{
	if (origin==SEEK_SET)
		unz_pos = offset;
	else
		unz_pos += offset;
	return 1;
}

/* ===========================================================================
     Read size bytes of the zipfile at unz_pos: from the cache if it holds them, and after
   filling the cache from the file if not. Return the number of bytes the last step copied,
   or -1 for an error.
*/
local int unz_read(fin,buf,size,done)
	FSFile *fin;
	void *buf;
	int size;
	int done;
{
	int copied = 0;

	if ((unz_pos>=unz_cache_start) && (unz_pos<unz_cache_end))
	{
		int offset = unz_pos-unz_cache_start;
		copied = size;
		if (copied>UNZ_CACHESIZE-offset)
			copied = UNZ_CACHESIZE-offset;
		if (copied>size)
			copied = size;
		memcpy(buf,unz_cache+offset,copied);
		size -= copied;
		unz_pos += copied;
	}

	if (size>0)
	{
		int read;
		if (FS_SeekFile(fin,unz_pos,FS_SEEK_SET)<0)
			return -1;
		read = FS_ReadFile(fin,unz_cache,UNZ_CACHESIZE);
		if (read<0)
			return -1;
		unz_cache_start = unz_pos;
		unz_cache_end = unz_pos+read;
		return unz_read(fin,(char*)buf+copied,size,copied+done);
	}
	return copied;
}

/* ===========================================================================
     Read a byte from a gz_stream; update next_in and avail_in. Return EOF
   for end of file.
   IN assertion: the stream s has been sucessfully opened for reading.
*/


local int unzlocal_getByte(fin,pi)
	FSFile *fin;
	int *pi;
{
    unsigned char c;
	int err = unz_read(fin,&c,1,0);
    if (err==1)
    {
        *pi = (int)c;
        return UNZ_OK;
    }
    else
    {
        return UNZ_EOF;
    }
}


/* ===========================================================================
   Reads a long in LSB order from the given gz_stream. Sets
*/
local int unzlocal_getShort (fin,pX)
	FSFile* fin;
    uLong *pX;
{
    uLong x ;
    int i;
    int err;

    err = unzlocal_getByte(fin,&i);
    x = (uLong)i;

    if (err==UNZ_OK)
        err = unzlocal_getByte(fin,&i);
    x += ((uLong)i)<<8;

    if (err==UNZ_OK)
        *pX = x;
    else
        *pX = 0;
    return err;
}

local int unzlocal_getLong (fin,pX)
	FSFile* fin;
    uLong *pX;
{
    uLong x ;
    int i;
    int err;

    err = unzlocal_getByte(fin,&i);
    x = (uLong)i;

    if (err==UNZ_OK)
        err = unzlocal_getByte(fin,&i);
    x += ((uLong)i)<<8;

    if (err==UNZ_OK)
        err = unzlocal_getByte(fin,&i);
    x += ((uLong)i)<<16;

    if (err==UNZ_OK)
        err = unzlocal_getByte(fin,&i);
    x += ((uLong)i)<<24;

    if (err==UNZ_OK)
        *pX = x;
    else
        *pX = 0;
    return err;
}


#define BUFREADCOMMENT (0x400)

/*
  Locate the Central directory of a zipfile (at the end, just before
    the global comment)
*/
local uLong unzlocal_SearchCentralDir(fin)
	FSFile *fin;
{
	unsigned char* buf;
	uLong uSizeFile;
	uLong uBackRead;
	uLong uMaxBack=0xffff; /* maximum size of global comment */
	uLong uPosFound=0;

	if (FS_SeekFile(fin,0,FS_SEEK_END) == 0)
		return 0;


	uSizeFile = FS_GetPosition( fin );

	if (uMaxBack>uSizeFile)
		uMaxBack = uSizeFile;

	buf = (unsigned char*)ALLOC(BUFREADCOMMENT+4);
	if (buf==NULL)
		return 0;

	uBackRead = 4;
	while (uBackRead<uMaxBack)
	{
		uLong uReadSize,uReadPos ;
		int i;
		if (uBackRead+BUFREADCOMMENT>uMaxBack)
			uBackRead = uMaxBack;
		else
			uBackRead+=BUFREADCOMMENT;
		uReadPos = uSizeFile-uBackRead ;

		uReadSize = ((BUFREADCOMMENT+4) < (uSizeFile-uReadPos)) ?
                     (BUFREADCOMMENT+4) : (uSizeFile-uReadPos);
		if (unz_seek(fin,uReadPos,SEEK_SET)==0)
			break;

		if (unz_read(fin,buf,(uInt)uReadSize,0)<0)
			break;

                for (i=(int)uReadSize-3; (i--)>0;)
			if (((((*(buf+i))==0x50) && ((*(buf+i+1))==0x4b)) ||
				 (((*(buf+i))==0x53) && ((*(buf+i+1))==0x4d))) &&
				((*(buf+i+2))==0x05) && ((*(buf+i+3))==0x06))
			{
				uPosFound = uReadPos+i;
				break;
			}

		if (uPosFound!=0)
			break;
	}
	TRYFREE(buf);
	return uPosFound;
}

/*
  Open a Zip file. path contain the full pathname (by example,
     on a Windows NT computer "c:\\test\\zlib109.zip" or on an Unix computer
	 "zlib/zlib109.zip".
	 If the zipfile cannot be opened (file don't exist or in not valid), the
	   return value is NULL.
     Else, the return value is a unzFile Handle, usable with other function
	   of this unzip package.
*/
extern unzFile ZEXPORT unzOpen (path)
	const char *path;
{
	unz_s us;
	unz_s *s;
	uLong central_pos,uL;
	FSFile * fin = &us.file;

	uLong number_disk;          /* number of the current dist, used for
								   spaning ZIP, unsupported, always 0*/
	uLong number_disk_with_CD;  /* number the the disk with central dir, used
								   for spaning ZIP, unsupported, always 0*/
	uLong number_entry_CD;      /* total number of entries in
	                               the central dir
	                               (same than number_entry on nospan) */

	int err=UNZ_OK;

    if (unz_copyright[0]!=' ')
        return NULL;

	FS_InitFile(fin);
	if (FS_OpenFile(fin,path) == 0)
		return NULL;

	if (unz_cache==NULL)
		unz_cache = (char*)(((uLong)ALLOC(UNZ_CACHESIZE+0x100)+0x100) & ~0xff);
	if (unz_cache==NULL)
		return NULL;
	unz_cache_start = 0;
	unz_cache_end = 0;
	unz_pos = 0;

	central_pos = unzlocal_SearchCentralDir(fin);
	if (central_pos==0)
		err=UNZ_ERRNO;

	if (unz_seek(fin,central_pos,SEEK_SET)==0)
		err=UNZ_ERRNO;

	/* the signature, already checked */
	if (unzlocal_getLong(fin,&uL)!=UNZ_OK)
		err=UNZ_ERRNO;

	/* number of this disk */
	if (unzlocal_getShort(fin,&number_disk)!=UNZ_OK)
		err=UNZ_ERRNO;

	/* number of the disk with the start of the central directory */
	if (unzlocal_getShort(fin,&number_disk_with_CD)!=UNZ_OK)
		err=UNZ_ERRNO;

	/* total number of entries in the central dir on this disk */
	if (unzlocal_getShort(fin,&us.gi.number_entry)!=UNZ_OK)
		err=UNZ_ERRNO;

	/* total number of entries in the central dir */
	if (unzlocal_getShort(fin,&number_entry_CD)!=UNZ_OK)
		err=UNZ_ERRNO;

	if ((number_entry_CD!=us.gi.number_entry) ||
		(number_disk_with_CD!=0) ||
		(number_disk!=0))
		err=UNZ_BADZIPFILE;

	/* size of the central directory */
	if (unzlocal_getLong(fin,&us.size_central_dir)!=UNZ_OK)
		err=UNZ_ERRNO;

	/* offset of start of central directory with respect to the
	      starting disk number */
	if (unzlocal_getLong(fin,&us.offset_central_dir)!=UNZ_OK)
		err=UNZ_ERRNO;

	/* zipfile comment length */
	if (unzlocal_getShort(fin,&us.gi.size_comment)!=UNZ_OK)
		err=UNZ_ERRNO;

	if ((central_pos<us.offset_central_dir+us.size_central_dir) &&
		(err==UNZ_OK))
		err=UNZ_BADZIPFILE;

	if (err!=UNZ_OK)
	{
		FS_CloseFile(fin);
		return NULL;
	}

	us.byte_before_the_zipfile = central_pos -
		                    (us.offset_central_dir+us.size_central_dir);
	us.central_pos = central_pos;
    us.pfile_in_zip_read = NULL;


	s=(unz_s*)ALLOC(sizeof(unz_s));
	*s=us;
	memcpy(&unz_last_opened,&us,sizeof(unz_s));
	return (unzFile)s;
}


/*
  A second handle on the zipfile unzOpen opened last: a copy of what unzOpen left, FSFile
  included. Close it with unzCloseCopy.
*/
extern unzFile ZEXPORT unzOpenCopy ()
{
	unz_s *s;
	s=(unz_s*)ALLOC(sizeof(unz_s));
	memcpy(s,&unz_last_opened,sizeof(unz_s));
	return (unzFile)s;
}


/*
  Close a ZipFile opened with unzipOpen.
  If there is files inside the .Zip opened with unzipOpenCurrentFile (see later),
    these files MUST be closed with unzipCloseCurrentFile before call unzipClose.
  return UNZ_OK if there is no problem. */
extern int ZEXPORT unzClose (file)
	unzFile file;
{
	unz_s* s;
	if (file==NULL)
		return UNZ_PARAMERROR;
	s=(unz_s*)file;

    if (s->pfile_in_zip_read!=NULL)
        unzCloseCurrentFile(file);

	FS_CloseFile(&s->file);
	TRYFREE(s);
	return UNZ_OK;
}


/*
  Close a handle unzOpenCopy gave: unzClose, but the FSFile stays open.
*/
extern int ZEXPORT unzCloseCopy (file)
	unzFile file;
{
	unz_s* s;
	if (file==NULL)
		return UNZ_PARAMERROR;
	s=(unz_s*)file;

    if (s->pfile_in_zip_read!=NULL)
        unzCloseCurrentFile(file);

	TRYFREE(s);
	return UNZ_OK;
}


/*
  Get Info about the current file in the zipfile, with internal only info
*/
local int unzlocal_GetCurrentFileInfoInternal OF((unzFile file,
                                                  unz_file_info *pfile_info,
                                                  unz_file_info_internal
                                                  *pfile_info_internal,
                                                  char *szFileName,
												  uLong fileNameBufferSize,
                                                  void *extraField,
												  uLong extraFieldBufferSize,
                                                  char *szComment,
												  uLong commentBufferSize));

local int unzlocal_GetCurrentFileInfoInternal (file,
                                              pfile_info,
                                              pfile_info_internal,
                                              szFileName, fileNameBufferSize,
                                              extraField, extraFieldBufferSize,
                                              szComment,  commentBufferSize)
	unzFile file;
	unz_file_info *pfile_info;
	unz_file_info_internal *pfile_info_internal;
	char *szFileName;
	uLong fileNameBufferSize;
	void *extraField;
	uLong extraFieldBufferSize;
	char *szComment;
	uLong commentBufferSize;
{
	unz_s* s;
	unz_file_info file_info;
	unz_file_info_internal file_info_internal;
	int err=UNZ_OK;
	uLong uMagic;
	long lSeek=0;
	uLong uL;
	uLong size_filename;
	uLong size_file_extra;
	uLong size_file_comment;
	uLong crc;

	if (file==NULL)
		return UNZ_PARAMERROR;
	s=(unz_s*)file;
	if (unz_seek(&s->file,s->pos_in_central_dir+s->byte_before_the_zipfile,SEEK_SET)==0)
		err=UNZ_ERRNO;


	/* we check the magic */
	if (err==UNZ_OK)
		if (unzlocal_getLong(&s->file,&uMagic) != UNZ_OK)
			err=UNZ_ERRNO;
		else if (uMagic!=0x02014b50)
			err=UNZ_BADZIPFILE;

	/* version made by */
	if (unzlocal_getShort(&s->file,&uL) != UNZ_OK)
		err=UNZ_ERRNO;

	/* version needed to extract */
	if (unzlocal_getShort(&s->file,&uL) != UNZ_OK)
		err=UNZ_ERRNO;

	if (unzlocal_getShort(&s->file,&file_info.flag) != UNZ_OK)
		err=UNZ_ERRNO;

	if (unzlocal_getShort(&s->file,(uLong*)&file_info.compression_method) != UNZ_OK)
		err=UNZ_ERRNO;

	/* last mod file date in Dos fmt */
	if (unzlocal_getLong(&s->file,&uL) != UNZ_OK)
		err=UNZ_ERRNO;

	unzlocal_getLong(&s->file,&crc);

	if (unzlocal_getLong(&s->file,&file_info.compressed_size) != UNZ_OK)
		err=UNZ_ERRNO;

	if (unzlocal_getLong(&s->file,&file_info.uncompressed_size) != UNZ_OK)
		err=UNZ_ERRNO;

	if (unzlocal_getShort(&s->file,&size_filename) != UNZ_OK)
		err=UNZ_ERRNO;

	if (unzlocal_getShort(&s->file,&size_file_extra) != UNZ_OK)
		err=UNZ_ERRNO;

	if (unzlocal_getShort(&s->file,&size_file_comment) != UNZ_OK)
		err=UNZ_ERRNO;

	file_info.size_variable = size_filename+size_file_extra+size_file_comment;

	/* disk number start */
	if (unzlocal_getShort(&s->file,&uL) != UNZ_OK)
		err=UNZ_ERRNO;

	/* internal file attributes */
	if (unzlocal_getShort(&s->file,&uL) != UNZ_OK)
		err=UNZ_ERRNO;

	/* external file attributes */
	if (unzlocal_getLong(&s->file,&uL) != UNZ_OK)
		err=UNZ_ERRNO;

	if (unzlocal_getLong(&s->file,&file_info_internal.offset_curfile) != UNZ_OK)
		err=UNZ_ERRNO;

	lSeek+=size_filename;
	if ((err==UNZ_OK) && (szFileName!=NULL))
	{
		uLong uSizeRead ;
		if (size_filename<fileNameBufferSize)
		{
			*(szFileName+size_filename)='\0';
			uSizeRead = size_filename;
		}
		else
			uSizeRead = fileNameBufferSize;

		if ((size_filename>0) && (fileNameBufferSize>0))
			if (unz_read(&s->file,szFileName,(uInt)uSizeRead,0)<0)
				err=UNZ_ERRNO;
		lSeek -= uSizeRead;
	}


	if ((err==UNZ_OK) && (extraField!=NULL))
	{
		uLong uSizeRead ;
		if (size_file_extra<extraFieldBufferSize)
			uSizeRead = size_file_extra;
		else
			uSizeRead = extraFieldBufferSize;

		if (lSeek!=0)
			if (unz_seek(&s->file,lSeek,SEEK_CUR)>0)
				lSeek=0;
			else
				err=UNZ_ERRNO;
		if ((size_file_extra>0) && (extraFieldBufferSize>0))
			if (unz_read(&s->file,extraField,(uInt)uSizeRead,0)<0)
				err=UNZ_ERRNO;
		lSeek += size_file_extra - uSizeRead;
	}
	else
		lSeek+=size_file_extra;


	if ((err==UNZ_OK) && (szComment!=NULL))
	{
		uLong uSizeRead ;
		if (size_file_comment<commentBufferSize)
		{
			*(szComment+size_file_comment)='\0';
			uSizeRead = size_file_comment;
		}
		else
			uSizeRead = commentBufferSize;

		if (lSeek!=0)
			if (unz_seek(&s->file,lSeek,SEEK_CUR)>0)
				lSeek=0;
			else
				err=UNZ_ERRNO;
		if ((size_file_comment>0) && (commentBufferSize>0))
			if (unz_read(&s->file,szComment,(uInt)uSizeRead,0)<0)
				err=UNZ_ERRNO;
		lSeek+=size_file_comment - uSizeRead;
	}
	else
		lSeek+=size_file_comment;

	if ((err==UNZ_OK) && (pfile_info!=NULL))
		*pfile_info=file_info;

	if ((err==UNZ_OK) && (pfile_info_internal!=NULL))
		*pfile_info_internal=file_info_internal;

	return err;
}



/*
  Write info about the ZipFile in the *pglobal_info structure.
  No preparation of the structure is needed
  return UNZ_OK if there is no problem.
  The offset of the file's local header goes to *poffset_curfile.
*/
extern int ZEXPORT unzGetCurrentFileInfoMy (file,
                                          pfile_info,
                                          szFileName, fileNameBufferSize,
                                          extraField, extraFieldBufferSize,
                                          szComment,  commentBufferSize,
                                          poffset_curfile)
	unzFile file;
	unz_file_info *pfile_info;
	char *szFileName;
	uLong fileNameBufferSize;
	void *extraField;
	uLong extraFieldBufferSize;
	char *szComment;
	uLong commentBufferSize;
	uLong *poffset_curfile;
{
	unz_file_info_internal file_info_internal;
	int err;
	err = unzlocal_GetCurrentFileInfoInternal(file,pfile_info,&file_info_internal,
												szFileName,fileNameBufferSize,
												extraField,extraFieldBufferSize,
												szComment,commentBufferSize);
	*poffset_curfile = file_info_internal.offset_curfile;
	return err;
}

/*
  Set the current file of the zipfile to the file whose central directory record is at
  pos_in_central_dir.
  return UNZ_OK if there is no problem
*/
extern int ZEXPORT unzLocateFileMy (file, pos_in_central_dir, num_file)
	unzFile file;
	uLong pos_in_central_dir;
	uLong num_file;
{
	int err=UNZ_OK;
	unz_s* s;
	if (file==NULL)
		return UNZ_PARAMERROR;
	s=(unz_s*)file;
	s->pos_in_central_dir=pos_in_central_dir;
	s->num_file=num_file;
	err=unzlocal_GetCurrentFileInfoInternal(file,&s->cur_file_info,
											 &s->cur_file_info_internal,
											 NULL,0,NULL,0,NULL,0);
	s->current_file_ok = (err == UNZ_OK);
	return err;
}


/*
  Read the local header of the current zipfile
  Check the coherency of the local header and info in the end of central
        directory about this file
  store in *piSizeVar the size of extra info in local header
        (filename and size of extra field data)
*/
local int unzlocal_CheckCurrentFileCoherencyHeader (s,piSizeVar,
													poffset_local_extrafield,
													psize_local_extrafield)
	unz_s* s;
	uInt* piSizeVar;
	uLong *poffset_local_extrafield;
	uInt  *psize_local_extrafield;
{
	uLong uMagic,uData,uFlags;
	uLong size_filename;
	uLong size_extra_field;
	int err=UNZ_OK;

	*piSizeVar = 0;
	*poffset_local_extrafield = 0;
	*psize_local_extrafield = 0;

	if (unz_seek(&s->file,s->cur_file_info_internal.offset_curfile +
								s->byte_before_the_zipfile,SEEK_SET)==0)
		return UNZ_ERRNO;


	if (err==UNZ_OK)
		if (unzlocal_getLong(&s->file,&uMagic) != UNZ_OK)
			err=UNZ_ERRNO;
		else if (uMagic!=0x04034b50)
			err=UNZ_BADZIPFILE;

	if (unzlocal_getShort(&s->file,&uData) != UNZ_OK)
		err=UNZ_ERRNO;
/*
	else if ((err==UNZ_OK) && (uData!=s->cur_file_info.wVersion))
		err=UNZ_BADZIPFILE;
*/
	if (unzlocal_getShort(&s->file,&uFlags) != UNZ_OK)
		err=UNZ_ERRNO;

	if (unzlocal_getShort(&s->file,&uData) != UNZ_OK)
		err=UNZ_ERRNO;
	else if ((err==UNZ_OK) && (uData!=s->cur_file_info.compression_method))
		err=UNZ_BADZIPFILE;

    if ((err==UNZ_OK) && (s->cur_file_info.compression_method!=0) &&
                         (s->cur_file_info.compression_method!=Z_DEFLATED))
        err=UNZ_BADZIPFILE;

	if (unzlocal_getLong(&s->file,&uData) != UNZ_OK) /* date/time */
		err=UNZ_ERRNO;

	if (unzlocal_getLong(&s->file,&uData) != UNZ_OK) /* crc */
		err=UNZ_ERRNO;

	if (unzlocal_getLong(&s->file,&uData) != UNZ_OK) /* size compr */
		err=UNZ_ERRNO;
	else if ((err==UNZ_OK) && (uData!=s->cur_file_info.compressed_size) &&
							  ((uFlags & 8)==0))
		err=UNZ_BADZIPFILE;

	if (unzlocal_getLong(&s->file,&uData) != UNZ_OK) /* size uncompr */
		err=UNZ_ERRNO;
	else if ((err==UNZ_OK) && (uData!=s->cur_file_info.uncompressed_size) &&
							  ((uFlags & 8)==0))
		err=UNZ_BADZIPFILE;


	if (unzlocal_getShort(&s->file,&size_filename) != UNZ_OK)
		err=UNZ_ERRNO;

	*piSizeVar += (uInt)size_filename;

	if (unzlocal_getShort(&s->file,&size_extra_field) != UNZ_OK)
		err=UNZ_ERRNO;
	*poffset_local_extrafield= s->cur_file_info_internal.offset_curfile +
									SIZEZIPLOCALHEADER + size_filename;
	*psize_local_extrafield = (uInt)size_extra_field;

	*piSizeVar += (uInt)size_extra_field;

	return err;
}

/*
  Open for reading data the current file in the zipfile.
  If there is no error and the file is opened, the return value is UNZ_OK.
*/
extern int ZEXPORT unzOpenCurrentFile (file)
	unzFile file;
{
	int err=UNZ_OK;
	int Store;
	uInt iSizeVar;
	unz_s* s;
	file_in_zip_read_info_s* pfile_in_zip_read_info;
	uLong offset_local_extrafield;  /* offset of the local extra field */
	uInt  size_local_extrafield;    /* size of the local extra field */

	if (file==NULL)
		return UNZ_PARAMERROR;
	s=(unz_s*)file;
	if (!s->current_file_ok)
		return UNZ_PARAMERROR;

    if (s->pfile_in_zip_read != NULL)
        unzCloseCurrentFile(file);

	if (unzlocal_CheckCurrentFileCoherencyHeader(s,&iSizeVar,
				&offset_local_extrafield,&size_local_extrafield)!=UNZ_OK)
		return UNZ_BADZIPFILE;

	pfile_in_zip_read_info = (file_in_zip_read_info_s*)
									    ALLOC(sizeof(file_in_zip_read_info_s));
	if (pfile_in_zip_read_info==NULL)
		return UNZ_INTERNALERROR;

	pfile_in_zip_read_info->read_buffer=(char*)ALLOC(UNZ_BUFSIZE);
	pfile_in_zip_read_info->offset_local_extrafield = offset_local_extrafield;
	pfile_in_zip_read_info->size_local_extrafield = size_local_extrafield;
	pfile_in_zip_read_info->pos_local_extrafield=0;

	if (pfile_in_zip_read_info->read_buffer==NULL)
	{
		TRYFREE(pfile_in_zip_read_info);
		return UNZ_INTERNALERROR;
	}

	pfile_in_zip_read_info->stream_initialised=0;

	Store = s->cur_file_info.compression_method==0;

	pfile_in_zip_read_info->compression_method =
            s->cur_file_info.compression_method;
	pfile_in_zip_read_info->file=&s->file;
	pfile_in_zip_read_info->byte_before_the_zipfile=s->byte_before_the_zipfile;

    pfile_in_zip_read_info->stream.total_out = 0;

	if (!Store)
	{
	  pfile_in_zip_read_info->stream.zalloc = (alloc_func)0;
	  pfile_in_zip_read_info->stream.zfree = (free_func)0;
	  pfile_in_zip_read_info->stream.opaque = (voidpf)0;

	  err=inflateInit2(&pfile_in_zip_read_info->stream, -MAX_WBITS);
	  if (err == Z_OK)
	    pfile_in_zip_read_info->stream_initialised=1;
        /* windowBits is passed < 0 to tell that there is no zlib header.
         * Note that in this case inflate *requires* an extra "dummy" byte
         * after the compressed stream in order to complete decompression and
         * return Z_STREAM_END.
         * In unzip, i don't wait absolutely Z_STREAM_END because I known the
         * size of both compressed and uncompressed data
         */
	}
	pfile_in_zip_read_info->rest_read_compressed =
            s->cur_file_info.compressed_size ;
	pfile_in_zip_read_info->rest_read_uncompressed =
            s->cur_file_info.uncompressed_size ;


	pfile_in_zip_read_info->pos_in_zipfile =
            s->cur_file_info_internal.offset_curfile + SIZEZIPLOCALHEADER +
			  iSizeVar;

	pfile_in_zip_read_info->stream.avail_in = (uInt)0;


	s->pfile_in_zip_read = pfile_in_zip_read_info;
    return UNZ_OK;
}


/*
  Read bytes from the current file.
  buf contain buffer where data must be copied
  len the size of buf.

  return the number of byte copied if somes bytes are copied
  return 0 if the end of file was reached
  return <0 with error code if there is an error
    (UNZ_ERRNO for IO error, or zLib error for uncompress error)
*/
extern int ZEXPORT unzReadCurrentFile  (file, buf, len)
	unzFile file;
	voidp buf;
	unsigned len;
{
	int err=UNZ_OK;
	uInt iRead = 0;
	unz_s* s;
	file_in_zip_read_info_s* pfile_in_zip_read_info;
	if (file==NULL)
		return UNZ_PARAMERROR;
	if (unz_last_read!=file)
	{
		/* another zipfile: what the cache holds is not this one's */
		unz_cache_start = 0;
		unz_cache_end = 0;
		unz_pos = 0;
	}
	unz_last_read = file;
	s=(unz_s*)file;
    pfile_in_zip_read_info=s->pfile_in_zip_read;

	if (pfile_in_zip_read_info==NULL)
		return UNZ_PARAMERROR;


	if ((pfile_in_zip_read_info->read_buffer == NULL))
		return UNZ_END_OF_LIST_OF_FILE;
	if (len==0)
		return 0;

	pfile_in_zip_read_info->stream.next_out = (Bytef*)buf;

	pfile_in_zip_read_info->stream.avail_out = (uInt)len;

	if (len>pfile_in_zip_read_info->rest_read_uncompressed)
		pfile_in_zip_read_info->stream.avail_out =
		  (uInt)pfile_in_zip_read_info->rest_read_uncompressed;

	while (pfile_in_zip_read_info->stream.avail_out>0)
	{
		if ((pfile_in_zip_read_info->stream.avail_in==0) &&
            (pfile_in_zip_read_info->rest_read_compressed>0))
		{
			uInt uReadThis = UNZ_BUFSIZE;
			if (pfile_in_zip_read_info->rest_read_compressed<uReadThis)
				uReadThis = (uInt)pfile_in_zip_read_info->rest_read_compressed;
			if (uReadThis == 0)
				return UNZ_EOF;
			if (unz_seek(pfile_in_zip_read_info->file,
                      pfile_in_zip_read_info->pos_in_zipfile +
                         pfile_in_zip_read_info->byte_before_the_zipfile,SEEK_SET)==0)
				return UNZ_ERRNO;
			if (unz_read(pfile_in_zip_read_info->file,
                      pfile_in_zip_read_info->read_buffer,uReadThis,0)<0)
				return UNZ_ERRNO;
			pfile_in_zip_read_info->pos_in_zipfile += uReadThis;

			pfile_in_zip_read_info->rest_read_compressed-=uReadThis;

			pfile_in_zip_read_info->stream.next_in =
                (Bytef*)pfile_in_zip_read_info->read_buffer;
			pfile_in_zip_read_info->stream.avail_in = (uInt)uReadThis;
		}

		if (pfile_in_zip_read_info->compression_method==0)
		{
			uInt uDoCopy,i ;
			if (pfile_in_zip_read_info->stream.avail_out <
                            pfile_in_zip_read_info->stream.avail_in)
				uDoCopy = pfile_in_zip_read_info->stream.avail_out ;
			else
				uDoCopy = pfile_in_zip_read_info->stream.avail_in ;

			for (i=0;i<uDoCopy;i++)
				*(pfile_in_zip_read_info->stream.next_out+i) =
                        *(pfile_in_zip_read_info->stream.next_in+i);

			pfile_in_zip_read_info->rest_read_uncompressed-=uDoCopy;
			pfile_in_zip_read_info->stream.avail_in -= uDoCopy;
			pfile_in_zip_read_info->stream.avail_out -= uDoCopy;
			pfile_in_zip_read_info->stream.next_out += uDoCopy;
			pfile_in_zip_read_info->stream.next_in += uDoCopy;
            pfile_in_zip_read_info->stream.total_out += uDoCopy;
			iRead += uDoCopy;
		}
		else
		{
			uLong uTotalOutBefore,uTotalOutAfter;
			uLong uOutThis;
			int flush=Z_SYNC_FLUSH;

			uTotalOutBefore = pfile_in_zip_read_info->stream.total_out;

			/*
			if ((pfile_in_zip_read_info->rest_read_uncompressed ==
			         pfile_in_zip_read_info->stream.avail_out) &&
				(pfile_in_zip_read_info->rest_read_compressed == 0))
				flush = Z_FINISH;
			*/
			err=inflate(&pfile_in_zip_read_info->stream,flush);

			uTotalOutAfter = pfile_in_zip_read_info->stream.total_out;
			uOutThis = uTotalOutAfter-uTotalOutBefore;

			pfile_in_zip_read_info->rest_read_uncompressed -=
                uOutThis;

			iRead += (uInt)(uTotalOutAfter - uTotalOutBefore);

			if (err==Z_STREAM_END)
				return (iRead==0) ? UNZ_EOF : iRead;
			if (err!=Z_OK)
				break;
		}
	}

	if (err==Z_OK)
		return iRead;
	return err;
}


/*
  Close the file in zip opened with unzipOpenCurrentFile
*/
extern int ZEXPORT unzCloseCurrentFile (file)
	unzFile file;
{
	int err=UNZ_OK;

	unz_s* s;
	file_in_zip_read_info_s* pfile_in_zip_read_info;
	if (file==NULL)
		return UNZ_PARAMERROR;
	s=(unz_s*)file;
    pfile_in_zip_read_info=s->pfile_in_zip_read;

	if (pfile_in_zip_read_info==NULL)
		return UNZ_PARAMERROR;


	TRYFREE(pfile_in_zip_read_info->read_buffer);
	pfile_in_zip_read_info->read_buffer = NULL;
	if (pfile_in_zip_read_info->stream_initialised)
		inflateEnd(&pfile_in_zip_read_info->stream);

	pfile_in_zip_read_info->stream_initialised = 0;
	TRYFREE(pfile_in_zip_read_info);

    s->pfile_in_zip_read=NULL;

	return err;
}


/*
  The offset of the start of the central directory of the zipfile.
*/
extern uLong ZEXPORT unzGetOffsetCentralDir (file)
	unzFile file;
{
	unz_s* s;
	s=(unz_s*)file;
	return s->offset_central_dir;
}
