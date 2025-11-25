
 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : numtoa.hxx                
        VERSION NO.     : 1.3
        FILE CREATED    : 11/29/12 14:31:30
        PREVIOUS DELTA  : 05/04/06 14:31:16
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.numtoa.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIHandler.hxx                    ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     05/17/01    First release of numtoa              ***/
/***  dvo   1.2     02/19/04    Cleanup and bug fixes from Michael   ***/
/***                            Holman visit February 2004           ***/
/***  dvo   1.3     05/04/06    Linux compile updates                ***/
/***                                                                 ***/
/***********************************************************************/

/*****************************************************************************************

  Copyright (C) LTX Corp. 2001 ALL RIGHTS RESERVED

  Module : numtoa.hxx
  Purpose: Convert integers to ASCII strings.

  Tabs   : set at 4 places.
 
  History:
	2001.05.16 - Michael Holman
		-Original
*****************************************************************************************/


#if !defined(_NUMTOA_HXX_)
#define _NUMTOA_HXX_

#include <string.h>
#include <mtplib/ev_iostream.hxx>

/*****************************************************************************
* *** numtoa ***
*
* DESCRIPTION:
*	Converts numbers to ASCII strings.
*	For signed integers, if the radix is 10 then a sign is given for
*	negative numbers. Otherwise the sign bit is stripped.
*	Interally contains a right-sized buffer. Naturally the contents are
*	changed on the next call to any of the toa functions.
*****************************************************************************/
class numtoa
{
public:
	enum
	{	INTEGER_STR_BUF_SIZE = 129,	// allow for 128 bit int in binary (worst case)
		MIN_RADIX = 2,
		MAX_RADIX = 36
	};

	numtoa()  { buf[0] = '\0'; }
	~numtoa() {}
	const char* toa(int value, int radix = 10);
	const char* toa(long value, int radix = 10);
	const char* toa(long long value, int radix = 10);
	const char* toa(unsigned int value, int radix = 10);
	const char* toa(unsigned long value, int radix = 10);
	const char* toa(unsigned long long value, int radix = 10);

	const char* itoa(int value, int radix = 10)                  { return toa(value, radix); }
	const char* ltoa(long value, int radix = 10)                 { return toa(value, radix); }
	const char* lltoa(long long value, int radix = 10)           { return toa(value, radix); }
	const char* utoa(unsigned int value, int radix = 10)         { return toa(value, radix); }
	const char* ultoa(unsigned long value, int radix = 10)       { return toa(value, radix); }
	const char* ulltoa(unsigned long long value, int radix = 10) { return toa(value, radix); }

	friend ostream& operator<<(ostream& ost, const numtoa& obj);

private:
	char	buf[INTEGER_STR_BUF_SIZE];
};

inline ostream& operator<<(ostream& ost, const numtoa& obj)
{	return ost << "numtoa: " << obj.buf;
}



// Plain function versions where caller is responsible for allocating a buffer
// of the right size. These are safe though since they take a buffer length param.
// Set the len to the full buffer size since the functions allow for the NUL.
// If the buffer is too small an empty string is returned.
const char* i_toa(int value, char* buf, size_t len, int radix = 10);
const char* l_toa(long value, char* buf, size_t len, int radix = 10);
const char* ll_toa(long long value, char* buf, size_t len, int radix = 10);
const char* u_toa(unsigned int value, char* buf, size_t len, int radix = 10);
const char* ul_toa(unsigned long value, char* buf, size_t len, int radix = 10);
const char* ull_toa(unsigned long long value, char* buf, size_t len, int radix = 10);

#endif // _NUMTOA_HXX_
