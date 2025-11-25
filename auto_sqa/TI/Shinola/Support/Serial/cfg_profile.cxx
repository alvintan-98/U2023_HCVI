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


#include "cfg_profile.hxx"
#ifndef MODULE_TEST
	EV_SCCS_STRINGS( SCCS_cfg_profile_CXX, "%Z% %G% %I% %M% LTX") 
#endif



/*****************************************************************************
* *** constructors/destructors ***
*****************************************************************************/
CfgProfile::CfgProfile(const char* file_name)
{
	Error = FALSE;
	FileOpen = FALSE;
	SectionFound = FALSE;
	Section = 0;
	SubSecSep = '\0';
	RecordBuf = new char[RECORD_BUF_SIZE];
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
#ifdef DEBUG
const char*	CfgProfile::_GetStr(const char* entry, const char* default_val)
#else
const char*	CfgProfile::GetStr(const char* entry, const char* default_val)
#endif
{
	char* pszCurrentEntry;
	char* pszValue;

	ASSERT(entry != 0);

	if (IsError() || !IsOpen()) { return default_val; }
	ASSERT(cfgin.rdbuf()->is_open());

	// Seek the specified section; if none then start at beginning of the file.
	// If section specified but not found then return the default.
	if (!GotoSection()) { return default_val; }

	// get entry name; compare names; seek data following '='
	while (NextEntry())
	{
		pszCurrentEntry = strtok(pszCurrentRecord, "=");
		if (pszCurrentEntry != 0)
		{
			TrimString(&pszCurrentEntry);
			if (strcasecmp(entry, pszCurrentEntry) == 0)
			{
				pszValue = strtok(0, "#\n");	// terminated by return or comment
				TrimString(&pszValue);
				if (pszValue == 0 || *pszValue == '\0')
				{	return default_val;
				}
				return pszValue;
			}
		}
	} // end while NextRecord
	return default_val;
}



/*****************************************************************************
* *** GetStr ***
*
* DESCRIPTION:
*	Same as GetStr above but copies into external buffer.
*****************************************************************************/
const char* CfgProfile::GetStr(char* buf, size_t bufsize, const char* entry, const char* default_val)
{	const char	*strfr = GetStr(entry, default_val);
	char 		*strto = buf;
	if (bufsize > 0)
	{	size_t n;
		for (n = 0; *strfr != '\0' && n < bufsize; n++)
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
boolean CfgProfile::GetBool(const char* entry, boolean default_val)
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
boolean CfgProfile::SetSection(const char* sec, const char* subsec1, const char* subsec2)
{
	// ugly implementation for now
	if (Section) { delete[] Section; Section = 0; }
	if (sec)
	{	// calc buf size, accounting for NUL and separator chars
		size_t size = strlen(sec)+1 + (subsec1 ? strlen(subsec1)+1 : 0) + (subsec2 ? strlen(subsec2)+1 : 0);
		Section = new char[size];
		strcpy(Section, sec);	// strcpy is ok since we have calc'd the buffer size
		if (subsec1)
		{	char	subsepstr[2];
			subsepstr[0] = SubSecSep;
			subsepstr[1] = '\0';
			strcat(Section, subsepstr); strcat(Section, subsec1);
			if (subsec2) { strcat(Section, subsepstr); strcat(Section, subsec2); }
		}
	}
#	ifdef DEBUG
	CERR << "CfgProfile: SetSection(" << (Section ? Section : "<NULL>") << ")\n";
#	endif
	return FindSection();
}

// these use sprintf in leu of itoa
boolean CfgProfile::SetSection(const char* sec, const char* subsec1, int subsec2)
{	char	buf2[INT_STRBUF_SIZE];
	if (subsec2) { sprintf(buf2, "%d", subsec2); }
	return SetSection(sec, subsec1, (subsec2 != -1 ? buf2 : NULL));
}
boolean CfgProfile::SetSection(const char* sec, int subsec1, int subsec2)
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
inline boolean CfgProfile::GotoSection()
{
	// clear file status if EOF
	if (cfgin.eof()) { cfgin.clear(ios::eofbit & ios::failbit); }

	if (IsSectionFound())
	{	// reset pointer to section
		cfgin.seekg(SectionPosn);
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
boolean CfgProfile::FindSection()
{
	if (!IsOpen()) { return FALSE; }
	SectionFound = FALSE;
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
	else { SectionPosn = 0;	} // top of file

	SectionFound = TRUE;
	return TRUE;
}



/*****************************************************************************
* *** NextEntry ***
*
*  DESCRIPTION:
*	Gets the next entry line (entry=value). Returns TRUE if it finds an
*	entry or FALSE otherwise. If the Section is specified it returns FALSE
*	when then next Section is encountered.
*****************************************************************************/
inline boolean CfgProfile::NextEntry()
{
	while (NextRecord())
	{	if (*pszCurrentRecord == PROFILE_SEC_HDR_OPEN)
		{	if (IsSectionSet()) { return FALSE; }
			continue;
		}
		return TRUE;
	}
	return FALSE;
}



/*****************************************************************************
* *** NextRecord ***
*
*  DESCRIPTION:
*	Gets the next record (header or entry), skipping blank/comment lines.
*****************************************************************************/
boolean CfgProfile::NextRecord()
{
	while (cfgin.getline(RecordBuf, RECORD_BUF_SIZE))
	{
		ASSERT(strlen(RecordBuf) < RECORD_BUF_SIZE-1);
		pszCurrentRecord = RecordBuf;
		// skip leading white-space
		while (isspace(*pszCurrentRecord)) { pszCurrentRecord++; }
		// ignore blank or comment lines
		if (*pszCurrentRecord == '\n' || *pszCurrentRecord == '\0' || *pszCurrentRecord == '#') { continue; }
		return TRUE;
	}
	return FALSE;
}



/*****************************************************************************
* *** TrimString ***
*
*  DESCRIPTION:
*	Strips leading and trailing white space from the string. Also trims off
*	surrounding quotes.
*****************************************************************************/
void CfgProfile::TrimString(char** pstr)
{
	if (!pstr) { return; }
	char * str = *pstr;
	while (isspace(*str)) { str++; }
	char *pend = str + strlen(str);
	// trim trailing white
	while (pend > str && isspace(*(pend-1))) { pend--; }
	*pend = '\0';
	// trim quotes
	if (pend > str && *str == *(pend-1) && (*str == '"' || *str == '\'') )
	{	str++; *(pend-1) = '\0';
	}
	*pstr = str;
}



/*****************************************************************************
* *** Open ***
*
*  DESCRIPTION:
*
*****************************************************************************/
boolean	CfgProfile::Open(const char* file_name)
{
	ASSERT(!IsOpen());

	cfgin.open(file_name);
	if (!cfgin.rdbuf()->is_open())
	{	Error = TRUE;
#		ifdef DEBUG
		CERR << "CfgProfile: Failed to open file: " << file_name << endl;
#		endif
		return FALSE;
	}
	FileOpen = TRUE;
#	ifdef DEBUG
	CERR << "CfgProfile: Opened file: " << file_name << endl;
#	endif
	return TRUE;
}




#ifdef MODULE_TEST

int main(int argc, char** argv)
{
	const char* pname;
	if (argc > 1) { pname = argv[1]; }
	else { pname = "cfg_profile.tst"; }
	char	buf[128];
	
	CfgProfile 	cfg(pname);

	cfg.SetSection("Missing");
	cout << "Searching section: \"" << cfg.GetSection() << "\"\n";
	cout << "Got string '" << cfg.GetStr("EntrySecMissingA","Default") << "'\n";
	cout << endl;
	cfg.SetSection("Sec", "tion", "1");
	cout << "Searching section: \"" << cfg.GetSection() << "\"\n";
	cout << "Got string '" << cfg.GetStr(buf,sizeof(buf),"Entry1","Default_11") << "'\n";
	cout << "Got string '" << cfg.GetStr(  "Entry2","Default_12") << "'\n";
	cout << "Got string '" << cfg.GetStr(  "Entry3","Default_13") << "'\n";
	cout << "Got char   '" << cfg.GetChar( "Char", ' ') << "'\n";
	cout << "Got int    :" << cfg.GetInt(  "Int",  0) << endl;
	cout << "Got uint   :" << cfg.GetUint( "Uint", 0) << endl;
	cout << "Got long   :" << cfg.GetLong( "Long", 0) << endl;
	cout << "Got ulong  :" << cfg.GetUlong("Ulong",0) << endl;
	cout << "Got bool   :" << (cfg.GetBool("Bool", FALSE) ? "TRUE" : "FALSE") << endl;
	cout << "Got float  :" << cfg.GetFloat("Float",0.0) << endl;
	cout << "Entry1 string should be unchanged '" << buf << "'\n";
	cout << endl;
	cfg.SetSubSectionSeparator(':');
	cfg.SetSection("Section2", 1);
	cout << "Searching section: \"" << cfg.GetSection() << "\"\n";
	cout << "Got string '" << cfg.GetStr("EntryA","Default_2A") << "'\n";
	cout << "Got string '" << cfg.GetStr("EntryB","Default_2B") << "'\n";
	cout << "Got string '" << cfg.GetStr("EntryC","Default_2C") << "'\n";
	cout << endl;
	cfg.SetSection("Section3");
	cout << "Searching section: \"" << cfg.GetSection() << "\"\n";
	cout << "Got string '" << cfg.GetStr("Entry1","Default_31") << "'\n";
	cout << "Got string '" << cfg.GetStr("Entry2","Default_32") << "'\n";
	cout << "Got string '" << cfg.GetStr("Entry3","Default_33") << "'\n";
	cout << endl;
	cfg.SetSection(0);
	cout << "Searching all sections for first EntryB\n";
	cout << "Got string '" << cfg.GetStr("EntryB","not found") << "'\n";
	return 1;
}
#endif

