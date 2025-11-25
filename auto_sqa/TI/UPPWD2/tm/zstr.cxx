/*****************************************************************************************

  Module : zstr.cxx
  Purpose: string building/manipulation class

  History:
	Original - Michael Holman 1999.03.15     

*****************************************************************************************/

#include <std_globs.hxx>
#include "zstr.hxx"
#include "EV_Buf.hxx"	// for Submit()


const int	INT_STRING_BUF_SIZE = 23; // allow int64 any printf format w/ flag effects

/////////////////////////////////////////////////////////////////////////////////
//			CLASS FUNCTIONS: zstr
/////////////////////////////////////////////////////////////////////////////////


zstr::zstr(size_t bufsize)
{
	alloc=bufsize;
	pa=new char[alloc];
	dynalloc=TRUE;
	reset();
}

zstr::zstr(const char *s)
{
	alloc=::strlen(s)+1;
	alloc=(alloc/ALLOC_BLKSIZE + 1)*ALLOC_BLKSIZE;
	pa=new char[alloc];
	dynalloc=TRUE;
	reset();
	put(s);
}

zstr::zstr(char *buf, size_t bufsize)
{
	ASSERT(buf != 0);
	alloc=bufsize;
	pa=buf;
	dynalloc=FALSE;
	reset();
}

zstr::zstr(const zstr& z)	// copy constructor
{
	alloc = z.capacity()+1;
	pa=new char[alloc];
	dynalloc = TRUE;
	reset();
	ok = z.isok();
	put(z.str());
}

zstr& zstr::operator=(const zstr& z)	// copy operator
{
	if (this != &z)
	{
		if (dynalloc)
		{	delete[] pa;
			alloc = z.capacity()+1;
			pa=new char[alloc];
			dynalloc = TRUE;
		}
		reset();
		ok = z.isok();
		put(z.str());
	}
	return *this;
}

void	zstr::put(char c)	// append a char
{	adjust(); if (space()>0) { *p++=c; *p='\0'; length++; } else { ok=FALSE; }
}

void	zstr::chgchr(char c)	// change last char in string
{	adjust(); if (ok && p!=pa) { *(p-1)=c; } else { ok=FALSE; }
}

void	zstr::put(const char *s, size_t len)
{	adjust();
	if (ok && s!=0)
	{	
		size_t added = cpystr(p, s, ( len<space() ? len : space() ));
		length+=added; p+=added;
		if (space()==0 && added!=len) { ok=FALSE; }	// don't quietly truncate
	}
	else { ok=FALSE; }
}

void	zstr::trim(size_t len)
{	adjust();
	if (len < size())
	{	length=len; p=pa+len; *p='\0';
	}
}

void	zstr::pad(size_t len, char fill)
{	ASSERT(len <= capacity());
	adjust();
	size_t curlen = size();	
	if (len > curlen)
	{	memset(p, len-curlen, fill);
		length=len; p=pa+len; *p='\0';
	}
}

char*	zstr::_ptr(size_t i) const
{	ASSERT(i < size());
	return (pa+i);
}

size_t	zstr::getlen() const
{	size_t len=::strlen(pa);
	ASSERT(len <= capacity());
	return len;
}

void	zstr::adjust(size_t len)
{	ASSERT(len <= capacity());
	length=len; p=pa+len; *p='\0'; chklen=FALSE;
}



/////////////////////////////////////////////////////////////////////////////////
//			GLOBAL FUNCTIONS
/////////////////////////////////////////////////////////////////////////////////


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
size_t	cpystr(char * strto, const char * strfr, size_t maxchars)
{	if (maxchars > 0)
	{	size_t n;
		for (n = 0; *strfr != '\0' && n < maxchars; n++)
		{	*strto++ = *strfr++; // no overlapping buffers
		}
		*strto = '\0'; // unlike strncpy always NUL terminate
		return n; // chars copied excl NUL. unlike strncpy no padding out to maxlen
	}
	return 0;
}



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
const char * ParseDelimetedStr(char *pszOut, const char *pszIn, char Delimeter, size_t BufSize, size_t *pnCopied)
{
	ASSERT(pszIn != NULL);
	size_t      nCopied = 0;

	if (BufSize == 0)
	{	if (Delimeter == '\0')	// don't bother w/ strlen if delimeter is NUL
		{	BufSize = UINT_MAX;
		}
		else
		{	BufSize = strlen(pszIn)+1;
		}
	}
	while (nCopied < BufSize)
	{
		if (*pszIn == Delimeter)
		{	if (Delimeter != '\0')	// replace double delimeter with single one
			{	if (*(pszIn+1) == Delimeter) // separate "if" to avoid going beyond nul
				{	*pszOut++ = Delimeter; pszIn+=2; nCopied++;
					continue;		// keep going
				}
				pszIn++; // move past delimeter (here because: do only if delim != '\0')
			}
			*pszOut = '\0';
			if (pnCopied != NULL) {*pnCopied = nCopied;}
			return pszIn;
		}
		else if (*pszIn == '\0') {break;} // quit if NUL found before delimeter
		else if (*pszIn != '\\')
		{	*pszOut++ = *pszIn++;	// the usual case, just copy the char
			nCopied++;
		}
		else
		{
			if (Delimeter != '\0' && *(pszIn+1) == Delimeter) // handle escaped delimeter
			{	*pszOut++ = Delimeter; pszIn+=2; nCopied++;
			}
			else
			{	// handle escaped chars
				switch (*(++pszIn))
				{
					case 'n':  *pszOut++ = '\n'; pszIn++; nCopied++; break;
					case 't':  *pszOut++ = '\t'; pszIn++; nCopied++; break;
					case 'v':  *pszOut++ = '\v'; pszIn++; nCopied++; break;
					case 'b':  *pszOut++ = '\b'; pszIn++; nCopied++; break;
					case 'r':  *pszOut++ = '\r'; pszIn++; nCopied++; break;
					case 'f':  *pszOut++ = '\f'; pszIn++; nCopied++; break;
					case 'a':  *pszOut++ = '\a'; pszIn++; nCopied++; break;
					case 'e':  *pszOut++ = '\x27'; pszIn++; nCopied++; break;
					case '\\': *pszOut++ = '\\'; pszIn++; nCopied++; break;

					case 'x':	// hex - unlimited digits
						pszIn++;	// move past 'x'
						{	char hex = 0; int nDigits = 0;
							while (isxdigit(*pszIn))
							{	hex = hex * 16;
								if (isdigit(*pszIn)) {hex += (*pszIn - '0');}
								else { hex += toupper(*pszIn) - 'A' + 10;}
								pszIn++; nDigits++;
								if (nDigits == 2)	// copy char every two hex digits
								{	*pszOut++ = hex; nCopied++; hex = 0; nDigits = 0;
								}
							} 
							// handle less than two hex digits
							if (nDigits > 0) {*pszOut++ = hex; nCopied++;}
							break;
						}

					case 'c':	// control char
						pszIn++; *pszOut++ = toupper(*pszIn++) - '@'; nCopied++;
						break;

					case '\"':	// double Quote (")
					case 'Q':	// double Quote (")
						*pszOut++ = '\"'; pszIn++; nCopied++; break;
					case '\'':	// single quote (')
					case 'q':	// single quote (')
						*pszOut++ = '\''; pszIn++; nCopied++; break;
					default:
						if (isdigit(*pszIn) && *pszIn != '8' && *pszIn != '9')	// octal - 3 digits max
						{	char octal = 0; int nDigits = 0;
							do
							{	octal = octal * 8 + (*pszIn++ - '0'); nDigits++;
							} while (isdigit(*pszIn) && *pszIn != '8' && *pszIn != '9' && nDigits < 3); 
							*pszOut++ = octal; nCopied++;
							break;
						}
						else {*pszOut++ = *pszIn++; nCopied++; break;} // copy char after '\'
				}
			}
		}
	}
	// overran the output buffer; force NUL termination & return
	*pszOut = '\0';
	if (pnCopied != NULL) {*pnCopied = 0;}
	return NULL;
}



/*****************************************************************************
* *** strmatch ***
*
*  DESCRIPTION:
*	TRUE if strings equal up to length of ref.
*****************************************************************************/
boolean strmatch(const char* s, const char* ref)
{
	while (*ref != '\0')
	{	if (*s++ != *ref++) { return FALSE; }
	}
	return TRUE;
}



/*****************************************************************************
* *** MakeIntString ***
*
*  DESCRIPTION:
*	Returns a string representation of int arg.
*****************************************************************************/
const char* MakeIntString(int val)
{
	char	szData[INT_STRING_BUF_SIZE+1];
	sprintf(szData, "%d", val);
	return EV_Buffer::Submit(szData); // put in quasi-persistant global buffer space
}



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
const char* ShrinkText(char* pszout, const char* pszin, size_t length)
{
        int count = 0;
	if (strlen(pszin) <= length)
	{	return strcpy(pszout, pszin);
	}
	for (boolean first = TRUE; length > 0; pszin++)
	{
		if (!first)
		{
			if (ispunct(*pszin))
			{	first = TRUE; // next char considered first of a word
				continue;
			}
			if (*pszin=='a' || *pszin=='e' || *pszin=='i' || *pszin=='o' || *pszin=='u')
			{	continue;
			}
		}
		else
		{	first = FALSE;
		}
		*pszout++ = *pszin; // no ++ on pszin here
		count++;
		length--;
	}
        return pszout - count; //Move the pointer back to the begeinning of the array before returning.
}

