/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: text.c

    Created:  Ed McLaughlin,  Date 1-26-89

    Purpose: Text handling routines for RDBU. 

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	2-20-90 .MED. Removed test branch and changed single char variables to multiple.

   ***************************************************************************** */
#include <stdio.h>
#include <string.h>

#define	CHAR_a	0x61		/* define lower-case "a" ASCII code */
#define	CHAR_z	0x7a		/* define lower-case "z' ASCII code */
#define CHAR_A  0x41		/* define upper-case "A" ASCII code */
#define CHAR_Z  0x5a		/* define upper-case "Z" ASCII code */
#define CHAR_OFFSET 0x20	/* define the offset between upper and lower
							   case character, for example "a" and "A"
							   0x61 - 0x41 = 0x20 */
/* --------------------------------------------------------------------
 * This routine converts the lower-case character to the corresponding
 * upper-case character.  If c is an lower-case letter, text_toupper(c) 
 * returns the corresponding upper-case letter; otherwise it returns c.
 * i.e. return orginal "c" code (no changing "c" code at all).
 * --------------------------------------------------------------------
 */

char text_toupper(char theChar)
{
    if (theChar<=CHAR_z && theChar>=CHAR_a)
        theChar-=CHAR_OFFSET;
    return(theChar);
}

/* --------------------------------------------------------------------
 * This routine converts the upper-case character to the corresponding
 * lower-case character.  If c is an upper-case letter, text_tolower(c)
 * returns the corresponding lower-case letter; otherwise it returns c.
 * i.e. return orginal "c" code (no changing "c" code at all).
 * --------------------------------------------------------------------
 */

char text_tolower(char theChar)
{
    if (theChar<=CHAR_Z && theChar>=CHAR_A)
		theChar+=CHAR_OFFSET;
    return(theChar);
}

/* --------------------------------------------------------------------
 *
 * This routine converts the lower-case character string to the corresponding
 * upper-case character string.  If c is a lower-case character string, 
 * str_toupper(c) convert to the corresponding upper-case string.  
 * --------------------------------------------------------------------
 */
void str_toupper(char * theChar)
{
	for(;*theChar!='\0';theChar++) {
		if (*theChar<=CHAR_z && *theChar>=CHAR_a)
			*theChar-=CHAR_OFFSET;
	}
}

/* --------------------------------------------------------------------
 *
 * This routine converts the upper-case character string to the corresponding
 * lower-case character string.  If c is a upper-case character string, 
 * str_tolower(c) convert to the corresponding lower-case string.  
 * --------------------------------------------------------------------
 */
void str_tolower(char * theChar)
{
	for(;*theChar!='\0';theChar++) {
		if (*theChar<=CHAR_Z && *theChar>=CHAR_A)
			*theChar+=CHAR_OFFSET;
	}
}

/* ==================================================
 *   This routine try to find the character string "str2" in "str1", and
 * return the beginning address (pointer) of the first occurance in "str1".
 * or  NULL if not present.
 * ================================================== */
/* char *str_cmp_b(str1, str2) */

char *str_cmp(char * str1, char * str2)
{
  int ii,size1,size2;

  size1=strlen(str1);
  size2=strlen(str2);
  if (size2 < size1) 
    {
      if (str2[size2-1] == '\n')
        size2--;
      for (ii = 0; ii < (size1-size2+1); ii++) 
        {
          if (*str1 == *str2) 
            if (strncmp(str1,str2,size2) == 0) 
              return (str1);
          str1++;
        }
    }
  return(0);
}

