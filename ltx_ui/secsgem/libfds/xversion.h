/** \file
 **************************************************************************************************
 *
 * ABSTRACT:		Common header file for product and component version definition modules.
 *
 * FILE NAME:		$Workfile: xversion.h $
 *
 * FILE VERSION:	$Revision: 1.1 $  $Date: 2004/08/23 09:04:05 $
 *
 * PROJECT:			P030620 - LTX SECS GEM Integration
 *
 * REFERENCES:		None.
 *
 * NOTES:			Included by pversion.c and cversion.c
 *
 * MODIFICATION RECORD:
 *
 * $History: xversion.h $
 * 
 * *****************  Version 2  *****************
 * User: Ianh         Date: 2/10/03    Time: 14:54
 * Updated in $/libsdv
 * Added long & short names.
 *
 * *****************  Version 1  *****************
 * User: Ianh         Date: 2/10/03    Time: 11:25
 * Created in $/libsdv
 * New version information mechanism.
 *
 **************************************************************************************************
 */


typedef struct
{
	const char *	szVersion;
	const char *	szLongName;
	const char *	szShortName;
	const char *	szNumber;
	const char *	szMajor;
	const char *	szMinor;
	const char *	szBuild;
	const char *	szDate;
	const char *	szTime;
}
VersionInfo_S;

#define VERSION_PRODUCT_PREFIX		"Product Version: "
#define VERSION_COMPONENT_PREFIX	"Component Version: "



/**************************************************************************************************
 *
 *			T H E   E N D
 *
 **************************************************************************************************
 */
