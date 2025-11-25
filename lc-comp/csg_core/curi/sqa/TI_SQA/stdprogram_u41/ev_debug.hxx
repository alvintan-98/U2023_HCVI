 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : ev_debug.hxx                
        VERSION NO.     : 1.1
        FILE CREATED    : 11/29/12 14:31:33
        PREVIOUS DELTA  : 02/26/04 13:49:19
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.ev_debug.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  ev_debug.hxx                     ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     02/26/04    First release of ev_debug at TI      ***/
/***                                                                 ***/
/***********************************************************************/

/*****************************************************************************************

  Copyright (C) LTX Corp. 2003 ALL RIGHTS RESERVED

  Description:
	General definitions for enVision modules for debugging and compatibility.

  Tabs   : 4 places.

  History:
	2003.11.17 - Michael Holman
		-Original: Moved enVision-specific definitions here from debug_goodies.hxx.
*****************************************************************************************/
#ifndef	_EV_STD_HXX_
#define	_EV_STD_HXX_

#ifdef ExtIntfMID_HXX
#	define NO_USE_EV_ASSERT	// !! EV_ASSERT not working in EIMs
#endif


// Assertions use stringize operator so that message displays the condition that failed.
// ASSERT_FAIL_ACTION is what happens when an assert fails or internal error occurs (aside
// from printing a message). If using EV_ASSERT then the action is do nothing (i.e. don't
// terminate).
#if !defined (STAND_ALONE)
#	include <primitives.h> // use the enVision assertion macro which calls error tool
#	if defined (EV_ASSERT5) && !defined (NO_USE_EV_ASSERT)
#		if defined (ENABLE_DEBUG) // make sure primitives.h is defining a functional EV_ASSERT5
#			if defined (ASSERT_MESSAGE)
#				undef ASSERT_MESSAGE
#			endif
#			define ASSERT_MESSAGE(prefix, expstr, suffix, file, line)	EV_ASSERT5(0, "%s: \"%s\"%s in %s at %d", (prefix), (expstr), (suffix), (file), (line))
#		endif
#		if !defined (MODULE_TEST)
#			if defined (ASSERT_FAIL_ACTION)
#				undef  ASSERT_FAIL_ACTION
#			endif
#			define ASSERT_FAIL_ACTION()		// never terminate even in DEBUG
#		endif
#	endif
#endif

#ifndef	_DEBUG_GOODIES_HXX_
#	include "debug_goodies.hxx"
#endif


// Debug dumps are used in special class functions that print the contents of
// class variables. These functions are available in production code and so the
// macros below are not to be gated by the DEBUG macro switch.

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
		<< INDENT(_indent+2) << #var << " = " << (var) << " is of type " << VarType(var) << endl
#define DEBUGDUMP_MSG(s) \
	_ost << INDENT(_indent+1) << (s) << endl
#define DEBUGDUMP_OBJ(obj) 		_ost << INDENT(_indent+1) << "DebugDump of object: " << #obj << "..." << endl; (obj).DebugDump(fp,_indent+1)
#define DEBUGDUMP_POBJ(pobj) 	DEBUGDUMP_PTR(pobj); if (pobj) (pobj)->DebugDump(fp,_indent+1)
#define DEBUGDUMP_BASE(type) 	type::DebugDump(fp,_indent+1)
#define DEBUGDUMP_OSTREAM() 	_ost
#define DEBUGDUMP_END() \
	_ost << INDENT(_indent) << "End of DebugDump of " << _name << endl


#endif // _EV_STD_HXX_
