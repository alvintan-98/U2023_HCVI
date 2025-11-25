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
		-Moved self-test code to separate module: cfg_profile.tst.cxx
	2004.03.15 - Michael Holman
		-Add explicit init of Verbose(false) for non-debug.
	2004.12.16 - Michael Holman
		-Convert to new C++ standard headers.
		-Made dump functions const.
		-Move most header includes from hxx to cxx.
	2005.12.01 - Michael Holman
		-Move some inlines here from hxx.
	2006.09.19 - Michael Holman
		-Use snprintf instead of sprintf; eliminate strtok.
		-Add process_value template to improve logging.
	2008.10.07 - Michael Holman
		-Add search paths.
		-Add Section wrapping control.
*****************************************************************************/


#include <cstdio>		// for snprintf etc.
#include <cstring>
#include <strings.h>	// strcasecmp
#include <cctype>
#include <wordexp.h>
#include <limits.h>      // PATH_MAX
#include "cfg_profile.hxx"
#include "debug_goodies.hxx"
#include <boost/algorithm/string.hpp>

using namespace std;


const char STR_OPEN_FAIL[]	= "Failed to open file: ";
const char STR_OPEN_FILE[]	= "Opened file: ";
const char STR_BAD_PATH[]	= "Invalid path opening file: ";

/*****************************************************************************
* *** constructors/destructors ***
*****************************************************************************/
CfgProfile::CfgProfile(const char* file_name, const char* search_path)
{
	out(CERR);
	Verbose(false);
	Error = false;
	FileOpen = false;
	SectionFound = false;
	EntryFound = false;
	Section = 0;
	SubSecSep = DFLT_SUBSECTION_SEPARATOR;
	RecordBuf = new char[RECORD_BUF_SIZE];
	WrapFlag = false;
	WrapEnableFlag = true;
	if (file_name) { Open(file_name, search_path); }
}


CfgProfile::~CfgProfile()
{
	if (Section) { delete[] Section; }
	delete[] RecordBuf;
}



/*****************************************************************************
* *** private _GetStr ***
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
	ASSERT(entry != NULL);

	if (!IsError() && IsOpen())
	{	// Seek the specified section and/or return to last place where entry found.
		// If section specified but not found then return the default.
		if (PrepareStartingPosn())
		{	// get entry name; compare names; seek data following '='
			while (NextEntry())
			{	char* name_end = strchr(pszCurrentRecord, '=');
				if (name_end != 0)
				{
					*name_end = '\0'; // split string (overwrite '=' with NUL)
					char* current_name = pszCurrentRecord;
					TrimString(&current_name);
					if (strcasecmp(entry, current_name) == 0)
					{	EntryFound = true; // found it, whether or not it has a data value
						char* pszValue = ++name_end;	// get data value terminated by newline
						if (pszValue && *pszValue != '\0')
						{	TrimString(&pszValue);
							return pszValue;
						}
						return default_val;
					}
				}
			} // while NextEntry
		} // if PrepareStartingPosn
	} // if !IsError()
	EntryFound = false; // flag must be affected after PrepareStartingPosn() which uses it
	return default_val;
}



/*****************************************************************************
* *** template process_value ***
*
* DESCRIPTION:
*	Perform logging if enabled.
*****************************************************************************/
template<typename val_type> val_type CfgProfile::process_value(const char* entry, const char* s, val_type val)
{
	if (IsVerbose()) { log() << entry << (s ? " = " : " = [") << val << (s ? "\n" : "]\n"); }
	return val;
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
const char* CfgProfile::GetStr(const char* entry, const char* default_val)
{
	const char* s = _GetStr(entry, 0);
	if (s)
	{	if (IsVerbose()) { log() << entry << " = " << s << "\n"; }
		return s;
	}
	else
	{	if (IsVerbose()) { log() << entry << " = [" << (default_val ? default_val : "<null>") << "]\n"; }
		return default_val;
	}
}


/*****************************************************************************
* *** GetBool ***
*
* DESCRIPTION:
*	Returns true/false based on value being 0|1[true|false] any case.
*****************************************************************************/
bool CfgProfile::GetBool(const char* entry, bool default_val)
{
	const char* s = _GetStr(entry, 0);
	bool val = default_val;
	if (s)
	{
		if      (strcasecmp(s, "true")  == 0) { val = true; }
		else if (strcasecmp(s, "false") == 0) { val = false; }
		else                                  { val = atoi(s) ? true : false; }
	}
	return process_value(entry, s, val);
}


/*****************************************************************************
* *** SetSection ***
*
*  DESCRIPTION:
*	Sets the section to search in. Specifying 0 means search all.
*	Allows setting subsections which are separated by the character set by
*	SetSubSectionSeparator. Returns false if section specified but not found.
*	Re-enables section wrapping.
*****************************************************************************/
bool CfgProfile::SetSection(const char* sec, const char* subsec1, const char* subsec2)
{
	WrapEnableFlag = true;
	// ugly implementation I know but the intent was to keep the class primitive so it does
	// not require many libraries since it is used in some simple (and now old) programs and
	// in modules to which it was (at the time) difficult to add libraries.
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
	if (IsVerbose()) { log() << PROFILE_SEC_HDR_OPEN << (Section ? Section : "<NULL>") << PROFILE_SEC_HDR_CLOSE << endl; }
	return FindSection();
}


/*****************************************************************************
* *** ResetSection ***
*
*  DESCRIPTION:
*	Resets search position to top of current section if it is set; returns
*	false if a section is not set. Use when finding multiple entries of the
*	same name after already searching for other entries.
*****************************************************************************/
bool CfgProfile::ResetSection(bool wrap_enable)
{
	WrapEnableFlag = wrap_enable;
	if (!IsSectionFound()) { return false; }
	cfgin.seekg(SectionPosn);
	return true;
}



/*****************************************************************************
* *** PrepareStartingPosn ***
*
*  DESCRIPTION:
*	Goes to the section specified by SetSection or if already there, picks up
*	where it left off (at the beginning of the section or the location after
*	the last successful Get operation.
*****************************************************************************/
bool CfgProfile::PrepareStartingPosn()
{
	// clear file status if EOF
	if (cfgin.eof()) { cfgin.clear(ios::eofbit & ios::failbit); }

	WrapFlag = false;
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
		return true;
	}
	return FindSection();
}



/*****************************************************************************
* *** FindSection ***
*
*  DESCRIPTION:
*	Finds the section specified by SetSection. If no section is specified
*	it will return true and the file position will be the top of the file.
*	Returns false only if the section IS specified but not found.
*****************************************************************************/
bool CfgProfile::FindSection()
{
	SectionFound = false;
	EntryFound = false;
	SectionPosn = 0; // top of file
	StartingPosn = 0;
	if (!IsOpen()) { return false; }

	// clear file status if EOF
	if (cfgin.eof()) { cfgin.clear(ios::eofbit & ios::failbit); }
	cfgin.seekg(0); // start at the top of the file

	if (IsSectionSet())
	{
		for (;;)
		{
			if (!NextRecord()) { return false; }	// EOF (not found)
			// see if 1st char is the section-header-open char (1st framing char)
			if (*pszCurrentRecord != PROFILE_SEC_HDR_OPEN) { continue; }
			// parse out the section name between the framing chars
			char * pch = strchr(++pszCurrentRecord, PROFILE_SEC_HDR_CLOSE);
			if (!pch) { Error = true; return false; }	// bad section header format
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

	SectionFound = true;
	return true;
}



/*****************************************************************************
* *** NextEntry ***
*
*  DESCRIPTION:
*	Gets the next entry line (entry=value). Returns true if it finds an
*	entry or false otherwise. If the Section is specified it returns false
*	when the next Section is encountered and it has already wrapped around.
*****************************************************************************/
bool CfgProfile::NextEntry()
{
	while (NextRecord() || WrapSection())
	{
		if (cfgin.tellg() > StartingPosn && WrapFlag)
		{	return false; // has wrapped all the way around
		}
		if (!IsSectionHdr())
		{	return true; // its an entry
		}
		if (IsSectionSet() && !WrapSection())
		{	return false; // reached the next section
		}
	}
	return false;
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
		return true;
	}
	return false;
}



/*****************************************************************************
* *** WrapSection ***
*
*  DESCRIPTION:
*	Wraps around to top of current section if it hasn't already been done.
*****************************************************************************/
bool CfgProfile::WrapSection()
{
	if (WrapFlag || !WrapEnableFlag) { return false; }
	// clear file status if EOF
	if (cfgin.eof()) { cfgin.clear(ios::eofbit & ios::failbit); }
	cfgin.seekg(SectionPosn);
	WrapFlag = true;
	return true;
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
*	Opens the specified file for reading. Accepts a colon-separated search path
*	to search for the file_name in order given. If the search path is NULL or
*	empty it loads the file_name as given. If a path is specified in addition
*	to the file name in file_name then it is prepended with any search paths
*	given in search_path.
*****************************************************************************/
bool CfgProfile::Open(const char* file_name, const char* search_path)
{
	if (IsOpen()) { cfgin.close(); }

	if (!file_name)
	{	Error = true;
		if (IsVerbose()) { log() << STR_OPEN_FAIL << "<NULL>" << endl; }
		return false;
	}

	//int OpenWhich = 0;
	const char* path = search_path;
	const char* open_path = 0;
	for (int path_num = 0;;)
	{
		char file_path[PATH_MAX];
		if (search_path && *search_path != '\0')
		{
			if (*path == '\0') { break; }
			int len = strcspn(path, ":");
			const char* slash = (len > 0 && path[len-1] != '/' && *file_name != '/') ? "/" : "";
			int n = snprintf(file_path, PATH_MAX, "%.*s%s%s", len, path, slash, file_name);
			if (n < 0 || n == PATH_MAX)
			{	Error = true;
				if (IsVerbose()) { log() << STR_BAD_PATH << file_name << endl; }
				return false;
			}
			++path_num;
			open_path = file_path;
			// setup for next path in list
			path += len;
			if (*path == ':') { ++path; }
		}
		else
		{	if (!open_path) { open_path = file_name; }
			else { break; } // already tried and failed
		}

		// expand environment variables etc.
		wordexp_t path_exp;
		bzero(&path_exp, sizeof(path_exp));

		int status = wordexp(open_path, &path_exp, WRDE_NOCMD);
		if (status == 0 && path_exp.we_wordc == 1)
		{	open_path = path_exp.we_wordv[0];
		}
		cfgin.open(open_path);
		if (cfgin.rdbuf()->is_open())
		{
			//OpenWhich = path_num;
			FileOpen = true;
			ClrError();
			if (IsVerbose()) { log() << STR_OPEN_FILE << open_path << endl; }
			if (status == 0 || status == WRDE_NOSPACE)
			{	// If the error was WRDE_NOSPACE, part of the result may have been allocated
				wordfree(&path_exp);
			}
			break;
		}
		if (status == 0 || status == WRDE_NOSPACE)
		{	// If the error was WRDE_NOSPACE, part of the result may have been allocated
			wordfree(&path_exp);
		}
		cfgin.clear();
	}
	if (!FileOpen)
	{	Error = true;
		if (IsVerbose()) { log() << STR_OPEN_FAIL << file_name << endl; }
		return false;
	}
	return true;
}



/*****************************************************************************
* *** dump ***
*
*  DESCRIPTION:
*	Debug dump of internal data.
*****************************************************************************/
void CfgProfile::dump(ostream& ost, int indent) const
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
	DUMP(SectionPosFN);
	DUMP_BOOL(VerboseFlag);
	DUMP_BOOL(WrapFlag);
	DUMP_BOOL(WrapEnableFlag);
	DUMP_END();
}

// tasatrya, SPR151526
// int type - 0 - string, 1 - int, 2 - bool, 3 - bool(force),  3 - bool(force), -1 - no type
bool CfgProfile::FindVariable(string& szSectionName, string& szSectionHeader, string& strVarName, string& strVar, int& type, int& iVarValue, bool& bVarValue, string& strVarVal, bool& bForce)
{
    strVar.clear();
    strVarName.clear();
    strVarVal.clear();
    type = CONFIG_VARIABLE_TYPE_NO_TYPE;
    iVarValue = -1;
    bVarValue = false;
    if (!IsError() && IsOpen())
    {
        while (cfgin.getline(RecordBuf, RECORD_BUF_SIZE))
        {	
            pszCurrentRecord = RecordBuf;
            if (pszCurrentRecord == NULL)
            {
                return false;
            }
            string strCurrentRecord(pszCurrentRecord);
            // Search for comment
            size_t comment_pos = strCurrentRecord.find('#');
            if (comment_pos != string::npos)
            {
                // The comment found
                strCurrentRecord = strCurrentRecord.substr(comment_pos);
                if (strCurrentRecord.empty())
                {
                    continue;
                }
            }
            // Check for the section
            size_t pos_sec_open = strCurrentRecord.find(PROFILE_SEC_HDR_OPEN);
            if (pos_sec_open != string::npos)
            {
                size_t pos_sec_close = strCurrentRecord.find(PROFILE_SEC_HDR_CLOSE, pos_sec_open + 1);
                if (pos_sec_close != string::npos)
                {
                    szSectionName = strCurrentRecord.substr(pos_sec_open + 1, pos_sec_close - pos_sec_open - 1);
                    szSectionName = trimString(szSectionName);
                }

				// Search the section header
                size_t pos_hdr_start = strCurrentRecord.find(VAR_NAME_SEPARATOR, pos_sec_close + 1);
                if (pos_hdr_start != string::npos)
                {
                    size_t pos_hdr_end = strCurrentRecord.find(VAR_NAME_SEPARATOR, pos_hdr_start + 1);
                    if (pos_hdr_start != string::npos)
                    {
                        szSectionHeader = strCurrentRecord.substr(pos_hdr_start + 1, pos_hdr_end - pos_hdr_start - 1);
                        szSectionHeader = trimString(szSectionHeader);
                    }
                }
                continue;
            }
            size_t left_part = strCurrentRecord.find('=');
            if (left_part == string::npos)
            {
                // thin line is incomplete (invalid), go to the next one
                continue;
            }
            string str_left_part = strCurrentRecord.substr(0, left_part - 1);
            string str_right_part;  // we expect the variable value in this string
            if (strCurrentRecord.size() > left_part + 1)
                str_right_part = strCurrentRecord.substr(left_part + 1);

            if (str_right_part.empty())
            {
                // the variable value was not specified so this is an invalid line, go to the next one
                continue;
            }

            size_t var_search_start_pos = 0;
            // Search for variable name
            size_t var_name_start_pos = str_left_part.find(VAR_NAME_SEPARATOR);
            if (var_name_start_pos != string::npos)
            {
                size_t var_name_end_pos = str_left_part.find(VAR_NAME_SEPARATOR, var_name_start_pos + 1);
                if (var_name_end_pos != string::npos)
                {
                    // found variable name
                    strVarName = str_left_part.substr(var_name_start_pos + 1, var_name_end_pos - var_name_start_pos - 1);
                    strVarName = trimString(strVarName);
                    var_search_start_pos = var_name_end_pos + 1;
                }
                else
                {
                    // invalid line, the closing quotation mark for variable name was not found
                    strVarName.clear();
                    continue;
                }
            }
            // here the substring of the str_left_part which starts from the position var_search_start_pos is the variable
            strVar = str_left_part.substr(var_search_start_pos);
            strVar = trimString(strVar);

            str_right_part = trimString(str_right_part);

            // remove quotation marks if they are and set variable type to string
            size_t size_str_right_part = str_right_part.size();
            if (str_right_part[0] == VAR_NAME_SEPARATOR)
            {
                if (str_right_part[size_str_right_part - 1] == VAR_NAME_SEPARATOR)
                {
                    if (size_str_right_part > 2)
                    {
                        str_right_part = str_right_part.substr(1, size_str_right_part - 2);
                        type = CONFIG_VARIABLE_TYPE_STRING;
                    }
                }
                else
                {
                    // invalid line, the closing quotation mark for variable value was not found
                    strVarName.clear();
                    strVar.clear();
                    continue;
                }
            }

            if (type == CONFIG_VARIABLE_TYPE_NO_TYPE && IsNumber(str_right_part))
            {
                // it is int type
                type = CONFIG_VARIABLE_TYPE_INT;
                iVarValue = atoi(str_right_part.c_str());
            }
            else
            {
                if (type == CONFIG_VARIABLE_TYPE_NO_TYPE && str_right_part.compare("true") == 0)
                {
                    // it is bool type and value is true 
					if (IsForce(strVar))
					{
						type = CONFIG_VARIABLE_TYPE_BOOL_FORCE;
						bForce = true;
					}
					else
					{
						type = CONFIG_VARIABLE_TYPE_BOOL;
						bVarValue = true;
					}
                }
                else if (type == CONFIG_VARIABLE_TYPE_NO_TYPE && str_right_part.compare("false") == 0)
                {
                    // it is bool type and value is false 
					if (IsForce(strVar))
					{
						type = CONFIG_VARIABLE_TYPE_BOOL_FORCE;
						bForce = false;
					}
					else
					{
						type = CONFIG_VARIABLE_TYPE_BOOL;
						bVarValue = false;
					}
                }
                else
                {
                    // it is string type
                    type = CONFIG_VARIABLE_TYPE_STRING;
                    strVarVal = str_right_part;
                }
            }
			// If section header does not specified write in szSectionHeader variable name.
			// This name should be displayed as a header of tab in flowTool and ...
            if (szSectionHeader.empty())
            {
                szSectionHeader = szSectionName;
            }
            if (strVarName.empty())
            {
                strVarName = strVar;
            }
            return true;
        }
    }
    return false;
}

string CfgProfile::trimString(const string& strLine)
{
	return boost::trim_copy(strLine);
}


bool CfgProfile::IsNumber(const string& str)
{
    int i = 0;
    while (str[i] != '\0')
    {
        if (!isdigit(str[i]))
        {
            if (i == 0 && (str[i] == '+' || str[i] == '-'))
            {
                ++i;
                continue;
            }
            return false;
        }
        ++i;
    }
    return true;
}

bool CfgProfile::IsForce(const string& str)
{
    return (str.find("force") != string::npos);
}


string CfgProfile::getConfigFilePath()
{
    string path = (getenv("LTXC_CONFIG_OVERRIDE") ? : "/opt/ltx/site/options.cfg");

    return path;
}

