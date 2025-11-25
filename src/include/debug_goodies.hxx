/*****************************************************************************************

  Copyright (C) LTX Corp. 2001-2005 ALL RIGHTS RESERVED

  Description:
	Many macros and functions (mostly inline) for debugging.

	This module is for use by both Sun and GNU compilers.

  Macros that can be predefined to affect the operation of this module:
	ASSERT_FAIL_ACTION   - define alternate action on assertion failure (default: abort())
	ASSERT_MESSAGE       - define alternate printing routine for assertion failure
 	CERR                 - set the error/debug stream (cerr by default)
	DEBUG                - enable debugging macros
	DEBUG_VERBOSE        - enable verbose (and regular) debugging macros
	NDEBUG               - no-debug flag turns off assertions
	NO_ASSERT_STACK_DUMP - disable printing stack dump on assertion failure
	VERIFY_FAIL_ACTION   - define action for verification failures
  Macros that are redefined by this module:
 	ASSERT               - stringizing assertion macro
	INDENT               - indenting print for debug messages
	INTERNAL_ERROR       - stringizing unconditional assertion macro


  Tabs   : 4 places.

  History:
	2001.02.09 Michael Holman
	2001.05.16 Michael Holman
    	-Updated debug dump macros.
	2001.08.09 Michael Holman
		-Added DBG_ARRAY macros.
		-Changed from boolean to bool.
	2002.08.07 - Michael Holman
		-Fixed up troublesome pretty_print_ptr due to new compiler warnings.
	2003.10.23 - Michael Holman
		-Moved _pstack_ to debug_goodies.cxx and created _print_assert_message_
		 because of Sun V6 compiler (inlines too large).
	2003.11.17 - Michael Holman
		-Move enVision-specific definitions to ev_std.hxx.
		-Streamline assertion macro and other ifdef logic.
		-Add usage info to header.
		-Removed unnecessary includes: ctype.h, stdlib.h, string.h
	2004.03.16 - Michael Holman
		-Move type name functions (formerly VarType) to separate module: type_name.hxx.
		 Now will conditionally define the DUMP_TYPE macro so that it will default to the
		 basic DUMP behavior if the type_name.hxx module is not previously included.
		-Added 0x prefix and 0 padding to pretty_print_ptr.
	2004.08.17 - Michael Holman
		-Move pretty_print_ptr::print body to cxx (won't expand inline in WS6.2).
		-Add cast to conditional expression value in DUMP_STR to avoid ambiguities.
		-Simplfy _print_assert_message_ (consolidate prefix/suffix).
	2004.12.16 - Michael Holman
		-Convert to new C++ standard headers.
		-Simplify DBG printing macros (and use '\n' instead of endl)
	2005.06.17 - Michael Holman
		-Add PASSERT and flush to MODULE_TEST prints (PRNEXEC etc.).
		-Added ostream& argument to _print_assert_message_.
		-Added DBG_OUT, NDBG_OUT, DBGV_OUT, NDBGV_OUT.
	2005.11.04 - Michael Holman
		-More header adjustments
		-Renamed _pstack to stack_dump.
		-Rework DUMP macros to improve flexibility and readability.
	2008.01.28 - Michael Holman
		-Streamline things to avoid Solaris inline complaints w/o debug_goodies.cxx.
		 Use typeid in DUMP_TYPE.
*****************************************************************************************/
#ifndef	DEBUG_GOODIES_HXX
#define	DEBUG_GOODIES_HXX

#if defined	(DEBUG_VERBOSE) && !defined (DEBUG)
#	define DEBUG
#endif
#if defined	(NDEBUG) && !defined(NO_ASSERT)
#	define NO_ASSERT
#endif

#include <cstdlib>		// for abort
#include <cassert> 		// for assert
// handle difficulties of having both new and old style standard headers during transition
#ifdef USING_CLASSIC_HEADERS
	#include <iostream.h>
#else
	#include <iostream> 	// for ostream
	using std::ostream;
	using std::cerr;
	using std::cout;
	using std::hex;
	using std::dec;
#endif
#include <sys/types.h>	// for getpid
#include <unistd.h> 	// for getpid
using std::abort;
using std::system;


#include <cstdio>
#include <cstring>



#if defined (INDENT)
#	undef INDENT
#endif
#define INDENT(i)	indenting_string((i))
inline const char* indenting_string(int indent)
{	static const char tabs[] = "\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t";
	const int max_val = sizeof(tabs)/sizeof(tabs[0])-1;
	static const char* tabs_end = &tabs[max_val];
	return (indent <= max_val && indent >= 0) ? tabs_end - indent : tabs;
}


// To send debug output to a stream other than cerr, redefine CERR to the desired stream
// before including this file
#if !defined (CERR)
#	define CERR cerr
#endif
#if !defined (CDBG)
#	define CDBG CERR
#endif
// To send module test output to a stream other than cout, redefine COUTTST to the desired stream
// before including this file
#if !defined (COUTTST)
#	define COUTTST cout
#endif


// Assertions use stringize operator so that message displays the condition that failed.
// ASSERT_MESSAGE is used to print a message when an assertion fails or internal error
// occurs. By default it uses the function _print_assert_message_. It can be defined
// prior to including this file if a different printing routine is desired.
// ASSERT_FAIL_ACTION is what happens when an assertion fails or internal error occurs
// (aside from printing a message). If ASSERT_FAIL_ACTION is undefined then by default
// the action is abort(). If ASSERT_FAIL_ACTION was previously defined then that action
// will be used but it should be a small amount of code to avoid compiler errors for
// excessive inline function sizes.
inline void _print_assert_message_(ostream& out, const char* msg, const char* expstr, const char* file, int line)
{
//	out << msg << ": (" << expstr << ") in " << file << " at " << line << '\n';
	char buf[BUFSIZ];
	snprintf(buf, BUFSIZ, "%s: (%s) in %s at %d\n", msg, expstr, file, line);
	out << buf;
}


#ifdef	ASSERT
#	undef	ASSERT
#endif
#ifdef	INTERNAL_ERROR
#	undef	INTERNAL_ERROR
#endif
#if !defined (ASSERT_MESSAGE)
#	define ASSERT_MESSAGE(msg, expstr, file, line)	_print_assert_message_(CERR, (msg), (expstr), (file), (line))
#endif
#if !defined (ASSERT_FAIL_ACTION)
#	define ASSERT_FAIL_ACTION() abort()
#endif

#ifdef	NO_ASSERT
#	define ASSERT(s)
#else
#	define ASSERT(exp)		_Assert_((exp), "(" #exp ")", __FILE__, __LINE__)
#endif

// DBG_ASSERT is never present in production code
#ifdef DEBUG
#	define DBG_ASSERT(exp)	_Assert_((exp), "(" #exp ")", __FILE__, __LINE__)
#else
#	define DBG_ASSERT(exp)
#endif


#define STACK_DUMP_CMD "/usr/bin/pstack "
#define DEMANGLE_CMD   " | /usr/bin/c++filt" 

inline void stack_dump()
{
	char cmd[BUFSIZ];
	snprintf(cmd, BUFSIZ, STACK_DUMP_CMD " %d " DEMANGLE_CMD, getpid());
	system(cmd);
}


// By default do a stack dump with assertion failure
#if !defined (NO_ASSERT_STACK_DUMP)
#	define STACK_DUMP() stack_dump()
#else
#	define STACK_DUMP()
#endif


inline void _Assert_(bool exp, const char* expstr, const char* file, int line)
{
	if (!exp)
	{	ASSERT_MESSAGE("Assertion failed", expstr, file, line);
		STACK_DUMP();
		ASSERT_FAIL_ACTION();
	}
}


#define INTERNAL_ERROR(s)	_Internal_((s), __FILE__, __LINE__) // always available even in production
#define UNDEF_CASE()		_Internal_("Undefined case", __FILE__, __LINE__) // always available even in production

inline void _Internal_(const char* str, const char* file, int line)
{
	ASSERT_MESSAGE("Internal error", str, file, line);
	STACK_DUMP();
	ASSERT_FAIL_ACTION();
}


// VERIFY is always present even in production code. It returns a boolean: TRUE if exp is TRUE.
// Usage: if (!VERIFY(ptr != NULL)) { return ERROR; } // prints error message if untrue
// If VERIFY_FAIL_ACTION is defined it will happen if exp resolves to FALSE. It would typically
// call a local error logging routine. VERIFY_FAIL_ACTION and any function it covers should be
// defined to take one string parameter: the stringized assertion expression.
// Use VERIFYF to verify that an expression is false. VERIFYT equals VERIFY.
#ifndef VERIFY_FAIL_ACTION
#	define VERIFY_FAIL_ACTION(expstr)
#endif
#define VERIFY(exp) 	_VerifyT((exp), "(" #exp ") == TRUE",  __FILE__, __LINE__)
#define VERIFYT(exp) 	_VerifyT((exp), "(" #exp ") == TRUE",  __FILE__, __LINE__)
#define VERIFYF(exp) 	_VerifyF((exp), "(" #exp ") == FALSE", __FILE__, __LINE__)

// The three inline functions exist due to the requirement to return the exp value.
// Despite appearances the overhead is very small: no function calls unless there is
// an error so typically there is just one equal/not-equal to zero test.
inline void _Verify_(bool exp, const char* expstr, const char* file, int line)
{
	if (!exp)
	{	ASSERT_MESSAGE("Verify failed", expstr, file, line);
		VERIFY_FAIL_ACTION(expstr);
	}
}

inline bool _VerifyT(bool exp, const char* expstr, const char* file, int line)
{
	_Verify_(exp, expstr, file, line);
	return exp;
}

inline bool _VerifyF(bool exp, const char* expstr, const char* file, int line)
{
	_Verify_(!exp, expstr, file, line);
	return exp;
}


// Check for a valid pointer. The most basic check is for a pointer address of 0
// (the infamous null pointer). Some implementations may allow more exhaustive
// checks.
#if !defined (VALID_PTR)
#	define VALID_PTR(p) (p) != 0
#endif


// module testing macros
// PRNEXEC  - print out a stringized representation of the code and then execute it
// PASSERT  - print code; execute it and assert result is true
// PRN      - print the value of the variable
// TESTEQU  - print out stringized arguments & equality relation and assert they are equal
// TESTEQUX - hex version of TESTEQU
#if defined (MODULE_TEST)
#	undef  PRNEXEC
#	define PRNEXEC(token) 	COUTTST << #token << ";\n" << flush; token
#	undef  PASSERT
#   define PASSERT(token)   COUTTST << "assert( " << #token << " );\n" << flush; ASSERT(token)
#	undef  PRN
#	define PRN(v) 			COUTTST << "\t"#v" = \"" << (v) << "\"\n" << flush;
#	undef  TESTEQU
#	define TESTEQU(v1,v2) 	COUTTST << "\t"#v1" = " << (v1) << " == " << (v2) << "\n" << flush; _Assert_((v1) == (v2), "("#v1" == "#v2")", __FILE__, __LINE__)
#	undef  TESTEQUX
#	define TESTEQUX(v1,v2) 	COUTTST << "\t"#v1" = 0x" << hex << (v1) << " == 0x" << (v2) << dec << "\n" << flush; _Assert_((v1) == (v2), "("#v1" == "#v2")", __FILE__, __LINE__)
#endif


// This is to print pointer addresses to ostreams with fixed width
struct pretty_print_ptr
{
	pretty_print_ptr(const void* p) : ptr(p) {}
	const void* ptr;
};

inline ostream& operator<<(ostream& os, pretty_print_ptr p)
{
#ifdef __linux
	return os << p.ptr;
#else
	return os << "0x" << p.ptr;
#endif
}


#define CDBG_INTRO		CERR << __FILE__ << ":" << __LINE__ << " - "
#ifdef	DEBUG
//	DBG executes statement within () when DEBUG is defined; NDBG is opposite
#	define DBG(tokens)			tokens
#	define DBG_OUT(tokens)		CDBG_INTRO << tokens << '\n'
#	define NDBG(tokens)
#	define NDBG_OUT(tokens)
//	Note DBG_MSG macros do NOT use printf format strings; they just send each arg to CERR in order
#	define DBG_MSG(a)					CDBG_INTRO << (a) << '\n'
#	define DBG_MSG1(a)					CDBG_INTRO << (a) << '\n'
#	define DBG_MSG2(a,b)				CDBG_INTRO << (a) << (b) << '\n'
#	define DBG_MSG3(a,b,c)				CDBG_INTRO << (a) << (b) << (c) << '\n'
#	define DBG_MSG4(a,b,c,d)			CDBG_INTRO << (a) << (b) << (c) << (d) << '\n'
#	define DBG_MSG5(a,b,c,d,e)			CDBG_INTRO << (a) << (b) << (c) << (d) << (e) << '\n'
#	define DBG_MSG6(a,b,c,d,e,f)		CDBG_INTRO << (a) << (b) << (c) << (d) << (e) << (f) << '\n'
#	define DBG_MSG7(a,b,c,d,e,f,g)		CDBG_INTRO << (a) << (b) << (c) << (d) << (e) << (f) << (g) << '\n'
#	define DBG_MSG8(a,b,c,d,e,f,g,h)	CDBG_INTRO << (a) << (b) << (c) << (d) << (e) << (f) << (g) << (h) << '\n'
#	define DBG_MSG9(a,b,c,d,e,f,g,h,i)	CDBG_INTRO << (a) << (b) << (c) << (d) << (e) << (f) << (g) << (h) << (i) << '\n'
//	DBG_VAL prints out the value of the variable; ex: xyz=21
#	define DBG_VAL(var) 		CDBG_INTRO #var "=" << (var) << '\n'
#	define DBG_VALO(var) 		CDBG_INTRO << oct << #var "=0" << (var) << dec << '\n'
#	define DBG_VALX(var) 		CDBG_INTRO << hex << #var "=0x" << (var) << dec << '\n'
#	define DBG_STR(var) 		CDBG_INTRO #var "=\"" << (var) << "\"\n"
//	DBG_ARRAY prints out the size and values of the array; ex: xyz[3]={ 12, 34, 56 }
#	define DBG_ARRAY(var, size) 	CDBG_INTRO #var "[" << (size) << "]={ "; \
		{ for (int _i=0; _i<(size); ++_i) { if (_i!=0) CERR << ", "; CERR << (var)[_i]; } } CERR << " }\n"
//	DBG_SET unconditionally sets the variable var to the value val
#	define DBG_SET(var,val) 	var = (val)
//	DBG_SETIF conditionally sets the variable var to the value val only if exp is true
#	define DBG_SETIF(exp,var,val) if ((exp)) var = (val)
#	define LOGENTRY(s) 			CERR << "----- " << (s) << " -----\n"
#	define IFDEBUGELSE(debug,nodebug)	debug
#	define UNIMPLEMENTED()		CDBG_INTRO "Operation NOT implemented!\n"
//	Like DBG_MSG but for printing out function calls with args
#	define DBG_FUNC(nm)                     CERR << "----- " << (nm) << "() -----\n"
#	define DBG_FUNC1(nm,a)                  CERR << "----- " << (nm) << '(' << (a) << ") -----\n"
#	define DBG_FUNC2(nm,a,b)                CERR << "----- " << (nm) << '(' << (a) << ", " << (b) << ") -----\n"
#	define DBG_FUNC3(nm,a,b,c)              CERR << "----- " << (nm) << '(' << (a) << ", " << (b) << ", " << (c) << ") -----\n"
#	define DBG_FUNC4(nm,a,b,c,d)            CERR << "----- " << (nm) << '(' << (a) << ", " << (b) << ", " << (c) << ", " << (d) << ") -----\n"
#	define DBG_FUNC5(nm,a,b,c,d,e)          CERR << "----- " << (nm) << '(' << (a) << ", " << (b) << ", " << (c) << ", " << (d) << ", " << (e) << ") -----\n"
#	define DBG_FUNC6(nm,a,b,c,d,e,f)        CERR << "----- " << (nm) << '(' << (a) << ", " << (b) << ", " << (c) << ", " << (d) << ", " << (e) << ", " << (f) << ") -----\n"
#	define DBG_FUNC7(nm,a,b,c,d,e,f,g)      CERR << "----- " << (nm) << '(' << (a) << ", " << (b) << ", " << (c) << ", " << (d) << ", " << (e) << ", " << (f) << ", " << (g) << ") -----\n"
#	define DBG_FUNC8(nm,a,b,c,d,e,f,g,h)    CERR << "----- " << (nm) << '(' << (a) << ", " << (b) << ", " << (c) << ", " << (d) << ", " << (e) << ", " << (f) << ", " << (g) << ", " << (h) << ") -----\n"
#	define DBG_FUNC9(nm,a,b,c,d,e,f,g,h,i)  CERR << "----- " << (nm) << '(' << (a) << ", " << (b) << ", " << (c) << ", " << (d) << ", " << (e) << ", " << (f) << ", " << (g) << ", " << (h) << ", " << (i) << ") -----\n"
#else
#	define DBG(tokens)
#	define DBG_OUT(tokens)
#	define NDBG(tokens)			tokens
#	define NDBG_OUT(tokens)		CDBG_INTRO << tokens << '\n'
#	define DBG_MSG(a)
#	define DBG_MSG1(a)
#	define DBG_MSG2(a,b)
#	define DBG_MSG3(a,b,c)
#	define DBG_MSG4(a,b,c,d)
#	define DBG_MSG5(a,b,c,d,e)
#	define DBG_MSG6(a,b,c,d,e,f)
#	define DBG_MSG7(a,b,c,d,e,f,g)
#	define DBG_MSG8(a,b,c,d,e,f,g,h)
#	define DBG_MSG9(a,b,c,d,e,f,g,h,i)
#	define DBG_VAL(var)
#	define DBG_VALO(var)
#	define DBG_VALX(var)
#	define DBG_STR(var)
#	define DBG_ARRAY(var, size)
#	define DBG_SET(var,val)
#	define DBG_SETIF(exp,var,val)
#	define LOGENTRY(s)
#	define IFDEBUGELSE(debug,nodebug)	nodebug
#	define UNIMPLEMENTED()
#	define DBG_FUNC(nm)                     
#	define DBG_FUNC1(nm,a)
#	define DBG_FUNC2(nm,a,b)
#	define DBG_FUNC3(nm,a,b,c)
#	define DBG_FUNC4(nm,a,b,c,d)
#	define DBG_FUNC5(nm,a,b,c,d,e)
#	define DBG_FUNC6(nm,a,b,c,d,e,f)
#	define DBG_FUNC7(nm,a,b,c,d,e,f,g)
#	define DBG_FUNC8(nm,a,b,c,d,e,f,g,h)
#	define DBG_FUNC9(nm,a,b,c,d,e,f,g,h,i)
#endif // DEBUG

#ifdef	DEBUG_VERBOSE
#	define DBGV(tokens)			tokens
#	define DBGV_OUT(tokens)		CDBG_INTRO << tokens << '\n'
#	define NDBGV(tokens)
#	define NDBGV_OUT(tokens)
#	define DBGV_MSG(a)					CDBG_INTRO << (a) << '\n'
#	define DBGV_MSG1(a)					CDBG_INTRO << (a) << '\n'
#	define DBGV_MSG2(a,b)				CDBG_INTRO << (a) << (b) << '\n'
#	define DBGV_MSG3(a,b,c)				CDBG_INTRO << (a) << (b) << (c) << '\n'
#	define DBGV_MSG4(a,b,c,d)			CDBG_INTRO << (a) << (b) << (c) << (d) << '\n'
#	define DBGV_MSG5(a,b,c,d,e)			CDBG_INTRO << (a) << (b) << (c) << (d) << (e) << '\n'
#	define DBGV_MSG6(a,b,c,d,e,f)		CDBG_INTRO << (a) << (b) << (c) << (d) << (e) << (f) << '\n'
#	define DBGV_MSG7(a,b,c,d,e,f,g)		CDBG_INTRO << (a) << (b) << (c) << (d) << (e) << (f) << (g) << '\n'
#	define DBGV_MSG8(a,b,c,d,e,f,g,h)	CDBG_INTRO << (a) << (b) << (c) << (d) << (e) << (f) << (g) << (h) << '\n'
#	define DBGV_MSG9(a,b,c,d,e,f,g,h,i)	CDBG_INTRO << (a) << (b) << (c) << (d) << (e) << (f) << (g) << (h) << (i) << '\n'
//	DBG_VAL prints out the value of the variable; ex: "xyz=21"
#	define DBGV_VAL(var) 		CDBG_INTRO #var "=" << (var) << '\n'
#	define DBGV_VALO(var) 		CDBG_INTRO << oct << #var "=0" << (var) << dec << '\n'
#	define DBGV_VALX(var) 		CDBG_INTRO << hex << #var "=0x" << (var) << dec << '\n'
#	define DBGV_STR(var) 		CDBG_INTRO #var "=\"" << (var) << "\"\n"
//	DBGV_ARRAY prints out the size and values of the array; ex: xyz[3]={ 12, 34, 56 }
#	define DBGV_ARRAY(var, size) 	CDBG_INTRO #var "[" << (size) << "]={ "; \
		{ for (int _i=0; _i<(size); ++_i) { if (_i!=0) CERR << ", "; CERR << (var)[_i]; } } CERR << " }\n"
#	define LOGENTRYV(s) 		CERR << "----- " << (s) << " -----\n"
//	Like DBG_MSG but for printing out function calls with args
#	define DBGV_FUNC(nm)                    CERR << "----- " << (nm) << "() -----\n"
#	define DBGV_FUNC1(nm,a)                 CERR << "----- " << (nm) << '(' << (a) << ") -----\n"
#	define DBGV_FUNC2(nm,a,b)               CERR << "----- " << (nm) << '(' << (a) << ", " << (b) << ") -----\n"
#	define DBGV_FUNC3(nm,a,b,c)             CERR << "----- " << (nm) << '(' << (a) << ", " << (b) << ", " << (c) << ") -----\n"
#	define DBGV_FUNC4(nm,a,b,c,d)           CERR << "----- " << (nm) << '(' << (a) << ", " << (b) << ", " << (c) << ", " << (d) << ") -----\n"
#	define DBGV_FUNC5(nm,a,b,c,d,e)         CERR << "----- " << (nm) << '(' << (a) << ", " << (b) << ", " << (c) << ", " << (d) << ", " << (e) << ") -----\n"
#	define DBGV_FUNC6(nm,a,b,c,d,e,f)       CERR << "----- " << (nm) << '(' << (a) << ", " << (b) << ", " << (c) << ", " << (d) << ", " << (e) << ", " << (f) << ") -----\n"
#	define DBGV_FUNC7(nm,a,b,c,d,e,f,g)     CERR << "----- " << (nm) << '(' << (a) << ", " << (b) << ", " << (c) << ", " << (d) << ", " << (e) << ", " << (f) << ", " << (g) << ") -----\n"
#	define DBGV_FUNC8(nm,a,b,c,d,e,f,g,h)   CERR << "----- " << (nm) << '(' << (a) << ", " << (b) << ", " << (c) << ", " << (d) << ", " << (e) << ", " << (f) << ", " << (g) << ", " << (h) << ") -----\n"
#	define DBGV_FUNC9(nm,a,b,c,d,e,f,g,h,i) CERR << "----- " << (nm) << '(' << (a) << ", " << (b) << ", " << (c) << ", " << (d) << ", " << (e) << ", " << (f) << ", " << (g) << ", " << (h) << ", " << (i) << ") -----\n"
#else
#	define DBGV(tokens)
#	define DBGV_OUT(tokens)
#	define NDBGV(tokens)		tokens
#	define NDBGV_OUT(tokens)		CDBG_INTRO << tokens << '\n'
#	define DBGV_MSG(a)
#	define DBGV_MSG1(a)
#	define DBGV_MSG2(a,b)
#	define DBGV_MSG3(a,b,c)
#	define DBGV_MSG4(a,b,c,d)
#	define DBGV_MSG5(a,b,c,d,e)
#	define DBGV_MSG6(a,b,c,d,e,f)
#	define DBGV_MSG7(a,b,c,d,e,f,g)
#	define DBGV_MSG8(a,b,c,d,e,f,g,h)
#	define DBGV_MSG9(a,b,c,d,e,f,g,h,i)
#	define DBGV_VAL(var)
#	define DBGV_VALO(var)
#	define DBGV_VALX(var)
#	define DBGV_STR(var)
#	define DBGV_ARRAY(var, size)
#	define LOGENTRYV(s)
#	define DBGV_FUNC(nm)                     
#	define DBGV_FUNC1(nm,a)
#	define DBGV_FUNC2(nm,a,b)
#	define DBGV_FUNC3(nm,a,b,c)
#	define DBGV_FUNC4(nm,a,b,c,d)
#	define DBGV_FUNC5(nm,a,b,c,d,e)
#	define DBGV_FUNC6(nm,a,b,c,d,e,f)
#	define DBGV_FUNC7(nm,a,b,c,d,e,f,g)
#	define DBGV_FUNC8(nm,a,b,c,d,e,f,g,h)
#	define DBGV_FUNC9(nm,a,b,c,d,e,f,g,h,i)
#endif // DEBUG_VERBOSE

//	DBG_SIM executes statement within () when DEBUG_TEST_SIM is defined; NDBG_SIM is opposite
#ifdef DEBUG_TEST_SIM
#	define DBG_SIM(tokens)		tokens
#	define NDBG_SIM(tokens)
#else
#	define DBG_SIM(tokens)
#	define NDBG_SIM(tokens)		tokens
#endif


// Debug dumps are used in special class functions that print the contents of
// class variables. These functions are available in production code and so the
// macros below are not to be gated by the DEBUG macro switch.


// macros for dump output; designed for dump(ostream& ost, int indent)
#if !defined (DUMP_INDENT)
#	define DUMP_INDENT _dump_indent	// local variable used to hold the indent value
#endif
#if !defined (DUMP_OSTREAM)
#	define DUMP_OSTREAM _ost	// local obj other stream used for the dump stream
#endif
#if !defined (DUMP_OSTREAM_TYPE)
#	define DUMP_OSTREAM_TYPE ostream
#endif
#define DUMP_BEGIN(ost,indent,name)	\
	DUMP_OSTREAM_TYPE& DUMP_OSTREAM = (ost); \
	int& DUMP_INDENT = (indent); \
	const char* _name = (name) ? (name) : "in file " __FILE__; \
	DUMP_OSTREAM << INDENT(DUMP_INDENT) << "Dump of class: " << _name << '\n'; \
	DUMP_PTR(this)
#define DUMP_LINE 					DUMP_OSTREAM << INDENT(DUMP_INDENT+1)
#define DUMP(var) 					DUMP_LINE << #var " = " << (var) << '\n'
#define DUMP_OCT(var) 				DUMP_LINE << #var " = 0" << oct << (var) << dec << '\n'
#define DUMP_HEX(var) 				DUMP_LINE << #var " = 0x" << hex << (var) << dec << '\n'
#define DUMP_PTR(var) 				DUMP_LINE << #var " = " << pretty_print_ptr(var) << '\n'
#define DUMP_STR(var) 				DUMP_LINE << #var " = \"" << (((const char*)var)?((const char*)(var)):"<NULL>") << "\"\n"
#define DUMP_CHAR(var) 				DUMP_LINE << #var " = \'" << (var) << "\' = 0x" << hex << static_cast<int>(var) << dec << '\n'
#define DUMP_BOOL(var) 				DUMP_LINE << #var " = " << ((var) ? "true" : "false") << '\n'
#define DUMP_TYPE_NM(var,type) 		DUMP_LINE << (type) << "\t\t" #var " = " << (var) << '\n'
#define DUMP_TYPE(var) 				DUMP_TYPE_NM(var,typeid(var).name())
#define DUMP_OBJ(obj) 				DUMP_LINE << "Dump of object: " << #obj << "...\n"; \
                                    (obj).dump(DUMP_OSTREAM,DUMP_INDENT+1)
#define DUMP_POBJ(pobj) 			DUMP_PTR(pobj); if (pobj) (pobj)->dump(DUMP_OSTREAM,DUMP_INDENT+1)
#define DUMP_BASE(type) 			type::dump(DUMP_OSTREAM,DUMP_INDENT+1)
#define DUMP_MSG(s) 				DUMP_LINE << (s) << '\n'
#define DUMP_END() 					DUMP_OSTREAM << INDENT(DUMP_INDENT) << "End dump of " << _name << '\n'
// stops at max count or end of list value
#define DUMP_ARRAYT(ptr,max,eol)	DUMP_LINE << #ptr << ":\n"; ++DUMP_INDENT; \
                                    for (int _idx = 0; ptr && _idx < max && ptr[_idx] != eol; ++_idx) \
                                    {    DUMP_OSTREAM << INDENT(DUMP_INDENT) << #ptr "[" << _idx << "] = " << ptr[_idx] << '\n'; \
									} --DUMP_INDENT
// stops at max count
#define DUMP_ARRAYC(ptr,max)		DUMP_LINE << #ptr << ":\n"; ++DUMP_INDENT; \
                                    for (int _idx = 0; ptr && _idx < max; ++_idx) \
                                    {    DUMP_OSTREAM << INDENT(DUMP_INDENT) << #ptr "[" << _idx << "] = " << ptr[_idx] << '\n'; \
									} --DUMP_INDENT

#endif // DEBUG_GOODIES_HXX
