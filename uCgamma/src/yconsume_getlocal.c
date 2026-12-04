
/* file yconsume_getlocal.c returns ptr to symtable 
 * #include <stdio.h> or just define NULL
 */
#define NULL 0

consume_and_get_local_sym() {
    char ident[64];
    int *sym;

    /* Notice: NO save_lptr here! We want to consume the token. */
    /* defensive programming; we know that it is there, the local var */
    if (symname(ident) == 0) {
        return 0; /* or errorexit */
    }
    
    /* Look it up in the symbol table */
    sym = findloc(ident); 
    if (sym != NULL) {
        return sym;
    }
    
    return 0;
}
