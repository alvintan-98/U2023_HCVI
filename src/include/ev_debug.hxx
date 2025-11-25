/*****************************************************************************************

Copyright (C) LTX Corp. 2003-2006 ALL RIGHTS RESERVED

Description:
	General definitions for enVision modules for debugging and compatibility.

Tabs   : 4 places.

History:
	2003.11.17 - Michael Holman
		-Original: Moved enVision-specific definitions here from debug_goodies.hxx.
	2004.03.16 - Michael Holman
		-Change DEBUGDUMP_TYPE to be conditionally defined based on whether the type name
		 module has been included; if not, it defaults to DEBUGDUMP.
	2004-08-20 - Michael Holman
		-Added DUMP_INDENT.
	2005-01-05 - Michael Holman
		-Add fdostream to make up for loss of file descriptor support in the std C++
		 streams (was never part of the standard but previously existed as an extension).
	2005-12-01 - Michael Holman
		-Clean up support for old/new headers and reflect changes in debug_goodies.
	2006-09-14 - Michael Holman
		-Changes for Linux.
*****************************************************************************************/

#ifndef	EV_DEBUG_HXX
#define	EV_DEBUG_HXX

#include <debug_goodies.hxx>
#if !defined(FILENO_CAPABLE_OSTREAM)
#		include <fdstream.hxx>  // for fdostream
#		define FILENO_CAPABLE_OSTREAM boost::fdostream
#		if defined(linux) && !defined(__USE_POSIX)
#			define __USE_POSIX  // for fileno under Linux
#		endif
#		include <cstdio>   		// for FILE*, fileno
		using std::FILE;
#		if !defined(linux)      // gcc/linux: fileno not in namespace std
			using std::fileno;
#		endif
#endif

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
#else
	inline const char* Indent(int i) { return indenting_string(i); }
#endif



// Debug dumps are used in special class functions that print the contents of
// class variables. These functions are available in production code and so the
// macros below are not to be gated by the DEBUG macro switch.

// macros for easier DebugDump code
#if !defined (DUMP_INDENT)
#	define DUMP_INDENT _dump_indent	// local variable used to hold the indent value
#endif

// Convert FILE* to C++ ostream for use in calling C++ stream oriented functions
// when given a FILE* by an old style interface/function such as DebugDump.
// FILE_PTR_STREAM: for pass-through temporary in call to C++ stream function
// (e.g. void DebugDump(FILE* fout, int indent) { dump(FILE_PTR_STREAM(fout), indent); })
#if defined (FILENO_CAPABLE_OSTREAM)
#	if defined(linux) // gcc 3.2.3 compiler can't handle conversion operator or implicit
#		define FILE_PTR_STREAM(fp)      FILENO_CAPABLE_OSTREAM(fileno(fp)).get_ostream()
#	else
#		define FILE_PTR_STREAM(fp)      FILENO_CAPABLE_OSTREAM(fileno(fp))
#	endif
#	define FILE_PTR_STREAM_DECL(fp) FILENO_CAPABLE_OSTREAM _ost(fileno(fp))
#else
#	define FILE_PTR_STREAM(fp)      CERR
#	define FILE_PTR_STREAM_DECL(fp) ostream& _ost = CERR
#endif

#if defined (EVC_RUNTIME_HXX)
#	define DEBUGDUMP_OBJ_NAME()	_ost << INDENT(DUMP_INDENT) << "Test Object Name: " << mull_str_safe(evc_RunTime::GetTestObjectName()) << '\n'
#else
#	define DEBUGDUMP_OBJ_NAME()
#endif
#define DEBUGDUMP_BEGIN(fp,indent,name) \
	FILE_PTR_STREAM_DECL(fp); \
	int& DUMP_INDENT = (indent); \
	const char* _name = (name) ? (name) : "in file " __FILE__; \
	_ost << INDENT(DUMP_INDENT) << "Begin DebugDump of " << _name \
	    << ": this = " << pretty_print_ptr(this) << '\n'; \
	DEBUGDUMP_OBJ_NAME()
#define DEBUGDUMP(var) \
	_ost << INDENT(DUMP_INDENT+1) << "DebugDump for " << #var << " of expression: EXPR_BASIC_CPLUSPLUS\n" \
		 << INDENT(DUMP_INDENT+2) << #var << " = " << (var) << '\n'
#define DEBUGDUMP_HEX(var) \
	_ost << INDENT(DUMP_INDENT+1) << "DebugDump for " << #var << " of expression: EXPR_BASIC_CPLUSPLUS\n" \
		 << INDENT(DUMP_INDENT+2) << #var << " = 0x" << hex << (var) << dec << '\n'
#define DEBUGDUMP_PTR(var) \
	_ost << INDENT(DUMP_INDENT+1) << "DebugDump for " << #var << " of expression: EXPR_BASIC_CPLUSPLUS\n" \
		 << INDENT(DUMP_INDENT+2) << #var << " = " << pretty_print_ptr(var) << '\n'
#define DEBUGDUMP_STR(var) \
	_ost << INDENT(DUMP_INDENT+1) << "DebugDump for " << #var << " of expression: EXPR_BASIC_CPLUSPLUS\n" \
		 << INDENT(DUMP_INDENT+2) << #var << " = \"" << ((var)?((const char*)(var)):"<NULL>") << "\"\n"
#define DEBUGDUMP_CHAR(var) \
	_ost << INDENT(DUMP_INDENT+1) << "DebugDump for " << #var << " of expression: EXPR_BASIC_CPLUSPLUS\n" \
		 << INDENT(DUMP_INDENT+2) << #var << " = \'" << (var) << "\' = 0x" << hex << (int)(var) << dec << '\n'
#define DEBUGDUMP_BOOL(var) \
	_ost << INDENT(DUMP_INDENT+1) << "DebugDump for " << #var << " of expression: EXPR_BASIC_CPLUSPLUS\n" \
		 << INDENT(DUMP_INDENT+2) << #var << " = " << ((var) ? "TRUE" : "FALSE") << " is of type boolean\n"
#define DEBUGDUMP_TYPE_NM(var,type) \
	_ost << INDENT(DUMP_INDENT+1) << "DebugDump for " << #var << " of expression: EXPR_BASIC_CPLUSPLUS\n" \
		 << INDENT(DUMP_INDENT+2) << #var << " = " << (var) << " is of type " << (type) << '\n'
#ifdef TYPE_NAME_HXX
#	define DEBUGDUMP_TYPE(var) \
	_ost << INDENT(_indent+1) << "DebugDump for " << #var << " of expression: EXPR_BASIC_CPLUSPLUS\n" \
		 << INDENT(_indent+2) << #var << " = " << (var) << " is of type " << type_name(var) << '\n'
#else
#	define DEBUGDUMP_TYPE(var)	DEBUGDUMP(var)
#endif
#define DEBUGDUMP_MSG(s) \
	_ost << INDENT(DUMP_INDENT+1) << (s) << '\n'
#define DEBUGDUMP_OBJ(obj) 		_ost << INDENT(DUMP_INDENT+1) << "DebugDump of object: " << #obj << "...\n"; (obj).DebugDump(fp,DUMP_INDENT+1)
#define DEBUGDUMP_POBJ(pobj) 	DEBUGDUMP_PTR(pobj); if (pobj) (pobj)->DebugDump(fp,DUMP_INDENT+1)
#define DEBUGDUMP_BASE(type) 	type::DebugDump(fp,DUMP_INDENT+1)
#define DEBUGDUMP_OSTREAM() 	_ost
#define DEBUGDUMP_END() \
	_ost << INDENT(DUMP_INDENT) << "End of DebugDump of " << _name << '\n'


#endif // EV_DEBUG_HXX
