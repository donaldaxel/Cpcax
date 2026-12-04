/* ### ylin.c, match, amatch, parser input buffer handling */
/* ch() and gch() can be optimized using #asm, but no real need */
/* outbyte() is ugly, still, compile time is less than a second */

#include <stdio.h> /* not gcc stdio - is kinda fake. */
#include "y0.h" 



kill()
{	lptr=0;
	line[lptr]=0;
}



inbyte()
{
	while (ch() == 0) {
		if (eof)
			return 0;
		do_inline();	/* append new lines if neccessary */
		preprocess();
	}
	return gch();
}


/* really subject for optimization */

do_inline()
{
        int newc,ifil;

	while(1) {	
		if (input1==0) {
			eof=1;
			return;
		}				/* we know input is open */
		if ((ifil=input2)==0) ifil=input1; 
		kill();				/* lptr=0 and line[0]=0 */
		while ((newc=fgetc(ifil)) != EOF)
		{ 
			if ((newc==EOL)|(newc==CR)|(lptr>=linemax))
				break;
			line[lptr++] = newc;
		}
		line[lptr]=0;		/* append null */
		lineno++;		/* have read one more line */
		if (newc <= 0) {	/* i.e.eof */
			fclose(ifil);
			if (input2)
				endinclude();
			else	
				{input1=0;eof=1;}/* flag eoinp */
		}
		if (lptr) {			/* len>0 */
			if((ctext)&(cmode)) {	/* c-prog in asm.file */
				comment();	/* semicol. */
				outstr(line);	/* write line */
				nl();		/* app newlin */
			}
			lptr=0;			/* reset for fcn ch() */
			return;
		}
	}
}

/* append a source line to existing, being-processed line
   do not alter lptr - do not change existing line.
   only used by arg_bakw, when reversing arguments for callfunc 
*/
   
append()
{
int newc,isrc;
int l2x;
char lin2[80];

	while(1) {	
		if (input1==0) {
			eof=1;return;
		}				/* we know input is open */
						/* so just ck include isrc */
		if ((isrc=input2)==0) isrc=input1;
		l2x=0;
		while ((newc=fgetc(isrc)) > 0) {		/* get it */
			if (newc==CR) break;
			if ((newc==EOL)|(l2x>=79)) break;
			lin2[l2x++] = newc;
		}
		lin2[l2x]=0;		/* append null */
		lineno++;		/* have read one more line */
		if (newc <= 0) {	/* i.e.eof */
			fclose(isrc);
			if (input2)
				endinclude();
			else	
				input1=0;		/* flag eoinp */
		}
		if (l2x)			/* len>0 */
		{	if((ctext)&(cmode))	/* c-prog in asm.file */
			{	comment();	/* semicol. */
				outstr(lin2);	/* write line */
				nl();		/* app newlin */
			}
			strcat(line,lin2);	/* append newly read */
			return;
		}
		else errorexit(254,"Internal input error");
	}
}


/* blanks() calls input and preprocess line, return lptr -> next non-blank */
/* ch returns [lptr], gch advances lptr */

blanks()
{
        while (1) {
                while (ch() == 0) {
                        do_inline();
                        preprocess();
                        if (eof)
                                break;
                }
                if (ch() == ' ')
                        gch();
                else if (ch() == 9)
                        gch();
                else
                        return;
        }
}




/* amatch reads and preproc. via blanks() 
   then matches identifiers, max 8 (len) chrs, and if ok 
   advances past last character of identifiers longer than 8 chrs. 
*/

amatch(lit, len)
char *lit;
int len;
{
    int k;
    /* printf("amatch lit: %s\n",lit); */
    blanks();
    if (k = astreq(line + lptr, lit, len)) {	/* if lit is in line */
	lptr = lptr + k;
	while (an(ch()))
	    inbyte();
	return 1;
    }
    /* printf("amatch returns false\n"); */
    return 0;
}





/* match tests literal string for equality using streq and 
   if match advances lptr beyond equal string-part */

match(lit)
	char *lit;
{
	int k;
	blanks();
	if (k = streq(line+lptr, lit)) {
		lptr = lptr + k;
		return 1;
	}
 	return 0;
}


/* return current character */
ch()
{
	return(line[lptr]);
}
/*
#asm
xor ah,ah
mov bx,_lptr
mov al,_line[bx]
#endasm
*/


/* lookahead at next character, do not consume it */
/* This is not "return next token", and it is OK to return 0 */
nch()
{
	if(ch()==0)return 0;
	else return(line[lptr+1]);
/*
#asm
xor ah,ah
mov bx,_lptr
mov al,_line[bx]
or al,al	; if (ch()==0) return 0;
jz i@1
mov al,_line+1[bx]
i@1:
#endasm
*/

} /* end nch() */


/* get next character and consume it */
gch()
{
	if(ch()==0)return 0;
		else return(line[lptr++]);
/*
#asm
xor ah,ah
mov bx,_lptr
mov al,_line[bx]
or al,al
jz i@2
inc _lptr
i@2:
#endasm
*/
}




/* in order to gain portability and easy install on new targets
 * this function, outbyte(), should be the place where every
 * output ends up sending one byte at a time. However, in a
 * production version this would be inefficient if we cannot
 * make putchar an inline fcn.
 */

outbyte(c)
char c;
{
	if (c==0)
                return 0;
	if (outfd) {
	        if (fputc(c,outfd)<=0) {
                        out_close();
			pl("Output file error");
			exit(255);		/* fast abort */
		}
	}
	else putchar(c);
	return c;
}

outstr(ptr)
char *ptr;
{
	while(outbyte(*ptr++));
}


/* write text for the assembler to read (could be uppercase) */
/* not comments */
outasm(ptr)
char *ptr;
{
	while(outbyte(*ptr++));
}


/* these functions are simply included to improve readability.
 * Should be inlined functions!  */

nl()
{
	outbyte(EOL);
}

tab()
{
	outbyte(TAB);
}

col()
{
	outbyte(58);
}

bell()
{
	outbyte(ALERT);
}


ol(ptr)
char ptr[];
{
	ot(ptr);
	nl();
}

ot(ptr)
char ptr[];
{
	tab();
	outasm(ptr);
}



outdec(number)
int number;
{
    int k, zs;
    char c;
    zs = 0;
    k = 1000000000;
    if (number == (-2147483647 - 1)) {
        outstr("-2147483648");
        return;
    }
    if (number < 0) {
        number = (-number);
        outbyte('-');
    }
    while (k >= 1) {
        c = number / k + '0';
        if ((c != '0') | (k == 1) | (zs)) {
            zs = 1;
            outbyte(c);
        }
        number = number % k;
        k = k / 10;
    }
}




pl(str)
char *str;
{
	cprintf("\n%s",str);
}

putt(str)
char *str;
{
	cprintf("%s",str);
}


