/*****************************************************************************************

  Copyright (C) LTX Corp. 2001 ALL RIGHTS RESERVED

  Module : numtoa.cxx
  Purpose: Convert integers to ASCII strings.

  Tabs   : set at 4 places.

  History:
	2001.05.16 - Michael Holman
		-Original
	2006.08.15 - Michael Holman
		-Fix template calls for itoa(unsigned char/short..)
	2008.12.09 - Michael Holman
		-The _itoa_ function was not incrementing the length count for negative sign.
*****************************************************************************************/

#include "numtoa.hxx"
#include <cstring>	// for strcpy etc.
using std::strcpy;


template<class T> const char* _itoa_(char* s, size_t* pn, T v, T r);
template<class T> const char* _utoa_(char* s, size_t* pn, T v, T r);
template<class T> const char* _int_to_ascii_(T value, char* buf, size_t len, int radix);

const char* numtoa::itoa(int value, int radix)		          { _data = _itoa_(buf, &_size, value, radix); return _data; }


/*****************************************************************************
*	itoa functions initially based on public itoa.c code in USGS web site.
*	Apparently written by Peter Schweitzer.
*****************************************************************************/

/*****************************************************************************
* *** _itoa_ ***
*
* DESCRIPTION:
*	Generalized signed integer to ASCII conversion. This template is not made
*	public so that it wont be called with inappropriate types.
*	This version builds the string from the end of the buffer in reverse order
*	and assumes a buffer of size numtoa::BUF_SIZE.
*	This function should be a private member of numtoa class but Sun C++ 4.2
*	compiler does not support template member functions.
*****************************************************************************/
template<class T> const char* _itoa_(char* s, size_t* pn, T v, T r)
{
	s += numtoa::BUF_SIZE;
	*(--s) = '\0';
	size_t n = 0;
	if (r >= numtoa::MIN_RADIX && r <= numtoa::MAX_RADIX)
	{	int neg;
		if (v < 0)
		{	neg = 1;
			v = -v;
		}
		else { neg = 0; }
		do	// convert (digits in reverse order)
		{	T i = v % r;
			*(--s) = static_cast<char>(i) + (i <= 9 ? '0' : 'A');
			v /= r;
			++n;
		} while (v > 0);
		if (neg && r == 10) { *(--s) = '-'; ++n; }
	}
	*pn = n;
	return s;
}



/*****************************************************************************
* *** _utoa_ ***
*
* DESCRIPTION:
*	Generalized unsigned integer to ASCII conversion. This template is not made
*	public so that it wont be called with inappropriate types.
*	This version builds the string from the end of the buffer in reverse order
*	and assumes a buffer of size numtoa::BUF_SIZE.
*	This function should be a private member of numtoa class but Sun C++ 4.2
*	compiler does not support template member functions.
*****************************************************************************/
template<class T> const char* _utoa_(char* s, size_t* pn, T v, T r)
{
	s += numtoa::BUF_SIZE;
	*(--s) = '\0';
	size_t n = 0;
	if (r >= numtoa::MIN_RADIX && r <= numtoa::MAX_RADIX)
	{	do	// convert (digits in reverse order)
		{	T i = v % r;
			*(--s) = static_cast<char>(i) + (i <= 9 ? '0' : 'A');
			v /= r;
			++n;
		} while (v > 0);
	}
	*pn = n;
	return s;
}



