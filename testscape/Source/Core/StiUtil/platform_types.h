#ifndef _H_PLATFORM_TYPES
#define _H_PLATFORM_TYPES

/*
 * Definitions to normalize data types between Linux and Solaris
 *
 *  Types that exist in one platform, but not the other should
 * be concentrated here.  This file should not include any ltx
 * specific types.
 *
 */


/*
 * Definitions in Linux that Do not Exist is Solaris 8
 */
#if defined(SUN_TARGET)

#endif


/*
 * Defintions that do not exist in Linux but do exist in Solaris 8
 */
#ifdef LINUX

#endif


#endif // _H_PLATFORM_TYPES
