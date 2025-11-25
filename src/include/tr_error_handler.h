/****************************************************************************
   Copyright (C) Trillium A Division of LTX 1988.  all rights reserved.
   Filename : tr_error_handler.h
              Please see tr_err_msg.h for details.
              Ivy Chow  9/29/89
              
   History:

      rrvt  4/26/04   Added two functions that perform the same function as tr_error_lookup.
                      
                      The function, getErrorDescHandle, returns a handle based on the string
                      that is passed to it (or zero if the string is not found).  The handle
                      is only 32 bits, is guaranteed to be unique and related to the key and
                      may be used for comparisons.
                      
                      The function, getErrorDescFormatString, accepts the handle and a 
                      reference to an EV_String.  It returns true as its value and a format
                      string if the handle is non-zero, otherwise it returns false.  The 
                      format string is suitable for use with a printf or like function.
                      
                      Note:  unlike tr_error_lookup, any trailing end of line characters are
                             not copied into the format string.
                             
 ****************************************************************************/
#ifndef TR_ERROR_HANDLER_H
#define TR_ERROR_HANDLER_H

#include "tr_err_msg.h"
#include <stdarg.h>
#include <values.h>
#include <string_typedefs.hxx>
#include <map>

extern std::map<int, int> trErrorCnts;

typedef void* ErrorDescHandle;

ErrorDescHandle getErrorDescHandle(const char* key);          // Returns non-zero handle

boolean         getErrorDescFormatString(ErrorDescHandle handle, EV_String& format);

int tr_error_lookup( const EV_String &err_key, EV_String &err_str, int max_len = MAXINT );

    /* Note: never use errno as argument, which is a macro in MT application */
int tr_error_handler (enum Severity s, statement_id m,enum err_type t,
		      const char * err_str,int errnum,  const char * file, int line, ...); 

int tr_error_handler_va (enum Severity s, statement_id m,enum err_type t,
      const char * err_str,int errnum,  const char * file, int line, va_list args); 


// This class is used to add text from Objects for the use in error messages.    

class ErrorBody {
char* body;
char* end;
char* p;
char* endEol;

public:

  // Construct with pointer to array to receive characters and the number of characters in
  // the array (i.e. sizeof(body))

  ErrorBody(char* b, int noBody);

  void add(ev_type type, const char* name);                 // Output Object type and name

  // Add label and description provided the description is non-null and non-empty

  void  add(const char* label, const char* desc);

  // Return current end of message

  char* currentEnd() {return p;}

  // Is message empty?

  boolean isEmpty() {return p == body;}

private:

  ErrorBody();                                                // Not defined
  };


/// interface class to route error to a gui tool via an enVision object.
class gui_error_router
{
 public:
  gui_error_router () { }
  virtual ~gui_error_router() { }
  virtual int can_route (enum Severity, const char *, enum err_type, int ) { return 0; }
  virtual void push_error ( const char * ) { }
  virtual int active() { return 0; }
};


#endif

