/*************************************************************************\    
* (c) Copyright 2002-2009 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * Shared macros to support debug builds.
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

#pragma once

#ifdef DEBUG 
#ifndef COSMOS_DEBUG_BUILD 
#define COSMOS_DEBUG_BUILD 
#endif
#endif

#ifdef COSMOS_DEBUG_BUILD 
//-----------------------------------------------------------------------------
/*! @def COSMOS_DEBUG_EXEC 
 A macro to conditionally execute some code, only when the software
 is build in a debug mode (i.e. when the COSMOS_DBUG_BUILD
 macro defined).
 */
//-----------------------------------------------------------------------------
#define COSMOS_DEBUG_EXEC(code) code
#else
#define COSMOS_DEBUG_EXEC(code)
#endif

