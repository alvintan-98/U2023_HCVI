

 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : ReadEnums.cxx                
        VERSION NO.     : 1.7
        FILE CREATED    : 11/29/12 14:31:29
        PREVIOUS DELTA  : 09/19/11 15:34:31
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.ReadEnums.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  ReadEnums.cxx                    ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     10/10/00    First releae of ReadEnums            ***/
/***        1.2     10/15/00    Separate standard and user enum files***/
/***  dvo   1.3     01/23/01    Take out enVision dependencies       ***/
/***  dvo   1.4     07/02/02    Clean up error message for no file   ***/
/***  dvo   1.5     03/30/04    Change order of includes for R6      ***/
/***                            compiler                             ***/
/***  dvo   1.6     05/30/06    Update for Linux                     ***/
/***  phb   1.7     09/19/11    Fix -Wall compiler issues            ***/
/***                                                                 ***/
/***********************************************************************/

/*****************************************************************************************

  Module : ReadEnums.cxx
  Purpose: UserFunction file ReadEnums
	Adds enVision enumerations from text files with the following format (white space,
	including tabs and newlines, is ignored as are comments):
		enum Name { ValA, ValB, ValC = 5, ValD }
	NOTE: This userfunction does not pop the error tool all over the place. It just writes
	errors to stderr (dataviewer) and lets you know one time via error tool.
	Returns the number of enumerations added. The count will be negative if there was an error
	(i.e. at least one of the enumerations did not load). The function will not modify
	existing enums including those created by a previous call with the same file name argument.
  History:
	2000.06.29 - Michael Holman
		-Original
	2000.09.26 - SivaP.
		-Ported code from AddEnums UserMethod to ReadEnums: standalone container class for 
		 use with Menus.cxx - As requested by Dale Omhart. 
 *****************************************************************************************/

#include "EVXASupport.hxx"
#include "ReadEnums.hxx"


#define CERR    ReadEnums::Error(); cerr << "\n***** ERROR: module: " << __FILE__ << " line: " << __LINE__ << " *****\n"
#define CERRBAD ReadEnums::Fatal(); CERR << "IT'S A REAL BAD ERROR! CANNOT CONTINUE PROCESSING THIS FILE!\n"

#define ASSERT(exp)             _Assert_((exp), "(" #exp ")", __FILE__, __LINE__)
inline void _Assert_(boolean exp, const char* expstr, const char* file, int line)
{
if (!exp) CERR << "\nAssertion: \"" << expstr << "\" failed in " << file << " at " << line << endl;
}



#define DBGMSG cerr << "------DEBUG----- " 


const char *RELIEFMSG =
"\n\n          *******\n       *           *\n     *               *\n    *                 *\n"
"   *     **     **     *\n   *    * *     * *    *\n  *                     *\n  *          *          *\n"
"  *         ***         *\n  *                     *\n   *    *         *    *\n   *     *********     *\n"
"    *      *****      *\n     *               *\n       *           *\n          *******\n\n";

// static class variables
boolean	ReadEnums::_Error = FALSE;
boolean	ReadEnums::_Fatal = FALSE;
extern TesterObjectsStruct TesterObjects;
ReadEnums EnumeratedLists;



//////////////////////////////////////////////////////////////////////////////
// member functions for ReadEnums class .
// Tolerates a comma on last element or semi-colon after closing brace.
////////////////////////////////////////////////////////////////////////////////

void ReadEnums::Config(int numenums) 
{
	if (numenums <1) return;
	num_enums = 0;
	LineNum = 0;
	_Error = FALSE;
	_Fatal = FALSE;
	if (enums!=NULL) delete (enums);	
	enums = new EnumeratedVariable[numenums];
	if (FileName!=NULL) delete (FileName);
	FileName = new char[1024];
	return;
}

//evS_MemCacheData *evS_MemCacheSite::
//GetWorkingData (int dnum)
//{
//    if ((dnum >= 0) && (dnum < NumD)) {
//        Work = Data[dnum];
//        return &Work;
//    }
//    return NULL;
//}


int ReadEnums::GetNumberEnumVariables() 
{
	return  num_enums;
}
//In the following two functions we return a Working version of 
//The Real Enumerated lists.  Assign the requested enumerated
//Variable to a scratch pad area and pass a pointer back to the 
//calling function.  No memory leaks, No Accidental loss of data.

EnumeratedVariable* ReadEnums::GetEnumVariable(int element) 
{
	if ((element >= 0) && (element < num_enums))
	WorkingData = enums[element];
	return &WorkingData;
}

EnumeratedVariable* ReadEnums::GetEnumVariable(const char* fname) 
{	WorkingData = enums[0];  //Return Something Valid, Just In Case...
	for (int ii=0; ii< num_enums; ii++) 
	   if (strstr(enums[ii].name(), fname)) WorkingData = enums[ii];
	return &WorkingData;
}

void ReadEnums::SetFileName(const char* fname) 
{	LineNum = 0;
	strcpy (FileName, fname);
}
	
int ReadEnums::LoadEnumsFile(const char* fname) 
{
	//DBGMSG << "Entering ReadEnums::Execute\n";
	strcpy(FileName,fname);
	ClrError();
	LineBuffer  = new char[BUF_SIZE];
	ParseBuffer = new char[BUF_SIZE];
	ParseBufferEnd = ParseBuffer + BUF_SIZE - 1;	// for bounds checks on parse buffer
	//ASSERT(LineBuffer && ParseBuffer);
	*LineBuffer = '\0'; // init for get_next_token
	p = LineBuffer;

	ifstream input(FileName);
	if (!input)
	{	CERRBAD <<	"Could not open file \"" << FileName << "\"\n";
	}

	int					enums_added = 0;
	int					last_processed_line = 0;
	int					state = STATE_ENUM;
	const char*				errtxt = "???";
	int					negative = 1;
	char					value[20];
	LineNum = 0;
	while (!IsFatal())
	{
		

		char *token = get_next_token(input);
		//DBGMSG << "state=" << state << ", token=" << token << ".\n";

		if (token == "" || input.eof())
		{	if (state != STATE_ENUM)
			{	CERRBAD << "Unexpected end of file processing enum object \"" << 
				enums[num_enums].name() << "\" in file \"" << FileName << "\" at line " << 
				LineNum << endl;
			}
			input.close();
			break;
		}
		switch (state)
		{
			case STATE_ENUM:
				// start state - check for enum
				if (strcmp("enum", token) == 0) { state = STATE_NAME; }
				break;
			case STATE_NAME:
				// found enum - check for name else error
				if (isname(token))
				{ 	boolean already_used = FALSE;	
					for (int ii=0;ii<num_enums;ii++)
						if (strstr(enums[ii].name(),token))  already_used = TRUE;
					if (!already_used)	
					{	enums[num_enums].name(token);	
						state = STATE_OPENBRACE;
					}
					else
					{	state = STATE_SKIP; // enum already exists so skip it
					}
				}
				else { state = STATE_ERROR; errtxt = "Expecting enum name"; }
				break;
			case STATE_OPENBRACE:
				// found enum and name - check for '{' else error
				if ('{' == *token)	{ state = STATE_ELEM; }
				else			{ state = STATE_ERROR; errtxt = "Expecting '{'"; }
				break;
			case STATE_ELEM:
				// in enum list - check for next name or }
				if (isname(token))
				{	enums[num_enums].add(token);
					state = STATE_ELEMEND;
				}
				else if ('}' == *token)	{ state = STATE_NEXT; }
				else			{ state = STATE_ERROR; errtxt = "Expecting name or '}'"; }
				break;
			case STATE_ELEMEND:
				// in enum list, found name - check for comma, equals, or  '}'
				if      (',' == *token)	{ state = STATE_ELEM; }
				else if ('=' == *token)	{ state = STATE_VALUE; }
				else if ('}' == *token)	{ state = STATE_NEXT; }
				else			{ state = STATE_ERROR; errtxt = "Expecting comma, equals or '}'"; }
				break;
			case STATE_VALUE:
				// in enum list, found name and equals, see if we have value
				if  	('-' == *token) { negative = -1;
							  state = STATE_VALUE; }
				else if (ishexnumber(token))
							{ sprintf(value, "%d", (atoi(token) * (negative)));
							  enums[num_enums].value(value);
							  state = STATE_COMMABRACE;
							  negative = 1;					}
				else 			{ state = STATE_ERROR; errtxt = "Expecting numeric value"; }
				break;
			case STATE_COMMABRACE:
				// in enum list, found name = value - look for comma or '}'
				if      (',' == *token)	{ state = STATE_ELEM; }
				else if ('}' == *token)	{ state = STATE_NEXT; }
				else			{ state = STATE_ERROR; errtxt = "Expecting comma or '}'"; }
				break;
			case STATE_SKIP:
				// bail out of this enum and move on
				if      ('}' == *token)	{ state = STATE_ENUM; }
				break;
			default:
				CERRBAD << "State machine failure\n";
				break;
		}	// end switch
		if (STATE_NEXT == state)
		{	// found terminating '}' of enum list
			if (enums[num_enums].accept()) { num_enums++; }
			state = STATE_ENUM;
		}
		else if (STATE_ERROR == state)
		{	CERR <<	"Error processing enum object \"" << enums[num_enums].name() << "\" in file \"" 
			<< FileName << "\"\n" << "\t" << errtxt << ": found \"" << token << "\"\n"
			<< "\tLast line processed was " << last_processed_line 
			<< ", error detected on line " << LineNum << endl;
			state = STATE_ENUM;
		}
		last_processed_line = LineNum;
	} // end while token

	if (IsError())
	{
          CERR << "ERROR in ReadEnums\n";
	}

	delete[] LineBuffer;
	delete[] ParseBuffer;
	return IsError() ? -enums_added : enums_added;
}



////////////////////////////////////////////////////////////////////////////////
// Parses tokens from the text file. Handles comments.
////////////////////////////////////////////////////////////////////////////////
char* ReadEnums::get_next_token(ifstream& input)
{
	boolean block_comment = FALSE;
	char	*ptoken = ParseBuffer;
	//ASSERT(!input.eof());

	if (input.eof()) {
		input.close();
		*ptoken = EOF;
		return ptoken;
	}
		

	for (;;)
	{
		if (!p || '\0' == *p)
		{	if (!input.getline(LineBuffer, BUF_SIZE))
			{	if (!input.eof())
				{	CERRBAD << "Line too long (or other bad input) in file \"" 
					<< FileName << "\" at line " << LineNum+1 << endl;
				}
				return "";
			}
			LineNum++;
			p = LineBuffer;
		}

		if (block_comment)						// consume block comment
		{	p = strstr(p, "*/");
			if (!p) { continue; }				// end of block not found. p=0 forces a new line fetch
			p += 2;	// MAGIC!!				//end of block comment found, start after.
			block_comment = FALSE;
		}
		while (isspace(*p)) { p++; }			// eat whitespace
		if (*p == '\0') { continue; }	

		if (*p == '/')							// possible comment
		{	if (*(p+1) == '/') { p = 0; continue; }	// single line comment (p=0 forces a new line fetch)
			if (*(p+1) == '*')						// block comment
			{	block_comment = TRUE;
				continue;
			}
			*ptoken++ = *p;						// return the single char
		}
		else if (isalpha(*p) || *p == '_')		// indentifier
		{
			for (*ptoken++ = *p++; isalpha(*p) || *p == '_' || isdigit(*p); ptoken++, p++)
			{	if (ptoken < ParseBufferEnd) { *ptoken = *p; continue; }
				else
				{	CERRBAD << "Identifier name too long in file \"" << FileName 
					<< "\" in line " << LineNum << endl;
					return "";
				}
			}
		}
		else if (isdigit(*p) || *p == '.')		// numeric
		{
			for (*ptoken++ = *p++; isxdigit(*p) || *p == '.' || *p == 'x' || *p == 'X'; ptoken++, p++)
			{	if (ptoken < ParseBufferEnd) { *ptoken = *p; continue; }
				else
				{	CERRBAD << "Numeric value too long in file \"" << FileName 
					<< "\" in line " << LineNum << endl;
					return "";
				}
			}
		}
		else if (iscntrl(*p) || !isascii(*p))	// embedded control char
		{
			CERRBAD << "Embedded control char in file \"" << FileName << "\" in line " 
			<< LineNum << endl;
			return "";
		}
		else									// single character
		{	*ptoken++ = *p++;
		}
		*ptoken = '\0';
		return ParseBuffer;
	}
}



////////////////////////////////////////////////////////////////////////////////
// Returns TRUE if the string is an identifier (i.e. starts with a letter or
// underscore, and contains letters, underscores or digits).
////////////////////////////////////////////////////////////////////////////////
boolean ReadEnums::isname(const char *s)
{
	if (!s || *s == '\0' || isdigit(*s)) { return FALSE; }
	for (; *s != '\0'; s++)
	{	if (isalnum(*s) || *s == '_') { continue; } // maybe 1 less branch this way
		return FALSE;
	}
	return TRUE;
}


////////////////////////////////////////////////////////////////////////////////
// Returns TRUE if the string is a valid decimal or hex numerical string
////////////////////////////////////////////////////////////////////////////////
int ReadEnums::ishexnumber(const char *s)
{
	if (!s || *s == '\0') { return FALSE; }
	for (; *s != '\0'; s++)
	{	if (isxdigit(*s) || *s == '-' || *s == 'x' || *s == 'X') { continue; }
		return FALSE;
	}
	return TRUE;
}



////////////////////////////////////////////////////////////////////////////////
// EVENT FUNCTIONS
////////////////////////////////////////////////////////////////////////////////


const char* ReadEnums::CompileDate()
{
	return __DATE__ " " __TIME__;
}


/*                                     ////
                                      |. .|
                                     <| ^ |>
                                     (  -  )
                               ooo   -------   ooo
********************************************************************************/
