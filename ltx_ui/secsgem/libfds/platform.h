/** \file
 **************************************************************************************************
 *
 * ABSTRACT:		Provide some portablility to enable initial development under Windows..
 *
 * FILE NAME:		$Workfile: platform.h $
 *
 * FILE VERSION:	$Revision: 1.1 $  $Date: 2004/08/23 09:04:04 $
 *
 * PROJECT:			P030620 - LTX SECS GEM Integration
 *
 * REFERENCES:		Compiler and OS documentation.
 *
 * NOTES:			None.
 *
 * MODIFICATION RECORD:
 *
 * Date			Version	Author		Details
 * 17-Jun-2003	V0.1a	I.Horton	Original version.
 * 03-Jul-2003	V1.0	I.Horton	Stage 1 Release.
 *
 * $History: platform.h $
 * 
 * *****************  Version 6  *****************
 * User: Ianc         Date: 2/10/03    Time: 15:28
 * Updated in $/libsdv
 * document
 * 
 * *****************  Version 5  *****************
 * User: Ianh         Date: 30/09/03   Time: 18:47
 * Updated in $/libsdv
 * Changed define check for Tru64.
 * Throw error on unknown platform.
 *
 * *****************  Version 4  *****************
 * User: Ianh         Date: 30/09/03   Time: 11:21
 * Updated in $/libsdv
 * Added endian define FDS_LITTLE_ENDIAN.
 * Added defines for printf format specifiers for 64 bit ints: PFI64,
 * PFU64.
 *
 * *****************  Version 3  *****************
 * User: Ianh         Date: 11/09/03   Time: 12:24
 * Updated in $/libsdv
 * Added SourceSafe $Workfile keyword.
 * Corrected macro name.
 *
 * *****************  Version 2  *****************
 * User: Ianh         Date: 10/09/03   Time: 14:55
 * Updated in $/libsdv
 * Added platform recognition from compiler predefined macros.
 *
 * *****************  Version 1  *****************
 * User: Ianh         Date: 25/07/03   Time: 17:52
 * Created in $/testcfg
 * Check in by IanH at handover to IanC.
 *
 * *****************  Version 3  *****************
 * User: Ianh         Date: 18/07/03   Time: 12:14
 * Updated in $/source/testcfg
 * Convert to UNIX end-of-line.
 *
 * *****************  Version 2  *****************
 * User: Ianh         Date: 18/07/03   Time: 9:37
 * Updated in $/source/testcfg
 * Removed copyright notice.
 * File version and history information now derived from SourceSafe.
 *
 **************************************************************************************************
 */


#define PLATFORM_UNKNOWN		0
#define PLATFORM_LINUX_I386		1
#define PLATFORM_TRU64_ALPHA	2
#define PLATFORM_WIN32_I386		3
#define PLATFORM_SOL_SPARC		4


#if defined(linux) && defined(i386)

/* Linux on a PC */
#define PLATFORM	PLATFORM_LINUX_I386
#define FDS_LITTLE_ENDIAN
#define PFI64		"lld"
#define PFU64		"llu"

#elif defined(__unix__) && defined(__alpha)

/* Tru64 on Alpha, DEC C compiler */
#define PLATFORM	PLATFORM_TRU64_ALPHA
#define FDS_LITTLE_ENDIAN
#define PFI64		"ld"
#define PFU64		"lu"

#elif defined(__unix) && defined(__sparc)
#define PLATFORM	PLATFORM_SOL_SPARC
#define FDS_LITTLE_ENDIAN
#define PFI64		"ld"
#define PFU64		"lu"

#elif defined(_WIN32)

#define PLATFORM	PLATFORM_WIN32_I386
#define FDS_LITTLE_ENDIAN
#define PFI64		"I64d"
#define PFU64		"I64u"

#else

#error "*** unknown platform"

#endif


#if PLATFORM == PLATFORM_WIN32_I386
#define strcasecmp stricmp
#define strerror(x) _strerror(NULL)
#endif



/**************************************************************************************************
 *
 *			T H E   E N D
 *
 **************************************************************************************************
 */
