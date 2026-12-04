
/* ycoa2 new store, rvalue, glocadr, adr2stk, indirect */

#include "y0.h"


int	*xptr;

store(lval)
int *lval;
{
	int  ofs;
	char *sym;
	if (lval[1]==0){
		if (lval[lv_stat]==pendloc) {
			ol("# !! Check! This cannot happen");
			put2sym(lval[lv_sym]);
			putloc(lval);
		}
		else
			putmem(lval[lv_sym]);
	}
					/* lval[1]>0 means local var */
	else if (lval[lv_stat]==onstk) {
		zpop();
		if (lval[1]==cint)
			ol("movl %eax,(%esi)");	/* [SI],AX;"); */
		else
			ol("movb %al,(%esi)");	/* [SI],AL"); */
	}
	else
	{
		sym=lval[lv_sym];
		if (sym==0){errorexit(40,"Intern.store error");}
		xptr = sym+symt_offset;
		ofs = *xptr;
		if (lval[1]==cint)
			ot("movl %eax,");
		else
			ot("movb %al,");
		outdec(ofs);
		outstr("(%ebp)");
		nl();
	}
}

store_secondary(lvalb)
int lvalb[];
{
	int  ofs;
	char *sym;
	if (lvalb[1]==0){
		putsec2mem(lvalb[0]);
	}
					/* lval[1]>0 means local var */
	else if (lvalb[2]==onstk) {
		zpop();
		if (lvalb[1]==cint)
			ol("movl %ebx,(%esi)");	/* [SI],AX;"); */
		else
			ol("movb %bl,(%esi)");	/* [SI],AL"); */
	}
	else
	{
		sym=lvalb[0];
		if (sym==0){errorexit(41,"Intern.store error");}
		xptr = sym+symt_offset;
		ofs = *xptr;
		if (lvalb[1]==cint)
			ot("movl %ebx,");
		else
			ot("movb %bl,");
		outdec(ofs);
		outstr("(%ebp)");
		nl();
	}
}

/* new: Thu Nov 20 13:52:46 CET 2025 movd to y0.h define lvalsize 6*/

store_local_primary(lvaltarget, lvalsource)
    int lvaltarget[lvalsize],lvalsource[lvalsize];
{
    int ofs;
    int *xptr;
    char *sym;
    comment();
    outstr("assign to local int, no push-pop\n");
    sym = lvaltarget[0];
    if (sym == 0) {
        errorexit(340, "Intern.store error\n"); /*perhaps not needed?*/
    }
    xptr = sym + symt_offset;
    ofs = *xptr;
    if (lvaltarget[lv_legacy] == cint)
        ot("movl %eax,");
    else
        ot("movb %al,");
    outdec(ofs);
    outstr("(%ebp)");
    nl();
}



put2sym(sym)
char *sym;
{
	ot("MOV ");outname(sym);
	outstr(",");
}

putloc(lval)
int lval[];
{
	int ofs;
	char *sym;
	sym = lval[lv_sym];
	if (sym==0)errorexit(42,"Invalid put local variable, putloc()");
	xptr=sym+symt_offset;
	ofs=*xptr;
	outdec(ofs);
	outstr("[BP]");
	nl();
}



/* You now have a clear semantic split:

LOCAL ARRAY ==> produce address  (frame2prim)
POINTER     ==> value already is address
SCALAR      ==> produce value

So rvalue() should eventually become something like:

if scalar  ==> load value
if pointer ==> load value (address)
if array   ==> produce address
if indirect ==> dereference
  
   lval[lv_sym] is address in symtable (if any)
   lval[lv_lv_legacy] is type/size of object (1 or 4, char or int32)
	         but only if object is a primary object
	         described in the symbol table, else == 0
   lval[lv_stat] helps determine what is in primary right now.
	valin1	 16
 	pendloc	 32	pending access to local variable
	adrin1	 64
	onstk	128
*/


rvalue(lval)
int *lval;
{
    char *obj;
    ol("#enter rvalue");
    if ((lval[lv_sym] != 0) & (lval[lv_legacy] == 0)) {      /* is glb var */
        /* [lv_legacy] is zero for globvar */
        getmem(lval);
    } else {
        if (lval[lv_stat] == pendloc) {
            pindirec(lval);
            lval[lv_stat] = 0;
        } else
            indirect(lval);
    }
    lval[lv_stat]=valin1;
    ol("#end rvalue");
    return 0;
}


pindirec(lval)
int lval[];
{
char *sym;
int ofs;
        ol("#enter pindirec");
	sym=lval[lv_sym];
	if (sym==0)
	{	errorexit(43,"ycoa2, pointer indirect address mode, pindirec:",
                          "Missing addr. info.");
		return;
	}
	xptr=sym+symt_offset;
	ofs=*xptr;
	if(lval[1]==cchar)
	{
		ot("movsbl ");
		outdec(ofs);
		outstr("(%ebp),%eax");
		nl();
		/* ol("cbw"); not needed, movsbl takes care of
		 * that */
	}
	else
	{
		ot("movl ");
		outdec(ofs);
		outstr("(%ebp),%eax");
		nl();
	}
        ol("#end pindirec");
}




/* called once from rvalue(), this routine does not know when 	*/
/* the address in ax is loaded - or if there is one at all 	*/
/* lval[1] true meant ax pointed at something, now lval[2] 	*/
/* has that function, 						*/
/* else lval[1] is type of object at label lval[0==lv_sym]		*/


indirect(lval)
int lval[];
{
    ol("#enter indirec");
    if (lval[lv_stat] != adrin1) {
        ol("#enter indirect");
        outstr("#sym==");
        outstr(lval[lv_sym]);
        outstr(" lval[1]==");
        outdec(lval[1]);
        nl();
    }
/* if obj is an array and has address in r1 (we know it has) then we must not
 * fetch the value of the first element now.
   if (lval[lv_flags] & LVF_BRACK_DONE) works only for special case "iarray + v;"
   not for "*(iarray + v);" dax: CHANGE:
 */
        if (lval[lv_flags] & LVF_IS_ARRAY)    ol("#is-array");
        if (lval[lv_flags] & LVF_IS_POINTER)  ol("#is-ptr");
        if (lval[lv_flags] & LVF_NEEDS_DEREF) ol("#needs deref");
        if (lval[lv_flags] & LVF_BRACK_DONE)  ol("#arraybrack-done");
        if (lval[lv_sym]) {
            comment(); ol(lval[lv_sym]);
        } else {
            ol("#invalid lval0?"); 
        }

        if (lval[1] == cint)
            ol("movl (%eax),%eax");
        else {
            ol("movsbl (%eax),%eax");
            /* ol("CBW"); is signed move. Check for unsigned! */
        }
    ol("#end indirect");
}


adr2stk(lval)	
int *lval;
{
    if (lval[lv_stat]==pendloc) errorexit("43", "Temporary errorexit"); /*rm!*/
    zpush();
    lval[lv_stat]=onstk;
}

/* getlocadr() get local variable address. 
 * lea, load effective address, is most efficient, really. e.g.
 * lea bx,4567[bx+si] ;; or in at&t syntax:
 * lea $4567(%ebx+%esi),%ebx
 * which adds bx and si and adds 4567 to the result and 
 * then loads the result thereof into bx!
 * ex: mov bx,100 ! mov si,120 ! lea bx,2[bx+si]
 * thereafter is bx==222;
 */

/* getlocadr gets address of local into %EAX primary.
 * I have left the semicolon comment ";Warning etc. " as a kind
 * of watchdog. It has never occurred, so logic of code seems ok.
 * "as" or gas, the assembler in use, would die on the semicolon.
 */

extern int pendloc_cnt;

getlocadr(lval)
int lval[];
{
	int ofs;
	char *sym;
        
        ol("#getlocadr leal \n");
	if (lval[lv_stat] == adrin1) {
		ol("#Warning: getlocadr twice"); /* comment C60808 debug */
                return 0;
	}
	lval[lv_stat] = adrin1;
	sym = lval[lv_sym];
	if (sym == 0)
		errorexit(44,"getlocadr(), internal error.");
	xptr = sym + symt_offset;
	ofs = *xptr;
	ot("leal ");
	outdec(ofs);
	outstr("(%ebp),%eax");
	nl();
}



emit_addl(symptr)
char *symptr;
{
    int ofs;
    fieldptr = symptr + symt_offset; 
    ofs = *fieldptr;
    ol("#emit_addl");
    ot("addl ");
    outdec(ofs);
    outstr("(%ebp),%eax"); nl();
    return 0;
}

/* if later we want to do fast-add even for arrays and pointers we will need
 * these two helper functions.

ld_rightop_scaled(symptr)
int *symptr;
{
    ;
}

emit_leftadd(lval)
int lval[lvalsize];
{
    ;
}
*/


increase_pointedto(lval)
    int *lval;
{
    /* increase stored objec if any */
    /* assuming it is a scalar, LVF_SCALAR, can we assert?*/
    if (lval[lv_size] == 1) {
       ol("incb (%eax)");
       ol("movsbl (%eax),%eax");
    }
    else 
    if (lval[lv_size] == 4) {
       ol("incl (%eax)");
       ol("movl (%eax), %eax");
    }
    else
       errorexit(590,"internal error at increase_pointedto");
}

decrease_pointedto(lval)
    int *lval;
{
    if (lval[lv_size] == 1) {
       ol("decb (%eax)");
       ol("movsbl (%eax),%eax");
    }
    else 
    if (lval[lv_size] == 4) {
       ol("decl (%eax)");
       ol("movl (%eax), %eax");
    }
    else
       errorexit(591,"internal error at decrease_pointedto");

}
