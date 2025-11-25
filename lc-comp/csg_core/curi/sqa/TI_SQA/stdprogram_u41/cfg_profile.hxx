
 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : cfg_profile.hxx                
        VERSION NO.     : 1.7
        FILE CREATED    : 11/29/12 14:31:28
        PREVIOUS DELTA  : 05/04/06 14:16:40
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.cfg_profile.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  cfg_profile.hxx                  ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     04/27/00    First SCCS release of Fusion stdprog ***/
/***  dvo   1.2     04/27/00    Unique name for SCCS string var      ***/
/***  dvo   1.3     07/25/00    Add define VX250 for R10.5.2         ***/
/***        1.4     10/07/00    Last major change from LTX           ***/
/***  dvo   1.5     10/07/00    Eliminate static char SCCS line      ***/
/***  dvo   1.6     02/19/04    Cleanup and bug fixes from Michael   ***/
/***                            Holman visit February 2004           ***/
/***  dvo   1.7     05/04/06    Linux compile updates                ***/
/***                                                                 ***/
/***********************************************************************/


/*****************************************************************************

  Copyright (C) LTX Corp. 1999-2001 ALL RIGHTS RESERVED

  Module : cfg_profile.hxx
  Purpose:
	For reading configuration strings from text files formatted
	similar to the following:
	   [section123]
	   entry1=value1
	   entry2=value2
	   entry3=123
	   entry4=False
	   [sectionABC]
	   entryA = "valueA" #comment

	Leading and trailing spaces are ignored/stripped unless quoted.

  Tabs   : set at 4 places.

  Testing:
 	Contains module self-test code. The module should be compiled as a
	stand-alone executable and run if any changes are made. See the end of
	the cxx file for test code and make file.

  History:
	1999.07.26 - Michael Holman
		-Original
	2001.02.14 - Michael Holman
		-Added DFLT_SUBSECTION_SEPARATOR and made the default '.' (was \0).
		-Changed debug info to write section name in delimeters instead of
		 SetSection(<name>).
	2001.04.02 - Michael Holman
		-Added ClrError.
		-Made Open() clear errors.
	2001.08.09 - Michael Holman
		-Added logging stream and made debug logging switchable and present in
		 production code.
		-Made self-test code automatic and changed good exit value to 0.
		-Added ability to fetch multiple entries of same name.
		-Now can handle '#' character within quoted strings.
		-Added more and improved comments.
	2001.12.05 - Michael Holman
		-Added IsEntryFound().
		-Added some module test code.

	LIMITATIONS:
		-Currently SetSection will destroy the data returned by an immediately
		 previous GetStr function.
*****************************************************************************/

#ifndef _PROFILE_HXX_ 
#define _PROFILE_HXX_ 


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mtplib/ev_iostream.hxx>
#include <ctype.h>
#include "std_globs.hxx"
#include "debug_goodies.hxx"


const char	PROFILE_SEC_HDR_OPEN  = '[';
const char	PROFILE_SEC_HDR_CLOSE = ']';
const char	DFLT_SUBSECTION_SEPARATOR = '.';



/*****************************************************************************
* *** CfgProfile class ***
*
* DESCRIPTION:
*	Routines to search the configuration file for specified entries. When
*	found the corresponding value is returned. All of the Get functions are
*	fail-safe. If the entry is not found or an error occurs the default value
*	is returned. Check for errors using IsError().
*	If the Section is not specified, data for first matching entry is returned.
*	Note that searches are case IN-sensitive. If the file is not open or there
*	is an error condition the default value is returned. It can find multiple
*	entries of the same name (they are returned in the sequence found from the
*	starting position and wrapping around the section if necessary). Searching
*	for other entries in between like-named entries is likely to cause some
*	of the like-named entries to be missed or repeated.
*
*	If Verbose(TRUE) then messages are printed to the log stream (set by
*	out(ostream&) (by default cerr). These messages include opening closing
*	notifications and the results of every Get function. For non string
*	values when the default is returned the string "<default>" is printed rather
*	than the actual default value.
*
* LIMITATIONS:
*	Does not support line continuation/multiple line gets. Does not convert
*	escaped characters.
*
* *** GetStr ***
*
* DESCRIPTION:
*	All of the Get functions (except GetSection) are based on GetStr.
*	The Entry field is compared with those in the current section until a
*	a match is found. Then the field data string is returned. If the entry is
*	not found or an error occurs the default value is returned. White space
*	is ignored. For string entries, leading and trailing white space and optional
*	enclosing single or double quotes are removed. When the string is enclosed in 
*	quotes then enclosed white space is retained. Strings enclosed in single
*	quotes may contain double quotes and vice versa.
*	Check for errors using IsError().
*	If the Section == 0, data for first matching Entry is returned regardless
*	of what section it is in.
*	The returned string pointer is only valid until the next call since it points
*	into the line buffer that is reused for each GetStr call.
*	Use GetStr(char*, size_t, const char*, const char*) to copy to external buffer.
*
* RETURNS:
*	The specified profile string or the default.
*****************************************************************************/
class CfgProfile
{
public:
					CfgProfile(const char* file_name = 0);
	virtual			~CfgProfile();
	bool 			IsError() const { return Error; }
	void	 		ClrError() { Error = FALSE; }
	void			SetSubSectionSeparator(char sep) { SubSecSep = sep; }	// default is '.'; use '\0' for none
	char			GetSubSectionSeparator() const { return SubSecSep; }
	bool 			Open(const char* file_name);
	bool 			IsOpen() const { return FileOpen; }
	void			Close() { cfgin.close(); FileOpen = FALSE; SectionFound = FALSE; }
	void 			Verbose(bool yn) { VerboseFlag = yn; }
	bool 			IsVerbose()  const { return VerboseFlag; }
	ostream&		log()
					{	return out() << "CfgProfile: ";
					}
	void			out(ostream& ost) { pout = &ost; } // sets the message output stream
	ostream&		out() { return *pout; }

	// Sets the section to search in. Specifying 0 (SetSection(0))means search all.
	// Allows setting subsections which are separated by the character set by
	// SetSubSectionSeparator.
	bool			SetSection(const char* sec, const char* subsec1 = 0, const char* subsec2 = 0);
	bool			SetSection(const char*, const char* subsec1, int subsec2);
	bool			SetSection(const char*, int subsec1, int subsec2 = -1);
	const char* 	GetSection()     const { return Section != 0 ? Section : ""; }
	bool 			IsSectionSet()   const { return Section != 0 ? TRUE : FALSE; }
	bool 			IsSectionFound() const { return SectionFound; }
	// true if last entry was found, false otherwise and after SetSection
	bool 			IsEntryFound()   const { return EntryFound; }

	// copies the value str into supplied buffer; returns buf
	const char*		GetStr(char* buf, size_t bufsize, const char* entry, const char* default_val = "");

	// returned pointer is only valid until the next call
	const char*		GetStr(  const char* entry, const char* default_val = "")
	{	const char* str = _GetStr(entry, default_val);
		if (IsVerbose()) { log() << entry << " = " << (str ? str : "<default>") << endl; }
		return str;
	}
	int				GetInt(  const char* entry, int default_val = 0)
					{	const char *s = GetStr(entry, 0);
						return s != 0 ? atoi(s) : default_val;
					}
	long			GetLong( const char* entry, long default_val = 0)
					{	const char *s = GetStr(entry, 0);
						return s != 0 ? atol(s) : default_val;
					}
	char			GetChar( const char* entry, char default_val = '\0')
					{	const char *s = GetStr(entry, 0);
						return s != 0 ? *s : default_val;
					}
	double			GetFloat(const char* entry, double default_val = 0)
					{	const char *s = GetStr(entry, 0);
						return s != 0 ? atof(s) : default_val;
					}
	// file value format: decimal, octal (0...), hex (0x...)
	unsigned int	GetUint( const char* entry, unsigned int default_val = 0)
					{	const char *s = GetStr(entry, 0);
						return s != 0 ? strtoul(s, NULL, 0) : default_val;
					}
	// file value format: decimal, octal (0...), hex (0x...)
	unsigned long	GetUlong(const char* entry, unsigned long default_val = 0)
					{	const char *s = GetStr(entry, 0);
						return s != 0 ? strtoul(s, NULL, 0) : default_val;
					}
	// file value format: 0|1[true|false] any case
	bool			GetBool( const char* entry, bool default_val = FALSE);

	// the default argument determins the type
	const char*		Get(const char* entry, const char* default_val)
					{	return GetStr(entry, default_val);
					}
	int				Get(const char* entry, int default_val)
					{	return GetInt(entry, default_val);
					}
	long			Get(const char* entry, long default_val)
					{	return GetLong(entry, default_val);
					}
	char			Get(const char* entry, char default_val)
					{	return GetChar(entry, default_val);
					}
	float			Get(const char* entry, float default_val)
					{	return GetFloat(entry, default_val);
					}
	double			Get(const char* entry, double default_val)
					{	return GetFloat(entry, default_val);
					}
	unsigned int	Get(const char* entry, unsigned int default_val)
					{	return GetUint(entry, default_val);
					}
	unsigned long	Get(const char* entry, unsigned long default_val)
					{	return GetUlong(entry, default_val);
					}
#if defined (HAVE_BOOL)
	bool			Get(const char* entry, bool default_val)
					{	return GetBool(entry, default_val);
					}
#endif
	virtual void	dump(ostream& ost = cerr, int indent = 0);

	// definitions
	enum
	{	RECORD_BUF_SIZE = 4096,
		INT_STRBUF_SIZE = 40
	};

	ifstream&		GetFile() { return cfgin; }

private:
	const char*		_GetStr( const char* entry, const char* default_val);
	bool 			NextEntry();
	bool 			NextRecord();
	bool 			GotoSection();
	bool 			FindSection();
	bool 			WrapSection();
	void			TrimString(char** str);
	bool			IsSectionHdr();

	bool 			Error;
	bool 			FileOpen;
	bool 			SectionFound;
	bool 			EntryFound;
	char			SubSecSep;
	char 			*Section;
	char			*RecordBuf;
	char			*pszCurrentRecord;
	ifstream		cfgin;
	streampos		SectionPosn;
	streampos		StartingPosn;
	bool 			VerboseFlag;
	bool 			WrapFlag;
	ostream*		pout;
}; // CfgProfile

inline 	bool CfgProfile::IsSectionHdr()
{	return *pszCurrentRecord == PROFILE_SEC_HDR_OPEN ? TRUE : FALSE;
}

inline ostream& operator<<(ostream& ost, const CfgProfile& obj)
{	return ost << "CfgProfile: " << (obj.IsError() ? "ERROR" : "OK") << ": " << (obj.IsOpen() ? "" : "not ") << "open, [" << obj.GetSection() << "]";
}


#endif	// end ifndef _PROFILE_HXX_



/*                                     ////
                                      |. .|
                                     <| ^ |>
                                     (  -  )
                               ooo   -------   ooo
********************************************************************************/
