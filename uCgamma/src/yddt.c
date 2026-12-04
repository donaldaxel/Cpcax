
/*       ddt(number,msg1,msg2)          */
/* helps readability in source          */
/* but creates more overhead, because   */
/* it calls the ddt() even if debug==0  */
/* I hope it increases code readability */
/* w.a real preprocessor, use #define   */


extern int debug;

ddt(value,msg1,msg2)
    int value;
    char* msg1;
    char* msg2;
{
    if (debug) {
        if (msg2)
            cprintf("DDT:%03d -- %s: %s\n",value,msg1,msg2);
        else
            cprintf("DDT:%03d -- %s\n",value,msg1);
    } 
    return 0;
}
