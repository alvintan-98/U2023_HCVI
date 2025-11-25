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
 	Uses module self-test code. The module should be compiled as part of a
	stand-alone module test executable and run if any changes are made. See the
	associated <module name>.sqa.cxx file for test code.

  History:
	1999.07.26 - Michael Holman
		-Original
	2001.02.14 - Michael Holman
		-Added DFLT_SUBSECTION_SEPARATOR and made the default '.' (was \0).
		-Changed debug info to write section name in delimiters instead of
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
	2004.12.16 - Michael Holman
		-Convert to new C++ standard headers.
		-Made dump function const.
		-Move most header includes from hxx to cxx.
	2005.12.01 - Michael Holman
		-Move some (previously) inlines to cxx.
	2006.09.19 - Michael Holman
		-Move GetStr to cxx. Update comments.
		-Add process_value template to improve logging.
	2008.10.07 - Michael Holman
		-Add search paths.
		-Add Section wrapping control.

	LIMITATIONS:
		-Currently SetSection will destroy the data returned by an immediately
		 previous GetStr function.
*****************************************************************************/

#ifndef CFG_PROFILE_HXX
#define CFG_PROFILE_HXX




#include <iostream>
#include <fstream>



const char	PROFILE_SEC_HDR_OPEN  = '[';
const char	PROFILE_SEC_HDR_CLOSE = ']';
const char	DFLT_SUBSECTION_SEPARATOR = '.';
const char	VAR_NAME_SEPARATOR = '"';

#define CONFIG_VARIABLE_TYPE_NO_TYPE    0
#define CONFIG_VARIABLE_TYPE_STRING     1
#define CONFIG_VARIABLE_TYPE_INT        2
#define CONFIG_VARIABLE_TYPE_BOOL       3
#define CONFIG_VARIABLE_TYPE_BOOL_FORCE 4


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
*	If Verbose(true) then messages are printed to the log stream (set by
*	out(ostream&) (by default cerr). These messages include opening closing
*	notifications and the results of every Get function. When the default value
*	is returned the log stream displays the value enclosed in square brackets.
*	Integer values in the log stream are displayed in decimal even if they were
*	specified in octal or hex.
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
*	Open function:
*	Opens the specified file for reading. Accepts a colon-separated search path
*	to search for the file_name in order given. If the search path is NULL or
*	empty it loads the file_name as given. If a path is specified in addition
*	to the file name in file_name then it is prepended with any search paths
*	given in search_path. The path string is expanded using wordexp so that
*	environment variables in the path are correctly handled. Slashes are added
*	as needed so paths with or without trailing slash characters are acceptable.
*
* RETURNS:
*	The specified profile string or the default.
*****************************************************************************/
class CfgProfile
{
public:
					CfgProfile(const char* file_name = 0, const char* search_path = 0);
	virtual			~CfgProfile();
	bool 			IsError() const { return Error; }
	void	 		ClrError() { Error = false; }
	void			SetSubSectionSeparator(char sep) { SubSecSep = sep; }	// default is '.'; use '\0' for none
	char			GetSubSectionSeparator() const { return SubSecSep; }
	bool 			Open(const char* file_name, const char* search_path = 0);
	bool 			IsOpen() const { return FileOpen; }
	void			Close() { cfgin.close(); FileOpen = false; SectionFound = false; }
	void 			Verbose(bool yn) { VerboseFlag = yn; }
	bool 			IsVerbose()  const { return VerboseFlag; }
	std::ostream&		log()
					{	return out() << "CfgProfile: ";
					}
	void			out(std::ostream& ost) { pout = &ost; } // sets the message output stream
	std::ostream&		out() { return *pout; }

	// Sets the section to search in. Specifying 0 (SetSection(0))means search all.
	// Allows setting subsections which are separated by the character set by
	// SetSubSectionSeparator.
	bool			SetSection(const char* sec, const char* subsec1 = 0, const char* subsec2 = 0);
	// Resets search position to top of current section if it is set; returns
	// false if a section is not set. Use when finding multiple entries of the
	// same name after already searching for other entries. Following like-named
	// entries use WrapEnable(true) if further searching is required in the section.
	bool			ResetSection(bool wrap_enable);
	const char* 	GetSection()     const { return Section != 0 ? Section : ""; }
	bool 			IsSectionSet()   const { return Section != 0 ? true : false; }
	bool 			IsSectionFound() const { return SectionFound; }
	// true if last entry was found, false otherwise and after SetSection
	bool 			IsEntryFound()   const { return EntryFound; }
	// The entry search picks up where it left off from the last Get; normally, it will wrap around
	// at the end of a section (or the file if no section is set), but this makes it impossible to
	// know you have the last one in a set of entries all having the same identifier. To facilitate
	// multiple entries with the same identifier, the wrapping can be disabled. Then, after the last
	// entry of the same name is found the default value is returned by the Get function and
	// IsEntryFound() returns false. The wrapping is re-enabled automatically when a new section is
	// set, and should be re-enabled if searching for additional entries in a section after disabling.
	bool 			WrapEnable(bool f)     { return WrapEnableFlag = f; }
	bool 			IsWrapEnable()   const { return WrapEnableFlag; }

	// tasatrya, SPR151526
    bool FindVariable(std::string& szSectionName, std::string& szSectionHeader, std::string& strVarName, std::string& strVar, int& type, int& iVarValue, bool& bVarValue, std::string& strVarVal, bool& bForce);
    bool IsNumber(const std::string& str);




	// returned pointer is only valid until the next call
	const char*		GetStr(const char* entry, const char* default_val = "");

	int				GetInt(  const char* entry, int default_val = 0);

	signed int			GetLong( const char* entry, signed int default_val = 0);
	double			GetFloat(const char* entry, double default_val = 0);

	// file value format: 0|1[true|false] any case
	bool			GetBool( const char* entry, bool default_val = false);

	// the default argument determins the type
	int				Get(const char* entry, int default_val)
					{	return GetInt(entry, default_val);
					}
	long			Get(const char* entry, long default_val)
					{	return GetLong(entry, default_val);
					}
	float			Get(const char* entry, float default_val)
					{	return GetFloat(entry, default_val);
					}
	double			Get(const char* entry, double default_val)
					{	return GetFloat(entry, default_val);
					}
#if defined (HAVE_BOOL)
	bool			Get(const char* entry, bool default_val)
					{	return GetBool(entry, default_val);
					}
#endif
	virtual void	dump(std::ostream& ost = std::cerr, int indent = 0) const;

	// definitions
	enum
	{	RECORD_BUF_SIZE = 4096,
		INT_STRBUF_SIZE = 40
	};

	std::ifstream&		GetFile() { return cfgin; }
    static std::string getConfigFilePath();

private:
	const char*		_GetStr( const char* entry, const char* default_val);
	bool 			NextEntry();
	bool 			NextRecord();
	bool 			PrepareStartingPosn();
	bool 			FindSection();
	bool 			WrapSection();
	void			TrimString(char** str);
	bool			IsSectionHdr();
	template<typename val_type> val_type process_value(const char* entry, const char* s, val_type val);

    // tasatrya, SPR151526
    std::string trimString(const std::string& strLine);
    bool IsForce(const std::string& str);

	bool 			Error;
	bool 			FileOpen;
	bool 			SectionFound;
	bool 			EntryFound;
	char			SubSecSep;
	char 			*Section;
	char			*RecordBuf;
	char			*pszCurrentRecord;
	std::ifstream	cfgin;
	std::streampos	SectionPosn;
	std::streampos  StartingPosn;
	std::streampos  SectionPosFN;
	bool 			VerboseFlag;
	bool 			WrapFlag;
	bool 			WrapEnableFlag;
	std::ostream 	*pout;
}; // CfgProfile

inline 	bool CfgProfile::IsSectionHdr()
{	return *pszCurrentRecord == PROFILE_SEC_HDR_OPEN ? true : false;
}

inline std::ostream& operator<<(std::ostream& ost, const CfgProfile& obj)
{	return ost << "CfgProfile: " << (obj.IsError() ? "ERROR" : "OK") << ": " << (obj.IsOpen() ? "" : "not ") << "open, [" << obj.GetSection() << "]";
}


#endif	// end ifndef CFG_PROFILE_HXX



/*                                     ////
                                      |. .|
                                     <| ^ |>
                                     (  -  )
                               ooo   -------   ooo
********************************************************************************/
