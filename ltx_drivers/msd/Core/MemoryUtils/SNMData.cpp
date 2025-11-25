#define _SNMAFX_

#include "SNMData.h"
#include "DdpAssert.h"
#include <string.h>
#include <stdarg.h> 

void SNMDataClass::initnum(SNMDataClass &fill, unsigned short count, const uintptr_t * a) // DON'T USE IN CONSTRUCTORS!!!
{
	DDPASSERT (count, "Invalid initialization count (internal error).", SNMLIB)
	
	if ( fill.t )
	{
		delete [] fill.d.u;
		fill.d.u = (uintptr_t *)0;
	}
	else
	{
		delete [] fill.d.s;
		fill.d.s = (char *)0;
	}

	fill.t = count;
	fill.d.u = new uintptr_t [t];
	memcpy (fill.d.u, a, sizeof ( uintptr_t ) * t);
	
	return;
}

void SNMDataClass::initstr(SNMDataClass &fill, const char * a)
{
	if ( fill.t )
	{
		delete [] fill.d.u;
		fill.d.u = (uintptr_t *)0;
	}
	else
	{
		delete [] fill.d.s;
		fill.d.s = (char *)0;
	}

	size_t l = strlen ( a ) + 1;
	fill.d.u = (uintptr_t *)0;
	fill.d.s = new char[l];
	memset(fill.d.s, 0, l);
	strcpy(fill.d.s, a);
	fill.t = 0;

	return;
}


// Constructors

SNMDataClass::SNMDataClass()
{
	d.s = (char *)0;
	d.u = new uintptr_t [1];
	memset (d.u, BLANK_FILLER, sizeof(uintptr_t) );
	t = 1;
}

SNMDataClass::SNMDataClass(const unsigned short count, const uintptr_t a1 ...)
{
	va_list data;
	unsigned char i = 0;
	uintptr_t v;

	DDPASSERT (count, "Invalid initialization count (internal error).", SNMLIB)

	t = count;
	d.u = new uintptr_t [t];

	va_start ( data, a1 );     /* Initialize variable arguments. */

	d.u[i] = a1; i++;
	
	for (; i < count; i++)
	{
		v = va_arg ( data, uintptr_t );
		d.u[i] = v;
	}

	va_end ( data );              /* Reset variable arguments.      */
}

SNMDataClass::SNMDataClass(const unsigned short count, const uintptr_t * a)
{
	DDPASSERT (count, "Invalid initialization count (internal error).", SNMLIB)

	t = count;
	d.u = new uintptr_t [t];
	memcpy (d.u, a, sizeof ( uintptr_t ) * t);
}

SNMDataClass::SNMDataClass ( const uintptr_t a4 )
{
	d.s = (char *)0;
	d.u = new uintptr_t [1];
	d.u[0] = a4;
	t = 1;
}

/*
SNMDataClass::SNMDataClass ( const CString &a )
{
	int l = a.GetLength()+1;
	d.u = (unsigned int *)0;
	d.s = new char [l];
	memset (d.s, 0, l);
	strcpy (d.s, (LPCSTR)(a));
	t = 0;
}
*/
	
SNMDataClass::SNMDataClass(const char * a)
{
	size_t l = strlen ( a ) + 1;
	d.u = (uintptr_t *)0;
	d.s = new char[l];
	memset(d.s, 0, l);
	strcpy(d.s, a);
	t = 0;
}

SNMDataClass::SNMDataClass(const SNMDataClass &a)
{
	if ((t = a.t)) // assignment used as truth value
	{
		d.s = (char *)0;
		d.u = new uintptr_t [t];
		memcpy (d.u, a.d.u, sizeof (uintptr_t) * t);
	} else {
		size_t l = strlen(a.d.s)+1;
		d.s = new char[l];
		memset(d.s, 0, l);
		strcpy(d.s, a.d.s);
	}
}

// Destructor

SNMDataClass::~SNMDataClass ()
{
	if ( t )
		delete [] d.u;
	else
		delete [] d.s;
}

// Operation =

const SNMDataClass & SNMDataClass::operator = (const SNMDataClass &a)
{
	if ( &a == this )
		return * this;

	if ( a.t )
		initnum ( * this, a.t, a.d.u );
	else
		initstr ( * this, a.d.s );

	return * this;
}

/*
const SNMDataClass & SNMDataClass::operator = (const CString &a)
{
	initstr ( * this, (LPCSTR) a );
	return * this;
}
*/

const SNMDataClass & SNMDataClass::operator = (const char * a)
{
	initstr ( * this, a );
	return * this;
}

const SNMDataClass & SNMDataClass::operator = (const uintptr_t a)
{
	initnum ( * this, 1, &a );
	return * this;
}

// operator ==

const BOOL SNMDataClass::operator == (const SNMDataClass &a)
{
	if ( &a == this )
		return true;

	if ( !a.t && !t )
		return strcmp ( a.d.s, d.s ) ? false : true;

	if ( a.t != t )
		return false;

	return memcmp ( d.u, a.d.u, sizeof(uintptr_t) * t ) ? false : true;
}

/*
const BOOL SNMDataClass::operator == (const CString &a)
{
	if ( t )
		return false;

	return strcmp ( (LPCSTR)a, d.s ) ? false : true;
}

BOOL operator == (const CString &a, const SNMDataClass &b)
{
	if ( b.t )
		return false;

	return strcmp ( (LPCSTR)a, b.d.s ) ? false : true;
}
*/
const BOOL SNMDataClass::operator == (const char * a)
{
	if ( t )
		return false;

	return strcmp ( a, d.s ) ? false : true;
}
	
BOOL operator == (const char * a, const SNMDataClass &b)
{
	if ( b.t )
		return false;

	return strcmp ( a, b.d.s ) ? false : true;
}

// operator !=

const BOOL SNMDataClass::operator != (const SNMDataClass &a)
{
	return ( *this == a ) ? false : true;
}
/*
const BOOL SNMDataClass::operator != (const CString &a)
{
	return ( *this == a ) ? false : true;
}

BOOL operator != (const CString &a, const SNMDataClass &b)
{
	return ( a == b ) ? false : true;
}
*/
const BOOL SNMDataClass::operator != (const char * a)
{
	return ( *this == a ) ? false : true;
}

BOOL operator != (const char * a, const SNMDataClass &b)
{
	return ( a == b ) ? false : true;
}

// shift operators

const SNMDataClass SNMDataClass::operator <<  (const int n)
{
	DDPASSERT ( n > 0, "Invalid shift count.", SNMLIB )

	if ( !t )
		return SNMDataClass (d.s+n);

	if ( t - n <= 0 )
		return SNMDataClass ( (uintptr_t) 0 );

	return SNMDataClass ( t-n, &(d.u[n]) );
}

const SNMDataClass & SNMDataClass::operator <<= (const int n)
{
	DDPASSERT ( n > 0, "Invalid shift count.", SNMLIB )

	if ( !t )
	{
		if ( strlen (d.s) <= (unsigned) n )
		{
			delete [] d.s;

			d.s = new char [1];

			d.s[0] = '\0';
		}
		else
		{
			size_t l = strlen ( d.s ) - n + 1;
			char * str = new char[l];
		
			memset ( str, 0, l );
			strcpy ( str, d.s + n );

			delete [] d.s;

			d.s = str;
		}
	}
	else
	{
		if ( t <= n )
		{
			delete [] d.u;

			d.u = new uintptr_t [1];

			memset ( d.u, BLANK_FILLER, sizeof(uintptr_t));
		}
		else
		{
			uintptr_t * v = new uintptr_t [t-n];

			memcpy ( v, &(d.u[n]), sizeof(uintptr_t)*(t-n) );

			delete [] d.u;

			d.u = v;
			t -= n;
		}
	}

	return * this;
}

const SNMDataClass SNMDataClass::operator >>  (const int n)
{
	DDPASSERT ( n > 0, "Invalid shift count.", SNMLIB )

	SNMDataClass a;

	if ( !t )
	{
		size_t l = strlen ( d.s ) + n + 1;
		char * str = new char[l];
		
		memset ( str, 0, l );
		memset ( str, ' ', n );
		strcpy ( str+n, d.s );

		a = SNMDataClass ( str );

		delete [] str;

		return a;
	}
	else
	{
		uintptr_t * v = new uintptr_t [t+n];

		memset ( v, BLANK_FILLER, sizeof(uintptr_t)*n );
		memcpy ( &(v[n]), d.u, sizeof(uintptr_t)*t );

		a = SNMDataClass (n+t, v);

		delete [] v;

		return a;
	}
}

const SNMDataClass & SNMDataClass::operator >>= (const int n)
{
	DDPASSERT ( n > 0, "Invalid shift count.", SNMLIB )

	if ( !t )
	{
		size_t l = strlen ( d.s ) + n + 1;
		char * str = new char[l];
		
		memset ( str, 0, l );
		memset ( str, ' ', n );
		strcpy ( str+n, d.s );

		delete [] d.s;

		d.s = str;
	}
	else
	{
		uintptr_t * v = new uintptr_t [t+n];

		memset ( v, BLANK_FILLER, sizeof(uintptr_t)*n );
		memcpy ( &(v[n]), d.u, sizeof(uintptr_t)*t );

		delete [] d.u;

		d.u = v;
		t += n;
	}

	return * this;
}

// selection operator

const uintptr_t SNMDataClass::operator [] (const int n)
{
	DDPASSERT ( n >= 0, "Invalid array index.", SNMLIB )

	if ( !t )
	{
		DDPASSERT ( strlen(d.s) >= (unsigned) n, "Array index is out of range.", SNMLIB )

		return d.s[n];
	}
	else
	{
		DDPASSERT ( t > n, "Array index is out of range.", SNMLIB )

		return d.u[n];
	}
}

const uintptr_t SNMDataClass::Get (const int n) const
{
	DDPASSERT ( n >= 0, "Invalid array index.", SNMLIB )

	if ( !t )
	{
		DDPASSERT ( strlen(d.s) >= (unsigned) n, "Array index is out of range.", SNMLIB )

		return d.s[n];
	}
	else
	{
		DDPASSERT ( t > n, "Array index is out of range.", SNMLIB )

		return d.u[n];
	}
}

const SNMDataClass &SNMDataClass::Delete (const int n)
{
	DDPASSERT ( n >= 0, "Invalid array index.", SNMLIB )

	if ( !t )
	{
		DDPASSERT ( strlen ( d.s ) > (unsigned) n, "Array index is out of range.", SNMLIB )

		strcpy ( d.s + n, d.s + n + 1 );
	}
	else
	{
		DDPASSERT ( t > n, "Array index is out of range.", SNMLIB )

		memcpy ( &(d.u[n]), &(d.u[n+1]), sizeof(uintptr_t)*(t-n-1) );
		t--;
	}

	return * this;
}

void SNMDataClass::Set (const int n, const uintptr_t data)
{
	DDPASSERT ( n >= 0, "Invalid array index.", SNMLIB )

	if ( !t )
	{
		DDPASSERT ( strlen ( d.s ) > (unsigned) n, "Array index is out of range.", SNMLIB )

		d.s[n] = (char) data;
	}
	else
	{
		DDPASSERT ( t > n, "Array index is out of range.", SNMLIB )

		d.u[n] = data;
	}

	return;
}

const int SNMDataClass::Size () const
{
	return (int) (( t ) ? t : strlen ( d.s )); 
}


/*
CString & SNMDataClass::Format ()
{
	static CString r;
	char a[255] = "";
	int i;
	
	if ( !t )
		strncat(strncat(strncat(a,"\"",255),d.s,255),"\"",255);
	else
	{
		for ( i = 0; i < t;  i++ )
		{
				sprintf ( a, "%s x%08lX",a, d.u[i] );
		}

	}

	r = a;

	return r;
}
*/
