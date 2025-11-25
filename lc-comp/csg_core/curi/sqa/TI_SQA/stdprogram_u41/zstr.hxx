
 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : zstr.hxx                
        VERSION NO.     : 1.12
        FILE CREATED    : 11/29/12 14:31:28
        PREVIOUS DELTA  : 04/13/07 15:34:43
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.zstr.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  zstr.hxx                         ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     04/27/00    First SCCS release of Fusion stdprog ***/
/***  dvo   1.2     04/27/00    Unique name for SCCS string var      ***/
/***  dvo   1.3     07/25/00    Add define VX250 for R10.5.2         ***/
/***        1.4     10/07/00    Last major release from LTX          ***/
/***  dvo   1.5     10/07/00    Eliminate static char SCCS line      ***/
/***  dvo   1.6     10/07/00    Eliminate static char SCCS line      ***/
/***  dvo   1.7     01/23/01    Eliminate EV_SCCS_STRINGS; include   ***/
/***                            stdargs.h; delete MakeIntString      ***/
/***  dvo   1.8     04/03/01    Comment out the unimplemented shrink ***/
/***  dvo   1.9     02/19/04    Cleanup and bug fixes from Michael   ***/
/***                            Holman visit February 2004           ***/
/***  dvo   1.10    02/19/04    Pulled zstr code from directory      ***/
/***                            /test1/holman/c/lib/1.54 to get a    ***/
/***                            self-consistent, compilable copy     ***/
/***  dvo   1.11    02/20/04    Move include debug_goodies to        ***/
/***                            zstr.cxx so ReadOperatorInputs method***/
/***                            will compile                         ***/
/***  dvo   1.12    04/13/07    Change all instances of "delimet" to ***/
/***                            "delimit"                            ***/
/***                                                                 ***/
/***********************************************************************/

/*****************************************************************************************

  Copyright (C) LTX Corp. 1999-2004 ALL RIGHTS RESERVED

  Module : zstr.hxx
  Purpose: string building/manipulation class and other useful string functions.

  Tabs   : 4 places.

  TESTING:
 	Uses module self-test code. The module should be compiled as part of a
	stand-alone module test executable and run if any changes are made. See the
	associated <module name>.sqa.cxx file for test code.

  History:
	1999.03.15 Michael Holman
		-Original
	1999.09.02 Michael Holman
		-Added zstr::operator<< functions.
		-Added zstr overloaded put functions; retained putchr, putstr for compatibility.
	1999.11.18 Michael Holman
		-Added ShrinkText.
	1999.11.30 Michael Holman
		-Added zstr::inclen,unadjsize,unadjstrlen functions & setlen alias for adjust(size_t).
		-Added some comments.
	1999.12.30 Michael Holman
		-Added ConvertEscapedChars inlines.
	2000.03.16 Michael Holman
		-Fixed extra '}' in zstr::inclen() (apparently previous rev was never compiled).
		-Added zstr::grow and sprintf
		-Added comments to MakeIntString.
	2000.06.17 Michael Holman
		-Made zstr::zstr(size_t bufsize) allocate an extra byte for NUL (just in case).
	2000.07.11 Michael Holman
		-Added a bunch of functions.
	2001.02.13 Michael Holman
		-Improved comments.
		-zstr put fuctions now return number of bytes added.
		-Added version of cpystr with maxchars parameter.
		-Added put() and operator<< functions for numbers.
		-zstr renamed head pointer to ph and tail to pt.
		-Removed MakeIntString.
	2001.04.10 Michael Holman
		-Fixed zstr comparison operators (wasn't looking at both strings)
	2001.05.04 - Michael Holman
		-Added strstri.
	2001.05.29 - Michael Holman
		-Made zstr::put(const char*, const char*) copy difference between pointers
		 (i.e. if s1==s2 nothing is copied). Must be this way to avoid problems.
	2001.06.07 - Michael Holman
		-Added zstr::parse(zstr&, char).
		-Added ParseDelimitedStr(zstr&, const zstr&, char).
		-Added ParseDelimitedStr(zstr&, const char*, char).
		-Added zstr::skip(char), print_ctlmnemonic, print_ctlc.
		-Implemented a bunch of functions.
	2001.07.03 - Michael Holman
		-Added operator!(const zstr&).
		-Fixed operator<(const char*, const zstr&). Needed to swap string positions.
		-Changed zstr external operator functions to use const zstr& instead of zstr.
	2001.07.25 - Michael Holman
		-Fixed up names of trim/skip functions and improved comments.
		-Eliminated some redundant trim/skip functions.
	2002.08.07 - Michael Holman
		-Changed zstr:npos to const size_t because of new (bogus) gcc warning:
		 "enumeral and non-enumeral type in conditional expression"
	2003.10.24 - Michael Holman
		-More changes to zstr:npos to try to keep both latest GNU and Sun compilers happy.
		-Change to standard bool true/false.
	2004.01.28 - Michael Holman
		-zstr: Add standard iterators begin() & end().
		-zstr: Add specific zstr& versions of strspn & strcspn.

To Do:
	-Add more module test code for 100% coverage.
	-Add mutable for improved automatic length checking.
	-Make zstr ready for implementation as a derivative of std::string
*****************************************************************************************/
#ifndef _ZSTR_HXX_
#define _ZSTR_HXX_

#include "std_globs.hxx"
#include <string.h>
#include <stdarg.h>
#include <ctype.h>
#include "numtoa.hxx"
#if	defined(_REENTRANT)
#	include <pthread.h>
#endif

#if (defined(__EXTENSIONS__) || (__STDC__ == 0 && \
	!defined(_XOPEN_SOURCE) && !defined(_POSIX_C_SOURCE)) || \
	defined(_XPG5)) && !defined(HAVE_SNPRINTF)
#		define HAVE_SNPRINTF
#endif


#ifdef NPOS
#	undef NPOS
#endif
#define NPOS UINT_MAX



/*****************************************************************************
* *** zstr ***
*
* DESCRIPTION:
*	Handy class to make ASCIIZ string building code cleaner/safer.
*	Allows using pre-allocated memory (static or external dynamic) or will
*	create the array and destroy when out of scope.
*	Has functions to return const and non-const strings. If the non-const
*	functions are used a flag is set so that any subsequent accesses will
*	automatically use the new length before proceeding. So it is safe to get
*	a pointer, copy into it using an external function and then request the
*	length of the string. The correct new length will be returned. But using
*	the non-const when not modifying the string leads to un-necessary
*	overhead, so prefer the const functions. Also, it is best to explicitly
*	call adjust() after externally modifying the string if several calls will
*	be made to functions like size(); since otherwise it will have to recalc
*	the size each time. This is because const functions cannot permanently
*	update the length (until compiler supports mutable).
*	NOTE: This class provides for automatic growth of buffer, but not shrinkage.
*	It also provides the grow function to do it manually and the sprintf
*	function will grow the buffer if the space available is less than: the
*	length of the format string times the SPRINTF_FACTOR, or the SPRINTF_MIN.
*
*	Using operators, pointer-like operations like this are possible:
*		zstr a = "abc";
*		a << "123";
*		zstr b = "XYZ";
*		a += b + ' ' + "hello!"
*		cout << a << endl; // "abc123XYZ hello!"
*		cout << *a << endl; // 'a'
*		cout << *(a+3) << endl; // '1'
*		while (isalpha(*a) || isdigit(*a)) { a++; }
*		cout << ++a << endl; // "hello!"
*		cout << --a << endl; // "hello"
*
* LIMITATIONS:
*	MT safe externally. Must call the lock/unlock functions if multiple
*	threads access the object. This is probably best though, since it cuts
*	down on overhead for the vast majority of cases where the object is for
*	only one thread.
*	Should be made ready for implementation as a derivative of std::string
*	when it is available.
*****************************************************************************/
class zstr
{
public:
	typedef char Ch;
	typedef Ch* iterator;
	typedef const Ch* const_iterator;
	typedef Ch* reference;
	typedef const Ch* const_reference;

	enum
	{	ALLOC_BLKSIZE = 256,
		DFLT_NDIGIT = 6,
		SPRINTF_FACTOR = 3,
		SPRINTF_MIN = ALLOC_BLKSIZE
	};
#if defined (__SUNPRO_CC)
	enum { npos = NPOS }; // Sun CC doesn't like static member
#else
	static const size_t npos; // gcc doesn't like enum (signed/unsigned mismatch)
#endif
				zstr(size_t bufsize = ALLOC_BLKSIZE);	// make internal buf
				zstr(const char *s);					// make internal and copy str
				zstr(char *buf, size_t bufsize);		// use external buf
	virtual		~zstr() { if (dynalloc) { delete [] pa; } }
				zstr(const zstr& s);		  			// copy constructor
	zstr&		operator=(const zstr& s);    			// copy operator

	// * * * Put operations (append); these return the number of characters added
	size_t		put(const zstr& s, size_t n = npos);
	void		put(char c);
	void		put(unsigned char c)						{ put(static_cast<char>(c)); }
	size_t		put(size_t n, char c);	// put n chars
	size_t		put(const char *s, size_t n);
	size_t		put(const char *s)  						{ return put(s, npos); }
	// Add string between s1 and s2. If s1 == s2 then nothing is appended
	size_t		put(const char *s1, const char *s2) 		{ return (s2 > s1) ? put(s1, s2-s1) : 0; }
	size_t		put(int v, int radix = 10)					{ numtoa a; return put(a.toa(v, radix)); }
	size_t		put(long v, int radix = 10)					{ numtoa a; return put(a.toa(v, radix)); }
	size_t		put(long long v, int radix = 10)			{ numtoa a; return put(a.toa(v, radix)); }
	size_t		put(unsigned int v, int radix = 10)			{ numtoa a; return put(a.toa(v, radix)); }
	size_t		put(unsigned long v, int radix = 10)		{ numtoa a; return put(a.toa(v, radix)); }
	size_t		put(unsigned long long v, int radix = 10)	{ numtoa a; return put(a.toa(v, radix)); }
	size_t		put(float v)								{ return put(v, DFLT_NDIGIT, 0); }
	size_t		put(float v, int ndigit, int trailing = 0);		// trailing non-zero to retain trailing zeros
	size_t		put(double v)								{ return put(v, DFLT_NDIGIT, 0); }
	size_t		put(double v, int ndigit, int trailing = 0);		// trailing non-zero to retain trailing zeros
#if !defined (_NO_LONGDOUBLE) && !defined (_NO_QUADRUPLE)
	size_t		put(long double v)							{ return put(v, DFLT_NDIGIT, 0); }
	size_t		put(long double v, int ndigit, int trailing = 0);	// trailing non-zero to retain trailing zeros
#endif
	size_t		sprintf(const char *fmt, ...);
	size_t		vsprintf(const char *fmt, va_list argp);
	// * * * aliases for put functions
	void		putchr(char c)  							{ put(c); }
	size_t		putstr(const char *s, size_t n) 			{ return put(s, n); }
	size_t		putstr(const char *s) 						{ return put(s); }
	size_t		putstr(const char *s1, const char *s2)		{ return put(s1, s2); }

	// * * * Append operations (aliases for put that return zstr&)
	zstr&		append(const zstr& s, size_t n = npos)		{ put(s, n);     return *this; }
	zstr&		append(char c) 								{ put(c);        return *this; }
	zstr&		append(size_t n, char c) 					{ put(n, c);     return *this; }
	zstr&		append(unsigned char c)						{ put(c);        return *this; }
	zstr&		append(const char *s, size_t n) 			{ put(s, n);     return *this; }
	zstr&		append(const char *s)  						{ put(s);        return *this; }
	zstr&		append(const char *s1, const char *s2) 		{ put(s1, s2);   return *this; }
	zstr&		append(int v, int radix = 10)				{ put(v, radix); return *this; }
	zstr&		append(long v, int radix = 10)				{ put(v, radix); return *this; }
	zstr&		append(long long v, int radix = 10)			{ put(v, radix); return *this; }
	zstr&		append(unsigned int v, int radix = 10)		{ put(v, radix); return *this; }
	zstr&		append(unsigned long v, int radix = 10)		{ put(v, radix); return *this; }
	zstr&		append(unsigned long long v, int radix = 10){ put(v, radix); return *this; }
	zstr&		append(float v)								{ put(v);        return *this; }
	zstr&		append(float v, int ndigit, int trailing = 0) 		{ put(v, ndigit, trailing); return *this; }
	zstr&		append(double v)							{ put(v);        return *this; }
	zstr&		append(double v, int ndigit, int trailing = 0) 		{ put(v, ndigit, trailing); return *this; }
#if !defined (_NO_LONGDOUBLE) && !defined (_NO_QUADRUPLE)
	zstr&		append(long double v)						{ put(v);        return *this; }
	zstr&		append(long double v, int ndigit, int trailing = 0) { put(v, ndigit, trailing); return *this; }
#endif

	// * * * Stack style syntax
	void		push_back(const zstr& s)	{ put(s); }
	void		push_back(const char* s)	{ put(s); }
	void		push_back(char c)			{ put(c); }
	void		pop_back()					{ decsize(1); }
	const char&	back()			const		{ return *ptr(size()-1); }
	char&		back()						{ return *ptr(size()-1); }
	const char&	front()         const		{ return *ph; }
	char&		front()         			{ return *ph; }

	// * * * Get data out
	// get functions remove the retrieved data from the string.
	// copy/peek functions don't affect the source string.
	void		seekg(size_t pos) 	{ if (pos<size()) { ph=pa+pos; } else { ok = false; } }
	void		get(char& c) 		{ c = getchr(); }
	char		getchr();
	// these all return the number of chars copied out
	size_t		get(zstr &s, size_t pos, size_t n);
	size_t		get(zstr &s, size_t n)	{ return get(s, 0, n); }
	size_t		get(char *s, size_t pos, size_t n, size_t bufsize = 0);
	size_t		get(char *s, size_t n, size_t bufsize = 0)	{ return get(s, 0, n, bufsize); }
	size_t		copy(zstr &s, size_t pos, size_t n) const;
	size_t		copy(zstr &s, size_t n) const { return copy(s, 0, n); }
	size_t		copy(char *s, size_t pos, size_t n, size_t bufsize = 0) const;
	size_t		copy(char *s, size_t n, size_t bufsize = 0) const { return copy(s, 0, n, bufsize); }
	size_t		peek(zstr &s, size_t pos, size_t n) const { return copy(s, pos, n); }
	size_t		peek(char *s, size_t pos, size_t n, size_t bufsize = 0) const { return copy(s, pos, n, bufsize); }

	// * * * Maintenance
	void		adjust();				// automatically updates length
	// updates length after ptr() etc.; use when length known
	void		adjust(size_t n);
	size_t		adjust(const char* ptail)
	{	adjust(ptail - ph);
		return datalen;
	}
	void		setsize(size_t n)     { adjust(n); }
	void		setlen(size_t n)      { adjust(n); }
	void		incsize(size_t n = 1U){ adjust(datalen+n); }		// updates length after ptr() etc.; use when length change known
	void		inclen(size_t n = 1U) { incsize(n); }			// updates length after ptr() etc.; use when length change known
	void		decsize(size_t n = 1U){ adjust((datalen > n) ? datalen-n : 0); } // reduce size by n
	void		declen(size_t n = 1U) { decsize(n); }
	// Increase the capacity to specified newsize. Asserts if not a dynamically allocated zstr.
	// No change if newsize is smaller than current allocated capacity.
	void		grow(size_t newsize);	// increase buffer size
	void		grow() { grow(alloc+ALLOC_BLKSIZE); }	// increase by allocation block size
	zstr&		reset();
	// ask for space for n chars. will grow if needed and possible
	bool		givespace(size_t n); // true if successful

	bool		needadj()   	const { return chklen; }
	size_t		unadjsize()     const { return datalen; } // may be wrong if checklen is true
	size_t		unadjlength()   const { return datalen; } // may be wrong if checklen is true
	bool		good()      	const { void(size()); return ok; }
	bool		isok()      	const { return good(); }
	bool		bad()      		const { return good() ? false : true; }
	bool		empty()     	const { return bool(size()==0); }
	size_t		capacity()  	const { return alloc-1; }
	size_t		size()      	const { return chklen ? getlen() : datalen; } // asserts if overrun
	size_t		length()    	const { return size(); }    // alias for size()
	size_t		strlen()    	const { return size(); }    // alias for size()
	size_t		space()     	const { return capacity()-size(); } 	// available space
	size_t		headspace()     const { return ph-pa; }					// available space between buf start and head
	size_t		tailspace()     const { return capacity()-(pt-pa); }	// available space at tail
	size_t		headcapacity()  const { return capacity()-(ph-pa); }	// capacity considering head pointer location
	const char*	str(size_t i)	const { return _ptr(i); }	// substring at offset i
	const char&	peek(size_t i)  const { return *_ptr(i); }	// access w/ bounds check

	// * * * Modify the string
	// "trim" functions shorten the string from the tail
	zstr&		trimtosize(size_t n);	// shorten so that new size is n; no effect if size() <= n
	zstr&		trim()					{ decsize(); return *this; }	// remove last char
	zstr&		trim(const char* list, size_t listsize = npos)	// remove trailing chars in list
	{	return trimtosize(find_last_not_of(list, npos, listsize));
	}
	zstr&		trim(const zstr& list)	// remove trailing chars in list
	{	return trimtosize(find_last_not_of(list.c_str(), npos, list.size()));
	}
	zstr&		trimlast(char c)		// remove last char if it is c
	{	if (lastchr() == c) { trim(); }
		return *this;
	}
	zstr&		trimspace();			// remove trailing whitespace
	zstr&		trimwhite() 			{ return trimspace(); } // alias
	zstr&		trimws() 				{ return trimspace(); } // alias
	zstr&		trimpunct();			// remove trailing punctuation chars
	// "skip/eat" functions shorten the string from the head
	zstr&		skip(size_t n = 1U);	// remove n leading chars
	zstr&		skip(const char* list, size_t listsize = npos);	// remove any leading chars in list
	zstr&		skip(const zstr& list)  { return skip(list.c_str(), list.size()); } // remove any leading chars in list
	zstr&		skipspace();			// remove leading whitespace
	zstr&		skipwhite() 			{ return skipspace(); } // alias
	zstr&		skipws() 				{ return skipspace(); } // alias
	zstr&		skippunct();			// remove leading punctuation
	zstr&		skiptoken(char c);		// remove leading chars prior to and including c
	zstr&		eatspace() 				{ return skipspace(); } // alias
	zstr&		eatwhite() 				{ return skipspace(); } // alias
	zstr&		eatws() 				{ return skipspace(); } // alias
	zstr&		eatpunct() 				{ return skippunct(); } // alias
	zstr&		eat(size_t n) 			{ return skip(n); }     // alias
	zstr&		eat() 					{ return skip(); }      // alias
	zstr&		eat(const char* list, size_t listsize = npos) 	{ return skip(list, listsize); } // alias
	zstr&		eat(const zstr& list) 	{ return skip(list); }  // alias
	zstr&		eattoken(char c) 		{ return skiptoken(c); }// alias
	// "prune" functions shorten the string at both ends
	zstr&		prunespace();			// removes leading/trailing space characters
	zstr&		prunewhite() 			{ return prunespace(); } // alias
	zstr&		prunews() 				{ return prunespace(); } // alias
	zstr&		prunepunct();			// removes leading/trailing punct characters
	// "no" functions shorten the string throughout its length
	zstr&		nochr(char c);			// removes all occurances of specified character
	zstr&		nochr(const char* list, size_t listsize = npos);	// removes all occurances of characters in list
	zstr&		nochr(const zstr& list) { return nochar(list.c_str(), list.size()); }	// removes all occurances of characters in list
	zstr&		nochar(char c)          { return nochr(c); }	// alias
	zstr&		nochar(const char* list, size_t listsize = npos) { return nochr(list, listsize); } // alias
	zstr&		nochar(const zstr& list) { return nochr(list); }	// alias
	zstr&		nospace();				// removes all white-space characters
	zstr&		nowhite()				{ return nospace(); }
	zstr&		nows()					{ return nospace(); }
	zstr&		nopunct();				// removes all punct characters
	zstr&		nocntrl();				// removes all control characters
	// deletes n characters at position pos.
	zstr&		erase(size_t pos, size_t n = 1);
	zstr&		erase() { return reset(); }
	// inserts n characters at position pos.
	zstr&		insert(size_t pos, char c, size_t n = 1);
	zstr&		insert(size_t pos, size_t n, char c)	{ return insert(pos, c, n); }
	// inserts n chars (npos means all) of a string, starting at the specified position.
	zstr&		insert(size_t pos, const zstr& s, size_t n = npos);
	zstr&		insert(size_t pos, const char* s, size_t n = npos);
	// replaces at most n (all by default) occurances of c, returns # replacements
	size_t		replace(char c, char with, size_t n = npos);
	// replaces at most n (all by default) occurances of s starting at pos, returns # replacements
	size_t		replace(const zstr& s, const zstr& with, size_t pos = 0, size_t n = npos);
	size_t		replace(const zstr& s, const char* with, size_t pos = 0, size_t n = npos);
	size_t		replace(const char* s, const zstr& with, size_t pos = 0, size_t n = npos);
	size_t		replace(const char* s, const char* with, size_t pos = 0, size_t n = npos);
	size_t		replace(const char* s, size_t slen, const char* with, size_t withlen, size_t pos, size_t n);
	// Deletes a substring, and replaces it with another string.
    //          zstr str1 = "abcdefghi";
    //          zstr str2 = "XYZ";
    //          str1.replace(4,2,str2);
    //          cout << str1 << endl; // "abcdXYZghi" 
	zstr&		replace(size_t pos, size_t n, const zstr& s);
	zstr&		replace(size_t pos, size_t n, const char* s, size_t slen = npos);

	// Modifications other than simply removing/inserting characters
	zstr&		uppercase();			// converts string to uppercase
	zstr&		lowercase();			// converts string to lowercase
	zstr&		invertcase();			// converts string to opposite case
	zstr&		mixedcase();			// converts string to mixedcase (lowercase w/ capitalization)
	zstr&		capitalize()			{ return mixedcase(); } // alias
	zstr&		reverse();				// reverse the order of chars in the string
	zstr&		compressctl();			// convert C control sequences into chars (i.e. \t into tab char)
	// Expand control chars into C control sequences (i.e. tab char into \t) except for those listed
	// in exceptions (i.e. expandctl("\t\n") converts all except for newlines and tabs.)
	bool		expandctl(const char* exceptions = ""); // returns false if zstr buffer is a fixed external one and is too small
	// returns a word count. if non-zero the marker when found will count as a word
	// if non-zero the longest parameter will receive the length of the longest word
	size_t		words(size_t len = 0, char marker = '\0', size_t *longest = 0);
	// converts space-separated words into top aligned header format (not for static buffers)
	// wipes-out current contents
	size_t		header(size_t *numrows, char fill, char spmark, char spchar); // operates on this
	size_t		header(const zstr& s, size_t *numrows, char fill, char spmark, char spchar); // copies into this
	size_t		header(const char* s, size_t n, size_t *numrows, char fill, char spmark, char spchar); // copies into this
	size_t		shrinktext(size_t len);	// removes punct, space & non-leading vowels & if needed truncates. Returns new length.
	void		pad(size_t n, char fill = ' ');	// make string size=n, adding fill char to end of string as needed
	void		chgchr(char c); 		// change last char in string

	// * * * searching
	// Find operations: starting from pos; returns position
	// If found, returns the position of the first character, else returns a special value (zstr::npos).
	// follow with skip(size_t) or erase(size_t, size_t) to remove the leading portion if needed

	// Find substrings
	// Finds first occurrence of substring s, starting at position pos.
	size_t		find(const zstr& s, size_t pos = 0) const;
	size_t		find(const char* s, size_t pos = 0) const;
//	size_t		find(const char* s, size_t pos, size_t n) const;
	// case insensitive versions
	size_t		findi(const zstr& s, size_t pos = 0) const;
	size_t		findi(const char* s, size_t pos = 0) const;
//	size_t		findi(const char* s, size_t pos, size_t n) const;
	// Finds last occurrence of substring s, starting at position pos.
	size_t		rfind(const zstr& s, size_t pos = npos) const;
	size_t		rfind(const char* s, size_t pos = npos) const;
//	size_t		rfind(const char* s, size_t pos, size_t n) const;
	// case insensitive versions
	size_t		rfindi(const zstr& s, size_t pos = npos) const;
	size_t		rfindi(const char* s, size_t pos = npos) const;
//	size_t		rfindi(const char* s, size_t pos, size_t n) const;

	// Find characters
	// Finds first occurrence of char c, starting at position pos.
	size_t		find(char c, size_t pos = 0) const;
	size_t		find_first_of(char c, size_t pos = 0) const { return find(c, pos); }
	// Finds first occurrence of any of the chars in list, starting at position pos.
	size_t		find_first_of(const zstr& list, size_t pos = 0) const;
	size_t		find_first_of(const char* list, size_t pos = 0, size_t listsize = npos) const;
	size_t		strspn(const zstr& list) const { return find_first_of(list); }
	size_t		strspn(const char* list) const { return find_first_of(list); }
	// Finds first occurrence of any chars NOT in list, starting at position pos.
	size_t		find_first_not_of(const zstr& list, size_t pos = 0) const;
	size_t		find_first_not_of(const char* list, size_t pos = 0, size_t listsize = npos) const;
	size_t		strcspn(const zstr& list) const { return find_first_not_of(list); }
	size_t		strcspn(const char* list) const { return find_first_not_of(list); }
	// Finds last occurrence of char c, starting at position pos.
	size_t		rfind(char c, size_t pos = npos) const;
	size_t		find_last_of(char c, size_t pos = npos) const { return rfind(c, pos); }
	// Finds last occurrence of any of the chars in list, starting at position pos.
	size_t		find_last_of(const zstr& list, size_t pos = npos) const; // finds any in list
	size_t		find_last_of(const char* list, size_t pos = npos, size_t listsize = npos) const; // finds any in list
	// Finds last occurrence of any chars NOT in list, starting at position pos.
	size_t		find_last_not_of(const zstr& list, size_t pos = npos) const; // finds any not in list
	size_t		find_last_not_of(const char* list, size_t pos = npos, size_t listsize = npos) const; // finds any not in list

	// Find character types
	size_t		findalpha(size_t pos = 0)  const;
	size_t		findupper(size_t pos = 0)  const;
	size_t		findlower(size_t pos = 0)  const;
	size_t		finddigit(size_t pos = 0)  const;
	size_t		findxdigit(size_t pos = 0) const;
	size_t		findalnum(size_t pos = 0)  const;
	size_t		findspace(size_t pos = 0)  const;
	size_t		findpunct(size_t pos = 0)  const;
	size_t		findprint(size_t pos = 0)  const;
	size_t		findgraph(size_t pos = 0)  const;
	size_t		findcntrl(size_t pos = 0)  const;
	size_t		findascii(size_t pos = 0)  const;
	size_t		findwhite(size_t pos = 0)  const { return findspace(pos); } // alias
	// inverse
	size_t		findnotalpha(size_t pos = 0)  const;
	size_t		findnotupper(size_t pos = 0)  const;
	size_t		findnotlower(size_t pos = 0)  const;
	size_t		findnotdigit(size_t pos = 0)  const;
	size_t		findnotxdigit(size_t pos = 0) const;
	size_t		findnotalnum(size_t pos = 0)  const;
	size_t		findnotspace(size_t pos = 0)  const;
	size_t		findnotpunct(size_t pos = 0)  const;
	size_t		findnotprint(size_t pos = 0)  const;
	size_t		findnotgraph(size_t pos = 0)  const;
	size_t		findnotcntrl(size_t pos = 0)  const;
	size_t		findnotascii(size_t pos = 0)  const;
	size_t		findnotwhite(size_t pos = 0)  const { return findnotspace(pos); } // alias

	// * * * parsing
	// Copies out a section up to delimiter and moves the head to the char following it.
	// Also converts escape chars, see ParseDelimitedStr which is called by this.
	// The out string is completely overwritten. Returns true if delimiter found.
	bool		parseout(zstr &out, char delimiter);
	bool		parse(zstr &out, char delimiter) { return parseout(out, delimiter); }
	// Copies in a section up to point where any of the chars in list are found. Returns count of chars copied.
	size_t		parseinfind(zstr &in, const zstr& list);
	size_t		parseinfind(zstr &in, const char* list, size_t listsize = npos);
	size_t		parseinfind(const char* in, const zstr& list, size_t n = npos);
	size_t		parseinfind(const char* in, const char* list, size_t n = npos, size_t listsize = npos);
	// Copies in a section until point where chars not in list are found. Returns count of chars copied.
	size_t		parseinfindnot(zstr &in, const zstr& list);
	size_t		parseinfindnot(zstr &in, const char* list, size_t listsize = npos);
	size_t		parseinfindnot(const char* in, const zstr& list, size_t n = npos);
	size_t		parseinfindnot(const char* in, const char* list, size_t n = npos, size_t listsize = npos);

	// Returns a substring, starting at position pos and of length n
    //          zstr str1 = "abcdefghi"
    //          zstr str2 = str1.substr(6,2);
    //          cout << str2 << endl; // "gh" 
	zstr		substr(size_t pos, size_t n) const;

	// * * * Iterators
	iterator		begin() 				{ return ph; }			// points to first element
	const_iterator	begin() 	const		{ return ph; }
	iterator		end() 					{ return ph+size(); }	// points to one past the last element
	const_iterator	end() 		const		{ return ph+size(); }

	// * * * Access data and queries
	// these are const: they will not auto-update the length but WILL return the correct
	// response based on the new length (they just wont save it)
	operator const char*()  	const { return ph; }     // syntax allows using object as const char* (no c_str() needed)
//	operator char*()  	              { return data(); } // syntax allows using object as char* (no data() needed)
	const char*	data()          const { return ph; }
	const char*	head()          const { return ph; }
	const char*	tail()          const { return pt; }
	const char*	str()       	const { return ph; }
	const char*	c_str()       	const { return ph; }
	const char*	c_str(size_t i) const { return _ptr(i); }
	const char*	ptr(size_t i)   const { return _ptr(i); }
	const char&	at(size_t i)    const { return *_ptr(i); }	// access w/ bounds check
	char		lastchr()       const { return !empty() ? *(pt-1) : '\0'; }
	char		lastchar()      const { return lastchr(); }

	// The fn's returning non-const ptrs set chklen so that adjust() will fix up length.
	// So only use these if you affect the string length otherwise use the const versions.
	char*		data()           { modify(); return ph; }
	char*		head()           { modify(); return ph; }
	char*		tail()           { modify(); return pt; }
	char*		ptr()            { modify(); ph = pa; return pa; }
	char*		buf()            { modify(); ph = pa; return pa; }
	char*		ptr(size_t i)    { modify(); return _ptr(i); }
	char&		at(size_t i)     { return *ptr(i); }	// access w/ bounds check

protected:
	void		modify()         { chklen = true; }
	// these perform no checking; must be used with care
	char*		pbase()          { return pa; }
	char*		pptr()           { return pt; }
	char*		gptr()           { return ph; }
	char*		pbump()          { ++datalen; return ++pt; }
	char*		gbump()          { --datalen; return ++ph; }
	void		_trim()          { --datalen; --pt; } // trim one char at tail
	void		_skip()          { --datalen; ++ph; } // skip one char at head

public:
	zstr&		operator = (char c) 		{ reset(); return append(c); }
	zstr&		operator = (const char* s)  { reset(); return append(s); }
	zstr&		operator = (int v)  		{ reset(); return append(v); }
	zstr&		operator = (long v) 		{ reset(); return append(v); }
	zstr&		operator = (long long v)	{ reset(); return append(v); }
	zstr&		operator = (unsigned int v) { reset(); return append(v); }
	zstr&		operator = (unsigned long v){ reset(); return append(v); }
	zstr&		operator = (unsigned long long v) { reset(); return append(v); }
	zstr&		operator = (float v)		{ reset(); return append(v); }
	zstr&		operator = (double v)		{ reset(); return append(v); }
#if !defined (_NO_LONGDOUBLE) && !defined (_NO_QUADRUPLE)
	zstr&		operator = (long double v)  { reset(); return append(v); }
#endif
	zstr&		operator +=(const zstr& s)  { return append(s); }
	zstr&		operator +=(char c) 		{ return append(c); }
	zstr&		operator +=(const char* s)  { return append(s); }
	zstr&		operator <<(const zstr& s)  { return append(s); }
	zstr&		operator <<(char c) 	    { return append(c); }
	zstr&		operator <<(const char* s)  { return append(s); }
	zstr&		operator <<(int v)  	    { return append(v); }
	zstr&		operator <<(long v) 		{ return append(v); }
	zstr&		operator <<(long long v)	{ return append(v); }
	zstr&		operator <<(unsigned int v) { return append(v); }
	zstr&		operator <<(unsigned long v){ return append(v); }
	zstr&		operator <<(unsigned long long v) { return append(v); }
	zstr&		operator <<(float v)		{ return append(v); }
	zstr&		operator <<(double v)		{ return append(v); }
#if !defined (_NO_LONGDOUBLE) && !defined (_NO_QUADRUPLE)
	zstr&		operator <<(long double v)  { return append(v); }
#endif
	zstr&		operator >>(char& c)	    { get(c); return *this; }
	zstr&		operator >>(zstr& s)	    { get(s, size()); return *this; }
	char&		operator [](size_t i)		{ return *(ph+i); } // no bounds check
	const char&	operator [](size_t i) const { return *(ph+i); } // no bounds check
	zstr&		operator ++()				{ return skip(); }	// prefix
	zstr&		operator ++(int)			{ return skip(); }	// postfix
	zstr&		operator --()				{ return trim(); }  // prefix (Note: this is a delete from tail)
	zstr&		operator --(int)			{ return trim(); }  // postfix (Note: this is a delete from tail)
	char&		operator * ()				{ return *ph; }  // prefix
	const char&	operator * () const			{ return *ph; }  // prefix
	bool 		operator ! () const         { return (bad() || empty()) ? true : false; }
	
	size_t		getmaxpos() const; // max position, npos if empty string
	size_t		limitpos(size_t& pos) const; // limits pos to max pos (npos if empty); returns max pos (npos if empty)

	// Print string while expanding control characters using the fancy mnemonic format i.e. <LF>
	ostream&	print_ctlmnemonic(ostream& ost = cout, const char* exceptions = "", size_t n = npos);
	// Print string while expanding control characters using the C format i.e. \n
	ostream&	print_ctlc(ostream& ost = cout, const char* exceptions = "");
	// read in the entire contents of a file; if clear is true then reset the buffer first
	bool		readfile(const zstr& filename, bool clear = true)	{ return readfile(filename.c_str(), clear); }
	bool		readfile(const char* filename, bool clear = true);
	// Dump the class variables for debugging
	virtual void	dump(ostream& ost = cerr, int indent = 0);

private:
	char*		_ptr(size_t i) const; // gets pointer at offset i if i is in bounds
	size_t		getlen() const;	// calculates the length
	size_t		movehead(size_t n); // move head by n places (shortens string); returns size of move
	bool		makehole(size_t pos, size_t n);
	// variables
	char		ok, dynalloc, chklen;
    char    	*pa;	// allocated memory (start of buffer)
	char		*pt; 	// tail (put pointer)
	char		*ph; 	// head (get pointer)
	size_t		datalen;
	size_t		alloc;
#if	defined(_REENTRANT)
public:
	void		lock()
	{	pthread_mutex_lock(&access_lock);
	}
	void		unlock()
	{	pthread_mutex_unlock(&access_lock);
	}
private:
	pthread_mutex_t access_lock;
#else
public:
	void		lock() {}
	void		unlock() {}
private:
#endif
}; // zstr


// for debugging
//inline const char* VarType(zstr) { return "zstr"; }


// zstr inline bodies
// ------------------
inline void	zstr::adjust()	// automatically updates length
{	if (chklen)
	{	datalen = getlen();
		pt = ph+datalen;
		chklen = false;
	}
}

// replaces at most n (all by default) occurances of string s, returns # replacements
inline size_t	zstr::replace(const zstr& s, const zstr& with, size_t pos, size_t n)
{
	return replace(s.c_str(), s.size(), with.c_str(), with.size(), pos, n);
}
inline size_t	zstr::replace(const zstr& s, const char* with, size_t pos, size_t n)
{
	return replace(s.c_str(), s.size(), with, ::strlen(with), pos, n);
}
inline size_t	zstr::replace(const char* s, const zstr& with, size_t pos, size_t n)
{
	return replace(s, ::strlen(s), with.c_str(), with.size(), pos, n);
}
inline size_t	zstr::replace(const char* s, const char* with, size_t pos, size_t n)
{
	return replace(s, ::strlen(s), with, ::strlen(with), pos, n);
}
// Copies in a section up to point where any of the chars in list are found. Returns count of chars copied.
inline size_t zstr::parseinfind(zstr &in, const zstr& list)
{
	return parseinfind(in.c_str(), list.c_str(), in.size(), list.size());
}
inline size_t zstr::parseinfind(zstr &in, const char* list, size_t listsize)
{
	return parseinfind(in.c_str(), list, in.size(), listsize);
}
inline size_t zstr::parseinfind(const char* in, const zstr& list, size_t n)
{
	return parseinfind(in, list.c_str(), n, list.size());
}
// Copies in a section until point where chars not in list are found. Returns count of chars copied.
inline size_t zstr::parseinfindnot(zstr &in, const zstr& list)
{
	return parseinfindnot(in.c_str(), list.c_str(), in.size(), list.size());
}
inline size_t zstr::parseinfindnot(zstr &in, const char* list, size_t listsize)
{
	return parseinfindnot(in.c_str(), list, in.size(), listsize);
}
inline size_t zstr::parseinfindnot(const char* in, const zstr& list, size_t n)
{
	return parseinfindnot(in, list.c_str(), n, list.size());
}
// converts space-separated words into top aligned header format (not for static buffers)
// wipes-out current contents
inline size_t	zstr::header(size_t *numrows, char fill, char spmark, char spchar)
{
	zstr s = *this;
	return header(s.c_str(), s.size(), numrows, fill, spmark, spchar);
}
inline size_t	zstr::header(const zstr& s, size_t *numrows, char fill, char spmark, char spchar)
{
	return header(s.c_str(), s.size(), numrows, fill, spmark, spchar);
}


// zstr general operators
// ----------------------
inline zstr 	operator + (const zstr& s1, const zstr& s2) { zstr r = s1; return r += s2; }
inline zstr 	operator + (const zstr& s, char c)          { zstr r = s;  return r += c; }
inline zstr 	operator + (char c, const zstr& s)          { zstr r = s;  return r += c; }
inline zstr 	operator + (const zstr& s, const char* cs)  { zstr r = s;  return r += cs; }
inline zstr 	operator + (const char* cs, const zstr& s)  { zstr r = cs; return r += s; }
// these allow pointer style access such as char c = *(zs+3)
inline zstr 	operator + (const zstr& s, size_t inc)      { zstr r = s;  return r.skip(inc); }
inline zstr 	operator + (const zstr& s, int inc)         { zstr r = s;  return r.skip(static_cast<size_t>(inc)); }

// zstr comparison operators
// -------------------------
inline int 		compare(const zstr& s1, const zstr& s2)     { return strcmp(s1.c_str(), s2.c_str()); }
inline int 		compare(const zstr& s,  const char* cs)     { return strcmp(s.c_str(), cs); }
inline int 		compare(const char* cs, const zstr& s)      { return strcmp(cs, s.c_str()); }

inline bool     operator ==(const zstr& s1, const zstr& s2) { return compare(s1, s2) == 0 ? true : false; }
inline bool     operator ==(const zstr& s,  const char* cs) { return compare(s, cs)  == 0 ? true : false; }
inline bool     operator ==(const char* cs, const zstr& s)  { return compare(cs, s)  == 0 ? true : false; }

inline bool     operator !=(const zstr& s1, const zstr& s2) { return compare(s1, s2) != 0 ? true : false; }
inline bool     operator !=(const zstr& s,  const char* cs) { return compare(s, cs)  != 0 ? true : false; }
inline bool     operator !=(const char* cs, const zstr& s)  { return compare(cs, s)  != 0 ? true : false; }

inline bool     operator > (const zstr& s1, const zstr& s2) { return compare(s1, s2) >  0 ? true : false; }
inline bool     operator > (const zstr& s,  const char* cs) { return compare(s, cs)  >  0 ? true : false; }
inline bool     operator > (const char* cs, const zstr& s)  { return compare(cs, s)  >  0 ? true : false; }

inline bool     operator < (const zstr& s1, const zstr& s2) { return compare(s1, s2) <  0 ? true : false; }
inline bool     operator < (const zstr& s,  const char* cs) { return compare(s, cs)  <  0 ? true : false; }
inline bool     operator < (const char* cs, const zstr& s)  { return compare(cs, s)  <  0 ? true : false; }

inline bool     operator >=(const zstr& s1, const zstr& s2) { return compare(s1, s2) >= 0 ? true : false; }
inline bool     operator >=(const zstr& s,  const char* cs) { return compare(s, cs)  >= 0 ? true : false; }
inline bool     operator >=(const char* cs, const zstr& s)  { return compare(cs, s)  >= 0 ? true : false; }

inline bool     operator <=(const zstr& s1, const zstr& s2) { return compare(s1, s2) <= 0 ? true : false; }
inline bool     operator <=(const zstr& s,  const char* cs) { return compare(s, cs)  <= 0 ? true : false; }
inline bool     operator <=(const char* cs, const zstr& s)  { return compare(cs, s)  <= 0 ? true : false; }

// zstr stream operators
// ---------------------
inline ostream& operator <<(ostream& ost, const zstr& s)
{	return ost << s.c_str();
}

inline istream& operator >>(istream& ist, zstr& s)
{	char c;
	ist.get(c);
	s.put(c);
	return ist;
}

// zstr operations
// ---------------
inline zstr&	adjust(zstr& s)			{ s.adjust(); return s; }
inline zstr&	reset(zstr& s)			{ return s.reset(); }
inline zstr&	erase(zstr& s)			{ return s.erase(); }
inline zstr&	trimspace(zstr& s)		{ return s.trimspace(); }
inline zstr&	trimwhite(zstr& s)		{ return s.trimspace(); }
inline zstr&	trimws(zstr& s)			{ return s.trimspace(); }
inline zstr&	trimppunct(zstr& s)		{ return s.trimpunct(); }
inline zstr&	skipspace(zstr& s)		{ return s.skipspace(); }
inline zstr&	skipwhite(zstr& s)		{ return s.skipspace(); }
inline zstr&	skipws(zstr& s)			{ return s.skipspace(); }
inline zstr&	skippunct(zstr& s)		{ return s.skippunct(); }
inline zstr&	eatspace(zstr& s)		{ return s.skipspace(); }
inline zstr&	eatwhite(zstr& s)		{ return s.skipspace(); }
inline zstr&	eatws(zstr& s)			{ return s.skipspace(); }
inline zstr&	eatpunct(zstr& s)		{ return s.skippunct(); }
inline zstr&	prunespace(zstr& s)		{ return s.prunespace(); }
inline zstr&	prunewhite(zstr& s)		{ return s.prunespace(); }
inline zstr&	prunews(zstr& s)		{ return s.prunespace(); }
inline zstr&	prunepunct(zstr& s)		{ return s.prunepunct(); }
inline zstr&	nospace(zstr& s)		{ return s.nospace(); }
inline zstr&	nowhite(zstr& s)		{ return s.nospace(); }
inline zstr&	nows(zstr& s)			{ return s.nospace(); }
inline zstr&	nopunct(zstr& s)		{ return s.nopunct(); }
inline zstr&	nocntrl(zstr& s)		{ return s.nocntrl(); }
inline zstr&	uppercase(zstr& s)		{ return s.uppercase(); }
inline zstr&	lowercase(zstr& s)		{ return s.lowercase(); }
inline zstr&	invertcase(zstr& s)		{ return s.invertcase(); }
inline zstr&	mixedcase(zstr& s)		{ return s.mixedcase(); }
inline zstr&	capitalize(zstr& s)		{ return s.capitalize(); }
inline zstr&	reverse(zstr& s)		{ return s.reverse(); }
inline zstr&	compressctl(zstr& s)	{ return s.compressctl(); }


inline const char*	strcpy(zstr& s1, const zstr& s2)  { s1 = s2; return s1.c_str(); }
inline const char*	strcpy(zstr& s1, const char* s2)  { s1 = s2; return s1.c_str(); }
inline const char*	strcat(zstr& s1, const zstr& s2)  { s1 << s2; return s1.c_str(); }
inline const char*	strcat(zstr& s1, const char* s2)  { s1 << s2; return s1.c_str(); }
inline const char*	strncpy(zstr& s1, const zstr& s2, size_t n)  { s1.reset().append(s2, n); return s1.c_str(); }
inline const char*	strncpy(zstr& s1, const char* s2, size_t n)  { s1.reset().append(s2, n); return s1.c_str(); }
inline const char*	strncat(zstr& s1, const zstr& s2, size_t n)  { s1.append(s2, n); return s1.c_str(); }
inline const char*	strncat(zstr& s1, const char* s2, size_t n)  { s1.append(s2, n); return s1.c_str(); }
inline size_t		strlen(const zstr& s)  { return s.size(); }


// misc helper functions
inline const char* BooleanStr(bool b)      { return b ? "TRUE" : "FALSE"; }
inline const char* BoolStr(bool b)         { return b ? "TRUE" : "FALSE"; }
inline const char* bool_str(bool b)        { return b ? "true" : "false"; }
inline const char* StrNullChk(const char* s)  { return s != 0 ? s : "(NULL)"; }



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
*	If the Delimiter is not NUL and the NUL character is found before delimiter
*	delimiter then false is returned, but the output buffer will contain characters
*	parsed up to that point and pnCopied ppRemain are updated if not NULL.
*	Escaped wildcard chars ('?','*') are copied with the preceding '\'.
*	NOTE: If BufSize is non-zero no more than BufSize chars INCLUDING terminating
*	NUL will be written to the output buffer. If it is zero the number of chars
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
* RETURNS:
*	True if the delimiter was found; false otherwise.
*	If ppRemain != NULL it receives pointer to the place where parsing stopped.
*	If pnCopied != NULL it receives the number of chars copied excluding the
*	terminating NUL.
*****************************************************************************/
bool ParseDelimitedStr(char* pszOut, const char* pszIn, char Delimiter, size_t BufSize, size_t* pnCopied, const char** ppRemain);
// returns the number of chars parsed from input string in pnParsed if != NULL
bool ParseDelimitedStr(char* pszOut, const char* pszIn, char Delimiter, size_t BufSize, size_t* pnCopied, size_t* pnParsed);
bool ParseDelimitedStr(zstr& out, const zstr& in, char Delimiter, size_t* pnParsed = 0);
bool ParseDelimitedStr(zstr& out, const char* pszIn, char Delimiter, size_t* pnParsed = 0);

// returns pointer to place parsing stopped or NULL if delimiter not found or error
inline const char*	ParseDelimitedStr(char* pszOut, const char* pszIn, char Delimiter, size_t BufSize, size_t* pnCopied = 0)
{	const char* premain;
	return (ParseDelimitedStr(pszOut, pszIn, Delimiter, BufSize, pnCopied, &premain)) ? premain : NULL;
}
// returns pointer to place parsing stopped or NULL if delimiter not found or error
inline const char* 	ParseDelimitedStr(char* pszIn, char Delimiter = '\0', size_t BufSize = 0)
{	return ParseDelimitedStr(pszIn, pszIn, Delimiter, BufSize);
}
// returns pointer to place parsing stopped or NULL if delimiter not found or error
inline const char* 	ParseDelimitedStr(zstr& str, char Delimiter = '\0')
{	size_t ncopied;
	const char* p = ParseDelimitedStr(str.data(), str.c_str(), Delimiter, str.capacity(), &ncopied);
	str.adjust(ncopied);
	return p;
}

// These offer a more descriptive name when just converting escaped chars and not actually parsing.
inline void 	ConvertEscapedChars(char* pszOut, const char* pszIn, size_t BufSize = 0)
{	ParseDelimitedStr(pszOut, pszIn, '\0', BufSize);
}
inline void 	ConvertEscapedChars(char* pszIn, size_t BufSize = 0)
{	ParseDelimitedStr(pszIn, pszIn, '\0', BufSize);
}
inline void 	ConvertEscapedChars(zstr& str)
{	size_t ncopied;
	ParseDelimitedStr(str.data(), str.c_str(), '\0', str.capacity(), &ncopied);
	str.adjust(ncopied);
}
// This function does not modify the input buffer
inline char	ConvertOneEscapedChar(const char* pszIn)
{	char char_buf[sizeof(char)+1]; // 1 for char & 1 for NUL
	ParseDelimitedStr(char_buf, pszIn, '\0', sizeof(char_buf));
	return *char_buf;
}



/*****************************************************************************
* *** escaped_char ***
*
* DESCRIPTION:
*	For getting the special character specified by "escape strings" such as
*	"\n" for newline. For use when parsing strings from files or user input.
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
*		'\"' - double quote
*		'\Q' - double quote
*		'\'' - single quote
*		'\q' - single quote
*	The following sequences are NOT converted (return NUL):
*		'\c' - control character following \c; example: "\cg" = <BEL>
*		'\x' - hex sequence. Can be any number of bytes. Terminated by non-hex char.
*			Example: "value=\x01FFab34Hex", "\xF"
*		'\<num>' - octal byte. Only 1 byte. Terminated by non-octal char or 3 digits.
*			Example: "value=\3", "\777"
*
* RETURNS:
*	The special character, or NUL (\0) for: NUL, \x, \c, \<digit> or other
*	unrecognized sequences
*****************************************************************************/
char escaped_char(char c);

inline unsigned char escape_str_to_char(const char* str)
{
	return ConvertOneEscapedChar(str);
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
const char* char_to_mnemonic_str(unsigned char chr);
const char* char_to_escape_str(unsigned char chr);
inline const char* ChrToStr(unsigned char chr) // alias
{	return char_to_mnemonic_str(chr);
}



/*****************************************************************************
* *** ctl_str ***
*
*	Converts strings with control characters to displayable strings.
*	Allocates a buffer for the modified copy (original string is unchanged).
*****************************************************************************/
class ctl_str
{
public:
	ctl_str() {}
	ctl_str(const char* s, size_t len = 0)
	{	convert(s, len);
	}
	ctl_str(ostream& ost, const char* s, size_t len = 0)
	{	ost << convert(s, len);
	}
	~ctl_str() {}
	const char* convert(const char* s, size_t len = 0);
	const zstr& convert(const zstr& s);
	const zstr& data() { return buf; }
private:
	zstr buf;
};



/*****************************************************************************
* *** shrinktext ***
*
* DESCRIPTION:
*	Takes the ASCIIZ string from pszin and reduces its length to at most
*	outlength characters. This is done in stages as necessary:
*	1. If the inlength is less than outlength it is copied to pszout unchanged
*	   (unless the outlength is zero; then it will shrink but not be truncated).
*	   If the inlength is zero a strlen is done to determine the input string length.
*	2. Otherwise all punctuation characters and lower case vowels are removed
*	   unless they are the first letter of a word (note: the first letter
*	   after a punctuation character (including whitespace) is considered a first).
*	3. If it is still too long it is truncated.
*	Returns the length of the shrunken string.
*	The buffer pszout should be at least outlength+1 characters in size.
*	The pszout and pszin pointers can point to the same location.
*****************************************************************************/
size_t shrinktext(char* pszout, const char* pszin, size_t outlength, size_t inlength = 0);
inline size_t shrinktext(char* str, size_t outlength, size_t inlength = 0)
{	return shrinktext(str, str, outlength, inlength);
}
inline size_t shrinktext(zstr& str, size_t outlength)
{	return shrinktext(str.data(), str.c_str(), outlength, str.size());
}
// legacy aliases
inline size_t ShrinkText(char* pszout, const char* pszin, size_t outlength, size_t inlength = 0)
{	return shrinktext(pszout, pszin, outlength, inlength);
}
inline size_t ShrinkText(char* str, size_t outlength, size_t inlength = 0)
{	return shrinktext(str, str, outlength, inlength);
}
inline size_t ShrinkText(zstr& str, size_t outlength)
{	return shrinktext(str.data(), str.c_str(), outlength, str.size());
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
*	Number of chars copied less terminating NUL (strncpy returns char*).
*****************************************************************************/
size_t	cpystr(char* strto, const char* strfr, size_t maxchars);
size_t	cpystr(char *strto, const char *strfr, size_t copylen, size_t maxchars);



/*****************************************************************************
* *** strequ ***
*
* DESCRIPTION:
*	True if strings equal.
*	strequi is case insensitive version.
*****************************************************************************/
inline bool strequ(const char* s1, const char* s2)
{	return (strcmp(s1, s2) == 0) ? true : false;
}
inline bool strequi(const char* s1, const char* s2)
{	return (strcasecmp(s1, s2) == 0) ? true : false;
}



/*****************************************************************************
* *** strmatch ***
*
* DESCRIPTION:
*	True if ASCIIZ strings equal up to length of ref.
*	strmatchi is case insensitive version.
*****************************************************************************/
bool strmatch(const char* s, const char* ref);
bool strmatchi(const char* s, const char* ref);



/*****************************************************************************
* *** strmatch ***
*
* DESCRIPTION:
*	True if strings equal up to length n or length of ref. If n < reflen it
*	returns false since s cannot then possibly match ref.
*	If n or reflen == NPOS then the respective s or ref string length is used.
*	strmatchi is case insensitive version.
*****************************************************************************/
bool strmatch(const char* s, const char* ref, size_t n, size_t reflen = NPOS);
inline bool strmatch(const zstr& s, const zstr& ref, size_t n, size_t reflen = NPOS)
{	return strmatch(s.c_str(), ref.c_str(), ((n != NPOS) ? n : s.size()), ((reflen != NPOS) ? reflen : ref.size()));
}
inline bool strmatch(const zstr& s, const char* ref, size_t n, size_t reflen = NPOS)
{	return strmatch(s.c_str(), ref, ((n != NPOS) ? n : s.size()), reflen);
}
inline bool strmatch(const char* s, const zstr& ref, size_t n, size_t reflen = NPOS)
{	return strmatch(s, ref, n, ((reflen != NPOS) ? reflen : ref.size()));
}
bool strmatchi(const char* s, const char* ref, size_t n, size_t reflen = NPOS);
inline bool strmatchi(const zstr& s, const zstr& ref, size_t n, size_t reflen = NPOS)
{	return strmatchi(s.c_str(), ref.c_str(), (n != NPOS) ? n : s.size(), ((reflen != NPOS) ? reflen : ref.size()));
}
inline bool strmatchi(const zstr& s, const char* ref, size_t n, size_t reflen = NPOS)
{	return strmatchi(s.c_str(), ref, ((n != NPOS) ? n : s.size()), reflen);
}
inline bool strmatchi(const char* s, const zstr& ref, size_t n, size_t reflen = NPOS)
{	return strmatchi(s, ref, n, ((reflen != NPOS) ? reflen : ref.size()));
}



/*****************************************************************************
* *** strequwild ***
*
* DESCRIPTION:
*	Compares strings for a match using '?' and '*' wildcards. True if they
*	match (up to length n of the string s). The ref string may contain
*	wildcards. They must be escaped using the '\' character to match the
*	literal characters (i.e. "\?", "\*", "\\").
*	If insensitive is true the comparison is case insensitive.
*	The function has length parameters for both strings so that non-NUL
*	terminated strings can be used. If the lengths are specified as 0 or
*	UINT_MAX then a strlen is performed and the resulting length is used.
*	A trailing backslash ('\') in the ref string without a following character
*	is an error and will result in the function returning false.
*	Wildcards:
*		? - match any one char
*		* - match any number of chars
*****************************************************************************/
bool strequwild(const char* s, const char* ref, size_t n = NPOS, size_t reflen = NPOS, bool insensitive = false);
inline bool strequwild(const zstr& s, const zstr& ref, size_t n = NPOS, bool insensitive = false)
{	return strequwild(s.c_str(), ref.c_str(), ((n != NPOS) ? n : s.size()), ref.size(), insensitive);
}
inline bool strequwild(const zstr& s, const char* ref, size_t n = NPOS, size_t reflen = NPOS, bool insensitive = false)
{	return strequwild(s.c_str(), ref, ((n != NPOS) ? n : s.size()), reflen, insensitive);
}
inline bool strequwild(const char* s, const zstr& ref, size_t n = NPOS, bool insensitive = false)
{	return strequwild(s, ref.c_str(), n, ref.size(), insensitive);
}
// case insensitive
inline bool strequwildi(const char* s, const char* ref, size_t n = NPOS, size_t reflen = NPOS)
{	return strequwild(s, ref, n, reflen, true);
}
inline bool strequwildi(const zstr& s, const zstr& ref, size_t n = NPOS)
{	return strequwild(s.c_str(), ref.c_str(), ((n != NPOS) ? n : s.size()), ref.size(), true);
}
inline bool strequwildi(const zstr& s, const char* ref, size_t n = NPOS, size_t reflen = NPOS)
{	return strequwild(s.c_str(), ref, ((n != NPOS) ? n : s.size()), reflen, true);
}
inline bool strequwildi(const char* s, const zstr& ref, size_t n = NPOS)
{	return strequwild(s, ref.c_str(), n, ref.size(), true);
}



/*****************************************************************************
* *** strstri ***
*
* DESCRIPTION:
*	Case-insensitive version of strstr.
*****************************************************************************/
char* strstri(const char* s1, const char* s2);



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
*	Returns the zstr& argument.
*****************************************************************************/
zstr& expandchrset(zstr& set, const char* s, size_t n = NPOS);
inline zstr& expandchrset(zstr& set, const zstr& s, size_t n = NPOS)
{	return expandchrset(set, s.c_str(), ((n != NPOS) ? n : s.size()));
}
// expands the string in set
inline zstr& expandchrset(zstr& set)
{	zstr s = set;
	return expandchrset(set, s.c_str(), s.size());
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
size_t str_find_first_of(const char* s, const char* list, size_t n = NPOS, size_t listlen = NPOS);
inline size_t str_find_first_of(const zstr& s, const zstr& list, size_t n = NPOS)
{	return str_find_first_of(s, list, ((n != NPOS) ? n : s.size()), list.size());
}
inline size_t str_find_first_of(const zstr& s, const char* list, size_t n = NPOS, size_t listlen = NPOS)
{	return str_find_first_of(s, list, ((n != NPOS) ? n : s.size()), listlen);
}
inline size_t str_find_first_of(const char* s, const zstr& list, size_t n = NPOS)
{	return str_find_first_of(s, list, n, list.size());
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
size_t str_find_first_not_of(const char* s, const char* list, size_t n = NPOS, size_t listlen = NPOS);
inline size_t str_find_first_not_of(const zstr& s, const zstr& list, size_t n = NPOS)
{	return str_find_first_not_of(s, list, ((n != NPOS) ? n : s.size()), list.size());
}
inline size_t str_find_first_not_of(const zstr& s, const char* list, size_t n = NPOS, size_t listlen = NPOS)
{	return str_find_first_not_of(s, list, ((n != NPOS) ? n : s.size()), listlen);
}
inline size_t str_find_first_not_of(const char* s, const zstr& list, size_t n = NPOS)
{	return str_find_first_not_of(s, list, n, list.size());
}



/*****************************************************************************
* *** next_token ***
*
* DESCRIPTION:
*	Searches *data for the characters in list and returns the length of the
*	string up to the first of these characters; also the pointer pointed to by
*	data is updated to point to the the first character that contains none of
*	the characters in list. This function is a safe alternative to strtok.
*	Unlike strtok it does not modify the buffer so that the token pointed to
*	via the data argument is not NUL-terminated at the point where the
*	separator (from list) is found. The function may be called repeatedly with
*	the same arguments to move through a string parsing out tokens.
*	The function never fails; when there are no more tokens the return value
*	is 0 and the variable pointed to by the parsed_data argument is unaffected.
*	If specified, n will limit the search to that many characters of s so
*	that non-NUL terminated strings can be used. If the length is specified as
*	NPOS then the string length is used (determined via strlen for const char*).
*****************************************************************************/
//size_t next_token(const char** data, const char* list, size_t n = NPOS, size_t listlen = NPOS);



/*****************************************************************************
* *** chrequi ***
*
* DESCRIPTION:
*	Case-insensitive test to see if chars are the same. True if they are.
*****************************************************************************/
inline bool chrequi(char c1, char c2)
{
	return (bool)(toupper(c1) == toupper(c2));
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
size_t	word_count(const char* s, size_t len = 0, char marker = '\0', size_t *longest = 0, size_t *count = 0);



/*****************************************************************************
* *** toalpha ***
*
* DESCRIPTION:
*	Converts integer (0-25) to an alpha char (A-Z).
*
* PARAMETERS:
*	digit		- integer 0-25
*	error_char	- char to return if input is out of range
*
* RETURNS:
*	char A-Z or error_char if input is <0 or >25
*****************************************************************************/
inline char toalpha(int digit, char error_char = '?')
{
	return (digit >= 0 && digit <= 'Z'-'A') ? 'A'+digit : error_char;
}



/*****************************************************************************
* *** toalphanum ***
*
* DESCRIPTION:
*	Converts integer (0-35) to an alpha-numeric char (0-9A-Z).
*
* PARAMETERS:
*	digit		- integer 0-35
*	error_char	- char to return if input is out of range
*
* RETURNS:
*	char 0-9,A-Z or error_char if input is <0 or >35
*****************************************************************************/
inline char toalphanum(int digit, char error_char = '?')
{
	const char table[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";
	return (digit >= 0 && digit < static_cast<int>(sizeof(table)-1)) ? table[digit] : error_char;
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
int alphanumtobin(char digit, int error_value = 0);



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
int hexasciitobin(char digit, int error_value = 0);



/*****************************************************************************
* *** islisted ***
*
*  DESCRIPTION:
*	True if the char c is in the list. If a listsize is nonzero & not equal
*	NPOSfor the list then NUL can be one of the chars searched for, otherwise
*	the list is terminated by NUL.
*****************************************************************************/
bool islisted(const char* list, char c, size_t listsize = 0);



/*****************************************************************************
* *** charbuf ***
*
*  DESCRIPTION:
*	When you want a single char stored as a NUL terminated string.
*	This class only takes up two chars of memory space.
*****************************************************************************/
class charbuf
{
public:
	charbuf()
	{	buf[0] = '\0'; buf[1] = '\0';
	}
	charbuf(char c)
	{	buf[0] = c; buf[1] = '\0';
	}
	void chr(char c)             { *buf = c; }
	char chr()             const { return *buf; } // use when ambiguity between char/const char*
	const char* str()      const { return buf; }  // use when ambiguity between char/const char*
	const char* data()     const { return buf; }
	void data(char c)            { *buf = c; }
	charbuf& operator =(char c)  { data(c); return *this; }
	operator char()        const { return *buf; } // syntax allows using object as char
	operator const char*() const { return buf; }  // syntax allows using object as const char*
private:
	char buf[sizeof(char)+1];
};



// overloaded cover for strtok to get MT safe version if needed
#if	defined(__EXTENSIONS__) || defined(_REENTRANT)
inline char* strtok(char* s, const char* tokens, char** lasts)
{	return strtok_r(s, tokens, lasts);
}
#else
inline char* strtok(char* s, const char* tokens, char** /*lasts*/)
{	return strtok(s, tokens);
}
#endif



#endif // _ZSTR_HXX_



/*                                     ////
                                      |. .|
                                     <| ^ |>
                                     (  -  )
                               ooo   -------   ooo
********************************************************************************/
