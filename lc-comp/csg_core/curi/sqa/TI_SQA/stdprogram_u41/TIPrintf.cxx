 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIPrintf.cxx                
        VERSION NO.     : 1.2
        FILE CREATED    : 11/29/12 14:31:36
        PREVIOUS DELTA  : 04/13/07 20:02:17
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIPrintf.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIPrintf.cxx                     ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     05/08/05    First release of TIPrintf            ***/
/***  dvo   1.2     04/13/07    Updates from LTX                     ***/
/***                                                                 ***/
/***********************************************************************/

/*****************************************************************************************

  Module : TIPrintf.cxx
  Purpose: UserFunction TIPrintf
  Ideally this function should use a true variable number of arguments or arguments with
  defaults. But UserFunctions do not support this.
  The class is written to minimize recopying.

  History:
	1999.02.10 - Michael Holman
	- Original
	2004-08-17 - Michael Holman
	- Update for SC6.2: Use get_execfp.
	- Clean up a few minor things in the argument parsing.
	2006.02.27  Michael Holman
	- Fix spelling of ParseDelimitedStr (was ParseDelimetedStr which was fixed in the
	  module source) and any other misspellings of delimiter (I had a mental block).
	- Fix double % in help message (artifact).
	2007.04.05  Michael Holman
		-Eliminate static buffers.
		-Fix zero length DoPrint bug "Unable to format data".
		-Add argument capability to %F, %I, %L using * specifier.
		-Streamline print processing (get rid of nChars).

MULTI-SITE FORMATS:
Specify/display site:
	TIPrintf('DLOG', 'Vex for site 1%1S is %f V, site 2%2S is %f V\n', 'Vex, Vex')
		"Vex for site 1 is 2.345678 V, site 2 is 2.654321 V"

	TIPrintf('DLOG9', 'values for site %*S%%D are:%5.2fV %5.2mA, %7.4fV\n', '.Iterator, Vout, Idd, Vxy')
		"values for site 1 are: 2.55V, 3.86mA, 1.2354V"   -- Iterator = 1
		"values for site 2 are: 2.53V, 3.74mA, 1.2156V"   -- Iterator = 2

Ignore inactive sites: (%+I print if active, %-I print if inactive, %I normal)
	TIPrintf(mydest, 'Vex for site 1%1S%+I is %4.2f V%-Iinactive %I, site 2%2S%+I is %4.2f V%-Iinactive\n', 'Vex, Vex')
		"Vex for site 1 is 2.34 V, site 2 is 2.65 V"   -- both sites active
		"Vex for site 1 is 2.34 V, site 2 inactive"    -- site 2 inactive
		"Vex for site 1 inactive , site 2 is 2.65 V"   -- site 1 inactive

MultiPrint: (%M starts multiprint section, next %M ends)
	TIPrintf('', 'Vex for%M site %D is %4.2fV%M and that's not bad!\n', 'Vex')
		"Vex for site 1 is 2.34V site 2 is 2.65V and that's not bad!"

MultiPrint ignoring inactive sites
	TIPrintf('', '%MSite %D: %+IVex = %4.2fV%-Iinactive   %I, this always prints\n%M', 'Vex')
		"Site 1: Vex = 2.34V, this always prints" 	-- both active
		"Site 2: Vex = 2.65V, this always prints"

		"Site 1: inactive   , this always prints"	-- site 1 inactive
		"Site 2: Vex = 2.65V, this always prints"

*****************************************************************************************/


// use the ANSI var args, vsprintf
#ifndef __STDC__
#	define __STDC__ 1
#endif

#include "TIPrintf.hxx"
#include <evc_RunTime.hxx>
#include "TIPrintf.mid"
#include <TestProg.hxx>
#include <MicroFlow.hxx>
#include <exec_io.hxx>	// for get_execfp
#include <limits.h>     // for PATH_MAX


// Error message strings for LogError
const char MSG_CANNOT_DETERMINE_OUTPUT_MODE[] = "Cannot determine output mode";
const char MSG_CANNOT_OPEN_FILE__s[]          = "Cannot open file '%s'";
const char MSG_ERROR_CLOSING_FILE__s[]        = "Error closing file '%s'";
const char MSG_MISSING_ARG__d[]               = "Missing argument %d";
const char MSG_TOO_MANY_ARGS__d[]             = "Too many arguments; max is %d.";
const char MSG_CHAR_NOT_ALLOWED__c[]          = "The (%c) character is not allowed";
const char MSG_ERROR_PARSING_ARG__d[]         = "Error parsing argument %d";
const char MSG_ERROR_EVAL_ARG__d[]            = "Error evaluating argument %d";
const char MSG_BAD_OUTPUT_SPECIFIER__s[]      = "Bad output specifier '%s'";
const char MSG_EXPR_NOT_FOUND__s[]            = "Expression '%s' not found";
const char MSG_ERROR_USING_EXPR__ss[]         = "Error using expression '%s': %s";
// Other strings
const char STR_OPTNM_SITEAVAIL[]              = "TIPrintf_SiteAvail";
const char STR_OPTNM_DEFAULT_OUT[]            = "TIPrintf_OutputDefault";
const char STR_OPTNM_ERRTOOUT[]               = "TIPrintf_LogErrorsToOutput";
const char STR_OPTNM_USEJAM[]                 = "TIPrintf_UseJam";

const char MSG_PRINTF_HELP[]   = "Usage:\n\n"
	"\tTIPrintf('<OUTPUT>', '<FORMAT>', '[<VARIABLE> [, <VARIABLE>, ...]]')\n\n"
	"\t\tOUTPUT = [stdout][stderr][DLOG(n)][NULL][<NAME>,<MODE>]\n"
	"\t\t\tNAME = Path/Filename (absolute or relative) or String variable name\n"
	"\t\t\tMODE = a: file append; n/w: file new; s: string variable\n"
	"\t\tFORMAT   = Formatted string with conversion characters\n"
	"\t\tVARIABLE = Any number of expression arguments. Use '' for none\n"
	"\t\tFormatting parameters:\n"
	"\t\t\t%%[flags][width].[precision][size][type]  ([size] ignored)\n"
	"\t\t\t -+#    0-9*  . 0-9* 	  (hl)  cde...etc.\n"
	"\t\t\t\t' '     blank inserted for positve numbers (+ overrides)\n"
	"\t\t\t\t'#'     octal: 0 prefix; hex: 0x/0X; float: force decimal point\n"
	"\t\t\t\t'-'     left justify\n"
	"\t\t\t\t'+'     include sign '+/-'\n"
	"\t\t\t\t'*'     run-time width/precision specified by variable\n"
	"\t\tStandard Variable Conversion Characters:\n"
	"\t\t\t%%c    single character (nth char of string: n=precision)\n"
	"\t\t\t%%d    decimal integer\n"
	"\t\t\t%%e    floating point in scientific notation\n"
	"\t\t\t%%E    same as e format with uppercase E\n"
	"\t\t\t%%f    floating point number\n"
	"\t\t\t%%g    shorter of e or f format\n"
	"\t\t\t%%G    shorter of E or f format\n"
	"\t\t\t%%i    decimal integer\n"
	"\t\t\t%%o    octal integer\n"
	"\t\t\t%%s    string\n"
	"\t\t\t%%u    unsigned decimal integer\n"
	"\t\t\t%%x    hexadecimal integer (lowercase)\n"
	"\t\t\t%%X    hexadecimal integer (uppercase)\n"
	"\t\t\t%%%%    print '%%'\n"
	"\t\tenVision-specific Format Characters (out-type/arg-type):\n"
	"\t\t\t%%A    site availability config (-/s)\n"
	"\t\t\t%%D    display site (DUT) number (d/-)\n"
	"\t\t\t%%F    fail ignore-print specifier (-/-)\n"
	"\t\t\t%%I    ignore-print specifier (-/-)\n"
	"\t\t\t%%K    serial number (d/-)\n"
	"\t\t\t%%L    datalog ignore-print specifier (-/-)\n"
	"\t\t\t%%M    multi-print mode markers (-/*)\n"
	"\t\t\t%%n,N  tester channel number (d/i)\n"
	"\t\t\t%%p    pin name (s/i)\n"
	"\t\t\t%%P    port number/object name (d,s/-)\n"
	"\t\t\t%%R    test Result strings (s/r)\n"
	"\t\t\t%%S    site specifier: #=displayable, +=next, -=1st (-/*)\n"
	"\t\t\t%%U    units of last float arg (s/-)\n"
	"\t\t\t%%V    special enVision strings (s/s)\n"
//	"\t\t\t%%Y    debug dump (s/-)\n" // secret feature
	"\t\tSpecial Characters (in addition to standard ones)\n"
	"\t\t\t\\q    single quote (')\n"
	"\t\t\t\\Q    double quote (\")\n"
	"\t\t\t\\e    escape\n"
	"\t\t\t\\cN   control-N\n"
	"\n\n";

const size_t	LOG_ERROR_BUF_SIZE   = 256;

// static class variables
boolean 			TIPrintf::UseJam = TRUE;
boolean 			TIPrintf::LogErrorsToOutput = FALSE;
SiteStatus_t		TIPrintf::SiteStatusChkNormMode = SITE_LOADED;
SiteStatus_t		TIPrintf::SiteStatusChkEnabMode = SITE_ACTIVE;


// global functions
const char * GetOptionStr(const char *OptionName, const char * Default = NULL);
double       GetOptionVal(const char *OptionName, double Default);



/*****************************************************************************
* *** Execute ***
*
*  DESCRIPTION:
*	Main routine called when the user function is called.
*****************************************************************************/
int TIPrintf::Execute(void) 
{
	const int	ERROR_RETURN_VAL = -1;
	boolean		CloseNeeded = FALSE;
	boolean 	OutToExpr = FALSE;
	zstr        OutName(PATH_MAX);
	int 		nCharsPrinted;
	Expr		*pex;

	// Tell ev_vsprintf that there are 2 args ahead of its args from user
	// perpective, so that error messages generated here and from ev_vsprintf
	// will have coinciding arg numbers.
	out.SetErrArgOffset(2); // MAGIC!!

	// set default site availability rules
	out.SetSiteStatusChkNormMode(SiteStatusChkNormMode);
	out.SetSiteStatusChkEnabMode(SiteStatusChkEnabMode);

	// class variable initialization
	Error = FALSE;

	// evaluate the destination specifier
	const char		DLOG_STR[] = "DLOG"; 
	const size_t	DLOG_STRLEN = sizeof(DLOG_STR)-1; 

	const char		*pszDest = Destination;
	while (isspace(*pszDest)) { pszDest++; }		// skip white space

	// If no dest specified determine default (use TestOption if defined)
	if (*pszDest == '\0')
	{	pszDest = GetOptionStr(STR_OPTNM_DEFAULT_OUT, "stdout");
	}

	// Find the output stream for the named output in pszDest
	if (strncmp(pszDest, DLOG_STR, DLOG_STRLEN)==0)
	{	int dlog_id = 0;
		if (pszDest[DLOG_STRLEN] != '\0')
		{	// do DLOGn (DLOG0, DLOG1 etc.)
			dlog_id += atoi(&pszDest[DLOG_STRLEN]);
			if (dlog_id >= EV_MAX_DLOG_FUNC)
			{	LogError(MSG_BAD_OUTPUT_SPECIFIER__s, pszDest);
				return ERROR_RETURN_VAL;
			}
		}
		dlog_id += IO_D0;
		pfOut = get_execfp(dlog_id);
		if (!pfOut)		// make sure ptr is good
		{	return 0;	// NOT an error! selected DLOG output is unavailable
		}
	}
	else if (strcmp(pszDest, "stdout")==0) { pfOut = stdout; }
	else if (strcmp(pszDest, "stderr")==0) { pfOut = stderr; }
	else if (strcmp(pszDest, "NULL")==0)   { pfOut = 0; }	// don't print
	else
	{	// output stream is a string or file
		// get output mode char after comma
		const char *pch = strchr(pszDest, ',');
		if (!pch || pch == pszDest)
		{	LogError(MSG_CANNOT_DETERMINE_OUTPUT_MODE);
			return ERROR_RETURN_VAL;
		}
		const char *pchTail = pch - 1; 				// point to char before comma
		while (isspace(*pchTail)) { pchTail--; }	//  & find tail of name str
		++pchTail; // adjust for append
		pch++;	// move past comma
		while (isspace(*pch)) { pch++; }			// skip white space after comma
		char filemode = tolower(*pch);

		// determine output type
		if  (filemode == 'a' || filemode == 'w' || filemode == 'n') // append, write, new (same as write)
		{	// output to disk file
			if (*pszDest == '/')  						// Absolute Pathname
			{	OutName.putstr(pszDest, pchTail);
			}
			else  										// Relative Pathname
			{	OutName.putstr(EV_CURTP->GetDir());		// assume GetDir always succeeds!!
				*(strrchr(OutName.ptr(), '/')+1) = '\0';	// replace char after last '/' with NUL
				OutName.putstr(pszDest, pchTail);		// append filename
			}
			if (!(pfOut = fopen(OutName.c_str(), (filemode == 'a' ? "a" : "w"))))
			{	LogError(MSG_CANNOT_OPEN_FILE__s, OutName.c_str());
				return ERROR_RETURN_VAL;
			}
			CloseNeeded = TRUE;
		}
		else if (filemode == 's')
		{	// output to string param
			OutName.putstr(pszDest, pchTail);
			pex = BaseSymbol::ExprLookup(OutName.c_str()); // prefer Expr::ExprLookup but it fails!?
			if (!pex)
			{	LogError(MSG_EXPR_NOT_FOUND__s, OutName.c_str());
				return ERROR_RETURN_VAL;
			}
			OutToExpr = TRUE;
		}
		else
		{	LogError(MSG_CANNOT_DETERMINE_OUTPUT_MODE);
			return ERROR_RETURN_VAL;
		}

	}

	// get the quasi arguments contained in the third string argument and
	// add them to the arg list for ev_vsprintf class.
	ParseArgs();

	// do the print
	if (!Error)
	{
		nCharsPrinted = out.sprint(FormatString);
		if (out.IsError())
		{	LogError(out.GetErrorMsg());
		}
	}

	if (!Error)
	{
		if (OutToExpr)
		{	
			if (pex->GetExprType() == EXPR_STRING)
			{	
				if (UseJam)
				{	pex->JamString(out.c_str());
				}
				else
				{	zstr temp;
					temp << '\'' << out.c_str() << '\''; // enVision wants single quotes in Expr strings
					pex->Change(temp.c_str());
				}
			}
			else // ! == EXPR_STRING 
			{	LogError(MSG_ERROR_USING_EXPR__ss, pex->GetName(), "output variable not a string");
				nCharsPrinted = ERROR_RETURN_VAL;
			}
		}
		else	// (OutToExpr) output to stream
		{	if (pfOut)
			{	// here the normally redundant "%s" format string is required in case output string contains printf formatting
				nCharsPrinted = fprintf(pfOut, "%s", out.c_str());
				if (CloseNeeded)
				{	if (fclose(pfOut))
					{	LogError(MSG_ERROR_CLOSING_FILE__s, OutName.c_str());
						nCharsPrinted = ERROR_RETURN_VAL;
					}
				}
			}
		}
	}
	else // (!Error)
	{	nCharsPrinted = ERROR_RETURN_VAL;
	}

	return nCharsPrinted;
}



/*****************************************************************************
* *** LogError ***
*
*  DESCRIPTION:
*	Prints out error message, sets error flag and prints a usage message.
*	Prints to stderr by default.
*****************************************************************************/
void TIPrintf::LogError(const char * fmt, ...)
{
	if (Error) { return; }	// avoid confusing multiple error msgs
	Error = TRUE;
	if (fmt == 0) { return; }
	
	const char	HEADER[] = "\n\n**** Error in 'TIPrintf': ";
	const char	FOOTER[] = " ****\n\n";
	char		msgstr[LOG_ERROR_BUF_SIZE];
	va_list 	argp;

	va_start(argp, fmt);
	int n = vsnprintf(msgstr, LOG_ERROR_BUF_SIZE, fmt, argp);
	va_end(argp);

	if (LogErrorsToOutput && pfOut != 0)
	{	if (n >= 0) { fprintf(pfOut, "%s%s%s", HEADER, msgstr, FOOTER); }
		else        { fprintf(pfOut, "%sfailure formatting error message '%s'%s", HEADER, fmt, FOOTER); }
	}
	else
	{
		int yn = tr_error_handler(
					ERR_YES_NO, 		// severity
					EV_SID_SPARE1,		// module
					ERR_TR, 			// error_type
					"!ERROR_3_STR", 	// err_str (lookup in err txt file)
					0,					// errno (if Unix err)
					NULL,				// file name (0 for none)
					-1, 				// line number (-1 for none)
					"Error in TIPrintf:\n"
					"----------------",
					msgstr,
					"\nPrint help message (Y/N)?");
		if (yn)
		{	fprintf(stderr, "%s%s%s%s", HEADER, msgstr, FOOTER, MSG_PRINTF_HELP);
		}
	}
}



/*****************************************************************************
* *** ParseArgs ***
*
*  DESCRIPTION:
*	Parses the arguments from the argument list of the User Function.
*	Fills out a VArgList.
*****************************************************************************/
void TIPrintf::ParseArgs()
{
	// process the quasi-arguments contained within the third UF string argument
	const int   QUASI_ARG_LIST_ARG_NUM = 3; // start at 3: 1st=destination & 2nd=format
	int			ArgNum = QUASI_ARG_LIST_ARG_NUM;
	char		*pszWork = ParsedArgBuf, *pszArg;
	const char	*pszParse;
	size_t		nSpace = PARSED_ARG_BUF_SIZE;

	// class variable initialization
	ExprIndex = 0;

	// reset the arg list in the ev_vsprintf object
	out.ResetArgs();
	
	// loop through the string containing args
	for (pszParse = ArgumentList; *pszParse != '\0'; ArgNum++)
	{
		if (ArgNum > MAX_ARGS)
		{	LogError(MSG_TOO_MANY_ARGS__d, MAX_ARGS);
			return;
		}

		// skip leading white space
		while (isspace(*pszParse)) { pszParse++; }

		if (*pszParse == ',' || *pszParse == '\0')
		{	LogError(MSG_MISSING_ARG__d, ArgNum);
			return;
		}

		pszArg = pszWork;

		// Peek at first character -- if it is certain punctuation characters then
		// this is a quoted "literal" string.
		// Uses whatever the first punct char is as the delimiter and then look for
		// next occurance of the same character unless doubled OR preceded by a '\'.
		if (*pszParse=='`' || *pszParse=='/' || *pszParse=='|' || *pszParse=='^' || *pszParse=='\"')
		{
			size_t		nCopied;
			char		QuoteDelimiter = *pszParse;
			if (QuoteDelimiter == '\"') // '"' Currently not allowed, will crash in eva load.
			{	LogError(MSG_CHAR_NOT_ALLOWED__c, '\"');
				return;
			}
			pszParse++;	// move past delimiter

			pszParse = ParseDelimitedStr(pszWork, pszParse, QuoteDelimiter, nSpace, &nCopied);
			if (!pszParse)
			{	LogError(MSG_ERROR_PARSING_ARG__d, ArgNum);
				return;
			}
			pszWork += nCopied+1;	// point to free space for next arg
			nSpace  -= nCopied+1;

			out << pszArg;

			// set up for parsing next argument
			while (isspace(*pszParse)) { pszParse++; }	// skip white space after arg
			if (*pszParse == ',') { pszParse++; }		// move past comma separator
		} // end if *pszParse...
		else
		{	// its a variable name (not a delimeted "literal" string)
			// Now check if it starts with a dot; if so prepend object name
			if (*pszParse == '.')
			{
				const char		*str;
				const char		RSLTSTR[] = ".Result";
				const size_t	RSLTLEN = sizeof(RSLTSTR)-1;
				// if in a MF and not looking for .Result then use MF name
				EVO_MicroFlow* pmf = EV_CURTP->GetActiveMicroFlow();
				if (pmf != 0 && (strncmp(pszParse, RSLTSTR, RSLTLEN) != 0))
				{	str = pmf->BaseSymbol::GetName();
				}
				else // if not in a MF or if looking for .Result then use object name
				{	EVO_FlowNode* pnode = EV_CURTP->GetActiveEVOFlowNode();
					if (pnode != 0)
					{	str = pnode->GetExecuteObjName();
					}
					else // if that fails use last active test
					{	BaseSymbol *pbase = EV_CURTP->GetActiveTest();
						str = (pbase != 0) ? pbase->GetName() : ""; // if this fails: error tool pops
					}
				}
				strcpy(pszWork, str);
				pszWork += strlen(pszWork);
			}
			for (; *pszParse != '\0'; nSpace--)
			{	// copy & set up for next arg (pos'n after comma)
				if (*pszParse == ',')   { pszParse++; break; }
				*pszWork++ = *pszParse++;
			}
			while (isspace(*(pszWork-1))) { pszWork--; nSpace++; }	// trim trailing white space
			*pszWork++ = '\0'; nSpace--;	// terminating NUL

			if (ExpressionArray[ExprIndex].Change(pszArg))
			{	out << &ExpressionArray[ExprIndex++];
			}
			else
			{	LogError(MSG_ERROR_EVAL_ARG__d, ArgNum);
				return;
			}
		}
	} // end for
}



void TIPrintf::Init() 
{
	const char * str = GetOptionStr(STR_OPTNM_SITEAVAIL);
	// Get default site availability rules
	if (str && strlen(str) == 2)
	{	SiteStatusChkNormMode = ev_vsprintf::ConvSiteStatusMode(str[0], SiteStatusChkNormMode);
		SiteStatusChkEnabMode = ev_vsprintf::ConvSiteStatusMode(str[1], SiteStatusChkEnabMode);
	}
	LogErrorsToOutput = GetOptionVal(STR_OPTNM_ERRTOOUT, 0) ? TRUE : FALSE;
	UseJam = GetOptionVal(STR_OPTNM_USEJAM, 1) ? TRUE : FALSE;
}

void TIPrintf::ProgramLoad() 
{	Init();
}

void TIPrintf::ProgramUnLoad() 
{
}

void TIPrintf::ProcessStart() 
{	Init();
}

void TIPrintf::ProcessEnd() 
{
}

void TIPrintf::ResetRecover() 
{	Init();
}



/*****************************************************************************
* *** GetOptionStr ***
*
*  DESCRIPTION:
*	Lookup the Test Option specified & return contents.
*	Returns expression string contents. If the specified Option is not found
*	or is the wrong type, Default is returned.
*****************************************************************************/
const char * GetOptionStr(const char *OptionName, const char * Default)
{
	ASSERT(OptionName != 0);
	Expr *pex = BaseSymbol::ExprLookup(OptionName);
	if (pex && pex->GetExprType() == EXPR_STRING) // short circuit evaluation (&&)
	{	const char * s = pex->GetValue(NATURAL_FORMAT, 0);
		if (s) { return s; }
	}
	return Default;
}



/*****************************************************************************
* *** GetOptionVal ***
*
*  DESCRIPTION:
*	Lookup the Test Option specified & return contents.
*	Returns expression value. If the specified Option is not found
*	Default is returned.
*****************************************************************************/
double GetOptionVal(const char *OptionName, double Default)
{
	ASSERT(OptionName != 0);
	Expr *pex = BaseSymbol::ExprLookup(OptionName);
	return pex ? pex->GetValue() : Default;
}



const char* TIPrintf::CompileDate()
{
	return __DATE__ " " __TIME__;
}



/*                                     ////
                                      |. .|
                                     <| ^ |>
                                     (  -  )
                               ooo   -------   ooo
********************************************************************************/
