/*****************************************************************************************

  Module : zstr.hxx
  Purpose: string building/manipulation class

  History:
	Michael Holman 1999.03.15 - Original
	Michael Holman 1999.09.02
		Added operator<< functions.
		Added overloaded put functions; retained putchr, putstr for compatibility.

*****************************************************************************************/

#ifndef _ZSTR_HXX_
#define _ZSTR_HXX_

#include <tm_globals.hxx>
#include "debug_goodies.hxx"



/*****************************************************************************
* *** zstr ***
*
*  DESCRIPTION:
*	Handy little class to make ASCIIZ string building code cleaner/safer.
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
*	NOTE: This class does not provide automatic growth of buffer.
*****************************************************************************/
class zstr
{
public:
	enum { ALLOC_BLKSIZE = 256 };
				zstr(size_t bufsize = ALLOC_BLKSIZE);	// make internal buf
				zstr(const char *s);					// make internal and copy str
				zstr(char *buf, size_t bufsize);		// use external buf
				~zstr() { if (dynalloc) { delete [] pa; } }
				zstr(const zstr& z);		  			// copy constructor
	zstr&		operator=  (const zstr& z);    			// copy operator

	void		put(char c);	// append a char
	void		put(const char *s, size_t len);
	void		put(const char *s) { put(s, space()); }
	void		put(const char *s1, const char *s2) { put(s1, s2-s1+1); }
	void		putchr(char c) { put(c); }	// append a char
	void		putstr(const char *s, size_t len) { put(s, len); }
	void		putstr(const char *s) { put(s); }
	void		putstr(const char *s1, const char *s2) { put(s1, s2); }

	void		seekg(size_t i) { if (i<size()) { pg=pa+i; } else { ok=FALSE; } }
	void		get(char& c) { c = (pg<p) ? *pg++ : '\0'; }

	void		adjust()		// automatically updates length
				{ if (chklen) { length=getlen(); p=pa+length; chklen=FALSE; }
				}
	void		adjust(size_t len);	// updates length after ptr() etc.; use when length known
	void		trim(size_t len);
	void		pad(size_t len, char fill = ' ');
	void		chgchr(char c);	// change last char in string

	// these are const: they will not auto-update the length but WILL return the correct
	// response based on the new length (they just wont save it)
	operator const char*() const { return pa; }
	const char*	str()      const { return pa; }
	boolean		needadj()  const { return chklen; }
	boolean		isok()     const { void(size()); return ok; }
	boolean		empty()    const { return boolean(size()==0); }
	size_t		capacity() const { return alloc-1; }
	size_t		size()     const { return chklen==TRUE ? getlen() : length; }
	size_t		space()    const { return capacity()-size(); }
	size_t		strlen()   const { return size(); }     // alias for size()
	const char*	str(size_t i)  const  { return _ptr(i); }	// substring at offset i
	const char&	peek(size_t i) const  { return *_ptr(i); }	// access w/ bounds check

	// The fn's returning non-const ptrs set chklen so that adjust() will fix up length.
	// So only use these if you affect the string length otherwise use the const versions.
	char*		ptr()            { chklen=TRUE; return pa; }
	char*		tail()           { chklen=TRUE; return p; }
	char*		ptr(size_t i)    { chklen=TRUE;	return _ptr(i); }
	char&		at(size_t i)     { return *ptr(i); }	// access w/ bounds check

	zstr&		reset() { ok=TRUE; chklen=FALSE; p=pa; pg=pa; length=0; *p='\0'; return *this; }
	zstr&		operator=  (char c)          { reset(); put(c); return *this; }
	zstr&		operator=  (const char* s)   { reset(); put(s); return *this; }
	zstr&		operator+= (char c)          { put(c); return *this; }
	zstr&		operator+= (const char* s)   { put(s); return *this; }
	zstr&		operator+= (const zstr& z)   { put(z.str()); return *this; }
	zstr&		operator<< (char c) 	     { put(c); return *this; }
	zstr&		operator<< (const char* s)   { put(s); return *this; }
	zstr&		operator<< (const zstr& z)   { put(z.str()); return *this; }
	zstr&		operator>> (char& c) 	     { get(c); return *this; }
	char&		operator[] (size_t i)        { return *(pa+i); } // no bounds check

private:
	char*		_ptr(size_t i) const; // gets pointer at offset i if i is in bounds
	size_t		getlen() const;	// calculates the length
	boolean		ok, dynalloc, chklen;
    char    	*pa;	// head (start of allocated buf)
	char		*p; 	// tail (put pointer)
	char		*pg; 	// get pointer
	size_t		length;
	size_t		alloc;
};


inline zstr 	operator+ (zstr z1, zstr z2)      { zstr r = z1; return r += z2; }
inline zstr 	operator+ (zstr z, char c)        { zstr r = z; return r += c; }
inline zstr 	operator+ (char c, zstr z)        { zstr r = z; return r += c; }
inline zstr 	operator+ (zstr z, const char* s) { zstr r = z; return r += s; }
inline zstr 	operator+ (const char* s, zstr z) { zstr r = s; return r += z; }



/*****************************************************************************
* *** ParseDelimetedStr ***
*
*  DESCRIPTION:
*	Replaces special sequences in the input string with the character they
*	represent. Can seek a delimeter other than the NUL character, If so, the
*	input string pointer should be positioned just past any starting delimeter
*	on entry. Doubled or escaped delimeters are replaced in the output string
*	with the single delimeter character.
*	Replaces delimeter with a NUL. The string pointed to by pszIn will always
*	be the same size or smaller upon exit. If the input string is NUL terminated
*	with no escaped characters (preceded with '\') it will be unaffected.
*	If the Delimeter is not NUL then it is an error if the NUL character is found
*	before the delimeter.
*	NOTE: If BufSize is non-zero no more than BufSize chars INCLUDING terminating
*	NUL will be written to the output buffer. If it is zero the number of chars
*	copied is ultimately limited only by the string length of the input string. 
*
*  RETURNS:
*	Pointer to the place where parsing stopped; NULL if an error occurs.
*****************************************************************************/
const char*			ParseDelimetedStr(char* pszOut, const char* pszIn, char Delimeter, size_t BufSize, size_t* pnCopied = 0);
inline const char* 	ParseDelimetedStr(char* pszIn, char Delimeter = '\0', size_t BufSize = 0)
{	return ParseDelimetedStr(pszIn, pszIn, Delimeter, BufSize, NULL);
}



/*****************************************************************************
* *** cpystr ***
*
*  DESCRIPTION:
*	Safe alternative to strcpy w/o caveats of strncpy.
*	Unlike strncpy: guarantees NUL termination, and does not waste time
*	padding full length of buffer if str is less than maxchars.
*
*  RETURNS:
*	Number of chars copied less terminating NUL (strncpy returns char*).
*****************************************************************************/
size_t		cpystr(char* strto, const char* strfr, size_t maxchars);


// helper functions
inline const char* BooleanStr(boolean b)      { return b ? "TRUE" : "FALSE"; }
inline const char* StrNullChk(const char* s)  { return s != 0 ? s : "(NULL)"; }
// these two are here for legacy code (use the non-underscore version)
inline const char* _BooleanStr(boolean b)     { return BooleanStr(b); }
inline const char* _StrNullChk(const char* s) { return StrNullChk(s); }


/*****************************************************************************
* *** strmatch ***
*
*  DESCRIPTION:
*	TRUE if strings equal up to length of ref.
*****************************************************************************/
boolean strmatch(const char* s, const char* ref);


/*****************************************************************************
* *** MakeIntString ***
*
*  DESCRIPTION:
*	Returns a string representation of int arg.
*****************************************************************************/
const char* MakeIntString(int val);


/*****************************************************************************
* *** ShrinkText ***
*
*  DESCRIPTION:
*	Takes the ASCIIZ string from pszin and reduces its length to at most
*	length characters. This is done in stages as necessary:
*	1. If the strlen is less than length it is copied to pszout unchanged.
*	2. Otherwise all punctuation characters and lower case vowels are removed
*	   unless they are the first letter of a word (note: the first letter
*	   after a punctuation character is considered a first).
*	3. If it is still too long it is truncated.
*	Returns a pointer to pszout
*	The buffer pszout should be at least length+1 characters in size.
*****************************************************************************/
const char* ShrinkText(char* pszout, const char* pszin, size_t length);


#endif // end ifndef _ZSTR_HXX_

