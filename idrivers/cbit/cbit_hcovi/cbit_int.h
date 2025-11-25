#ifndef _CBIT_INT_H
#define _CBIT_INT_H

// generic cbit driver header file - apps 
// This file is for internal use - not visible to customer

#define UTL_CBIT_DEBUG_BUILD

#ifdef UTL_CBIT_DEBUG_BUILD
// for debug tracing to work the environment variable CBIT_TRACE must also be defined
// use "setenv CBIT_TRACE" (in csh) to turn on
// use "unsetenv CBIT_TRACE" (in csh) to turn off
#define UTL_TRACE if( getenv("CBIT_TRACE")) cout
#else
#define UTL_TRACE if(0) cout
#endif // UTL_CBIT_DEBUG_BUILD

#endif // _CBIT_INT_H
