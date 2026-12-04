
#include <stdio.h>
#include "y0.h"

extern int pendloc_cnt;

errorsummary()
{
    nl();
    outstr("#End of compilation. Number of errors: ");
    outdec(errcnt);		/* total # errors */
    /* TODO: EXTRA parentheses needed because 
     * division precedence is wrong!!!
     */
    outstr(". Use factor: ");
    outdec((numglbs * symsiz - (endglo_ - glbptr)) / ((numglbs * symsiz) / 100));
    outstr("%, ext: ");
    outdec((extptr - startextrn) / (extblsz / 100));
    outstr("%, lit: ");
    outdec(litptr / (litabsz / 100));
    outstr("%.");
    nl();
}



diag_symtab_usage()
{
    int nglb;
    int nloc;
    int used_glb, used_loc;
    char *p;
    nglb = (endglo_ - startglb) / symsiz;
    nloc = (endloc - startloc) / symsiz;
    used_glb = used_loc = 0;

    p = startglb;
    while (p < endglo_)
      {
	  if (*p)
	      used_glb++;
	  p = p + symsiz;
      }
    p = startloc;
    while (p < endloc)
      {
	  if (*p)
	      used_loc++;
	  p = p + symsiz;
      }
    if (quiet<1) {
    cprintf("Globals used: %d / %d (%d%%)\n",
	   used_glb, nglb, (100 * used_glb) / nglb);
    cprintf("Locals  used: %d / %d (%d%%)\n",
	   used_loc, nloc, (100 * used_loc) / nloc);
    cprintf("Pendloc used: %d times\n", pendloc_cnt);
    }
}
