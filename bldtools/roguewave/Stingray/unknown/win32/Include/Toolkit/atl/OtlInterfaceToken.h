// OtlInterfaceToken.h
// Copyright © 1999, 2002 Rogue Wave Software Inc.  
// All Rights Reserved

#ifndef __OTLINTERFACETOKEN_H__
#define __OTLINTERFACETOKEN_H__

#ifndef __OTLBASE_H__
	#error otlinterfacetoken.h requires otlbase.h to be included first
#endif

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

namespace StingrayOTL
{

/////////////////////////////////////////////////////////////////////////////
// COtlInterfaceToken
// encapsulates interthread marshaling of an interface to another apartment


template <class I>
class COtlInterfaceToken
{
public:

	COtlInterfaceToken( I* p ) : m_pstream(0), m_p(0)
	{ 
		OTLASSERT(p);
		MarshalInterface(p);
	}

	COtlInterfaceToken( COtlInterfaceToken<I>& a) : m_pstream(a.m_pstream), m_p(a.m_p)
	{
		// take ownership of the stream from the source. The source is no longer valid.
		a.m_pstream = 0;
	}

	~COtlInterfaceToken()
	{
		if(m_pstream)
		{	// was never unmarshaled
			AtlFreeMarshalStream(m_pstream);
			m_pstream = 0;
		}
	}


	I* GetInterface()
	{
		if(m_pstream == 0)		// already unmarshaled
			return m_p;

		void * p = 0;
		if(SUCCEEDED(::CoGetInterfaceAndReleaseStream( m_pstream, __uuidof(I), &p)))
			m_p = (I*)p;
		else
			m_p = 0;
	
		m_pstream = 0;
		return m_p;
	}

	I* operator->()	{ return GetInterface(); }

	void MarshalInterface(I* p)
	{
		OTLASSERT(m_pstream == 0 );
		OTLASSERT(p);
		m_p = 0;
		HRESULT hr = ::CoMarshalInterThreadInterfaceInStream( __uuidof(I), p, &m_pstream);
		if (FAILED(hr)) m_pstream = 0;
	}

public:
   CComPtr<I> m_p;
   IStream* m_pstream;
};



};	// namespace StingrayOTL

#endif // __OTLINTERFACETOKEN_H__
