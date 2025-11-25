// Trim blanks from both ends of string
// (C) Copyright Software Design & Engineering
// All rights reserved
// rrvt 6/26/95


#ifndef trim_h
#define trim_h


// Trim blanks from both ends of string

char* trim(char* p);


// Remove whitespace from end of string, return number of bytes in string

int trimEnd(char* s);

#endif

