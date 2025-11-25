
//////////////////////////////////////////////////////////////////////////////
//
//  Copyright (c) 1990-2003, Compiler Resources, Inc.
//
//  FILENAME:             yy_buf
//
//  FILE DESCRIPTION:     buffer support used by lexer and input objects
//
//  MODIFICATION HISTORY:
//
//  03/25/03	cc	added yy_in_lol_.
//    02/18/00   cc       Made yy_buf_extend non-inline.
//    07/02/99   cc       Made dump print more characters specially.
//    12/21/98   bz  	  Reordered constructor to match the sequence of 
//                        protected data members in yy_buf_obj class declaration.
//    01/28/98   bz       Changed variable name yy_read to yy_read_ptr.  This
//                        avoids a naming conflict with the yy_stdio.h yy_read 
//                        redefinition needed for prefixing file functions 
//                        for PC compilers.                          
//    05/05/93   bz       native C++ rewrite of input (file) object.
//  03/30/90    bz/cc   coding and final review completed.
//
//////////////////////////////////////////////////////////////////////////////

#ifndef yy_buf_c_
#define yy_buf_c_ 1
#endif /* yy_buf_c_ */

#ifndef yy_in_lol_
#define yy_in_lol_ 1
#endif /* yy_in_lol_ */

#include "yy_buf.h"
#include "yy_err.h"


//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   constructor yy_buf_obj::yy_buf_obj()
//
//  This is the no argument constructor for the buffer object.
//
//////////////////////////////////////////////////////////////////////////////

yy_buf_obj::yy_buf_obj() :
    yy_start(NULL),
    yy_read_ptr(NULL),
    yy_end(NULL),
    yy_tkn_start(NULL),
    yy_tkn_end(NULL),
    yy_size(yy_buf_dflt_size_),
    yy_grow_by(yy_buf_dflt_grow_by_),
    yy_lhead_state(yy_buf_lhead_state_not_read_),
    yy_lhead_char((int) EOF),
    yy_lineno(0),
    yy_eof_read(yy_false)
{
}   // constructor for yy_buf_obj


//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   copy constructor yy_buf_obj::yy_buf_obj(...)
//
//  This is the copy constructor for the buffer object.  It constructs a
//  buffer object which matches the object being copied.
//
//////////////////////////////////////////////////////////////////////////////

yy_buf_obj::yy_buf_obj(
    const yy_buf_obj     &yy_copy_from_buf
    ) :
    yy_start(yy_copy_from_buf.yy_start),
    yy_read_ptr(yy_copy_from_buf.yy_read_ptr),
    yy_end(yy_copy_from_buf.yy_end),
    yy_tkn_start(yy_copy_from_buf.yy_tkn_start),
    yy_tkn_end(yy_copy_from_buf.yy_tkn_end),
    yy_size(yy_copy_from_buf.yy_size),
    yy_grow_by(yy_copy_from_buf.yy_grow_by),
    yy_lhead_state(yy_copy_from_buf.yy_lhead_state),
    yy_lhead_char(yy_copy_from_buf.yy_lhead_char),
    yy_lineno(yy_copy_from_buf.yy_lineno),
    yy_eof_read(yy_copy_from_buf.yy_eof_read)
{
}   // copy constructor for yy_buf_obj


//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   assignment operator yy_buf_obj::operator=(...)
//
//  This is the assignment operator for the buffer object.  It assigns
//  the fields from one buffer object to another object.
//
//////////////////////////////////////////////////////////////////////////////

yy_buf_obj &yy_buf_obj::operator=(
    const yy_buf_obj     &yy_copy_from_buf
    )
{

//  assigning to yourself is a no-op

    if (this == &yy_copy_from_buf) {
        return(* this);
        }

//  delete the old buffer if there is one

    if (yy_start != NULL) {
        delete [] yy_start;
        yy_start = NULL;
        }

//  move the fields

    yy_start        = yy_copy_from_buf.yy_start;
    yy_read_ptr     = yy_copy_from_buf.yy_read_ptr;
    yy_end          = yy_copy_from_buf.yy_end;
    yy_tkn_start    = yy_copy_from_buf.yy_tkn_start;
    yy_tkn_end      = yy_copy_from_buf.yy_tkn_end;
    yy_grow_by      = yy_copy_from_buf.yy_grow_by;
    yy_lhead_state  = yy_copy_from_buf.yy_lhead_state;
    yy_lhead_char   = yy_copy_from_buf.yy_lhead_char;
    yy_lineno       = yy_copy_from_buf.yy_lineno;
    yy_size         = yy_copy_from_buf.yy_size;
    yy_eof_read     = yy_copy_from_buf.yy_eof_read;

    return(* this);

}   // assignment operator for yy_buf_obj


//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   destructor yy_buf_obj::~yy_buf_obj()
//
//  This is the destructor for the buffer object.
//  
//  If the input has been closed before the delete of the buffer object,
//  there is no open input buffer to delete.  The buffer was deleted at
//  the time of the close and yy_start was set to NULL.  
//
//  If a close operation has not already been performed, the open input
//  buffer is deleted now.
//
//////////////////////////////////////////////////////////////////////////////

yy_buf_obj::~yy_buf_obj() 
{

//  delete the input buffer, if needed

    if (yy_start != NULL) {
        delete [] yy_start;
        yy_start = NULL;
        }
        
}   // destructor for yy_buf_obj


//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   void yy_buf_dmp(yy_this_err_obj, yy_dmp_title)
//
//  yy_buf_dmp() displays the values of the buffer state variables
//
//  yy_buf_dmp() is a debugging function we used when we were developing 
//  Yacc++.  We have included this function in case you want to dump the 
//  internal state of a buffer object associated with a lexer or input
//  object.
//
//////////////////////////////////////////////////////////////////////////////

void yy_buf_obj::yy_buf_dmp(
    yy_err_ptr   yy_this_err_obj, 
    const char   *yy_dmp_title)
{
    char  *char_ptr;

//  use the failsafe error object, if no error object to dump to

    if (yy_this_err_obj == NULL) {
        yy_this_err_obj = yy_err_failsafe_obj();
        }

//  display the title for the dump, if any

    if (yy_dmp_title != NULL) {
        yy_this_err_obj -> yy_err_printf("TITLE: %s\n", yy_dmp_title);
        }

//  display the EOF status

    if (yy_eof_read) {
        yy_this_err_obj -> yy_err_puts("@ EOF ");
        }

//  display the current token in the buffer

    yy_this_err_obj -> yy_err_printf("buf[%u..%u] = \"", 
        (size_t) (yy_tkn_start - yy_start), (size_t) (yy_tkn_end - yy_start));

    for (char_ptr = yy_tkn_start; char_ptr < yy_tkn_end; char_ptr++) {
        if (char_ptr == yy_end) {
            yy_this_err_obj -> yy_err_puts("EOF");
            break;
            }
        else if (*char_ptr == '\n') {
            yy_this_err_obj -> yy_err_puts("\\n");
            }
        else if (*char_ptr == '\r') {
            yy_this_err_obj -> yy_err_puts("\\r");
            }
        else if (*char_ptr == '\t') {
            yy_this_err_obj -> yy_err_puts("\\t");
            }
        else if (*char_ptr == '"') {
            yy_this_err_obj -> yy_err_puts("\\\"");
            }
        else if (*char_ptr == '\'') {
            yy_this_err_obj -> yy_err_puts("\\'");
            }
        else if (*char_ptr == '\\') {
            yy_this_err_obj -> yy_err_puts("\\\\");
            }
        else if (*char_ptr == '\0') {
            yy_this_err_obj -> yy_err_puts("\\0");
            }
	else if ((*char_ptr < ' ') || ('~' < *char_ptr)) {
            yy_this_err_obj -> yy_err_printf("\\x%x ", *char_ptr);
            }
        else {
            yy_this_err_obj -> yy_err_printf("%c ", *char_ptr);
            }
        }

//  display the lookahead state and character

    switch(yy_lhead_state) {

        case(yy_buf_lhead_state_not_read_):
            yy_this_err_obj -> yy_err_puts("\"\nlhead state=not read  ");
            break;

        case(yy_buf_lhead_state_read_):
            yy_this_err_obj -> yy_err_puts("\"\nlhead state=read  ");
            break;

        case(yy_buf_lhead_state_nterm_only_):
            yy_this_err_obj -> yy_err_puts("\"\nlhead state=nterm only  ");
            break;

        case(yy_buf_lhead_state_read_nterm_):
            yy_this_err_obj -> yy_err_puts("\"\nlhead state=read nterm  ");
            break;

        default:
            yy_this_err_obj -> yy_err_printf("\"\nunknown lhead state=%d  ", 
                yy_lhead_state);
            break;
        }

    if (yy_lhead_char == EOF) {
        yy_this_err_obj -> yy_err_puts("lhead=EOF  \"");
        }
    else if (yy_lhead_char == '\n') {
        yy_this_err_obj -> yy_err_puts("lhead=\\n  \"");
        }
    else if (yy_lhead_char == '\r') {
        yy_this_err_obj -> yy_err_puts("lhead=\\r  \"");
        }
    else if (yy_lhead_char == '\t') {
        yy_this_err_obj -> yy_err_puts("lhead=\\t  \"");
        }
    else if (yy_lhead_char == '"') {
	yy_this_err_obj -> yy_err_puts("lhead=\\\"  \"");
	}
    else if (yy_lhead_char == '\'') {
	yy_this_err_obj -> yy_err_puts("lhead=\\'  \"");
	}
    else if (yy_lhead_char == '\\') {
	yy_this_err_obj -> yy_err_puts("lhead=\\\\  \"");
	}
    else if (yy_lhead_char == '\0') {
        yy_this_err_obj -> yy_err_puts("lhead=\\0  \"");
        }
    else if ((yy_lhead_char < ' ') || ('~' < yy_lhead_char)) {
	yy_this_err_obj -> yy_err_printf("lhead=\\x%x  \"", yy_lhead_char);
	}
    else {
        yy_this_err_obj -> yy_err_printf("lhead=%c  \"", 
            yy_lhead_char);
        }

//  display up to 20 chars of additional lookahead 

    for (char_ptr = yy_tkn_end; 
         char_ptr < yy_end && char_ptr < yy_tkn_end + 20; char_ptr++) {
        if (*char_ptr == '\n') {
            yy_this_err_obj -> yy_err_puts("\\n");
            }
        else if (*char_ptr == '\r') {
            yy_this_err_obj -> yy_err_puts("\\r");
            }
        else if (*char_ptr == '\t') {
            yy_this_err_obj -> yy_err_puts("\\t");
            }
        else if (*char_ptr == '"') {
            yy_this_err_obj -> yy_err_puts("\\\"");
            }
        else if (*char_ptr == '\'') {
            yy_this_err_obj -> yy_err_puts("\\'");
            }
        else if (*char_ptr == '\\') {
            yy_this_err_obj -> yy_err_puts("\\\\");
            }
        else if (*char_ptr == '\0') {
            yy_this_err_obj -> yy_err_puts("\\0");
            }
	else if ((*char_ptr < ' ') || ('~' < *char_ptr)) {
            yy_this_err_obj -> yy_err_printf("\\x%x ", *char_ptr);
            }
        else {
            yy_this_err_obj -> yy_err_printf("%c ", *char_ptr);
            }
        }

//  display other information about the buffer 

    yy_this_err_obj -> yy_err_printf(
    "\"\nsize %u (%u read %u in current token %u unlexed) grow by %u\n",
        yy_size, (size_t) (yy_end - yy_start), 
        (size_t) (yy_tkn_end - yy_tkn_start), (size_t) (yy_end - yy_tkn_end), 
        yy_grow_by);

    yy_this_err_obj -> yy_err_printf(
       "buffer fields:    start %p  read %p  end %p\n",
        yy_start, yy_read_ptr, yy_end);

    yy_this_err_obj -> yy_err_printf("lineno %-6d tkn start %p   end %p\n\n",
        yy_lineno, yy_tkn_start, yy_tkn_end);

}   // yy_buf_dmp


void yy_buf_obj::yy_buf_extend(size_t yy_extend_buf_by) 
    { 
    char *yy_temp_buf;
    size_t yy_new_size;
    
//  determine the new buffer size.  First, try the larger of the size 
//  passed in and the grow_by size, and then the smaller of the to
//  quantities.  Note, when using the size passed in, round it up to
//  a multiple of the grow_by size.
//
//  If neither works, try adding just one more character.  And, finally,
//  see if any space is left in the current buffer without growing it.  
//  If all of the above fails, the buffer is full and cannot be grown, 
//  the application must be terminated.
//
//  Note, in the default case, the size passed in is the current buffer
//  size.  (See the no argument version of the function above.)  This
//  means that each call attempts to double the buffer size.

    if (yy_extend_buf_by < yy_grow_by) {
	if (yy_size < yy_size + yy_grow_by) {
	    yy_new_size = yy_size + yy_grow_by;
	    }
	else if (yy_size < yy_size + yy_extend_buf_by) {
	    yy_new_size = yy_size + yy_extend_buf_by;
	    }
	else if (yy_size < yy_size + 1) {
	    yy_new_size = yy_size + 1;
	    }
	else if (yy_start != yy_tkn_start) {
	    yy_buf_wrap();  // some space is left in the old buffer, use it
	    return;
	    }
	else { 
	    yy_err_report(yy_err_num_no_memory_);
	    yy_fail("unable to extend buffer");
	    return;
	    }
        }
    else {
	if (yy_extend_buf_by % yy_grow_by)  {
	    yy_extend_buf_by += yy_grow_by - 1 - (yy_extend_buf_by - 1) %
		yy_grow_by;
	    }
	if (yy_size < yy_size + yy_extend_buf_by) {
	    yy_new_size = yy_size + yy_extend_buf_by;
	    }
	else if (yy_size < yy_size + yy_grow_by) {
	    yy_new_size = yy_size + yy_grow_by;
	    }
	else if (yy_size < yy_size + 1) {
	    yy_new_size = yy_size + 1;
	    }
	else if (yy_start != yy_tkn_start) {
	    yy_buf_wrap();  // some space is left in the old buffer, use it
	    return;
	    }
	else { 
	    yy_err_report(yy_err_num_no_memory_);
	    yy_fail("unable to extend buffer");
	    return;
	    }
        }

//  attempt to allocate a larger buffer, starting with the requested size
//  and decreasing the size of the request until the request would not
//  result in a larger buffer.  In that case, try to see if there is any
//  space left in the current buffer without growing it, and if not
//  terminating the application.

    assert(0 < yy_new_size);
    yy_temp_buf = yy_start;

    yy_start = new char[yy_new_size+1];
    if (yy_start == NULL) {  // new() failure
	for (;;) {
	    --yy_new_size;
	    if (yy_size == yy_new_size) {
		yy_start = yy_temp_buf;
		if (yy_start != yy_tkn_start) {
		    yy_buf_wrap();  // some space is left in the old buffer, use it
		    return;
		    }
		else { 
		    yy_err_report(yy_err_num_no_memory_);
		    yy_fail("space unavailable from new");
		    return;
		    }
		}
	    yy_start = new char[yy_new_size+1];
	    if (yy_start != NULL) break; // new() succeeded;
	    }
        }

//  a larger buffer was allocated, move the text to the new buffer

    yy_size = yy_new_size;
    yy_read_ptr = (size_t)(yy_read_ptr - yy_temp_buf) + yy_start;
    yy_buf_wrap();  // copy all the characters to the bigger buffer
    delete [] yy_temp_buf;
    }

