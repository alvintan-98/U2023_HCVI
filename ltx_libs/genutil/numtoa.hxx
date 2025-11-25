/*****************************************************************************************

Copyright (C) LTX Corp. 2001-2005 ALL RIGHTS RESERVED

Module : numtoa.hxx
Purpose: Convert integers to ASCII strings.

Tabs   : set at 4 places.

History:
	2001.05.16 - Michael Holman
		-Original
	2005.01.03 - Michael Holman
		-Convert to new C++ standard headers.
	2005.11.07 - Michael Holman
		-Removed numtoa::toa functions in favor of numtoa::itoa.
		-Added numtoa members: capacity, size, data, c_str
	2006.02.21 - Michael Holman
		-Added constructors for all supported types to numtoa.
		-Added operator operator const char*().
		-Added operator =() for supported types;

*****************************************************************************************/


#if !defined(NUMTOA_HXX)
#define NUMTOA_HXX

#ifndef STD_STREAMS_INCLUDED
#	include <iostream>
	using std::ostream;
#endif
#include "sizes.hxx"
#	include <limits.h>  // climits fails to compile under SC6.2



/*****************************************************************************
* *** numtoa ***
*
* DESCRIPTION:
*	Converts numbers to ASCII strings.
*	For signed integers, if the radix is 10 then a sign is given for
*	negative numbers. Otherwise the sign bit is stripped.
*	Interally contains a right-sized buffer. Naturally the contents are
*	changed on the next call to any of the itoa functions.
*****************************************************************************/
class numtoa
{
public:
	enum
	{	BUF_SIZE = INT_STRING_BUF_SIZE,
		MIN_RADIX = 2,
		MAX_RADIX = 36
	};

	numtoa()  : _size(0), _data(buf) { buf[0] = '\0'; }
	numtoa(char value, int radix = 10)  : _size(0), _data(buf)
	{	buf[0] = '\0';
		itoa(value, radix);
	}
	numtoa(short value, int radix = 10)  : _size(0), _data(buf)
	{	buf[0] = '\0';
		itoa(value, radix);
	}
	numtoa(int value, int radix = 10)  : _size(0), _data(buf)
	{	buf[0] = '\0';
		itoa(value, radix);
	}
	numtoa(long value, int radix = 10)  : _size(0), _data(buf)
	{	buf[0] = '\0';
		itoa(value, radix);
	}
	numtoa(long long value, int radix = 10)  : _size(0), _data(buf)
	{	buf[0] = '\0';
		itoa(value, radix);
	}
	numtoa(unsigned char value, int radix = 10)  : _size(0), _data(buf)
	{	buf[0] = '\0';
		itoa(value, radix);
	}
	numtoa(unsigned short value, int radix = 10)  : _size(0), _data(buf)
	{	buf[0] = '\0';
		itoa(value, radix);
	}
	numtoa(unsigned int value, int radix = 10)  : _size(0), _data(buf)
	{	buf[0] = '\0';
		itoa(value, radix);
	}
	numtoa(unsigned long value, int radix = 10)  : _size(0), _data(buf)
	{	buf[0] = '\0';
		itoa(value, radix);
	}
	numtoa(unsigned long long value, int radix = 10)  : _size(0), _data(buf)
	{	buf[0] = '\0';
		itoa(value, radix);
	}
	~numtoa() {}

	size_t		capacity()  const	{ return BUF_SIZE-1; }
	size_t		size()		const	{ return _size; }
	const char* data()		const	{ return _data; }
	const char* c_str()		const	{ return _data; }
	operator const char*()  const   { return _data; }  // syntax allows using object as const char*

	// convert integer and return a pointer to the start of the string
	const char* itoa(int value, int radix = 10);

	numtoa& operator =(char value)               { itoa(value); return *this; }
	numtoa& operator =(short value)              { itoa(value); return *this; }
	numtoa& operator =(int value)                { itoa(value); return *this; }
	numtoa& operator =(long value)               { itoa(value); return *this; }
	numtoa& operator =(long long value)          { itoa(value); return *this; }
	numtoa& operator =(unsigned char value)      { itoa(value); return *this; }
	numtoa& operator =(unsigned short value)     { itoa(value); return *this; }
	numtoa& operator =(unsigned int value)       { itoa(value); return *this; }
	numtoa& operator =(unsigned long value)      { itoa(value); return *this; }
	numtoa& operator =(unsigned long long value) { itoa(value); return *this; }

private:
	size_t		_size;
	const char* _data;
	char		buf[BUF_SIZE];
};

inline ostream& operator<<(ostream& ost, const numtoa& obj)
{	return ost << "numtoa: " << obj.c_str();
}

#endif // NUMTOA_HXX
