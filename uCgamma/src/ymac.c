
/* ### ymac.c process definitions */

#include "y0.h"



addmac()
{	
	int k;
	char sname[NAMESIZE];
	if(symname(sname)==0)
	{	illname();
		kill();
		return;
	}
	k=0;
	while(putmac(sname[k++]));		/* stops when c==0 */
	while(ch()==' ' | ch()==9) gch();	/* skip whites */
	while(putmac(gch()));			/* put the definition */
						/* which includes 
						   trailing whites; this
						   is standard (ok) but
						   possibly only one
						   white space should
						   be included */
	if(macptr>=macmax)error("macro table full");
}


putmac(c)
char c;
{	macq[macptr]=c;
	if(macptr<macmax)macptr++;
	return c;
}

findmac(sname)
char *sname;
{
	int k;
	k=0;
	while(k<macptr)
	{	if(astreq(sname,macq+k,namemax))
		{	while(macq[k++]);	/* skip to mac_value */
			return k;		/* return mac_value indx */
		}
		while(macq[k++]);		/* else pass by id */
		while(macq[k++]);		/* and its mac_value */
	}
	return 0;
}

/* end c_version */
/* this fcn is used for each and every identifier on input lines, */
/* so an asm version will really pay off */
/* asm version accesses vars like _macq */
/*
{
#asm
	push cx		; space for int k;
	push si		; save used register
;	mov bx,4[bp]	; *sname
	xor si,si	; si=k=0
fmac_while:
	cmp _macptr,si	; while (k<macptr) / * rather macndx * / (macptr>si)
	ja fmac@2	; above = ncy .and. nz
	jmp fmac_ret
fmac@2:
	mov -2[bp],si	; save k
			; prepare call to astreq(sname,macq+k,namemax)
	mov ax,8	; namemax
	push ax
	add si,offset _macq
	push si		; macq+k,
	mov bx,4[bp]	; *sname
	push bx
	call _astreq	
	pop cx
	pop cx
	pop cx
	mov si,-2[bp]	; get k == si again for both ways
	or ax,ax	; if true, advance to mac_value
	mov bx,offset _macq
	jz fmac_not	; else advance twice and repeat
fmac@3:
	mov al,[bx+si]	; while (macq[k++]);
	inc si		; advancing to the defined value
	or al,al
	jnz fmac@3
	mov ax,si	; return k
	jmps fmac_x
fmac_not:
	mov al,[bx+si]	; while (macq[k++]);
	inc si
	or al,al
	jnz fmac_not
fmac_skipval:
	mov al,[bx+si]	; while (macq[k++]);
	inc si
	or al,al
	jnz fmac_skipval
	jmp fmac_while
fmac_ret:
	xor ax,ax	; return 0
fmac_x:
	pop si
	pop cx		; remove k from stack
#endasm
}
*/


predefmac(sname, sdef)
char *sname, *sdef;
{
    int k;
    k = 0;
    while (putmac(sname[k++])); /* write name + trailing '\0' */
    k = 0;
    while (putmac(sdef[k++]));  /* write definition + trailing '\0' */
    if (macptr >= macmax)
        errorexit(101,"macro table full");
}
