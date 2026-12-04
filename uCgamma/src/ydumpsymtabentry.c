
#include "y0.h"


/* Possible improvement, making us less dependent on namefield: Change to:
char *symtptr;
int *fieldptr;

fieldptr = symtptr + NAMESIZE;

printf("Name........: %s\n", symtptr);
printf("Kind........: %d\n", fieldptr[xsymt_kind]);
printf("Basic type..: %d\n", fieldptr[xsymt_btype]);
printf("Storage.....: %d\n", fieldptr[xsymt_storage]);
 ... etc.
*/
init_texts(ptr1, ptr2)
    int *ptr1,ptr2;
{;}


dump_symt_entry(msg,symtptr)
char *msg, *symtptr;
{
    int *symflag;               /* index in ints to */
                                /* make an inittexts() function */
    int kindtxt[6];             /* actually array of pointers */
    cptr = "invalid";           /* cleartext dump */
    kindtxt[0] = cptr;
    kindtxt[1] = "variable";
    kindtxt[2] = "array";
    kindtxt[3] = "pointer";
    kindtxt[4] = "function";
    kindtxt[5] = 0; 
    /* I want a memck() msg is .rodata */
    /* changed the symtab to int-array index, then 
       symflag is int* while symptr is char*
       later: symflag = symtptr + namesize; and then index w. xsymt_kind
    */
    cprintf("%s:\n",msg);
    if (symtptr) {
        cprintf("Name: %s\n", symtptr);
    } else {
        cprintf("lval name has been zeroed");
        return 0; 
    }
    symflag = symtptr + symt_kind; /*implies cast*/
    cprintf("Symtab symt_kind.......: %d --> %s\n", *symflag, kindtxt[*symflag] );
    symflag = symtptr + symt_btype;
    cprintf("Symtab symt_btype......: %d\n", *symflag);
    symflag = symtptr + symt_storage;
    cprintf("Symtab symt_storage....: %d\n", *symflag);
    symflag = symtptr + symt_offset;
    cprintf("Symtab offset..........: %d\n", *symflag);
    symflag = symtptr + symbol_stage;
    cprintf("Symtab symbol_stage....: %d\n", *symflag);
    cprintf("Fcn status: 0 undef, 1 implicit, 2 defined\n");
    return 0;
}

show_lv_symt(msg,lval)
    char *msg;
    int lval[lvalsize];
{
    int tx;
    int stattxt[6];
    stattxt[0] = "invalid";
    stattxt[1] = "value in primary register";
    stattxt[2] = "pending materialization of local variable";
    stattxt[3] = "address in primary register";
    stattxt[4] = "the entity has been pushed onto the stack";
    tx = 0;
    if (lval[lv_stat] == valin1)  tx=1;
    else if (lval[lv_stat] == pendloc) tx=2;
    else if (lval[lv_stat] == adrin1)  tx=3;
    else if (lval[lv_stat] == onstk)   tx=4;

    /* todo: why is there no name when it is NOT a constant? */
    cprintf("caller: %s\n", msg);
    if (lval[lv_sym]) {
        cprintf("name: %s\n", lval[0]);
    } else { 
        cprintf("lval does not point at a symbol @%s.\n", msg);
    }
    cprintf("lval[lv_legacy].......: %d\n", lval[lv_legacy]);
    cprintf("lval[lv_stat].......: %d (%s)\n", lval[lv_stat], stattxt[tx]);
    cprintf("lval[3] lval_size...: %d\n", lval[lv_size]);
    cprintf("lval[4] lval_storage: %d\n", lval[lv_storage]); /*symtab!*/
    cprintf("lval[5] lval_flags..: %d\n", lval[lv_flags]);
    /*CAVEAT!*/
    if (lval[lv_sym] == 0) { 
        cprintf("We can't call dump_symt_entry() because lval[0] has been zeroed.\n");
    } else {
        cprintf("lval[6] lval_origin.: %s\n", lval[lv_origin]);
        dump_symt_entry(msg,lval[0]);
    }
    return 0;
}

dump_lval(msg, lval)
char *msg;
int lval[lvalsize];
{
    char flagtxt[200];
    int flag;
    int kindtxt[6];             /* actually array of pointers */
    char *nameptr;
    char *statx, *stotx;
    int si, sto, x;
    /* -- init section -- */
    if (lval == 0){
        cprintf("dump-lval:Internal error at: %s\n", msg);
        return 0;
    }
    flag = lval[lv_flags];
    if ((flag & LVF_INITED) == 0) {
        cprintf("dumplv:%s: lval not initialized\n", msg);
        return 0;
    }
    flagtxt[0] = 0;             /* for flag-string strcat */

    kindtxt[0] = "invalid";     /* cleartext dump */
    kindtxt[1] = "variable";
    kindtxt[2] = "array";
    kindtxt[3] = "pointer";
    kindtxt[4] = "function";
    kindtxt[5] = 0;

    nameptr = lval[lv_origin];

    if (nameptr == 0) {
        cprintf("dumplv:From %s, no origin\n", msg);
    } else {
        cprintf("dumplv:From %s, origin: %s\n", msg, nameptr);
        fieldptr = nameptr + NAMESIZE;
        x = fieldptr[xsymt_kind];
        if ((x >= 0) & (x < 5)) {
            cprintf("kind: %s, ", kindtxt[x]);
        }
    }
    /* flag is from lval -- no mention of symtab from here */
    if (flag & LVF_CONST)
        strcat(flagtxt, "const, ");
    if (flag & LVF_REGISTER)
        strcat(flagtxt, "register, ");  /*dead code so far:) */
    if (flag & LVF_SCALAR)
        strcat(flagtxt, "scalar, ");
    if (flag & LVF_IS_ARRAY)
        strcat(flagtxt, "array, ");
    if (flag & LVF_IS_POINTER)
        strcat(flagtxt, "pointer, ");
    if (flag & LVF_NEEDS_DEREF)
        strcat(flagtxt, "indirect, ");
    if (flag & LVF_BRACK_DONE)
        strcat(flagtxt, "endbracket seen");

    si = lval[lv_stat];

    if (si == pendloc)       statx = "pendloc";
    else if (si == valin1)   statx = "value in EAX";
    else if (si == adrin1)   statx = "addr in EAX";
    else if (si == onstk)    statx = "addr on stack";
    else if (si == 0)        statx = "none";
    else                     statx = "UNKNOWN";

    sto = lval[lv_storage];
    if (sto == 0)               stotx="none";
    else if (sto == LVS_STKLOC) stotx="stack-local";
    else if (sto == LVS_GLOB)   stotx="global";
    else if (sto == LVS_REG)    stotx="register";
    else stotx="none/unknown";

    cprintf("size %d, stat: %d (%s), ",
            lval[lv_size], si, statx);

    cprintf("storage: %s, flags: %x, %s\n",
            stotx, flag, flagtxt);

    return 0;
}

    /* dead code, here to save typing later on haha*/
    /*
    printf("Symtab object..........: %d\n", symptr[symt_kind]);
    printf("Symtab type............: %d\n", symptr[symt_btype]);
    printf("Symtab storage.........: %d\n", symptr[symt_storage]);
    printf("Symtab offset..........: %d\n", symptr[symt_offset]);
    printf("Symtab ramsection......: %d\n", symptr[60]);
    printf("Symtab pointerdepth....: %d\n", symptr[64]);
    printf("Symtab alignment.......: %d\n", symptr[68]);
    printf("Symtab size (not redundant!): %d\n", symptr[72]); 
    printf("Symtab symbol_stage....: %d\n", symptr[76]);
    printf("Symtab addrtaken.......: %d\n", symptr[80]);
    printf("Symtab constantprop....: %d\n", symptr[84]); is const only used once?
    printf("Symtab fcnargcnt.......: %d\n", symptr[88]);
    printf("Symtab nexsym.entry....: %d\n", symptr[92]);
*/ 

