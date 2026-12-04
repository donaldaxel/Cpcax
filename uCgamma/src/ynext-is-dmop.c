/* file ynext_is_dmop.c checks if next identifier-token is a local int */
#include "y0.h"
#define NULL 0

next_is_dmop() {
    char *save_lptr;
    char ident[64];
    int *sym;

    save_lptr = lptr;       /* 1. Save current position */
    
    /* 2. Try to scan a symbol name from the peek position */
    if (symname(ident)==0) {
        lptr = save_lptr;   /* Restore if not a symbol */
        return 0;
    }
    
    /* 3. Look it up in the symbol table */
    sym = findloc(ident);
    
    lptr = save_lptr;       /* 4. ALWAYS restore lptr so we don't disrupt the real parser! */
    
    /* 5. Check if it's a valid direct memory operand (local variable, scalar) */
    if (sym != NULL) {
        /* Check symt_kind == variable (1) and not an array/pointer if required */
        if (sym[11] == variable) 
            return 1; 
        if (sym[11] == pointer)
            return 1; 
        /* array go here, but then we need make sure brackets are finished */
    }
    
    return 0;
}
