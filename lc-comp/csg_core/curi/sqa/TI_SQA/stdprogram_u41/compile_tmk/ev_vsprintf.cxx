 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : ev_vsprintf.cxx                
        VERSION NO.     : 1.5
        FILE CREATED    : 11/29/12 14:31:36
        PREVIOUS DELTA  : 09/17/08 18:00:42
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.ev_vsprintf.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  ev_vsprintf.cxx                  ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     05/08/05    First release of ev_vsprintf         ***/
/***  dvo   1.2     05/30/06    Update for Linux                     ***/
/***  dvo   1.3     03/15/07    Eliminate Linux crash (from Holman)  ***/
/***  dvo   1.4     04/13/07    Updates from LTX                     ***/
/***  dvo   1.5     09/17/08    Include std_globs.hxx for R15.2.0    ***/
/***                                                                 ***/
/***********************************************************************/

/*****************************************************************************************

  Module : ev_vsprintf.cxx
  Purpose: enVision variable argument sprintf

  History:
	1999.03.15  Michael Holman
		- Original
	2000.04.07  Michael Holman
		- Use debug_goodies module: Rename assertion macros from _ASSERT_ to ASSERT.
		- Added arguments to DebugDump calls (stderr, 0, NULL).
	2003.09.23  Michael Holman
		- Change RMJ, RMN GetSpecialStr() specifiers to use active flow node since
		  TestProg::GetMajorRev does not exist in R11.0.1
	2004.08.17  Michael Holman
		- Move VArgList::StartArgs & InitArgs bodies to cxx due to inlining problem
		  with SC6.2.
	2006.02.27  Michael Holman
		- Fix spelling of ParseDelimitedStr (was ParseDelimetedStr which was fixed in the
		  module source) and any other misspellings of delimiter (I had a mental block).
	2007.04.05  Michael Holman
		-Eliminate static buffers.
		-Fix zero length DoPrint bug "Unable to format data".
		-Add argument capability to %F, %I, %L using * specifier.
		-Streamline print processing (get rid of nChars).
		-Add %&.

*****************************************************************************************/


// use the ANSI var args, vsprintf
#ifndef __STDC__
#	define __STDC__
#endif

#include "std_globs.hxx"
#include "ev_vsprintf.hxx"
#include "PSeq.hxx" 	// for PS info strings


extern ev_SiteNumber ev_ExprSite;

//using namespace ev_VarArgs;


// Error message strings for LogError
const char MSG_BAD_ARGLIST[]              = "Bad argument list (has error)";
const char MSG_INCORRECT_NUM_ARGS__dd[]   = "Incorrect number of arguments; expected %d, got %d";
const char MSG_TOO_MANY_ARGS__d[]         = "Add/access too many arguments; max is %d.";
const char MSG_BAD_FORMAT_TYPE__c[]       = "Unsupported format type '%c'";
const char MSG_UNDEF_FORMAT_FLAG__c[]     = "Undefined format flag/specifier '%c'";
const char MSG_ERROR_EVAL_ARG__d[]        = "Error evaluating argument %d";
const char MSG_ARG_WRONG_TYPE__d[]        = "Argument %d is wrong type";
const char MSG_UNDEF_ARG__d[]             = "Argument %d is undefined/missing";
const char MSG_BAD_FORMAT[]               = "Bad format string";
const char MSG_INVALID_SITE__d[]          = "Invalid site: '%d'";
const char MSG_BAD_ARGUMENT__dc[]         = "Bad argument %d for specifier %%%c";
const char MSG_BUFFER_FULL[]              = "Buffer overflow";
const char MSG_UNMATCHED_DELIM__s[]       = "Unmatched '%s' delimiters";
const char MSG_BAD_SPECIFIER__s[]         = "Bad specifier '%s'";
const char MSG_ERROR_FORMATTING__s[]      = "Unable to format data '%s'";
const char MSG_MISSING_DELIM__s[]         = "Missing '%s' delimiter";
// Other strings
const char STR_NOT_SET[]                  = "";
const char STR_NOT_AVAILABLE[]            = "Not available";
const char STR_BAD_ARG[]                  = "* BAD ARG *";


const size_t _EXPR_UNITS_BUF_SIZE_ = 40;

// local helper functions
const char* GetBaseSymStr(BaseSymbol* pbase, char Specifier, const char* NotAvail, const char* NotSet);

inline const char *Indent(int indent)
{	return evm_BaseMethod::Indent(indent);
}

// min/max with implicit cast to type of 1st arg
template<class T, class U> T max(const T& a, const U& b)
{	T r = (a>b) ? a : b; return r;
}
template<class T, class U> T min(const T& a, const U& b)
{	T r = (a<b) ? a : b; return r;
}


// VArgList bodies
void VArgList::StartArgs()
{
	Error = FALSE;
	nArgs = 0;
	Index = 0;
}


void VArgList::InitArgs(int n)
{
	pArgArray = new VArg[n];
	Alloc = n;
	StartArgs();
}



/////////////////////////////////////////////////////////////////////////////////
//			CLASS FUNCTIONS: ev_vsprintf
/////////////////////////////////////////////////////////////////////////////////


ev_vsprintf::ev_vsprintf(size_t size, int numargs) : VArgList(numargs)
{
	DestroyOutBuf = TRUE;
	Init(new char[size], size);
}

ev_vsprintf::ev_vsprintf(char* buf, size_t size, int numargs) : VArgList(numargs)
{
	DestroyOutBuf = FALSE;
	Init(buf, size);
}

ev_vsprintf::ev_vsprintf(const VArgList& al, int numargs) : VArgList(numargs)
{
	DestroyOutBuf = TRUE;
	Init(new char[OUTPUT_BUF_SIZE], OUTPUT_BUF_SIZE);
	SetArgs(al);
}

void ev_vsprintf::Init(char* buf, size_t size)
{
	pszOutBuf = buf;
	*pszOutBuf = '\0';
	OutBufCapacity = size - 1;
	OutBufLen = 0;
	pszErrMsgBuf = new char[ERROR_BUF_SIZE];
	*pszErrMsgBuf = '\0';
	Error = FALSE;
	ErrArgOffset = 0;
	pszFormat = 0;
	pszUserConfig = 0;
	SiteStatusChkNormMode = SITE_LOADED; 
	SiteStatusChkEnabMode = SITE_ACTIVE; 
}

ev_vsprintf::~ev_vsprintf()
{
	if (DestroyOutBuf)
	{	delete[] pszOutBuf;
	}
	delete[] pszErrMsgBuf;
}



/*****************************************************************************
* *** sprint ***
*
*  DESCRIPTION:
*	Main routine: does the print to string.
*****************************************************************************/
int ev_vsprintf::sprint(ev_SiteNumber Site) 
{
	const char		*pszRemain;
	boolean			DoMultiPrint = FALSE;
	boolean 		SiteFixed;
	char			szTemp[NUM_DIGITS_INT+1];   // temp buffer for number strings
	zstr			fmt(PARTIAL_FMT_BUF_SIZE);
	zstr			FullFmt(FULL_FMT_BUF_SIZE);
	// MultiPrint state save etc variables (ideally these should be encapsulated)
	ev_SiteNumber	SiteSave, MP_LastSite;
	boolean 		PrintEnabledSave;
	SiteStatus_t	SiteStatusChkModeSave;
	const char		*pszMPStart;
	// End MultiPrint vars

	// class variable initialization
	Error = FALSE;
	OutBufLen = 0;
	pszUserConfig = 0;
	SiteStatusChkMode = GetSiteStatusChkNormMode();

	if      (Site == ev_AllSites)			// do ANY/ALL sites; start with current
	{	SiteFixed = FALSE;
		Site = ev_ExprSite;
	}
	else if (Site == ev_DisplayableSite)	// do ANY/ALL sites; start with displayable
	{	SiteFixed = FALSE;
		Site = EV_CURTP->GetDisplayableSite();
	}
	else if (ValidSite(Site))				// do ONLY specified site
	{	SiteFixed = TRUE;					// format string cannot change site
	}
	else
	{	LogError(MSG_INVALID_SITE__d, Site);
		return 0;
	}

	PrintEnabled = TRUE;	// printing is on until %I,%M,%S etc
	PrintEnabledDL = TRUE;
	PrintEnabledPF = TRUE;

	if (pszFormat == 0)
	{	LogError(MSG_BAD_FORMAT);
		return 0;
	}

	// Copy format string & convert escaped chars (i.e. '\n' etc.)
	size_t	nCopied;
	ParseDelimitedStr(FullFmt.ptr(), pszFormat, '\0', FullFmt.space(), &nCopied);
	FullFmt.adjust(nCopied);		// req'd since we didn't use zstr::putstr()
	pszRemain = FullFmt.str();		// set up working pointer

	// init the output buffer pointer
	pchOut = pszOutBuf;
	 
	// Process the format string looking for format specifiers
	while (!IsError())
	{
		const char	*pch = strchr(pszRemain, '%');	// seek the format introducer '%'
		if (pch)
		{
			char		fmt_type;
			boolean 	fPound = FALSE, fPlus = FALSE, fMinus = FALSE, fStar = FALSE;
			const size_t UNSPECD = UINT_MAX; // "Unspecified" flag
			size_t		Width = 0, Precn = UNSPECD;	// Width also used for site %S
			size_t		*psize_t = &Width;

			DoPrintStr(pszRemain, pch - pszRemain); // print up to the format specifier
			fmt.reset().append(*pch++);	   // start the format string & move past the '%'

			for (;;pch++) // process format specifier
			{
				// Parse the flags, width, precision, size and type
				// %[flags][width].[precision][size][type]
				//   -+#    0-9   . 0-9        hl	 cdi...
				// statements ordered for greatest speed in most common cases (except for h,l)
				if      (*pch == 'h')   { continue; }	// ignore
				else if (*pch == 'l')   { continue; }	// ignore
				else if (isalpha(*pch)) { break; }	// must follow checks for 'h' and 'l'
				else if (isdigit(*pch))
				{	if (*pch != '0') // skip leading '0' (important dont mess up default Precn)
					{	*psize_t = 0;
						do	// get the width/precision
						{	*psize_t = *psize_t * 10 + *pch - '0'; fmt.append(*pch++);
						} while (isdigit(*pch));
						pch--; continue; // fix up pointer and continue
					}
				}
				else if (*pch == '#')   { fPound = TRUE; }
				else if (*pch == '.')   { psize_t = &Precn; } // switch from Width to Precn
				else if (isspace(*pch)) {}
				else if (*pch == '-')   { fMinus = TRUE; }
				else if (*pch == '+')   { fPlus = TRUE; }
				else if (*pch == '*')	// replace with numeric string from int var
                {	*psize_t = GetArgInt();
					snprintf(szTemp, NUM_DIGITS_INT+1, "%d", *psize_t); fmt.append(szTemp);
					fStar = TRUE;
					continue;
                }
				// check for "%%" (indicates "%")
				else if (*pch == '%') { break; } 
				// check for embedded variable identifier
				else if (*pch == '$') { break; } 
				else if (*pch == '<') { break; } 
				else if (*pch == '&') { break; } 
				else
				{	LogError(MSG_UNDEF_FORMAT_FLAG__c, *pch);
				}

				fmt.append(*pch);
			} // end for () format specifier
			if (IsError()) { break; }

			fmt_type = *pch++;
			fmt.append(fmt_type);
			if (!fmt.isok())
			{	LogError(MSG_BAD_FORMAT);
				break;
			}

			// process the format specifier
            const char	*str;
            evc_Pgid	Pin;
			switch (fmt_type)
			{
				case 'c':	// character
				{	// char is nth char of string (n=Precn)
					char c = GetArgChr(Site, (Precn != UNSPECD ? Precn : 0));
					if (fPound) // repeat char x times (x=Width)
					{
						char* strofc = new char[Width+1];
						memset(strofc, c, Width); strofc[Width] = '\0';
						DoPrintStr(strofc, Width);
						delete[] strofc;
					}
					else
					{	DoPrint(fmt.c_str(), c);
					}
					break;
				} // to keep vars local

				// intentional fall-through for cases d,i,o,u,x
				case 'd':	// signed decimal integer
				case 'i':	// signed decimal integer
				case 'o':	// unsigned octal
				case 'u':	// unsigned decimal integer
				case 'x':	// unsigned hexadecimal 0-9a-f
				case 'X':	// unsigned hexadecimal 0-9A-F
					DoPrint(fmt.c_str(), GetArgInt(Site));
					break;

				// intentional fall-through for cases e,E,f,g
				case 'e':	// float scientific 'e'
				case 'E':	// float scientific 'E'
				case 'f':	// float digits.digits
				case 'g':	// float digits.digits or scientific 'e'
				case 'G':	// float digits.digits or scientific 'E'
					// Width is min chars used; precision is digits after decimal
					DoPrint(fmt.c_str(), GetArgFlt(Site));
					break;

				case 's':	// string
				{	// Width is min chars for the field, Precision is the max (will truncate)
					zstr zs = GetArgStr(Site);
					ParseDelimitedStr(zs.ptr()); zs.adjust();	// convert escaped chars
					DoPrint(fmt.c_str(), zs.c_str());
					break;
				} // to keep vars local

				case '%':	// print a '%'
					DoPrint(fmt.c_str());
					break;

				// The following are all enVision extensions to standard C printf formatting
				
				case '$':	// embedded variable
				{	zstr	Name;
					char intro = '\0';
					if (*pch == '{')
					{	// handle case where surrounded by {} (e.g. "%${variable}text")
						intro = *pch++;
					}
					if (*pch == '.')	// prepend object name if necessary
					{
						if (fPound)
						{	str = GetSpecialStr("ATN", 1, 0, 0); // active test
							if (!str) { str = ""; }
						}
						else
						{
							if      ((str = GetSpecialStr("MFN", 1, 0, 0)) != 0) {} // try MicroFlow
							else if ((str = GetSpecialStr("OBJ", 1, 0, 0)) != 0) {} // try execute object
							else if ((str = GetSpecialStr("ATN", 1, 0, 0)) != 0) {} // try active test
							else str = "";
						}
						Name = str;
					}
					for (;*pch != '\0';)	// parse variable name
					{	if (isspace(*pch) || (ispunct(*pch) && *pch != '.' && *pch != '_')) { break; }
						Name += *pch++;
					}
					if (Name.back() == '.')
					{	int column = ev_RunTime.GetTMColumn();
						Name += (column >= 0) ? evc_RunTime::GetTestColTitle(column) : ""; // append column name
					
					}
					if (intro == '{')
					{	if (*pch != '}')
						{	LogError(MSG_UNMATCHED_DELIM__s, "{}");
							break;
						}
						++pch; // skip '}'
					}
					Expr *pex = BaseSymbol::ExprLookup(Name);
					zstr zs = pex != 0 ? pex->GetValue(NATURAL_FORMAT, 0, Site) : "";
					if (pex == 0)
					{	LogError(MSG_BAD_SPECIFIER__s, Name.str());
						break;
					}
					ParseDelimitedStr(zs.ptr()); zs.adjust();	// convert escaped chars
					fmt.chgchr('s');	// replace format char
					DoPrint(fmt.c_str(), zs.c_str());
					break;
				} // to keep vars local

				case '&':	// embedded expression
				{
					const int EXPR_STR_SIZE = 256;
					const int EXPR_VAL_SIZE = 1024;
					char expr_str[EXPR_STR_SIZE];
					size_t copied, parsed;
					if (*pch != '{')
					{	LogError(MSG_MISSING_DELIM__s, "{");
						break;
					}
					if (!ParseDelimitedStr(expr_str, ++pch, '}', EXPR_STR_SIZE, &copied, &parsed))
					{	LogError(MSG_UNMATCHED_DELIM__s, "{}");
						break;
					}
					pch += parsed;

					char   expr_val[EXPR_VAL_SIZE];
					double expr_num;
					if (!InstantExpr(expr_str, EXPR_ANY, expr_num, expr_val, EXPR_VAL_SIZE, Site))
					{	LogError(MSG_ERROR_EVAL_ARG__d, GetErrArgNum());
						break;
					}
					fmt.chgchr('s');	// replace format char
					DoPrint(fmt.c_str(), expr_val);
					break;
				} // to keep vars local

				case 'K':	// serial number (requires no arg)
				{	fmt.chgchr('d');	// replace format char
					int i = fPound ? EV_CURTP->GetFirstSerial(Site) : EV_CURTP->GetCurSerial(Site);
					DoPrint(fmt.c_str(), i);
					break;
				}
				case 'p':	// Pin expressions
	  				// 'p' is a standard though unapplicable printf format specifier.
					fmt.chgchr('s');	// replace format char
					Pin = GetArgInt(Site);
					str = Pin.GetName();
					DoPrint(fmt.c_str(), str);
					break;

				case 'n':	// Tester Channel number; intentional fall-through
				case 'N':
	  				// it would be good to phase out the 'n' in favor of 'N' since the
	  				// former is a standard though unimplemented printf format specifier.
					Pin = GetArgInt(Site);
					fmt.chgchr('d');	// replace format char
					DoPrint(fmt.c_str(), Pin.GetTCNum(Site));
					break;

				case 'R':	// test Result strings (no arg if '#' specified)
				{	// Accepts int arg from expression such as TestName.Result
					// and prints the correponding tm_rslt string. If the arg is
					// negative get the Global Result. Or, if '#' present then use
					// no arg & get Global Result.
					fmt.chgchr('s');	// replace format char
					int rslt = fPound ? EVs_global_result[Site] : GetArgInt(Site);
					int enum_index = ev_EnumTypeLookup("tm_rslt:");
					str = ev_EnumGetElement(enum_index, ev_EnumValueLookup(enum_index, rslt));
					DoPrint(fmt.c_str(), str);
					break;
				} // to keep vars local

				case 'U':	// Units (requires no arg)
					// Units from last float arg.
					fmt.chgchr('s');	// replace format char
					str = GetArgUnits();
					DoPrint(fmt.c_str(), str);
					break;

				case 'V':	// special enVision strings
					str = GetSpecialStr(GetArgStr(), Site);
					if (str != 0)
					{	fmt.chgchr('s');	// replace format char
						DoPrint(fmt.c_str(), str);
					}
					else
					{	PrevArg();
						LogError(MSG_BAD_SPECIFIER__s, GetArgStr());
					}
					break;

				case '<':	// embedded special enVision strings
				{	zstr	Specifier;	// format is %<XXX> where XXX=specifier
					for (;*pch != '\0';)	// parse specifier
					{	if (*pch == '>') { pch++; break; }
						Specifier += *pch++;
					}
					str = GetSpecialStr(Specifier, Site);
					if (str != 0)
					{	fmt.chgchr('s');	// replace format char
						DoPrint(fmt.c_str(), str);
					}
					else
					{	LogError(MSG_BAD_SPECIFIER__s, Specifier.str());
					}
					break;
				} // to keep vars local

				case 'P':	// port (only up to date in exit object section (MF)
				{	EVO_FlowNode* pnode = EV_CURTP->GetActiveEVOFlowNode();
					if (pnode)
					{
						const Expr* pex = pnode->GetPortSelectExpr();
						if (pex)
						{	int port = pex->GetIntValue(Site); // the port this site is exiting
							if (port >= 0)
							{
			    				if (fPound) // port number
								{	fmt.chgchr('d');	// replace format char
									DoPrint(fmt.c_str(), port);
									break;
								}
								else	// name of next node via the port
								{	EVO_FlowNode* p2 = pnode->GetChild(port);
									str = p2->GetExecuteObjName();
									fmt.chgchr('s');	// replace format char
									DoPrint(fmt.c_str(), str != 0 ? str : "");
									break;
								}
							}
						}
					}
					// reaches this point only if above fails (see breaks)
					break;
				} // to keep vars local

				// Multi-Site support
				
				case 'A':	// Site Availability setting (causes no output)
					str = GetArgStr();
					if (strlen(str) == 2)	// MAGIC number alert!!
					{
						SetSiteStatusChkNormMode(ConvSiteStatusMode(str[0], GetSiteStatusChkNormMode()));
						SetSiteStatusChkEnabMode(ConvSiteStatusMode(str[1], GetSiteStatusChkEnabMode()));
					}
					else
					{	LogError(MSG_BAD_ARGUMENT__dc, GetErrArgNum(), fmt_type);
					}
					break;

				case 'D':	// Display the site number with formatting (accepts no args)
					fmt.chgchr('d');	// replace format char; formatting is passed on to print
					DoPrint(fmt.c_str(), Site);
					break;

				case 'S':	// Site number set (causes no output)
					if (!SiteFixed) // only allow changing site if not fixed
					{
						// if '#' appears set to displayable
						if (fPound)
						{	Site = EV_CURTP->GetDisplayableSite();
							PrintEnabled = TRUE;
						}
						// If '-' appears then change to first available site
						// To avoid infinite loops only '+' can change Site if MultiPrinting.
						else if (fMinus && !DoMultiPrint)
						{	// If none available, ignore printing until site set again
							Site = GetFirstAvailableSite();
						}
						// If '+' appears then change to next available site after the current one
						else if (fPlus)
						{	// get next; if no more, ignore printing until site set again
							Site = GetNextAvailableSite(Site);
						}
						// Explicitly set the site number
						else if (!DoMultiPrint)
						{
							// Use Width for site: default: currently executing site
							Site = static_cast<ev_SiteNumber>(Width);
							if      (Site == 0) { Site = ev_ExprSite; }
							else if (Site < 0)  { Site = EV_CURTP->GetDisplayableSite(); }
							if (!ValidSite(Site))
							{   LogError(MSG_INVALID_SITE__d, static_cast<int>(Site));
								break;
							}
							PrintEnabled = IsSiteAvailable(Site);
						}

						// Set the enables for +/- cases, redundant for explicit case but
						// done this way to preserve site number even when not available (don't
						// just set to ev_NoSite in case user wishes to print site number).
						if (Site != ev_NoSite)
						{	PrintEnabled = TRUE;
						}
						else
						{	PrintEnabled = FALSE;
							Site = 0;
						}
					} // end: if not fixed
					break;

				case 'I':	// set ignore print mode (accepts no args, causes no output)
				{
					// If "%+I"  then print only if site is available.
					// If "%-I"  then print only if site is unavailable.
					// If "%+*I" then print only if argument is true/non-zero.
					// If "%-*I" then print only if argument is false/zero.
					// If "%#I"  then toggle the ignore print mode until
					//           a %+I, %-I, or site change occurs.
					// If "%I"   then disable site status checking (normal operation).
					// Available means: Loaded, Selected, Enabled or Active as specified by %A.
					boolean flag;
					if (fStar) { flag = Width != 0 ? TRUE : FALSE; }
					else       { SiteStatusChkMode = GetSiteStatusChkEnabMode(); flag = IsSiteAvailable(Site); }
					if (fPlus)       { PrintEnabled = flag; }
					else if (fMinus) { PrintEnabled = flag ? FALSE : TRUE; }
					else if (fPound) { PrintEnabled = PrintEnabled ? FALSE : TRUE; } // toggle
					else
					{	SiteStatusChkMode = GetSiteStatusChkNormMode();
						PrintEnabled = IsSiteAvailable(Site); // not just a TRUE here
					}
					break;
				} // to keep vars local

				case 'L':	// set datalog print mode (accepts no args, causes no output)
				{
					// If "%+L"  then print only if datalog is on.
					// If "%-L"  then print only if datalog is off.
					// If "%+*L" then print only if argument is true/non-zero.
					// If "%-*L" then print only if argument is false/zero.
					// If "%#L"  toggle.
					// If "%L"   then ignore datalog mode and print always (default).
					boolean flag;
					if (fStar) { flag = Width != 0 ? TRUE : FALSE; }
					else       { flag = evc_RunTime::GetDatalogState() == EVC_DATALOG_ON ? TRUE : FALSE; }
					if (fPlus)       { PrintEnabledDL = flag; }
					else if (fMinus) { PrintEnabledDL = flag ? FALSE : TRUE; }
					else if (fPound) { PrintEnabledDL = PrintEnabledDL ? FALSE : TRUE; } // toggle
					else             { PrintEnabledDL = TRUE; }
					break;
				} // to keep vars local

				case 'F':	// set pass/fail print mode (accepts no args, causes no output)
				{
					// If "%+F"  then print only if site fails.
					// If "%-F"  then print only if site passes.
					// If "%+*F" then print only if argument is true/non-zero.
					// If "%-*F" then print only if argument is false/zero.
					// If "%#F"  toggle.
					// If "%F"   then ignore pass/fail and print always (default).
					boolean flag;
					if (fStar) { flag = Width != 0 ? TRUE : FALSE; }
					else       { flag = EVs_global_result[Site] != PASS ? TRUE : FALSE; }
					if (fPlus)       { PrintEnabledPF = flag; }
					else if (fMinus) { PrintEnabledPF = flag ? FALSE : TRUE; }
					else if (fPound) { PrintEnabledPF = PrintEnabledPF ? FALSE : TRUE; } // toggle
					else             { PrintEnabledPF = TRUE; }
					break;
				} // to keep vars local

				case 'M':	// MultiPrint (accepts no args, causes no output)
					// Works by looping through the format string from just after the 1st %M
					// up to the following %M. Has to keep track of args even when they
					// are not used. Site and PrintEnabled are restored at end.
					// Unmatched %Ms is an error.
					// %I can be used within the multi-print section. 
					if (SiteFixed) { break; } // ignore multi-print in fixed site mode

					// if 1st %M then mark start (Width.Precn = site from/to)
					// if 2nd %M then mark end and execute
					if (!DoMultiPrint)	// first %M
					{
						DoMultiPrint = TRUE;
						pszMPStart = pch;
						SiteSave = Site;	// save current site & start at 1st available/specified
						MarkArg();			// mark arg in the list to allow looping around						
						PrintEnabledSave = PrintEnabled;
						SiteStatusChkModeSave = SiteStatusChkMode;
						// Width=starting site, Precn=ending (i.e. %2.4M does sites 2 through 4)
						Site = GetAvailableSite(static_cast<ev_SiteNumber>(Width));
						PrintEnabled = Site == ev_NoSite ? FALSE : TRUE;
						PrintEnabledPF = TRUE; // must have %F within loop to control fail printing
						MP_LastSite = Precn != UNSPECD ? Precn : ev_MaxSite;
					}
					else				// second %M
					{
						SiteStatusChkMode = SiteStatusChkModeSave; // req'd for chk below
						Site = GetNextAvailableSite(Site);
						if (Site == ev_NoSite || (Site > MP_LastSite))
						{	DoMultiPrint = FALSE;
							Site = SiteSave;	// restore the site
							PrintEnabled = PrintEnabledSave;
						}
						else	// loop again restoring conditions as they were except for Site
						{	pszRemain = pszMPStart;
							GotoMark();
							PrintEnabled = PrintEnabledSave;
							continue;	// beware: misses anything after switch & if (pch)
						}
					}
					break;

				// Other
				
				case 'C':	// Configure string (causes no output)
					// Simply passes a string back to caller via GetUserConfigStr().
					pszUserConfig = GetArgStr();
					break;

				case 'Y':	// debugging
					switch (Width)	// do specified DebugDump
					{
						case 1: // Active (New) Flow
						{	BaseSymbol* pbase = EV_CURTP->GetActiveNewFlow();
							if (pbase) { pbase->DebugDump(stderr, 0, NULL); }
							break;
						}
						case 2: // Active Test
						{	BaseSymbol* pbase = EV_CURTP->GetActiveTest();
							if (pbase) { pbase->DebugDump(stderr, 0, NULL); }
							break;
						}
						case 3: // Active Flow Node
						{	EVO_FlowNode* pnode = EV_CURTP->GetActiveEVOFlowNode();
							if (pnode) { pnode->DebugDump(stderr, 0, NULL); }
							break;
						}
						case 4: // Active MicroFlow
						{	EVO_MicroFlow* pmf = EV_CURTP->GetActiveMicroFlow();
							if (pmf) { pmf->DebugDump(stderr, 0, NULL); }
							break;
						}
						default: // this
							DebugDump();
							break;
					}
					break;

				default:
					// Undefined format
					LogError(MSG_BAD_FORMAT_TYPE__c, fmt_type);
					break;
			} // end switch
		} // end if (pch) search for '%'
		else	// no(more) '%' chars finish up the print
		{	DoPrint(pszRemain); break;
		}
		// anything added here will be missed in MultiPrint loops because of "continue"
		pszRemain = pch;	// start next at char after last format specifier
	} // end for


	// check that all req'd variables present
	if (ArgNum() != NumArgs())
	{	LogError(MSG_INCORRECT_NUM_ARGS__dd, GetErrArgNum(), GetErrNumArgs());
	}

	if (DoMultiPrint)
	{	LogError(MSG_UNMATCHED_DELIM__s, "%M");
	}

	return OutBufLen;
} // ev_vsprintf::sprint



/*****************************************************************************
* *** DoPrint ***
*
*  DESCRIPTION:
*	Does a partial print to the output string.
*****************************************************************************/
void ev_vsprintf::DoPrint(const char * fmt, ...)
{
	if (PrintEnabled && PrintEnabledDL && PrintEnabledPF)
	{
		va_list parg;
		va_start(parg, fmt);
		int nPrinted = vsnprintf(pchOut, space(), fmt, parg);
		va_end(parg);
		if (nPrinted < 0)
		{	PrintEnabled = FALSE;
			LogError(MSG_ERROR_FORMATTING__s, fmt);
			*pchOut = '\0';
			nPrinted = 0;
		}
		else if (nPrinted >= space())
		{	PrintEnabled = FALSE;
			LogError(MSG_BUFFER_FULL);
			nPrinted = space() - 1;
		}
		OutBufLen += nPrinted; // affects space()
		pchOut    += nPrinted;
	}
}


/*****************************************************************************
* *** DoPrintStr ***
*
*  DESCRIPTION:
*	Does a partial print to the output string of the specified number of 
*	characters at str.
*****************************************************************************/
void ev_vsprintf::DoPrintStr(const char* str, size_t n)
{
	if (PrintEnabled && PrintEnabledDL && PrintEnabledPF)
	{
		if (n > space())
		{	PrintEnabled = FALSE;
			LogError(MSG_BUFFER_FULL);
			n = space();
		}
		memcpy(pchOut, str, n);
		OutBufLen += n; // affects space()
		pchOut    += n;
		*pchOut = '\0';
	}
}




/*****************************************************************************
* *** LogError ***
*
*  DESCRIPTION:
*	Logs error message; sets error flag.
*****************************************************************************/
void ev_vsprintf::LogError(const char * fmt, ...)
{
	if (Error) { return; }	// avoid confusing multiple error msgs
	Error = TRUE;
	if (fmt == 0) { return; }
	
	va_list argp;
	va_start(argp, fmt);
	vsnprintf(pszErrMsgBuf, ERROR_BUF_SIZE, fmt, argp);
	va_end(argp);
}



/*****************************************************************************
* *** Get Argument functions ***
*
*  DESCRIPTION:
*	Gets the next argument value.
*	If needed parses and evaluates the given expression and returns the result.
*
*  RETURNS:
*	char, int, double, char* respectively. GetArgStr returns a result string
*	that is not persistant if the arg type is Expr.
*****************************************************************************/
char	ev_vsprintf::GetArgChr(ev_SiteNumber site, size_t offset)
{
	if (!PrintEnabled) { NextArg(); return '?'; }

	const VArg	arg = GetArg();
	const char* s;
	switch (arg.GetType())
	{
		case VArg::VAR_CHAR:
			return arg.GetChar();
		case VArg::VAR_STRING:
			s = arg.GetString();
			break;
		case VArg::VAR_EXPR:
			// to be bullet proof should test for error return strings
			s = arg.GetExpr()->GetValue(NATURAL_FORMAT, 0, site);
			break;
		case VArg::VAR_ZSTR:
			s = arg.GetZStr()->str();
			break;
		case VArg::VAR_UNUSED:
			LogError(MSG_UNDEF_ARG__d, GetErrArgNum());
			return '?';
		default:
			LogError(MSG_ARG_WRONG_TYPE__d, GetErrArgNum());
			return '?';
	}
	if (s == 0 || *s == '\0')
	{	LogError(MSG_ERROR_EVAL_ARG__d, GetErrArgNum());
		return '?';
	}
	if (offset > 0) { offset = min(offset, strlen(s)-1); }
	return *(s + offset);
}


int		ev_vsprintf::GetArgInt(ev_SiteNumber site)
{
	if (!PrintEnabled) { NextArg(); return 0; }

	const VArg	arg = GetArg();
	switch (arg.GetType())
	{
		case VArg::VAR_INT:
			return arg.GetInt();
		case VArg::VAR_LONG:
			return arg.GetLong();
		case VArg::VAR_EXPR:
		{	// not using GetIntValue for compatibility with Print (more info this way too)
			double result = arg.GetExpr()->GetValue(site);
			if (result == TR_NO_FLOAT || result == BAD_FLOAT_NUMBER)
			{	LogError(MSG_ERROR_EVAL_ARG__d, GetErrArgNum());
				return 0;
			}
			if (result < INT_MIN) { return INT_MIN; }
			if (result > INT_MAX) { return INT_MAX; }
			return static_cast<int>(result); // implicit_cast with possible truncation!!
		}
		case VArg::VAR_UNUSED:
			LogError(MSG_UNDEF_ARG__d, GetErrArgNum());
			return 0;
		default:
			LogError(MSG_ARG_WRONG_TYPE__d, GetErrArgNum());
			return 0;
	}
}


double	ev_vsprintf::GetArgFlt(ev_SiteNumber site)
{
	if (!PrintEnabled) { NextArg(); return 0; }

	const VArg	arg = GetArg();
	switch (arg.GetType())
	{
		case VArg::VAR_FLOAT:
			return arg.GetFloat();
		case VArg::VAR_EXPR:
		{	double result = arg.GetExpr()->GetValue(site);
			if (result == TR_NO_FLOAT || result == BAD_FLOAT_NUMBER)
			{	LogError(MSG_ERROR_EVAL_ARG__d, GetErrArgNum());
				return 0;
			}
			return result;
		}
		case VArg::VAR_UNUSED:
			LogError(MSG_UNDEF_ARG__d, GetErrArgNum());
			return 0;
		default:
			LogError(MSG_ARG_WRONG_TYPE__d, GetErrArgNum());
			return 0;
	}
}


const char*	ev_vsprintf::GetArgStr(ev_SiteNumber site)
{
	if (!PrintEnabled) { NextArg(); return ""; }

	const VArg	arg = GetArg();
	const char* s;
	switch (arg.GetType())
	{
		case VArg::VAR_STRING:
			s = arg.GetString();
			break;
		case VArg::VAR_EXPR:
			s = arg.GetExpr()->GetValue(NATURAL_FORMAT, 0, site);
			break;
		case VArg::VAR_ZSTR:
			s = arg.GetZStr()->str();
			break;
		case VArg::VAR_UNUSED:
			LogError(MSG_UNDEF_ARG__d, GetErrArgNum());
			return STR_BAD_ARG;
		default:
			LogError(MSG_ARG_WRONG_TYPE__d, GetErrArgNum());
			return STR_BAD_ARG;
	}
	if (s == 0)
	{	LogError(MSG_ERROR_EVAL_ARG__d, GetErrArgNum());
		return STR_BAD_ARG;
	}
	return s;
}


const char*	ev_vsprintf::GetArgUnits()
{
	if (!PrintEnabled) { return ""; }
	const VArg&	arg = GetArgAgain();
	if (arg.GetType() == VArg::VAR_EXPR)
	{	return arg.GetExpr()->GetUnit();
	}
	return "";
}



/*****************************************************************************
* *** ArgAt ***
*
*  DESCRIPTION:
*	Override of VArgList::ArgAt(). Adds error logging.
*****************************************************************************/
VArg& ev_vsprintf::ArgAt(int i)
{
	VArg&	va = VArgList::ArgAt(i);
	if (VArgList::IsError())
	{	LogError(MSG_TOO_MANY_ARGS__d, MaxArgs());
	}
	return va;
}



/*****************************************************************************
* *** GetArg ***
*
*  DESCRIPTION:
*	Override of VArgList::GetArg(). Adds error logging.
*****************************************************************************/
const VArg&	ev_vsprintf::GetArg()
{
	const VArg&	va = VArgList::GetArg();
	if (VArgList::IsError())
	{	LogError(MSG_TOO_MANY_ARGS__d, MaxArgs());
	}
	return va;
}



/*****************************************************************************
* *** SetArgs ***
*
*  DESCRIPTION:
*	Sets up ev_vsprintf to use the supplied externally generated argument
*	list rather than building one directly on the ev_vsprintf object.
*****************************************************************************/
void ev_vsprintf::SetArgs(const VArgList& Args)
{	VArgList* pal = static_cast<VArgList*>(this);	// convert to base pointer
	*pal = Args;
	if (VArgList::IsError()) { LogError(MSG_BAD_ARGLIST); }
}



/*****************************************************************************
* *** ConvSiteStatusMode ***
*
*  DESCRIPTION:
*	Converts an ASCII char into one of the Site Status Check Mode codes:
*	L=Loaded, S=Selected, E=Enabled A=Active, '-'=Default, anything else is
*	an error.
*****************************************************************************/
SiteStatus_t ev_vsprintf::ConvSiteStatusMode(char Mode, SiteStatus_t Default)
{
	switch (Mode)
	{
		case 'L': return SITE_LOADED; 
		case 'S': return SITE_SELECTED; 
		case 'E': return SITE_ENABLED; 
		case 'A': return SITE_ACTIVE; 
		case '-': return Default;	// leave as is 
		default:  return Default;
	}
}



/*****************************************************************************
* *** DebugDump ***
*****************************************************************************/
void ev_vsprintf::DebugDump(FILE *fout, int indent)
{
	fprintf(fout, "%sBegin  DebugDump of ev_vsprintf: this=%08x\n", Indent(indent), this );
	fprintf(fout, "%sTest Object Name: %s\n\n", Indent(indent), EV_NS(evc_RunTime::GetTestObjectName()) );
	if (this)
	{
		fprintf(fout, "%sSiteStatusChkMode: %d\n", Indent(indent+1), SiteStatusChkMode );
		fprintf(fout, "%sSiteStatusChkNormMode: %d\n", Indent(indent+1), GetSiteStatusChkNormMode() );
		fprintf(fout, "%sSiteStatusChkEnabMode: %d\n", Indent(indent+1), GetSiteStatusChkEnabMode() );
		fprintf(fout, "%sDestroyOutBuf: %s\n", Indent(indent+1), BooleanStr(DestroyOutBuf) );
		fprintf(fout, "%spszOutBuf: \"%s\"\n", Indent(indent+1), EV_NS(pszOutBuf) );
		fprintf(fout, "%spszErrMsgBuf: \"%s\"\n", Indent(indent+1), EV_NS(pszErrMsgBuf) );
		fprintf(fout, "%spchOut: \"%s\"\n", Indent(indent+1), EV_NS(pchOut) );
		fprintf(fout, "%spszFormat: \"%s\"\n", Indent(indent+1), EV_NS(pszFormat) );
		fprintf(fout, "%sOutBufCapacity: %u, OutBufLen: %u\n", Indent(indent+1), OutBufCapacity, OutBufLen);
		fprintf(fout, "%sErrArgOffset: %d\n", Indent(indent+1), ErrArgOffset);
		fprintf(fout, "%sError: %s\n", Indent(indent+1), BooleanStr(Error) );
		fprintf(fout, "%sPrintEnabled: %s\n", Indent(indent+1), BooleanStr(PrintEnabled) );
		fprintf(fout, "%sPrintEnabledDL: %s\n", Indent(indent+1), BooleanStr(PrintEnabledDL) );
		fprintf(fout, "%sPrintEnabledPF: %s\n", Indent(indent+1), BooleanStr(PrintEnabledPF) );
		fprintf(fout, "%spszUserConfig: %s\n", Indent(indent+1), EV_NS(pszUserConfig) );
		fprintf(fout, "%sSymBuf: %s\n", Indent(indent+1), EV_NS(SymBuf) );

		fprintf(fout, "%sDebugDump for argument list\n", Indent(indent+1));
		VArgList::DebugDump(fout, indent+2);
	}
	fprintf(fout, "%sEnd of DebugDump of ev_vsprintf\n", Indent(indent) );
}



/*****************************************************************************
* *** BaseSymbolStrings ***
*
*  DESCRIPTION:
*	Helper function for GetSpecialStr().
*****************************************************************************/
const char* ev_vsprintf::GetBaseSymStr(BaseSymbol* pbase, char Specifier, const char* NotAvail, const char* NotSet)
{
	if (!pbase) { return NotAvail; }
	const char* str;
	switch (Specifier)
	{
		case 'N': str = pbase->GetName(); break;
		case 'C': str = pbase->GetComment(); break;
		case 'F': str = pbase->GetFullName(); break;
		case 'p': str = pbase->GetAioPathName(); break;
		case 'f': str = pbase->GetAioFileName(); break;
		case 'V':
		{	if (!str) { return NotAvail; }
			int n = snprintf(SymBuf, SYMBUF_SIZE, "%d.%d", pbase->GetMajorRev(), pbase->GetMinorRev());
			return (n > 0 && n < SYMBUF_SIZE) ? SymBuf : NotAvail;
		}
		default:
			return NotAvail;
	}

	return str ? str : NotSet;
}



/*****************************************************************************
* *** MakeIntString ***
*
*  DESCRIPTION:
*	Helper function for GetSpecialStr().
*****************************************************************************/
const char* ev_vsprintf::MakeIntString(int value)
{
	int n = snprintf(SymBuf, SYMBUF_SIZE, "%d", value);
	return (n > 0 && n < SYMBUF_SIZE) ? SymBuf : "???";
}



/*****************************************************************************
* *** GetSpecialStr ***
*
*  DESCRIPTION:
*	Returns the enVision string requested by Specifier.
*
*  RETURNS:
*	ASCIIZ pointer to string requested; also:
*		NULL if specifier unrecognized.
*		NotAvail string if object needed to look up string is out of context.
*		NotSet string if it is anonymous.
*
*	This should have a better (faster) lookup method (binary, ev_Enum etc.)
*****************************************************************************/
const char* ev_vsprintf::GetSpecialStr(const char* Specifier,
						  ev_SiteNumber site,
						  const char* NotAvail,
						  const char* NotSet)
{
	const char	*pszOut = 0;

	ASSERT(Specifier != 0);

	if (*Specifier == '\0')	// null str if accessing string var when site inactive
	{	return "";
	}

	// MAGIC number alert in several places
	else if (strmatch(Specifier, "MFR"))	// MF Row being executed
	{	int row = evc_RunTime::GetActiveMicroFlowRow();
		return (row >= 0) ? MakeIntString(row) : NotAvail;
	}

	else if (strmatch(Specifier, "MF"))	// active MicroFlow
	{	EVO_MicroFlow* pmf = EV_CURTP->GetActiveMicroFlow();
		return GetBaseSymStr(pmf, Specifier[2], NotAvail, NotSet);
	}

	else if (strmatch(Specifier, "FL"))	// Active (New) Flow
	{	BaseSymbol *pbase = EV_CURTP->GetActiveNewFlow();
		return GetBaseSymStr(pbase, Specifier[2], NotAvail, NotSet);
	}

	else if (strmatch(Specifier, "AT"))	// Active Test
	{	BaseSymbol *pbase = EV_CURTP->GetActiveTest();
		return GetBaseSymStr(pbase, Specifier[2], NotAvail, NotSet);
	}

	else if (strmatch(Specifier, "PS"))	// active Pattern Sequence
	{	EVO_PSeq* pps = EV_CURTP->GetActivePSeq();
		return GetBaseSymStr(pps, Specifier[2], NotAvail, NotSet);
	}

	else if (strmatch(Specifier, "EI"))	// active External Interface
	{	BaseSymbol *pbase = EV_CURTP->GetActiveExtIntf();
		return GetBaseSymStr(pbase, Specifier[2], NotAvail, NotSet);
	}

	else if (strmatch(Specifier, "TR"))	// active Trigger
	{	BaseSymbol *pbase = EV_CURTP->GetActiveTrigger();
		return GetBaseSymStr(pbase, Specifier[2], NotAvail, NotSet);
	}

	else if (strmatch(Specifier, "BM"))	// active Bin Map
	{	BaseSymbol *pbase = EV_CURTP->GetActiveBinMap();
		return GetBaseSymStr(pbase, Specifier[2], NotAvail, NotSet);
	}

	else if (strmatch(Specifier, "WM"))	// active Wafer Map
	{	BaseSymbol *pbase = EV_CURTP->GetActiveWaferMap();
		return GetBaseSymStr(pbase, Specifier[2], NotAvail, NotSet);
	}

	else if (strmatch(Specifier, "LB") ||	// active Adapter/Load Board
	         strmatch(Specifier, "AB"))
	{	BaseSymbol *pbase = EV_CURTP->GetActiveLoadboard();
		return GetBaseSymStr(pbase, Specifier[2], NotAvail, NotSet);
	}

	else if (strmatch(Specifier, "FN"))	// Flow Node
	{	EVO_FlowNode* pnode = EV_CURTP->GetActiveEVOFlowNode();
		if (pnode)
		{
			switch (Specifier[2])
			{
				case 'E': return MakeIntString(pnode->GetPortSelect(site));
				case 'I': return MakeIntString(pnode->GetInstanceIndex());
				case 'P': return MakeIntString(pnode->GetPortNumber());
				case 'R':
					if (Specifier[3] == '\0') { return MakeIntString(pnode->GetSubFlowRunNumber()); }
					return MakeIntString(pnode->GetLocalRunNumber(atoi(&Specifier[3])));
				case 'S': return MakeIntString(pnode->GetState());
				case 'T': return MakeIntString(pnode->GetTraverseCount(atoi(&Specifier[3])));
				case 's': return MakeIntString(pnode->GetNextStateBySite(site));
				case 'r': return MakeIntString(pnode->GetNextStateByPort(atoi(&Specifier[3])));
				default:  return GetBaseSymStr(pnode, Specifier[2], NotAvail, NotSet);
			}
		}
		else { return NotAvail; }
	}

	else if (strmatch(Specifier, "OBJ"))	// current Execute Object name
	{	EVO_FlowNode	*p2 = 0, *pnode = EV_CURTP->GetActiveEVOFlowNode();
		if (pnode)
		{
			switch (Specifier[3])
			{	case '\0': p2 = pnode; break; // "OBJ"
				case '+' : p2 = pnode->GetChild(atoi(&Specifier[4])); break; // "OBJ+n"
				case '-' : p2 = pnode->GetParent(atoi(&Specifier[4])); break; // "OBJ-n"
    			case 'X' :
				{	int state = pnode->GetNextStateBySite(site);
    				p2 = (state >= 0) ? pnode->GetFlowNode(state) : 0; break;
				}
				default  : return 0;
			}
		}
		pszOut = (p2 != 0) ? p2->GetExecuteObjName() : NotAvail;
	}

	else if (strmatch(Specifier, "TON"))	// Test Object name
	{	pszOut = evc_RunTime::GetTestObjectName();
	}

	else if (strmatch(Specifier, "CLT"))	// Test Column Title
	{	int column;
 		if (Specifier[3] == '\0')
    	{	column = ev_RunTime.GetTMColumn(); // use current column
		}
		else
		{	column = atoi(&Specifier[3]);
		}
		pszOut = (column >= 0) ? evc_RunTime::GetTestColTitle(column) : NotSet;
	}
	else if (strmatch(Specifier, "CLI"))
	{	pszOut = MakeIntString(ev_RunTime.GetTMColumn());
	}

	else if (strmatch(Specifier, "PT"))	// active pattern Thread
	{
		EVO_PSeq* pps = EV_CURTP->GetActivePSeq();
		if (pps)
		{	if (Specifier[2] == 'N') 		// Thread Name
			{	pszOut = pps->GetThreadName(pps->GetActiveThreadIndex());
			}
			else if (Specifier[2] == 'I')	// Index
			{	int index = pps->GetActiveThreadIndex();
				pszOut = (index > 0) ? MakeIntString(index) : NotAvail;
			}
			else { return 0; }
		}
		else { return NotAvail; }
	}

	else if (strmatch(Specifier, "USR"))	// User
	{	pszOut = EV_CURTP->GetUser();
	}
	else if (strmatch(Specifier, "OPR"))	// Operator
	{	pszOut = EV_CURTP->GetOperator();
	}
	else if (strmatch(Specifier, "DIR"))	// Directory
	{	zstr	dir(EV_CURTP->GetDir());
		*(strrchr(dir.ptr(), '/')+1) = '\0';	// replace char after last '/' with NUL
		pszOut = EV_Buffer::Submit(dir.str());
	}
	else if (strmatch(Specifier, "TPP"))	// full Path name of current test program
	{	pszOut = EV_CURTP->GetDir();
	}
	else if (strmatch(Specifier, "TPF"))	// Test Program Filename
	{	zstr	dir(EV_CURTP->GetDir());
		pszOut = EV_Buffer::Submit(strrchr(dir.ptr(), '/')+1);
	}
	else if (strmatch(Specifier, "TPN"))	// current Test Program name
	{	pszOut = EV_CURTP->GetProgName();
	}
	else if (strmatch(Specifier, "TPH"))	// Test Program Header
	{	pszOut = EV_CURTP->GetTPHeader();
	}
	else if (strmatch(Specifier, "TPC"))	// Test Program Comment
	{	pszOut = EV_CURTP->GetTPComment();
	}
	else if (strmatch(Specifier, "TPI"))	// current Test Program number (Index)
	{	pszOut = MakeIntString(EV_CURTP->GetProgNumber());
	}
	else if (strmatch(Specifier, "DLH"))	// Datalog Header
	{	pszOut = EV_CURTP->GetDlgHeader();
	}
	else if (strmatch(Specifier, "DLC"))	// Datalog Comment
	{	pszOut = EV_CURTP->GetDlgComment();
	}
	else if (strmatch(Specifier, "SMH"))	// Summary Header
	{	pszOut = EV_CURTP->GetSumHeader();
	}
	else if (strmatch(Specifier, "SMC"))	// Summary Comment
	{	pszOut = EV_CURTP->GetSumComment();
	}
	else if (strmatch(Specifier, "INH"))	// Init Header
	{	pszOut = EV_CURTP->GetInitHeader();
	}
	else if (strmatch(Specifier, "INC"))	// Init Comment
	{	pszOut = EV_CURTP->GetInitComment();
	}
	else if (strmatch(Specifier, "THD"))	// Test Head
	{	pszOut = MakeIntString(evc_RunTime::GetTestHead());
	}

	// lot status
	else if (strmatch(Specifier, "DEV+"))
	{	pszOut = EV_CURTP->GetNextDevice();
	}
	else if (strmatch(Specifier, "DEV"))	// Device
	{	pszOut = EV_CURTP->GetDevice();
	}
	else if (strmatch(Specifier, "LOT+"))
	{	pszOut = EV_CURTP->GetNextLotId();
	}
	else if (strmatch(Specifier, "LOT"))
	{	pszOut = EV_CURTP->GetLotId();
	}
	else if (strmatch(Specifier, "SLT+"))
	{	pszOut = EV_CURTP->GetNextSublotId();
	}
	else if (strmatch(Specifier, "SLT"))
	{	pszOut = EV_CURTP->GetSublotId();
	}
	else if (strmatch(Specifier, "LDS"))
	{	pszOut = EV_CURTP->GetLotDesc();
	}
	else if (strmatch(Specifier, "PRD"))
	{	pszOut = EV_CURTP->GetProdId();
	}
	else if (strmatch(Specifier, "FAB+"))
	{	pszOut = EV_CURTP->GetNextFabId();
	}
	else if (strmatch(Specifier, "FAB"))
	{	pszOut = EV_CURTP->GetFabId();
	}
	else if (strmatch(Specifier, "WAF+"))
	{	pszOut = EV_CURTP->GetNextWaferId();
	}
	else if (strmatch(Specifier, "WAF"))
	{	pszOut = EV_CURTP->GetWaferId();
	}
	else if (strmatch(Specifier, "PHI"))	// prober/handler ID
	{	pszOut = EV_CURTP->GetPHId();
	}
	else if (strmatch(Specifier, "OPT"))
	{	pszOut = EV_CURTP->GetOpTime();
	}
	else if (strmatch(Specifier, "SHF"))
	{	pszOut = EV_CURTP->GetShift();
	}

	else if (strmatch(Specifier, "TYP"))
	{	pszOut = EV_CURTP->GetTesterType();
	}
	else if (strmatch(Specifier, "TPR"))
	{	pszOut = EV_CURTP->GetPrintTP();
	}
	else if (strmatch(Specifier, "PWR"))
	{	pszOut = BooleanStr(EV_CURTP->GetPower());
	}
	else if (strmatch(Specifier, "TMN"))	// Test Method Name
	{	ev_TM_BaseContext *pTMCtx = EVt_TM_GetContext();
		pszOut = pTMCtx->TMName;
	}
	else if (strmatch(Specifier, "TMF"))	// Test Method File
	{	ev_TM_BaseContext *pTMCtx = EVt_TM_GetContext();
		pszOut = pTMCtx->FileName;
	}
	else if (strmatch(Specifier, "TID"))
	{	pszOut = EV_CURTP->GetTestId();
	}
	else if (strmatch(Specifier, "IMJ"))
	{	pszOut = EV_CURTP->GetMajorId();
	}
	else if (strmatch(Specifier, "IMN"))
	{	pszOut = EV_CURTP->GetMinorId();
	}
	else if (strmatch(Specifier, "CCS"))
	{	pszOut = EV_CURTP->GetConcatString();
	}
	else if (strmatch(Specifier, "PIN"))
	{	evc_Pgid pg = evc_RunTime::GetPatternPins();
		pszOut = pg.GetName();
	}

	// misc numeric
	else if (strmatch(Specifier, "RMJ")) // 2003-09-23 use active flow node since TestProg::GetMajorRev does not exist in R11.0.1
	{	EVO_FlowNode* pnode = EV_CURTP->GetActiveEVOFlowNode();
		pszOut = (pnode) ? MakeIntString(pnode->GetMajorRev()) : NotAvail;
	}
	else if (strmatch(Specifier, "RMN")) // 2003-09-23 use active flow node since TestProg::GetMinorRev does not exist in R11.0.1
	{	EVO_FlowNode* pnode = EV_CURTP->GetActiveEVOFlowNode();
		pszOut = (pnode) ? MakeIntString(pnode->GetMinorRev()) : NotAvail;
	}
	else if (strmatch(Specifier, "TOP"))	// Total Passed
	{	pszOut = MakeIntString(EV_CURTP->GetTotalPass(ev_AllSites));
	}
	else if (strmatch(Specifier, "TOF"))	// Total Failed
	{	pszOut = MakeIntString(EV_CURTP->GetTotalFail(ev_AllSites));
	}
	else if (strmatch(Specifier, "TOT"))	// Total Tested
	{	pszOut = MakeIntString(EV_CURTP->GetTotalPass(ev_AllSites)+EV_CURTP->GetTotalFail(ev_AllSites));
	}
	// misc numeric - site dependent
	else if (strmatch(Specifier, "TSP"))	// Total per-Site Passed
	{	pszOut = MakeIntString(EV_CURTP->GetTotalPass(site));
	}
	else if (strmatch(Specifier, "TSF"))	// Total per-Site Failed
	{	pszOut = MakeIntString(EV_CURTP->GetTotalFail(site));
	}
	else if (strmatch(Specifier, "TST"))	// Total per-Site Tested
	{	pszOut = MakeIntString(EV_CURTP->GetTotalPass(site)+EV_CURTP->GetTotalFail(site));
	}
	else if (strmatch(Specifier, "WCX"))
	{	pszOut = MakeIntString(EV_CURTP->GetWaferXCoord(site));
	}
	else if (strmatch(Specifier, "WCY"))
	{	pszOut = MakeIntString(EV_CURTP->GetWaferYCoord(site));
	}

	else if (strmatch(Specifier, "TI"))
	{	EVO_FlowNode* pnode = EV_CURTP->GetActiveEVOFlowNode();
    	if (pnode)
		{	Expr* pex;
			switch (Specifier[2])
			{	case 'E': pex = pnode->GetLastExecTimeExpr(); break;
    			case 'C': pex = pnode->GetCumulativeTimeExpr(); break;
				default : return 0;
			}
			pszOut = pex != 0 ? pex->GetValue(NATURAL_FORMAT, 0, site) : NotSet;
		}
		else { pszOut = NotAvail; }
	}
	
	else if (strmatch(Specifier, "TSN"))
	{	pszOut = EV_CURTP->GetTsName();
	}
	else if (strmatch(Specifier, "TCN"))	// Tester Controller Name
	{	pszOut = EV_CURTP->GetTcName();
	}

	else { return 0; }	// unreconized specifier

	return pszOut != 0 ? pszOut : NotSet;
}



const char* ev_vsprintf::CompileDate()
{
	return __DATE__ " " __TIME__;
}



/////////////////////////////////////////////////////////////////////////////////
//			CLASS FUNCTIONS: VArg
/////////////////////////////////////////////////////////////////////////////////


/*****************************************************************************
* *** DataStr ***
*	Returns a string representation of variable regardless of type.
*****************************************************************************/
const char* VArg::DataStr(char* buf, size_t buf_len) const
{
	switch (GetType())
	{
		case VArg::VAR_UNUSED:
			return "?";
		case VArg::VAR_CHAR:
			buf[0] = GetChar(); buf[1] = '\0';
			return buf;
		case VArg::VAR_INT:
			snprintf(buf, buf_len, "%d", GetInt());
			return buf;
		case VArg::VAR_LONG:
			snprintf(buf, buf_len, "%ld", GetLong());
			return buf;
		case VArg::VAR_FLOAT:
			snprintf(buf, buf_len, "%G", GetFloat());
			return buf;
		case VArg::VAR_STRING:
			return GetString();
		case VArg::VAR_EXPR:
			return GetExpr()->GetString();
		case VArg::VAR_ZSTR:
			return GetZStr()->c_str();
		default:
			EV_ASSERT2(0, "Internal error: undefined VArg type in %s at %d", __FILE__, __LINE__);
			return "";
	}
}



/////////////////////////////////////////////////////////////////////////////////
//			CLASS FUNCTIONS: VArgList
/////////////////////////////////////////////////////////////////////////////////


/*****************************************************************************
* *** ArgAt ***
*
*  DESCRIPTION:
*	Gets specified arg in the list.
*****************************************************************************/
VArg& VArgList::ArgAt(int i)
{
	if (i < Alloc)
	{	return pArgArray[i];
	}
	else // set error, return dummy
	{	Error = TRUE;
		return DummyArg;
	}
}



/*****************************************************************************
* *** NewArg ***
*
*  DESCRIPTION:
*	Gets next unused arg in the list or grows the array if needed.
*****************************************************************************/
VArg& VArgList::NewArg()
{
	if (nArgs >= Alloc)
	{	VArg* pArgArrayOld = pArgArray;
		Alloc += ARGS_ALLOC_SIZE;
		pArgArray = new VArg[Alloc];
		for (int i=0; i < nArgs; i++) { pArgArray[i] = pArgArrayOld[i]; }
		delete[] pArgArrayOld;
	}
	return pArgArray[nArgs++];
}



/*****************************************************************************
* *** GetArgAgain ***
*
*  DESCRIPTION:
*	Gets the last previously gotten arg in the list.
*****************************************************************************/
const VArg&	VArgList::GetArgAgain()
{
	ASSERT(Index > 0);
	return pArgArray[Index-1];
}


// assignment operator
VArgList&	VArgList::operator=(const VArgList& al)
{
	if (this != &al)
	{
		delete[] pArgArray;
		Copy(al);
	}
	return *this;
}


// add to operator
VArgList&	VArgList::operator+=(const VArgList& al)
{
	if (this != &al)
	{
		for (int i=0; i < al.NumArgs(); i++)
		{	NewArg() = al[i];
		}
	}
	return *this;
}


// used by copy constructor/assignment oper
void VArgList::Copy(const VArgList& al)
{
	Index     = al.Index;
	Alloc	  = al.Alloc;
	IndexMark = al.IndexMark;
	nArgs     = al.nArgs;
	Error     = al.Error;
	pArgArray = new VArg[al.Alloc];
	for (int i=0; i<al.nArgs; i++) { pArgArray[i] = al.pArgArray[i]; }
}



/*****************************************************************************
* *** DebugDump ***
*****************************************************************************/
void VArgList::DebugDump(FILE *fout, int indent)
{
	fprintf(fout, "%sBegin  DebugDump of VArgList: this=%08x\n", Indent(indent), this );
	fprintf(fout, "%sTest Object Name: %s\n\n", Indent(indent), EV_NS(evc_RunTime::GetTestObjectName()) );
	if (this)
	{
		fprintf(fout, "%sArguments: Max: %d, Used: %d, Current %d\n", Indent(indent+1),
			MaxArgs(), NumArgs(), ArgNum() );
		fprintf(fout, "%sError: %s\n", Indent(indent+1), BooleanStr(IsError()) );
		// print out all args
		char buf[BUFSIZ];
		for (int i=0; i<NumArgs(); i++)
		{ 
			fprintf(fout, "%sArgument: %d\n", Indent(indent+2), i);
			fprintf(fout, "%sType: %s; Data: \"%s\"\n", Indent(indent+3),
				pArgArray[i].TypeStr(), pArgArray[i].DataStr(buf, BUFSIZ) );
		}
	}
	fprintf(fout, "%sEnd of DebugDump of VArgList\n", Indent(indent) );
}



/////////////////////////////////////////////////////////////////////////////////
//			GLOBAL FUNCTIONS
/////////////////////////////////////////////////////////////////////////////////


/*****************************************************************************
* *** Site Availability Routines ***
*
*****************************************************************************/
boolean IsSiteAvailable(ev_SiteNumber site, SiteStatus_t mode)
{
	if (site == ev_NoSite) { return FALSE; }

	ev_SiteInfo info;
	switch (mode)
	{
		case SITE_LOADED  : info = EV_CURTP->GetLoadedSites();   break;
		case SITE_SELECTED: info = EV_CURTP->GetSelectedSites(); break;
		case SITE_ENABLED : info = EV_CURTP->GetEnabledSites();  break;
		case SITE_ACTIVE  : info = EV_CURTP->GetActiveSites();   break;
		default : return FALSE;
	}
	// There is a better way but its esoteric & possibly subject to change.
	ev_SiteIterator EVs_Iter(info);
	for (ev_SiteNumber EVs_site = EVs_Iter.Start(); !EVs_Iter.Done(); EVs_site = EVs_Iter.Next())
	{	if (site == EVs_site) { return TRUE; }
	}
	return FALSE;
}

// Get available site; if the specified site is available then it is returned;
// if not the next available site is returned; if no more, returns ev_NoSite.
// Specifying site = 0 or 1 will get the first available site.
// Does not get unloaded sites.
ev_SiteNumber GetAvailableSite(ev_SiteNumber site, SiteStatus_t mode)
{
	ev_SiteIterator EVs_Iter(EV_CURTP->GetLoadedSites());
	for (ev_SiteNumber NewSite = EVs_Iter.Start(); !EVs_Iter.Done(); NewSite = EVs_Iter.Next())
	{	if (NewSite >= site)
		{	if (IsSiteAvailable(NewSite, mode)) { return NewSite; }
		}
	}
	return ev_NoSite;
}



/*                                     ////
                                      |. .|
                                     <| ^ |>
                                     (  -  )
                               ooo   -------   ooo
********************************************************************************/
