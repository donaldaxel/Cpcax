
#include <stdio.h>
#include "y0.h"



/*                                              */
/*      Process all input text                  */
/*                                              */
/* At this level, only static declarations,     */
/*      defines, includes, and function         */
/*      definitions are legal...                */
/* Input is called from (a)match                */


parse()
{
    while (eof == 0) {
        if (amatch("extern", 6)) {
            cstorage = SC_EXTERN; 
            declare_storage(cstorage);
            cstorage = SC_NONE;
        } else if (amatch("static", 6)) {
            cstorage = SC_STATIC;
            declare_storage(cstorage);
            cstorage = SC_NONE;
        } else if (amatch("char", 4)) {
            declglb(cchar);
            need_semicolon();
        } else if (amatch("int", 3)) {  /* does not handle int function() */
            ddt(120, "declglb:", line + lptr);
            declglb(cint);
            need_semicolon();
        } else if (match("#asm"))
            doasm();
        else if (match("#include"))
            doinclude();
        else if (match("#define"))
            addmac();
        else {
            newfunc();
        }
        blanks();               /* preprocess, force eof if pending */
    }
}




declare_storage(flag)
int flag; /* is global, not needed as arg, but ck. declglb() for SC_! YES! */
{
    if (amatch("char", 4)) {
        declglb(cchar);         /* declare global */
        need_semicolon();
    } else if (amatch("int", 3)) {
        declglb(cint);
        need_semicolon();
    } else {
        errorexit(265, "missing int or char");
    }
}



/*	Statement parser		*/
/*					*/
/* called whenever syntax requires	*/
/*	a statement. 			*/
/* this routine performs that statement	*/
/* and returns a number telling which	*/
statement()
{
	if ((ch()==0) & (eof)) return;
	else if(amatch("char",4))
		{declloc(cchar);need_semicolon();}
	else if(amatch("int",3))
		{declloc(cint);need_semicolon();}
	else if(match("{"))compound();	/* recursion */
	else if(amatch("if",2))
		{doif();lastst=stif;}
	else if(amatch("while",5))
		{dowhile();lastst=stwhile;}
	else if(amatch("return",6))
		{doreturn();need_semicolon();lastst=streturn;}
	else if(amatch("break",5))
		{dobreak();need_semicolon();lastst=stbreak;}
	else if(amatch("continue",8))
		{docont();need_semicolon();lastst=stcont;}
	else if(match(";"));
	else if(match("#asm"))
		{doasm();lastst=stasm;}
	/* if nothing else, assume it's an expression */
	else{expression();need_semicolon();lastst=stexp;}
	return lastst;
}


/*	Semicolon enforcer		*/
/*					*/

need_semicolon()
{
	if (match(";")==0)
		errorexit(234,"missing semicolon");
}




/*					*/
/*		"if" statement		*/
/*					*/
doif()
{
	int flev,fsp,flab1,flab2;
	flev=locptr;			/* record current local level */
	fsp=Zsp;			/* record current stk ptr */
	flab1=getlabel(); 		/* get label for false branch */
	test(flab1);			/* get expression, and branch false */
	statement();			/* if true, do a statement */
	Zsp=modstk(fsp);		/* then clean up the stack */
	locptr=flev;			/* and deallocate any locals */
	if (amatch("else",4)==0)	/* if...else ? */
					/* simple "if"...print false label */
	{	printlabel(flab1);col();nl();
		return;			/* simple: exit */
	}
	/* an "if...else" statement. */
	jump(flab2=getlabel());		/* jump around false code */
	printlabel(flab1);col();nl();	/* print false label */
	statement();			/* and do "else" clause */
	Zsp=modstk(fsp);		/* then clean up stk ptr */
	locptr=flev;			/* and deallocate locals */
	printlabel(flab2);col();nl();	/* print true label */
}


/*					*/
/*	"while" statement		*/
/*					*/
dowhile()
{
int wq[4];			/* allocate local queue */
	wq[wqsym]=locptr;	/* record local level */
	wq[wqsp]=Zsp;		/* and stk ptr */
	wq[wqloop]=getlabel();	/* and looping label */
	wq[wqlab]=getlabel();	/* and exit label */
	addwhile(wq);		/* add entry to queue */
				/* (for "break" statement) */
	printlabel(wq[wqloop]);col();nl(); /* loop label */
	test(wq[wqlab]);	/* see if true */
	statement();		/* if so, do a statement */
	Zsp = modstk(wq[wqsp]);	/* zap local vars */
	jump(wq[wqloop]);	/* loop to label */
	printlabel(wq[wqlab]);col();nl(); /* exit label */
	locptr=wq[wqsym];	/* deallocate locals */
	delwhile();		/* delete queue entry */
}

/*					*/


/*					*/
/*	"return" statement		*/
/*					*/
doreturn()
{
	/* if not end of statement, get an expression */
	if(endst()==0)expression();
	modstk(0);	/* clean up stk */
	zret();		/* and return */
	}
/*					*/
/*	"break" statement		*/
/*					*/


dobreak()
	{
	int *ptr;
	/* see if any "whiles" are open */
	if ((ptr=readwhile())==0) return;	/* no */
	modstk((ptr[wqsp]));	/* else clean up stk ptr */
	jump(ptr[wqlab]);	/* jump to exit label */
	}


/*					*/
/*	"continue" statement		*/
/*					*/
docont()
{
    int *ptr;
    /* see if any "whiles" are open */
    if ((ptr = readwhile()) == 0)
	return;			/* no */
    modstk((ptr[wqsp]));	/* else clean up stk ptr */
    jump(ptr[wqloop]);		/* jump to loop label */
}


/*					*/
/*	Compound statement		*/
/*					*/
/* allow any number of statements 	*/
/* to fall between "{}"			*/
compound()
{
	++ncmp;					/* new level open */
	while (match("}")==0) statement();	/* do one */
	--ncmp;					/* close current level */
}



/*					*/
/*	Open an include file		*/
/*					*/
doinclude()
{
	char fnam[80];
	int endquo;
        ddt(101,"enter doincl",line+lptr);
	strcpy(fnam,"");
	blanks();			/* skip over to name */
	if (match("<")) {
		coin_fnam(line+lptr,fnam,'<');
		endquo=1;
	}
				/* must be possible to do better!*/
				/* e.g. strcpy(fnam,getlit(line+lptr))*/
				/* where getlit reads from quote to quote
				   and translates all meta characters */
	else if (match(quote)) {
		coin_fnam(line+lptr,fnam,'"');
		endquo=1;
	}
	else {
		endquo=0;
		strcpy(fnam,line+lptr);
	}

	if (quiet == 0) {
		putt("#include "); outstr(fnam); putchar(EOL);
	}

	if (input2) {
		errorexit(270,"Cannot nest include files");
	}
	else if ((input2=fopen(fnam,"r"))==NULL) {
		to_console();
		errorexit(271,"Open failure on include file");
		to_file();
	}
	else {	
                saveline = lineno;
		savecurr = currfn;
		saveinfn = infunc;
		savestart= fnstart;
		reset_input_buffer();
	}
	kill();		/* clear rest of line */
			/* so next read will come from */
			/* new file (if opened) */
}


/* prepose default include path to #include filename */
coin_fnam(ln_pos,fnam,code)
char *ln_pos,*fnam;
char code;
{
	char *fn_ptr;
	char c;
	if (code=='<') {
		strcpy(fnam,deflibs);
	}
	fn_ptr = fnam + strlen(fnam);
	while ((c=*ln_pos++)!='>') {
		if (c==quote[0]) break;
		if (c==0) break;
		*fn_ptr=c;		/* rem: no boundary control */
                ++fn_ptr;
	}
	*fn_ptr=0;
        ddt(102,"newfn",fnam);
}



/*					*/
/*	Close an include file		*/
/*					*/
endinclude()
{
	if (quiet == 0)
		putt("#end include\n");

	input2  = 0;
	lineno  = saveline;
	currfn  = savecurr;
	infunc  = saveinfn;
	fnstart = savestart;
}/* end endinclude */



/*					*/
/*	Define a static variable	*/
/*					*/
/*  makes an entry in the symbol table  */
/*  so subsequent 			*/
/*  references can call symbol by ptr 	*/
/*  to symtbl entry			*/
/*  need to add support for extern fcn  */

declglb(typ)                    /* typ is cchar or cint */
int typ;
{
    int obj, offs, siz;
    char sname[NAMESIZE];
    char *symptr;
    while (1) {
        while (1) {
            if (endst())
                return;                 /* do line */
            siz = 1;                    /* assume 1 element */
            if (match("*"))             /* pointer ? */
                obj = pointer;          /* yes */
            else                        /* no */
                obj = variable;
            if (symname(sname) == 0)    /* name ok? */
                illname();              /* no... */
            if (findglb(sname))         /* already there? */
                multidef(sname);
            if (match("[")) {           /* array? */
                siz = needsub();        /* get size */
                if (siz) {
                    if (obj == pointer) {
                        errorexit(278, "Array of pointers not supported.\n");
                    } else
                        obj = array;    /* got size */
                } else
                    obj = pointer;      /* define as ptr */
            }
            offs = 0;
            /*OBS need to initialize fieldptr */
            symptr = addglb(sname, obj, typ, offs, siz); /* add symbol */
            symptr[symt_storage] = cstorage;
            symptr[symbol_stage]=0;
            symptr[pointerdepth]=0;
            symptr[alignment]=4;
            if (cstorage == SC_EXTERN)
                addext(sname, statref);
            /* SC_EXTERN ==> var is extern */
            break;
        }
        if (match(",") == 0)
            return;             /* more? */
    }
}

/*					*/
/*	Declare local variables		*/
/*	(i.e. define for use)		*/
/*					*/
/* works just like "declglb" but modifies machine stack */
/*	and adds symbol table entry with appropriate	*/
/*	stack offset to find it again			*/

/* define errormessage?
"This would only allocate one byte per element and corrupt memory if used as pointers.\n"
"If you need to store addresses (e.g., for strings), use 'int arr[N];' instead.\n"
*/

declloc(typ)                    /* typ is cchar or cint */
int typ;
{
    int siz, j;
    char sname[NAMESIZE];
    while (1) {
        while (1) {
            if (endst())
                return;
            if (match("*"))
                j = pointer;
            else
                j = variable;
            if (symname(sname) == 0)
                illname();
            if (findloc(sname))
                multidef(sname);

            if (match("[")) {
                siz = needsub();
                if (siz) {
                    if (j == pointer)
                        errorexit(279,
                                  "Error: Arrays of pointers not supported yet\n");

                    j = array;
                    if (typ == cint)
                        siz = siz << 2;
                } else {
                    j = pointer;
                    siz = 4;
                }
            } else if ((typ == cchar) & (j != pointer))
                siz = 1;
            else
                siz = 4; /* character always promoted to int */

            if (siz % 4)
                siz = siz + 4 - (siz % 4);
            Zsp = modstk(Zsp - siz);      /* change machine stack */
            addloc(sname, j, typ, Zsp, siz);
            break;
        }
        if (match(",") == 0)
            return;
    }
    if (Zsp % 4) {
        Zsp = modstk(Zsp - Zsp % 4);
    }
}


/* findglb returns a pointer type char, but caller use it as int pointer */

findglb(sname)
char *sname;
{
char *ptr;
	ptr=startglb;
	while(ptr<glbptr){
            if(astreq(sname,ptr,namemax)){
                ddt(121,"Found glb",ptr);
                return ptr;
            } 
            ptr=ptr+symsiz;
	}
	return 0;
}


findloc(sname)
char *sname;
{
	char *ptr;
	ptr = startloc;
	while (ptr < locptr) {
		if (astreq(sname, ptr, namemax)) {
			comment(); outstr(ptr); outstr(" found in localsymtab");
			if (ptr[symt_kind] == pointer) {
				outstr(" ==== ptr. ");
				if (ptr[symt_btype] == cint)
					outstr("to int");
				else
					outstr("to char");
			} else if (ptr[symt_kind] == array)
				outstr(" ==== arr. ");
			nl();
			return ptr;
		}
		ptr = ptr + symsiz;
	}
	return 0;
}


/* expression parser can call addglb when encountering an undefined function,
   functions always return ints <==> ptr, so that is not a problem with this syntax.
   the linker finds it in another module, and will flag missing functions */

addglb(sname, obj, typ, offs, siz)
char *sname;
int obj, typ; /*org. chars but as args always ints! range 1 2 3 4, little endian */
int offs;/*never used for globals, default 0. */
int siz; /*array size in bytes */
{
        char *ptr;
        if (cptr = findglb(sname))
                return cptr;
        if (glbptr >= endglo_) {
                errorexit(260,"global symbol table overflow");
                return 0;
        }
        ddt(122,"adding glb",sname);

        iptr = ptr = glbptr;             /* next empty slot for symb-entry */
        while (an(*ptr++ = *sname++));   /* copy name */
        iptr[qsymt_kind]    = obj;       /* var, array, ptr, or fcn */
        iptr[qsymt_btype]   = typ;       /* cchar or ccint */
        iptr[qsymt_storage] = statik;    /* storage class for globals: static */
        iptr[qsymt_offset]  = offs;      /* always 0 for globals! */
        iptr[qsymt_objsize] = siz;       /* array size for allocating */
        glbptr = glbptr + symsiz;        /* bump end of table entries */
        return iptr;
}



addloc(sname, id, typ, value, siz)
char *sname;
int id, typ;
int value;
int siz;
{
	char *ptr;
	if (iptr = findloc(sname))
		return;
	if (locptr >= endloc) {
		errorexit(261,"local symbol table overflow");
		return 0;
	}
	iptr = ptr = locptr;      /* add from the end of initiated localtab*/
	while (an(*ptr++ = *sname++));   /* copy name */
        iptr[qsymt_kind] = id;           /* var, array, ptr or fcn */
        iptr[qsymt_btype] = typ;         /* cchar or ccint */
        iptr[qsymt_storage] = stkloc;    /* storage class so far only local stack */
        iptr[qsymt_offset]  = value;     /* offset from %EBP */
        iptr[qsymt_objsize] = siz;       /* size of array for allocating */
	locptr = locptr + symsiz;
	return iptr;
}



findext(sname)
char *sname;
{
        char *ptr;
        ptr = startextrn;
        while (ptr < extptr) {
                if (astreq(sname, ptr, namemax))
                        return ptr;
                ptr = ptr + strlen(ptr) + 2;
        }
        return 0;
}



addext(sname, otyp)
char *sname, otyp;
{
        char *ptr;
        if (cptr = findext(sname))
                return cptr;
        if (extptr >= endextrn) {
                errorexit(262,"external symbol table overflow");
                return 0;
        }
        cptr = ptr = extptr;
        while (an(*ptr++ = *sname++));  /* copy name */
        /* store obj.typ in byte following zero terminating name */
        *ptr++ = otyp;
        extptr = ptr;
        return cptr;
}



/*							*/
/*	Get required array size				*/
/*							*/
/* invoked when var definition is followed by "["	*/
/*	this routine makes subscript the absolute	*/
/*	size of the array.				*/

needsub()
{
	int num[1];
	if (match("]")) return 0;		/* null size */
	if (number(num)==0)			/* go after a number */
	{	errorexit(263,"must be constant");	/* it isn't */
		num[0]=1;			/* so force one */
	}
	if (num[0]<0)
	{	errorexit(264,"negative size illegal");
		num[0]=(-num[0]);
	}
	needbrack("]");		/* force single dimension */
	return num[0];		/* and return size */
}


/* Test if next input string is legal symbol name */
symname(sname)
     char *sname;
{
    int k;
    blanks();
    memset(sname, 0, NAMESIZE); /* OK! memset here satisfies valgrind memcheck. */
    /* *sname = 0; was not enough to make sure sname is a validly initialized if a
     * call to strlen reads a word from the buffer and converts to chr.
     * We had that situation.*/
    if (alpha(ch()) == 0)
      {
          return 0;
      }
    k = 0;
    while (an(ch()))
      {
          if (k < namemax)      /* namemax = NAMESIZE-1; keep room for final NUL */
              sname[k++] = gch();
          else                  /* identifier too long: consume remaining name chars 
                                   but truncate */
              gch();

      }
    sname[k] = 0;
    return 1;
}
