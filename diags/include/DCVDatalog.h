// This file is modified to make it compatible with Linux and Solaris
// simply by defining DCV_DATALOG_DLL_EXPORTS to be a c-ctyle /*comment*/
//
// For Windows:
// The following ifdef block is the standard way of creating macros which make exporting 
// from a DLL simpler. All files within this DLL are compiled with the DCV_DATALOG_DLL_EXPORTS
// symbol defined on the command line (actually in the .vcproj file).
// This symbol should not be defined on any project that uses this DLL.
// This way any other project whose source files include this file see 
// DATACORE_API functions as being imported from a DLL, wheras this DLL sees symbols
// defined with this macro as being exported.

#ifndef WIN32
#define DCV_DATALOG_DLL /*nothing*/
#else /* WIN32 */
#ifdef DCV_DATALOG_DLL_EXPORTS
#define DCV_DATALOG_DLL __declspec(dllexport)
#else
#define DCV_DATALOG_DLL __declspec(dllimport)
#endif
#endif /* WIN32 */

