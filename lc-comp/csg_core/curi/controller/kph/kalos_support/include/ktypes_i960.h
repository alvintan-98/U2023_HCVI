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
 * In order for i960 data structures to be aligned the
 * same way as NT it is necessary to alter the default
 * behavior of the compiler.
 */
#pragma align 1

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
#define ULONG uint32_t		/* 32-bit unsigned value */
#endif

#ifndef UINT					/* 32-bit Unsigned value */
#define UINT unsigned
#endif

#ifndef BYTE					/* 8-bit unsigned value (0-255) */
#define BYTE unsigned char
#endif

#ifndef INT
#define INT int32_t					/* 32 bit signed value */
#endif

#ifndef DWORD
#define DWORD int32_t 
#endif

#ifndef _WORD_DEFINED
#define _WORD_DEFINED
typedef unsigned short WORD;
#endif /* _WORD_DEFINED */

#ifndef BOOL
#define BOOL int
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

/*
 * NULL definition
 */
#ifndef NULL
#define	NULL	((void *)0)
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
