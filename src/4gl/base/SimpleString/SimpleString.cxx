//////////////////////////////////////////////////////////////////////
//             Copyright 1999, LTX Corporation, Westwood, MA
//
// Author: Jeff McAlpine
// SimpleString.cxx  --  A simple string class source file
// 
//////////////////////////////////////////////////////////////////////

#include <SimpleString.hxx>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdarg.h>

#define MAX_SIMPLE_STRING 127

///////////////////// privates /////////////////////
// SimpleString::SimpleString(const SimpleString&)
//     {
//     }

void SimpleString::Release()
    {
    if (StrPtr)
        delete [] StrPtr;
    StrLen = 0;
    StrPtr = 0;
    }

void SimpleString::Init()
    {
    StrLen = 1;
    StrPtr = new char[StrLen];
    StrPtr[0] = '\0';
    }

///////////////////// publics /////////////////////
// Constructors
SimpleString::SimpleString()
    {
    Init();
    }

SimpleString::SimpleString(const char *s)
    {
    Set(s);
    }

// Destructor
SimpleString::~SimpleString()
    {
    Release();// don't leak any allocated memory
    }

void SimpleString::Set(const char *s)
    {
    int n = 0;
    
    Release();// don't leak any allocated memory
    
    if ((StrLen = strlen(s)) > MAX_SIMPLE_STRING)
        StrLen = MAX_SIMPLE_STRING;
    
    n = StrLen++;// incr StrLen for the terminator
    StrPtr = new char[StrLen];// allocate memory
    strncpy(StrPtr,s,n);      // copy it
    StrPtr[n] = '\0';    // terminate it
    }

//Retreival
char *SimpleString::Get() const
    {
    return (StrPtr);
    }

//
// Local Variables:
// c-file-style: "ltx"
// End:
//

