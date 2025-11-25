/*
 *             Copyright 1987, LTX Corporation, Westwood, MA
 *
 *  uasm_token.h header file for microcoder asssembler
 *
 *  Revision:   
 *              95-06-01    rtp ansified and moved to dev_tools
 *                          changed FTRUE from 1.0 to 1, FFALSE from 0.0 to 0
 *                          gnu compiler does not like LCOUNT = 1.0 or 0.0
 *              10-Aug-87   Ross Created
 */

#define FTRUE   1
#define FFALSE  0

#define QUOTE     '"'
#define SPACES     1

#define MAXLEN_TKN  256
                            
#define PARSE_TOKEN         100 
#define VARIABLE            PARSE_TOKEN + 1
#define DELIMITER           PARSE_TOKEN + 2
#define COMPLEX_DELIMITER   PARSE_TOKEN + 3
#define NUMBER              PARSE_TOKEN + 5
#define STRING              PARSE_TOKEN + 6  
#define OTHER               PARSE_TOKEN + 7

#define LSET         '['
#define RSET         ']'

/* mathematical functions */
#define GE   'g'     /* greater than or equal */
#define LE   'l'     /* less than or equal */
#define EQ   'e'     /* equal */
#define NE   'n'     /* not equal */
#define LS   's'     /* left shift */
#define RS   'r'     /* right shift */
#define SET  'y'     /* handle num1..num2 */
#define SET1 'z'     /* handle ,num tacked on to SET result */

#define HEX     16.0
#define DECIMAL 10.0
#define OCTAL   8.0
#define BINARY  2.0

#define CONCAT_CHAR '^'



