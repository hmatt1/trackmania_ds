typedef unsigned char Byte;
typedef unsigned int uInt;
typedef unsigned long uLong;
typedef Byte Bytef;
typedef char charf;
typedef int intf;
typedef uInt uIntf;
typedef uLong uLongf;
typedef void const *voidpc;
typedef void *voidpf;
typedef void *voidp;
typedef voidpf (*alloc_func) (voidpf opaque, uInt items, uInt size) ;
typedef void (*free_func) (voidpf opaque, voidpf address) ;
struct internal_state;
typedef struct z_stream_s {
Bytef *next_in;
uInt avail_in;
uLong total_in;
Bytef *next_out;
uInt avail_out;
uLong total_out;
char *msg;
struct internal_state *state;
alloc_func zalloc;
free_func zfree;
voidpf opaque;
int data_type;
uLong adler;
uLong reserved;
} z_stream;
typedef z_stream *z_streamp;
extern const char * zlibVersion (void) ;
extern int deflate (z_streamp strm, int flush) ;
extern int deflateEnd (z_streamp strm) ;
extern int inflate (z_streamp strm, int flush) ;
extern int inflateEnd (z_streamp strm) ;
extern int deflateSetDictionary (z_streamp strm, const Bytef *dictionary, uInt dictLength) ;
extern int deflateCopy (z_streamp dest, z_streamp source) ;
extern int deflateReset (z_streamp strm) ;
extern int deflateParams (z_streamp strm, int level, int strategy) ;
extern uLong deflateBound (z_streamp strm, uLong sourceLen) ;
extern int deflatePrime (z_streamp strm, int bits, int value) ;
extern int inflateSetDictionary (z_streamp strm, const Bytef *dictionary, uInt dictLength) ;
extern int inflateSync (z_streamp strm) ;
extern int inflateCopy (z_streamp dest, z_streamp source) ;
extern int inflateReset (z_streamp strm) ;
typedef unsigned (*in_func) (void *, unsigned char * *) ;
typedef int (*out_func) (void *, unsigned char *, unsigned) ;
extern int inflateBack (z_stream *strm, in_func in, void *in_desc, out_func out, void *out_desc) ;
extern int inflateBackEnd (z_stream *strm) ;
extern uLong zlibCompileFlags (void) ;
extern int compress (Bytef *dest, uLongf *destLen, const Bytef *source, uLong sourceLen) ;
extern int compress2 (Bytef *dest, uLongf *destLen, const Bytef *source, uLong sourceLen, int level) ;
extern uLong compressBound (uLong sourceLen) ;
extern int uncompress (Bytef *dest, uLongf *destLen, const Bytef *source, uLong sourceLen) ;
typedef voidp gzFile;
extern gzFile gzopen (const char *path, const char *mode) ;
extern gzFile gzdopen (int fd, const char *mode) ;
extern int gzsetparams (gzFile file, int level, int strategy) ;
extern int gzread (gzFile file, voidp buf, unsigned len) ;
extern int gzwrite (gzFile file, voidpc buf, unsigned len) ;
extern int gzprintf (gzFile file, const char *format, ...) ;
extern int gzputs (gzFile file, const char *s) ;
extern char * gzgets (gzFile file, char *buf, int len) ;
extern int gzputc (gzFile file, int c) ;
extern int gzgetc (gzFile file) ;
extern int gzungetc (int c, gzFile file) ;
extern int gzflush (gzFile file, int flush) ;
extern long gzseek (gzFile file, long offset, int whence) ;
extern int gzrewind (gzFile file) ;
extern long gztell (gzFile file) ;
extern int gzeof (gzFile file) ;
extern int gzclose (gzFile file) ;
extern const char * gzerror (gzFile file, int *errnum) ;
extern void gzclearerr (gzFile file) ;
extern uLong adler32 (uLong adler, const Bytef *buf, uInt len) ;
extern uLong crc32 (uLong crc, const Bytef *buf, uInt len) ;
extern int deflateInit_ (z_streamp strm, int level, const char *version, int stream_size) ;
extern int inflateInit_ (z_streamp strm, const char *version, int stream_size) ;
extern int deflateInit2_ (z_streamp strm, int level, int method, int windowBits, int memLevel, int strategy, const char *version, int stream_size) ;
extern int inflateInit2_ (z_streamp strm, int windowBits, const char *version, int stream_size) ;
extern int inflateBackInit_ (z_stream *strm, int windowBits, unsigned char *window, const char *version, int stream_size) ;
extern const char * zError (int) ;
extern int inflateSyncPoint (z_streamp z) ;
extern const uLongf * get_crc_table (void) ;
typedef unsigned int size_t;
typedef unsigned short wchar_t;
typedef wchar_t wint_t;
typedef wchar_t wctype_t;
typedef int mbstate_t;
typedef wchar_t Wint_t;
typedef int ptrdiff_t;
char * __strerror(int, char *) __attribute__((nothrow)) ;
void * __memrchr(const void *, int, size_t) __attribute__((nothrow)) ;
void * memset(void *, int, size_t) __attribute__((nothrow)) ;
int memcmp(const void *, const void *, size_t) __attribute__((nothrow)) ;
void * memcpy(void * , const void * , size_t) __attribute__((nothrow)) ;
void * memmove(void *, const void *, size_t) __attribute__((nothrow)) ;
size_t strlen(const char *) __attribute__((nothrow)) ;
char * strcpy(char * , const char * ) __attribute__((nothrow)) ;
char * strncpy(char * , const char * , size_t) __attribute__((nothrow)) ;
char * strcat(char * , const char * ) __attribute__((nothrow)) ;
char * strncat(char * , const char * , size_t) __attribute__((nothrow)) ;
int strcmp(const char *, const char *) __attribute__((nothrow)) ;
int strncmp(const char *, const char *, size_t) __attribute__((nothrow)) ;
int strcoll(const char *, const char *) __attribute__((nothrow)) ;
size_t strxfrm(char * , const char * , size_t) __attribute__((nothrow)) ;
void * memchr(const void *, int, size_t) __attribute__((nothrow)) ;
char * strchr(const char *, int) __attribute__((nothrow)) ;
char * strpbrk(const char *, const char *) __attribute__((nothrow)) ;
char * strrchr(const char *, int) __attribute__((nothrow)) ;
char * strstr(const char * , const char *) __attribute__((nothrow)) ;
size_t strspn(const char *, const char *) __attribute__((nothrow)) ;
size_t strcspn(const char *, const char *) __attribute__((nothrow)) ;
char * strtok(char * , const char * ) __attribute__((nothrow)) ;
char * strerror(int) __attribute__((nothrow)) ;
typedef struct
{
int quot;
int rem;
} div_t;
typedef struct
{
long quot;
long rem;
} ldiv_t;
typedef struct
{
long long quot;
long long rem;
} lldiv_t;
double atof(const char *) __attribute__((nothrow)) ;
double strtod(const char * , char ** ) __attribute__((nothrow)) ;
long double strtold(const char * , char ** ) __attribute__((nothrow)) ;
float strtof(const char * , char ** ) __attribute__((nothrow)) ;
int atoi(const char *) __attribute__((nothrow)) ;
long atol(const char *) __attribute__((nothrow)) ;
long long atoll(const char *) __attribute__((nothrow)) ;
long strtol(const char * , char ** , int) __attribute__((nothrow)) ;
unsigned long strtoul(const char * , char ** , int) __attribute__((nothrow)) ;
long long strtoll(const char * , char ** , int) __attribute__((nothrow)) ;
unsigned long long strtoull(const char * , char ** , int) __attribute__((nothrow)) ;
int rand(void) __attribute__((nothrow)) ;
void srand(unsigned int) __attribute__((nothrow)) ;
void * calloc(size_t , size_t) __attribute__((nothrow)) ;
void free(void *) __attribute__((nothrow)) ;
void * malloc(size_t) __attribute__((nothrow)) ;
void * realloc(void *, size_t) __attribute__((nothrow)) ;
size_t __msize(void *) __attribute__((nothrow)) ;
size_t __allocate_size (void*) __attribute__((nothrow)) ;
void* __allocate (size_t, size_t*) __attribute__((nothrow)) ;
int __allocate_resize (void*, size_t, size_t*) __attribute__((nothrow)) ;
int __allocate_expand (void*, size_t, size_t, size_t*) __attribute__((nothrow)) ;
void abort(void) __attribute__((nothrow)) ;
int atexit(void ( *func)(void)) __attribute__((nothrow)) ;
void exit(int);
void _Exit(int) __attribute__((nothrow)) ;
char * getenv(const char *) __attribute__((nothrow)) ;
int system(const char *) __attribute__((nothrow)) ;
typedef int (*_compare_function)(const void*, const void*);
void * bsearch(const void *, const void *, size_t, size_t, _compare_function);
void qsort(void *, size_t, size_t, _compare_function);
int abs(int) __attribute__((nothrow)) ;
long labs(long) __attribute__((nothrow)) ;
long long llabs(long long) __attribute__((nothrow)) ;
div_t div(int,int) __attribute__((nothrow)) ;
ldiv_t ldiv(long,long) __attribute__((nothrow)) ;
lldiv_t lldiv(long long,long long) __attribute__((nothrow)) ;
int mblen(const char *, size_t) __attribute__((nothrow)) ;
int mbtowc(wchar_t * , const char * , size_t) __attribute__((nothrow)) ;
int wctomb(char *, wchar_t) __attribute__((nothrow)) ;
size_t mbstowcs(wchar_t * , const char * , size_t) __attribute__((nothrow)) ;
size_t wcstombs(char * , const wchar_t * , size_t) __attribute__((nothrow)) ;
extern int errno;
typedef unsigned char uch;
typedef uch uchf;
typedef unsigned short ush;
typedef ush ushf;
typedef unsigned long ulg;
extern const char * const z_errmsg[10];
voidpf zcalloc (voidpf opaque, unsigned items, unsigned size) ;
void zcfree (voidpf opaque, voidpf ptr) ;
typedef struct ct_data_s {
union {
ush freq;
ush code;
} fc;
union {
ush dad;
ush len;
} dl;
} ct_data;
typedef struct static_tree_desc_s static_tree_desc;
typedef struct tree_desc_s {
ct_data *dyn_tree;
int max_code;
static_tree_desc *stat_desc;
} tree_desc;
typedef ush Pos;
typedef Pos Posf;
typedef unsigned IPos;
typedef struct internal_state {
z_streamp strm;
int status;
Bytef *pending_buf;
ulg pending_buf_size;
Bytef *pending_out;
int pending;
int wrap;
Byte method;
int last_flush;
uInt w_size;
uInt w_bits;
uInt w_mask;
Bytef *window;
ulg window_size;
Posf *prev;
Posf *head;
uInt ins_h;
uInt hash_size;
uInt hash_bits;
uInt hash_mask;
uInt hash_shift;
long block_start;
uInt match_length;
IPos prev_match;
int match_available;
uInt strstart;
uInt match_start;
uInt lookahead;
uInt prev_length;
uInt max_chain_length;
uInt max_lazy_match;
int level;
int strategy;
uInt good_match;
int nice_match;
struct ct_data_s dyn_ltree[(2*(256+1+29)+1) ];
struct ct_data_s dyn_dtree[2*30 +1];
struct ct_data_s bl_tree[2*19 +1];
struct tree_desc_s l_desc;
struct tree_desc_s d_desc;
struct tree_desc_s bl_desc;
ush bl_count[15 +1];
int heap[2*(256+1+29) +1];
int heap_len;
int heap_max;
uch depth[2*(256+1+29) +1];
uchf *l_buf;
uInt lit_bufsize;
uInt last_lit;
ushf *d_buf;
ulg opt_len;
ulg static_len;
uInt matches;
int last_eob_len;
ush bi_buf;
int bi_valid;
} deflate_state;
void _tr_init (deflate_state *s) ;
int _tr_tally (deflate_state *s, unsigned dist, unsigned lc) ;
void _tr_flush_block (deflate_state *s, charf *buf, ulg stored_len, int eof) ;
void _tr_align (deflate_state *s) ;
void _tr_stored_block (deflate_state *s, charf *buf, ulg stored_len, int eof) ;
extern const uch _length_code[];
extern const uch _dist_code[];
typedef struct {
unsigned char op;
unsigned char bits;
unsigned short val;
} code;
typedef enum {
CODES,
LENS,
DISTS
} codetype;
extern int inflate_table (codetype type, unsigned short *lens, unsigned codes, code * *table, unsigned *bits, unsigned short *work) ;
typedef enum {
HEAD,
DICTID,
DICT,
TYPE,
TYPEDO,
STORED,
COPY,
TABLE,
LENLENS,
CODELENS,
LEN,
LENEXT,
DIST,
DISTEXT,
MATCH,
LIT,
CHECK,
DONE,
BAD,
MEM,
SYNC
} inflate_mode;
struct inflate_state {
inflate_mode mode;
int last;
int wrap;
int havedict;
int flags;
unsigned long check;
unsigned long total;
unsigned wbits;
unsigned wsize;
unsigned whave;
unsigned write;
unsigned char *window;
unsigned long hold;
unsigned bits;
unsigned length;
unsigned offset;
unsigned extra;
code const *lencode;
code const *distcode;
unsigned lenbits;
unsigned distbits;
unsigned ncode;
unsigned nlen;
unsigned ndist;
unsigned have;
code *next;
unsigned short lens[320];
unsigned short work[288];
code codes[1440 ];
};
typedef voidp unzFile;
typedef struct unz_global_info_s
{
uLong number_entry;
uLong size_comment;
} unz_global_info;
typedef struct unz_file_info_s
{
uLong flag;
unsigned short compression_method;
uLong compressed_size;
uLong uncompressed_size;
uLong size_variable;
} unz_file_info;
extern unzFile unzOpen (const char *path) ;
extern unzFile unzOpenCopy (void) ;
extern int unzClose (unzFile file) ;
extern int unzCloseCopy (unzFile file) ;
extern int unzGetCurrentFileInfoMy (unzFile file, unz_file_info *pfile_info, char *szFileName, uLong fileNameBufferSize, void *extraField, uLong extraFieldBufferSize, char *szComment, uLong commentBufferSize, uLong *poffset_curfile) ;
extern int unzLocateFileMy (unzFile file, uLong pos_in_central_dir, uLong num_file) ;
extern int unzOpenCurrentFile (unzFile file) ;
extern int unzCloseCurrentFile (unzFile file) ;
extern int unzReadCurrentFile (unzFile file, voidp buf, unsigned len) ;
extern uLong unzGetOffsetCentralDir (unzFile file) ;
