
/* file yhelp.c has usage, version, TODO help section */

#include <stdio.h>
#include "y0.h"
#include "ybld_id.h"


usage()
{
	pl("Usage:");
	pl("uCc [options] [ file [...]] ");
        pl("where option may be:");
	pl("  -A          include source in assembler file");
	pl("  -q          quiet - do not show banner etc. (default)");
	pl("  -w          wordy - show file and function names as they compile");
	pl("  --version   print version information (banner)");
	pl("  --bx        save %ebx register in every function");
	pl("              needed for compiling with RedHat/GLibc2.1++");
	pl("              except: with RH5.2 - or try kgcc");
	pl("  --save-all  saves ebx, edi and esi");
	pl("  --parm-ext  extend parameter stack needed for glibc2.1");
	pl("  --grp       emit grouping directives for linkage (disabled)");
	putchar(EOL);
	exit(0);
}


banner()
{
    pl(STROKE);
    pl(BANNER);
    pl(VARIETY);
    pl(BUILD_ID);
    pl(STROKE);
    putchar(EOL);
}

/*	Greet User	*/

hello()
{
    banner();
    if (showversion > 1)
      {
	  pl(AUTHOR);
	  pl(HIST1);
	  pl(HIST2);
	  if (showversion > 2)
	    {
		pl(HIST3);
		pl(HIST4);
	    }
	  pl(HIST5);
	  pl(HIST6);
	  putchar(EOL);
      }
}

version()
{
    hello();
    exit(0);
}
