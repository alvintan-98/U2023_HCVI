#include <stdarg.h>
#include <string.h>
#include <stdio.h>

#include "indentation.hxx"

INDENTATION indentation;

/* judd: This should be blown away when g++ compiler fix is found. 
 *       /usr/gnu/g++ can't find static member of INDENTATION.
 *       Replace "INDENTATION__indentation" by "indentation" globally
 *       when the fix is found. 
 */
static TEXT INDENTATION__indentation[1024];

/*-h-*/
 INDENTATION::INDENTATION () 
{ 
   INDENTATION__indentation[0] = '\0'; 
};

/*-h-*/
void INDENTATION::indent () 
{ 
    strcat (INDENTATION__indentation, "    "); 
};

/*-h-*/
void INDENTATION::undent () 
{ 
    int length = strlen(INDENTATION__indentation) - 4;
    INDENTATION__indentation[length > 0 ? length : 0] = '\0'; 
};

/*-h-*/
void INDENTATION::print (FILE * file)
{ 
    fprintf (file, INDENTATION__indentation); 
};

/*-h-*/
void iprintf(const char *format, ...)
{
    va_list args;
    va_start (args, format);
    indentation.print ();
    vfprintf (stdout, format, args);
    va_end (args);
};


