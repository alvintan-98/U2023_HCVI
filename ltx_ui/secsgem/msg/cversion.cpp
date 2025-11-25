/** \file
 **************************************************************************************************
 *
 * ABSTRACT:		Software component version definition module.
 *
 * FILE NAME:		$Workfile: cversion.c $
 *
 * FILE VERSION:	$Revision: 1.2 $  $Date: 2004/09/24 14:14:57 $
 *
 * PROJECT:			
 *
 * REFERENCES:		None.
 *
 * NOTES:			Defines the global component version information structure.
 *					Each individual software component (binary) has its own version of this file.
 *
 * MODIFICATION RECORD:
 *
 * $History: cversion.c $
 * 
 **************************************************************************************************
 */

#include "xversion.h"


#define VERSION_LONGNAME	"LTX Message Handler"
#define VERSION_SHORTNAME	"msg"
#define VERSION_MAJOR		"0"
#define VERSION_MINOR		"2"
#define VERSION_BUILD		"13"
#define VERSION_NUMBER		VERSION_MAJOR "." VERSION_MINOR "." VERSION_BUILD
#define VERSION_DATE		__DATE__
#define VERSION_TIME		__TIME__


VersionInfo_S	G_ComponentVersion	=
	{
		VERSION_COMPONENT_PREFIX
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
