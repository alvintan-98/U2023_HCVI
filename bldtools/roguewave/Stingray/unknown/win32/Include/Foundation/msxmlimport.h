/////////////////////////////////////////////////////////////////////////////
// msxmlimport.h : Common header for importing the MSXML typelibrary information
//
// Stingray Software Foundation Library
// Copyright © 1999, 2002 Rogue Wave Software Inc.
// All rights reserved.
//

#pragma once

#ifndef __MSXMLIMPORT_H__
#define __MSXMLIMPORT_H__

#if !defined(_SFL)
#define _SFL
#endif

// Include this common header for importing the MSXML type information. This workaround is necessary
// as the IA64 compiler fails to ignore multiple #import directives causing errors. 

#import "msxml.dll" rename_namespace("xml")

#endif	//__MSXMLIMPORT_H__	
