//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// ev_ns.hxx  --  
// 
//////////////////////////////////////////////////////////////////////
#ifndef EV_NS_HXX
#define EV_NS_HXX

/* Check for NULL string and return a (null). Solaris SEGV's when you
   do a printf on one BQ 12/18/96 */

#ifndef EV_NS
#define EV_NS(s) (((s) != NULL) ? (s) : "(Null)")
#endif

// The exact same thing, for std::string.
#ifndef EV_NS2
#define EV_NS2(s) ((s).empty() ? "(Null)" : (s).c_str())
#endif


#if ! defined(CMRPC_H)
//extern char *EV_NS(char *);
extern char* get_pure_tool( char* the_toolname );
extern int get_insure_tool( char* the_toolname );
#if __cplusplus
//extern const char *EV_NS(const char *);
extern const char* get_pure_tool( const char* the_toolname );
extern int get_insure_tool( const char* the_toolname );
#endif
#endif

// 2/27/08 Note from the LIN26 Project
// These typedefs were added to help us facilitate the writable-strings updates 
// that needed to be made in this project. NC_CHAR is used to cast away the const 
// for passing to a char* argument and NC_TEXT is used to cast away constness when 
// passing to a NC_TEXT argument.  Use them like this:
//   (NC_CHAR)MyConstCharVarToPassToChar
//   (NC_TEST)MyConstCharVarToPassToText
// While a simple (char*) cast would have achieved the same result, these typedefs
// allow us to find the places where these were needed and update them later.  
typedef char* NC_CHAR;
typedef char* NC_TEXT;

//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

 
