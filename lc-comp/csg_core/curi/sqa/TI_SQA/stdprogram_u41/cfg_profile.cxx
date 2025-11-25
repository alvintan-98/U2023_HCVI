
 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : cfg_profile.cxx                
        VERSION NO.     : 1.9
        FILE CREATED    : 11/29/12 14:31:28
        PREVIOUS DELTA  : 10/06/11 11:06:54
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.cfg_profile.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  cfg_profile.cxx                  ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     04/27/00    First SCCS release of Fusion stdprog ***/
/***  dvo   1.2     04/27/00    Unique name for SCCS string var      ***/
/***        1.3     10/07/00    Last major change from LTX           ***/
/***  dvo   1.4     02/19/04    Pulled cfg_profile code from dir     ***/
/***                            /test1/holman/c/lib/1.54 to get a    ***/
/***                            self-consistent, compilable copy     ***/
/***  dvo   1.5     03/30/04    Fixes for R6 compiler                ***/
/***  dvo   1.6     03/30/04    More R6 compiler fixes               ***/
/***  dvo   1.7     07/25/04    Fix non-debug Verbose setting        ***/
/***  dvo   1.8     05/30/06    Update for Linux                     ***/
/***  phb   1.9     10/05/11    Fix -Wall warnings                   ***/
/***                                                                 ***/
/***********************************************************************/


/*****************************************************************************

  Copyright (C) LTX Corp. 1999-2001 ALL RIGHTS RESERVED

  Module : cfg_profile.cxx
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
    1999.07.26 Michael Holman - Original
    2001.04.19 Michael Holman
	    -Fixed bug in GetStr where TrimString was called before the
		 test to see if its argument was NULL (caused SIGSEGV).
		 This would happen with an entry like: 'myvalue ='.
	    -Added some assertions.
	    -Moved some post increment/decrements to pre to avoid temporaries.
	2001.08.09 - Michael Holman
		-Added logging stream and made debug logging switchable and present in
	  	 production code.
		-Made self-test code automatic and changed good exit value to 0.
		-Added ability to fetch multiple entries of same name.
		-Now can handle '#' character within quoted strings.
		-Added more and improved comments.
	2001.12.05 - Michael Holman
		-Fixed bug that caused it to miss entries in a section following the
		 return of a default value and instead get entries of the same name in
		 the next section .
		-Added IsEntryFound().
		-Added some module test code.
	2003.10.27 - Michael Holman
		- Moved self-test code to separate module: cfg_profile.sqa.cxx
*****************************************************************************/


#include "cfg_profile.hxx"

const char STR_OPEN_FAIL[]	= "Failed to open file: ";
const char STR_OPEN_FILE[]	= "Opened file: ";


/*****************************************************************************
* *** constructors/destructors ***
*****************************************************************************/
CfgProfile::CfgProfile(const char* file_name)
{
	out(CERR);
#	ifdef DEBUG
	Verbose(TRUE);
        else
	Verbose(FALSE);
#	endif
	Error = FALSE;
	FileOpen = FALSE;
	SectionFound = FALSE;
	EntryFound = FALSE;
	Section = 0;
	SubSecSep = DFLT_SUBSECTION_SEPARATOR;
	RecordBuf = new char[RECORD_BUF_SIZE];
	WrapFlag = FALSE;
	if (file_name) { Open(file_name); }
}


CfgProfile::~CfgProfile()
{
	if (Section) { delete[] Section; }
	delete[] RecordBuf;
}



/*****************************************************************************
* *** GetStr ***
*
* DESCRIPTION:
*	The Entry field is compared with those in the current section until a
*	a match is found. Then the field data string is returned. If the entry is
*	not found or an error occurs the default value is returned.
*	Check for errors using IsError().
*	If the Section == 0, data for first matching Entry is returned.
*	The returned pointer is only valid until the next call since it points
*	into the line buffer that is reused for each GetStr call.
* RETURNS:
*	The specified profile string or the default.
*****************************************************************************/
const char*	CfgProfile::_GetStr(const char* entry, const char* default_val)
{
	char* pszCurrentEntry;
	char* pszValue;

	ASSERT(entry != NULL);

	if (!IsError() && IsOpen())
	{	// Seek the specified section and/or return to last place where entry found.
		// If section specified but not found then return the default.
		if (GotoSection())
		{	// get entry name; compare names; seek data following '='
			while (NextEntry())
			{	pszCurrentEntry = strtok(pszCurrentRecord, "=");
				if (pszCurrentEntry != 0)
				{	TrimString(&pszCurrentEntry);
					if (strcasecmp(entry, pszCurrentEntry) == 0)
					{	EntryFound = TRUE; // found it, whether or not it has a data value
						pszValue = strtok(0, "\n");	// get data value terminated by newline
						if (pszValue && *pszValue != '\0')
						{	TrimString(&pszValue);
							return pszValue;
						}
						return default_val;
					}
				}
			} // while NextRecord
		} // if GotoSection
	} // if !IsError()
	EntryFound = FALSE; // flag must be affected after GotoSection() which uses it
	return default_val;
}



/*****************************************************************************
* *** GetStr ***
*
* DESCRIPTION:
*	Same as GetStr above but copies into external buffer.
*****************************************************************************/
const char* CfgProfile::GetStr(char* buf, size_t bufsize, const char* entry, const char* default_val)
{
	ASSERT(buf != NULL);
	ASSERT(bufsize > 0);
	const char	*strfr = GetStr(entry, default_val);
	char 		*strto = buf;
	if (bufsize > 0)
	{	size_t n;
		for (n = 0; *strfr != '\0' && n < bufsize; ++n)
		{	*strto++ = *strfr++; // no overlapping buffers
		}
		*strto = '\0'; // unlike strncpy always NUL terminate
	}
	return buf;
}



/*****************************************************************************
* *** GetBool ***
*
* DESCRIPTION:
*	Returns TRUE/FALSE based on value being 0|1[true|false] any case.
*****************************************************************************/
bool CfgProfile::GetBool(const char* entry, bool default_val)
{	const char *s = GetStr(entry, 0);
	if (!s) { return default_val; }
	if (strcasecmp(s, "true")  == 0) { return TRUE; }
	if (strcasecmp(s, "false") == 0) { return FALSE; }
	return atoi(s) ? TRUE : FALSE;
}



/*****************************************************************************
* *** SetSection ***
*
*  DESCRIPTION:
*	Sets the section to search in. Specifying 0 means search all.
*	Allows setting subsections which are separated by the character set by
*	SetSubSectionSeparator. Returns FALSE if section specified but not found.
*****************************************************************************/
bool CfgProfile::SetSection(const char* sec, const char* subsec1, const char* subsec2)
{
	// ugly implementation for now
	if (Section) { delete[] Section; Section = 0; }
	if (sec)
	{	// calc buf size, accounting for NUL and separator chars
		size_t size = strlen(sec)+1 + (subsec1 ? strlen(subsec1)+1 : 0) + (subsec2 ? strlen(subsec2)+1 : 0);
		Section = new char[size];
		strcpy(Section, sec);	// strcpy is ok since we have calc'd the buffer size
		if (subsec1)
		{	char subsepstr[sizeof(char)+1];
			subsepstr[0] = SubSecSep;
			subsepstr[1] = '\0';
			strcat(Section, subsepstr); strcat(Section, subsec1);
			if (subsec2) { strcat(Section, subsepstr); strcat(Section, subsec2); }
		}
	}
#ifndef LINUX
#pragma disable_warn
#endif
	if (IsVerbose()) { log() << PROFILE_SEC_HDR_OPEN << (Section ? Section : "<NULL>") << PROFILE_SEC_HDR_CLOSE << endl; }
#ifndef LINUX
#pragma enable_warn 
#endif
	return FindSection();
}

// these use sprintf in leu of itoa
bool CfgProfile::SetSection(const char* sec, const char* subsec1, int subsec2)
{	char	buf2[INT_STRBUF_SIZE];
	if (subsec2) { sprintf(buf2, "%d", subsec2); }
	return SetSection(sec, subsec1, (subsec2 != -1 ? buf2 : NULL));
}

bool CfgProfile::SetSection(const char* sec, int subsec1, int subsec2)
{	char	buf1[INT_STRBUF_SIZE];
	char	buf2[INT_STRBUF_SIZE];
	sprintf(buf1, "%d", subsec1);
	if (subsec2) { sprintf(buf2, "%d", subsec2); }
	return SetSection(sec, (subsec1 != -1 ? buf1 : NULL), (subsec2 != -1 ? buf2 : NULL) );
}



/*****************************************************************************
* *** GotoSection ***
*
*  DESCRIPTION:
*	Goes to the section specified by SetSection.
*****************************************************************************/
bool CfgProfile::GotoSection()
{
	// clear file status if EOF
	if (cfgin.eof()) { cfgin.clear(ios::eofbit & ios::failbit); }

	WrapFlag = FALSE;
	if (IsSectionFound())
	{
		if (IsEntryFound())
		{	// save current (starting) location in section
			StartingPosn = cfgin.tellg();
		}
		else
		{	// restore previous starting position
			cfgin.seekg(StartingPosn);
		}
		return TRUE;
	}
	return FindSection();
}



/*****************************************************************************
* *** FindSection ***
*
*  DESCRIPTION:
*	Finds the section specified by SetSection. If no section is specified
*	it will return TRUE and the file position will be the top of the file.
*	Returns FALSE only if the section IS specified but not found.
*****************************************************************************/
bool CfgProfile::FindSection()
{
	SectionFound = FALSE;
	EntryFound = FALSE;
	SectionPosn = 0; // top of file
	StartingPosn = 0;
	if (!IsOpen()) { return FALSE; }

	// clear file status if EOF
	if (cfgin.eof()) { cfgin.clear(ios::eofbit & ios::failbit); }
	cfgin.seekg(0); // start at the top of the file

	if (IsSectionSet())
	{
		for (;;)
		{
			if (!NextRecord()) { return FALSE; }	// EOF (not found)
			// see if 1st char is the section-header-open char (1st framing char)
			if (*pszCurrentRecord != PROFILE_SEC_HDR_OPEN) { continue; }
			// parse out the section name between the framing chars
			char * pch = strchr(++pszCurrentRecord, PROFILE_SEC_HDR_CLOSE);
			if (!pch) { Error = TRUE; return FALSE; }	// bad section header format
			*pch = '\0';	// trim off the trailing framing char
			TrimString(&pszCurrentRecord);
			if (strcasecmp(pszCurrentRecord, Section) == 0)
			{	// found the section
				SectionPosn = cfgin.tellg();
				break;
			}
		}
	}
	StartingPosn = SectionPosn;

	SectionFound = TRUE;
	return TRUE;
}



/*****************************************************************************
* *** NextEntry ***
*
*  DESCRIPTION:
*	Gets the next entry line (entry=value). Returns TRUE if it finds an
*	entry or FALSE otherwise. If the Section is specified it returns FALSE
*	when the next Section is encountered or it has already wrapped around.
*****************************************************************************/
bool CfgProfile::NextEntry()
{
	while (NextRecord() || WrapSection())
	{
		if (cfgin.tellg() > StartingPosn && WrapFlag)
		{	return FALSE; // has wrapped all the way around
		}
		if (!IsSectionHdr())
		{	return TRUE; // its an entry 
		}
		if (IsSectionSet() && !WrapSection())
		{	return FALSE; // reached the next section
		}
	}
	return FALSE;
}



/*****************************************************************************
* *** NextRecord ***
*
*  DESCRIPTION:
*	Gets the next record (header or entry), skipping blank/comment lines.
*****************************************************************************/
bool CfgProfile::NextRecord()
{
	while (cfgin.getline(RecordBuf, RECORD_BUF_SIZE))
	{
		ASSERT(strlen(RecordBuf) < RECORD_BUF_SIZE-1);
		pszCurrentRecord = RecordBuf;
		// skip leading white-space
		while (isspace(*pszCurrentRecord)) { ++pszCurrentRecord; }
		// ignore blank or comment lines
		if (*pszCurrentRecord == '\n' || *pszCurrentRecord == '\0' || *pszCurrentRecord == '#') { continue; }
		return TRUE;
	}
	return FALSE;
}



/*****************************************************************************
* *** WrapSection ***
*
*  DESCRIPTION:
*	Wraps around to top of current section if it hasn't already been done.
*****************************************************************************/
bool CfgProfile::WrapSection()
{
	if (WrapFlag) { return FALSE; }
	// clear file status if EOF
	if (cfgin.eof()) { cfgin.clear(ios::eofbit & ios::failbit); }
	cfgin.seekg(SectionPosn);
	WrapFlag = TRUE;
	return TRUE;
}



/*****************************************************************************
* *** TrimString ***
*
*  DESCRIPTION:
*	Strips leading and trailing white space from the string. Also trims off
*	surrounding quotes and trailing comments.
*****************************************************************************/
void CfgProfile::TrimString(char** pstr)
{
	if (!pstr) { return; }
	char *p, *str = *pstr;
	ASSERT(str != NULL);
	// skip leading white space
	while (isspace(*str)) { ++str; }

	// trim quotes and comments
	char quote = (*str == '"' || *str == '\'') ? *str++ : '\0';
	for (p = str; *p != '\0'; ++p)
	{
		if (quote != '\0')
		{	if (*p == quote)  { break; }
		}
		else if (*p == '#') { break; }
	}
	*p = '\0';

	// trim trailing white space
	if (quote == '\0')
	{	p = str + strlen(str);
		while (p > str && isspace(*(p-1))) { --p; }
		*p = '\0';
	}

	// modify the pointer
	*pstr = str;
}



/*****************************************************************************
* *** Open ***
*
*  DESCRIPTION:
*	Opens the specified file for reading.
*****************************************************************************/
bool CfgProfile::Open(const char* file_name)
{
	ASSERT(!IsOpen());

	cfgin.open(file_name);
	if (!cfgin.rdbuf()->is_open())
	{	Error = TRUE;
		if (IsVerbose()) { log() << STR_OPEN_FAIL << file_name << endl; }
		return FALSE;
	}
	FileOpen = TRUE;
	ClrError();
	if (IsVerbose()) { log() << STR_OPEN_FILE << file_name << endl; }
	return TRUE;
}



/*****************************************************************************
* *** dump ***
*
*  DESCRIPTION:
*	Debug dump of internal data.
*****************************************************************************/
void CfgProfile::dump(ostream& ost, int indent)
{
	DUMP_BEGIN(ost, indent, "CfgProfile");
	DUMP_BOOL(Error);
	DUMP_BOOL(FileOpen);
	DUMP_BOOL(SectionFound);
	DUMP_BOOL(EntryFound);
	DUMP(SubSecSep);
	DUMP(Section);
	DUMP(RecordBuf);
	DUMP(pszCurrentRecord);
	DUMP(SectionPosn);
	DUMP(StartingPosn);
	DUMP_BOOL(VerboseFlag);
	DUMP_BOOL(WrapFlag);
	DUMP_END();
}


