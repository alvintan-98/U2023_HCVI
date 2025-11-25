#ifndef INDENTATION_HXX
#define INDENTATION_HXX

#include <stdio.h>

#include "include/ltx_std.h"

class INDENTATION {
private:
    static TEXT indentation[1024];
public:
     INDENTATION ();
    void        indent      ();
    void        undent      ();
    void        print       (FILE * file = stdout);
};

extern INDENTATION indentation;

#define INDENT   indentation.indent ()
#define UNDENT   indentation.undent ()
#define PRINDENT indentation.print  ()

extern void iprintf(const char *format, ...);


#endif /* INDENTATION_HXX */
