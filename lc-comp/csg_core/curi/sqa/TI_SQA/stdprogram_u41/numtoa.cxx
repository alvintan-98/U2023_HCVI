
 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : numtoa.cxx                
        VERSION NO.     : 1.2
        FILE CREATED    : 11/29/12 14:31:30
        PREVIOUS DELTA  : 03/30/04 20:41:46
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.numtoa.cxx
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
/***  dvo   1.2     03/30/04    Fixes for R6 compiler                ***/
/***                                                                 ***/
/***********************************************************************/

#include "numtoa.hxx"


template<class T> const char* _toa_(T v, char* s, T r);
template<class T> const char* _utoa_(T v, char* s, T r);

const char* numtoa::toa(int value, int radix)		{ return _toa_(value, buf, radix); }
const char* numtoa::toa(long value, int radix)  	{ return _toa_(value, buf, static_cast<long>(radix)); }
const char* numtoa::toa(long long value, int radix) { return _toa_(value, buf, static_cast<long long>(radix)); }
const char* numtoa::toa(unsigned int value, int radix)  	 { return _utoa_(value, buf, static_cast<unsigned int>(radix)); }
const char* numtoa::toa(unsigned long value, int radix) 	 { return _utoa_(value, buf, static_cast<unsigned long>(radix)); }
const char* numtoa::toa(unsigned long long value, int radix) { return _utoa_(value, buf, static_cast<unsigned long long>(radix)); }

const char* i_toa(int value, char* buf, size_t len, int radix)
{	numtoa istr;
	const char * str = istr.toa(value, radix);
	return strcpy(buf, (strlen(str) < len ? str : ""));
}
const char* l_toa(long value, char* buf, size_t len, int radix)
{	numtoa istr;
	const char * str = istr.toa(value, radix);
	return strcpy(buf, (strlen(str) < len ? str : ""));
}
const char* ll_toa(long long value, char* buf, size_t len, int radix)
{	numtoa istr;
	const char * str = istr.toa(value, radix);
	return strcpy(buf, (strlen(str) < len ? str : ""));
}
const char* u_toa(unsigned int value, char* buf, size_t len, int radix)
{	numtoa istr;
	const char * str = istr.toa(value, radix);
	return strcpy(buf, (strlen(str) < len ? str : ""));
}
const char* ul_toa(unsigned long value, char* buf, size_t len, int radix)
{	numtoa istr;
	const char * str = istr.toa(value, radix);
	return strcpy(buf, (strlen(str) < len ? str : ""));
}
const char* ull_toa(unsigned long long value, char* buf, size_t len, int radix)
{	numtoa istr;
	const char * str = istr.toa(value, radix);
	return strcpy(buf, (strlen(str) < len ? str : ""));
}



/*****************************************************************************
*	toa functions initially based on public itoa.c code in USGS web site.
*	Apparently written by Peter Schweitzer.
*****************************************************************************/

/*****************************************************************************
* *** _toa_ ***
*
* DESCRIPTION:
*	Generalized signed integer to ASCII conversion. This template is not made
*	public so that it wont be called with inappropriate types.
*	This version builds the string from the end of the buffer in reverse order
*	and assumes a buffer of size numtoa::INTEGER_STR_BUF_SIZE.
*	This function should be a private member of numtoa class but Sun C++ 4.2
*	compiler does not support template member functions.
*****************************************************************************/
template<class T> const char* _toa_(T v, char* s, T r)
{
	s += numtoa::INTEGER_STR_BUF_SIZE;
	*(--s) = '\0';
	if (r < numtoa::MIN_RADIX || r > numtoa::MAX_RADIX) { return s; }
	int neg;
	if (v < 0)
	{	neg = 1;
		v = -v;
	}
	else { neg = 0; }
	do	// convert (digits in reverse order)
	{	T i = v % r;
                *(--s) = (char) i + (i <= 9 ? '0' : 'A');
		v /= r;
	} while (v > 0);
	if (neg && r == 10) { *(--s) = '-'; }
	return s;
}



/*****************************************************************************
* *** _utoa_ ***
*
* DESCRIPTION:
*	Generalized unsigned integer to ASCII conversion. This template is not made
*	public so that it wont be called with inappropriate types.
*	This version builds the string from the end of the buffer in reverse order
*	and assumes a buffer of size numtoa::INTEGER_STR_BUF_SIZE.
*	This function should be a private member of numtoa class but Sun C++ 4.2
*	compiler does not support template member functions.
*****************************************************************************/
template<class T> const char* _utoa_(T v, char* s, T r)
{
	s += numtoa::INTEGER_STR_BUF_SIZE;
	*(--s) = '\0';
	if (r < numtoa::MIN_RADIX || r > numtoa::MAX_RADIX) { return s; }
	do	// convert (digits in reverse order)
	{	T i = v % r;
		*(--s) = (char) i + (i <= 9 ? '0' : 'A');
		v /= r;
	} while (v > 0);
	return s;
}



