#ifndef TEST_STRMHXX 
#define TEST_STRMHXX 

#include <stdio.h> 
#include <string.h> 
// #include <osfcn.h>

#include "include/ll.hxx"
#include "/vobs/ltx_libs/include/strm.hxx"

 
class TVAL : public LL_ENTRY 
    { public:
    virtual VOID write (STRM &strm, STS &) = 0; 
    virtual BOOL read (STRM &strm, STS &) = 0; 
    virtual BOOL cmp (TEXT *) = 0; 
    virtual VOID val_txt (TEXT *buff) = 0;
    };
 
DEFINE_LL (TVAL);  

#define DEFINE_TVAL(type, new_type, fmt, txt_fmt) \
\
class new_type : public TVAL \
    {  \
    type rval; \
    type wval; \
public: \
    /**/ new_type (type val) \
                        { wval = val; } \
    VOID            write (STRM &strm, STS &sts) \
                        { strm.write (wval, sts); } \
    BOOL            read (STRM &strm, STS &sts) \
                        { return strm.read (rval, sts); } \
    BOOL            cmp (TEXT *buff) \
                        { \
                        if (rval != wval) \
                            { \
                            sprintf (buff, fmt, wval, rval); \
                            return (YES); \
                            } \
                        else \
                            return (NO); \
                        } \
    VOID            val_txt (TEXT *buff) \
                        { \
                        sprintf (buff, txt_fmt, wval); \
                        } \
    } 
//
//Numeric types
//
DEFINE_TVAL (WORD, WORD_TVAL, "expected %d, found %d", "word %d"); 
DEFINE_TVAL (long, LWORD_TVAL, "expected %ld, found %ld", "lword %ld"); 
DEFINE_TVAL (COUNT, COUNT_TVAL, "expected %d, found %d", "count %d"); 
DEFINE_TVAL (int, LCOUNT_TVAL, "expected %l, found %l", "lcount %l");
DEFINE_TVAL (FLOAT, FLOAT_TVAL, "expected %f, found %f", "float %f"); 
DEFINE_TVAL (DOUBLE, DOUBLE_TVAL, "expected %f, found %f", "double %f"); 
DEFINE_TVAL (BOOL,  BOOL_TVAL, "expected %d, found %d", "bool %d");   

 
class LSTR_TVAL : public TVAL 
    { 
    TEXT *rval; 
    TEXT *wval; 
public: 
    LSTR_TVAL (TEXT *val) 
                    { 
                    wval = new TEXT[strlen(val) + 1]; 
                    strcpy (wval, val); 
                    } 
    VOID        write (STRM &strm, STS &sts) 
                    { 
                    strm.write_lstr (wval, sts); 
                    } 
    BOOL        read (STRM &strm, STS &sts)
                    { 
                    return (strm.read_lstr (rval, sts));  
                    } 
    BOOL        cmp (TEXT *buff) 
                    { 
                    if (strcmp (rval, wval)) 
                        { 
                        sprintf (buff, "expected '%s', found '%s'", wval, rval); 
                        return (YES); 
                        } 
                    else 
                        return (NO); 
                    } 
    VOID        val_txt (TEXT *buff) 
                    { 
                    sprintf (buff, "lstr %s", wval); 
                    }
    };
    

#endif

