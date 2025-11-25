 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : debug_goodies.hxx                
        VERSION NO.     : 1.13
        FILE CREATED    : 11/29/12 14:31:28
        PREVIOUS DELTA  : 05/04/06 14:14:35
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.debug_goodies.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  debug_goodies.hxx                ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     04/27/00    First SCCS release of Fusion stdprog ***/
/***  dvo   1.2     04/27/00    Unique name for SCCS string var      ***/
/***  dvo   1.3     07/25/00    Add define VX250 for R10.5.2         ***/
/***  dvo   1.4     10/07/00    Last major release from LTX          ***/
/***  dvo   1.5     12/21/00    Remove SETLOGFILE define             ***/
/***  dvo   1.6     01/23/01    Take out enVision dependencies       ***/
/***  dvo   1.7     02/19/04    Cleanup and bug fixes from Michael   ***/
/***                            Holman visit February 2004           ***/
/***  dvo   1.8     03/29/04    Remove "width" statement after return***/
/***                            in pretty_print_ptr                  ***/
/***  dvo   1.9     03/30/04    Fixes for R6 compiler                ***/
/***  dvo   1.10    03/30/04    More fixes for R6 compiler           ***/
/***  dvo   1.11    04/01/04    One more R6 fix to pretty_print_ptr  ***/
/***  dvo   1.12    05/08/05    Updated from recent Holman fixes     ***/
/***  dvo   2.13    05/04/06    Linux compile updates                ***/
/***                                                                 ***/
/***********************************************************************/
/*****************************************************************************************

  Copyright (C) LTX Corp. 2001-2003 ALL RIGHTS RESERVED

  Description:
	Many macros and functions (mostly inline) for debugging.

	This module is for use by both Sun and GNU compilers.

	If this is used in a module that runs outside of enVision then the macro STAND_ALONE
	should be defined before including.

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
		-Move pretty_print_ptr::print body to cxx (won't exnpand inline in WS6.2).
		-Add cast to conditional expression value in DUMP_STR to avoid ambiguities.
		-Simplfy _print_assert_message_ (consolidate prefix/suffix).
*****************************************************************************************/
#ifndef	_DEBUG_GOODIES_HXX_
#define	_DEBUG_GOODIES_HXX_

#if defined	(DEBUG_VERBOSE) && !defined (DEBUG)
#	define DEBUG
#endif
#if defined	(NDEBUG) && !defined(NO_ASSERT)
#	define NO_ASSERT
#endif

#include <mtplib/ev_iostream.hxx>		// used by DEBUG_DUMP and for ostream
#include <stdio.h>			// used by DEBUG_DUMP for FILE
#include <stdlib.h>			// for abort
#include "std_globs.hxx"	// for bool resolution
#include <assert.h> 		// provide standard assert


// STAND_ALONE is defined when compiling a module for use outside of the enVision
// Ev_exec main process or when all of the enVision basic definitions are not
// wanted or required.
#if defined(ENVISION) && !defined (STAND_ALONE)
#	include "ev_debug.hxx"
#else
#	define Indent(i)	_print_indent_((i))
#endif


#if defined (INDENT)
#	undef INDENT
#endif
#define INDENT(i)	_print_indent_((i))
inline const char* _print_indent_(int indent)
{	static const char tabs[] = "\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t";
	const int max_val = sizeof(tabs)/sizeof(tabs[0])-1;
	static const char* tabs_end = &tabs[max_val];
	return (indent <= max_val && indent >= 0) ? tabs_end - indent : tabs;
}


// To send debug out put to a stream other than cerr, redefine CERR to the desired stream
// before including this file
#if !defined (CERR)
#	define CERR	cerr
#endif


// Assertions use stringize operator so that message displays the condition that failed.
// ASSERT_MESSAGE is used to print a message when an assertion fails or internal error
// occurs. By default it uses the function _print_assert_message_. It can be defined
// prior to including this file if a different printing routine is desired.
// ASSERT_FAIL_ACTION is what happens when an assertion fails or internal error occurs
// (aside from printing a message). If ASSERT_FAIL_ACTION is undefined then by default
// the action is abort(). If ASSERT_FAIL_ACTION was previously defined then that action
// will be used but it should be a small amount of code to avoid compiler errors for
// excessive function template sizes.
void _print_assert_message_(const char* msg, const char* expstr, const char* file, int line);
#ifdef	ASSERT
#	undef	ASSERT
#endif
#ifdef	INTERNAL_ERROR
#	undef	INTERNAL_ERROR
#endif
#if !defined (ASSERT_MESSAGE)
#	define ASSERT_MESSAGE(msg, expstr, file, line)	_print_assert_message_((msg), (expstr), (file), (line))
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


void _pstack_(); // perform a stack dump
// By default do a stack dump with assertion failure
#if !defined (NO_ASSERT_STACK_DUMP)
#	define STACK_DUMP() _pstack_()
#else
#	define STACK_DUMP()
#endif
#ifdef DEBUG
#	define DBG_STACK_DUMP() _pstack_()
#else
#	define DBG_STACK_DUMP()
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


// module testing macros
// PRNEXEC  - print out a stringized representation of the code and then execute it
// PRN      - print the value of the variable
// TESTEQU  - print out stringized arguments & equality relation and assert they are equal
// TESTEQUX - hex version of TESTEQU
#if defined (MODULE_TEST)
#	undef  PRNEXEC
#	define PRNEXEC(token) 	cout << #token << ";\n"; token
#	undef  PRN
#	define PRN(v) 			cout << "\t"#v" = \"" << (v) << "\"\n";
#	undef  TESTEQU
#	define TESTEQU(v1,v2) 	cout << "\t"#v1" = " << (v1) << " == " << (v2) << "\n"; _Assert_((v1) == (v2), "("#v1" == "#v2")", __FILE__, __LINE__)
#	undef  TESTEQUX
#	define TESTEQUX(v1,v2) 	cout << "\t"#v1" = 0x" << hex << (v1) << " == 0x" << (v2) << "\n"; _Assert_((v1) == (v2), "("#v1" == "#v2")", __FILE__, __LINE__)
#endif


// This is to print pointer addresses to ostreams formatted differently than the
// default pre-defined way. The default way with Sun 4.2 is with a variable width.
// This uses a fixed width (set by enum WIDTH) in hex with a "0x" prefix.
struct pretty_print_ptr
{
	enum { WIDTH = sizeof(void*)*2 };
	pretty_print_ptr(const void* p) { ptr = reinterpret_cast<long int>(p); }
	ostream& print(ostream& os);
	long int ptr;
};
inline ostream& operator<<(ostream& os, pretty_print_ptr p)
{	return p.print(os);
}


#ifdef	DEBUG
//	DBG executes statement within () when DEBUG is defined; NDBG is opposite
#	define DBG(tokens)			tokens
#	define NDBG(tokens)
//	Note DBG_MSG macros do NOT use printf format strings; they just send each arg to CERR in order
#	define DBG_MSG(a)					CERR << __FILE__ << ":" << __LINE__ << " - " << (a) << endl
#	define DBG_MSG1(a)					CERR << __FILE__ << ":" << __LINE__ << " - " << (a) << endl
#	define DBG_MSG2(a,b)				CERR << __FILE__ << ":" << __LINE__ << " - " << (a) << (b) << endl
#	define DBG_MSG3(a,b,c)				CERR << __FILE__ << ":" << __LINE__ << " - " << (a) << (b) << (c) << endl
#	define DBG_MSG4(a,b,c,d)			CERR << __FILE__ << ":" << __LINE__ << " - " << (a) << (b) << (c) << (d) << endl
#	define DBG_MSG5(a,b,c,d,e)			CERR << __FILE__ << ":" << __LINE__ << " - " << (a) << (b) << (c) << (d) << (e) << endl
#	define DBG_MSG6(a,b,c,d,e,f)		CERR << __FILE__ << ":" << __LINE__ << " - " << (a) << (b) << (c) << (d) << (e) << (f) << endl
#	define DBG_MSG7(a,b,c,d,e,f,g)		CERR << __FILE__ << ":" << __LINE__ << " - " << (a) << (b) << (c) << (d) << (e) << (f) << (g) << endl
#	define DBG_MSG8(a,b,c,d,e,f,g,h)	CERR << __FILE__ << ":" << __LINE__ << " - " << (a) << (b) << (c) << (d) << (e) << (f) << (g) << (h) << endl
#	define DBG_MSG9(a,b,c,d,e,f,g,h,i)	CERR << __FILE__ << ":" << __LINE__ << " - " << (a) << (b) << (c) << (d) << (e) << (f) << (g) << (h) << (i) << endl
//	DBG_VAL prints out the value of the variable; ex: xyz=21
#	define DBG_VAL(var) 		CERR << __FILE__ << ":" << __LINE__ << " - " #var "=" << (var) << endl
#	define DBG_VALX(var) 		CERR << __FILE__ << ":" << __LINE__ << hex << " - " #var "=0x" << (var) << dec << endl
#	define DBG_STR(var) 		CERR << __FILE__ << ":" << __LINE__ << " - " #var "=\"" << (var) << "\"" << endl
//	DBG_ARRAY prints out the size and values of the array; ex: xyz[3]={ 12, 34, 56 }
#	define DBG_ARRAY(var, size) 	CERR << __FILE__ << ":" << __LINE__ << " - " #var "[" << (size) << "]={ "; \
		{ for (int _i=0; _i<(size); ++_i) { if (_i!=0) CERR << ", "; CERR << (var)[_i]; } } CERR << " }" << endl
//	DBG_SET unconditionally sets the variable var to the value val
#	define DBG_SET(var,val) 	var = (val)
//	DBG_SETIF conditionally sets the variable var to the value val only if exp is true
#	define DBG_SETIF(exp,var,val) if ((exp)) var = (val)
#	define LOGENTRY(s) 			CERR << "----- " << (s) << " -----\n"
#	define IFDEBUGELSE(debug,nodebug)	debug
#	define UNIMPLEMENTED()		CERR << __FILE__ << ":" << __LINE__ << " - Operation NOT implemented!\n"
//	Like DBG_MSG but for printing out function calls with args
#	define DBG_FUNC(nm)                     CERR << "----- " << (nm) << "()" << " -----" << endl
#	define DBG_FUNC1(nm,a)                  CERR << "----- " << (nm) << '(' << (a) << ')' << " -----" << endl
#	define DBG_FUNC2(nm,a,b)                CERR << "----- " << (nm) << '(' << (a) << ", " << (b) << ')' << " -----" << endl
#	define DBG_FUNC3(nm,a,b,c)              CERR << "----- " << (nm) << '(' << (a) << ", " << (b) << ", " << (c) << ')' << " -----" << endl
#	define DBG_FUNC4(nm,a,b,c,d)            CERR << "----- " << (nm) << '(' << (a) << ", " << (b) << ", " << (c) << ", " << (d) << ')' << " -----" << endl
#	define DBG_FUNC5(nm,a,b,c,d,e)          CERR << "----- " << (nm) << '(' << (a) << ", " << (b) << ", " << (c) << ", " << (d) << ", " << (e) << ')' << " -----" << endl
#	define DBG_FUNC6(nm,a,b,c,d,e,f)        CERR << "----- " << (nm) << '(' << (a) << ", " << (b) << ", " << (c) << ", " << (d) << ", " << (e) << ", " << (f) << ')' << " -----" << endl
#	define DBG_FUNC7(nm,a,b,c,d,e,f,g)      CERR << "----- " << (nm) << '(' << (a) << ", " << (b) << ", " << (c) << ", " << (d) << ", " << (e) << ", " << (f) << ", " << (g) << ')' << " -----" << endl
#	define DBG_FUNC8(nm,a,b,c,d,e,f,g,h)    CERR << "----- " << (nm) << '(' << (a) << ", " << (b) << ", " << (c) << ", " << (d) << ", " << (e) << ", " << (f) << ", " << (g) << ", " << (h) << ')' << " -----" << endl
#	define DBG_FUNC9(nm,a,b,c,d,e,f,g,h,i)  CERR << "----- " << (nm) << '(' << (a) << ", " << (b) << ", " << (c) << ", " << (d) << ", " << (e) << ", " << (f) << ", " << (g) << ", " << (h) << ", " << (i) << ')' << " -----" << endl
#else
#	define DBG(tokens)
#	define NDBG(tokens)			tokens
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
#	define NDBGV(tokens)
#	define DBGV_MSG(a)					CERR << __FILE__ << ":" << __LINE__ << " - " << (a) << endl
#	define DBGV_MSG1(a)					CERR << __FILE__ << ":" << __LINE__ << " - " << (a) << endl
#	define DBGV_MSG2(a,b)				CERR << __FILE__ << ":" << __LINE__ << " - " << (a) << (b) << endl
#	define DBGV_MSG3(a,b,c)				CERR << __FILE__ << ":" << __LINE__ << " - " << (a) << (b) << (c) << endl
#	define DBGV_MSG4(a,b,c,d)			CERR << __FILE__ << ":" << __LINE__ << " - " << (a) << (b) << (c) << (d) << endl
#	define DBGV_MSG5(a,b,c,d,e)			CERR << __FILE__ << ":" << __LINE__ << " - " << (a) << (b) << (c) << (d) << (e) << endl
#	define DBGV_MSG6(a,b,c,d,e,f)		CERR << __FILE__ << ":" << __LINE__ << " - " << (a) << (b) << (c) << (d) << (e) << (f) << endl
#	define DBGV_MSG7(a,b,c,d,e,f,g)		CERR << __FILE__ << ":" << __LINE__ << " - " << (a) << (b) << (c) << (d) << (e) << (f) << (g) << endl
#	define DBGV_MSG8(a,b,c,d,e,f,g,h)	CERR << __FILE__ << ":" << __LINE__ << " - " << (a) << (b) << (c) << (d) << (e) << (f) << (g) << (h) << endl
#	define DBGV_MSG9(a,b,c,d,e,f,g,h,i)	CERR << __FILE__ << ":" << __LINE__ << " - " << (a) << (b) << (c) << (d) << (e) << (f) << (g) << (h) << (i) << endl
//	DBG_VAL prints out the value of the variable; ex: "xyz=21"
#	define DBGV_VAL(var) 		CERR << __FILE__ << ":" << __LINE__ << " - " #var "=" << (var) << endl
#	define DBGV_VALX(var) 		CERR << __FILE__ << ":" << __LINE__ << hex << " - " #var "=0x" << (var) << dec << endl
#	define DBGV_STR(var) 		CERR << __FILE__ << ":" << __LINE__ << " - " #var "=\"" << (var) << "\"" << endl
#	define DBGV_ARRAY(var, size) 	CERR << __FILE__ << ":" << __LINE__ << " - " #var "[" << (size) << "]={ "; \
		{ for (int _i=0; _i<(size); ++_i) { if (_i!=0) CERR << ", "; CERR << (var)[_i]; } } CERR << " }" << endl
#	define LOGENTRYV(s) 		CERR << "----- " << (s) << " -----\n"
//	Like DBG_MSG but for printing out function calls with args
#	define DBGV_FUNC(nm)                    CERR << "----- " << (nm) << "()" << " -----" << endl
#	define DBGV_FUNC1(nm,a)                 CERR << "----- " << (nm) << '(' << (a) << ')' << " -----" << endl
#	define DBGV_FUNC2(nm,a,b)               CERR << "----- " << (nm) << '(' << (a) << ", " << (b) << ')' << " -----" << endl
#	define DBGV_FUNC3(nm,a,b,c)             CERR << "----- " << (nm) << '(' << (a) << ", " << (b) << ", " << (c) << ')' << " -----" << endl
#	define DBGV_FUNC4(nm,a,b,c,d)           CERR << "----- " << (nm) << '(' << (a) << ", " << (b) << ", " << (c) << ", " << (d) << ')' << " -----" << endl
#	define DBGV_FUNC5(nm,a,b,c,d,e)         CERR << "----- " << (nm) << '(' << (a) << ", " << (b) << ", " << (c) << ", " << (d) << ", " << (e) << ')' << " -----" << endl
#	define DBGV_FUNC6(nm,a,b,c,d,e,f)       CERR << "----- " << (nm) << '(' << (a) << ", " << (b) << ", " << (c) << ", " << (d) << ", " << (e) << ", " << (f) << ')' << " -----" << endl
#	define DBGV_FUNC7(nm,a,b,c,d,e,f,g)     CERR << "----- " << (nm) << '(' << (a) << ", " << (b) << ", " << (c) << ", " << (d) << ", " << (e) << ", " << (f) << ", " << (g) << ')' << " -----" << endl
#	define DBGV_FUNC8(nm,a,b,c,d,e,f,g,h)   CERR << "----- " << (nm) << '(' << (a) << ", " << (b) << ", " << (c) << ", " << (d) << ", " << (e) << ", " << (f) << ", " << (g) << ", " << (h) << ')' << " -----" << endl
#	define DBGV_FUNC9(nm,a,b,c,d,e,f,g,h,i) CERR << "----- " << (nm) << '(' << (a) << ", " << (b) << ", " << (c) << ", " << (d) << ", " << (e) << ", " << (f) << ", " << (g) << ", " << (h) << ", " << (i) << ')' << " -----" << endl
#else
#	define DBGV(tokens)
#	define NDBGV(tokens)		tokens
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
// FDUMP... macros convert DebugDump FILE* to C++ ofstream. FDUMP_BEGIN should be followed by DUMP... rather than DEBUGDUMP... macros
#define FDUMP(fp,indent) 			ofstream _ost(fileno(fp)); dump(_ost,(indent)) // use this to just have DebugDump call dump
#define FDUMP_BEGIN(fp,indent,name) ofstream _ost(fileno(fp)); int& _indent = (indent); const char* _name = (name)?name:"<NULL>"; \
	_ost << INDENT(_indent) << "Dump of class: " << (_name) << endl
#define DUMP_BEGIN(ost,indent,name)	ostream &_ost = (ost); int& _indent = (indent); const char* _name = (name)?name:"<NULL>"; \
	_ost << INDENT(_indent) << "Dump of class: " << (_name) << endl; \
	DUMP_PTR(this)
#define DUMP(var) 					_ost << INDENT(_indent+1) << #var " = " << (var) << endl
#define DUMP_HEX(var) 				_ost << INDENT(_indent+1) << #var " = 0x" << hex << (var) << dec << endl
#define DUMP_PTR(var) 				_ost << INDENT(_indent+1) << #var " = " << pretty_print_ptr(var) << endl
#define DUMP_STR(var) 				_ost << INDENT(_indent+1) << #var " = \"" << ((const char*)(var)?((const char*)(var)):"<NULL>") << "\"" << endl
#define DUMP_CHAR(var) 				_ost << INDENT(_indent+1) << #var " = \'" << (var) << "\' = 0x" << hex << (int)(var) << dec << endl
#define DUMP_BOOL(var) 				_ost << INDENT(_indent+1) << #var " = " << ((var) ? "TRUE" : "FALSE") << endl
#define DUMP_TYPE_NM(var,type) 		_ost << INDENT(_indent+1) << (type) << "\t\t" #var " = " << (var) << endl
#ifdef _TYPE_NAME_HXX_
#	define DUMP_TYPE(var) 			DUMP_TYPE_NM(var,type_name(var))
#else
#	define DUMP_TYPE(var) 			DUMP(var)
#endif
#define DUMP_OBJ(obj) 				_ost << INDENT(_indent+1) << "Dump of object: " << #obj << "..." << endl; (obj).dump(_ost,_indent+1)
#define DUMP_POBJ(pobj) 			DUMP_PTR(pobj); if (pobj) (pobj)->dump(_ost,_indent+1)
#define DUMP_BASE(type) 			type::dump(_ost,_indent+1)
#define DUMP_MSG(s) 				_ost << INDENT(_indent+1) << (s) << endl
#define DUMP_OSTREAM() 				_ost
#define DUMP_END() 					_ost << INDENT(_indent) << "End dump of " << _name << endl
// stops at max count or end of list value
#define DUMP_ARRAYT(ptr,max,eol)	_ost << INDENT(_indent+1) << #ptr << ":" << endl; ++_indent; \
                                    for (int _idx = 0; ptr && _idx < max && ptr[_idx] != eol; ++_idx) \
                                    {    _ost << INDENT(_indent) << #ptr "[" << _idx << "] = " << ptr[_idx] << endl; \
									} --_indent
// stops at max count
#define DUMP_ARRAYC(ptr,max)		_ost << INDENT(_indent+1) << #ptr << ":" << endl; ++_indent; \
                                    for (int _idx = 0; ptr && _idx < max; ++_idx) \
                                    {    _ost << INDENT(_indent) << #ptr "[" << _idx << "] = " << ptr[_idx] << endl; \
									} --_indent

#endif // _DEBUG_GOODIES_HXX_
