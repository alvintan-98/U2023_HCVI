// OtlCollection.h
// Copyright © 1999, 2002 Rogue Wave Software Inc.  
// All Rights Reserved

#ifndef __OTLCOLLECTION_H__
#define __OTLCOLLECTION_H__

#ifndef __OTLBASE_H__
	#error otlcollection.h requires otlbase.h to be included first
#endif

#ifndef __ATLBASE_H__
	#error otlcollection.h requires atlbase.h to be included first
#endif


#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

namespace StingrayOTL
{

/////////////////////////////////////////////////////////////////////////////
// COtlSimpleVector

#if _ATL_VER >= 0x0300

template < class T >
class COtlSimpleVector : public CSimpleArray<T>
{
public:
	typedef T* iterator;

public:

	iterator begin()
	{ 
		return (iterator)(GetSize() ? GetData() : NULL);
	}

	iterator end()
	{
		iterator itEnd = NULL;
		if(GetSize())
		{
			itEnd = &m_aT[GetSize() - 1];
			itEnd++;
		}
		return itEnd;
	}

	iterator erase(iterator nStart, iterator nEnd)
	{
		int nCount = GetSize();
		if( nCount && nStart && nEnd && (nEnd >= nStart) )
		{
			// check for begin/end case
			if( nStart == GetData() && nEnd >= &m_aT[nCount - 1] )
			{
				RemoveAll();
				return NULL;
			}
			else
			{
				if( nEnd > &m_aT[nCount - 1] )
					nEnd = &m_aT[nCount - 1];

				for( iterator it = nEnd; (it != NULL) && (it >= nStart) ; it-- )
					Remove(*it);

				return it;
			}
		}

		return NULL;
	}

	UINT size() const
	{ 
		return (UINT)(GetSize()); 
	}

	void push_back( T& x )
	{ 
		Add(x);
	}


};	// class COtlSimpleVector

#endif // _ATL_VER >= 0x0300


};	// namespace StingrayOTL

#endif // __OTLCOLLECTION_H__
