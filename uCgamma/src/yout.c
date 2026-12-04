
/* yout.c --  minimal output open; K&R style to fit uCgamma */

#include <stdio.h>
#include "y0.h"


extern char out_prepath[MAXPATH];
extern char outpath[MAXPATH];
extern int outswitch;

out_open(path) char *path;
{
    outfd = fopen(path, "w");
    if (outfd == NULL)
        errorexit(64, "out_open: cannot open output file",0);
    /* keep file open; header/trailer/ come later */
}


out_open_prep(path) char*path;
{
    if (outswitch) errorexit(1,"outswitch excludes prep-switch",0);
    prepfd = fopen(path,"w");
    if (prepfd == 0) 
        errorexit(1,"cannot open preprocessor output",0);
}


choose_output_names(inpath)
char *inpath;
{
    if (outswitch) return;      /* user supplied -o */
    derive_out_name(inpath,out_prepath, outpath, MAXPATH, preproc_only);
}


derive_out_name(src, prepath, asmpath, cap, preproc)
char *src, *prepath, *asmpath;
int cap, preproc;
{
    int i, dot, makeroom;

    i = 0; dot = -1;
    makeroom = cap - 5; /* reserve 4 bytes for suffix */
    while (i < makeroom) {
            if (src[i]==0)
                break;
            else { 
                prepath[i] = asmpath[i] = src[i]; 
                if (src[i] == '.') dot = i; /* but continue scan to the LAST dot */ 
            } 
            ++i;
    }
    if (dot > 0){
        strcpy(&prepath[dot],".E");
        strcpy(&asmpath[dot],".y86");
    }
}



/*					*/
/*	Close the output file		*/
/*					*/
out_close()
{
	to_file();			/* if diverted, return to file */
	if(outfd)fclose(outfd);	/* if open, close it */
	outfd=0;			/* mark as closed */
}


/* extern int input_count; only used here */

dump_ext()
{
    char *ptrext;
    ptrext = startextrn;
    while (ptrext < extptr) {
        if ((cptr = findglb(ptrext)) != 0) {
            if (cptr[symt_kind] == function)
                if (cptr[symbol_stage] == FS_IMPLICIT) {
                    outextrn(ptrext);
                    /* earlier versions printed name on stdout */
                }
        } else {
            /* ASK GPT: is this dead code?
               when will an extern not be found in symtab(globals)? TODO */
            outextrn(ptrext);
        }
        /* Build:#0080 Cpcax@2026-10-18_18:56:55 choked on three, restored */
        ptrext = ptrext + strlen(ptrext) + 2; /* null byte + type-byte */
    }
}


outextrn(ptr)
char *ptr;
{
	char *functype;

	functype=ptr+strlen(ptr)+2;
	if(*functype==statref) return;
	ot(".extern ");
	if(*functype==rtsfunc) outasm(ptr);	/* run time support */
	else outname(ptr);			/* else add underline */
	nl();
}				/* ycc uses always/only compact model */




/* Segment directives are included here, so			*/
/* linking may be done without including the global data	*/
/* into the program file, using the "nofill" linker option. 	*/
/* Allocated memory is initialized by startup-code with		*/
/* zeroes, otherwise they are liable to cause problems.		*/

dump_publics()
{
	/* outstr("DGROUP	GROUP	_DATA");nl(); */
	outstr("# const strings: \n");
	outstr(".section 	.rodata\n");
	outstr(".LC0:\n");
	dumplits();
	outstr("# end of constant strings\n");
	
	/* outstr("DGROUP	GROUP	_BSS");nl(); */
				/* if compiler sees main()
				 * it will set a var bss_low true
				 * which helps filling/controlling
				 * linkage of the bss */
	if (bss_low) {
		outstr("#		PUBLIC	BSS_LOW");nl();
		outstr("#	BSS_LOW	DW	BSS_LOW");nl();
	}
	dumpglbs();
}




/****************************************/
/*					*/
/*	Dump the literal pool		*/
/*					*/
dumplits()
{	int j,k;
	if (litptr==0) return;	/* if nothing there, exit...*/
	printlabel(litlab);	/* print literal label */
	col();
	nl();
	k=0;			/* init an index... */
	while (k<litptr){	/* 	to loop with */
		defbyte();	/* pseudo-op to define byte */
		j=10;		/* max bytes per line */
		while(j--) {
			outdec((litq[k++]));
			if ((j==0) | (k>=litptr)) {
				nl();
				break;
			}
			outbyte(',');		/* separate bytes */
		}
	}
}






/****************************************/
/*					*/
/*	Dump all static variables	*/
/*					*/
dumpglbs()
{
    /* --- Counters for symbol categories --- */
    int itemsize;
    int n_total;
    int n_func;
    int n_ext;
    int n_comm;

    n_total = 0;
    n_func = 0;
    n_ext = 0;
    n_comm = 0;


    cptr = startglb;

/* --- Main scan --- */
    cptr = startglb;
    while (cptr < glbptr) {
        n_total = n_total + 1;
        if (cptr[symt_kind] == function)
            n_func = n_func + 1;
        else if (findext(cptr))
            n_ext = n_ext + 1;
        else
            n_comm = n_comm + 1;

        /* existing output logic */
        if (cptr[symt_kind] != function) {
            if (findext(cptr)) {
                ot(".extern ");
                outname(cptr); nl();
            } else {
                if (cptr[symt_storage] == SC_STATIC) {
                    ot(".local ");
                    outname(cptr);
                    nl();
                }
                ot(".comm ");
                outname(cptr);
                outstr(",");
                /* field offset was also used to mark a function. bad practice! */
                iptr = cptr + symt_objsize;
                itemsize = *iptr;
                if ((cptr[symt_btype] == cint) | (cptr[symt_kind] ==
                                                  pointer))
                    res_int(itemsize);
                else
                    res_byte(itemsize);
            }
        }
        cptr = cptr + symsiz;
    }
    /* --- Summary line --- */
    nl();
    ot("# SYMTAB counts: ");
    outstr("total=");
    outdec(n_total);
    outstr(" func=");
    outdec(n_func);
    outstr(" ext=");
    outdec(n_ext);
    outstr(" comm=");
    outdec(n_comm);
}






/* direct output to console	*/
to_console()
{
    saveout = outfd;
    outfd = 0;
}


/* direct output back to file	*/
to_file()
{
    if (saveout)
	outfd = saveout;
    saveout = 0;
}
