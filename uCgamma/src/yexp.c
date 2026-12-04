
/* yexp, simple expression parser,
 */

#include "y0.h"


/* differences from caprock systems small-c (cpc) addressing
 * improved, getlocadr+zpush replaced by improved indirect()
 */

/* lval[0] = lval[lv_sym] = ptr to symtbl-entry, 
 * lval[1] = lval[kind] was type (int or char, 1 or 4) 
 *                      or 0 for const and for functions */
/* but that is changed as of April 11, 2026 because it was inconsistent */
/* it used 0 as signal that it was a global scalar */


/* address on stack if needed by adr2stk(); address-expressions may be  */
/* calculated and expressed in asm.statements by using info in lval[]   */
/* initialized in store() and rvalue() */

/* rvalue() outputs asm statements for getting value indicated by       */
/* lval into primary register, %eax */

/* store() is the opposite, storing %eax at address indicated by lval() */

/* All heirs call heir+1 before proceeding to do their own work         */
/* heir1 only returns true if heir2 does.                               */
/* Return value, k, indicates whether we have an lvalue                 */

/* Each heir represents an operator priority-level */


int pendloc_cnt;


expression()
{
    int lval[lvalsize];
    memset(lval,0,lvalsize*4); /* memset counts in bytes */
    ddt(142,"enter expr:",line+lptr);
    if (heir1(lval)) {
	rvalue(lval);
    } else if (lval[lv_stat] == pendloc) {      /* used for "return &adr" only? */
	getlocadr(lval);
    }
}


heir1(lval) /* assignment */
int lval[];
{
    int k, lvalx[lvalsize];
    memset(lvalx,0,lvalsize*4); /* memset counts in bytes */
    k = heir2(lval);		/* pass the situation thru all heirs    */
                                /* so if k>0 we have a left-value       */
    if (match("=")) {		/* if this is assign operator NB: "=="  */
	                        /* was checked for earlier. (heir5)     */
	if (k == 0) {
	    needlval();         /* calls errorexit */
	}
	if (lval[lv_legacy])		/* pass locals nn[bp],bx */
	    if (lval[lv_stat] == adrin1) {
		zpush();
		lval[lv_stat] = onstk;
	    }
	if (heir1(lvalx)) {
	    rvalue(lvalx); 
        }
        comment();
	outstr(" storing primary into lval\n");
	store(lval);
	lval[lv_stat] = 0;
	return 0;
    } else
	return k;
}


heir2(lval)
int lval[];
{
    int k, lval2[lvalsize];
    memset(lval2,0,lvalsize*4);
    k = heir3(lval);
    blanks();
    if (ch() != '|')
	return k;		/* if operator is 'or' then go on, parse */
    if (k)
	rvalue(lval);		/* else parse lval as express. and cont. */
    while (1) {
	if (match("|")) {	/* eat operator */
	    zpush();
	    if (heir3(lval2))
		rvalue(lval2);
	    zpop();
	    zor();
	} else
	    return 0;
    }
}


heir3(lval)
int lval[];
{
    int k, lval2[lvalsize];
    memset(lval2,0,lvalsize*4);
    k = heir4(lval);
    blanks();
    if (ch() != '^')
	return k;
    if (k)
	rvalue(lval);
    while (1) {
	if (match("^")) {
	    zpush();
	    if (heir4(lval2))
		rvalue(lval2);
	    zpop();
	    zxor();
	} else
	    return 0;
    }
}


/* Binary and operator */

heir4(lval)
int lval[];
{
    int k, lval2[lvalsize];
    memset(lval2,0,lvalsize*4);
    k = heir5(lval);
    blanks();
    if (ch() != '&')
	return k;
    if (streq(line + lptr, "&&"))
            errorexit(250,"'&&' is not implemented",0);
    if (k)
	rvalue(lval);
    while (1) {
	if (match("&")) {
	    zpush();
	    if (heir5(lval2))
		rvalue(lval2);
	    zpop();
	    zand();
	} else
	    return 0;
    }
}

/* if we could tell whether the following token        */
/* is a constant == 0 then we could save a lot of time */
/* it is used very much         */
/* so improve heir5             */
/* investigate function "constant" - how could it be modified to
 * accomodate this situation? It should simply return false if
 * there is no constant and furthermore store the (32bit) const
 * in some var? lval[4] would be the correct (recursion proof)
 * solution.
 */

heir5(lval)
int lval[];
{
    int k, lval2[lvalsize];
    memset(lval2,0,lvalsize*4);
    k = heir6(lval);
    blanks();
    if ((streq(line + lptr, "==") == 0) &
	(streq(line + lptr, "!=") == 0))
	return k;
    if (k)
	rvalue(lval);
    while (1) {
	if (match("==")) {
            blanks();
	    if (streq(line + lptr, "0)"))
		heir5_z();
	    else {
		zpush();
		if (heir6(lval2))
		    rvalue(lval2);
		zpop();
		zeq();
	    }
	} else if (match("!=")) {
            blanks();
	    if (streq(line + lptr, "0)"))
		heir5_nz();
	    else {
		zpush();
		if (heir6(lval2))
		    rvalue(lval2);
		zpop();
		zne();
	    }
	} else
	    return 0;
    }
}

heir5_z()
{
    int ltru,lfals;
    ltru = getlabel();
    lfals = getlabel();
    comment();
    ol(" special code for ( ... == 0)");
    inbyte();			/* can only handle single "0" by now */
                                /* not "00". Eat the "0",leave ")"!  */
    zor_prim();
    zjz(ltru);
    zxor_prim();                /* is false, return 0, zero primary reg. */
    zjmp(lfals);
    printlabel(ltru);
    outstr(":\n");
    inc();			/* ax=1 == true */
    printlabel(lfals);
    outstr(":\n");
}

heir5_nz()
{
    int done;
    inbyte();			/* See above; eat the "0" leave ")" */
    done = getlabel();
    zor_prim();			/* if zero, false, nothing to do */
    zjz(done);
    zxor_prim();		/* in non - optimized code true MUST be 1 */
    inc();			/* and this is shorter than movl $1,%eax */
    printlabel(done);
    col();
    nl();
}


heir6(lval)
int lval[];
{
    int k;
    k = heir7(lval);
    blanks();
    if ((streq(line + lptr, "<") == 0) &
	(streq(line + lptr, ">") == 0) &
	(streq(line + lptr, "<=") == 0) &
	(streq(line + lptr, ">=") == 0))
	return k;
    if (streq(line + lptr, ">>"))
	return k;
    if (streq(line + lptr, "<<"))
	return k;
    if (k)
	rvalue(lval);
    while (1) {
	if (match("<=")) {
	    if (heir6wrk(1, lval))
		continue;
	    zle();
	} else if (match(">=")) {
	    if (heir6wrk(2, lval))
		continue;
	    zge();
	} else if ((streq(line + lptr, "<")) &
		   (streq(line + lptr, "<<") == 0)) {
	    inbyte();
	    if (heir6wrk(3, lval))
		continue;
	    zlt();
	} else if ((streq(line + lptr, ">")) &
		   (streq(line + lptr, ">>") == 0)) {
	    inbyte();
	    if (heir6wrk(4, lval))
		continue;
	    zgt();
	} else
	    return 0;
    }
}


heir6wrk(j, lval)
int j, lval[];
{
    int lval2[lvalsize];
    memset(lval2,0,lvalsize*4);
    zpush();
    if (heir7(lval2))
	rvalue(lval2);
    zpop();
    if (iptr = lval[lv_sym])
	if (iptr[qsymt_kind] == pointer) {
	    heir6op(j);
	    return 1;
	}
    if (iptr = lval2[0])
	if (iptr[qsymt_kind] == pointer) {
	    heir6op(j);
	    return 1;
	}
    return 0;
}


heir6op(j)
int j;
{
    if (j == 1)
	ule();
    else if (j == 2)
	uge();
    else if (j == 3)
	ult();
    else
	ugt();
}



heir7(lval)
int lval[];
{
    int k, lval2[lvalsize];
    memset(lval2,0,lvalsize*4);
    k = heir8(lval);
    blanks();
    if ((streq(line + lptr, ">>") == 0) &
	(streq(line + lptr, "<<") == 0))
	return k;
    if (k)
	rvalue(lval);
    while (1) {
	if (match(">>")) {
	    zpush();
	    if (heir8(lval2))
		rvalue(lval2);
	    zb2c();		/* mov res from heir8 to count-reg */
	    zpop1();		/* get object */
	    asr();		/* shift right */
	} else if (match("<<")) {
	    zpush();
	    if (heir8(lval2))
		rvalue(lval2);
	    zb2c();
	    zpop1();
	    asl();
	} else
	    return 0;
    }
}


heir8(lval)
int lval[];
{
    int k, lval2[lvalsize];

    memset(lval2, 0, lvalsize * 4);
    k = heir9(lval);
    blanks();
    if ((ch() != '+') & (ch() != '-'))
        return k;

    if (k)
        rvalue(lval);           /* left operand is either not loaded or an L-value */

    while (1) {
        if (match("+")) {
            int *symp, *rvptr;
                                /* check if right operand is direct memory */
                                /* if we had "&&" operator we should use it here:*/
                                /* if lval is an array or a pointer,
                                   then scaling applies, and we don't do that */

            if ((symp = lval[lv_sym]) > 0) {
                if ((symp[qsymt_kind] == variable) & next_is_dmop()) {
                    if ((rvptr = consume_and_get_local_sym())==0)
                        errorexit(234,"right op disappeared");
                    emit_addl(rvptr);
                } else {
                    do_default_add(lval,lval2);
                }
            } else
                do_default_add(lval,lval2);
            /* end "+" */

        } else if (match("-")) {
            /* similar structure; you can fast-path here later if you want */
            zpush();
            if (heir9(lval2))
                rvalue(lval2);
            if (iptr = lval[lv_sym])
                if ((iptr[qsymt_kind] == pointer) & (iptr[qsymt_btype] == cint))
                    quadreg();
            zpop();
            zsub();

        } else
            break;
    }
    return 0;
}

do_default_add(lval,lval2)
int lval[lvalsize];
int lval2[lvalsize];
{
    zpush();                    /* save leftv in normal case */
    if (heir9(lval2))
        rvalue(lval2);          /* right side expression is now in %eax */
    if (lval[lv_flags] & LVF_BRACK_DONE) {
        ddt(133, "subscript complete\n", "");
    } else if (iptr = lval[lv_sym]) {
        if ((iptr[qsymt_kind] == pointer) & (iptr[qsymt_btype] == cint))
            quadreg(); 
        else if ((iptr[qsymt_kind] == array) & (iptr[qsymt_btype] == cint))
            quadreg();
    }
    zpop();
    zadd();
}


heir9(lval)
int lval[];
{
    int k, lval2[lvalsize];
    memset(lval2,0,lvalsize*4);
    k = heir10(lval);
    blanks();
    if ((ch() != '*') & (ch() != '/') & (ch() != '%'))
	return k;
    if (k)
	rvalue(lval);
    while (1) {
	if (match("*")) {
	    zpush();
	    if (heir10(lval2))
		rvalue(lval2);
	    zpop();
	    mult();
	} else if (match("/")) {
	    zpush();
	    if (heir10(lval2))
		rvalue(lval2);
	    zpop();
	    div();
	} else if (match("%")) {
	    zpush();
	    if (heir10(lval2))
		rvalue(lval2);
	    zpop();
	    zmod();
	} else
	    return 0;
    }
}

/* unary operators, inc/dec, &address, *ptr.deref-op */
/* This is the only heir which checks for operator BEFORE looking up lval/expression */
/* when an heir returns 0 lval is a const. */
/* I think that if it uses an lval2 which returns a pointer, not materialized,
 * then we can make sure that any pre-positioned operator can be handled most
 * effectively. But there may be a problem, thought I do not think so; the
 * return value in parts of such an expression must be in the primary register
 * at any time before further operations, right? */

heir10(lval)
int lval[];
{
    int k;
    if (match("++")) {		/* eats ++ */
	if ((k = heir10(lval)) == 0) {	/* not leftvalue */
	    needlval();
	    return 0;
	}
	heir10inc(lval);	/* else increase that lval */
	return 0;
    } else if (match("--")) {
	if ((k = heir10(lval)) == 0) {
	    needlval();
	    return 0;
	}
	heir10dec(lval);
	return 0;
    } else if (match("-")) {
	k = heir10(lval);
	if (k)
	    rvalue(lval);
	neg();
	return 0;
    } else if (match("*")) {	/* consume pointer-op */
	heir10as(lval);
	return 1;
    } else if (match("&")) {
	k = heir10(lval);
	if (k == 0) {
	    errorexit(237,"illegal address");
	    return 0;
	} else if (lval[lv_legacy]) {
            /* deleteme, why isn't it zero when we want &locvar? */
            /* Cain's use of lval[1] aka lval[lv_legacy] signals this is a local var */
            /* but if "pendloc" then by all means load the address, do: */
            getlocadr(lval);
            lval[lv_stat] = adrin1;
	    return 0;
        } else {
	    heir10at(lval);
	    return 0;
	}
    } else {
	k = heir11(lval); /* post-positioned in-/decrement */
	if (match("++")) {
	    if (k == 0) {
		needlval();
		return 0;
	    }
	    heir10id(lval);
	    return 0;
	} else if (match("--")) {
	    if (k == 0) {
		needlval();
		return 0;
	    }
	    heir10di(lval);
	    return 0;
	} else
	    return k;
    }
}


heir10inc(lval)
int lval[];
{
    int *ptr;
    ptr = lval[lv_sym]; /* debugging memory fault at parsing ++(*p)=val; */
    /* this does not catch error on "++(*cptr);" still memory fault.  C60918*/
    /* this works now C61016 */
    if (ptr == 0) {
        if (lval[lv_stat]==adrin1) {
            increase_pointedto(lval);
            return 0;
        }
    }
    if (lval[lv_stat] == adrin1)	/* TODO describe/doc */
	adr2stk(lval);		        /* save address */
    rvalue(lval);
    ptr = lval[lv_sym];
    if ((ptr[qsymt_kind] == pointer) &
	(ptr[qsymt_btype] == cint))
	inc4();
    else
	inc();
    /* if not sentinel-variable if (strcmp("sentinel",lval[lv_origin])) return 0;*/
    if (dumpsym) dump_lval("end heir10inc()", lval);
    store(lval);
}

heir10dec(lval)
int lval[];
{
    int *ptr;
    ptr = lval[lv_sym];
    if (ptr == 0){
        if(lval[lv_stat] == adrin1) {
            decrease_pointedto(lval);
            return 0;
        }
    }
    if (lval[lv_stat] == adrin1)
	adr2stk(lval);
    rvalue(lval);
    if ((ptr[qsymt_kind] == pointer) &
	(ptr[qsymt_btype] == cint))
	dec4();
    else
        dec();
    store(lval);
}

/* Handle the '*' (asterisk) as a dereference operator.
 */

heir10as(lval)
int lval[];
{
    int k;
    int *ptr;
    k = heir10(lval);
    if (k)
        rvalue(lval);
    lval[lv_legacy] = cint;
    if (ptr = lval[lv_sym])
        lval[lv_legacy] = ptr[qsymt_btype];
    lval[lv_sym] = 0;
    lval[lv_stat] = adrin1;
}



heir10at(lval)
int lval[];
{
    int *ptr;

    ol("# 10at");
    immed();
    /* outstr("OFFSET "); should be literal number in as - syntax */
    outstr("$");
    outname(ptr = lval[lv_sym]);
    outstr(", %eax\n");
    lval[lv_legacy] = ptr[qsymt_btype];
    lval[lv_flags] = lval[lv_flags] | LVF_REGISTER;
}

/* C cries for an efficient implementation of *ptr++
 * On old 8080 this might have been the most appropriate thing in
 * a simple implementation. It works and is not that bad, however,
 * there is a simple way to improve this using the secondary
 * register to inc4andstore().
 */

heir10id(lval)
int lval[];
{
    int *ptr;

    if (lval[lv_stat] == adrin1)
	adr2stk(lval);
    rvalue(lval);
    ptr = lval[lv_sym];
    if ((ptr[qsymt_kind] == pointer) & (ptr[qsymt_btype] == cint)) {
        inc4_store(lval);
    } else
        inc_store(lval);
}


heir10di(lval)
int lval[];
{
    int *ptr;

    if (lval[lv_stat] == adrin1)
	adr2stk(lval);
    rvalue(lval);
    ptr = lval[lv_sym];
    if ((ptr[qsymt_kind] == pointer) & (ptr[qsymt_btype] == cint))
	dec4_store(lval);
    else
        dec_store(lval);
}



heir11(lval)			/* array inx, fcn.call, continue to primy. */
int *lval;
{
    int k;
    int *ptr2sym;
    k = primary(lval);                  /* only time primy is called */
    ptr2sym = lval[lv_sym];		/* actually obj is ptr if ptr ==0 */
    /* ddt(138,"heir11 after primary(): ",""); */
    /* if (dumpsym) dump_lval("heir11", lval);  */
    blanks();
    if ((ch() == '[') | (ch() == '(')) {
	while (1) {
	    if (match("[")) {
		if (ptr2sym == 0) {
		    errorexit(238,"can't subscript an rvalue");
		} else if (ptr2sym[qsymt_kind] == pointer) {
		    rvalue(lval);
		} else if (ptr2sym[qsymt_kind] != array) {
		    errorexit(239,"can't subscript, need ptr or array");
		} else if (lval[lv_stat] == pendloc) { /* when primary found array */
		    getlocadr(lval);
                    lval[lv_stat] = adrin1;
                }
		/* recursion imperative here,           */
		/* address-calculation may be nested    */
		zpush();	/* addr of indexed */
		expression();	/* calc indexing */
		needbrack("]");
		if (ptr2sym[qsymt_btype] == cint)
		    quadreg();
		zpop();
		zadd();		/* indexing the array */
		lval[lv_legacy] = ptr2sym[qsymt_btype];
		lval[lv_stat] = adrin1;
                lval[lv_flags] = (lval[lv_flags] | LVF_BRACK_DONE);
		k = 1;
	    } else if (match("(")) {	/* fcn-call inside expression */
		if (ptr2sym == 0) {
		    callfunction(0);
		} else if (ptr2sym[qsymt_kind] != function) {
		    rvalue(lval);
		    callfunction(0);
		} else
		    callfunction(ptr2sym);
		k = lval[lv_sym] = 0;
	    } else
		return k;
	}
    }
    if (ptr2sym == 0) {
	return k;
    }
    if (ptr2sym[qsymt_kind] == function) {
	immed();
	outstr("$");
	outname(ptr2sym);      /* int* becomes char* in called fcn */
	outstr(", %eax\n");
	return 0;
    }
    return k;			/* for arrays: k == 1 if indexing ok */
}   /* end heir11 */



primary(lval)
int *lval;
{
    char sname[NAMESIZE];
    int *ptr2sym;
    int num[1];
    int k;
    int vsize, flag;
    vsize=0;
    ddt(143,"Primary, src",line+lptr);
    strncpy(token,line+lptr,3);
    if (match("(")) {                           /* another expr. */
	k = heir1(lval);
        if (dumpsym) dump_lval("primary after '(' recurse", lval);
	needbrack(")");
	return k;
    }
    /*new section parsing sizeof() as a built-in special function */
    if (amatch("sizeof", 6)) {
        if (match("(")) {
            /* find identifier, size is ptr[type], int=4, char=1, etc. */
            /* perhaps we need sizeof to accept a long expression? */ 
            /* emit as immediate integer */  /* glb could go same place as loc? */
            if (symname(sname)) {
                if (ptr2sym = findloc(sname)) { emitsize(ptr2sym); } 
                else if (ptr2sym = findglb(sname)) { emitsize(ptr2sym); }
                else emittypesize(sname);
                needbrack(")");
                return lval[lv_sym]=lval[lv_legacy]=lval[lv_stat]=0; 
            } 
        } 
        else if (match(")")) 
            errorexit(146,"empty arg or wrong name to sizeof."); 
    } /* end sizeof */ 
/* ============================Locals============================ */
    if (symname(sname)) {
        ddt(144,"primary, sym:",sname);
	if (ptr2sym = findloc(sname)) {
            ddt(145,"is local:",sname);
	    lval[lv_sym]    = ptr2sym; /* chain assign may have failed?!*/
            lval[lv_origin] = ptr2sym;
	    lval[lv_legacy] = ptr2sym[qsymt_btype];
	    if (ptr2sym[qsymt_kind] == pointer) {
                lval[lv_flags] = lval[lv_flags] | LVF_IS_POINTER; /*redundant?*/
                lval[lv_flags]  = lval[lv_flags] | LVF_INITED; 
		lval[lv_legacy] = cint;
            }
	    lval[lv_stat] = pendloc;	        /* pending getlocadr */
            ++pendloc_cnt;                      /* for dev.debugging only */
            if (ptr2sym[qsymt_btype] == cchar){
                lval[lv_size]    = LV_CHAR8;
            } else if (ptr2sym[qsymt_btype] == cint) {
                lval[lv_size]    = LV_INT32;    /* add types */
            }
        /* "|=" is not implemented so we need of course f=f | FLAG; */
            lval[lv_storage] = lval[lv_storage] | LVS_STKLOC; /*name OK?*/
	    if (ptr2sym[qsymt_kind] == array) {
                lval[lv_flags] = lval[lv_flags]| LVF_IS_ARRAY;
                load_local_array_addr(lval);
                lval[lv_stat] = adrin1;         /* chg rvalue action */
                lval[lv_flags]  = lval[lv_flags] | LVF_INITED; 
                return 0;
            } else if (ptr2sym[qsymt_kind] == pointer) {
                lval[lv_flags] =  lval[lv_flags] | LVF_IS_POINTER;
                lval[lv_flags]  = lval[lv_flags] | LVF_INITED; 
                return 1;
            } else {
                lval[lv_flags]  = lval[lv_flags] | LVF_SCALAR; 
                lval[lv_flags]  = lval[lv_flags] | LVF_INITED; 
            } 
            if (dumpsym) {
                dump_lval("end primary-local",lval);
            }
            return 1;
	} 
/* ============================Globals============================ */
	if (ptr2sym = findglb(sname)) {
	    if (ptr2sym[qsymt_kind] != function) {
                ddt(152,"not func",ptr2sym);
		lval[lv_sym]    = ptr2sym;
		lval[lv_origin] = ptr2sym;
		lval[lv_legacy] = lval[lv_stat] = 0;
		if (ptr2sym[qsymt_kind] != array)
		    return 1;
                adr2prim(ptr2sym);
                ddt(153,"array",ptr2sym);
		lval[lv_legacy] = ptr2sym[qsymt_btype];
		lval[lv_stat] = adrin1;
                lval[lv_flags]  = lval[lv_flags] | LVF_INITED; 
		return 0;
	    } 
        } 
        ddt(154,"is fcn:",sname);
        blanks(); /* should eat spaces and tabs */
        if (ch()=='(') {
            ptr2sym = addglb(sname, function, cint, 0, 0);
            ptr2sym[qsymbol_stage] = FS_IMPLICIT;
            ptr2sym[qpointerdepth] = 1;
            lval[lv_sym] = ptr2sym;
            lval[lv_legacy] = lval[lv_stat] = 0; 
            return 0;
        } else {
            errorexit(242,"undeclared variable");
        }
    } /* not symname */
    ddt(155,"last part of primary()", "before constant()");
    if (constant(num)) {
	lval[lv_sym] = lval[lv_legacy] = lval[lv_stat] = 0;
        flag = (LVF_INITED | LVF_CONST);
        lval[lv_flags]  = (lval[lv_flags] | flag);
        return 0;
    } else {
	errorexit(240,"invalid expression");
    }
}


