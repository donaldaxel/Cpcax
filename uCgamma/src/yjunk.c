
/* ### yjunk.c */

#include <stdio.h>
#include "y0.h"



junk()
{	if(an(inbyte()))
		while ( an(ch()) ) gch();
	else while(an(ch())==0)
	{	if(ch()==0)break;
		gch();
	}
	blanks();
}

endst()
{	blanks();
	return ((streq(line+lptr,";")|(ch()==0)));
}


illname()
{	errorexit(230,"illegal symbol name");}


multidef(sname)
char *sname;
{
	comment();
	outstr(sname);nl();
	errorexit(231,"already defined");
}


/* needbrack checks whether the pointer str matches the current
 * input, and if not handles the error. The message string must
 * be modifiable, therefore it is not allowed to say char *sp =
 * "missing bracket ' '"; This string would be a read only string
 * in read only memory, that is, memory management will not let
 * us write. Furthermore I think smallC for now does not accept
 * somearray[] = "some text"; and by itself fills in size!
 */

needbrack(str)
char *str;
{
	char sp[20];
	if (match(str) == 0) {
		strcpy(sp, "missing bracket ' '");
		sp[strlen(sp) - 2] = *str;
		errorexit(232,sp);
	}
}


needlval()
{
	errorexit(233,"must be lvalue");
}



error(ptr)
char *ptr;
{
	errorexit(255,ptr);
}
/* end error */


/* old errorfunction enabled continuation with a number of errors
 * Cpcax exits immediately on error.
*/

errorexit (code, msg)
     int code;
     char *msg;
{
        /* orig. Small-C had function error(ptr) -- */
        /* this is a slight edit only. */
        int k;
        char junkl[78];

        to_console ();
        bell ();
        outstr ("Line ");
        outdec (lineno);
        outstr (", ");
        if (infunc == 0)
                outbyte ('(');
        if (currfn == NULL)             /* not in a function */
                outstr("start of file");
        else
                outstr(currfn); /* _name is literal 0!
                                   indexing not needed since currfn 
                                   is treated as address of first element in called */
        if (infunc == 0)
                outbyte (')');
        outstr (" + ");
        outdec (lineno - fnstart);
        outstr (": ");
        outstr (msg);
        nl ();

        outstr (line);
        nl ();

        k = 0;                  /* skip to error position */
        while (k < lptr)
          {
                  if (line[k++] == 9)
                          tab ();
                  else
                          outbyte (' ');
          }
        outbyte ('^');
        nl ();
        ++errcnt;

        if (input2)
                endinclude ();
        if (input1)
                fclose (input1);
        out_close();
        pl ("Compilation aborted.\n");
        exit(code);
}
/* end errorexit() */



