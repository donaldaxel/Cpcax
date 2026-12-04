
/* ycoa1.c: gen. assembly language statements with ax as primary register */

#include <stdio.h>
#include "y0.h"
#include "ybld_id.h"


/* try to track register use #include <trackcpu.h> */

/* getmem called once from rvalue */
/* Fetch a static memory cell into the primary register */
/* *sym is always an lval (pointer) to symtbl entry	*/

getmem(lval)
int lval[];
{
    char *sym;
    sym = lval[lv_sym]; fieldptr = sym + NAMESIZE;

    if ((fieldptr[xsymt_kind] != pointer) & (fieldptr[xsymt_btype] == cchar)) /* if type char */
    {
        /* char -> int promotion: sign-extend byte into 32-bit register */
        ot("movsbl ");
        outname(sym);
        outstr(",%eax\n");    /* <<-- was %al (wrong), must be %eax */
        /* if unsigned char you would prefer movzbl (zero-extend) */
    }
    else                    /* else type integer or pointer */
    {
        ot("movl ");
        outname(sym);
        outstr(",%eax\n");
    }
    lval[lv_stat] = valin1;
}



/* Store the primary register into the specified */
/* static memory cell - */
putmem(sym)
char *sym;
{
    fieldptr = sym + NAMESIZE;  /* need an int ptr for the flag fields */
    if ((fieldptr[xsymt_kind] != pointer) & (fieldptr[xsymt_btype] == cchar))
        ot("movb %al,");
    else
        ot("movl %eax,");
    outname(sym); /* remember identifier(name) is a character array from
                     beginning of the symtab entry, and in this function
                     we "cast" the *sym as a char *sym */
    nl();
}

/* Store the secondary register into the specified */
/* static memory cell - */
putsec2mem(sym)
char *sym;
{
    fieldptr = sym + NAMESIZE;  /* need an int ptr for the flag fields */
    if ((fieldptr[xsymt_kind] != pointer) & (fieldptr[xsymt_btype] == cchar))
        ot("movb %bl,");
    else
        ot("movl %ebx,");
    outname(sym);
    nl();
}


/* Cpcax:2025: refactor part of emitting constant */
/* For arrays the total byte size is output. The bas element size is not
 * available in symt_btype which stands for basic-type. */

emitsize(symstruc)
char *symstruc;
{
    int vsize;
    fieldptr = symstruc + NAMESIZE; /* casting ptr to *int */
    vsize = fieldptr[xsymt_objsize];
    immed();
    outbyte('$');
    outdec(vsize);
    outstr(",%eax");
    nl();
    return 1;
}

emittypesize(sname)
char *sname;
{
    if (strcmp("int", sname) == 0) {
        emitconst(4);
    } else if (strcmp("char", sname) == 0) {
        emitconst(1);
    } else errorexit(351,"sizeof(type) failed");
    return 1;
}

emitconst(size)
int size;
{
        immed();
        outbyte('$');
        outdec(size);
        outstr(",%eax");
        nl();
}


constant(val)
int val[];
{
	if (number(val)) {
		immed();
		outbyte('$');
	} else if (pstr(val)) {
		immed();
		outbyte('$');
	} else if (qstr(val)) {
		immed();outbyte('$');printlabel(litlab);outbyte('+');
	} else return 0;
	outdec(val[0]);
	outstr(",%eax");
	nl();
	return 1;
}




pstr(val)
int val[];
{
	int k;
	char c;
	k=0;
	if (match("'")==0) return 0;
	while((c=gch())!=39)
		k=(k&255)*256 + (c&127);
	val[0]=k;
	return 1;
}


qstr(val)
int val[];
{
	if (match(quote)==0) return 0;
	val[0]=litptr;
	while (ch()!='"'){
		if(ch()==0)break;
		if(litptr>=litmax){
			errorexit(77,"string space exhausted");
		}
		litq[litptr++]=meta();
	}
	gch();
	litq[litptr++]=0;
	return 1;
}

meta()
{
	int c;
	if (ch()==BACKSLASH)
	{
		gch();			/* eat backslash */
					/* and if special eat next too */
					/* EOL is sys/vers dependent */
					/* rest are std ascii */
		if (ch()=='n') {c=EOL;gch();}
		else if (ch()=='h') {c=BSP;gch();}
		else if (ch()=='t') {c=TAB;gch();}
		else if (ch()=='l') {c=EOL;gch();}
		else if (ch()=='r') {c=CR;gch();}
		else if (ch()=='e') {c=ESC;gch();}
		else if (ch()=='a') {c=ALERT;gch();}
		else if (ch()==BACKSLASH) {c=BACKSLASH;gch();}
		else c=gch();
	}
	else c=gch();
	return c;
}

zpreamb()
{					/* save ebx for glibc start.c */
	int push;
	push = 0;

	ol("pushl %ebp");
	ol("movl %esp,%ebp");
        if (savebx) {
                ol("pushl %ebx");
		push = 4;
	}
	if (savesi) {
                ol("pushl %esi");
		push = push + 4;
	}
	if (savedi) {
                ol("pushl %edi");
		push = push + 4;
	}
        Zsp = Zsp - push;
}

/* Return from fcn */
zret()
{
	/* better adjust sp and pop
	if (savebx){
		ol("movl -4(%ebp),%ebx");
		ol("movl -8(%ebp),%esi");
		ol("movl -12(%ebp),%edi");
	}
	*//* for now esi will always mean bx,si and di.*/
	if (savebx & savesi & savedi) {
		modstk(-12);
		ol("popl %edi");
		ol("popl %esi");
		ol("popl %ebx");
		ol("popl %ebp");
		ol("ret");
	} else if (savebx)
		ol("movl -4(%ebp),%ebx");
	ol("movl %ebp,%esp");
        ol("popl %ebp");
	ol("ret");
}


/* Begin a comment line for the assembler */
comment()
{	outbyte('#');
}


/* Put out assembler info before any code is generated */
header()
{
	comment();
	outstr(BANNER);
	nl();
	comment();
	outstr(VARIETY);
	nl();
        comment();
        outstr(BUILD_ID);
        nl();
	comment();
	nl();
	ol(".text");
	ot(".align 4\n");
	/* if (seggrp) */
		/* ol("CGROUP	group	_TEXT,CODE"); */
}


/* Print any assembler stuff needed after all code */
/* dax: why is "quote" astring instead of a byte, outbyte(quot);??? */
/* file "ybuild_id.c" will later be updated by build script */
extern char *bld_id;
extern int pendloc_cnt;

trailer()
{
	nl();
	nl();
	ot(".ident ");
	outstr(quote);
	outstr(BUILD_ID);
        outstr(quote);
	nl();
        /*added*/
        comment();
        ot("pendloc status assigned ");
        outdec(pendloc_cnt);
        ol(" times.");
}



/* Print out a name such that it won't annoy the assembler	*/
/* by matching anything reserved, like opcodes.)		*/

outname(sname)
char *sname;

{	int len, i;

	/* outbyte('_');		removed to simulate gcc */
	len = strlen(sname);
        if (debug & (len > (asmpref+asmsuff))) printf("# Warning: Long identifier\n");
	if (len>(asmpref+asmsuff)) {
		i = asmpref;
		len = len-asmpref-asmsuff;
		while(i-- > 0)
			outbyte(*sname++);
		while(len-- > 0)
			sname++;
		while(*sname)
			outbyte(*sname++);
	} else
		outasm(sname);
}




/* Swap the prim and secondary registers */
swap()
{
	ol("xchg %eax,%esi");
}


/* Print partial instruction to get an immediate value */
/* into the primary register. Intel syntax: mov ax,const */

immed()
{
	ot("movl ");
}

/* new version for GNU as. gets ptr, w/ name, as parameter */
/* load register 1 with immediate address value */
adr2prim(ptr2sym)
char *ptr2sym;
{
	ot("movl $");
	outstr(ptr2sym);
	outstr(",%eax\n");
}

/* dax C60310: looks like getlocadr() xpt is global helpvar (bad)
 * and it seems ot and outstr are the same, too - TODO */

load_local_array_addr(lval)
int lval[lvalsize];
{
    int ofs;
    char *symtabent;
    char *ptr2ofs;
    ol("#DDT:load_local_array_addr(), only called from primary if local array\n");

    symtabent = lval[lv_sym];
    ptr2ofs = symtabent + symt_offset; /* charcount to field with stack offset */
    iptr = ptr2ofs;
    ofs = *iptr; /* cast equiv, xptr = (int) *ptr2ofs */
    ot("leal ");
    outdec(ofs); 
    outstr("(%ebp),%eax");
    nl();
}




/* Push the prim register onto the stack */
zpush()
{
	ol("pushl %eax");
	Zsp=Zsp-4;
}
/* Pop the top of the stack into the secondary register */
zpop()
{
	ol("popl %esi");
	Zsp=Zsp+4;
}

/* mov res from heir8 to count-reg */
zb2c()
{
	ol("movl %eax,%ecx");
}


/* get object into prim */
zpop1()
{
	ol("popl %eax");
	Zsp=Zsp+4;
}


/* Swap the prim register and the top of the stack */
swapstk()
{
	ol("movl %esp,%ebx");
	ol("xchgl (%ebx),%eax");
}


/* Call the specified subroutine name */
zcall(sname)
char *sname;
{
	ot("call ");
	outname(sname);
	nl();
	addext(sname,userfunc);
}


/* Call a run-time library routine */
callrts(sname)
char *sname;
{
	ot("call ");
	outasm(sname);
	nl();
	addext(sname,rtsfunc);
}

/* ### cpcn-43 */
/* Perform subroutine call to value on top of stack */
callstk()
{
	immed();
	errorexit(78,"callstk blocked in current version"); /* TODO: */
	ot("$+11");		/* offset to jmp instruction */
	nl();
	swapstk();		/* swap ax with current stkptr */
	ol("JMP AX");		/* could use call [bx]? */
	Zsp=Zsp-2;
}


/* Jump to specified internal label number */
jump(label)
int label;
{
	ot("jmp ");
	printlabel(label);
	nl();
}


/* Test primary register, continue if ok, else jump to false-label */
testjump(label)
int label;
{
	int when0;
	when0 = getlabel();
	zor_prim();
	ot("jnz ");		/* JNZ $+5"); */
	printlabel(when0);
	nl();
	jump(label);
	ol(".align 4");
	printlabel(when0);
	col();nl();
}


/* inappropriate name for fcn whose job is to set 
   flags on primary registers content 
*/
zor_prim()			/* zorbx() */
{
	ol("orl %eax,%eax");
}

zxor_prim()
{
	ol("xorl %eax,%eax");
}

zjz(label)
int label;
{
	ot("jz ");
	printlabel(label);
	nl();
}

zjmp(label)
int label;
{
	ot("jmp ");
	printlabel(label);
	nl();
}

/* Print pseudo-op to define a byte */
defbyte()
{
	ot(".byte ");
}

res_byte(sz)
int sz;
{
	outdec(sz);
	outstr(",1\n");
}

/* Print pseudo-op to define a word */
defword()
{	ot("DW ");
}

res_int(size)
int size;
{
	outdec(size << 2);
	outstr(",4\n");
}

resword()
{
	ot("RW ");
}


/* Modify the stack pointer to value indicated *//* Dax Chg.C50725*/
modstk(newsp)
int newsp;
{
    int k, pad;

    /* Align downward to 4 bytes */
    pad = (4 - (newsp % 4)) & 3;
    if (pad) newsp = newsp - pad;

    k = newsp - Zsp;
    if (k == 0)
        return newsp;

    outstr("# modstak "); outdec(k); outbyte(EOL);

    ot("addl $");
    outdec(k);
    outstr(",%esp");
    nl();

    return newsp;
}



/* Double the prim register */
doublereg()
{
	ol("addl %eax,%eax");
}

quadreg()
{
	ol("addl %eax,%eax");
	ol("addl %eax,%eax");
	/* better? TODO ol("mov cl,2 \n sall %cl,%eax"); */
}


/* Add the prim and secondary registers */
/*	(results in prim) */
zadd()
{	ol("addl %esi,%eax");
}

/* Subtract the prim register from the secondary */
/*	(results in prim) */
zsub()
{
	ol("subl %esi,%eax");   /* SUB AX,SI"); */
	ol("neg %eax");         /* NEG AX");    */
}


/* Multiply the prim and secondary registers */
/*	(results in prim */
mult()
{	/*callrts("ccmult");*/
	ol("imull %esi,%eax");
}


/* Divide the secondary register by the prim */
/*	(quotient in prim, ignore remainder in secondary) */
div()
{	/* callrts("ccdiv");*/
	ol("xchgl %esi,%eax");		/* XCHG AX,SI"); */
	ol("cdq");
	ol("idivl %esi");		/* IDIV SI"); */
	/* ol("movl %edx,%esi"); */
}


/* Compute remainder (mod) of secondary register divided */
/*	by the prim */
/*	(remainder in prim, quotient in secondary) */
zmod()
{
	ol("xchgl %esi,%eax"); /* XCHG AX,SI"); */
	ol("cdq");             /* see info as, mach.dep. CWD"); */
	ol("idivl %esi");      /* IDIV SI"); */
	ol("movl %edx,%eax");  /* MOV AX,DX"); */
}


/* Inclusive 'or' the prim and the secondary registers */
/*	(results in prim) */
zor()
{	ol("orl %esi,%eax");   /* OR AX,SI"); */
}


/* Exclusive 'or' the prim and seconday registers */
/*	(results in prim) */
zxor()
{	ol("xorl %esi,%eax");  /* XOR AX,SI"); */
}
/* 'And' the prim and secondary registers */
/*	(results in prim) */
zand()
{	ol("andl %esi,%eax");  /* AND AX,SI"); */
}


/* Arithmetic shift right the secondary register number of */
/* 	times in prim (results in prim) */
asr()
{	ol("sarl %cl,%eax");   /* SAR AX,CL"); */
}
/* Arithmetic left shift the secondary register number of */
/*	times in prim (results in prim) */
asl()
{	ol("sall %cl,%eax");   /* SAL AX,CL"); */
}
/* Form two's complement of prim register */
neg()
{	ol("negl %eax");       /* NEG AX"); */
}
/* Form one's complement of prim register */
com()
{	ol("notl %eax");       /* NOT AX"); */
}


/* Increment primary register by one */
inc()
{	ol("incl %eax");       /* INC AX"); */
}

/* Copy primary to secondary, incr. and store secondary */
inc_store(lvala)
int lvala[];
{
	ol("movl %eax,%ebx");
	ol("inc %ebx");
	store_secondary(lvala);
}

/* Increment primary register scaled for int-size */
inc4()
{	ol("addl $4,%eax");
}

/* Copy primary to secondary, increment(4) and store secondary */
inc4_store(lvalb)
int lvalb[];
{
	ol("mov %eax,%ebx");
	ol("addl $4,%ebx");
	store_secondary(lvalb);
}

/* Decrement the prim register by one */
dec()
{
	ol("decl %eax");
}

/* Copy primary to secondary, decrement and store secondary */
dec_store(lvalc)
int lvalc[];
{
	ol("movl %eax,%ebx");
	ol("decl %ebx");
	store_secondary(lvalc);
}

/* Decrement primary register scaled for int-size */
dec4()
{
	ol("subl $4,%eax");
}

/* Copy primary to secondary, decrement 4 and store secondary */
dec4_store(lvald)
int lvald[];
{
	ol("movl %eax,%ebx");
	ol("subl $4,%ebx");
	store_secondary(lvald);
}

/* Following are the conditional operators */
/* They compare the secondary register against the prim */
/* and put a literal 1 in the prim if the condition is */
/* true, otherwise they clear the prim register */


/* Test for equal */
zeq()
{
	/* callrts("cceq"); */
	int labelf;
	int labelt;
	labelf = getlabel();
	labelt = getlabel();
	ol("subl %esi,%eax");
	ot("jnz ");
	printlabel(labelf);
	nl();
	ol("incl %eax");
	jump(labelt);
	printlabel(labelf);
	outstr(": \n");
	ol("xorl %eax,%eax");
	printlabel(labelt);
	outstr(": \n");
/*
	ol("SUB AX,SI");
	ol("JNZ $+5");
	ol("INC AX");
	ol("JMPS $+4");
	ol("XOR AX,AX");
*/

}
/* Test for not equal */
zne()
{	/*callrts("ccne");*/
	int labelf;
	labelf = getlabel();
	ol("subl %esi,%eax");
	ot("jz ");
	printlabel(labelf);
	nl();
	ol("xorl %eax,%eax");
	ol("inc %ax");
	printlabel(labelf);
	outstr(": \n");

/*
	ol("SUB AX,SI");
	ol("JZ $+5");
	ol("XOR AX,AX");
	ol("INC AX");
*/
}
/* Test for less than (signed) */
zlt()
{	callrts("ccalt");
}
/* Test for less than or equal to (signed) */
zle()
{	callrts("ccale");
}
/* Test for greater than (signed) */
zgt()
{	callrts("ccagt");
}
/* Test for greater than or equal to (signed) */
zge()
{	callrts("ccage");
}
/* Test for less than (unsigned) */
ult()
{	callrts("ccault");
}
/* Test for less than or equal to (unsigned) */
ule()
{	callrts("ccaule");
}
/* Test for greater than (unsigned) */
ugt()
{	callrts("ccaugt");
}
/* Test for greater than or equal to (unsigned) */
uge()
{	callrts("ccauge");
}

/* eof ycoa1.c */
