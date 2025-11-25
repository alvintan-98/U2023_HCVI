#ifndef _SHARDED_INCLUDE_H_INCLUDED_

// Lets define some different types of functions for reference
// The <xx>_PARAM_FUNC are the defines we are declaring
//
typedef int (*NO_PARAM_FUNC)(void);
typedef int (*INT_INT_PARAM_FUNC)(int, int);
typedef char * (*CHAR_PARAM_FUNC)(char *);

// For this to work, one project needs to import while the other exports.
// therefore we create a master/slave relationship
//
#ifndef __THE_DLL_MASTER__
#define _the_dll_method_ __declspec(dllimport)
#else
#define _the_dll_method_ __declspec(dllexport) 
#endif

// If we want to use register functions, then we should use the callback
// method, declare a few defaults
//
#define return_bool     bool      CALLBACK
#define return_int      int       CALLBACK
#define return_charP    char *    CALLBACK

_the_dll_method_ bool a_simple_register_func(CHAR_PARAM_FUNC func);


#define _SHARDED_INCLUDE_H_INCLUDED_
#endif //_SHARDED_INCLUDE_H_INCLUDED_
