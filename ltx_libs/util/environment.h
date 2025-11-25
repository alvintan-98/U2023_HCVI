/*******************************************************************************
 *             Copyright 2005, LTX Corporation, Westwood, MA
 *
 * Author: David Phu
 * environment.h  --  
 * 
 *******************************************************************************
 */

#ifndef ENVIRONMENT_H
#define ENVIRONMENT_H

#include "include/ltx_std.h"

// isIncludedInStr()
// Description:
//     checks if the test_str is found in the target_str based on the matching rule.
//     This method works on the string value reprsenting the unix environment value.
// Arguemnts:
//     target_str     : a string reprsenting the target to be tested against
//     test_str       : a string to check if it is included in target_str
//     exact_match    : a BOOL type used to specify the matching rule:
//                      TRUE = exact matching; FALSE = loose matching.
// Pre-condition:
//     For Solaris 5.7 or older, the maximum environment size in Csh is about 1024 characters.
//     This limitation is no longer valid in Solaris 5.8.
//     The underlying implementation of this function assumes there is no limitation on
//     the size of the environment variable (aka., use Solaris 5.8).
// Post-condition:
//     None
// Return value:
//     Returns TRUE if test_str is found in target_str according to the matching rule.
//     Returns FALSE automatically if either target_str or test_str is NULL or empty.
// Examples:
//     target_str="/user/bin/SUN:/usr/bin:."
//     test_str="/user/bin"
//     if exact_match = TRUE, the method returns FALSE
//     if exact_match = FALSE, the method returns TRUE since /user/bin matches /user/bin/SUN
//     However, if the test_str is "/usr/bin", then the method will return TRUE for
//     both matching rules.
BOOL isIncludedInStr(const char *target_str, const char *test_str, BOOL exact_match = TRUE);


    

/*
 * Local Variables:
 * c-file-style: "ltx"
 * End:
 *
 */
#endif

