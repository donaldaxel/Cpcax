
#include "y0.h"


/* ### ywhil */


/* Return next avail internal label number */
getlabel()
{
	return(++nxtlab);
}


/* Print specified number as label */
printlabel(label)
int label;
{
	outasm("cc");
	outdec(label);
}


addwhile(ptr)
int ptr[];
{
	int k;
	if (wqptr >= wqmax) {
		error("too many active whiles");
		return;
	}
	k = 0;
	while (k < wqsiz) {
		*wqptr++ = ptr[k++];
	}
}


delwhile()
{
	if (readwhile())
		wqptr = wqptr - wqsiz;
}

readwhile()
{
	if (wqptr == wq) {
		error("no active whiles");
		return 0;
	} else
		return (wqptr - wqsiz);
}


