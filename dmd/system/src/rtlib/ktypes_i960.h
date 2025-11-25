#ifndef _KTYPES_I960_H
#define _KTYPES_I960_H

/*************************************************************
 *
 * Basic Kalos types for i960 software development.
 *
 *************************************************************/

#ifdef __cplusplus
extern "C" {
#endif

/*
 * NT types.
 *
 * These types are provided standard with the Windows/NT 
 * development system. They are defined here for use in 
 * i960 software.
 *
 * types defined here using #define are done in this way to
 * avoid conflict with "typedefs" of the same name in vxworks. 
 * Using a #define permits our definition to supercede theirs.
 */

#ifndef ULONG
//#define ULONG unsigned int		/* 32-bit unsigned value */
    typedef unsigned int ULONG;
    #define ULONG ULONGU
#endif
 // 32_to_64_porting
#ifndef UINT					/* 32-bit Unsigned value */
//#define UINT unsigned
    //##ModelId=4023FE5701C6
typedef unsigned int UINT;

#endif

/* 64 bit unsigned value */
//typedef unsigned long long int UINT64; //cko
//##ModelId=4023FE5702DF
#if defined(_MSC_VER)
	typedef unsigned __int64 uint64_t;
#elif defined(DIAMOND_LINUX)
#include <stdint.h> //contains declaration for uint64_t
#endif
//##ModelId=3FCF75B703D7
	typedef uint64_t UINT64; //cko for Linux and window 

/* lisa  5/19/2004  This has been moved to ktypes_64.h.
#define UCONST64(v) v##ULL
*/

#ifndef BYTE					/* 8-bit unsigned value (0-255) */
//#define BYTE unsigned char
    typedef unsigned char BYTE;
    #define BYTE BYTE
#endif

#ifndef INT
//#define INT int					/* 32 bit signed value */
    //##ModelId=4023FE5700A4
typedef int INT;
    #define INT INT
#endif

#ifndef DWORD
//#define DWORD int
    //##ModelId=4023FE570054
typedef unsigned int DWORD;
    #define DWORD DWORD
#endif

#ifndef _WORD_DEFINED
#define _WORD_DEFINED
//##ModelId=4023FE570220
typedef unsigned short WORD;
#endif /* _WORD_DEFINED */

#ifndef BOOL
//#define BOOL int
    //##ModelId=4023FE5601C5
typedef int BOOL;
    #define BOOL BOOL
#endif

/*
 * Constants
 */

#ifndef FALSE
#define FALSE 0
#endif

#ifndef TRUE
#define TRUE 1
#endif

#define _MAX_FNAME 256

#if 0
/*
 * Handy Debugging Aids
 *
 * VERIFY(condition,message)
 * ASSERT(condition,message)
 *
 * If the condition is FALSE a message is sent to the console window
 * indicating the source file, line number, and message. A developer
 * can place a breakpoint inside KAssertFailed() to breaktrap whenever
 * an ASSERT or VERIFY fails.
 *
 * VERIFY always happens. ASSERT only happens if the file is compiled
 * with the DEBUG flag.
 */

int KAssertFailed(const char* file, int line);
#define VERIFY(f) ((void)(!(f) && KAssertFailed(__FILE__, __LINE__)))
#ifdef DEBUG
#define ASSERT(f)          VERIFY(f)
#else 
#define ASSERT(f)          ((void)0)
#endif
#endif

#ifndef ASSERT
#define ASSERT assert
#endif

#ifdef DEBUG
#define MSTRACE printf
#else
#define MSTRACE 1?(void *)0:printf
#endif

/*
 * Global variable instantiation
 * 
 * Normally _GLOBAL_VAR_ is not defined so EXTERN is the same
 * as extern (ktypes.h). To instantiate all global variables one 
 * source file defines _GLOBAL_VAR_ and #includes all header files 
 * known to have EXTERN in them.
 */
#ifdef _GLOBAL_VAR_
#undef EXTERN
#define EXTERN
#endif

#ifdef __cplusplus
}
#endif

#endif
