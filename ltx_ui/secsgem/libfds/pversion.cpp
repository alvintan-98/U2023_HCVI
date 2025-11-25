/** \file
 **************************************************************************************************
 *
 * ABSTRACT:		Software product version definition module.
 *
 * FILE NAME:		$Workfile: pversion.c $
 *
 * FILE VERSION:	$Revision: 1.1 $  $Date: 2004/08/23 09:04:04 $
 *
 * PROJECT:			P030620 - LTX SECS GEM Integration
 *
 * REFERENCES:		None.
 *
 * NOTES:			Defines the global product version information structure.
 *					There is a single copy of this file for a software product.
 *					Either incorporate it into a common library, or link into each standalone
 *					component (binary).
 *
 * MODIFICATION RECORD:
 *
 * $History: pversion.c $
 * 
 * *****************  Version 3  *****************
 * User: Ianh         Date: 13/10/03   Time: 14:19
 * Updated in $/libsdv
 * Updated to V0.2.0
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

#include "xversion.h"


#define VERSION_LONGNAME	"LTX Gem Integration"
#define VERSION_SHORTNAME	"LTX"
#define VERSION_MAJOR		"0"
#define VERSION_MINOR		"2"
#define VERSION_BUILD		"0"
#define VERSION_NUMBER		VERSION_MAJOR "." VERSION_MINOR "." VERSION_BUILD
#define VERSION_DATE		"Oct 13 2003"
#define VERSION_TIME		"11:30.00"


VersionInfo_S	G_ProductVersion	=
	{
		VERSION_PRODUCT_PREFIX
			VERSION_LONGNAME " (" VERSION_SHORTNAME ") "
			" V" VERSION_NUMBER "  " VERSION_DATE "  " VERSION_TIME,
		VERSION_LONGNAME,
		VERSION_SHORTNAME,
		VERSION_NUMBER,
		VERSION_MAJOR,
		VERSION_MINOR,
		VERSION_BUILD,
		VERSION_DATE,
		VERSION_TIME
	};



/**************************************************************************************************
 *
 *			T H E   E N D
 *
 **************************************************************************************************
 */
