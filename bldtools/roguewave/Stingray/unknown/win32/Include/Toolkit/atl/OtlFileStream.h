// OtlFileStream.h
// Copyright © 1999, 2002 Rogue Wave Software Inc.  
// All Rights Reserved

#ifndef __OTLFILESTREAM_H__
#define __OTLFILESTREAM_H__

#ifndef __OTLBASE_H__
	#error otlfilestream.h requires otlbase.h to be included first
#endif

#include <foundation\persistence\FileStream.h>

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000


// Implemented in terms of CFileStream class in SFL
// Names kept for backwards compatibility.

#define IID_IOTLFile IID_IFileStream

typedef stingray::foundation::IFileStream IOTLFile;


namespace StingrayOTL
{

	typedef stingray::foundation::CFileStream COtlFileStream;

};	// namespace StingrayOTL

#endif // __OTLFILESTREAM_H__
