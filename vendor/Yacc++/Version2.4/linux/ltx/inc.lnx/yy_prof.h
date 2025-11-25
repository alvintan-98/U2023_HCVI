
//////////////////////////////////////////////////////////////////////////////
//
//  Copyright (c) 2000-2002, Compiler Resources, Inc.
//
//  FILENAME:           yy_prof.h
//
//  FILE DESCRIPTION:   header file with profile class declarations
//
//  MODIFICATION HISTORY:
//
//  07/24/02    cc      aligned modification history to consistent indents.
//  07/24/02    cc      wrapper guard define now sets constant to 1.
//  10/19/00    cc      initial coding.
//
//////////////////////////////////////////////////////////////////////////////

#ifndef yy_prof_h_
#define yy_prof_h_ 1

#include "yy_ansi.h"
#include "yy_asrt.h"
#include "yy_bool.h"
#include "yy_const.h"
#include "yy_err.h"
#include "yy_stdio.h"
#include "yy_strng.h"


//////////////////////////////////////////////////////////////////////////////
//
//  POINTER TYPE DECLARATIONS:
//
//  yy_prof_ptr      is a typedef which defines a pointer to a profile object.
//
//////////////////////////////////////////////////////////////////////////////

typedef class yy_export yy_prof_obj        *yy_prof_ptr;


//////////////////////////////////////////////////////////////////////////////
//
//  CLASS:  yy_prof_obj
//
//  The yy_prof_obj is the class for the profile object.  It represents
//  the current line and tracks the number of times it is executed.
//
//
//  PUBLIC FUNCTIONS:
//
//  yy_prof_obj()        default constructor for a profile object.
//
//  ~yy_prof_obj()       destructor for a profile object.
//
//
//  INTERNAL STATE:
//
//  yy_filename         filename of this source location.
//
//  yy_lineno           line number of this source location.
//
//  yy_count            number of times this location has been executed.
//
//  yy_prof_next_ptr    next profile object in list (a stack actually).
//
//  yy_prof_top_ptr     top profile object in the stack.
//
//////////////////////////////////////////////////////////////////////////////

class yy_export yy_prof_obj {

 public:

    yy_prof_obj(
        char        *yy_filename = 0,
        size_t      yy_lineno = 0);

    virtual ~yy_prof_obj();

    void yy_prof_dmp(
        yy_err_ptr   yy_this_err_obj = 0,
        const char   *yy_dmp_title = 0);

    inline void yy_prof_count();

 protected:

    char                *yy_filename;
    size_t              yy_lineno;
    size_t              yy_count;
    yy_prof_ptr         yy_prof_next_ptr;

    static yy_prof_ptr  yy_prof_top_ptr;

    };  // yy_prof_obj


//////////////////////////////////////////////////////////////////////////////
//
//  INLINE FUNCTIONS:
//
//  These are the INLINE functions for the profile object, defined above.
//
//////////////////////////////////////////////////////////////////////////////

inline void yy_prof_obj::yy_prof_count()
    { ++yy_count; }

//////////////////////////////////////////////////////////////////////////////
//
//  MACROS:
//
//  yy_profile()        is a macro so that it can declare a static variable
//                      that is local to its point of invocation.
//
//////////////////////////////////////////////////////////////////////////////

#ifndef yy_profile
#ifdef yy_use_prof_
#define yy_profile()   do { \
        static yy_prof_obj yy_this_prof_obj( __FILE__, __LINE__ ); \
        yy_this_prof_obj.yy_prof_count(); \
        } while (0)
#else
// #define yy_profile()   do { } while (0)
#define yy_profile()
#endif
#endif

#endif /* yy_prof_h_ */
