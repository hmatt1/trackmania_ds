typedef unsigned int size_t;
typedef char * va_list;
typedef unsigned short wchar_t;
typedef wchar_t wint_t;
typedef wchar_t wctype_t;
typedef int mbstate_t;
typedef wchar_t Wint_t;
enum __file_kinds
{
__closed_file,
__disk_file,
__console_file,
__unavailable_file
};
enum __open_modes
{
__must_exist,
__create_if_necessary,
__create_or_truncate
};
enum __file_orientation
{
__unoriented,
__char_oriented,
__wide_oriented
};
enum __io_modes
{
__read = 1,
__write = 2,
__read_write = 3,
__append = 4
};
typedef struct
{
unsigned int open_mode : 2;
unsigned int io_mode : 3;
unsigned int buffer_mode : 2;
unsigned int file_kind : 3;
unsigned int file_orientation : 2;
unsigned int binary_io : 1;
} __file_modes;
enum __io_states
{
__neutral,
__writing,
__reading,
__rereading
};
typedef struct
{
unsigned int io_state : 3;
unsigned int free_buffer : 1;
unsigned char eof;
unsigned char error;
} __file_state;
typedef unsigned long __file_handle;
typedef unsigned long fpos_t;
typedef struct _FILE FILE;
enum __io_results
{
__no_io_error,
__io_error,
__io_EOF
};
typedef void * __ref_con;
typedef void (* __idle_proc) (void);
typedef int (* __pos_proc) (__file_handle file, fpos_t * position, int mode, __ref_con ref_con);
typedef int (* __io_proc) (__file_handle file, unsigned char * buff, size_t * count, __ref_con ref_con);
typedef int (* __close_proc) (__file_handle file);
struct _FILE
{
__file_handle handle;
__file_modes mode;
__file_state state;
unsigned char char_buffer;
unsigned char char_buffer_overflow;
unsigned char ungetc_buffer[2 ];
wchar_t ungetwc_buffer[2 ];
unsigned long position;
unsigned char * buffer;
unsigned long buffer_size;
unsigned char * buffer_ptr;
unsigned long buffer_len;
unsigned long buffer_alignment;
unsigned long saved_buffer_len;
unsigned long buffer_pos;
__pos_proc position_proc;
__io_proc read_proc;
__io_proc write_proc;
__close_proc close_proc;
__ref_con ref_con;
};
extern FILE __files[];
size_t __fread(void *, size_t, size_t, FILE *) __attribute__((nothrow)) ;
size_t __fwrite(const void *, size_t, size_t, FILE *) __attribute__((nothrow)) ;
fpos_t _ftell(FILE * ) __attribute__((nothrow)) ;
int _fseek(FILE *, fpos_t, int) __attribute__((nothrow)) ;
int __get_char(FILE *) __attribute__((nothrow)) ;
int __put_char(int, FILE *) __attribute__((nothrow)) ;
int __fwide(FILE *, int) __attribute__((nothrow)) ;
int __FileRead(void *, int, int) __attribute__((nothrow)) ;
int __ungetc(int, FILE *) __attribute__((nothrow)) ;
wchar_t __getwc(FILE *) __attribute__((nothrow)) ;
wchar_t __fgetwc(FILE *) __attribute__((nothrow)) ;
wchar_t __getwchar(void) __attribute__((nothrow)) ;
wchar_t __ungetwc(wchar_t, FILE *) __attribute__((nothrow)) ;
void * __wFileWrite(void *, const wchar_t *, size_t) __attribute__((nothrow)) ;
wint_t __wFileRead(void *, wint_t, int) __attribute__((nothrow)) ;
void __set_ref_con(FILE *, __ref_con ref_con) __attribute__((nothrow)) ;
void __set_idle_proc(FILE *, __idle_proc idle_proc) __attribute__((nothrow)) ;
typedef struct
{
char * CharStr;
size_t MaxCharCount;
size_t CharsWritten;
} __OutStrCtrl;
typedef struct
{
char * NextChar;
int NullCharDetected;
} __InStrCtrl;
size_t __fwrite(const void *, size_t , size_t , FILE *) __attribute__((nothrow)) ;
void * __FileWrite(void *, const char *, size_t) __attribute__((nothrow)) ;
void * __StringWrite(void *, const char *, size_t) __attribute__((nothrow)) ;
int __StringRead(void *, int, int) __attribute__((nothrow)) ;
enum __ReadProcActions
{
__GetAChar,
__UngetAChar,
__TestForError
};
typedef struct
{
wchar_t * wCharStr;
size_t MaxCharCount;
size_t CharsWritten;
} __wOutStrCtrl;
typedef struct
{
wchar_t * wNextChar;
int wNullCharDetected;
} __wInStrCtrl;
enum __WReadProcActions
{
__GetAwChar,
__UngetAwChar,
__TestForwcsError
};
void * __wStringWrite(void *, const wchar_t *, size_t) __attribute__((nothrow)) ;
wint_t __wStringRead(void *, wint_t, int) __attribute__((nothrow)) ;
void setbuf(FILE * , char * ) __attribute__((nothrow)) ;
int setvbuf(FILE * , char * , int, size_t) __attribute__((nothrow)) ;
int fclose(FILE *) __attribute__((nothrow)) ;
int fflush(FILE *) __attribute__((nothrow)) ;
int fscanf(FILE * , const char * , ...) __attribute__((nothrow)) ;
int scanf(const char * , ...) __attribute__((nothrow)) ;
int sprintf(char * , const char * , ...) __attribute__((nothrow)) ;
int snprintf(char * , size_t, const char * , ...) __attribute__((nothrow)) ;
int sscanf(const char * , const char * , ...) __attribute__((nothrow)) ;
int vfscanf(FILE * , const char * , va_list) __attribute__((nothrow)) ;
int vsscanf(const char * , const char * , va_list) __attribute__((nothrow)) ;
int vscanf(const char * , va_list) __attribute__((nothrow)) ;
int vfprintf(FILE * , const char * , va_list) __attribute__((nothrow)) ;
int vprintf(const char * , va_list) __attribute__((nothrow)) ;
int vsprintf(char * , const char * , va_list) __attribute__((nothrow)) ;
int vsnprintf(char * , size_t, const char * , va_list) __attribute__((nothrow)) ;
int fgetc(FILE *) __attribute__((nothrow)) ;
char * fgets(char * , int, FILE * ) __attribute__((nothrow)) ;
int fputc(int, FILE *) __attribute__((nothrow)) ;
int fputs(const char * , FILE * ) __attribute__((nothrow)) ;
char * gets(char *) __attribute__((nothrow)) ;
int puts(const char *) __attribute__((nothrow)) ;
int ungetc(int, FILE *) __attribute__((nothrow)) ;
size_t fread(void * , size_t, size_t, FILE * ) __attribute__((nothrow)) ;
size_t fwrite(const void * , size_t, size_t, FILE * ) __attribute__((nothrow)) ;
int fgetpos(FILE * , fpos_t * ) __attribute__((nothrow)) ;
long ftell(FILE *) __attribute__((nothrow)) ;
int fsetpos(FILE *, const fpos_t *) __attribute__((nothrow)) ;
int fseek(FILE *, long, int) __attribute__((nothrow)) ;
void rewind(FILE *) __attribute__((nothrow)) ;
void clearerr(FILE *) __attribute__((nothrow)) ;
int printf(const char * , ...) __attribute__((nothrow)) ;
int getc(FILE *);
int putc(int c, FILE *);
int getchar(void);
int putchar(int c);
int feof (FILE *);
int ferror(FILE *);
FILE *fopen(const char *, const char *);
FILE *freopen(const char *, const char *, FILE *);
FILE *tmpfile(void);
int fclose(FILE *);
int game_str2number(const char *s, char **p);
void *game_realloc(void *block, unsigned size);
void game_free(void *block);
typedef int ptrdiff_t;
typedef struct lua_State lua_State;
typedef int (*lua_CFunction) (lua_State *L);
typedef const char * (*lua_Chunkreader) (lua_State *L, void *ud, size_t *sz);
typedef int (*lua_Chunkwriter) (lua_State *L, const void* p,
size_t sz, void* ud);
typedef int lua_Number;
extern lua_State *lua_open (void);
extern void lua_close (lua_State *L);
extern lua_State *lua_newthread (lua_State *L);
extern lua_CFunction lua_atpanic (lua_State *L, lua_CFunction panicf);
extern int lua_gettop (lua_State *L);
extern void lua_settop (lua_State *L, int idx);
extern void lua_pushvalue (lua_State *L, int idx);
extern void lua_remove (lua_State *L, int idx);
extern void lua_insert (lua_State *L, int idx);
extern void lua_replace (lua_State *L, int idx);
extern int lua_checkstack (lua_State *L, int sz);
extern void lua_xmove (lua_State *from, lua_State *to, int n);
extern int lua_isnumber (lua_State *L, int idx);
extern int lua_isstring (lua_State *L, int idx);
extern int lua_iscfunction (lua_State *L, int idx);
extern int lua_isuserdata (lua_State *L, int idx);
extern int lua_type (lua_State *L, int idx);
extern const char *lua_typename (lua_State *L, int tp);
extern int lua_equal (lua_State *L, int idx1, int idx2);
extern int lua_rawequal (lua_State *L, int idx1, int idx2);
extern int lua_lessthan (lua_State *L, int idx1, int idx2);
extern lua_Number lua_tonumber (lua_State *L, int idx);
extern int lua_toboolean (lua_State *L, int idx);
extern const char *lua_tostring (lua_State *L, int idx);
extern size_t lua_strlen (lua_State *L, int idx);
extern lua_CFunction lua_tocfunction (lua_State *L, int idx);
extern void *lua_touserdata (lua_State *L, int idx);
extern lua_State *lua_tothread (lua_State *L, int idx);
extern const void *lua_topointer (lua_State *L, int idx);
extern void lua_pushnil (lua_State *L);
extern void lua_pushnumber (lua_State *L, lua_Number n);
extern void lua_pushlstring (lua_State *L, const char *s, size_t l);
extern void lua_pushstring (lua_State *L, const char *s);
extern const char *lua_pushvfstring (lua_State *L, const char *fmt,
va_list argp);
extern const char *lua_pushfstring (lua_State *L, const char *fmt, ...);
extern void lua_pushcclosure (lua_State *L, lua_CFunction fn, int n);
extern void lua_pushboolean (lua_State *L, int b);
extern void lua_pushlightuserdata (lua_State *L, void *p);
extern void lua_gettable (lua_State *L, int idx);
extern void lua_rawget (lua_State *L, int idx);
extern void lua_rawgeti (lua_State *L, int idx, int n);
extern void lua_newtable (lua_State *L);
extern void *lua_newuserdata (lua_State *L, size_t sz);
extern int lua_getmetatable (lua_State *L, int objindex);
extern void lua_getfenv (lua_State *L, int idx);
extern void lua_settable (lua_State *L, int idx);
extern void lua_rawset (lua_State *L, int idx);
extern void lua_rawseti (lua_State *L, int idx, int n);
extern int lua_setmetatable (lua_State *L, int objindex);
extern int lua_setfenv (lua_State *L, int idx);
extern void lua_call (lua_State *L, int nargs, int nresults);
extern int lua_pcall (lua_State *L, int nargs, int nresults, int errfunc);
extern int lua_cpcall (lua_State *L, lua_CFunction func, void *ud);
extern int lua_load (lua_State *L, lua_Chunkreader reader, void *dt,
const char *chunkname);
extern int lua_dump (lua_State *L, lua_Chunkwriter writer, void *data);
extern int lua_yield (lua_State *L, int nresults);
extern int lua_resume (lua_State *L, int narg);
extern int lua_getgcthreshold (lua_State *L);
extern int lua_getgccount (lua_State *L);
extern void lua_setgcthreshold (lua_State *L, int newthreshold);
extern const char *lua_version (void);
extern int lua_error (lua_State *L);
extern int lua_next (lua_State *L, int idx);
extern void lua_concat (lua_State *L, int n);
extern int lua_pushupvalues (lua_State *L);
typedef struct lua_Debug lua_Debug;
typedef void (*lua_Hook) (lua_State *L, lua_Debug *ar);
extern int lua_getstack (lua_State *L, int level, lua_Debug *ar);
extern int lua_getinfo (lua_State *L, const char *what, lua_Debug *ar);
extern const char *lua_getlocal (lua_State *L, const lua_Debug *ar, int n);
extern const char *lua_setlocal (lua_State *L, const lua_Debug *ar, int n);
extern const char *lua_getupvalue (lua_State *L, int funcindex, int n);
extern const char *lua_setupvalue (lua_State *L, int funcindex, int n);
extern int lua_sethook (lua_State *L, lua_Hook func, int mask, int count);
extern lua_Hook lua_gethook (lua_State *L);
extern int lua_gethookmask (lua_State *L);
extern int lua_gethookcount (lua_State *L);
struct lua_Debug {
int event;
const char *name;
const char *namewhat;
const char *what;
const char *source;
int currentline;
int nups;
int linedefined;
char short_src[60 ];
int i_ci;
};
typedef struct luaL_reg {
const char *name;
lua_CFunction func;
} luaL_reg;
extern void luaL_openlib (lua_State *L, const char *libname,
const luaL_reg *l, int nup);
extern int luaL_getmetafield (lua_State *L, int obj, const char *e);
extern int luaL_callmeta (lua_State *L, int obj, const char *e);
extern int luaL_typerror (lua_State *L, int narg, const char *tname);
extern int luaL_argerror (lua_State *L, int numarg, const char *extramsg);
extern const char *luaL_checklstring (lua_State *L, int numArg, size_t *l);
extern const char *luaL_optlstring (lua_State *L, int numArg,
const char *def, size_t *l);
extern lua_Number luaL_checknumber (lua_State *L, int numArg);
extern lua_Number luaL_optnumber (lua_State *L, int nArg, lua_Number def);
extern void luaL_checkstack (lua_State *L, int sz, const char *msg);
extern void luaL_checktype (lua_State *L, int narg, int t);
extern void luaL_checkany (lua_State *L, int narg);
extern int luaL_newmetatable (lua_State *L, const char *tname);
extern void luaL_getmetatable (lua_State *L, const char *tname);
extern void *luaL_checkudata (lua_State *L, int ud, const char *tname);
extern void luaL_where (lua_State *L, int lvl);
extern int luaL_error (lua_State *L, const char *fmt, ...);
extern int luaL_findstring (const char *st, const char *const lst[]);
extern int luaL_ref (lua_State *L, int t);
extern void luaL_unref (lua_State *L, int t, int ref);
extern int luaL_getn (lua_State *L, int t);
extern void luaL_setn (lua_State *L, int t, int n);
extern int luaL_loadfile (lua_State *L, const char *filename);
extern int luaL_loadbuffer (lua_State *L, const char *buff, size_t sz,
const char *name);
typedef struct luaL_Buffer {
char *p;
int lvl;
lua_State *L;
char buffer[4096 ];
} luaL_Buffer;
extern void luaL_buffinit (lua_State *L, luaL_Buffer *B);
extern char *luaL_prepbuffer (luaL_Buffer *B);
extern void luaL_addlstring (luaL_Buffer *B, const char *s, size_t l);
extern void luaL_addstring (luaL_Buffer *B, const char *s);
extern void luaL_addvalue (luaL_Buffer *B);
extern void luaL_pushresult (luaL_Buffer *B);
extern int lua_dofile (lua_State *L, const char *filename);
extern int lua_dostring (lua_State *L, const char *str);
extern int lua_dobuffer (lua_State *L, const char *buff, size_t sz,
const char *n);
extern int luaopen_base (lua_State *L);
extern int luaopen_table (lua_State *L);
extern int luaopen_io (lua_State *L);
extern int luaopen_string (lua_State *L);
extern int luaopen_math (lua_State *L);
extern int luaopen_debug (lua_State *L);
extern int luaopen_loadlib (lua_State *L);
typedef unsigned int lu_hash;
typedef int ls_hash;
typedef unsigned long lu_mem;
typedef long ls_nstr;
typedef unsigned char lu_byte;
typedef union { double u; void *s; long l; } L_Umaxalign;
typedef double l_uacNumber;
typedef unsigned long Instruction;
typedef union GCObject GCObject;
typedef struct GCheader {
GCObject *next; lu_byte tt; lu_byte marked ;
} GCheader;
typedef union {
GCObject *gc;
void *p;
lua_Number n;
int b;
} Value;
typedef struct lua_TObject {
int tt;
Value value;
} TObject;
typedef TObject *StkId;
typedef union TString {
L_Umaxalign dummy;
struct {
GCObject *next; lu_byte tt; lu_byte marked ;
lu_byte reserved;
lu_hash hash;
size_t len;
} tsv;
} TString;
typedef union Udata {
L_Umaxalign dummy;
struct {
GCObject *next; lu_byte tt; lu_byte marked ;
struct Table *metatable;
size_t len;
} uv;
} Udata;
typedef struct Proto {
GCObject *next; lu_byte tt; lu_byte marked ;
TObject *k;
Instruction *code;
struct Proto **p;
int *lineinfo;
struct LocVar *locvars;
TString **upvalues;
TString *source;
int sizeupvalues;
int sizek;
int sizecode;
int sizelineinfo;
int sizep;
int sizelocvars;
int lineDefined;
GCObject *gclist;
lu_byte nups;
lu_byte numparams;
lu_byte is_vararg;
lu_byte maxstacksize;
} Proto;
typedef struct LocVar {
TString *varname;
int startpc;
int endpc;
} LocVar;
typedef struct UpVal {
GCObject *next; lu_byte tt; lu_byte marked ;
TObject *v;
TObject value;
} UpVal;
typedef struct CClosure {
GCObject *next; lu_byte tt; lu_byte marked; lu_byte isC; lu_byte nupvalues; GCObject *gclist ;
lua_CFunction f;
TObject upvalue[1];
} CClosure;
typedef struct LClosure {
GCObject *next; lu_byte tt; lu_byte marked; lu_byte isC; lu_byte nupvalues; GCObject *gclist ;
struct Proto *p;
TObject g;
UpVal *upvals[1];
} LClosure;
typedef union Closure {
CClosure c;
LClosure l;
} Closure;
typedef struct Node {
TObject i_key;
TObject i_val;
struct Node *next;
} Node;
typedef struct Table {
GCObject *next; lu_byte tt; lu_byte marked ;
lu_byte flags;
lu_byte lsizenode;
struct Table *metatable;
TObject *array;
Node *node;
Node *firstfree;
GCObject *gclist;
int sizearray;
} Table;
extern const TObject luaO_nilobject;
int luaO_log2 (unsigned int x);
int luaO_int2fb (unsigned int x);
int luaO_rawequalObj (const TObject *t1, const TObject *t2);
int luaO_str2d (const char *s, lua_Number *result);
const char *luaO_pushvfstring (lua_State *L, const char *fmt, va_list argp);
const char *luaO_pushfstring (lua_State *L, const char *fmt, ...);
void luaO_chunkid (char *out, const char *source, int len);
void luaA_pushobject (lua_State *L, const TObject *o);
typedef struct Zio ZIO;
void luaZ_init (ZIO *z, lua_Chunkreader reader, void *data, const char *name);
size_t luaZ_read (ZIO* z, void* b, size_t n);
int luaZ_lookahead (ZIO *z);
typedef struct Mbuffer {
char *buffer;
size_t buffsize;
} Mbuffer;
char *luaZ_openspace (lua_State *L, Mbuffer *buff, size_t n);
struct Zio {
size_t n;
const char *p;
lua_Chunkreader reader;
void* data;
const char *name;
};
int luaZ_fill (ZIO *z);
enum RESERVED {
TK_AND = 257 , TK_BREAK,
TK_DO, TK_ELSE, TK_ELSEIF, TK_END, TK_FALSE, TK_FOR, TK_FUNCTION,
TK_IF, TK_IN, TK_LOCAL, TK_NIL, TK_NOT, TK_OR, TK_REPEAT,
TK_RETURN, TK_THEN, TK_TRUE, TK_UNTIL, TK_WHILE,
TK_NAME, TK_CONCAT, TK_DOTS, TK_EQ, TK_GE, TK_LE, TK_NE, TK_NUMBER,
TK_STRING, TK_EOS
};
typedef union {
lua_Number r;
TString *ts;
} SemInfo;
typedef struct Token {
int token;
SemInfo seminfo;
} Token;
typedef struct LexState {
int current;
int linenumber;
int lastline;
Token t;
Token lookahead;
struct FuncState *fs;
struct lua_State *L;
ZIO *z;
Mbuffer *buff;
TString *source;
int nestlevel;
} LexState;
void luaX_init (lua_State *L);
void luaX_setinput (lua_State *L, LexState *LS, ZIO *z, TString *source);
int luaX_lex (LexState *LS, SemInfo *seminfo);
void luaX_checklimit (LexState *ls, int val, int limit, const char *msg);
void luaX_syntaxerror (LexState *ls, const char *s);
void luaX_errorline (LexState *ls, const char *s, const char *token, int line);
const char *luaX_token2str (LexState *ls, int token);
enum OpMode {iABC, iABx, iAsBx};
typedef enum {
OP_MOVE,
OP_LOADK,
OP_LOADBOOL,
OP_LOADNIL,
OP_GETUPVAL,
OP_GETGLOBAL,
OP_GETTABLE,
OP_SETGLOBAL,
OP_SETUPVAL,
OP_SETTABLE,
OP_NEWTABLE,
OP_SELF,
OP_ADD,
OP_SUB,
OP_MUL,
OP_DIV,
OP_POW,
OP_UNM,
OP_NOT,
OP_CONCAT,
OP_JMP,
OP_EQ,
OP_LT,
OP_LE,
OP_TEST,
OP_CALL,
OP_TAILCALL,
OP_RETURN,
OP_FORLOOP,
OP_TFORLOOP,
OP_TFORPREP,
OP_SETLIST,
OP_SETLISTO,
OP_CLOSE,
OP_CLOSURE
} OpCode;
enum OpModeMask {
OpModeBreg = 2,
OpModeBrk,
OpModeCrk,
OpModesetA,
OpModeK,
OpModeT
};
extern const lu_byte luaP_opmodes[(((int)( OP_CLOSURE+1))) ];
const TObject *luaH_getnum (Table *t, int key);
TObject *luaH_setnum (lua_State *L, Table *t, int key);
const TObject *luaH_getstr (Table *t, TString *key);
const TObject *luaH_get (Table *t, const TObject *key);
TObject *luaH_set (lua_State *L, Table *t, const TObject *key);
Table *luaH_new (lua_State *L, int narray, int lnhash);
void luaH_free (lua_State *L, Table *t);
int luaH_next (lua_State *L, Table *t, StkId key);
Node *luaH_mainposition (const Table *t, const TObject *key);
typedef enum {
VVOID,
VNIL,
VTRUE,
VFALSE,
VK,
VLOCAL,
VUPVAL,
VGLOBAL,
VINDEXED,
VJMP,
VRELOCABLE,
VNONRELOC,
VCALL
} expkind;
typedef struct expdesc {
expkind k;
int info, aux;
int t;
int f;
} expdesc;
struct BlockCnt;
typedef struct FuncState {
Proto *f;
Table *h;
struct FuncState *prev;
struct LexState *ls;
struct lua_State *L;
struct BlockCnt *bl;
int pc;
int lasttarget;
int jpc;
int freereg;
int nk;
int np;
int nlocvars;
int nactvar;
expdesc upvalues[32 ];
int actvar[200 ];
} FuncState;
Proto *luaY_parser (lua_State *L, ZIO *z, Mbuffer *buff);
typedef enum BinOpr {
OPR_ADD, OPR_SUB, OPR_MULT, OPR_DIV, OPR_POW,
OPR_CONCAT,
OPR_NE, OPR_EQ,
OPR_LT, OPR_LE, OPR_GT, OPR_GE,
OPR_AND, OPR_OR,
OPR_NOBINOPR
} BinOpr;
typedef enum UnOpr { OPR_MINUS, OPR_NOT, OPR_NOUNOPR } UnOpr;
int luaK_code (FuncState *fs, Instruction i, int line);
int luaK_codeABx (FuncState *fs, OpCode o, int A, unsigned int Bx);
int luaK_codeABC (FuncState *fs, OpCode o, int A, int B, int C);
void luaK_fixline (FuncState *fs, int line);
void luaK_nil (FuncState *fs, int from, int n);
void luaK_reserveregs (FuncState *fs, int n);
void luaK_checkstack (FuncState *fs, int n);
int luaK_stringK (FuncState *fs, TString *s);
int luaK_numberK (FuncState *fs, lua_Number r);
void luaK_dischargevars (FuncState *fs, expdesc *e);
int luaK_exp2anyreg (FuncState *fs, expdesc *e);
void luaK_exp2nextreg (FuncState *fs, expdesc *e);
void luaK_exp2val (FuncState *fs, expdesc *e);
int luaK_exp2RK (FuncState *fs, expdesc *e);
void luaK_self (FuncState *fs, expdesc *e, expdesc *key);
void luaK_indexed (FuncState *fs, expdesc *t, expdesc *k);
void luaK_goiftrue (FuncState *fs, expdesc *e);
void luaK_goiffalse (FuncState *fs, expdesc *e);
void luaK_storevar (FuncState *fs, expdesc *var, expdesc *e);
void luaK_setcallreturns (FuncState *fs, expdesc *var, int nresults);
int luaK_jump (FuncState *fs);
void luaK_patchlist (FuncState *fs, int list, int target);
void luaK_patchtohere (FuncState *fs, int list);
void luaK_concat (FuncState *fs, int *l1, int l2);
int luaK_getlabel (FuncState *fs);
void luaK_prefix (FuncState *fs, UnOpr op, expdesc *v);
void luaK_infix (FuncState *fs, BinOpr op, expdesc *v);
void luaK_posfix (FuncState *fs, BinOpr op, expdesc *v1, expdesc *v2);
typedef enum {
TM_INDEX,
TM_NEWINDEX,
TM_GC,
TM_MODE,
TM_EQ,
TM_ADD,
TM_SUB,
TM_MUL,
TM_DIV,
TM_POW,
TM_UNM,
TM_LT,
TM_LE,
TM_CONCAT,
TM_CALL,
TM_N
} TMS;
const TObject *luaT_gettm (Table *events, TMS event, TString *ename);
const TObject *luaT_gettmbyobj (lua_State *L, const TObject *o, TMS event);
void luaT_init (lua_State *L);
extern const char *const luaT_typenames[];
struct lua_longjmp;
typedef struct stringtable {
GCObject **hash;
ls_nstr nuse;
int size;
} stringtable;
typedef struct CallInfo {
StkId base;
StkId top;
int state;
union {
struct {
const Instruction *savedpc;
const Instruction **pc;
int tailcalls;
} l;
struct {
int dummy;
} c;
} u;
} CallInfo;
typedef struct global_State {
stringtable strt;
GCObject *rootgc;
GCObject *rootudata;
GCObject *tmudata;
Mbuffer buff;
lu_mem GCthreshold;
lu_mem nblocks;
lua_CFunction panic;
TObject _registry;
TObject _defaultmeta;
struct lua_State *mainthread;
Node dummynode[1];
TString *tmname[TM_N];
} global_State;
struct lua_State {
GCObject *next; lu_byte tt; lu_byte marked ;
StkId top;
StkId base;
global_State *l_G;
CallInfo *ci;
StkId stack_last;
StkId stack;
int stacksize;
CallInfo *end_ci;
CallInfo *base_ci;
unsigned short size_ci;
unsigned short nCcalls;
lu_byte hookmask;
lu_byte allowhook;
lu_byte hookinit;
int basehookcount;
int hookcount;
lua_Hook hook;
TObject _gt;
GCObject *openupval;
GCObject *gclist;
struct lua_longjmp *errorJmp;
ptrdiff_t errfunc;
};
union GCObject {
GCheader gch;
union TString ts;
union Udata u;
union Closure cl;
struct Table h;
struct Proto p;
struct UpVal uv;
struct lua_State th;
};
lua_State *luaE_newthread (lua_State *L);
void luaE_freethread (lua_State *L, lua_State *L1);
void luaG_inithooks (lua_State *L);
void luaG_typeerror (lua_State *L, const TObject *o, const char *opname);
void luaG_concaterror (lua_State *L, StkId p1, StkId p2);
void luaG_aritherror (lua_State *L, const TObject *p1, const TObject *p2);
int luaG_ordererror (lua_State *L, const TObject *p1, const TObject *p2);
void luaG_runerror (lua_State *L, const char *fmt, ...);
void luaG_errormsg (lua_State *L);
int luaG_checkcode (const Proto *pt);
typedef void (*Pfunc) (lua_State *L, void *ud);
void luaD_resetprotection (lua_State *L);
int luaD_protectedparser (lua_State *L, ZIO *z, int bin);
void luaD_callhook (lua_State *L, int event, int line);
StkId luaD_precall (lua_State *L, StkId func);
void luaD_call (lua_State *L, StkId func, int nResults);
int luaD_pcall (lua_State *L, Pfunc func, void *u,
ptrdiff_t oldtop, ptrdiff_t ef);
void luaD_poscall (lua_State *L, int wanted, StkId firstResult);
void luaD_reallocCI (lua_State *L, int newsize);
void luaD_reallocstack (lua_State *L, int newsize);
void luaD_growstack (lua_State *L, int n);
void luaD_throw (lua_State *L, int errcode);
int luaD_rawrunprotected (lua_State *L, Pfunc f, void *ud);
Proto *luaF_newproto (lua_State *L);
Closure *luaF_newCclosure (lua_State *L, int nelems);
Closure *luaF_newLclosure (lua_State *L, int nelems, TObject *e);
UpVal *luaF_findupval (lua_State *L, StkId level);
void luaF_close (lua_State *L, StkId level);
void luaF_freeproto (lua_State *L, Proto *f);
void luaF_freeclosure (lua_State *L, Closure *c);
const char *luaF_getlocalname (const Proto *func, int local_number, int pc);
size_t luaC_separateudata (lua_State *L);
void luaC_callGCTM (lua_State *L);
void luaC_sweep (lua_State *L, int all);
void luaC_collectgarbage (lua_State *L);
void luaC_link (lua_State *L, GCObject *o, lu_byte tt);
void *luaM_realloc (lua_State *L, void *oldblock, lu_mem oldsize, lu_mem size);
void *luaM_growaux (lua_State *L, void *block, int *size, int size_elem,
int limit, const char *errormsg);
void luaS_resize (lua_State *L, int newsize);
Udata *luaS_newudata (lua_State *L, size_t s);
void luaS_freeall (lua_State *L);
TString *luaS_newlstr (lua_State *L, const char *str, size_t l);
Proto* luaU_undump (lua_State* L, ZIO* Z, Mbuffer* buff);
int luaU_endianness (void);
void luaU_dump (lua_State* L, const Proto* Main, lua_Chunkwriter w, void* data);
void luaU_print (const Proto* Main);
int luaV_lessthan (lua_State *L, const TObject *l, const TObject *r);
int luaV_equalval (lua_State *L, const TObject *t1, const TObject *t2);
const TObject *luaV_tonumber (const TObject *obj, TObject *n);
int luaV_tostring (lua_State *L, StkId obj);
const TObject *luaV_gettable (lua_State *L, const TObject *t, TObject *key,
int loop);
void luaV_settable (lua_State *L, const TObject *t, TObject *key, StkId val);
StkId luaV_execute (lua_State *L);
void luaV_concat (lua_State *L, int total, int last);
