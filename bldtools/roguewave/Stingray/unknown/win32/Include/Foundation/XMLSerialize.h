/////////////////////////////////////////////////////////////////////////////
// XMLSerialize.h : SFL XML Serialization Framework 
//
// Stingray Foundation Library
// Copyright © 1999, 2002 Rogue Wave Software Inc.
// All rights reserved.
//

#pragma once

#if !defined(_SFL)
#define _SFL
#endif

#if !defined(__SFL_BWDEFINES_H) && !defined(_SFLBWCONFIG_H_)
#include "foundation\BWDef.h"
#endif //_SFLBWCONFIG_H_

#include <Foundation\sflcommon.h>

#ifdef _SFL_MFC_SUPPORT

#ifndef SFL_BLD_XMLSERCORE
#pragma message("Warning! The Stingray Foundation Library was built without the XML Serialization option.")
#pragma message("To enable XML serialization, please run the SFL build wizard, select this option and rebuild the library.")
#endif // SFL_BLD_XMLSERCORE

#include <foundation\XMLSerCore\XMLArch.h>
#include <foundation\XMLSerCore\XMLFTRFactory.h>
#include <foundation\XMLSerCore\XMLValueTypes.h>
#include <foundation\XMLSerCore\XMLCollFormatters.h>
#include <foundation\XMLSerCore\XMLCTEb64qp.h>

// If this header is being included from an application, then it is safe to assume that a definition of ATL _Module is present
#if defined(__ATLBASE_H__) && defined(__ATLCOM_H__)
#include <foundation\XMLSerCore\XMLDocAdapter.h>
#endif	// ATL

#endif // _SFL_MFC_SUPPORT




