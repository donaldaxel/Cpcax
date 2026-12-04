
/*	Global variables, declared as extern in ydeclares.h 	*/

/*
  #define EXTERN DEFINE_GLOBALS
  or #define EXTERN "" <null>
  EXTERN int somevar; this way you can include ydefine + ydeclares 
  and this file will then define the globals, because "EXTERN" is "nulled"/deleted.
  eg
  EXTERN char exttab[exttblsz]; will become char exttab[exttblsz];
*/

#define DEFINE_GLOBALS
#include "y0.h"

