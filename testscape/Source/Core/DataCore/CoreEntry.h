
// The following ifdef block is the standard way of creating macros which make exporting 
// from a DLL simpler. All files within this DLL are compiled with the DATACORE_EXPORTS
// symbol defined on the command line. this symbol should not be defined on any project
// that uses this DLL. This way any other project whose source files include this file see 
// DATACORE_API functions as being imported from a DLL, wheras this DLL sees symbols
// defined with this macro as being exported.

#ifndef WIN32
#define DATACORE_API /*nothing*/
#else /* WIN32 */
#ifdef DATACORE_EXPORTS
#define DATACORE_API __declspec(dllexport)
#else
#define DATACORE_API __declspec(dllimport)
#endif
#endif /* WIN32 */
