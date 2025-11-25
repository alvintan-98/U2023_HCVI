
 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : zstr.cxx                
        VERSION NO.     : 1.11
        FILE CREATED    : 11/29/12 14:31:28
        PREVIOUS DELTA  : 10/06/11 11:07:20
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.zstr.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  zstr.cxx                         ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     04/27/00    First SCCS release of Fusion stdprog ***/
/***  dvo   1.2     04/27/00    Unique name for SCCS string var      ***/
/***        1.3     10/07/00    Last major release from LTX          ***/
/***  dvo   1.4     01/23/01    Eliminate EV_SCCS_STRINGS; include   ***/
/***                            stdargs.h; delete MakeIntString      ***/
/***  dvo   1.5     04/03/01    Comment out the unimplemented shrink ***/
/***  dvo   1.6     02/19/04    Pulled zstr code from directory      ***/
/***                            /test1/holman/c/lib/1.54 to get a    ***/
/***                            self-consistent, compilable copy     ***/
/***  dvo   1.7     02/20/04    Move include debug_goodies to        ***/
/***                            zstr.cxx so ReadOperatorInputs method***/
/***                            will compile                         ***/
/***  dvo   1.8     03/30/04    Fixes for R6 compiler                ***/
/***  dvo   1.9     05/04/06    Linux compile updates                ***/
/***  dvo   1.10    04/13/07    Change all instances of "delimet" to ***/
/***                            "delimit"                            ***/
/***  phb   1.11    10/05/11    Fix -Wall warnings                   ***/
/***                                                                 ***/
/***********************************************************************/


/*****************************************************************************************

  Copyright (C) LTX Corp. 1999-2003 ALL RIGHTS RESERVED

  Module : zstr.cxx
  Purpose: string building/manipulation class and other useful string functions.

  Tabs   : 4 places.

  TESTING:
 	Contains module self-test code. The module should be compiled as a
	stand-alone executable and run if any changes are made. See the end of
	the cxx file for test code and make file.

  History:
	1999.03.15 - Michael Holman
		-Original     
	2000.03.16 - Michael Holman
		-Added some assertions to zstr functions and some comments to MakeIntstring.
		-Added zstr::grow and sprintf
	2001.01.05 - Michael Holman
		-Fixed: ParseDelimitedStr wasn't checking buffer length param in the hex char portion.
		-Added: zstr::get(char*, size_t) & copy(char*, size_t).
		-Fixed: zstr::grow - was not setting head and tail pointers.
		-Added: zstr replace and put integers and floating point values.
	2001.04.02 - Michael Holman
		-Fixed sprintf() so that it will append.
		-Changed getlen() so that it will return datalen if chklen is false.
	2001.05.04 - Michael Holman
		-Removed uncompiled sprints class.
		-Added strstri.
		-Removed unused include of EV_Buf.hxx (was for Submit()).
	2001.05.21 - Michael Holman
		-Fixed buffer reallocation problem in givespace & grow.
		-Implemented skipw, skipp, prunew, prunep.
	2001.06.07 - Michael Holman
		-Implemented a bunch of functions.
	2001.07.06 - Michael Holman
		-Changed back getlen() so that it only does the calc w/o the chklen test.
		 It is also now more eficient, but only called by size() and adjust().
	2001.07.25 - Michael Holman
		-Fixed up names of trim/skip functions and improved comments.
		-Eliminated some redundant trim/skip functions.
		-Made skip(size_t) do nothing if passed npos.
	2001.11.14 - Michael Holman
		-Fixed zstr::header; was not NUL terminating.
		-Fixed zstr::print_ctlc; had memory leak.
		-Fixed zstr::nochar, nospace etc which could miss chars at head of buffer.
		-Fixed ParseDelimitedStr; could return unintialized bool value.
		-Added some test cases to module test code.
	2003.11.19 - Michael Holman
		-Moved self-test code to separate module: zstr.sqa.cxx
		-Change to standard bool true/false.
		-Use separate values for floating point buffer sizes for single/double/quadruple.
		 The definitions are from std_globs.hxx.

*****************************************************************************************/

#define ASSERT_STACK_DUMP
#include "debug_goodies.hxx"
#include "zstr.hxx"

#ifndef LINUX
#include <strstream.h>	// for ostrstream
#include <floatingpoint.h>
#endif
#if	defined(INCL_LIBGEN)
#	include <libgen.h> // strecpy
#endif



#if	defined(_REENTRANT)
	#define INIT_LOCK() access_lock = PTHREAD_MUTEX_INITIALIZER
#else
	#define INIT_LOCK()
#endif

#if	!defined(_LIBGEN_H)
	char * strecpy(char *, const char *, const char *);
#endif



#if !defined (__SUNPRO_CC)
	const size_t zstr::npos = NPOS;
#endif



/////////////////////////////////////////////////////////////////////////////////
//			CLASS FUNCTIONS: zstr
/////////////////////////////////////////////////////////////////////////////////


// constructors
zstr::zstr(size_t bufsize)
{
	DBG_ASSERT(bufsize > 0);
	INIT_LOCK();
	alloc = bufsize;
	pa = new char[alloc];
	dynalloc = true;
	reset();
}

zstr::zstr(const char *s)
{
	ASSERT(&s != NULL);
	INIT_LOCK();
	alloc = ::strlen(s)+1;
	alloc = (alloc/ALLOC_BLKSIZE + 1)*ALLOC_BLKSIZE;
	pa = new char[alloc];
	dynalloc = true;
	reset();
	put(s);
}

zstr::zstr(char *buf, size_t bufsize)
{
	ASSERT(buf != NULL);
	INIT_LOCK();
	alloc = bufsize;
	pa = buf;
	dynalloc = false;
	reset();
}

// copy constructor
zstr::zstr(const zstr& s)
{
	ASSERT(&s != NULL);
	INIT_LOCK();
	alloc = s.capacity()+1;
	pa=new char[alloc];
	dynalloc = true;
	reset();
	ok = s.isok();
	put(s.str());
}

// copy operator
zstr& zstr::operator=(const zstr& s)
{
	ASSERT(&s != NULL);
	if (this != &s)
	{
		if (dynalloc)
		{	delete[] pa;
			alloc = s.capacity()+1;
			pa = new char[alloc];
			dynalloc = true;
		}
		reset();
		ok = s.isok();
		put(s);
	}
	return *this;
}

// grow the buffer to specified size (will not shrink)
void	zstr::grow(size_t newsize)
{
	ASSERT(dynalloc);
	if (newsize < alloc) { return; } // note alloc is 1 greater than capacity
	adjust();
	char* psave = pa;
	alloc = (newsize/ALLOC_BLKSIZE + 1)*ALLOC_BLKSIZE;
	pa = new char[alloc];
	::strcpy(pa, psave);	// safe since buffer must be big enough
	ASSERT(ph >= psave);
	ph = pa + (ph - psave);
	pt = pa + datalen;
	delete[] psave; 		// free up the old buffer
}

// Ask for space for n more chars. Grows if needed and possible. Returns true if OK.
// Handles possible move of data from ph to pa instead of alloc.
bool	zstr::givespace(size_t n)
{
	adjust();
	if (n > space())
	{	if (!dynalloc) { ok = false; return false; }	// must be able to resize
		grow(capacity()+n);
	}
	else if (n > tailspace()) // we have room, do we need to shift things?
	{	// shift data over to make room (realign head with allocated buffer pointer)
		memmove(pa, ph, datalen+1); // copy data + NUL (memmove handles overlapping buffers)
		pt = ph + datalen;
	}
	return true;
}

size_t	zstr::getlen() const
{
	size_t len = datalen + ::strlen(pt); // for efficiency only do strlen on tail
	ASSERT(len <= headcapacity());
	return len;
}

zstr&	zstr::reset()
{
	ok = true;
	chklen = false;
	pt = pa;
	ph = pa;
	datalen = 0;
	*pt = '\0';
	return *this;
}

void	zstr::adjust(size_t n)
{
	ASSERT(n <= headcapacity());
	datalen = n;
	pt = ph+n;
	*pt = '\0';
	chklen = false;
}

// move head by n places (shortens string); returns size of move
// low level function; only safe if datalen is correct
size_t	zstr::movehead(size_t n)
{
	if (ph+n > pt) { n = pt - ph; }
	ph += n;
	datalen -= n;
	return n;
}

// append a zstr
size_t	zstr::put(const zstr& s, size_t n)
{
	if (&s == 0) { ok = false; return 0; }
	if (n == npos) { n = s.size(); }
	return put(s.c_str(), n);
}

// append a char
void	zstr::put(char c)
{	if (givespace(sizeof(char))) { *pt = c; *(++pt) = '\0'; ++datalen; }
	else { ok = false; }
}

// append n chars
size_t	zstr::put(size_t n, char c)
{
	if (!givespace(n)) { return 0; }
	memset(pt, n, c);
	inclen(n);
	return n;
}

// append a string (won't quietly truncate: asserts)
size_t	zstr::put(const char *s, size_t n)
{
	if (s == 0) { ok = false; return 0; }
	if (n == npos || n == 0) { n = ::strlen(s); }
	if (!givespace(n)) { return 0; }
	size_t added = cpystr(pt, s, n);
	ASSERT(added == n);
	datalen += n;
	pt += n;
	return n;
}

// append numbers
// The floating point routines could use the actual data buffer directly rather than
// having the indirect put string but this would be a problem for any future wchar_t
// implementation. Also, since we don't have the string length returned to us there
// would still be the chklen inefficiency though somewhat less than the recopying.
size_t zstr::put(float v, int ndigit, int trailing)
{	// this single precision version is more efficient than the double
	char num_buf[FLT_STRING_BUF_SIZE];
#ifdef LINUX
    return put(sprintf(num_buf,"%w.6g",v));
#else
    return put(sgconvert(&v, ndigit, trailing, num_buf)); // note addr of value (avoids promotion to double)
#endif
}

size_t zstr::put(double v, int ndigit, int trailing)
{
	char num_buf[DBL_STRING_BUF_SIZE];
#ifdef LINUX
    return put(sprintf(num_buf,"%w.6g",v));
#else
    return put(gconvert(v, ndigit, trailing, num_buf));
#endif
}

#if !defined (_NO_LONGDOUBLE) && !defined (_NO_QUADRUPLE)
size_t zstr::put(long double v, int ndigit, int trailing)
{
	char* num_buf = new char[ndigit+LDBL_BUF_OVERHEAD]; // use heap since LDBL_STRING_BUF_SIZE = ~5K
	size_t n = put(qgconvert(&v, ndigit, trailing, num_buf)); // note addr of value 
	delete [] num_buf;
	return n;
}
#endif

// formatted strings
// !!! needs a safer implementation (buf overflow still possible)
size_t zstr::sprintf(const char *fmt, ...)
{
	ASSERT(fmt != NULL);
	size_t nicespace = ::strlen(fmt)*SPRINTF_FACTOR;
	if (space() < nicespace) { grow(alloc+nicespace); }
	else if (space() < SPRINTF_MIN) { grow(); }
	va_list argp; // generates error for GNU compiler if /usr/include is in the include path
	va_start(argp, fmt);
	int nchrs = ::vsprintf(pt, fmt, argp);
	va_end(argp);
	inclen(nchrs);	// asserts if we overran the buffer
	return nchrs;
}

size_t zstr::vsprintf(const char *fmt, va_list argp)
{
	ASSERT(fmt != NULL);
	size_t nicespace = ::strlen(fmt)*SPRINTF_FACTOR;
	if (space() < nicespace) { grow(alloc+nicespace); }
	else if (space() < SPRINTF_MIN) { grow(); }
	int nchrs = ::vsprintf(pt, fmt, argp);
	inclen(nchrs);	// asserts if we overran the buffer
	return nchrs;
}

// pad length to n chars, filling at end with c as needed
void	zstr::pad(size_t n, char fill)
{
	if (!givespace(n)) { return; }
	size_t len = size();	
	if (n > len && ok)
	{	memset(pt, n-len, fill);
		adjust(n);
	}
}

// change last char in string
void	zstr::chgchr(char c)
{	adjust();
	if (ok && pt != ph) { *(pt-1) = c; }
	else { ok = false; }
}

char	zstr::getchr()
{
	char c;
	if (ph < pt) { c = *ph++; --datalen; }
	else { c = '\0'; }
	return c;
}

// get from this and put in another zstr
size_t	zstr::get(zstr &s, size_t pos, size_t n)
{
	return movehead(copy(s, pos, n));
}

size_t	zstr::get(char *s, size_t pos, size_t n, size_t bufsize)
{
	return movehead(copy(s, pos, n, bufsize));
}

// copy out of this into another zstr
size_t	zstr::copy(zstr &s, size_t pos, size_t n) const
{
	if (pos >= size()) { return 0; }
	size_t copylen = (n <= size()) ? n : size();
	return s.put(ph+pos, copylen);
}

size_t	zstr::copy(char *s, size_t pos, size_t n, size_t bufsize) const
{
	if (pos >= size()) { return 0; }
	size_t copylen = (n <= size()) ? n : size();
	return cpystr(s, ph+pos, copylen, ((bufsize > 0) ? bufsize : n));
}

char*	zstr::_ptr(size_t i) const
{
	ASSERT(i < size());
	return (ph+i);
}

// shorten so that new size is n; no effect if size() <= n
zstr&	zstr::trimtosize(size_t n)
{
	adjust();
	if (n < size()) { adjust(n); }
	return *this;
}

// remove trailing whitespace
zstr&	zstr::trimspace()
{
	while (isspace(lastchar())) { trim(); }
	return *this;
}

// remove trailing punctuation chars
zstr&	zstr::trimpunct()
{
	while (ispunct(lastchar())) { trim(); }
	return *this;
}

// remove n leading chars
zstr&	zstr::skip(size_t n)
{
	adjust(); // can do adjust here since we are moving the head pointer
	if (datalen != 0)
	{	if (n > datalen) { n = datalen; }
		ph += n;
		datalen -= n;
	}
	return *this;
}

// remove leading chars prior to and including c
zstr&	zstr::skiptoken(char c)
{
	size_t pos = find(c);
	skip(pos != npos ? pos+1 : npos);
	return *this;
}

// remove leading chars in the list
zstr&	zstr::skip(const char* list, size_t listsize)
{
	adjust(); // can do adjust here since we are moving the head pointer
	while (datalen > 0 && islisted(list, *ph, listsize)) { _skip(); }
	return *this;
}

// skips leading whitespace
zstr&	zstr::skipspace()
{
	adjust(); // can do adjust here since we are moving the head pointer
	while (datalen > 0 && isspace(*ph)) { _skip(); }
	return *this;
}

// skips leading punctuation
zstr&	zstr::skippunct()
{
	adjust(); // can do adjust here since we are moving the head pointer
	while (datalen > 0 && ispunct(*ph)) { _skip(); }
	return *this;
}

// removes leading/trailing whitespace characters
zstr&	zstr::prunespace()
{
	skipspace();
	trimspace();
	return *this;
}

// removes leading/trailing punct characters
zstr&	zstr::prunepunct()
{
	skippunct();
	trimpunct();
	return *this;
}

// removes all occurances of specified characters in list
zstr&	zstr::nochr(const char* list, size_t listsize)
{
	if (listsize == npos || listsize == 0) { listsize = ::strlen(list); }
	adjust();
	char *p1, *p2;
	for (p1 = ph, p2 = pa; p1 < pt; ++p1)
	{	if (!islisted(list, *p1, listsize)) { *p2++ = *p1; }
	}
	ph = pa;
	adjust(p2);
	return *this;
}

// removes all occurances of specified character
zstr&	zstr::nochr(char c)
{
	adjust();
	char *p1, *p2;
	for (p1 = ph, p2 = pa; p1 < pt; ++p1)
	{	if (*p1 != c) { *p2++ = *p1; }
	}
	ph = pa;
	adjust(p2);
	return *this;
}

// removes all space characters
zstr&	zstr::nospace()
{
	adjust();
	char *p1, *p2;
	for (p1 = ph, p2 = pa; p1 < pt; ++p1)
	{	if (!isspace(*p1)) { *p2++ = *p1; }
	}
	ph = pa;
	adjust(p2);
	return *this;
}

// removes all punct characters
zstr&	zstr::nopunct()
{
	adjust();
	char *p1, *p2;
	for (p1 = ph, p2 = pa; p1 < pt; ++p1)
	{	if (!ispunct(*p1)) { *p2++ = *p1; }
	}
	ph = pa;
	adjust(p2);
	return *this;
}

// removes control chars
zstr&	zstr::nocntrl()
{
	adjust();
	char *p1, *p2;
	for (p1 = ph, p2 = pa; p1 < pt; ++p1)
	{	if (!iscntrl(*p1)) { *p2++ = *p1; }
	}
	ph = pa;
	adjust(p2);
	return *this;
}

#define ZSTRFINDCHRTYPE(test) \
	if (pos >= size()) { return npos; } \
	for (const char* p = ph+pos; p < pt; ++p) \
	{	if (test(*p)) { return p-ph; } \
	} \
	return npos
// find char types
size_t	zstr::findalpha(size_t pos)  const { ZSTRFINDCHRTYPE(isalpha); }
size_t	zstr::findupper(size_t pos)  const { ZSTRFINDCHRTYPE(isupper); }
size_t	zstr::findlower(size_t pos)  const { ZSTRFINDCHRTYPE(islower); }
size_t	zstr::finddigit(size_t pos)  const { ZSTRFINDCHRTYPE(isdigit); }
size_t	zstr::findxdigit(size_t pos) const { ZSTRFINDCHRTYPE(isxdigit); }
size_t	zstr::findalnum(size_t pos)  const { ZSTRFINDCHRTYPE(isalnum); }
size_t	zstr::findspace(size_t pos)  const { ZSTRFINDCHRTYPE(isspace); }
size_t	zstr::findpunct(size_t pos)  const { ZSTRFINDCHRTYPE(ispunct); }
size_t	zstr::findprint(size_t pos)  const { ZSTRFINDCHRTYPE(isprint); }
size_t	zstr::findgraph(size_t pos)  const { ZSTRFINDCHRTYPE(isgraph); }
size_t	zstr::findcntrl(size_t pos)  const { ZSTRFINDCHRTYPE(iscntrl); }
size_t	zstr::findascii(size_t pos)  const { ZSTRFINDCHRTYPE(isascii); }
// inverse
size_t	zstr::findnotalpha(size_t pos)  const { ZSTRFINDCHRTYPE(!isalpha); }
size_t	zstr::findnotupper(size_t pos)  const { ZSTRFINDCHRTYPE(!isupper); }
size_t	zstr::findnotlower(size_t pos)  const { ZSTRFINDCHRTYPE(!islower); }
size_t	zstr::findnotdigit(size_t pos)  const { ZSTRFINDCHRTYPE(!isdigit); }
size_t	zstr::findnotxdigit(size_t pos) const { ZSTRFINDCHRTYPE(!isxdigit); }
size_t	zstr::findnotalnum(size_t pos)  const { ZSTRFINDCHRTYPE(!isalnum); }
size_t	zstr::findnotspace(size_t pos)  const { ZSTRFINDCHRTYPE(!isspace); }
size_t	zstr::findnotpunct(size_t pos)  const { ZSTRFINDCHRTYPE(!ispunct); }
size_t	zstr::findnotprint(size_t pos)  const { ZSTRFINDCHRTYPE(!isprint); }
size_t	zstr::findnotgraph(size_t pos)  const { ZSTRFINDCHRTYPE(!isgraph); }
size_t	zstr::findnotcntrl(size_t pos)  const { ZSTRFINDCHRTYPE(!iscntrl); }
size_t	zstr::findnotascii(size_t pos)  const { ZSTRFINDCHRTYPE(!isascii); }

// Finds first occurrence of substring str, starting at position pos.
// If found, returns the position of the first character, else returns a special value (zstr::npos).
size_t	zstr::find(const zstr& s, size_t pos) const
{
	if (pos >= size()) { return npos; }
	const char* p = strstr(c_str(pos), s.c_str());
	return p ? p-ph : npos;
}

size_t	zstr::find(const char* s, size_t pos) const
{
	if (pos >= size()) { return npos; }
	const char* p = strstr(c_str(pos), s);
	return p ? p-ph : npos;
}

size_t	zstr::find(char c, size_t pos) const
{
	if (pos >= size()) { return npos; }
	char* p = (char *) memchr(c_str(pos), c, size()-pos);
	return p ? p-ph : npos;
}

inline size_t	zstr::find_first_of(const zstr& list, size_t pos) const
{
	return find_first_of(list.c_str(), pos, list.size());
}

size_t	zstr::find_first_of(const char* list, size_t pos, size_t listsize) const
{
	if (pos >= size()) { return npos; }
	for (const char* p = ph+pos; p < pt; ++p)
	{	if (islisted(list, *p, listsize)) { return p-ph; }
	}
	return npos;
}

inline size_t	zstr::find_first_not_of(const zstr& list, size_t pos) const
{
	return find_first_not_of(list.c_str(), pos, list.size());
}

size_t	zstr::find_first_not_of(const char* list, size_t pos, size_t listsize) const
{
	if (pos >= size()) { return npos; }
	for (const char* p = ph+pos; p < pt; ++p)
	{	if (!islisted(list, *p, listsize)) { return p-ph; }
	}
	return npos;
}

size_t	zstr::findi(const zstr& s, size_t pos) const
{
	if (pos >= size()) { return npos; }
	const char* p = strstri(c_str(pos), s.c_str());
	return p ? p-ph : npos;
}

size_t	zstr::findi(const char* s, size_t pos) const
{
	if (pos >= size()) { return npos; }
	const char* p = strstri(c_str(pos), s);
	return p ? p-ph : npos;
}

inline size_t	zstr::getmaxpos() const
{
	size_t n = size();
	return (n > 0) ? --n : npos;
}

size_t	zstr::limitpos(size_t& pos) const
{
	size_t n = size();
	if (n == 0)    { pos = npos; return npos; }
	if (pos > --n) { pos = n; }
	return n;
}

// Same as find, but returns the position of the last occurrence of the specified string.
size_t	zstr::rfind(const zstr& s, size_t pos) const
{
	size_t n = s.size();
	size_t maxpos = limitpos(pos);
	if (maxpos == npos || n > maxpos) { return npos; }
	for (const char* p = ph+pos-n; p >= ph; --p)
	{	if (strmatch(p, s.c_str(), n)) { return p-ph; }
	}
	return npos;
}

size_t	zstr::rfind(const char* s, size_t pos) const
{
	size_t n = ::strlen(s);
	size_t maxpos = limitpos(pos);
	if (maxpos == npos || n > maxpos) { return npos; }
	for (const char* p = ph+pos-n; p >= ph; --p)
	{	if (strmatch(p, s, n)) { return p-ph; }
	}
	return npos;
}

size_t	zstr::rfind(char c, size_t pos) const
{
	limitpos(pos);
	if (pos == npos) { return npos; }
	const char* p = strrchr(c_str(pos), c);
	return p ? p-ph : npos;
}

inline size_t	zstr::find_last_of(const zstr& list, size_t pos) const
{
	return find_last_of(list.c_str(), list.size(), pos);
}

size_t	zstr::find_last_of(const char* list, size_t pos, size_t listsize) const
{
	limitpos(pos);
	if (pos == npos) { return npos; }
	for (const char* p = ph+pos; p >= ph; --p)
	{	if (islisted(list, *p, listsize)) { return p-ph; }
	}
	return npos;
}

inline size_t	zstr::find_last_not_of(const zstr& list, size_t pos) const
{
	return find_last_not_of(list.c_str(), pos, list.size());
}

size_t	zstr::find_last_not_of(const char* list, size_t pos, size_t listsize) const
{
	limitpos(pos);
	if (pos == npos) { return npos; }
	for (const char* p = ph+pos; p >= ph; --p)
	{	if (!islisted(list, *p, listsize)) { return p-ph; }
	}
	return npos;
}

size_t	zstr::rfindi(const zstr& s, size_t pos) const
{
	size_t n = s.size();
	size_t maxpos = limitpos(pos);
	if (maxpos == npos || n > maxpos) { return npos; }
	for (const char* p = ph+pos-n; p >= ph; --p)
	{	if (strmatchi(p, s.c_str(), n)) { return p-ph; }
	}
	return npos;
}

size_t	zstr::rfindi(const char* s, size_t pos) const
{
	size_t n = ::strlen(s);
	size_t maxpos = limitpos(pos);
	if (pos == npos || n > maxpos) { return npos; }
	for (const char* p = ph+pos-n; p >= ph; --p)
	{	if (strmatchi(p, s, n)) { return p-ph; }
	}
	return npos;
}

// Returns a substring, starting at position pos and of length n
zstr	zstr::substr(size_t pos, size_t n) const
{
	zstr s;
	copy(s, pos, n);
	return s;
}

// erases n chars at position pos
zstr&	zstr::erase(size_t pos, size_t n)
{
	if (pos+n >= size()) { ok = false; return *this; }
	char *p1, *p2;
	for (p1 = ph+pos+n, p2 = ph+pos; p1 < pt; ++p1, ++p2)
	{	*p2 = *p1;
	}
	adjust(p2);
	return *this;
}

// inserts space of n chars at pos (chars in the hole are undefined)
bool	zstr::makehole(size_t pos, size_t n)
{
	adjust();
	if (!givespace(n)) { return false; }
	memmove(ph+pos+n, ph+pos, size());
	DBG(memset(ph+pos, ' ', n));
	inclen(n);
	return true;
}

// inserts n chars c at pos
zstr&	zstr::insert(size_t pos, char c, size_t n)
{
	if (makehole(pos, n))
	{	memset(ph+pos, c, n);
	}
	return *this;
}

// inserts the specified string up to length n at the given position
zstr&	zstr::insert(size_t pos, const char* s, size_t n)
{
	if (n == npos || n == 0) { n = ::strlen(s); }
	if (makehole(pos, n))
	{	memcpy(ph+pos, s, n);
	}
	return *this;
}

// Inserts a string, starting at the specified position.
zstr&	zstr::insert(size_t pos, const zstr& s, size_t n)
{
	if (n == npos || n == 0) { n = s.size(); }
	if (makehole(pos, n))
	{	memcpy(ph+pos, s, n);
	}
	return *this;
}

// replaces at most n (all by default) occurances of char c, returns # replacements
size_t	zstr::replace(char c, char with, size_t n)
{
	char *p;
	size_t count = 0;
	for (p = pa, datalen = 0; p < pt && count < n; ++p, ++datalen)
	{	if (*p == c) { *p = with; ++count; }
	}
	chklen = false;
	return count;
}

// replaces at most n (all by default) occurances of string s, returns # replacements
size_t	zstr::replace(const char* s, size_t slen, const char* with, size_t withlen, size_t pos, size_t n)
{
	size_t maxpos = limitpos(pos);
	if (maxpos == npos) { return 0; }
	size_t count = 0;
	for (; pos <= maxpos && count < n; ++count)
	{
		size_t fpos = find(s, pos);
		if (fpos == npos) { break; }
		replace(fpos, slen, with, withlen);
		pos = fpos + withlen;
	}
	return count;
}

// Deletes a substring, and replaces it with another string.
zstr&	zstr::replace(size_t pos, size_t n, const zstr& s)
{
	erase(pos, n);
	insert(pos, s, s.size());
	return *this;
}

// Deletes a substring, and replaces it with another string.
zstr&	zstr::replace(size_t pos, size_t n, const char* s, size_t slen)
{
	if (slen == npos || slen == 0) { slen = ::strlen(s); }
	erase(pos, n);
	insert(pos, s, slen);
	return *this;
}

// converts string to uppercase
zstr&	zstr::uppercase()
{
	for (char *pc = pa; pc < pt; ++pc) { *pc = toupper(*pc); }
	return *this;
}

// converts string to lowercase
zstr&	zstr::lowercase()
{
	for (char *pc = pa; pc < pt; ++pc) { *pc = tolower(*pc); }
	return *this;
}

// upper->lower & lower->upper
zstr&	zstr::invertcase()
{
	for (char *pc = pa; pc < pt; ++pc)
	{	if      (isupper(*pc)) { *pc = tolower(*pc); }
		else if (islower(*pc)) { *pc = toupper(*pc); }
	}
	return *this;
}

// converts string to mixedcase (capitalizes 1st letter of each word)
zstr&	zstr::mixedcase()
{
	bool first = true;
	for (char *pc = pa; pc < pt; ++pc)
	{	if (isalpha(*pc))
		{	if (first) { *pc = toupper(*pc); first = false; }
			continue;
		}
		first = true; // next char considered first of a word
	}
	return *this;
}

// reverse the order of chars in the string
zstr&	zstr::reverse()
{	char	*p1 = pa, *p2 = pt-1, c;
	for (; p1 < p2; ++p1, --p2)
	{	c = *p1; *p1 = *p2; *p2 = c;
	}
	return *this;
}

// removes punct, space & non-leading vowels & duplicated letters and if needed trims
size_t	zstr::shrinktext(size_t len)
{
	size_t newlen = ::shrinktext(head(), len, size());
	adjust(newlen);
	return newlen;
}

// convert special sequences into chars (i.e. \t into tab char)
zstr&	zstr::compressctl()
{
	ParseDelimitedStr(pa, ph, '\0', size(), &datalen);
	adjust();
	return *this;
}

// Expand control chars into C control sequences (i.e. tab char into \t) except for those listed in exceptions
bool	zstr::expandctl(const char* exceptions)
{
	size_t reqdcap = size()*4; // MAGIC!! output buffer size >= 4 times input size to guarantee it is big enough
	if (reqdcap > capacity())
	{	if (!givespace(reqdcap)) { return false; }	// must be able to resize
	}
	zstr temp = *this;
	strecpy(pa, temp.c_str(), exceptions);
	adjust();
	return ok;
}

// Print string while expanding control characters using the fancy mnemonic format i.e. <LF>
ostream&	zstr::print_ctlmnemonic(ostream& ost, const char* , size_t n)
{
	if (n == 0 || n > size()) { n = size(); }
	const char* s = ph;
	for (; n > 0 ; ++s, --n)
	{
//        	if (!strchr(exceptions, *s)) { ost << ChrToStr(*s); }
//		else { ost << *s; }
	}
	return ost;
}

// Print string while expanding control characters using the C format i.e. \n
ostream&	zstr::print_ctlc(ostream& ost, const char* )
{
	size_t reqdcap = size()*4; // MAGIC!! output buffer size >= 4 times input size to guarantee it is big enough
	char *buf = new char[reqdcap+1];
//	strecpy(buf, c_str(), exceptions);
//	ost << buf;
	delete[] buf;
	return ost;
}

// returns a word count. if non-zero the marker when found will count as a word.
// if non-zero the longest parameter will receive the length of the longest word
// if non-zero the count parameter will receive the word count.
size_t	zstr::words(size_t len, char marker, size_t *longest)
{
	return word_count(c_str(), len, marker, longest);
}

// converts space-separated words into top aligned header format (not for static buffers)
// wipes-out current contents
size_t	zstr::header(const char* s, size_t n, size_t *numrows, char fill, char spmark, char spchar)
{
	if (!dynalloc) { ok = false; return 0; }	// must be able to resize
	if (n == npos || n == 0) { n = ::strlen(s); }

	// prescan to find out max word length and number of words (row/col sizes)
	size_t	nrows, ncols, row, col, pos;
	word_count(s, n, spmark, &nrows, &ncols);
	ncols++; // add a column for newline
	if (numrows) { *numrows = nrows; }

	// now operate on the output string as a 2 dimensional array
	reset();
	size_t reqdcap = nrows * ncols;
	if (!givespace(reqdcap)) 	// make room
	{	return 0;
	}
	adjust(reqdcap);

	// read each word putting chars vertically and advancing column w/ each space or spacer marker
	for (col = 0; col < ncols; ++col)
	{
		while(isspace(*s)) { ++s; }
		char outch;
		const char *p = s;
		pos = col;
		for (row = 0; row < nrows; ++row)
		{
			if (*p == spmark)	// add spacer column
			{	outch = spchar;
				if (row == 0) { ++s; }
			}
			else if (isgraph(*p)) { outch = *s; p = ++s; }	// letter of a word, point to next
			else                  { outch = fill; } 		// fill height of column
			ph[pos] = outch; // write a char of the column
			pos += ncols;
		}
	}
	// add the newlines at then end of each row
	for (pos = ncols-1, row = 0; row < nrows; ++row, pos += ncols) { ph[pos] = '\n'; }
	return ncols;	// return # number of cols so user can frame the header if desired
}

// copies out a section up to delimiter and moves the head to the char following it
bool zstr::parseout(zstr &out, char delimiter)
{
	adjust();
	size_t ncopied, nparsed;
	bool flag = ParseDelimitedStr(out.ptr(), ph, delimiter, out.capacity()+1, &ncopied, &nparsed);
	out.adjust(ncopied);
	movehead(nparsed);
	return flag;
}

// Copies in a section up to point where any of the chars in list are found. Returns count of chars copied.
size_t zstr::parseinfind(const char* in, const char* list, size_t n, size_t listsize)
{	return put(in, in+str_find_first_of(in, list, n, listsize));
}

// Copies in a section until point where chars not in list are found. Returns count of chars copied.
size_t zstr::parseinfindnot(const char* in, const char* list, size_t n, size_t listsize)
{	return put(in, in+str_find_first_not_of(in, list, n, listsize));
}

bool zstr::readfile(const char* filename, bool clear)
{
	ifstream infile(filename);
	if (!infile) { return false; }
	if (clear) { reset(); }
#ifndef LINUX
#pragma disable_warn
#endif 
	for (char ch; infile.get(ch) && ch != EOF; ) { put(ch); }
#ifndef LINUX
#pragma enable_warn
#endif 
	return true;
}

void zstr::dump(ostream& ost, int indent)
{
	DUMP_BEGIN(ost, indent, "zstr");
	DUMP_BOOL(ok);
	DUMP_BOOL(dynalloc);
	DUMP_BOOL(chklen);
	DUMP_PTR(pa);
	DUMP_PTR(ph);
	DUMP_PTR(pt);
	DUMP(datalen);
	DUMP(alloc);
	DUMP_STR(pa);
	DUMP_END();
}



/////////////////////////////////////////////////////////////////////////////////
//			GLOBAL FUNCTIONS
/////////////////////////////////////////////////////////////////////////////////


/*****************************************************************************
* *** ParseDelimitedStr ***
*
* DESCRIPTION:
*	Replaces special sequences in the input string with the character they
*	represent. Can seek a delimiter other than the NUL character, If so, the
*	input string pointer should be positioned just past any starting delimiter
*	on entry. Escaped delimiters (preceded with '\') are replaced in the output
*	string with a delimiter character.
*	Replaces delimiter with a NUL. The string pointed to by pszIn will always
*	be the same size or smaller upon exit. If the input string is NUL terminated
*	with no escaped characters (preceded with '\') it will be unaffected.
*	If the Delimiter is not NUL and the NUL character is found before the
*	delimiter, False is returned, but the output buffer will contain characters
*	parsed up to that point and pnCopied ppRemain are updated if not NULL.
*	Escaped wildcard chars ('?','*') are copied with the preceding '\'.
*	NOTE: If BufSize is non-zero no more than BufSize chars INCLUDING terminating
*	NUL will be written to the output buffer. If it is zero the number of chars
*	copied is ultimately limited only by the string length of the input string.
*	It is OK to specify the same buffer for pszOut and pszIn.
*
* RETURNS:
*	True if the delimiter was found; false otherwise.
*	If ppRemain != NULL it receives pointer to the place where parsing stopped.
*	If pnCopied != NULL it receives the number of chars copied excluding the
*	terminating NUL.
*****************************************************************************/
bool ParseDelimitedStr(char* pszOut, const char* pszIn, char Delimiter, size_t BufSize, size_t* pnCopied, const char** ppRemain)
{
	ASSERT(pszIn != NULL);
	bool	found_delim = false;
	size_t	nCopied = 0;

	if (BufSize == 0)
	{	// don't bother w/ strlen if delimiter is NUL
		BufSize = (Delimiter == '\0') ? UINT_MAX : strlen(pszIn)+1;
	}
	while (nCopied < BufSize)
	{
		if (*pszIn == Delimiter)
		{	if (Delimiter != '\0')
			{	++pszIn; // move past delimiter only if delim != '\0'
			}
			found_delim = true;
			break;
		}
		else if (*pszIn == '\0')
		{	break; 	// quit if NUL found before delimiter
		}
		else if (*pszIn != '\\')
		{	*pszOut++ = *pszIn++; ++nCopied;	// the usual case, just copy the char
			continue; // slight performance boost
		}
		else
		{
			if (Delimiter != '\0' && *(pszIn+1) == Delimiter) // handle escaped delimiter
			{	*pszOut++ = Delimiter; pszIn+=2; ++nCopied; // MAGIC!! +=2 for '\' and delimiter
				continue; // slight performance boost
			}
			if (strchr("?*[]", *(pszIn+1))) // handle escaped wildcard
			{	*pszOut++ = *pszIn++; ++nCopied;	// copy the '\'
				*pszOut++ = *pszIn++; ++nCopied;	// copy the wildcard
				continue; // slight performance boost
			}
			else
			{	// handle escaped chars
				switch (*(++pszIn))
				{
					case 'n':  *pszOut++ = '\n'; ++pszIn; ++nCopied; break;
					case 't':  *pszOut++ = '\t'; ++pszIn; ++nCopied; break;
					case 'v':  *pszOut++ = '\v'; ++pszIn; ++nCopied; break;
					case 'b':  *pszOut++ = '\b'; ++pszIn; ++nCopied; break;
					case 'r':  *pszOut++ = '\r'; ++pszIn; ++nCopied; break;
					case 'f':  *pszOut++ = '\f'; ++pszIn; ++nCopied; break;
					case 'a':  *pszOut++ = '\a'; ++pszIn; ++nCopied; break;
					case 'e':  *pszOut++ = '\x27'; ++pszIn; ++nCopied; break;
					case '\\': *pszOut++ = '\\'; ++pszIn; ++nCopied; break;
					case '\"':	// double Quote (")
					case 'Q':	// double Quote (")
						*pszOut++ = '\"'; ++pszIn; ++nCopied; break;
					case '\'':	// single quote (')
					case 'q':	// single quote (')
						*pszOut++ = '\''; ++pszIn; ++nCopied; break;

					case 'c':	// control char
						pszIn++; *pszOut++ = toupper(*pszIn++) - '@'; ++nCopied;
						break;

					case 'x':	// hex - unlimited digits
						pszIn++;	// move past 'x'
						{	char hex = 0; int nDigits = 0;
							while (isxdigit(*pszIn) && nCopied < BufSize)
							{	hex = hex * 16;
								if (isdigit(*pszIn)) { hex += (*pszIn - '0'); }
								else { hex += toupper(*pszIn) - 'A' + 10; }
								pszIn++; nDigits++;
								if (nDigits == 2)	// copy char every two hex digits
								{	*pszOut++ = hex; ++nCopied; hex = 0; nDigits = 0;
								}
							} 
							// handle case of less than two hex digits
							if (nDigits > 0 && nCopied < BufSize)
							{	*pszOut++ = hex; ++nCopied;
							}
							break;
						}

					default:
						if (isdigit(*pszIn) && *pszIn != '8' && *pszIn != '9')	// octal - 3 digits max
						{	char octal = 0; int nDigits = 0;
							do
							{	octal = octal * 8 + (*pszIn++ - '0'); nDigits++;
							} while (isdigit(*pszIn) && *pszIn != '8' && *pszIn != '9' && nDigits < 3); 
							*pszOut++ = octal; ++nCopied;
							break;
						}
						else { *pszOut++ = *pszIn++; ++nCopied; break; } // copy char after '\'
				} // switch
			} // else not escaped delimiter
		} // else
	} // while
	*pszOut = '\0';
	if (pnCopied) { *pnCopied = nCopied; }
	if (ppRemain) { *ppRemain = pszIn; }
	return found_delim;
}

bool ParseDelimitedStr(char* pszOut, const char* pszIn, char Delimiter, size_t BufSize, size_t* pnCopied, size_t* pnParsed)
{	const char* premain;
	bool flag = ParseDelimitedStr(pszOut, pszIn, Delimiter, BufSize, pnCopied, &premain);
	if (pnParsed) { *pnParsed = premain - pszIn; }
	return flag;
}

bool ParseDelimitedStr(zstr& out, const zstr& in, char Delimiter, size_t* pnParsed)
{	size_t ncopied;
	bool flag = ParseDelimitedStr(out.ptr(), in.c_str(), Delimiter, out.capacity()+1, &ncopied, pnParsed);
	out.adjust(ncopied);
	return flag;
}

bool ParseDelimitedStr(zstr& out, const char* pszIn, char Delimiter, size_t* pnParsed)
{	size_t ncopied;
	bool flag = ParseDelimitedStr(out.ptr(), pszIn, Delimiter, out.capacity()+1, &ncopied, pnParsed);
	out.adjust(ncopied);
	return flag;
}



/*****************************************************************************
* *** escaped_char ***
*
* DESCRIPTION:
*	For getting the special character specified by "escape strings" such as
*	"\n" for newline. For use when parsing strings from files or user input.
*
* RETURNS:
*	The special character, or NUL (\0) for: NUL, \x, \c, \<digit> or other
*	unrecognized sequences
*****************************************************************************/
char escaped_char(char c)
{	// handle escaped chars
	switch (c)
	{
		case 'n':  return '\n';
		case 't':  return '\t';
		case 'v':  return '\v';
		case 'b':  return '\b';
		case 'r':  return '\r';
		case 'f':  return '\f';
		case 'a':  return '\a';
		case 'e':  return '\x27';
		case '\\': return '\\';
		case '\"': return '\"';
		case 'Q':  return '\"';
		case '\'': return '\'';
		case 'q':  return '\'';
		// return error value (NUL) for these
		case '\0': return '\0';
		case 'x':  return '\0';	// hex - unlimited digits
		case 'c':  return '\0';	// control char
		default:   return '\0'; // maybe octal
	}
}



/*****************************************************************************
* *** shrinktext ***
*
* DESCRIPTION:
*	Takes the ASCIIZ string from pszin and reduces its length to at most
*	outlength characters. This is done in stages as necessary:
*	1. If the inlength is less than outlength it is copied to pszout unchanged,
*	   unless the outlength is zero. Then it will shrink but not be truncated.
*	   If the inlength is zero a strlen is done to determine the input string length.
*	2. Otherwise all punctuation characters and lower case vowels are removed
*	   unless they are the first letter of a word (note: the first letter
*	   after a punctuation character (including whitespace) is considered a first).
*	3. If it is still too long it is truncated.
*	Returns the length of the shrunken string.
*	The buffer pszout should be at least outlength+1 characters in size.
*	The pszout and pszin pointers can point to the same location.
*****************************************************************************/
size_t shrinktext(char* pszout, const char* pszin, size_t outlength, size_t inlength)
{
	ASSERT(pszout != NULL);
	ASSERT(pszin != NULL);
	if (inlength == 0)  { inlength = strlen(pszin); }
	if (outlength == 0) { outlength = inlength; }
	else if (inlength <= outlength)
	{	strcpy(pszout, pszin);
		return inlength;
	}
	size_t newlength = 0;
	for (bool first = true; newlength < outlength && *pszin != '\0'; ++pszin)
	{
		if (ispunct(*pszin) || isspace(*pszin))
		{	first = true;	// next char considered first of a word
			continue;		// delete punct
		}
		if (!first)
		{
			char c = tolower(*pszin);
			if (c=='a' || c=='e' || c=='i' || c=='o' || c=='u')
			{	continue;	// delete vowels if not 1st letter of word
			}
		}
		else
		{	first = false;
		}
		*pszout++ = *pszin; // copy char (NOTE: no ++ on pszin here)
		++newlength;
	}
	*pszout = '\0'; // NUL terminate
	return newlength;
}



/*****************************************************************************
* *** cpystr ***
*
* DESCRIPTION:
*	Safe alternative to strcpy w/o caveats of strncpy.
*	Unlike strncpy: guarantees NUL termination, and does not waste time
*	padding full length of buffer if str is less than maxchars.
*
* RETURNS:
*	Number of chars copied less terminating NUL (strcpy returns char*).
*****************************************************************************/
size_t	cpystr(char *strto, const char *strfr, size_t maxchars)
{
	ASSERT(strto != NULL);
	ASSERT(strfr != NULL);
	if (maxchars > 0)
	{	size_t n = 0;
		for (; *strfr != '\0' && n < maxchars; ++n)
		{	*strto++ = *strfr++; // no overlapping buffers
		}
		*strto = '\0'; // unlike strncpy always NUL terminate
		return n; // chars copied excl NUL. unlike strncpy no padding out to maxlen
	}
	return 0;
}
size_t	cpystr(char *strto, const char *strfr, size_t copylen, size_t maxchars)
{
	if (copylen < maxchars) { ++copylen; }	// add 1 for NUL
	return cpystr(strto, strfr, copylen);
}



/*****************************************************************************
* *** strmatch ***
*
* DESCRIPTION:
*	true if ASCIIZ strings equal up to length of ref.
*	strmatchi is case insensitive version.
*****************************************************************************/
bool strmatch(const char* s, const char* ref)
{
	ASSERT(s != NULL);
	ASSERT(ref != NULL);
	while (*ref != '\0')
	{	if (*s++ != *ref++) { return false; }
	}
	return true;
}
bool strmatchi(const char* s, const char* ref)
{
	ASSERT(s != NULL);
	ASSERT(ref != NULL);
	while (*ref != '\0')
	{	if (toupper(*s++) != toupper(*ref++)) { return false; }
	}
	return true;
}



/*****************************************************************************
* *** strmatch ***
*
* DESCRIPTION:
*	true if strings equal up to length n or length of ref. If n < reflen it
*	returns false since s cannot then possibly match ref.
*	If n or reflen == NPOS then the respective s or ref string length is used.
*	strmatchi is case insensitive version.
*****************************************************************************/
bool strmatch(const char* s, const char* ref, size_t n, size_t reflen)
{
	ASSERT(s != NULL);
	ASSERT(ref != NULL);
	if (n == NPOS) { n = strlen(s); }
	if (reflen == NPOS) { reflen = strlen(ref); }
	if (n > reflen) { n = reflen; }
	else if (n < reflen) { return false; }
	for (; n != 0; --n)
	{	if (*s++ != *ref++) { return false; }
	}
	return true;
}
bool strmatchi(const char* s, const char* ref, size_t n, size_t reflen)
{
	ASSERT(s != NULL);
	ASSERT(ref != NULL);
	if (n == NPOS) { n = strlen(s); }
	if (reflen == NPOS) { reflen = strlen(ref); }
	if (n > reflen) { n = reflen; }
	else if (n < reflen) { return false; }
	for (; n != 0; --n)
	{	if (toupper(*s++) != toupper(*ref++)) { return false; }
	}
	return true;
}



/*****************************************************************************
* *** strequwild ***
*
* DESCRIPTION:
*	Compares strings for a match using '?' and '*' wildcards. True if they
*	match (up to length n of the string s). The ref string may contain
*	wildcards. They must be escaped using the '\' character to match the
*	literal characters (i.e. "\?", "\*", "\\").
*	If insensitive is True the comparison is case insensitive.
*	The function has length parameters for both strings so that non-NUL
*	terminated strings can be used. If the lengths are specified as NPOS
*	then a strlen is performed and the resulting length is used.
*	A trailing backslash ('\') in the ref string without a following character
*	is an error and will result in the function returning false.
*	Wildcards:
*		? - match any one char
*		* - match any number of chars
*****************************************************************************/
bool strequwild(const char* s, const char* ref, size_t n, size_t reflen, bool insensitive)
{
	// This is trickier than it looks. Module test after any changes.
	ASSERT(s != NULL);
	ASSERT(ref != NULL);
	if (n == NPOS) { n = strlen(s); }
	if (reflen == NPOS) { reflen = strlen(ref); }
	bool wild = false;
	const char* refend = ref+reflen;
	for (; ref < refend; ++s, --n)
	{
		if (!wild)
		{
			if (*ref == '?')
			{	if (n == 0) { break; } // test here instead of for loop allows match of "" vs "*"
				++ref;
				continue;
			}
			if (*ref == '*')
			{	wild = true;
				while (*ref == '*' || *ref == '?') // consume any other following wildcards
				{	if (++ref == refend) { return true; } // matches if matches so far & last ref is *
				}
			}
			if (*ref == '\\') { if (++ref == refend) { return false; }} // escape char
		}
		if (n == 0) { break; } // test here instead of for loop allows match of "" vs "*"

		if (*s == *ref || (insensitive && toupper(*s) == toupper(*ref)))
		{	// chars are equal
			++ref;
			wild = false;
			continue;
		}
		// chars are not equal
		if (!wild) { return false; }
	}
	return (n == 0 && ref == refend) ? true : false;
}



/*****************************************************************************
* *** strstri ***
*
* DESCRIPTION:
*	Case-insensitive version of strstr.
*****************************************************************************/
char* strstri(const char* s1, const char* s2)
{
	ASSERT(s1 != NULL);
	ASSERT(s2 != NULL);
	for (; *s1 != '\0'; ++s1)
	{	if (strmatchi(s1, s2)) { return const_cast<char*>(s1); }
	}
	return NULL;
}



/*****************************************************************************
* *** expandchrset ***
*
* DESCRIPTION:
*	Makes a set of characters and writes them to set. The set is made by
*	examining the string s for range sequences such as 0-9 or a-z. These
*	are expanded so that the set will contain all of the characters between
*	and including those on either side of the hyphen. If the hyphen is the
*	first or last character then it is placed in the set as a normal character.
*	Other characters are copied into the set directly. No check is made to
*	verify that characters are not repeated. The n argument specifies the
*	length of string s to be used. If it is NPOS then the full length of
*	s is used (for const char* a strlen is performed).
*	Returns the number of characters written to the zstr argument.
*****************************************************************************/
zstr& expandchrset(zstr& set, const char* s, size_t n)
{
	ASSERT(s != NULL);
	set.reset();
	if (n == NPOS) { n = strlen(s); }
	for (; n != 0; ++s, --n)
	{
		if (*s != '-' || set.size() == 0 || n == 1)
		{	// handle regular char in set (or '-' as 1st/last char)
			set << *s;
		}
		else
		{	// handle hyphen as range indicator (i.e. 0-9, a-z)
			--n; // decrement because we bump s below
			for (char chr = (*(s-1))+1, lastchr = *(++s); chr <= lastchr; ++chr)
			{	set << chr;
			}
		}
	} // for
	return set;
}



/*****************************************************************************
* *** str_find_first_of ***
*
* DESCRIPTION:
*	Searches s for the characters in list and returns the position of the
*	first character of s that contains any of the characters in list.
*	The function never fails; if none of the characters in list are found then
*	the return value will be the length of string s. Thus the return value
*	can always be used as a count of characters to copy out of s.
*	If specified, n will limit the search to that many characters of s.
*	The function has length parameters for both strings so that non-NUL
*	terminated strings can be used. If the lengths are specified as NPOS
*	then the string length is used (determined via strlen for const char*).
*****************************************************************************/
size_t str_find_first_of(const char* s, const char* list, size_t n, size_t listlen)
{
	ASSERT(s != NULL);
	ASSERT(list != NULL);
	if (n == NPOS) { n = strlen(s); }
	if (listlen == NPOS) { listlen = strlen(list); }
	if (listlen == 0) { return n; }
	for (size_t pos = 0; pos < n; ++s, ++pos)
	{	if (memchr(list, *s, listlen)) { return pos; }
	}
	return n;
}



/*****************************************************************************
* *** str_find_first_not_of ***
*
* DESCRIPTION:
*	Searches s for characters not in list and returns the position of the
*	first character of s that does not contain any of the characters in list.
*	The function never fails; if only characters in list are found then
*	the return value will be the length of string s. Thus the return value
*	can always be used as a count of characters to copy out of s.
*	If specified, n will limit the search to that many characters of s.
*	The function has length parameters for both strings so that non-NUL
*	terminated strings can be used. If the lengths are specified as NPOS
*	then the string length is used (determined via strlen for const char*).
*****************************************************************************/
size_t str_find_first_not_of(const char* s, const char* list, size_t n, size_t listlen)
{
	ASSERT(s != NULL);
	ASSERT(list != NULL);
	if (n == NPOS) { n = strlen(s); }
	if (listlen == NPOS) { listlen = strlen(s); }
	if (listlen == 0) { return n; }
	for (size_t pos = 0; pos < n; ++s, ++pos)
	{	if (!memchr(list, *s, listlen)) { return pos; }
	}
	return n;
}



/*****************************************************************************
* *** word_count ***
*
* DESCRIPTION:
*	Returns the number of words in a string. Words are contiguous "isgraph"
*	characters separated by whitespace.
*	If non-zero, the marker when found will count as a word.
*	If non-zero, the longest parameter will receive the length of the longest word.
*	If non-zero, the count parameter will receive the word count.
*****************************************************************************/
size_t	word_count(const char* s, size_t len, char marker, size_t *longest, size_t *count)
{
	ASSERT(s != NULL);
	if (len == 0) { len = strlen(s); }
	size_t	wordlen = 0, maxwordlen = 0, wordcount = 0, nchrs = 0;
	if (len > 0)	// loop is a little odd but wanted to eliminate retests of same thing
	{	for (;; ++s, ++nchrs)
		{	if (*s == marker && '\0' != marker) { ++wordcount; wordlen = 0; }	// look for spacer marker
			else if (isgraph(*s))
			{	if (!wordlen) { ++wordcount; }
				++wordlen;
			}
			else
			{	// must be a space (or NUL) so check the size of the last word and reset
				if (wordlen > maxwordlen) { maxwordlen = wordlen; }
				wordlen = 0;
			}
			if (nchrs >= len) { break; }
		}
	}
	if (longest) { *longest = maxwordlen; }
	if (count)   { *count = wordcount; }
	return wordcount;
}



/*****************************************************************************
* *** alphanumtobin ***
*
* DESCRIPTION:
*	Converts a (case insensitive) alphanumeric character to an integer.
*
* PARAMETERS:
*	digit		- '0'-'9','A'-'Z','a'-'z'
*
* RETURNS:
*	integer value or error_value if the character is out of range
*****************************************************************************/
int alphanumtobin(char digit, int error_value)
{
	digit = toupper(digit);
	if (isdigit(digit)) { return (digit - '0'); }
	if (isalpha(digit)) { return (digit - 'A'); }
	return error_value;
}



/*****************************************************************************
* *** hexasciitobin ***
*
* DESCRIPTION:
*	Converts a (case insensitive) hex ASCII nibble character to an integer.
*
* PARAMETERS:
*	digit		- '0'-'9','A'-'F','a'-'f'
*
* RETURNS:
*	integer value or error_value if the character is out of range
*****************************************************************************/
int hexasciitobin(char digit, int error_value)
{
	digit = toupper(digit);
	if (isdigit(digit))  { return (digit - '0'); }
	if (isxdigit(digit)) { return (digit - 'A'); }
	return error_value;
}



/*****************************************************************************
* *** islisted ***
*
*  DESCRIPTION:
*	True if the char c is in the list. If a listsize is nonzero & not equal
*	NPOSfor the list then NUL can be one of the chars searched for, otherwise
*	the list is terminated by NUL.
*****************************************************************************/
bool islisted(const char* list, char c, size_t listsize)
{
	size_t n = (listsize != NPOS && listsize > 0) ? listsize : strlen(list);
	return memchr(list, c, n) ? true : false;
}



/*****************************************************************************
* *** ctl_str::convert ***
*
*  DESCRIPTION:
*	Converts strings with control characters to displayable strings.
*****************************************************************************/
const char* ctl_str::convert(const char* s, size_t len)
{
	if (!s) { buf = "<NULL Ptr>"; return buf.c_str(); }
	if (len == 0) { len = strlen(s); }
	buf.reset();
	for (; len > 0 ; ++s, --len)
	{	buf << ChrToStr(*s);
	}
	return buf.c_str();
}

const zstr& ctl_str::convert(const zstr& s)
{
	convert(s.c_str(), s.size());
	return buf;
}



/*****************************************************************************
* *** Special character conversion routines ***
*
*	Multi-thread safe.
*
* *** char_to_mnemonic_str ***
*
*  DESCRIPTION:
*	Returns a mnemonic string (up to 5 chars) representation of the char input.
*
* *** char_to_escape_str ***
*
*  DESCRIPTION:
*	Returns a C escape string (up to 4 chars) representation of the char input.
*
*	Table of control characters:
*	 _________________________________________________________
*	| ^c    Hex  Value | ^c    Hex  Value | ^c    Hex  Value |
*	|__________________|__________________|__________________|
*	| @     0x00 <NUL> | k, K  0x0B <VT>  |	v, V  0x16 <SYN> |
*	| a, A  0x01 <SOH> | l, L  0x0C <FF>  |	w, W  0x17 <ETB> |
*	| b, B  0x02 <STX> | m, M  0x0D <CR>  |	x, X  0x18 <CAN> |
*	| c, C  0x03 <ETX> | n, N  0x0E <SO>  |	y, Y  0x19 <EM>  |
*	| d, D  0x04 <EOT> | o, O  0x0F <SI>  |	z, Z  0x1A <SUB> |
*	| e, E  0x05 <ENQ> | p, P  0x10 <DLE> | [     0x1B <ESC> |
*	| f, F  0x06 <ACK> | q, Q  0x11 <DC1> | \     0x1C <FS>  |
*	| g, G  0x07 <BEL> | r, R  0x12 <DC2> | ]     0x1D <GS>  |
*	| h, H  0x08 <BS>  | s, S  0x13 <DC3> | ^     0x1E <RS>  |
*	| i, I  0x09 <HT>  | t, T  0x14 <DC4> | _     0x1F <US>  |
*	| j, J  0x0A <LF>  | u, U  0x15 <NAK> | ?     0x7F <DEL> |
*	|__________________|__________________|__________________|
*
*
*****************************************************************************/
const char* char_to_mnemonic_str(unsigned char chr)
{
	static const char *AsciiCodeTbl[] =
	{
		"<NUL>","<SOH>","<STX>","<ETX>","<EOT>","<ENQ>","<ACK>","<BEL>",
		"<BS>", "<HT>", "<LF>", "<VT>", "<FF>", "<CR>", "<SO>", "<SI>",
		"<DLE>","<DC1>","<DC2>","<DC3>","<DC4>","<NAK>","<SYN>","<ETB>",
		"<CAN>","<EM>", "<SUB>","<ESC>","<FS>", "<GS>", "<RS>", "<US>",

		" ","!","\"","#","$","%","&","'","(",")","*","+",",","-",".","/",
		"0","1","2","3","4","5","6","7","8","9",":",";","<","=",">","?",
		"@","A","B","C","D","E","F","G","H","I","J","K","L","M","N","O",
		"P","Q","R","S","T","U","V","W","X","Y","Z","[","\\","]","^","_",
		"`","a","b","c","d","e","f","g","h","i","j","k","l","m","n","o",
		"p","q","r","s","t","u","v","w","x","y","z","{","|","}","~","<DEL>",

		"<x80>","<x81>","<x82>","<x83>","<x84>","<x85>","<x86>","<x87>",
		"<x88>","<x89>","<x8A>","<x8B>","<x8C>","<x8D>","<x8E>","<x8F>",
		"<x90>","<x91>","<x92>","<x93>","<x94>","<x95>","<x96>","<x97>",
		"<x98>","<x99>","<x9A>","<x9B>","<x9C>","<x9D>","<x9E>","<x9F>",
		"<xA0>","<xA1>","<xA2>","<xA3>","<xA4>","<xA5>","<xA6>","<xA7>",
		"<xA8>","<xA9>","<xAA>","<xAB>","<xAC>","<xAD>","<xAE>","<xAF>",
		"<xB0>","<xB1>","<xB2>","<xB3>","<xB4>","<xB5>","<xB6>","<xB7>",
		"<xB8>","<xB9>","<xBA>","<xBB>","<xBC>","<xBD>","<xBE>","<xBF>",
		"<xC0>","<xC1>","<xC2>","<xC3>","<xC4>","<xC5>","<xC6>","<xC7>",
		"<xC8>","<xC9>","<xCA>","<xCB>","<xCC>","<xCD>","<xCE>","<xCF>",
		"<xD0>","<xD1>","<xD2>","<xD3>","<xD4>","<xD5>","<xD6>","<xD7>",
		"<xD8>","<xD9>","<xDA>","<xDB>","<xDC>","<xDD>","<xDE>","<xDF>",
		"<xE0>","<xE1>","<xE2>","<xE3>","<xE4>","<xE5>","<xE6>","<xE7>",
		"<xE8>","<xE9>","<xEA>","<xEB>","<xEC>","<xED>","<xEE>","<xEF>",
		"<xF0>","<xF1>","<xF2>","<xF3>","<xF4>","<xF5>","<xF6>","<xF7>",
		"<xF8>","<xF9>","<xFA>","<xFB>","<xFC>","<xFD>","<xFE>","<EOF>"
	};
	return AsciiCodeTbl[chr];
}

const char* char_to_escape_str(unsigned char chr)
{
	static const char *AsciiCodeTbl[] =
	{
		"\\0", "\\cA","\\cB","\\cC","\\cD", "\\cE","\\cF","\\a",
		"\\b", "\\t", "\\n", "\\v", "\\f",  "\\r", "\\cN","\\cO",
		"\\cP","\\cQ","\\cR","\\cS","\\cT", "\\cU","\\cV","\\cW",
		"\\cX","\\cY","\\cZ","\\e", "\\c\\","\\c]","\\c^","\\c_",

		" ","!","\\\"","#","$","%","&","\\\'","(",")","*","+",",","-",".","/",
		"0","1","2","3","4","5","6","7","8","9",":",";","<","=",">","?",
		"@","A","B","C","D","E","F","G","H","I","J","K","L","M","N","O",
		"P","Q","R","S","T","U","V","W","X","Y","Z","[","\\\\","]","^","_",
		"`","a","b","c","d","e","f","g","h","i","j","k","l","m","n","o",
		"p","q","r","s","t","u","v","w","x","y","z","{","|","}","~","\\c?",

		"\\x80","\\x81","\\x82","\\x83","\\x84","\\x85","\\x86","\\x87",
		"\\x88","\\x89","\\x8A","\\x8B","\\x8C","\\x8D","\\x8E","\\x8F",
		"\\x90","\\x91","\\x92","\\x93","\\x94","\\x95","\\x96","\\x97",
		"\\x98","\\x99","\\x9A","\\x9B","\\x9C","\\x9D","\\x9E","\\x9F",
		"\\xA0","\\xA1","\\xA2","\\xA3","\\xA4","\\xA5","\\xA6","\\xA7",
		"\\xA8","\\xA9","\\xAA","\\xAB","\\xAC","\\xAD","\\xAE","\\xAF",
		"\\xB0","\\xB1","\\xB2","\\xB3","\\xB4","\\xB5","\\xB6","\\xB7",
		"\\xB8","\\xB9","\\xBA","\\xBB","\\xBC","\\xBD","\\xBE","\\xBF",
		"\\xC0","\\xC1","\\xC2","\\xC3","\\xC4","\\xC5","\\xC6","\\xC7",
		"\\xC8","\\xC9","\\xCA","\\xCB","\\xCC","\\xCD","\\xCE","\\xCF",
		"\\xD0","\\xD1","\\xD2","\\xD3","\\xD4","\\xD5","\\xD6","\\xD7",
		"\\xD8","\\xD9","\\xDA","\\xDB","\\xDC","\\xDD","\\xDE","\\xDF",
		"\\xE0","\\xE1","\\xE2","\\xE3","\\xE4","\\xE5","\\xE6","\\xE7",
		"\\xE8","\\xE9","\\xEA","\\xEB","\\xEC","\\xED","\\xEE","\\xEF",
		"\\xF0","\\xF1","\\xF2","\\xF3","\\xF4","\\xF5","\\xF6","\\xF7",
		"\\xF8","\\xF9","\\xFA","\\xFB","\\xFC","\\xFD","\\xFE","\\xFF"
	};
	return AsciiCodeTbl[chr];
}



#if	!defined(_LIBGEN_H)
char* strecpy(char* outstr, const char* instr, const char* exceptions)
{
	for (char* out = outstr; *instr != '\0'; ++instr)
	{	if (!strchr(exceptions, *instr))
		{	const char* str = char_to_escape_str(*instr);
			strcpy(out, str);
			out += strlen(str);
		}
		else
		{	*out++ = *instr;
			*out = '\0';
		}
	}
	return outstr;
}	
#endif


