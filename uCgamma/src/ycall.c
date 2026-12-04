
/* file ycall.c callfunc(), test()
   callfunction()
     writes a call to a function, reverse arguments 
     (i.e. follow c_call convention)
   test() 
     only used from doif()
     placed here 'cause it uses expression() as does callfunction()
*/
   
#include <stdio.h>
#include "y0.h"


/* This procedure works with input at preprocessing level
   levels could be designated as follows:
   inline,
   #asm passing
   literal processing
   preprocessing,
   token parsing, (normally before preprocessing?)
   statement,
   expression,
   polish reversing,
   and maybe some more.
   */

arg_bakw()
{
   char aline[linesize];
   char bendline[linesize];
   int parens,litflg,skip;
   int c;
   int fdest,dest;
   int commaflg;
   int prevpos;
   char *lp,*source;
   aline[linemax]=0;		/* secure eol */
   parens=litflg=commaflg=0;
   fdest=linemax;
         		/* lp --> actual chr */
   lp=source=line+lptr;
   while(1)
   {
      if (c=*lp++)
      {
         if (--fdest == 0) errorexit(50,"fcn arg too long");
         if (c=='"')		/* could use gettoken here, */
         {			/* where literal would be token */
            if (litflg)
               litflg=0;
            else
               ++litflg;
            continue;
         }
         if (litflg)
            continue;
				/* skip until string has been read */
         			/* include meta chrs as e.g. ')' */
         if (c==SQUO)		/* same for literal characters */
         {  ++lp; skip=2;
            if (*lp == BACKSLASH) {
               ++lp;
               ++skip;
            }
            if (* lp++ == SQUO) {fdest=fdest-skip;continue;}
            prevpos=lptr;
            lptr=lp-line;
            errorexit(51,"literal character expected");
            lptr=prevpos;
            continue;
         }
         /* treat parentheses as kind of double quote */
         if (c=='(')
            ++parens;
         else if (c == ')' )
            --parens;
         commaflg=((c==',')&(parens==0));
         if ( (parens == -1) | commaflg )
         {
            dest=fdest;
            while (source<lp)
               aline[dest++]=*source++;
            ++commaflg;
         }
         if (parens == -1)
         {  aline[dest-1]=',';
            aline[linesize-2]=')';
            break;
         }
      } /* endif (c=*lp++) */ 
      else
      {
         if (litflg)
         {  errorexit(52,"illegal string wrap");
            kill();
            return 0;
         }
         if (commaflg==2)
         {
            do_inline();
            preprocess();
            source=lp=line;
         }
         else
         {
         /* inline() cannot append to existing inputline, new fcn:append()
            oops, preprocessing sets lptr = 0, therefore saved position 
            must be restored to lptr before return 
         */
            prevpos=lptr;
            append();preprocess();
            lptr=prevpos;
         }
      }
   }
   strcpy(bendline,source);	/* save possible tail on line */
   dest=lptr;
   while (fdest<=linemax)	/* get every character from aline 
   				   including zero delimiter */
   {   line[dest++]=aline[fdest++];
   }
   strcat(line,bendline);
}


/*							*/
/*	Perform a function call				*/
/*							*/
/* called from heir11, this routine will either call	*/
/*	the named function, or if the supplied ptr is	*/
/*	zero, will call the contents of BX		*/

callfunction(ptr)
char *ptr;			/* symbol table entry (or 0) */
{
	int nargs;
        ddt(191,"Calling",ptr);
	nargs = 0;
	if (parmstakpadding) {
		ol("subl $8,%esp");
		Zsp = Zsp - 8;
	}
	arg_bakw();		/* change sequence of arguments */
	blanks();		/* already saw open paren */
	if (ptr == 0)
		zpush();	/* calling BX */
	while (streq(line + lptr, ")") == 0) {
		if (endst())
			break;
		expression();		/* get an argument into bx */
		if (ptr == 0)
			swapstk();	/* if call[bx] swap addr. */
		zpush();		/* push argument or fcn_addr */
		nargs = nargs + 4;	/* or count args and mult 4 */
		if (match(",") == 0)
			break;
	}
	needbrack(")");
	if (ptr)
		zcall(ptr);
	else
		callstk();
	if (parmstakpadding)
		nargs = nargs + 8;
	Zsp = modstk(Zsp + nargs);	/* clean up arguments */
}

/* test is called once from doif
   and simply handles the boolean 
   expression after if
*/
   
test(label)
int label;
{
	needbrack("(");
	expression();
	needbrack(")");
	testjump(label);
}


