//
// routines to convert unsigned values to and from text
//

// DevStudio precompiled headers require that #include StdAfx.h be the first
// source line in the file. i960 projects must define a dummy stdafx.h file.

//#ifdef Kalos_i960
//#include <vxworks.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
//#include <Stdlib.h>
#include <stdlib.h>
//#include <kstdlib.h>  // Emsg (I960)
//#else
//#include <elc/Emsg.h> // Emsg (NT)
//#endif

#include <assert.h>
#include <binconv.h>
#include <CString.h>

//
// convert a text string to an unsigned int value
// Text is expected to be "0b[01]+". The underscore
// character '_' can appear anywhere in the 0,1 sequence.
// (ex. 0b1000_0000_1010_0110)
//
// returns: number of characters read from input
// string until an invalid character was found.
// For a valid string this is the length of the string.
//

int
bin2int(const char* text, UINT& value)
{
	// must start with 0b
	if (strncmpNoCase(text,"0b",2))
		return 0;

	const char* c = text+2;
	UINT v=0;

	// scan until 0/1 not found
	for (; *c; c++)
	{
		if (*c=='0')
		{
			v<<=1;
			continue;
		}
		if (*c=='_')
			continue;
		if (*c!='1')
			break;
		v = (v<<1) + 1;
	}

	// copy value to caller.
	value = v;
	return c-text;
}

//
// convert a mask string to an unsigned int value.
// mask is [n] or [n:m] when n,m are bit positions
// starting at 0.
//
// returns: number of characters read from input
// string until an invalid character was found.
// For a valid string this is the length of the string.
//

int
mask2int(const char* text, UINT& value)
{
	if (text[0]!='[')
		return 0;

	// Get the msb [n]
	const char* c=text+1;
	int a;
	if (sscanf(c, "%d", &a)!=1)
		return 0;
	int b=a;
	while (isdigit(*c)) c++;
	while (isspace(*c)) c++;

	// Get the optional lsb [n:m]
	if (*c==':')
	{
		c++;
		if (sscanf(c, "%d", &b)!=1)
			return 0;
		while (isdigit(*c)) c++;
		while (isspace(*c)) c++;
	}
	if (*c==']')
		c++;

	// Make a range so that a >= b
	if (b>a)
	{
		int t=a;
		a=b;
		b=t;
	}

	// Create the mask
	UINT v=0;
	while((a-b)>=0)
	{
		v=(v<<1)+1;
		a--;
	}

	// Return the results
	value = v<<b;
	return c-text;
}

//
// convert an octal text string to an unsigned int value.
// The underscore (_) character can appear anywhere.
//
// returns: number of characters read from input
// string until an invalid character was found.
// For a valid string this is the length of the string.
//

int
oct2int(const char* text, UINT& value)
{
	UINT v=0;
	const char* c;

	for (c=text; *c; c++)
	{
		if (*c=='_')
			continue;
		if (*c<'0' || *c>'7')
			break;
		v = (v<<3) + (*c-'0');
	}
	value=v;
	return c-text;
}

//
// convert a decimal text string to an unsigned int value.
// The underscore (_) character can appear anywhere.
//
// returns: number of characters read from input
// string until an invalid character was found.
// For a valid string this is the length of the string.
//

int
dec2int(const char* text, UINT& value)
{
	UINT v=0;
	const char* c;

	for (c=text; *c; c++)
	{
		if (*c=='_')
			continue;
		if (!isdigit(*c))
			break;
		v = (v*10) + (*c-'0');
	}
	value=v;
	return c-text;
}

//
// convert a hexadecimal text string to an unsigned int value.
// The underscore (_) character can appear anywhere.
//
// returns: number of characters read from input
// string until an invalid character was found.
// For a valid string this is the length of the string.
//

int
hex2int(const char* text, UINT& value)
{
	// must start with 0x
	if (strncmpNoCase(text,"0x",2))
		return 0;

	UINT v=0;
	const char* c;

	for (c=text+2; *c; c++)
	{
		BYTE i;
		if (*c=='_')
			continue;
		if (!isxdigit(*c))
			break;
		if (isdigit(*c))
			i = *c-'0';
		else
			i = (tolower(*c)-'a')+10;
		v = (v<<4) + i;
	}
	value=v;
	return c-text;
}

//
// Same as bin2int except works with 64 bit values
//

int
bin2int64(const char* text, UINT64& value)
{
	// must start with 0b
	if (strncmpNoCase(text,"0b",2))
		return 0;

	int len=strlen(text);


	const char* c = text+2;
	UINT64 v=0;
	int index=0;

	// lower part
	while(index<len-2)
	{

		if (*c=='0')
		{
			v=v<<1;
			index++;
			c++;
			continue;
		}
		if (*c=='_')
		{
			c++;
			continue;
		}
		if (*c!='1')
			break;

		// *c==1
		v=(	(v<<1) | 1);
		index++;
		c++;
	}

	value=v;
	return len;
}

//
// same as mask2int except works with 64 bit values
//

int
mask2int64(const char* text, UINT64& value)
{
	if (text[0]!='[')
		return 0;

	// Get the msb [n]
	const char* c=text+1;
	int a;
	if (sscanf(c, "%d", &a)!=1)
		return 0;
	int b=a;
	while (isdigit(*c)) c++;
	while (isspace(*c)) c++;

	// Get the optional lsb [n:m]
	if (*c==':')
	{
		c++;
		if (sscanf(c, "%d", &b)!=1)
			return 0;
		while (isdigit(*c)) c++;
		while (isspace(*c)) c++;
	}
	if (*c==']')
		c++;

	// Make a range so that a >= b
	if (b>a)
	{
		int t=a;
		a=b;
		b=t;
	}

	// Create the mask
	UINT64 v=0;
	while((a-b)>=0)
	{
		v=(v<<1)+1;
		a--;
	}

	// Return the results
	value = v<<b;
	return c-text;
}

//
//
// Same as oct2int except works with 64 bit values
//

int
oct2int64(const char* text, UINT64& value)
{
	UINT64 v=0;
	const char* c;

	for (c=text; *c; c++)
	{
		if (*c=='_')
			continue;
		if (*c<'0' || *c>'7')
			break;
		v = (v<<3) + (*c-'0');
	}
	value=v;
	return c-text;
}

//
// Same as dec2int except works with 64 bit values
//

int
dec2int64(const char* text, UINT64& value)
{
	UINT64 v=0;
	const char* c;

	for (c=text; *c; c++)
	{
		if (*c=='_')
			continue;
		if (!isdigit(*c))
			break;
		v = (v*10) + (*c-'0');
	}
	value=v;
	return c-text;
}

//
// Same as hex2int except works with 64 bit values
//

int
hex2int64(const char* text, UINT64& value)
{
	// must start with 0x
	if (strncmpNoCase(text,"0x",2))
		return 0;

	UINT64 v=0;
	const char* c;

	for (c=text+2; *c; c++)
	{
		BYTE i;
		if (*c=='_')
			continue;
		if (!isxdigit(*c))
			break;
		if (isdigit(*c))
			i = *c-'0';
		else
			i = (tolower(*c)-'a')+10;
		v = (v<<4) + i;
	}
	value=v;
	return c-text;
}

//
// Convert verilog number syntax to C style
// Returns the new start of the string. This
// function modifies the input string contents
// only if verilog syntax is detected.
//

char*
adjustVerilogSyntax(char* src)
{
	char* c=src;
	char* newhead=src;
	for (; isdigit(*c); c++)
		;
	if (*c=='\'')
	{
		newhead=c;
		char savechar=*newhead;
		*c++ = '0';
		switch (*c)
		{
		case 'h':
			*c='x';
			break;
		case 'b':
			*c='b';
			break;
		case 'o':
			*c='0';
			break;
		case 'd':
			for (newhead+=2; *newhead=='0'; newhead++)
				;
			if (*newhead=='\0')
				*(--newhead)='0';
			break;
		default:
			*newhead=savechar;
			return src;
		}
	}
	return newhead;
}

//
// Convert a string representation of a number to a 64 bit
// integer value. Accepts C style numbers plus binary (0b....)
// plus mask [n] or [n:m] plus verilog syntax.
// Return TRUE if the conversion was successful
//

BOOL str2int64(const char* text, UINT64& value, int* pBase)
{
	// convert the verilog syntax
	CString buf(text);
	LPTSTR str=buf.GetBuffer(0);
	int len=buf.GetLength();
	LPTSTR word=adjustVerilogSyntax(str);
	len -= (word-str);

	// Get the base conversion
	int base = str2intBase(word);
	if (pBase)
		*pBase=base;

	switch (base)
	{
	case 0: // binary
		return bin2int64(word,value)==len;
		break;

	case 1: // octal
		return oct2int64(word,value)==len;
		break;

	case 2: // decimal by default
	default:
		return dec2int64(word,value)==len;
		break;

	case 3: // hex
		return hex2int64(word,value)==len;
		break;

	case 4: // mask
		return mask2int64(word,value)==len;
		break;
	}

	// never reached
	ASSERT(FALSE);
	return FALSE;
}


//
// Convert a string representation of a number to an
// integer value. Accepts C style numbers plus binary (0b....)
// plus mask [n] or [n:m] plus verilog syntax.
// Return TRUE if the conversion was successful
//

BOOL
str2int(const char* text, UINT& value, int* pBase)
{
	// convert the verilog syntax
	CString buf(text);
	LPTSTR str=buf.GetBuffer(0);
	int len=buf.GetLength();
	LPTSTR word=adjustVerilogSyntax(str);
	len -= (word-str);

	// Get the base conversion
	int base = str2intBase(word);
	if (pBase)
		*pBase=base;

	switch (base)
	{
	case 0: // binary
		return bin2int(word,value)==len;
		break;

	case 1: // octal
		return oct2int(word,value)==len;
		break;

	case 2: // decimal by default
	default:
		return dec2int(word,value)==len;
		break;

	case 3: // hex
		return hex2int(word,value)==len;
		break;

	case 4: // mask
		return mask2int(word,value)==len;
		break;
	}
	return false;
}

//
// Determine the base representation of a number given
// its text format. Returns the same value as that used
// for "base" in int2str plus -1 if the number is not
// valid. Only recognizes C style plus binary (0b) and
// mask [n:m].
//
int
str2intBase(const char* text)
{
	ASSERT(text);
	int dflt=2;         // decimal is default
	if (*text=='0')
	{
		while (*++text=='_');
		switch (*text)
		{
		case 'b' :
		case 'B' :
			return 0;   // "0b" is binary
			break;
		case 'x' :
		case 'X' :
			return 3;   // "0x" is hex
			break;
		case '\0':
			return 2;   // just "0" is decimal
			break;
		}
		dflt=1;         // change default to octal
	}

	if (isdigit(*text))
		return dflt;    // decimal or octal (00 will be octal)

	if (*text=='[')
		return 4;       // [n:m] is mask

	return -1;          // not recognized
}

//
// case insensitive string compare. NT
// already has such a function, stricmp,
// but GNU/i960 doesn't. To avoid conflict
// with NT's function the name is not
// stricmp.
//
int
strncmpNoCase(const char* s, const char* d, unsigned len)
{
	int a, b;

	if (!len)
		return 0;

    do
	{
        a = *s++;
		a = isupper(a) ? tolower(a) : a;
		b = *d++;
		b = isupper(b) ? tolower(b) : b;
    }
	while (--len && a && (a == b) );
	return (a - b);
}



//////////////////////////////
// Data Exchange is NT ONLY //
//////////////////////////////

#ifdef Kalos_NT

//
// DDX using the str2int/int2str routines. Helps to preserve
// the users radix preference on a per-control basis
//
void
DDX_TextIntwRadix(CDataExchange* pDX, int nIDC, unsigned& value, int& radix)
{
	HWND hWndCtrl = pDX->PrepareEditCtrl(nIDC);
	char buf[64];
	if (pDX->m_bSaveAndValidate)
	{
		::GetWindowText(hWndCtrl, buf, 64);
		if (!::str2int(buf, value, &radix))
		{
			AfxMessageBox("Unrecognized integer value");
			pDX->Fail();        // throws exception
		}
	}
	else
	{
		::int2str(value, buf, radix);
		::SetWindowText(hWndCtrl, buf);
	}
}

void
DDX_TextIntwRadix(CDataExchange* pDX, int nIDC, int& value, int& radix)
{
	unsigned uval=(unsigned)value;
	DDX_TextIntwRadix(pDX,nIDC,uval,radix);
	if (pDX->m_bSaveAndValidate)
		value=(int)uval;
}

#endif
