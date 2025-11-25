
//////////////////////////////////////////////////////////////////////////////
//
//  Copyright (c) 1993-2003, Compiler Resources, Inc.
//
//  FILENAME:           yy_inpst.h
//
//  FILE DESCRIPTION:   header file with the input object class declarations
//                      specific to reading from C++ streams including
//                      istreams, ifstreams, and/or istrstreams.
//
//  CLASS HIERARCHY:
//
//         +----------------------+          +----------------------+
//         |        input         | -------> |     buffer class     |
//         | generic base class   | links to |      (yy_buf.h)      |
//         +----------------------+          +----------------------+
//                   | derives
//                   |
//         +--------------------------------------------------------+
//         |                  |                  |                  |
// +---------------+ +----------------+ +----------------+ +----------------+
// |  input file   | |  input stream  | |   input getc   | |  input string  |
// |     class     | |     class      | |     class      | |     class      |
// | (yy_inpfi.h)  | |  (yy_inpst.h)  | |  (yy_inpge.h)  | |   (yy_inp.h)   |
// +---------------+ +----------------+ +----------------+ +----------------+
//         |
// +-----------------+
// |   input file    |
// | with signatures |
// |  (yy_signc.h)   |
// +-----------------+
//
//  MODIFICATION HISTORY:
//
//  03/25/03	cc	added include of yy_inpst.cpp to work around
//			SGI template problem.
//  03/24/03	cc	extracted iostream include to yy_iostr.h
//  11/04/02    cc	added yy_open_in_nocreate_ and yy_openmode to
//			better handle ansi v. cfront iostreams.
//  07/24/02    cc      aligned modification history to consistent indents.
//  07/24/02    cc      wrapper guard define now sets constant to 1.
//  07/15/99    cc      added yy_buf_char parameter to yy_inp_cur_offset().
//  01/22/98    bz/cc   changed yy_open_mode to int so that ios::nocreate
//                      could be or'ed in.
//  07/07/97    bz/cc   support for ANSI C++ headers + 9/11/97.
//                      Also conditionalized strstream.h/strstrea.h.
//  03/25/96    bz/cc   added suffix and path versions of inp_is_fstream.
//  06/12/95    cc      Replaced <strstream.h> with <strstrea.h>.
//  04/06/94    bz      Added yy_inp_cur_offset() and relatives.  Also
//                      added yy_inp_is_opened_stream() and an open mode
//                      on yy_inp_is_fstream().
//  06/02/93    bz/cc   native C++ rewrite of the input (file) object.
//
//////////////////////////////////////////////////////////////////////////////

#ifndef yy_inp_st_h_
#define yy_inp_st_h_ 1

#include "yy_iostr.h"
#include "yy_inp.h"

#ifndef yy_open_in_nocreate_
#ifdef yy_nocreate_ok_
#define yy_open_in_nocreate_ ios::in | ios::nocreate
#else /* yy_nocreate_ok_ */
#define yy_open_in_nocreate_ ios::in
#endif /* yy_nocreate_ok_ */
#endif /* yy_open_in_nocreate_ */

#ifndef yy_openmode
#ifdef yy_openmode_ok_
#define yy_openmode(x) ios::openmode(x)
#else /* yy_openmode_ok_ */
#define yy_openmode(x) (x)
#endif /* yy_openmode_ok_ */
#endif /* yy_openmode */


//////////////////////////////////////////////////////////////////////////////
//
//  POINTER TYPE DECLARATIONS:
//
//  yy_inp_stream_ptr   is a typedef which defines a pointer to an input
//                      object using a C++ stream as input.
//
//////////////////////////////////////////////////////////////////////////////

typedef class yy_export yy_inp_stream_obj   *yy_inp_stream_ptr;


//////////////////////////////////////////////////////////////////////////////
//
//  CLASS:  yy_inp_stream_obj
//
//  The yy_inp_stream_obj is the input object which processes input from
//  a C++ stream -- istreams, ifstreams, and/or istrstreams.
//
//  CONFIGURATION CONSTANTS:
//
//  PUBLIC FUNCTIONS:
//
//  yy_inp_stream_obj()     constructors for an input stream object.
//
//  ~yy_inp_stream_obj()    destructor for an input stream object.
//
//  yy_inp_buf_fill()       refills the input buffer by reading from the
//                          stream using get.
//
//  yy_inp_close()          closes the input stream and de-allocates the
//                          input buffer.
//
//  yy_inp_cur_offset()     gets the offset from the beginning of this
//                          input of the character being lexed.
//
//  yy_inp_cur_offset_as_streampos()
//                          gets the offset from the beginning of this
//                          input of the character being lexed.
//
//  yy_inp_cur_stream()     gets the C++ stream currently opened for input.
//
//  yy_inp_delete_stream([yy_boolean])
//                          gets (or sets with an argument) whether the C++
//                          stream object will be deleted when the input
//                          stream object is closed.
//
//  yy_inp_dmp()            displays the values of the input stream object
//                          data members.
//
//  yy_inp_is_cin()         uses cin as the input file.
//
//  yy_inp_is_fstream()     uses an ifstream as the input file.
//
//  yy_inp_is_opened_stream() uses an already opened stream as the input.
//
//  yy_inp_is_strstream()   uses an istrstream as the input string.
//
//  yy_inp_rewind()         rewinds to the beginning of the bottom file on
//                          the include file stack.
//
//  INTERNAL STATE:
//
//  yy_stream           is the pointer to the C++ input stream.
//
//  yy_delete_stream    is the flag for whether the stream is to be deleted.
//                      Currently this is true only for cin.
//
//////////////////////////////////////////////////////////////////////////////

class yy_export yy_inp_stream_obj : public yy_inp_obj {

 public:

    yy_inp_stream_obj();

    yy_inp_stream_obj(yy_err_ptr yy_this_err_ptr);

    yy_inp_stream_obj(yy_inp_ptr yy_this_inp_ptr);

    virtual ~yy_inp_stream_obj();

    virtual void yy_inp_buf_fill();

    virtual yy_boolean yy_inp_close(yy_boolean yy_free_the_filename);

    unsigned int yy_inp_cur_offset(const char *yy_buf_char = 0);

    inline streampos yy_inp_cur_offset_as_streampos(const char *yy_buf_char = 0);

    inline istream *yy_inp_cur_stream();

    inline yy_boolean yy_inp_delete_stream();

    inline yy_boolean yy_inp_delete_stream(yy_boolean yy_new_delete_stream);

    virtual void yy_inp_dmp(
        yy_err_ptr   yy_this_err_obj,
        const char   *yy_dmp_title
        );

    virtual yy_boolean yy_inp_is_cin();

    virtual yy_boolean yy_inp_is_fstream(
        const char        *yy_new_filename,
        int    		  yy_open_mode = yy_open_in_nocreate_
        );

    virtual yy_boolean yy_inp_is_fstream(
        const char        *yy_new_filename,
        const char        *yy_suffixes[],
        int    		  yy_open_mode = yy_open_in_nocreate_
        );

    virtual yy_boolean yy_inp_is_fstream(
        const char        *yy_new_filename,
        const char        *yy_suffixes[],
        const char        *yy_paths[],
        int    		  yy_open_mode = yy_open_in_nocreate_
        );

    virtual yy_boolean yy_inp_is_opened_stream(
        istream *yy_new_stream);

    virtual yy_boolean yy_inp_is_strstream(
        char        *yy_string_ptr,
        int         yy_strlen
        );

    virtual void yy_inp_rewind();

 protected:

    istream         *yy_stream;
    yy_boolean      yy_delete_stream;

    };  // yy_inp_stream_obj


//////////////////////////////////////////////////////////////////////////////
//
//  INLINE FUNCTIONS:
//
//  These are the INLINE functions for the input stream object, defined
//  above.
//
//////////////////////////////////////////////////////////////////////////////

inline streampos yy_inp_stream_obj::yy_inp_cur_offset_as_streampos(
    const char  *yy_buf_char)
{
    if (yy_stream) {
#ifdef yy_streampos_minus_needs_temp_
        streampos result;

        result = yy_stream->tellg();
        result -= yy_this_buf_obj->yy_buf_offset(yy_buf_char);
        return(result);
#else
        return(yy_stream->tellg() -
               streampos(yy_this_buf_obj->yy_buf_offset(yy_buf_char)));
#endif
        }
    else {
        return(-1);
        }
}

inline istream *yy_inp_stream_obj::yy_inp_cur_stream()
    { return(yy_stream); }

inline yy_boolean yy_inp_stream_obj::yy_inp_delete_stream()
    { return(yy_delete_stream); }

inline yy_boolean yy_inp_stream_obj::yy_inp_delete_stream(
        yy_boolean yy_new_delete_stream)
    { return(yy_delete_stream = yy_new_delete_stream); }


#ifdef yy_incl_inpst_cxx_
#ifndef yy_inpst_c_
#define yy_inpst_c_ 1
#include "yy_inpst.cxx"
#include "/vobs/vendor/Yacc++/Version2.4/solaris/ltx/inc.sol/yy_err.h"
#include "/vobs/vendor/Yacc++/Version2.4/solaris/ltx/inc.sol/yy_bool.h"
#include "/vobs/vendor/Yacc++/Version2.4/solaris/ltx/inc.sol/yy_ansi.h"
#include "/vobs/vendor/Yacc++/Version2.4/solaris/ltx/inc.sol/yy_asrt.h"
#include "/vobs/vendor/Yacc++/Version2.4/solaris/ltx/inc.sol/yy_stdio.h"
#include "/vobs/vendor/Yacc++/Version2.4/solaris/ltx/inc.sol/yy_strng.h"
#include "/vobs/vendor/Yacc++/Version2.4/solaris/ltx/inc.sol/yy_stdef.h"
#include "/vobs/vendor/Yacc++/Version2.4/solaris/ltx/inc.sol/yy_stdlb.h"
#include "/vobs/vendor/Yacc++/Version2.4/solaris/ltx/inc.sol/yy_trace.h"
#endif /* yy_inpst_c_ */
#endif /* yy_incl_inpst_cxx_ */

#endif  /* yy_inp_st_h_ */
