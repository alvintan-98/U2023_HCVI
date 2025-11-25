/*****************************************************************************************

Copyright (C) LTX Corp. 1999-2005 ALL RIGHTS RESERVED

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
		-Moved self-test code to separate module: zstr.tst.cxx
		-Change to standard bool true/false.
		-Use separate values for floating point buffer sizes for single/double/quadruple.
		 The definitions are from std_globs.hxx.
	2004.03.15 - Michael Holman
		-zstr: Add print_ctl and make print_ctlc a deprecated alias of it (the old name
		 is confusing since it seems to suggest "print control-C" which it isn't).
	2004.08.18 - Michael Holman
		-Fixup cast in zstr::find for memchr (returns const void*).
	2005.01.11 - Michael Holman
		-Update for new compilers.
		-Use vsnprintf.
	2005.02.03 - Michael Holman
		-ParseDelimitedStr:	Unconvertable characters preceded by '/' have the preceding
		 '\' retained.
		-Implemented escaped_char with a fast lookup table.
	2006.06.06 - Michael Holman
		-Fix alphanumtobin and hexasciitobin which returned values 10 too small for alpha.
	2006.08.31 - Michael Holman
		-remove internal zstr mutex locks since this is just feature creep and overhead.
	2007.01.25 - Michael Holman
		-Move zstr inlines to header (why were they here?).
*****************************************************************************************/

#define ASSERT_STACK_DUMP
#include "zstr.hxx"
#	include <limits.h>  // climits fails to compile under SC6.2
#include <stdio.h>	// for vsnprintf (not in <cstdio>)
#ifndef STD_STREAMS_INCLUDED
#	include <fstream>
#endif
using namespace std;

#include <stdlib.h>	// for gcvt (a poor sub for above)
#include "debug_goodies.hxx"

#if	defined(INCL_LIBGEN)
#	include <libgen.h> // strecpy
#endif

#if	!defined(_LIBGEN_H)
	char * strecpy(char *, const char *, const char *);
#endif



const size_t zstr::npos = NPOS;



/////////////////////////////////////////////////////////////////////////////////
//			CLASS FUNCTIONS: zstr
/////////////////////////////////////////////////////////////////////////////////


// constructors
zstr::zstr(size_t bufsize)
{
	DBG_ASSERT(bufsize > 0);
	alloc = bufsize;
	pa = new char[alloc];
	dynalloc = true;
	reset();
}

zstr::zstr(const char *s)
{
	ASSERT(s != NULL);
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
	alloc = bufsize;
	pa = buf;
	dynalloc = false;
	reset();
}

// copy constructor
zstr::zstr(const zstr& s)
{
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
	if (n == npos) { n = s.size(); }
	return put(s.c_str(), n);
}

// append a char
void	zstr::put(char c)
{	if (givespace(sizeof(char))) { *pt = c; *(++pt) = '\0'; ++datalen; }
	else { ok = false; }
}
// append a string (won't quietly truncate: asserts)
size_t	zstr::put(const char *s, size_t n)
{
	if (s == 0) { ok = false; return 0; }
	if (n == npos || n == 0) { n = ::strlen(s); }
	if (!givespace(n)) { return 0; }
	/*size_t added =*/ cpystr(pt, s, n);
	//ASSERT(added == n);
	datalen += n;
	pt += n;
	return n;
}


// formatted strings
int	local_vsnprintf(char*, size_t, const char*, va_list);
int	local_vsnprintf(char* buf, size_t n, const char* fmt, va_list argp)
{
#ifdef HAVE_SNPRINTF
	int nchrs = vsnprintf(buf, n, fmt, argp);
#else
	int nchrs = vsprintf(buf, fmt, argp);
	ASSERT(static_cast<size_t>(nchrs) < n);
#endif
	return nchrs;
}

// !!! needs a safer implementation (buf overflow still possible w/o vsnprintf)
size_t zstr::sprintf(const char *fmt, ...)
{
	ASSERT(fmt != NULL);
	size_t nicespace = ::strlen(fmt)*SPRINTF_FACTOR;
	if (space() < nicespace) { grow(alloc+nicespace); }
	else if (space() < SPRINTF_MIN) { grow(); }
	va_list argp; // generates error for GNU compiler if /usr/include is in the include path
	va_start(argp, fmt);
	int nchrs = local_vsnprintf(pt, space(), fmt, argp);
	va_end(argp);
	if (nchrs < 0)
	{	ok = false;
		return 0;
	}
	inclen(nchrs);	// asserts if we overran the buffer
	return nchrs;
}


char	zstr::getchr()
{
	char c;
	if (ph < pt) { c = *ph++; --datalen; }
	else { c = '\0'; }
	return c;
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


// skips leading whitespace
zstr&	zstr::skipspace()
{
	adjust(); // can do adjust here since we are moving the head pointer
	while (datalen > 0 && isspace(*ph)) { _skip(); }
	return *this;
}
// removes leading/trailing whitespace characters
zstr&	zstr::prunespace()
{
	skipspace();
	trimspace();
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

#define ZSTRFINDCHRTYPE(test) \
	if (pos >= size()) { return npos; } \
	for (const char* p = ph+pos; p < pt; ++p) \
	{	if (test(*p)) { return p-ph; } \
	} \
	return npos
// find char types

size_t	zstr::find(char c, size_t pos) const
{
	if (pos >= size()) { return npos; }
	const char* p = static_cast<const char*>(memchr(c_str(pos), c, size()-pos));
	return p ? p-ph : npos;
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

// inserts the specified string up to length n at the given position
zstr&	zstr::insert(size_t pos, const char* s, size_t n)
{
	if (n == npos || n == 0) { n = ::strlen(s); }
	if (makehole(pos, n))
	{	memcpy(ph+pos, s, n);
	}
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


// convert special sequences into chars (i.e. \t into tab char)
zstr&	zstr::compressctl()
{
	ParseDelimitedStr(pa, ph, '\0', size(), &datalen);
	adjust();
	return *this;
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

bool zstr::readfile(const char* filename, bool clear)
{
	ifstream infile(filename);
	if (!infile) { return false; }
	if (clear) { reset(); }
	for (char ch; infile.get(ch) && ch != EOF; ) { put(ch); }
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
*	delimiter, false is returned, but the output buffer will contain characters
*	parsed up to that point and pnCopied ppRemain are updated if not NULL.
*	Unconvertable characters preceded by '\' have the preceding '\' retained.
*	NOTE: If BufSize is non-zero, no more than BufSize chars INCLUDING terminating
*	NUL will be written to the output buffer. If it is zero, the number of chars
*	copied is ultimately limited only by the string length of the input string.
*	It is OK to specify the same buffer for pszOut and pszIn.
*
*	The following control character sequences are converted:
*		'\\' - backslash "\"
*		'\n' - new line
*		'\t' - horizontal tab
*		'\v' - vertical tab
*		'\b' - backspace
*		'\r' - carriage return
*		'\f' - form feed
*		'\a' - attention (ASCII BEL)
*		'\e' - escape
*		'\c' - control character following \c; example: "\cg" = <BEL>
*		'\"' - double quote
*		'\Q' - double quote
*		'\'' - single quote
*		'\q' - single quote
*		'\x' - hex sequence. Can be any number of bytes. Terminated by non-hex char.
*			Example: "value=\x01FFab34Hex", "\xF"
*		'\<num>' - octal byte. Only 1 byte. Terminated by non-octal char or 3 digits.
*			Example: "value=\3", "\777"
*
* RETURNS:
*	True if the delimiter was found; false otherwise.
*	If ppRemain != NULL it receives a pointer to the place where parsing
*	stopped. (one past the closing delimiter).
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
	// note breaks & continues rather than if/else structure for speed optimization
	while (nCopied < BufSize)
	{
		if (*pszIn == Delimiter)
		{	if (Delimiter != '\0')
			{	++pszIn; // move past delimiter only if delim != '\0'
			}
			found_delim = true;
			break;
		}
		if (*pszIn == '\0')
		{	break; 	// quit if NUL found before delimiter
		}
		if (*pszIn != '\\')
		{	*pszOut++ = *pszIn++; ++nCopied;	// the usual case, just copy the char
			continue; // slight performance boost
		}
		// we have a backslash (\)
		if (Delimiter != '\0' && *(pszIn+1) == Delimiter) // handle escaped delimiter
		{	*pszOut++ = Delimiter; pszIn+=2; ++nCopied; // MAGIC!! +=2 for '\' and delimiter
			continue; // slight performance boost
		}
		// handle escaped chars
		char cc = escaped_char(*(++pszIn));
		if (cc)
		{	*pszOut++ = cc; ++pszIn; ++nCopied;
			continue;
		}
		if (*pszIn == 'c')	// control char
		{	pszIn++; *pszOut++ = toupper(*pszIn++) - '@'; ++nCopied;
			continue;
		}
		if (*pszIn == 'x')	// hex - unlimited digits
		{	++pszIn;	// move past 'x'
			char hex = 0;
			int nDigits = 0;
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
			continue;
		}
		if (isdigit(*pszIn) && *pszIn != '8' && *pszIn != '9')	// octal - 3 digits max
		{	char octal = 0; int nDigits = 0;
			do
			{	octal = octal * 8 + (*pszIn++ - '0'); nDigits++;
			} while (isdigit(*pszIn) && *pszIn != '8' && *pszIn != '9' && nDigits < 3);
			*pszOut++ = octal; ++nCopied;
		}
		else
		{	*pszOut++ = '\\'; ++nCopied;
			*pszOut++ = *pszIn++; ++nCopied;	// copy the char after
		}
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


/*****************************************************************************
* *** escaped_char ***
*
* DESCRIPTION:
*	For getting the special character specified by "escape strings" such as
*	"\n" for newline. For use when parsing strings from files or user input.
*	The argument is a single character, thus the preceding backslash must be
*	handled by the calling routine. This function is a fast table lookup with
*	the argument character being the index into the table.
*
*	The following control characters are converted:
*		\n - new line
*		\t - horizontal tab
*		\v - vertical tab
*		\b - backspace
*		\r - carriage return
*		\f - form feed
*		\a - attention (ASCII BEL)
*		\e - escape
*		\" - double quote
*		\Q - double quote (non-standard)
*		\' - single quote
*		\q - single quote (non-standard)
*
* RETURNS:
*	The special character, or NUL (\0) for: NUL, \x, \c, \<digit> or other
*	unrecognized characters.
*****************************************************************************/
char escaped_char(char c)
{
	static char ascii_table[] =
	{
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,

		0x00, 0x00, '\"', 0x00, 0x00, 0x00, 0x00, '\'', 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, // space to /
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,	// 0 to ?
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, // @ to O
		0x00, '\"', 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, '\\', 0x00, 0x00, 0x00,	// P to _
		0x00, '\a', '\b', 0x00, 0x00,'\x27','\f', 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, '\n', 0x00,	// ` to o
		0x00, '\'', '\r', 0x00, '\t', 0x00, '\v', 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,	// p to DEL

		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	};
	return ascii_table[c];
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



