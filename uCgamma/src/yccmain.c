
/************************************************/
/*						*/
/*		A Small-C compiler		*/
/*						*/
/*	original 8080 version by Ron Cain	*/
/*	1982: modif.CAPROCK SYSTEMS i8086 IBMPC	*/
/*	1988: modif.DAX: rasm86, Cdos6.00	*/
/*	2001: modif.DAX: gcc-2.7++ Linux RH7.0	*/
/************************************************/

/* Dax modifications:		*/
/* The CDos version:            */
/* faster segment usage, no ss: */
/* secondary register: si       */
/* baseptr addressing (bp)	*/
/* lval[6] in expression()	*/
/* TODO: lval bug in rvalue()   */
/* TODO: audit mov and movsb    */

/**************************************************************
   The Linux/Gnu version:
	32-bit scaling
	AT&T assembly language syntax
	Options for extra space in stack-frame
	Longer identifiers and filenames (31 chrs. must do!)
**************************************************************/


#include <stdio.h> /* not the systemwide but a special for Cpcax - simple but needed */
#include "y0.h"



main(argc, argv)
int argc;
int *argv;          /* Small-C: treat char** as int* */
{
    init_globals();                 /* zero flags, counts, pools, etc. */
    if (argc > 1) {
        parse_args(argc, argv);     /* scan only; no fopen() */
        if (input_count == 0)
            usage();                /* or exit(0) */
        compile_all(argc, argv);    /* the actual work */
        exit(0);
    } else {
        exit(0);
    }
}


init_globals()
{ 
    input_count = 0;
    endglo_ = endglb; /* for findglb, see note at endglo_*/ 
    startlo_ = endglo_ + symsiz;
    reset_compiler_state(); 
    quiet=1;
    seggrp = 1; 		/* segment grouping, in use is default */
    return 0;
}


reset_compiler_state()
{
    litlab=1;
    extptr = startextrn;    /* clear external symbols */
    glbptr = startglb;      /* clear global symbols */
    locptr = startlo_;      /* clear local symbols */
    wqptr = wq;             /* clear while queue */
    macptr =                /* clear the macro pool */
        litptr =            /* clear literal pool */
        Zsp =               /* stack ptr (relative) */
        errcnt =            /* no errors */
        eof =               /* not end-of-file yet  */
        saveout =           /* no diverted output   */
        ncmp =              /* no open compound states      */
        lastst =            /* no last statement yet        */
        fnstart =           /* current "function" started at line 0 */
        lineno =            /* no lines read from file              */
        infunc =            /* not in function now                  */
        quote[1] =  
        bss_low = 0;        /* if>0 output var for startup code     */
    cstorage = SC_NONE;     /* storage class for declaring extern or static */
    input2 = NULL;          /* no include file      */
    quote[0] = '"';         /* fake a quote literal         */
    currfn = NULL;          /* no function yet              */
    cmode = nxtlab = 1;     /* enable preprocessing, reset label numbers */ 
    memset(symtab,0,symtbsz);
    return 0;
}


/*					*/
/*	Reset line count, etc.		*/
/*					*/
reset_input_buffer()
{
	lineno  = 0;	/* no lines read */
	fnstart = 0;	/* no fn. start yet. */
	currfn  = NULL;	/* because no fn. yet */
	infunc  = 0;	/* therefore not in fn. */
}



