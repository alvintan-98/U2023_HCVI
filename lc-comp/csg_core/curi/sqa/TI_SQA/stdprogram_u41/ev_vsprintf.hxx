 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : ev_vsprintf.hxx                
        VERSION NO.     : 1.3
        FILE CREATED    : 11/29/12 14:31:36
        PREVIOUS DELTA  : 09/04/08 11:42:03
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.ev_vsprintf.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  ev_vsprintf.hxx                  ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     05/08/05    First release of ev_vsprintf         ***/
/***  dvo   1.2     04/13/07    Updates from LTX                     ***/
/***  dvo   1.3     09/04/08    Changes for R15.2.0 compatibility    ***/
/***                                                                 ***/
/***********************************************************************/

/*****************************************************************************************

  Module : ev_vsprintf.hxx
  Purpose: include file for ev_vsprintf

  History:
	1999.03.15  Michael Holman
		- Original
	2000.04.07  Michael Holman
		- Use debug_goodies module: Rename assertion macros from _ASSERT_ to ASSERT.
		- Added VArgList as an arg type.
		- Use templates for VArgList operators.
	2004.08.17  Michael Holman
		- Move VArgList::StartArgs & InitArgs bodies to cxx due to inlining problem
		  with SC6.2.
		- Add std function name c_str() to ev_vsprintf.

MULTI-SITE EXAMPLES:
Specify/display site:
	format/args: "Vex for site 1%1S is %f V, site 2%2S is %f V\n", Expr:Vex, Expr:Vex
	output: "Vex for site 1 is 2.345678 V, site 2 is 2.654321 V"

	format/args: "values for site %*S%D are:%5.2fV %5.2mA, %7.4fV\n", Expr:.Iterator, Expr:Vout, Expr:Idd, Expr:Vxy
	output (Iterator = 1):	"values for site 1 are: 2.55V, 3.86mA, 1.2354V"
	output (Iterator = 2):	"values for site 2 are: 2.53V, 3.74mA, 1.2156V"

Ignore inactive sites: (%+I print if active, %-I print if inactive, %I normal)
	format/args: "Vex for site 1%1S%+I is %4.2f V%-Iinactive %I, site 2%2S%+I is %4.2f V%-Iinactive\n", Expr:Vex, Expr:Vex
	output (both active):	"Vex for site 1 is 2.34 V, site 2 is 2.65 V"
	output (site 1 active):	"Vex for site 1 is 2.34 V, site 2 inactive"
	output (site 2 active):	"Vex for site 1 inactive , site 2 is 2.65 V"

MultiPrint: (%M starts multiprint section, next %M ends)
	format/args: "Vex for%M site %D is %4.2fV%M and that's not bad!\n", Expr:Vex
	output: "Vex for site 1 is 2.34V site 2 is 2.65V and that's not bad!"

MultiPrint ignoring inactive sites
	format/args: "header\n%MSite %D: %+IVex = %4.2fV%-Iinactive   %I, always prints\n%Mfooter\n", Expr:Vex
	output (both active):	"header"
							"Site 1: Vex = 2.34V, always prints"
							"Site 2: Vex = 2.65V, always prints"
							"footer"

	output (site 2 active): "header"
							"Site 1: inactive   , always prints"
							"Site 2: Vex = 2.65V, always prints"
							"footer"

*****************************************************************************************/

#ifndef EV_VSPRINTF_HXX 
#define EV_VSPRINTF_HXX 

#include <tm_globals.hxx>
#include "debug_goodies.hxx"
#include "zstr.hxx"
//#include <Multisite.hxx> // for ev_SiteNumber etc.

#ifndef __DATE__
#define __DATE__ "NoDate"
#endif
#ifndef __TIME__
#define __TIME__ "NoTime"
#endif

// assert that uses stringize operator so that message displays the condition that failed.
#ifndef ASSERT
#	define ASSERT(b) EV_ASSERT3((b), "Assertion: \"%s\" failed in %s at %d", #b, __FILE__, __LINE__)
#endif

//namespace ev_VarArgs
//{

/////////////////////////////////////////////////////////////////////////////////
//			NON-CLASS FUNCTIONS
/////////////////////////////////////////////////////////////////////////////////


/*****************************************************************************
* *** Site Availability Routines ***
*
*****************************************************************************/
enum SiteStatus_t
{
	SITE_LOADED,
	SITE_SELECTED,
	SITE_ENABLED,
	SITE_ACTIVE
};

boolean			IsSiteAvailable(ev_SiteNumber site, SiteStatus_t mode);
ev_SiteNumber	GetAvailableSite(ev_SiteNumber site, SiteStatus_t mode);

inline ev_SiteNumber GetFirstAvailableSite(SiteStatus_t mode)
{	return GetAvailableSite(1, mode);
}

inline ev_SiteNumber GetNextAvailableSite(ev_SiteNumber OldSite, SiteStatus_t mode)
{	return GetAvailableSite(OldSite+1, mode);
}


/////////////////////////////////////////////////////////////////////////////////
//			DATA
/////////////////////////////////////////////////////////////////////////////////

// this must coincide with the VArg::ArgType enum.
static const char* VArgTypeStrings[] =
{
	"UNUSED",
	"CHAR",
	"INT",
	"LONG",
	"FLOAT",
	"STRING",
	"EXPR",
	"ZSTR",
	"VALIST"
};


 
/////////////////////////////////////////////////////////////////////////////////
//			CLASS DEFINITIONS
/////////////////////////////////////////////////////////////////////////////////

class VArgList; // forward reference

/*****************************************************************************
* *** VArg ***
*
*  DESCRIPTION:
*	Container to implement type-safe variable argument lists.
*	An instance of this class is the sizeof(int)+sizeof(double).
*	Since this is just a method of referencing variables for argument lists
*	it does not destroy any objects pointed to (i.e. string, Expr etc.). So
*	do not destroy your only pointer to objects passed to this class.
*	This could probably be implemented as an abstract base with derivatives
*	but its not as simple as it looks, would not be of that much benefit, and
*	finally, it works as it is!
*****************************************************************************/
class VArg
{
public:
	enum ArgType
	{
		VAR_UNUSED,
		VAR_CHAR,
		VAR_INT,
		VAR_LONG,
		VAR_FLOAT,
		VAR_STRING,
		VAR_EXPR,
		VAR_ZSTR,
		VAR_VALIST
	};

				VArg()				          { type = VAR_UNUSED; }
				VArg(char a)  	  	          { c=a;   type=VAR_CHAR; }
				VArg(int a)		  	          { i=a;   type=VAR_INT; }
				VArg(long a)  	  	          { l=a;   type=VAR_LONG; }
				VArg(double a)	  	          { f=a;   type=VAR_FLOAT; }
				VArg(const char* a)           { s=a;   type=VAR_STRING; }
				VArg(const Expr* a)           { pe=a;  type=VAR_EXPR; }
				VArg(const zstr* a)           { pz=a;  type=VAR_ZSTR; }
				VArg(const VArgList* a)       { pal=a; type=VAR_VALIST; }

	VArg&		operator= (char a)            { c=a;   type=VAR_CHAR;   return *this; }
	VArg&		operator= (int a)             { i=a;   type=VAR_INT;    return *this; }
	VArg&		operator= (long a)            { l=a;   type=VAR_LONG;   return *this; }
	VArg&		operator= (double a)          { f=a;   type=VAR_FLOAT;  return *this; }
	VArg&		operator= (const char* a)     { s=a;   type=VAR_STRING; return *this; }
	VArg&		operator= (const Expr* a)     { pe=a;  type=VAR_EXPR;   return *this; }
	VArg&		operator= (const zstr* a)     { pz=a;  type=VAR_ZSTR;   return *this; }
	VArg&		operator= (const VArgList* a) { pal=a; type=VAR_VALIST; return *this; }

	void 		SetType(ArgType t)            { type = t; }

	boolean		IsType(ArgType t) const       { return boolean(type == t); }
	ArgType 	GetType()   const { return type; }
	const char*	TypeStr()   const { return VArgTypeStrings[type]; }
	const char*	DataStr(char* buf, size_t buf_len) const; // Returns a string representation of variable regardless of type.
	boolean		IsDefined() const { return boolean(type != VAR_UNUSED); }

	char		GetChar()   const { ASSERT(IsType(VAR_CHAR));   return c; }
	int			GetInt()    const { ASSERT(IsType(VAR_INT));    return i; }
	long		GetLong()   const { ASSERT(IsType(VAR_LONG));   return l; }
	double		GetFloat()  const { ASSERT(IsType(VAR_FLOAT));  return f; }
	const char*	GetString() const { ASSERT(IsType(VAR_STRING)); return s; }
	const Expr*	GetExpr()   const { ASSERT(IsType(VAR_EXPR));   return pe; }
	const zstr*	GetZStr()   const { ASSERT(IsType(VAR_ZSTR));   return pz; }
	const VArgList*	GetVArgList() const { ASSERT(IsType(VAR_VALIST));   return pal; }

	operator char()         const { return GetChar(); }
	operator int()          const { return GetInt(); }
	operator long()         const { return GetLong(); }
	operator double()       const { return GetFloat(); }
	operator const char*()  const { return GetString(); }
	operator const Expr*()  const { return GetExpr(); }
	operator const zstr*()  const { return GetZStr(); }
	operator const VArgList*() const { return GetVArgList(); }

private:
	ArgType 	type;
	union // anonymous for better access syntax
	{
		char			c;
		int 			i;
		long 			l;
		double			f;
		const char*		s;
		const Expr*		pe;
		const zstr*		pz;
		const VArgList*	pal;
	};
};



/////////////////////////////////////////////////////////////////////////////////
//			TEMPLATES
/////////////////////////////////////////////////////////////////////////////////


template<class T> VArg MakeVArg(T t)
{	VArg a = t;
	return a;
}



/*****************************************************************************
* *** VArgList ***
*
*  DESCRIPTION:
*	Implements type-safe variable argument lists.
*	Note that the interators are for getting arguments once they are defined
*	but not for adding args. To add (i.e. build the list) use AddArg() and
*	possibly ResetArgs() to reuse the list object for a new set of args.
*****************************************************************************/
class VArgList
{
public:
	enum	{ ARGS_ALLOC_SIZE = 40};	// default number-of-args allocation increment

				VArgList(int alloc = ARGS_ALLOC_SIZE) { InitArgs(alloc); }
				~VArgList() { delete[] pArgArray; }
				VArgList(const VArgList& al) { Copy(al); }	// copy
	VArgList&	operator=  (const VArgList& al);			// assingment
	VArgList&	operator+= (const VArgList& al);

	// Modifiers
	void		ResetArgs() 	// to start over and define a new arg list
				{	if (nArgs>0) { delete[] pArgArray; InitArgs(MaxArgs()); }
					else { StartArgs(); }
				}

// V4.2 of Sun compiler does not support templates as members!
//	template<class T> VArgList&	operator=  (T t)  	{ ResetArgs(); NewArg() = t; return *this; }
//	template<class T> void	AddArg(T t) 			{ NewArg() = t; }
//	template<class T> VArgList&	operator+= (T t)  	{ NewArg() = t; return *this; }
	VArgList&	operator=  (VArg a)        { ResetArgs(); NewArg() = a; return *this; }
	VArgList&	operator=  (char a)        { ResetArgs(); NewArg() = a; return *this; }
	VArgList&	operator=  (int a)         { ResetArgs(); NewArg() = a; return *this; }
	VArgList&	operator=  (long a)        { ResetArgs(); NewArg() = a; return *this; }
	VArgList&	operator=  (double a)      { ResetArgs(); NewArg() = a; return *this; }
	VArgList&	operator=  (const char* a) { ResetArgs(); NewArg() = a; return *this; }
	VArgList&	operator=  (const Expr* a) { ResetArgs(); NewArg() = a; return *this; }
	VArgList&	operator=  (const zstr* a) { ResetArgs(); NewArg() = a; return *this; }
	VArgList&	operator=  (const VArgList* a)  { ResetArgs(); NewArg() = a; return *this; }

	// Inspectors
	int 		NumArgs()    const { return nArgs; }	// how many used
	int 		MaxArgs()    const { return Alloc; }	// max allowed before (another) auto grow
	int 		ArgNum()     const { return Index; } 	// tells how many gotten
	boolean 	IsError()    const { return Error; }	// duh!
	virtual void	DebugDump(FILE *fout = stderr, int indent = 0);

	// Iterators
	VArg&		NewArg();			// to add args
	virtual VArg&	ArgAt(int i);	// with bounds check
	virtual const VArg&	GetArg() { return ArgAt(Index++); } // get next arg from the list
	const VArg&	GetArgAgain();		// to have another look at the last arg
	VArg&		operator[] (int i)       { return pArgArray[i]; } 	// no bounds check
	const VArg&	operator[] (int i) const { return pArgArray[i]; }	// no bounds check
	void 		NextArg()    { Index++; }					// bounds chk done by GetArg
	void 		PrevArg()    { if (Index>0) { Index--; } }
	void		MarkArg()    { IndexMark = Index; } // MarkArg/GotoMark allow looping through subset
	void		GotoMark()   { Index = IndexMark; }
	boolean 	SetArgNum(int i) // set to 0 to get 1st arg; NOT for adding args
				{	if (i>=0 && i<Alloc)
					{	Index = i; return TRUE;
					}
					Error = TRUE; return FALSE;
				}

private:
	void		Copy(const VArgList& al);
	void		StartArgs();
	void		InitArgs(int n);

	// IMPORTANT: update copy contructor/assignment operator with any changes.
	int 		Index;
	int 		Alloc;
	int 		IndexMark;
	int 		nArgs;
	boolean 	Error;
	VArg*		pArgArray;
	VArg		DummyArg;	// returned if error (bad index); asserts if used
};

inline VArgList operator+ (VArgList a1, VArgList a2)		{ VArgList r = a1; return r += a2; }

template<class T> void	    AddArg(VArgList& al, T t)		{ al.NewArg() = t; }
// compiler complains about operator= as non-member though Stroustrup says its OK
//template<class T> VArgList&	operator=  (VArgList& al, T t)	{ al.ResetArgs(); al.NewArg() = t; return al; }
template<class T> VArgList&	operator+= (VArgList& al, T t)	{ al.NewArg() = t; return al; }
template<class T> VArgList& operator+  (VArgList al, T t)	{ VArgList r = al; return r += t; }
template<class T> VArgList& operator+  (T t, VArgList al)	{ VArgList r = al; return r += t; }
template<class T> VArgList&	operator<< (VArgList& al, T t)	{ al.NewArg() = t; return al; }


// double = ~15 significant digits + 308 decimal places + sign + decimal
const size_t NUM_INT_DIGITS_DBLMAX = 15+1+1; // max double digits left of decimal + sign + '.'
const size_t DEFAULT_FLOATPRECN    = 6;
const size_t NUM_DIGITS_INT        = 23; // allow for max int64 digits any format w/ flag effects (oct uses most)
const size_t ERROR_BUF_SIZE        = 256;
const size_t FULL_FMT_BUF_SIZE     = 8192;
const size_t PARTIAL_FMT_BUF_SIZE  = FULL_FMT_BUF_SIZE;
const size_t OUTPUT_BUF_SIZE       = 32768;

extern const char STR_NOT_SET[];
extern const char STR_NOT_AVAILABLE[];


/*****************************************************************************
* *** ev_vsprintf ***
*
*  DESCRIPTION:
*	Variable argument sprintf function with enVision extensions.
*	Implemets type-safe variable argument list via VArgList class. Arguments
*	can be added in various ways including operator+=. The operator= is used
*	only for the format string (1st argument). The format string can be
*	changed independent of args via format(), and the args independent of
*	format via SetArgs().
*	This class has full multi-site support.
*****************************************************************************/
class ev_vsprintf : public VArgList
{
public:
	enum
	{
		DFLT_NUM_ARGS = 40,	// this will grow if needed
		SYMBUF_SIZE = 200
	};

	ev_vsprintf(size_t size = OUTPUT_BUF_SIZE, int numargs = DFLT_NUM_ARGS);
	ev_vsprintf(char* buf, size_t size, int numargs = DFLT_NUM_ARGS);
	ev_vsprintf(const VArgList& Args, int numargs = DFLT_NUM_ARGS);
	~ev_vsprintf();

	ev_vsprintf&		operator=  (const VArgList& Args)
						{	SetArgs(Args); pszFormat = GetArgStr(); return *this;
						}
	ev_vsprintf&		operator=  (const char* FormatStr)
						{	ResetArgs(); pszFormat = FormatStr; return *this;
						}
#ifdef NEVER
	ev_vsprintf&		operator+= (VArg a)        { NewArg() = a; return *this; }
	ev_vsprintf&		operator+= (char a)        { NewArg() = a; return *this; }
	ev_vsprintf&		operator+= (int a)         { NewArg() = a; return *this; }
	ev_vsprintf&		operator+= (long a)        { NewArg() = a; return *this; }
	ev_vsprintf&		operator+= (double a)      { NewArg() = a; return *this; }
	ev_vsprintf&		operator+= (const char* a) { NewArg() = a; return *this; }
	ev_vsprintf&		operator+= (const Expr* a) { NewArg() = a; return *this; }
	ev_vsprintf&		operator+= (const zstr* a) { NewArg() = a; return *this; }
#endif

	virtual void        DebugDump(FILE *fout = stderr, int indent = 0);
	static const char*	CompileDate();
	static SiteStatus_t	ConvSiteStatusMode(char Mode, SiteStatus_t Default = SITE_LOADED);

	const char*			str()                      const { return pszOutBuf; }
	const char*			c_str()                    const { return pszOutBuf; }
	size_t				len()                      const { return OutBufLen; }
	size_t				size()                     const { return OutBufLen; }
	size_t				space()                    const { return OutBufCapacity-OutBufLen; }
	size_t				capacity()                 const { return OutBufCapacity; }
	const VArgList& 	GetArgList()               const { return *this; }
	boolean 			IsError()                  const { return Error; }
	const char* 		GetErrorMsg()              const { return pszErrMsgBuf; }
	int 				GetErrArgNum()             const { return ArgNum()+ErrArgOffset; }
	int 				GetErrNumArgs()            const { return NumArgs()+ErrArgOffset; }
	int 				GetErrArgOffset()          const { return ErrArgOffset; }
	const char* 		GetUserConfigStr()         const { return pszUserConfig; } // pass a user str to caller via %C
	SiteStatus_t		GetSiteStatusChkMode()     const { return SiteStatusChkMode; }
	SiteStatus_t		GetSiteStatusChkNormMode() const { return SiteStatusChkNormMode; }
	SiteStatus_t		GetSiteStatusChkEnabMode() const { return SiteStatusChkEnabMode; }
	// set the ErrArgOffset so that error messages indicating arg number can match up with the
	//  calling context (i.e. from user perpective the 1st arg to ev_vsprintf is not the 1st arg)
	void 				SetErrArgOffset(int ofs)  { ErrArgOffset = ofs; }

	VArg&				ArgAt(int i);	// override base class to add LogError
	const VArg&			GetArg();		// override base class to add LogError

	void				ClrError() { Error = FALSE; *pszErrMsgBuf = '\0'; }
	void				SetSiteStatusChkNormMode(SiteStatus_t ss) { SiteStatusChkNormMode = ss; }
	void				SetSiteStatusChkEnabMode(SiteStatus_t ss) { SiteStatusChkEnabMode = ss; }
	void				SetArgs(const VArgList& Args);
	void				format(const char* FormatStr)	// change format string w/o changing args
						{	pszFormat = FormatStr;
						}
	int 				sprint(ev_SiteNumber Site = ev_AllSites);
	int 				sprint(VArgList& Args, ev_SiteNumber Site = ev_AllSites) // 1st arg is format str
						{	SetArgs(Args); pszFormat = GetArgStr(); return sprint(Site);
						}
	int 				sprint(const char* FormatStr, ev_SiteNumber Site = ev_AllSites)
						{	pszFormat = FormatStr; return sprint(Site);
						}
	int 				sprint(const char* FormatStr, VArgList& Args, ev_SiteNumber Site = ev_AllSites)
						{	pszFormat = FormatStr; SetArgs(Args); return sprint(Site);
						}

	// data

private:
	void				Init(char* buf, size_t size);
	// class variables
	SiteStatus_t		SiteStatusChkMode;
	SiteStatus_t 		SiteStatusChkNormMode;
	SiteStatus_t 		SiteStatusChkEnabMode;
	boolean             DestroyOutBuf;
	char*               pszOutBuf;
	char*				pszErrMsgBuf;
	char*               pchOut;
	const char*			pszFormat;
	size_t				OutBufCapacity;
	size_t				OutBufLen;
	int 				ErrArgOffset;
	boolean             Error;
	boolean 			PrintEnabled, PrintEnabledDL, PrintEnabledPF;
	const char*			pszUserConfig;
	char				SymBuf[SYMBUF_SIZE];

	// class functions
	char				GetArgChr(ev_SiteNumber site = 1, size_t offset = 0);
	int					GetArgInt(ev_SiteNumber site = 1);
	double				GetArgFlt(ev_SiteNumber site = 1);
	const char*			GetArgStr(ev_SiteNumber site = 1);
	const char*			GetArgUnits();
	void				LogError(const char* fmt, ...);
	void				DoPrint(const char* fmt, ...);
	void				DoPrintStr(const char* str, size_t n);
	const char* 		GetSpecialStr(const char* Specifier, ev_SiteNumber site,
						    const char* NotAvail = STR_NOT_AVAILABLE,
						    const char* NotSet = STR_NOT_SET);
	const char* 		GetBaseSymStr(BaseSymbol* pbase, char Specifier, const char* NotAvail, const char* NotSet);
	const char* 		MakeIntString(int value);
	// Returns TRUE if site is available according to mode
	boolean 			IsSiteAvailable(ev_SiteNumber site)
						{	return ::IsSiteAvailable(site, SiteStatusChkMode);
						}
	ev_SiteNumber		GetAvailableSite(ev_SiteNumber site)
						{	return ::GetAvailableSite(site, SiteStatusChkMode);
						}
	ev_SiteNumber		GetFirstAvailableSite()
						{	return ::GetAvailableSite(1, SiteStatusChkMode);
						}
	ev_SiteNumber		GetNextAvailableSite(ev_SiteNumber OldSite)
						{	return ::GetAvailableSite(OldSite+1, SiteStatusChkMode);
						}

	// disallow
	void				operator=  (const ev_vsprintf&) {}
};	// class ev_vsprintf 


//}	// end of namespace ev_VarArgs

#endif // end ifndef EV_VSPRINTF_HXX



/*                                     ////
                                      |. .|
                                     <| ^ |>
                                     (  -  )
                               ooo   -------   ooo
********************************************************************************/
