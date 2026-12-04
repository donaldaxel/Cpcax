
/* y0.h externals and definitions for ycc */
/* CAVEAT: The first sections MUST be updated manually from
 * ycc.c! the definitions section may be copied, the next part
 * with external declarations must be written / merged (add the
 * word extern!) and then there is a final section which is
 * specific for this file (could be included in ycc.c too, but no
 * need for that.
 */


#define BANNER   "* * * *  uCgamma v4.2  stable, static Nov 2026)  * * * *"
#define VARIETY  "Built under Linux Mint 21.1 -- gcc-2.95.2 libc.a"
#define	COMPANY  "Donald Axel            Tel.: (+45)2250 7842      * * * *"
#define STROKE   "--------------------------------------------------------"


#define AUTHOR	"Origin: Ron Cain, Dr. Dobbs Journal       1978."
#define HIST1	"i8086 PCDOS version: Caprock Systems      1982."
#define HIST2   "Changes and adaptations by Donald Axel:"
#define HIST3   "CDos + TCC linkage compatibility          1988"
#define HIST4   "TCC compatibility enhancements            1990"
#define HIST5   "GCC2/Linux 32-bit Linux integration       2001"
#define HIST6   "Hosted on Linux Mint 21.1 with gas + mold 2025"



/* 	Define system default include path in GCC2_HOME tree. */
/* 	uCgamma should be able to read env. UCGAMMA_INCLUDE_PATH. TODO */

#define deflibs	"/opt/gcc2/uC/include/"



/*	Define the symbol table parameters	*/

#define	symsiz	   92                           /* NB Ck. same as nexsym */
#define	symtbsz	66240                           /* 720 symbol entries */
#define numglbs   400				/* use 400 for globals */
#define	startglb symtab
#define	endglb	 (startglb+numglbs*symsiz)
#define	startloc (endglb+symsiz)		/* 320 local symbols */
#define	endloc	 (symtab+symtbsz-symsiz)



/*	Define symbol table entry format, align at 4.   */
                        /* Three first are from the original RonCain code.
                         * Don't change until expression parser is totally rewritten.
                         */
/* define xsymt_name    0     identifier offset not needed in integer indices  */
                           /* for rest of offsets: set fieldptr = symptr + NAMESIZE; */
#define	qsymt_kind     11  /* Kind:        1:variable,2:array,3:pointer,4:function*/
#define	qsymt_btype    12  /* Basic type:  1:cchr,4:ccint 8:int64 - NOT for sizeof*/
                           /* The field was copied to lval[1] only for locals.
                            * if it was a pointer, value cchar is changed to ccint */
#define	qsymt_storage  13  /* static or stack-local - possibly add malloc */
#define	qsymt_offset   14  /* offset for local. now also address for IO? whatnot? */
/* === extended symtab ===  */
#define qramsection    15  /* text/data/bss/const (even if only conceptual for now) */
#define qpointerdepth  16  /* **ptr? type info specifically for pointers */
#define qalignment     17  /* always 4, except for const-strings?! */
#define qsymt_objsize  18  /* "btype" is used in another way than just size */
#define qsymbol_stage  19  /* if a function is defined in current source module */
#define qaddrtaken     20  /* GPT: may kill some optimizations later */
#define qconstantprop  21  /* constants used only once, possible optim. */
#define qfcnargcnt     22  /* count function arguments and check when calling; dax-add */
#define	qnexsym        23  /* Caveat, this is deprecated */



/* define xsymt_name    0     identifier offset not needed in integer indices  */
                           /* for rest of offsets: set fieldptr = symptr + NAMESIZE; */
#define	xsymt_kind      0  /* Kind:        1:variable,2:array,3:pointer,4:function*/
#define	xsymt_btype     1  /* Basic type:  1:cchr,4:ccint 8:int64 - NOT for sizeof*/
                           /* The field was copied to lval[1] only for locals.
                            * if it was a pointer, value cchar is changed to ccint */
#define	xsymt_storage   2  /* static or stack-local - possibly add malloc */
#define	xsymt_offset    3  /* offset for local. now also address for IO? whatnot? */
/* === extended symtab ===  */
#define xramsection     4  /* text/data/bss/const (even if only conceptual for now) */
#define xpointerdepth   5  /* **ptr? type info specifically for pointers */
#define xalignment      6  /* always 4, except for const-strings?! */
#define xsymt_objsize   7  /* "btype" is used in another way than just size */
#define xsymbol_stage   8  /* if a function is defined in current source module */
#define xaddrtaken      9  /* GPT: may kill some optimizations later */
#define xconstantprop  10  /* constants used only once, possible optim. */
#define xfcnargcnt     11  /* count function arguments and check when calling; dax-add */
#define	xnexsym        12  /* Caveat, this is deprecated */

/* old character offsets - deprecated */
#define	symt_name      0 /* size of symt_name is 43 chrs plus zero delimiter */
#define	symt_kind     44 /* Kind:        1:variable,2:array,3:pointer,4:function*/
#define	symt_btype    48 /* Basic type:  1:cchr,4:ccint 8:int64  -- do NOT use for sizeof*/
                         /* The field was copied to lval[1] only for locals.
                          * if it was a pointer, value cchar is changed to ccint */
#define	symt_storage  52 /* static or stack-local? - or malloc(?) */
#define	symt_offset   56 /* offset for local. now also address for IO? whatnot? */
/* === extended symtab === */
#define ramsection         60 /* text/data/bss/const (even if only conceptual for now) */
#define pointerdepth       64 /* **ptr? type info specifically for pointers */
#define alignment          68 /* always 4 except for const-strings */
#define symt_objsize       72 /* "btype" is used in another way than just size */
#define symbol_stage  76 /* FS_IMPLICIT FS_UNDEF FS_DEFINED is fcn defined? */
#define addrtaken     80 /* GPT: may kill some optimizations later */
#define constantprop  84 /* constants used only once, possible optim. */
#define fcnargcnt     88 /* count function arguments and check when calling; dax-add */
#define	nexsym        92 /* must be same as symsiz!!!  */



/*	Define tokens for embryotic gettoken() and peektoken()  */
/*      In real C this would be an enumeration                  */

#define LPAREN     42
#define RPAREN     43
#define TOK_IDENT  84
#define TOK_NUMBER 85
#define TOK_STRING 86
#define TOK_CCONST 87
#define TOK_EQ     88
#define TOK_NE     89
#define TOK_LE     90
#define TOK_GE     91
#define TOK_EOF   1023


/*	System wide name size (for symbols)	*/

#define	NAMESIZE 44
#define namemax  43


/*	Define data for external symbols	*/

#define extblsz 8000
#define startextrn exttab
#define endextrn (exttab+extblsz-namemax)
/* TODO: test overflow */

/* Possible types of exttab entries */
/* Stored in the byte following zero terminating the name */

#define rtsfunc 1
#define userfunc 2
#define statref 3


/*	Define possible entries for "symt_kind"	*/

#define	variable 1
#define	array	2
#define	pointer	3
#define	function 4


/*	Define possible entries for "symt_btype"	*/

#define	cchar	1
#define	cint	4
#define cint64  8
/* must be removed! Change! */
#define aster  64
#define aptr  128


/*	Define possible entries for "symt_storage"	*/

#define	statik	1
#define	stkloc	2

/*      Define entries for symbol_stage */

#define FS_UNDEF    100  /* not seen */
#define FS_IMPLICIT 101  /* seen as call */
#define FS_DEFINED  102  /* function body parsed */


/*	Define the "while" statement queue	*/

#define	wqtabsz	100
#define	wqsiz	4
#define	wqmax	(wq+wqtabsz-wqsiz)


/*	Define entry offsets in while queue	*/

#define	wqsym	0
#define	wqsp	1
#define	wqloop	2
#define	wqlab	3


/*	Define the literal pool			*/

#define	litabsz	8000
#define	litmax	7999


/*	Define the input line			*/

#define	linesize 2048
#define	linemax	 2047
#define	mpmax	linemax


/*	Define the macro (define) pool		*/

#define	macqsize 4800
#define	macmax	 4799


/*	Define statement types (tokens)		*/

#define	stif	1
#define	stwhile	2
#define	streturn 3
#define	stbreak	4
#define	stcont	5
#define	stasm	6
#define	stexp	7


/* Define how to carve up a name too long for the assembler */

#define asmpref	15
#define asmsuff	5

/* Define cmdline max args for filenames, disabled multifile compilation until -o handling ck. */

#define MAXARGS 2
#define MAXPATH 384


/*	Now declare some global storage materialized in yglobals.c */

#ifdef DEFINE_GLOBALS
#define EXTERN
#else
#define EXTERN extern
#endif

EXTERN char	exttab[extblsz];	/* external symbols */
EXTERN char	*extptr;		/* pointer to next available entry */


EXTERN char	symtab[symtbsz];	/* symbol table */
EXTERN char	*glbptr,*locptr;	/* ptrs to next entries */


EXTERN int	wq[wqtabsz];		/* while queue */
EXTERN int	*wqptr;			/* ptr to next entry */


EXTERN char	litq[litabsz];		/* literal pool */
EXTERN int	litptr;			/* ptr to next entry */


EXTERN char	macq[macqsize];		/* macro string buffer */
EXTERN int	macptr;			/* and its index */


EXTERN char	line[linesize];		/* parsing buffer */
EXTERN char	mline[linesize];	/* temp macro buffer */
EXTERN int	lptr,mptr;		/* ptrs into each */


/*	Static vars to be reset before compiling next file */

EXTERN char *input1;		/* fd # for input file */
EXTERN char *outfd; 		/* fd # for outpath file    */
EXTERN char *prepfd;		/* fd # for out_prepath file    */
EXTERN char *input2;		/* fd # for "include" file */


EXTERN int	nxtlab,		/* next avail label # */
		litlab,		/* label # assigned to literal pool */
		Zsp,		/* compiler relative stk ptr */
		argstk,		/* function arg sp */
		ncmp,		/* # open compound statements */
		errcnt,		/* # errors in compilation */
		errprom,	/* stop on error			#) */
		eof,		/* set non-zero on final input eof */
		cmode,		/* non-zero while parsing c-code */
				/* zero when passing assembly code */
		lastst,		/* last executed statement type */
		saveout,	/* holds output ptr when diverted to console */
				/*					+) */
		fnstart,	/* line# of start of current fn.	@) */
		lineno,		/* line# in current file		@) */
		infunc,		/* "inside function" flag		@) */
		savestart,	/* copy of fnstart "	"		+) */
		saveline,	/* copy of lineno  "	"		+) */
		saveinfn,	/* copy of infunc  "	"		+) */
		inmain,		/* flagging that we are compiling main */
                bss_low;	/* outfp bss_bottom mark		   */

EXTERN int  cstorage;    /* flag: storage class for declaring extern or static */
/* Storage Class Enumeration */
#define SC_NONE   97   /* Default: standard global definition */
#define SC_EXTERN 98   /* Declared elsewhere; no storage allocated */
#define SC_STATIC 99   /* Module-private scope */


/* option flags in BSS set to zero before program entry, relying on Linux */

EXTERN int ctext;		/* non-zero to intermix c-source */
EXTERN int showversion;
EXTERN int debug;              /* printf-debugging, when set ddt() prints number, string1 string2 */
EXTERN int dumpsym;            /* printf-debugging: dump symtab_entry - */
EXTERN int quiet;              /* suppress banner */
EXTERN int seggrp;		/* request grouping segment directives */
EXTERN int savebx;
EXTERN int savedi;
EXTERN int savesi;
EXTERN int parmstakpadding;    /* align on word boundary, is default */
EXTERN int preproc_only;       /* -E switch, not yet implemented, see inline()*/


EXTERN int	*currfn,	/* ptr to symtab entry for current fn.	#) */
		*savecurr;	/* copy of currfn for #include		#) */
EXTERN char	quote[2];	/* literal string for '"' */
EXTERN char	*cptr;		/* work ptr to any char buffer */
EXTERN int	*iptr;		/* work ptr to any int buffer */
EXTERN int	*fieldptr;	/* work ptr to symtab "struct" fields */
EXTERN char     token[40];      /* debug C60920, may become permanent */
                                /* concept is: copy max6 chr from line+lptr */


/* 	pseudo const */

/* constant stored as variables to gain speed at findglb	*/
/* ycc doesnot reduce calculated constants to simple constants	*/
EXTERN char 	*endglo_;	/* for findglb */
EXTERN char     *startlo_;
EXTERN int      input_count;    /* only for some modules */
EXTERN int      maincc;         /* mark what built main() */
#define MAINCC  "Built w.uCgamma v.4.2"



/* begin y0.h lval definitions */
/* -------------------------------------------- */
/*      development for better parsing          */
/* -------------------------------------------- */
/*    Output stadium flag in old lval[lv_stat]: */
/* lval[lv_stat:2] introduced in 3v01           */
/* perhaps valin1 is not used consistently      */
/* lval[0] lval[lv_sym] is ptr to symtab entry  */
/* lval[kind] was 0, 1 or 4 coding for type     */
/* lval[kind] is deprecated                     */
/* lval[lv_flags] symconsts LVAL_IS_POINTER etc */

#define lvalsize 7
#define lv_sym     0 /* ptr to symbol table entry */
#define lv_legacy  1 /* org. Ron Cain uses field "type" from the legacy
                        symtab which is 1 for char 2 for int. but if
                        the var is a global that field is nulled.
                        If var is a ptr he chgs. lval[1] to cint.
                        Chris Lewis also adds one lval field and
                        overloads the lval fields */
                     /* lv_kind changed to lv_legacy */
#define lv_stat    2 /* 3v01 pendloc, pending materialization of local variables */
#define lv_size    3 /* cchar 1, ccint 4, int64 8, ptr 4. == symt_objsize */
#define lv_storage 4 /* STK_LOC, GLOB, REG; set in primary() */
#define lv_flags   5 /* LVF_CONST,REGISTER,DIRTY,IS_POINTER,NEEDS_DEREF*/
#define lv_origin  6 /* original identifier from which this expression arose */

/* lv_stat, status, not really additive flags, old enumeration: */
#define valin1  16     /* value has been loaded into primary    */
#define pendloc 32     /* delay materializing of local variable */
#define adrin1  64     /* address is in primary register        */
#define onstk   128    /* address is on stack                   */

/*lv_size will reflect symptr+type */
/*lv_size is type-names in capitals: CCHAR CINT32 CINT64 */
#define LV_CHAR8 1
#define LV_INT32 4
#define LV_INT64 8

/* lval[lv_storage]: a new field, so that use of lval[2] is not changed  */
/* These flags have same meaning as flags in lval[lv_stat]              */
#define LVS_STKLOC 0x01  /* stack frame offset                         */
#define LVS_GLOB   0x02  /* global/static                              */
#define LVS_REG    0x04  /* constant, rvalue                           */

/* 2025-11-18 lval[lv_flags] - new flags                         */
/* deprecated #define LVAL_EMPTY        0x00 */
#define LVF_INITED       0x80 /* lval contains established expression state */
#define LVF_CONST        0x01
#define LVF_REGISTER     0x02
#define LVF_DIRTY        0x04
#define LVF_SCALAR       0x08
#define LVF_IS_ARRAY     0x10
#define LVF_IS_POINTER   0x20
#define LVF_NEEDS_DEREF  0x40
#define LVF_BRACK_DONE   0x1000



/* end of y0.h lval definitions */

