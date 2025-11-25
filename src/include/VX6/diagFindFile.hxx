// Find a Pattern or Timing file (or any file that requires where the local directory should
// be tried when the DIAGENGR parameter is TRUE).


#ifndef diagFindFile_hxx
#define diagFindFile_hxx


#include "mtplib/mtp_boolean.h"
#include "newString.hxx"
#include "stdlib.h"
#include "string_typedefs.hxx"


// Copies source (src) into destination (dst) without leading or trailing single quotes, 
// spaces or tabs.  String may not have singqle quote, space or tab within quoted portion.

void removeQuotes(const EV_String& src, NewString& dst);



// Remove white space at beginning of string by returning pointer to first non-white space
// character.  String content is not changed.

const char* removeLeadingWhiteSpace(const char* stg);


// Find the file
//   Returns true if the file exists and the complete path is stored in name, otherwise
//   returns false (name is undisturbed).

boolean diagFindFile(const char* fileName, NewString& name);


// Return true when environment variable "DiagEngr" is true

boolean diagEngr();


#endif
