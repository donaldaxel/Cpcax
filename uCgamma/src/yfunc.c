/* File yfunc.c */


#include <stdio.h>  /* our small fake stdio.h removes need for gcc2-stdio?*/
#include "y0.h"



/*	Begin a function		*/
/*					*/
/*	Called from "parse"		*/
/*	tries to make a function	*/
/*	out of what follows.		*/

int baseptr;	/* only used here and getarg(); */

newfunc()
{
    char n[NAMESIZE];           /* becomes ptr => current fcn,+) */
    int fsize;
    
    if (symname(n) == 0) {      /* get symbol into n[] */
        if (eof == 0)
            errorexit(223,"illegal function or declaration");
        kill();                 /* invalidate line-buffer */
        return;
    }
    
    inmain = 0;
    /* if main module, help linker determine
       where low memory begins */
    if (streq(n, "main")) {
        inmain = bss_low = TRUE;
    }

    fnstart = lineno;           /* remember where fn began      @) */
    infunc = 1;                 /* note, in function now.       +) */
    if (currfn = findglb(n)) {  /* already in symbol table ? */
        if (currfn[qsymt_kind] != function)
            multidef(n);        /* already variable by that name */
        else if (currfn[qsymbol_stage] == FS_DEFINED)
            multidef(n);        /* already function by that name */
        else
            currfn[qsymbol_stage] = FS_DEFINED; /* was implicit */
    }
    /* if not in table, define as a function now */
    else {
        /* fsize = sizeof(ptr);*/
        fsize = 4;
        currfn = addglb(n, function, cint, 0, fsize); 
        currfn[qsymbol_stage] = FS_DEFINED;
        currfn[qpointerdepth] = 1; /* if address is used in jump table */
        /* TODO discuss w.GPT, not yet implemented: currfn[fcnargcnt] = 0; */
    }

    /* we had better see open paren for args ... */
    if (match("(") == 0)
        errorexit(224,"missing open paren");
    ot(".globl ");
    
    outname(n);
    nl();
    ot(".type	");		/* compiles w/o this */
    outname(n);
    outstr(",@function");
    nl();
    
    outname(n);
    col();
    nl();                       /* print function name */
    argstk = 0;                 /* init arg count */
    while (match(")") == 0) {   /* then count args */
        /* any legal name bumps arg count */
        /* NO CHECK p.t. that these names correspond to getarg definitions */ 
        /* if (typeword()) error("Cannot handle ANSI fnc definitions yet");*/
        
        if (symname(n))
            ++argstk;
        else {
            errorexit(225,"illegal argument name");
            junk();
        }
        /* we have a count of arguments, add that to new expanded symtab */
        blanks();
        /* if not closing paren, should be comma */
        if (streq(line + lptr, ")") == 0) {
            if (match(",") == 0)
                errorexit(226,"expected comma or ending parentheses");
        }
        if (endst())
            break;
    }
    locptr = startloc;          /* clear local symbol table */
    Zsp = 0;                    /* reset stack ptr to 1.argument */
    baseptr = 4;
    while (argstk)
        /* now let user declare what types of things */
        /* those arguments were */
    {
        if (amatch("char", 4)) {
            getarg(cchar);
            need_semicolon();                         /* need semicolon */
        } else if (amatch("int", 3)) {
            getarg(cint);
            need_semicolon();
        } else {
            errorexit(227,"wrong number args");
            break;
        }
    }
    zpreamb();
    if (statement() != streturn) {       /* do statements             */
                                         /* recursively in compund()  */
                                         /* if last stmt is "return"  */
                                         /* stack is already cleared; */
        /* modstk(0);                       no need, %esp from %ebp */
        zret();
    }
    Zsp = 0;                    /* reset stack ptr again */
    locptr = startloc;          /* deallocate all locals */
    inmain = infunc = 0;        /* not in fn. any more          @) */
}



/****************************************/
/*					*/
/*	Declare argument types		*/
/*					*/
/****************************************/
/* DESCRIPTION:
 * called from "newfunc" this routine adds entry in
 * local symbol table for each named argument NB: On
 * small CPU's with no basepointer this is how the
 * stackpointer values for local variables is recorded.
 * This value would still be relative to the frame and
 * would be the only way to access local variables and
 * arguments.  In this more standard conforming version
 * the baseptr variable is used to output offsets for
 * baseptr addressing.  If needed we can adjust the
 * stack pointer (calling modstk()) so that it point to
 * the return address.  Normally this is not needed
 * because the basepointer holds the address of the
 * stackpointer after pushing baseptr.  
 *
 * An argument is added by calling addloc() with the
 * relevant baseptr value.  Each time an argument is
 * added, the argstak variable counts it, the baseptr
 * variable counts offsets in bytes. 
 *
 * The original version Small-C used pushed arguments
 * function(arg1, arg2, arg3) so that arg1 would be top
 * of argument stack. It used argstak to count args and
 * then started adding locals from top of argstak. This
 * version has the standard C call-sequence allowing
 * variable number of arguments so we have arg1 at the
 * bottom of argstak.  */

char *cksym;

getarg(t)		/* t = cchar or cint */
int t;
{
	char n[NAMESIZE];
	int j;

	while(1)
	{	if(argstk==0)return;		/* no more args */
		if(match("*"))
			j=pointer;
		else
			j=variable;		/* default */
		if(symname(n)==0) illname();
		if(findloc(n))multidef(n);
		if(match("["))			/* pointer ? */
					/* it is a pointer, so skip all */
					/* stuff between "[]" */
		{	while(inbyte()!=']')
				if(endst())break;
			j=pointer;	/* add entry as pointer */
		}
		baseptr=baseptr+4;
		addloc(n,j,t,baseptr);	/* old baseptr+4 */
		--argstk;		/* cnt down */
		cksym = findloc(n);
		ot("# CK:Type is "); outdec(cksym[symt_btype]);nl();
		if(endst())return;
		if(match(",")==0)errorexit(229,"expected comma");
	}
}


