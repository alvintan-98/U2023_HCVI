/*****************************************************************************************

  Copyright (C) LTX Corp. 2001-2003 ALL RIGHTS RESERVED

  Description:
	Many macros and functions (mostly inline) for debugging.

	This module is for use by both Sun and GNU compilers.

	If this is used in a module that runs outside of enVision then the macro STAND_ALONE
	should be defined before including.

  Tabs   : 4 places.

  History:
	2001.02.09 Michael Holman
		-Original
	2001.05.16 Michael Holman
    	-Updated debug dump macros.
	2001.08.09 Michael Holman
		-Added DBG_ARRAY macros.
		-Changed from boolean to bool.
	2002.08.07 - Michael Holman
		-Fixed up troublesome pretty_print_ptr due to new compiler warnings.
	2002.09.06 - Michael Holman
		-Moved _Assert_, _Internal_, _Verify_ to debug_goodies.cxx for V6 compiler.
	2003.06.10 - Michael Holman
		-Renamed VarType to _var_type_str_ to avoid name conflict.
		-Considerable cleanup of asertion macros and inlines to allow all code to reside
		 back in the hxx.
*****************************************************************************************/
#ifndef	_DEBUG_GOODIES_HXX_
#define	_DEBUG_GOODIES_HXX_

#if defined	(DEBUG_VERBOSE) && !defined (DEBUG)
#	define DEBUG
#endif
#if defined	(DEBUG) && defined(NDEBUG)
#	undef NDEBUG
#endif

#define NO_USE_EV_ASSERT	// !!! EV_ASSERT not working in EIMs

// By default do a stack dump with assertion failure
#if !defined (ASSERT_STACK_DUMP) && !defined (NO_ASSERT_STACK_DUMP)
#	define ASSERT_STACK_DUMP
#endif

#if defined (ASSERT_STACK_DUMP)
#	include <stdlib.h> 		// for system()
#	include <sys/types.h>	// for getpid()
#	include <unistd.h> 		// for getpid()
#	ifdef _STACK_DUMP_CMD_
#		undef _STACK_DUMP_CMD_
#	endif
#	ifdef __SUNPRO_CC
#		define _STACK_DUMP_CMD_ "/usr/proc/bin/pstack %d | /opt/SUNWspro/bin/c++filt"
#	else
#		define _STACK_DUMP_CMD_ "/usr/proc/bin/pstack %d"
#	endif
	inline void _pstack_()
	{
		char cmd[BUFSIZ];
		sprintf(cmd, _STACK_DUMP_CMD_, static_cast<int>(getpid()));
		system(cmd);
	}
#	define STACK_DUMP() _pstack_()
#	ifdef DEBUG
#		define DBG_STACK_DUMP() _pstack_()
#	else
#		define DBG_STACK_DUMP()
#	endif
#else
#	define STACK_DUMP()
#	define DBG_STACK_DUMP()
#endif


// MODULE_TEST is defined when compiling a C++ module in a module self-test mode.
// STAND_ALONE is defined when compiliing a module for use outside of the enVision
// enVision environment. This does not mean that it does not work with enVision,
// but rather that it does not run directly within one of the enVision executables.
// The effect is that if STAND_ALONE is defined assertions using the ASSERT and
// other macros will cause an abort (unless overridden using ASSERT_FAIL_ACTION)
// whereas in the other case ASSERT calls EV_ASSERT so that the error tool is
// invoked rather than terminating the application. Also, STAND_ALONE causes some
// functions to be defined that are normally part of the enVision environment and
// would thus be unavailable to stand-alone executables.
#if defined (USE_EV_ASSERT)
#	undef USE_EV_ASSERT
#endif

#if defined (STAND_ALONE)
#	if !defined (ASSERT_FAIL_ACTION)
#		define ASSERT_FAIL_ACTION() STACK_DUMP(); abort()
#	endif
#	define INDENT(i)	Indent((i))
	inline const char* Indent(int indent)
	{	static const char tabs[] = "\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t";
		const int max_val = sizeof(tabs)/sizeof(tabs[0])-1;
		static const char* tabs_end = &tabs[max_val];
		if (indent > max_val || indent < 0) { return tabs; }
		return tabs_end - indent;
	}
#else // not STAND_ALONE
#	include <BaseSharedObject.hxx>
#	define INDENT(i)	BaseSharedObject::Indent((i))
#	if defined (EV_ASSERT0) && !defined (NO_USE_EV_ASSERT)
#		include <primitives.h>
#		define USE_EV_ASSERT
#		if defined (ASSERT_FAIL_ACTION)
#			undef  ASSERT_FAIL_ACTION
#		endif
#		define ASSERT_FAIL_ACTION()	STACK_DUMP() 	// never terminate even in DEBUG
#	endif
#endif


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#if defined (GCC)
#include <mtplib/ev_iostream.hxx>
#else
#include <iostream.h>
#include <fstream.h>
#include <iomanip.h>
#endif
#include <ctype.h>

#include "std_globs.hxx"

// To send debug out put to a stream other than cerr, redefine CERR to the desired stream
// before including this file
#if !defined (CERR)
#	define CERR	cerr
#endif


// Assertions use stringize operator so that message displays the condition that failed.
// ASSERT_FAIL_ACTION is what happens when an assert fails or internal error occurs (aside
// from printing a message). If ASSERT_FAIL_ACTION is undefined the default action is to
// execute STACK_DUMP() (which may or may not be defined as anything) and abort.
// If TERMINATE_EXIT is defined then it will exit with EXIT_FAILURE status rather than abort.
#if !defined (ASSERT_FAIL_ACTION)
#	if defined (TERMINATE_EXIT)
#		define ASSERT_FAIL_ACTION() STACK_DUMP(); exit(EXIT_FAILURE)
#	else
#		define ASSERT_FAIL_ACTION() STACK_DUMP(); abort()
#	endif
#endif


inline void _assert_message_(const char* intro, const char* expstr, const char* file, int line)
{
#ifdef USE_EV_ASSERT
	ev_assert_fail(file, line, 1, "%s: \"%s\"", intro, expstr); // arg3 is a severity flag: 1= fatal
#else
#if defined (__SUNPRO_CC) && ((__SUNPRO_CC <= 0x500) || (__SUNPRO_CC >= 0x510))
		fprintf(stderr, "%s: \"%s\" failed in %s at %d", intro, expstr, file, line);
#	else
		CERR << intro << ": \""<< expstr<< "\" failed in "<<file<<" at "<< line;
#	endif
#endif
}

// Despite appearances the overhead is very small: no function calls unless there is
// an error so typically there is just one equal/not-equal to zero test.
inline void _Assert_(bool exp, const char* expstr, const char* file, int line)
{
	if (!exp)
	{	_assert_message_("Assertion failed", expstr, file, line);
		ASSERT_FAIL_ACTION();
	}
}


inline void _Internal_(const char* str, const char* file, int line)
{
	_assert_message_("Internal error", str, file, line);
	ASSERT_FAIL_ACTION();
}


inline bool _Verify_(bool exp, const char* expstr, const char* file, int line)
{
	if (!exp)
	{	_assert_message_("Verification failed", expstr, file, line);
	}
	return exp;
}

inline bool _VerifyF(bool exp, const char* expstr, const char* file, int line)
{
	_Verify_(!exp, expstr, file, line);
	return exp;
}


// ASSERT may or may not be present in production code
#ifdef	ASSERT
#	undef	ASSERT
#endif
#ifdef	NO_ASSERT
#	define ASSERT(exp)
#else
//#	define ASSERT(exp)		_Assert_((exp), "(" #exp ")", __FILE__, __LINE__)
#	define ASSERT(exp)		{if(!(exp)){_assert_message_("Assertion failed", "(" #exp ")", __FILE__, __LINE__);ASSERT_FAIL_ACTION();}}
#endif	// NO_ASSERT


// DBG_ASSERT is never present in production code
#ifdef	DBG_ASSERT
#	undef	DBG_ASSERT
#endif
#ifdef DEBUG
//#	define DBG_ASSERT(exp)	_Assert_((exp), "(" #exp ")", __FILE__, __LINE__)
#	define DBG_ASSERT(exp)	{if(!(exp)){_assert_message_("Assertion failed", "(" #exp ")", __FILE__, __LINE__);ASSERT_FAIL_ACTION();}}
#else
#	define DBG_ASSERT(exp)
#endif


// INTERNAL_ERROR is always available even in production
#ifdef	INTERNAL_ERROR
#	undef	INTERNAL_ERROR
#endif
//#define INTERNAL_ERROR(s)	_Internal_((s), __FILE__, __LINE__)
#define INTERNAL_ERROR(s)	{_assert_message_("Internal error", (s), __FILE__, __LINE__);ASSERT_FAIL_ACTION();}

#ifdef	UNDEF_CASE
#	undef	UNDEF_CASE
#endif
//#define UNDEF_CASE()		_Internal_("Undefined case", __FILE__, __LINE__)
#define UNDEF_CASE()		{_assert_message_("Internal error", "Undefined case", __FILE__, __LINE__);ASSERT_FAIL_ACTION();}


// VERIFY is always present even in production code. It returns a boolean: TRUE if exp is TRUE.
// Usage: if (!VERIFY(ptr != NULL)) { return ERROR; } // prints error message if untrue
// Use VERIFYF to verify that an expression is false. VERIFYT equals VERIFY.
#ifdef	VERIFY
#	undef	VERIFY
#endif
#ifdef	VERIFYT
#	undef	VERIFYT
#endif
#ifdef	VERIFYF
#	undef	VERIFYF
#endif
#define VERIFY(exp) 	_Verify_((exp), "(" #exp ")",  __FILE__, __LINE__)
#define VERIFYT(exp) 	_Verify_((exp), "(" #exp ") == TRUE",  __FILE__, __LINE__)
#define VERIFYF(exp) 	_VerifyF((exp), "(" #exp ") == FALSE", __FILE__, __LINE__)



// This is to print pointer addresses to ostreams formatted differently than the
// default pre-defined way. The default way with Sun 4.2 is with a variable width.
// This uses a fixed width (set by enum WIDTH) in hex with a "0x" prefix.
struct pretty_print_ptr
{
	enum { WIDTH = 8 };
	pretty_print_ptr(const void* p) { ptr = reinterpret_cast<long int>(p); }
	//operator const void*() const    { return ptr; }  // syntax allows using object as const void*
	ostream& print(ostream& os)
	{	int w = os.width();
		os.width(WIDTH);
		return os << hex << ptr << dec;
		// os.width(w);
	}
	long int ptr;
};
inline ostream& operator<<(ostream& os, pretty_print_ptr p)
{	return p.print(os);
}
// gcc compiler now chokes on reference
//inline ostream& operator<<(ostream& os, pretty_print_ptr& p)
//{	return p.print(os);
//}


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


// macros for easier DebugDump code
#if defined (EVC_RUNTIME_HXX)
#	define DEBUGDUMP_OBJ_NAME()	_ost << INDENT(_indent) << "Test Object Name: " << EV_NS(evc_RunTime::GetTestObjectName()) << endl
#else
#	define DEBUGDUMP_OBJ_NAME()
#endif
#define DEBUGDUMP_BEGIN(fp,indent,name) \
	ofstream _ost(fileno(fp)); int& _indent = (indent); const char* _name = (name)?name:"<NULL>"; \
	_ost << INDENT(_indent) << "Begin DebugDump of " << _name \
	    << ": this = " << pretty_print_ptr(this) << endl; \
	DEBUGDUMP_OBJ_NAME()
#define DEBUGDUMP(var) \
	_ost << INDENT(_indent+1) << "DebugDump for " << #var << " of expression: EXPR_BASIC_CPLUSPLUS\n" \
		<< INDENT(_indent+2) << #var << " = " << (var) << endl
#define DEBUGDUMP_HEX(var) \
	_ost << INDENT(_indent+1) << "DebugDump for " << #var << " of expression: EXPR_BASIC_CPLUSPLUS\n" \
		<< INDENT(_indent+2) << #var << " = 0x" << hex << (var) << dec << endl
#define DEBUGDUMP_PTR(var) \
	_ost << INDENT(_indent+1) << "DebugDump for " << #var << " of expression: EXPR_BASIC_CPLUSPLUS\n" \
		<< INDENT(_indent+2) << #var << " = " << pretty_print_ptr(var) << endl
#define DEBUGDUMP_STR(var) \
	_ost << INDENT(_indent+1) << "DebugDump for " << #var << " of expression: EXPR_BASIC_CPLUSPLUS\n" \
		<< INDENT(_indent+2) << #var << " = \"" << ((var)?((const char*)(var)):"<NULL>") << "\"" << endl
#define DEBUGDUMP_CHAR(var) \
	_ost << INDENT(_indent+1) << "DebugDump for " << #var << " of expression: EXPR_BASIC_CPLUSPLUS\n" \
		<< INDENT(_indent+2) << #var << " = \'" << (var) << "\' = 0x" << hex << (int)(var) << dec << endl
#define DEBUGDUMP_BOOL(var) \
	_ost << INDENT(_indent+1) << "DebugDump for " << #var << " of expression: EXPR_BASIC_CPLUSPLUS\n" \
		<< INDENT(_indent+2) << #var << " = " << ((var) ? "TRUE" : "FALSE") << " is of type boolean" << endl
#define DEBUGDUMP_TYPE_NM(var,type) \
	_ost << INDENT(_indent+1) << "DebugDump for " << #var << " of expression: EXPR_BASIC_CPLUSPLUS\n" \
		<< INDENT(_indent+2) << #var << " = " << (var) << " is of type " << (type) << endl
#define DEBUGDUMP_TYPE(var) \
	_ost << INDENT(_indent+1) << "DebugDump for " << #var << " of expression: EXPR_BASIC_CPLUSPLUS\n" \
		<< INDENT(_indent+2) << #var << " = " << (var) << " is of type " << _var_type_str_(var) << endl
#define DEBUGDUMP_MSG(s) \
	_ost << INDENT(_indent+1) << (s) << endl
#define DEBUGDUMP_OBJ(obj) 		_ost << INDENT(_indent+1) << "DebugDump of object: " << #obj << "..." << endl; (obj).DebugDump(fp,_indent+1)
#define DEBUGDUMP_POBJ(pobj) 	DEBUGDUMP_PTR(pobj); if (pobj) (pobj)->DebugDump(fp,_indent+1)
#define DEBUGDUMP_BASE(type) 	type::DebugDump(fp,_indent+1)
#define DEBUGDUMP_OSTREAM() 	_ost
#define DEBUGDUMP_END() \
	_ost << INDENT(_indent) << "End of DebugDump of " << _name << endl

// macros for simpler (IMHO better) dump output; designed for dump(ostream& ost, int indent)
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
#define DUMP_STR(var) 				_ost << INDENT(_indent+1) << #var " = \"" << ((var)?((const char*)(var)):"<NULL>") << "\"" << endl
#define DUMP_CHAR(var) 				_ost << INDENT(_indent+1) << #var " = \'" << (var) << "\' = 0x" << hex << (int)(var) << dec << endl
#define DUMP_BOOL(var) 				_ost << INDENT(_indent+1) << #var " = " << ((var) ? "TRUE" : "FALSE") << endl
#define DUMP_TYPE(var) 				_ost << INDENT(_indent+1) << _var_type_str_(var) << "\t\t" #var " = " << (var) << endl
#define DUMP_TYPE_NM(var,type) 		_ost << INDENT(_indent+1) << (type) << "\t\t" #var " = " << (var) << endl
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

#if defined (HAVE_BOOL)
inline const char* _var_type_str_(bool)					{ return "bool"; }
inline const char* _var_type_str_(bool*)				{ return "bool*"; }
inline const char* _var_type_str_(bool**)				{ return "bool**"; }
inline const char* _var_type_str_(const bool*)			{ return "const bool*"; }
#endif
inline const char* _var_type_str_(char)					{ return "char"; }
inline const char* _var_type_str_(short)				{ return "short"; }
inline const char* _var_type_str_(int)					{ return "int"; }
inline const char* _var_type_str_(long)					{ return "long"; }
inline const char* _var_type_str_(long long)			{ return "long long"; }
inline const char* _var_type_str_(float)				{ return "float"; }
inline const char* _var_type_str_(double)				{ return "double"; }
inline const char* _var_type_str_(long double)			{ return "long double"; }
inline const char* _var_type_str_(unsigned char)		{ return "unsigned char"; }
inline const char* _var_type_str_(unsigned short)		{ return "unsigned short"; }
inline const char* _var_type_str_(unsigned int)			{ return "unsigned int"; }
inline const char* _var_type_str_(unsigned long)		{ return "unsigned long"; }
inline const char* _var_type_str_(unsigned long long)	{ return "unsigned long long"; }
inline const char* _var_type_str_(char*)				{ return "char*"; }
inline const char* _var_type_str_(short*)				{ return "short*"; }
inline const char* _var_type_str_(int*)					{ return "int*"; }
inline const char* _var_type_str_(long*)				{ return "long*"; }
inline const char* _var_type_str_(long long*)			{ return "long long*"; }
inline const char* _var_type_str_(float*)				{ return "float*"; }
inline const char* _var_type_str_(double*)				{ return "double*"; }
inline const char* _var_type_str_(long double*)			{ return "long double*"; }
inline const char* _var_type_str_(unsigned char*)		{ return "unsigned char*"; }
inline const char* _var_type_str_(unsigned short*)		{ return "unsigned short*"; }
inline const char* _var_type_str_(unsigned int*)		{ return "unsigned int*"; }
inline const char* _var_type_str_(unsigned long*)		{ return "unsigned long*"; }
inline const char* _var_type_str_(unsigned long long*)	{ return "unsigned long long*"; }
inline const char* _var_type_str_(const char*)			{ return "const char*"; }
inline const char* _var_type_str_(const short*)			{ return "const short*"; }
inline const char* _var_type_str_(const int*)			{ return "const int*"; }
inline const char* _var_type_str_(const long*)			{ return "const long*"; }
inline const char* _var_type_str_(const long long*)		{ return "const long long*"; }
inline const char* _var_type_str_(const float*)			{ return "const float*"; }
inline const char* _var_type_str_(const double*)		{ return "const double*"; }
inline const char* _var_type_str_(const long double*)	{ return "const long double*"; }
inline const char* _var_type_str_(const unsigned char*) { return "const unsigned char*"; }
inline const char* _var_type_str_(const unsigned short*){ return "const unsigned short*"; }
inline const char* _var_type_str_(const unsigned int*)	{ return "const unsigned int*"; }
inline const char* _var_type_str_(const unsigned long*) { return "const unsigned long*"; }
inline const char* _var_type_str_(const unsigned long long*){ return "const unsigned long long*"; }
inline const char* _var_type_str_(char**)  		    	{ return "char**"; }
inline const char* _var_type_str_(short**) 				{ return "short**"; }
inline const char* _var_type_str_(int**)			    { return "int**"; }
inline const char* _var_type_str_(long**)  		    	{ return "long**"; }
inline const char* _var_type_str_(long long**) 			{ return "long long**"; }
inline const char* _var_type_str_(float**) 				{ return "float**"; }
inline const char* _var_type_str_(double**)				{ return "double**"; }
inline const char* _var_type_str_(long double**)	    { return "long double**"; }
inline const char* _var_type_str_(unsigned char**) 		{ return "unsigned char**"; }
inline const char* _var_type_str_(unsigned short**)		{  return "unsigned short**"; }
inline const char* _var_type_str_(unsigned int**)       { return "unsigned int**"; }
inline const char* _var_type_str_(unsigned long**) 		{ return "unsigned long**"; }
inline const char* _var_type_str_(unsigned long long**) { return "unsigned long long**"; }
inline const char* _var_type_str_(void*)				{ return "void*"; }
inline const char* _var_type_str_(const void*)			{ return "const void*"; }
inline const char* _var_type_str_(void**)				{ return "void**"; }
inline const char* _var_type_str_(FILE*)				{ return "FILE*"; }
inline const char* _var_type_str_(istream)				{ return "istream"; }
inline const char* _var_type_str_(ostream)				{ return "ostream"; }
inline const char* _var_type_str_(iostream)				{ return "iostream"; }
inline const char* _var_type_str_(ifstream)				{ return "ifstream"; }
inline const char* _var_type_str_(ofstream)				{ return "ofstream"; }
//inline const char* _var_type_str_(iofstream)			{ return "iofstream"; }
inline const char* _var_type_str_(istream*)				{ return "istream*"; }
inline const char* _var_type_str_(ostream*)				{ return "ostream*"; }
inline const char* _var_type_str_(iostream*)			{ return "iostream*"; }
inline const char* _var_type_str_(ifstream*)			{ return "ifstream*"; }
inline const char* _var_type_str_(ofstream*)			{ return "ofstream*"; }
//inline const char* _var_type_str_(iofstream*)			{ return "iofstream*"; }
//inline const char* _var_type_str_(ostrstream)			{ return "ostrstream"; }
//inline const char* _var_type_str_(zstr)				{ return "zstr"; }

#endif // _DEBUG_GOODIES_HXX_
