#ifndef __ASL_HEADERS_H_INCLUDED__


// ASL code is bounded on 1 byte structure alignments, this is not the default as used by CURI
// So, instead of rebuilding CURI to 1 byte and all that entails, we just pack the ASL header
// structures to their pre-defined alignments.

#pragma pack ( push, aslHeaderPacks, 1 )

// _USRDLL is causing issues at link time due to method in UserCode.h
// We turn it off for ASL headers and turn it back on later.

#ifdef _USRDLL
#undef _USRDLL
#define _USRDLL_NEEDED
#endif

// Visual Studio 6.0 does not know about this pragma, so only set for the .NET compilers.
// This is ok, as for scoping defaults to non-conform in VS6.0 
#if (_MSC_VER > 1200)
#pragma conform(forScope, push, i, off) // ASL header misc.h uses variable declarations in for loop initilizers
#endif

#include <handler.h>

#ifdef ASL2CURI_USE_MAPMEM
#include <mapmem.h>
#endif

#ifdef ASL2CURI_USE_DEVLEOP
#include <develop.h>
#endif

#ifdef _USRDLL_NEEDED
#undef _USRDLL_NEEDED
#endif


// Visual Studio 6.0 does not know about this pragma
#if (_MSC_VER > 1200)
#pragma conform(forScope, push, i, on) // ASL header misc.h, turn warnings back on for all non-ASL code.
#endif

#pragma pack ( pop, aslHeaderPacks )

#ifdef _HANDLER_PRE_50_HEADER_SWITCH_
#ifndef MAX_SITE_IN_TTL_ASLHANDLER
// These are for asl 4.72.15
#define MAX_SITE_IN_TTL_ASLHANDLER MAX_SITE_IN_ASLHANDLER
#pragma warning( disable : 4251 ) 
#endif
#endif


// Put here for the moment to allow all modules to have access, however will move into seperate
// header later.
#include "vate_debug_module.h"

#define __ASL_HEADERS_H_INCLUDED__
#endif // __ASL_HEADERS_H_INCLUDED__
