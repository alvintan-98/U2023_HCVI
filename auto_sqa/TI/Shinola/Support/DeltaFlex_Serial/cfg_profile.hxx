/*******************************************************************
*
* DESCRIPTION:
*	For reading configuration strings from text files formatted
*	similar to the following:
*		[section123]
*		entry1=value1
*		entry2=value2
*		[sectionABC]
*		entryA=valueA
*
*	Leading and trailing spaces are ignored/stripped unless quoted.
*
* HISTORY:	 
*	1999.07.26 MSH - Original
*******************************************************************/

#ifndef _PROFILE_HXX_ 
#define _PROFILE_HXX_ 


#ifndef MODULE_TEST
#	include <tm_globals.hxx>
	EV_SCCS_STRINGS( SCCS_cfg_profile_HXX, "%Z% %G% %I% %M% LTX") 
#else
#	include <stdio.h>
#	include <stdlib.h>
#	include <string.h>
#	include <iostream.h>
#	include <fstream.h>
#	include <ctype.h>
	enum { FALSE = 0, TRUE = 1 };
	typedef int boolean;
#endif
#include "debug_goodies.hxx"


const char	PROFILE_SEC_HDR_OPEN  = '[';
const char	PROFILE_SEC_HDR_CLOSE = ']';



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
*	is an error condition the default value is returned.
*
* LIMITATIONS:
*	Currently a '#' cannot appear within a quoted string since it will be seen
*	as a comment marker. The string will be truncated one char short of the '#'.
*	This would be especially bad if it is the first char after the first quote.
*	Does not yet support line continuation/multiple line gets. Does not convert
*	escaped characters.
*
* *** GetStr ***
*
* DESCRIPTION:
*	All of the Get functions (except GetSection) are based on this function.
*	The Entry field is compared with those in the current section until a
*	a match is found. Then the field data string is returned. If the entry is
*	not found or an error occurs the default value is returned.
*	Check for errors using IsError().
*	If the Section == 0, data for first matching Entry is returned.
*	The returned pointer is only valid until the next call since it points
*	into the line buffer that is reused for each GetStr call.
*	Use GetStr(char*, size_t, const char*, const char*) to copy to external buffer.
* RETURNS:
*	The specified profile string or the default.
*****************************************************************************/
class CfgProfile
{
public:
					CfgProfile(const char* file_name = 0);
					~CfgProfile();
	boolean 		IsError() const { return Error; }
	void			SetSubSectionSeparator(char sep) { SubSecSep = sep; }	// default is NUL
	char			GetSubSectionSeparator() const { return SubSecSep; }
	boolean 		Open(const char* file_name);
	boolean 		IsOpen() const { return FileOpen; }
	void			Close() { cfgin.close(); FileOpen = FALSE; SectionFound = FALSE; }

	// Sets the section to search in. Specifying 0 (SetSection(0))means search all.
	// Allows setting subsections which are separated by the character set by
	// SetSubSectionSeparator.
	boolean			SetSection(const char* sec, const char* subsec1 = 0, const char* subsec2 = 0);
	boolean			SetSection(const char*, const char* subsec1, int subsec2);
	boolean			SetSection(const char*, int subsec1, int subsec2 = -1);
	const char* 	GetSection() const { return Section; }
	boolean 		IsSectionSet() const { return Section != 0 ? TRUE : FALSE; }
	boolean 		IsSectionFound() const { return SectionFound; }

	// copies the value str into supplied buffer; returns buf
	const char*		GetStr(char* buf, size_t bufsize, const char* entry, const char* default_val = "");

	// returned pointer is only valid until the next call
#ifdef DEBUG
	const char*		_GetStr( const char* entry, const char* default_val);
	const char*		GetStr(  const char* entry, const char* default_val = "")
	{	const char* str = _GetStr(entry, default_val);
		CERR << "CfgProfile: " << entry << "=" << (str ? str : "<default>") << endl;
		return str;
	}
#else
	const char*		GetStr(  const char* entry, const char* default_val = "");
#endif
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
	boolean			GetBool( const char* entry, boolean default_val = FALSE);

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

	// definitions
	enum
	{	RECORD_BUF_SIZE = 4096,
		INT_STRBUF_SIZE = 40
	};

private:
	inline boolean 	NextEntry();
	boolean 		NextRecord();
	inline boolean 	GotoSection();
	boolean 		FindSection();
	void			TrimString(char** str);

	boolean 		Error;
	boolean 		FileOpen;
	boolean 		SectionFound;
	char			SubSecSep;
	char 			*Section;
	char			*RecordBuf;
	char			*pszCurrentRecord;
	ifstream		cfgin;
	streampos		SectionPosn;
};


#endif	// end ifndef _PROFILE_HXX_
