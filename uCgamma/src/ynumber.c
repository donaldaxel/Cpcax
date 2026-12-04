
#include "y0.h"

/* OBS:C60924:Bug when it reads 0x80000000
 * number(val)
 *
 * Parse an integer constant and store its value in *val.
 * Recognizes:
 *    - optional leading '+' or '-'
 *    - hexadecimal form 0xHH... (case-insensitive)
 *    - decimal form DDD...
 *
 * Returns:
 *    1 if a number was recognized, 0 otherwise.
 *    On error (bad hex digit etc.) prints a message and returns 0.
 */

number(val)
int *val;
{
    int sign;
    int result;
    char c;

    /* ddt(189,"number() entry",0); */
    sign = 1;
    result = 0;

    /* --- optional sign --- */
    while (1) {
        if (match("+"))
            continue;
        else if (match("-"))
            sign = -sign;
        else
            break;
    }
    if(numeric(ch())==0)return 0;

    /* --- hexadecimal --- */
    /* ddt(190,"number() tries to see if it is a hex-string",0); */
    if (ch() == '0' & ((peek(1) == 'x') | (peek(1) == 'X'))) {
        gch(); gch();           /* consume 0x / 0X, could do +2 */
        while (isxdigit(ch())) {
            c = gch();
            if ((c >= '0') & (c <= '9'))
                result = (result << 4) + (c - '0');
            else if ((c >= 'a') & (c <= 'f'))
                result = (result << 4) + (10 + c - 'a');
            else if ((c >= 'A') & (c <= 'F'))
                result = (result << 4) + (10 + c - 'A');
            else {
                error("bad hex digit");
                return 0;
            }
        }
        *val = result * sign;
        return 1;
    }

    /* --- decimal --- */
    if (numeric(ch())==0)
        return 0;

    while (numeric(ch())) {
        c = gch();
        result = result * 10 + (c - '0');
    }

    *val = result * sign;
    return 1;
}

peek(n)
int n;
{
    return line[lptr + n];
}

/* may replace with <ctype.h> equivalent later */
isxdigit(c)
char c;
{
    /* return ( (c>='0'&&c<='9') || (c>='a'&&c<='f') || (c>='A'&&c<='F') ); */
    if ((c >= '0') & (c <= '9'))
        return 1;
    else if ((c >= 'a') & (c <= 'f'))
        return 1;
    else if ((c >= 'A') & (c <= 'F'))
        return 1;
    else
        return 0;
}

