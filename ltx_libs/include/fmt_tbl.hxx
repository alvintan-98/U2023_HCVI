#ifdef CLASS_DOC 
 
NAME
    FMT_TBL - Format table indexed by format character (fmt_tbl.hxx)
 
BASE CLASS 

SYNOPSIS 
    FMT_TBL     FMT_TBL() 
                 ~FMT_TBL() 
                FMT_DECL    *operator[] (TEXT fmt_ch)
                FMT_DECL    *lookup (TEXT fmt_ch)
                FMT_DECL    *decl (TEXT fmt_ch) 

DATA TYPES 
    FMT_DECL    - all of the declaration information about the specified 
                  format character.  Includes active declaration statement, 
                  duplicate declarations, value of format character etc. 
                  Defined in include/fmt_decl.hxx

DESCRIPTION
    FMT_TBL provides a table of format characters indexed by the format  
    character.  It is used indirectly by the statements that defined formats  
    and the vectors that use formats.  These statements use the PAT_INFO 
    methods lookup_fmt() and declare_fmt() to access the format table.  These 
    routines handle the complexities of two levels of tables (pattern and 
    module).  FMT_TBL itself is unaware of these problems.
 
    There is one table for each pattern (shared by cpm and dpm) and one 
    table at the module level.  Whenever a format is added to the module level  
    table, it is also added to each patterns table with a flag indicating that  
    it is defined in the module, not locally.  See include/decl.hxx for a 
    complete description of how pattern and module level tables are handled.

    FMT_TBL contains all of the data that defines each format character.  It is 
    set up by the define format statement and used by each vector statement

METHODS 
    FMT_DECL *decl (TEXT fmt_ch) 
 
        decl() will allocate a FMT_DECL for the specified fmt_ch, add it to 
        the table and return it.  If the format was already defined or used, 
        it will return the existing FMT_DECL.  It is the callers responsiblity 
        to set up the FMT_DECL.  Specifically, the caller must check the  
        DECL_DEFINED bit to determine if the fmt_ch has already been defined
	and set the bit if it is not already defined. 
 
    FMT_DECL *operator[] (TEXT fmt_ch); 
 
        The array operator returns the FMT_DECL that corresponds to the 
	specified fmt_ch.  Unallocated or out of range characters returns NULL
 
    FMT_DECL *lookup (TEXT fmt_ch) 
 
        same as operator[]

SEE ALSO 
    lman decl 
    lman pat_info 
    lman mod_info 
    lman fmt_decl 

KEYWORDS 
    fmt_tbl         - pattern format character table declaration fmt  

NOTES 
    We will probably want to add an iterator and a del() method at some point.
 
REVISION HISTORY 
    96-09-17    tomb    Resolve compilation messages reported by insight of
                        insure++ 3.0 (SPR 9280).
 *  96-02-05    dpt     Fixed SUN compiler warnings - SPR 7732.
  11-May-94	bsa	Since characters are signed they will always be
			less than 128.  Therefore, the test is superfluous
			and the gnu compiler has told us so.  Take out
			the tests and the compiler shuts up.  Happy!
			Do not worry about this, the 10 cent program run on
			both the apollo and the Sun indicates that the
			character is always less that 128.
  09-16-93    ken,alb	fixed logic of next method
  07-20-93    Ken	Added 'next' method to fmt_tbl
  30-Jun-91   JHP	Deleted set() method
  10-Jun-91   JHP	Added lookup method
  04-Jan-91   JHP	Created

    Copyright 1990-1991, LTX Corporation, Westwood, MA

#endif // CLASS_DOC

#ifndef FMT_TBLHXX 
#define FMT_TBLHXX
 
#include <util/ltx_trans_path.h>
#include "include/fmt_decl.hxx"

#ifndef 
#define 
#endif

class FMT_TBL
    { 
    FMT_DECL    *arr[128];          // table of FMT_DECLs 
public: 
    FMT_TBL();
     ~FMT_TBL()
        {
        FMT_DECL **p = arr;
        for (INT i = 128; --i >= 0; ) 
            {
            delete(*p);
            *p++ = (FMT_DECL *)NULL; 
            }
        }
    FMT_DECL    *next (TEXT fmt_ch)
                    {
                    while ((fmt_ch >= 0) && (arr[fmt_ch] == 0))  
                        fmt_ch++;
                    return (arr[fmt_ch]);
                    }

    FMT_DECL    *operator[] (TEXT fmt_ch)
                    {  
                    return ((fmt_ch >= 0) ? arr[fmt_ch] : (FMT_DECL *)NULL);  
                    } 
    FMT_DECL    *lookup (TEXT fmt_ch)
                    {  
                    return ((fmt_ch >= 0) ? arr[fmt_ch] : (FMT_DECL *)NULL);  
                    } 
    FMT_DECL    *decl (TEXT fmt_ch);
    
    }; 
 
#endif // FMT_TBL
