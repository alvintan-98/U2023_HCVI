// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
// 
// str_expand.hxx
//
// Copyright 1994 LTX Corporation, Westwood, MA
//
// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *


/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
 * REVISION HISTORY:
 *
 * 23-Jun-94    alb      Added support for generalizing str_expand_from_env,
 *                       include <Xm/Xm.h>
 * 06-May-94    alski    Changed str_expand_from_env().
 * 03-Apr-94	bsa	     Created
 *
 * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */
                        
#ifndef STR_EXPAND_HXX
#define STR_EXPAND_HXX

#include <Xm/Xm.h>
#include "include/sts.hxx"

extern "C" 
{

typedef TEXT * (*VariableLookupFunction)(TEXT *string, TEXT start_char, 
                                         XtPointer data);
}
VOID str_expand_from_env(const char* original_string, char* resultant_string,
                         STS &sts);  
const char* expand_matched_char_variables (const char* syntax, char* output, const char *delims, 
                                     VariableLookupFunction lookup_value,
                                     XtPointer client_data,
                                     STS &sts);


#endif
