
#include <stdio.h>
#include "y0.h"


int input_paths[MAXARGS]; /* pointers (!) (char*) to input_paths (from argv) */
int outswitch;
char out_prepath[MAXPATH];
char outpath[MAXPATH];

parse_args(ac, argv)
int ac, *argv;
{
    int i; i = 1;
    input_count = 0;
    outswitch = 0;
    while (i < ac) {
        if (streq(argv[i], "-A")) ctext = 1;
        else if (streq(argv[i], "--version")) ++showversion;
        else if (streq(argv[i], "-v"))        ++showversion;
        else if (streq(argv[i], "-d")) debug++;         /* 2 or more levels */
        else if (streq(argv[i], "-D")) dumpsym++;
        else if (streq(argv[i], "-X")) dumpsym = dumpsym&0x0800000;
        else if (streq(argv[i], "-q")) quiet = 1;
        else if (streq(argv[i], "-w")) quiet = 0;
        else if (streq(argv[i], "--grp")) seggrp = 1;
        else if (streq(argv[i], "--bx")) savebx = 1;
        else if (streq(argv[i], "--save-all")) { savebx = savedi = savesi = 1; }
        else if (streq(argv[i], "--parm-ext")) parmstakpadding = 1;
        else if (streq(argv[i], "-o")) {
            ++i;                                                /* consume '-o' */
            if (i >= ac) errorexit(75, "-o requires a filename");
            strncpy(outpath, argv[i], MAXPATH-1);
            outpath[MAXPATH-1] = 0;
            outswitch = 1;
        }
        else if (streq(argv[i], "-E")) {
            preproc_only=1;
        }
        else if (streq(argv[i], "-")) usage(); /* catches any other, fx -h and --help */
        else {
            if (input_count >= MAXARGS) errorexit(76, "too many input files");
            input_paths[input_count++] = argv[i];  /* store pointer (char*) as int */
        }
        i++; /* consume the cmdline arg; rewritten  */
    } 
    if (showversion) version();
}



compile_all(ac, argv)
int ac, *argv;
{
    char ddtc;
    /* for (i = 0; i < input_count; ++i) */
    int i; i=0;

    while (i < input_count) {
        if ((input1 = fopen(input_paths[i], "r")) == NULL) {
            perror("No file: "); perror(input_paths[i]); exit(14);
        }
        /* old newfile() function misnomer, just zero linecount and ptr. */
        reset_input_buffer();
        reset_compiler_state();              /* our big zeroing block */

        choose_output_names(input_paths[i]);  /* sets outpath, also if prep */
        /* open correct output only once */
        if (preproc_only) {
            out_open_prep(out_prepath); 
            strcpy(outpath,"/dev/null");
        }
        out_open(outpath);
        
        header();
        predefmac("__uCgamma__","\"1\"");
        predefmac("__COMPILER__","\"uCgamma\"");
        predefmac("__VERSION__","\"4.2.2\"");
        predefmac("__TIMESTAMP__", cpc_timemac());
        parse();
        dump_ext(); dump_publics();
        trailer();
        errorsummary();
        diag_symtab_usage();
        out_close();
        fclose(input1);
        ++i;
        if (ncmp) {
            errorexit(236,"missing closing bracket");
        }
    }
}



static char cpc_macbuf[30];
cpc_timemac()
{
    int timebuffer[2];
    char *tptr, *bptr;
    time(timebuffer);
    tptr = ctime(timebuffer);
    bptr = cpc_macbuf;
    *bptr++ = 0x22;
    while (*tptr != 10) {
        *bptr++=*tptr++;
        if (*tptr == 0) break;
    }
    *bptr++ = 0x22;
    *bptr = 0;
    return cpc_macbuf;
}

