/** \file
 **************************************************************************************************
 *
 * ABSTRACT:		General utility routines.
 *
 * FILE NAME:		$Workfile: utils.h $
 *
 * FILE VERSION:	$Revision: 1.1 $  $Date: 2004/08/23 09:04:04 $
 *
 * PROJECT:			P030620 - LTX SECS GEM Integration
 *
 * REFERENCES:		None.
 *
 * NOTES:			None.
 *
 * MODIFICATION RECORD:
 *
 * $History: utils.h $
 * 
 * *****************  Version 6  *****************
 * User: Ianh         Date: 13/10/03   Time: 14:18
 * Updated in $/libsdv
 * Replace file name in prologue with SourceSafe $Workfile macro.
 *
 * *****************  Version 5  *****************
 * User: Ianh         Date: 13/10/03   Time: 14:16
 * Updated in $/libsdv
 * Added copySecsValue().
 *
 * *****************  Version 4  *****************
 * User: Ianh         Date: 7/10/03    Time: 20:08
 * Updated in $/libsdv
 * Added extendPathName() prototype.
 *
 * *****************  Version 3  *****************
 * User: Ianc         Date: 7/10/03    Time: 15:38
 * Updated in $/libsdv
 * add params parsing
 *
 * *****************  Version 2  *****************
 * User: Ianc         Date: 2/10/03    Time: 15:28
 * Updated in $/libsdv
 * document
 *
 * *****************  Version 1  *****************
 * User: Ianc         Date: 1/08/03    Time: 13:24
 * Created in $/libsdv
 *
 * *****************  Version 1  *****************
 * User: Ianh         Date: 25/07/03   Time: 17:50
 * Created in $/libsdv/src
 * Check in by IanH at handover to IanC.
 *
 **************************************************************************************************
 */

#if !defined(UTILS_H)
#define UTILS_H


/* C library includes
 */

/* Program includes
 */
#include "fdstypes.h"



/**************************************************************************************************
 *
 *          G L O B A L S
 *
 **************************************************************************************************
 */



/**************************************************************************************************
 *
 *          E X P O R T E D   F U N C T I O N S
 *
 **************************************************************************************************
 */

void	safeStrcpy		( char * pcDest, unsigned uDestSize, const char * szSource );
int		safeStrcat		( char * pcDest, unsigned uDestSize, const char * szSource );
int		processArgsU		( int iArgc, char * szArgv[], char ** pszSdvDir,
						  int * piLogLevel, char ** pszLogFile, int * piFileLevel );
char *	extendPathName	( char * szPath, char * szExtend, char * szExtPath, int iExtPathSize );
void	copySecsValue	( Byte_T * pbSrc, Byte_T * pbDest, int iValSize );



#endif	/* UTILS_H */

/**************************************************************************************************
 *
 *			T H E   E N D
 *
 **************************************************************************************************
 */
