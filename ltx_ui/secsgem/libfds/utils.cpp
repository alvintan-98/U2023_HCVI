/** \file
 **************************************************************************************************
 *
 * ABSTRACT:		General utility routines.
 *
 * FILE NAME:		$Workfile: utils.c $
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
 * $History: utils.c $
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
 * User: Ianh         Date: 7/10/03    Time: 20:09
 * Updated in $/libsdv
 * Added extendPathName().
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


/* C library includes
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

/* Program includes
 */
#include "fdstypes.h"



/**************************************************************************************************
 *
 *			D E F I N I T I O N S
 *
 **************************************************************************************************
 */



/**************************************************************************************************
 *
 *			G L O B A L S
 *
 **************************************************************************************************
 */



/**************************************************************************************************
 *
 *			F U N C T I O N S
 *
 **************************************************************************************************
 */

/*==================================================================================================
 *
 * NAME:		safeStrcpy
 *//**
 * \brief		Safe string copy.
 *
 * \return 		void
 *
 * NOTES:		Checks source string will fit into dest buffer, and truncates if not. Dest buffer
 *				will not be overflowed and dest string will always be null-terminated.
 *
 *==================================================================================================
 */
void
safeStrcpy
(
	char *			pcDest,						/**< ptr to char * destination	*/
	unsigned		uDestSize,					/**< destination length			*/
	const char *	szSource					/**< ptr to char * src			*/
)
{
	unsigned	uSrcLen;


	uSrcLen = strlen( szSource );
	if ( uSrcLen >= uDestSize )
	{
		uSrcLen = uDestSize - 1;
	}
	memmove( pcDest, szSource, uSrcLen );
	pcDest[uSrcLen] = '\0';
}
/* safeStrcpy */


/*==================================================================================================
 *
 * NAME:		safeStrcat
 *//**
 * \brief		Safe string append.
 *
 * \return 		length of resulting string (not including null).
 *
 * NOTES:		Checks source string will fit onto end of dest, and truncates if not. Dest buffer
 *				will not be overflowed and dest string will always be null-terminated.
 *
 *==================================================================================================
 */
int
safeStrcat
(
	char *			pcDest,						/**< ptr to char * destination	*/
	unsigned		uDestSize,					/**< destination length			*/
	const char *	szSource					/**< ptr to char * src			*/
)
{
	unsigned	uSrcLen;
	unsigned	uDestLen;


	uSrcLen = strlen( szSource );
	uDestLen = strlen( pcDest );
	if ( (uSrcLen + uDestLen) >= uDestSize )
	{
		uSrcLen = uDestSize - uDestLen - 1;
	}
	memmove( pcDest + uDestLen, szSource, uSrcLen );
	pcDest[uDestLen + uSrcLen] = '\0';
	return (uDestLen + uSrcLen);
}
/* safeStrcat */


/*=================================================================================================
 *
 * NAME:		processArgs
 *//**
 * \brief		handle command args
 *
 * \return		0 if args processed ok, 1 otherwise
 *
 *				maximal exec arg list is:
 *					<prog name> -d <sdv dir> -c<console level> -F <log file> -f<file level>
 *				i.e. 7 args
 *				+ terminating NULL -> 8
 */
/*===============================================================================================*/
int
processArgsU
(
	int			iArgc,							/**< int arg count				*/
	char *		szArgv[],						/**< ptr to arg ptr array		*/
	char **		pszSdvDir,						/**< ptr to ptr to dir			*/
	int *		piLogLevel,						/**< ptr to int log level		*/
	char **		pszLogFile,						/**< ptr to ptr to log file		*/
	int *		piFileLevel						/**< ptr to int file level		*/
)
{
	int 	iArg;
	int		iRetval	= 0;

	while ( 1 )
	{
		iArg = getopt( iArgc, szArgv, "d:c:F:f:" );

		if( iArg == -1 )
		{
			/* end of options */
			break;
		}

		switch ( iArg )
		{
			case 'd':			/* SDV directory */
				*pszSdvDir = optarg;
				break;

			case 'c':			/* console logging + level */
				*piLogLevel = atoi(optarg);
				break;

			case 'F':			/* log file */
				*pszLogFile = optarg;
				break;

			case 'f':			/* file log level */
				*piFileLevel = atoi(optarg);
				break;

			default:
				fprintf( stderr, "unrecognised option %c\n", iArg );
				iRetval = 1;
				break;
		}
		/* switch ( iArg ) */
	}
	/* while ( 1 ) */

	return iRetval;
}
/* processArgs */


/*=================================================================================================
 *
 * NAME:		extendPathName
 *//**
 * \brief		Insert a string into a pathname at the end but before any suffix.
 *
 * \return		(char *) ptr to extended name
 */
/*===============================================================================================*/
char *
extendPathName
(
	char *	szPath,								/**< path to extend					*/
	char *	szExtend,							/**< extension string				*/
	char *	szExtPath,							/**< extended path					*/
	int		iExtPathSize						/**< size of extended path buffer	*/
)
{
	char *	pcDot;


	pcDot = strrchr( szPath, '.' );
	if ( pcDot )
	{
		*pcDot = '\0';
	}

	safeStrcpy( szExtPath, iExtPathSize, szPath );
	safeStrcat( szExtPath, iExtPathSize, "_" );
	safeStrcat( szExtPath, iExtPathSize, szExtend );

	if ( pcDot )
	{
		*pcDot = '.';
		safeStrcat( szExtPath, iExtPathSize, pcDot );
	}

	return szExtPath;
}
/* extendPathName */


/*=================================================================================================
 *
 * NAME:		copySecsValue
 *//**
 * \brief		Copy SECS value to/from host variable.
 *
 *				Takes care of byte-ordering differences between SECS 2 (big-endian) and host.
 *
 * \return		void
 */
/*===============================================================================================*/
void
copySecsValue
(
	Byte_T *	pbSrc,							/**< ptr to source value	*/
	Byte_T *	pbDest,							/**< ptr to destination		*/
	int			iValSize						/**< value size in bytes	*/
)
{
#ifdef FDS_LITTLE_ENDIAN

	/* Reverse bytes for each value */

	int		iBytNr;

	/* point to last byte */
	pbSrc += iValSize - 1;
	for ( iBytNr = 0; iBytNr < iValSize; ++iBytNr )
	{
		*pbDest = *pbSrc;
		--pbSrc;
		++pbDest;
	}

#else

	/* same byte ordering, straight memcpy will do */

	memcpy( pbDest, pbSrc, iElemSize );

#endif
}
/* copySecsValue */



/**************************************************************************************************
 *
 *			T H E   E N D
 *
 **************************************************************************************************
 */
