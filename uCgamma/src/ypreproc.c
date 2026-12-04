
/* file ypreproc.c as old ypre.c but with #asm directive and more */

#include <stdio.h>
#include "y0.h"


/*                                      */
/*      "asm" pseudo-statement          */
/*                                      */
/* enters mode where assembly language statement are */
/*      passed intact through parser    */

doasm()
{
    cmode = 0;			/* mark mode as "asm" */
    while (1) {
	do_inline();		/* get and print lines */
	if (match("#endasm"))
	    break;		/* until... */
	if (eof)
	    break;
	outstr(line);
	nl();
    }
    kill();			/* invalidate line */
    cmode = 1;			/* then back to parse level */
}



/* ### ypre.c */

int iflevel,skiplevel;

ifline()
{
   int yep;
   yep=0;
   while(1) {
      if (yep) do_inline();
      yep=1;
      if (eof)
         return;
      if (match("#ifdef")) {
         ++iflevel;
         if (skiplevel) continue;
         blanks();
         if (findmac(line+lptr)==0)
            skiplevel=iflevel;
         continue;
      }
      if (match("#ifndef")) {
         ++iflevel;
         if (skiplevel) continue;
         blanks();
         if (findmac(line+lptr))
           skiplevel=iflevel;
         continue;
      }
      if (match("#else")) {
         if (iflevel) {
            if(skiplevel==iflevel) skiplevel=0;
            else if(skiplevel==0)  skiplevel=iflevel;
         }
         else error("#else without preceding #if");
         continue;
      }
      if (match("#endif")) {
         if (iflevel) {
            if (skiplevel==iflevel) skiplevel=0;
            --iflevel;
         }
         else error("#endif without preceding #if");
         continue;
      }
      if (skiplevel) continue;
      if (ch()==0) {
          continue;
      }
      break;
   }
}



/* only called from inbyte() and blanks() */
/* main loop stops at end of line, ch==0  */
/* but both callers repeat until ch!=0 or eof */

preprocess()
{
int k;
char c,sname[NAMESIZE];

   if (cmode==0)
      return;
   mptr=lptr=0;
   ifline();
   while(ch())
   {
      if((ch()==' ')|(ch()==9))
         predel();
      else if(ch()=='"')
         prequote();
      else if(ch()==39)
         preapos();
      else if((ch()=='/')&(nch()=='*'))
         precomm();
      else if(alpha(ch()))   /* from an() */
      {
         k=0;
         while(an(ch())) {
            if (k<namemax) sname[k++]=ch();
               gch();
         }
         sname[k]=0;
         if(k=findmac(sname))
            while(c=macq[k++])
               keepch(c);
         else
         {	/* k==0; couldn't find sname in macro pool */
		/* so it must be an ident, pass it on */
         while(c=sname[k++])
               keepch(c);
         }
      }
      else keepch(gch());
   }
   keepch(0);
   if(mptr>=mpmax)error("line too long");
   strcpy(line,mline);
   if (preproc_only) fprintf(prepfd,"%s\n",mline);
   lptr=0;			/* mline is moved back into line */
   ddt(100,"preproc.line:",line);
   /* printf("-E implementation: %s\n",line); showed that yes we have
    * the preprocessed lines here in the input buffer. -E needs just to
    * write them into a designated "preproc-file".
    */
}


keepch(c)
char c;
{
   mline[mptr]=c;
   if(mptr<mpmax)mptr++;
   return c;
}

predel()
{
   keepch(' ');
   while((ch()==' ') | (ch()==9))  gch();
}

prequote()
{
   keepch(ch());
   gch();
   while(ch()!='"')
   {
      if(ch()==0)
      {
         error("missing quote");
         break;
      }
      keepch(gch());
   }
   gch();
   keepch('"');
}

preapos()
{
   keepch(39);
   gch();
   while(ch()!=39)
   {
      if(ch()==0)
      {
         error("missing apostrophe");
         break;
      }
      keepch(gch());
   }
   gch();
   keepch(39);
}



/* why did cpc have a special fcn inchar() here ?			*/
/* now use ch() which doesn't automatically pickup a new line if eol	*/
/* therefore test for (ch()==0) which means eol.			*/
/* and also test for eof */
/* this is as optimized as possible */
/* that ch() gch() and nch() does not check for eol and possibly call */
/* inline makes them faster */
/* however this suggests that bugs may be found around eol handling	*/
/* as e.g. line splits right after operators: if (ax=="\n"mm) do_a();	*/
/* or fcn() parenthesis on separat line etc. */

precomm()
{
   gch();gch();				/* eat comment start	*/
   while(((ch()=='*')&(nch()=='/'))==0) 	/* find comment end	*/
   {
      if (ch()==0){
         do_inline();
         if (eof) break;
      }
      else gch();
   }
   gch();gch();		/* eat ending comment delimiter */
}

