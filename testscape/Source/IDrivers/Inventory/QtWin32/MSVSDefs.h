#ifndef MSVSDEFS_H
#define MSVSDEFS_H

// ******************************************************************************
// This file provides support for Qt-Win32 port.
#include <iostream>
#include <fstream>

#include <memory.h>
#include <string.h>
#include <time.h>
#include <windows.h>

using namespace std;

typedef int              BOOL;
typedef unsigned int     UINT;
typedef unsigned long    ULONG;
typedef unsigned short   USHORT;
typedef unsigned long    DWORD;
typedef char             CHAR;
typedef short            SHORT;
typedef long             LONG;

typedef ULONG *PULONG;
typedef USHORT *PUSHORT;

#ifndef FALSE
#define FALSE               0
#endif

#ifndef TRUE
#define TRUE                1
#endif

#ifndef max
#define max(a,b)            (((a) > (b)) ? (a) : (b))
#endif

#ifndef min
#define min(a,b)            (((a) < (b)) ? (a) : (b))
#endif

#define far
#define DRIVER_API extern "C"

#ifndef ASSERT
#define ASSERT(f)          ((void)0)
#endif
/*
 * This overwrites MFC classes CArchive, CStdioFile & CObject to make serialization code available under UNIX
 */

typedef fstream CFile;

class CArchive : public fstream
{
 public:
  const bool IsStoring () const { return m_storing; };
  void SetStoring ( const bool in ) { m_storing = in; };
  CArchive(CFile* pFile=NULL, UINT nMode=0, int nBufSize = 4096, void* lpBuf = NULL) //to ensure Windows compatibility) 
	{ m_storing = false; };

  CArchive& Read(char * buf, int size) 
  {
	  fstream::read(buf,size);
	  return ( *this );
  }

  CArchive& Write(char * buf, int size) 
  {
	  fstream::write(buf,size);
	  return ( *this );
  }

  CArchive& operator>>(char& c)
  {
	char t;
    fstream::get( c ); fstream::get (t);
    return ( *this );
  }

  CArchive& operator>>(unsigned char& c)
  {
	char t;
	char a;
    //fstream::get( c ); //fstream::get (t);
	fstream::get(a);
	c=(unsigned char)a;
	fstream::get (t);
    return ( *this );
  }

  CArchive& operator>>(signed char& c)
  {
	char t;
	char a;
    //fstream::get( c ); //fstream::get (t);
	fstream::get(a);
	c=(unsigned char)a;
	fstream::get (t);
    return ( *this );
  }


  CArchive& operator>>(int& n) 
  {
	fstream::operator>> ( n );
	char t;
	fstream::get (t);
	if (t!=' ') fstream::putback(t);
    return ( *this );
  }

  CArchive& operator>>(unsigned int& n)
  {
    fstream::operator>> ( n ); 
	char t;
	fstream::get (t);
	if (t!=' ') fstream::putback(t);
    return ( *this );
  }

  CArchive& operator>>(long& n)
  {
    fstream::operator>> ( n ); 
	char t;
	fstream::get (t);
	if (t!=' ') fstream::putback(t);
    return ( *this );
  }

  CArchive& operator>>(unsigned long& n)
  {
    fstream::operator>> ( n );
	char t;
	fstream::get (t);
	if (t!=' ') fstream::putback(t);
    return ( *this );
  }

  CArchive& operator>>(short& n)
  {
    fstream::operator>> ( n );

	char t;
	fstream::get (t);
	if (t!=' ') fstream::putback(t);

    return ( *this );
  }

  CArchive& operator>>(unsigned short& n)
  {
    fstream::operator>> ( n );

	char t;
	fstream::get (t);
	if (t!=' ') fstream::putback(t);

    return ( *this );
  }

  CArchive& operator>>(double& n)
  {
    fstream::operator>> ( n ); 
	char t;
	fstream::get (t);
	if (t!=' ') fstream::putback(t);
    return ( *this );
  }

  CArchive& operator>>(float& n)
  {
    fstream::operator>> ( n );
	char t;
	fstream::get (t);
	if (t!=' ') fstream::putback(t);  
	return ( *this );
  }

  CArchive& operator>>(long double& n)
  {
    fstream::operator>> ( n ); 
	char t;
	fstream::get (t);
	if (t!=' ') fstream::putback(t);
    return ( *this );
  }


//////////////

  CArchive& operator<<(char c)
  {
    fstream::operator<< ( c ); fstream::operator<< (" ");
    return ( *this );
  }

  CArchive& operator<<(unsigned char c)
  {
    fstream::operator<< ( c ); fstream::operator<< (" ");
    return ( *this );
  }

  CArchive& operator<<(signed char c)
  {
    fstream::operator<< ( c ); fstream::operator<< (" ");
    return ( *this );
  }

  CArchive& operator<<(int n) 
  {
	fstream::precision(15);
    fstream::operator<< ( n ); fstream::operator<< (" ");
    return ( *this );
  }

  CArchive& operator<<(unsigned int n)
  {
	fstream::precision(15);
    fstream::operator<< ( n ); fstream::operator<< (" ");
    return ( *this );
  }

  CArchive& operator<<(long n)
  {
	fstream::precision(15);
    fstream::operator<< ( n ); fstream::operator<< (" ");
    return ( *this );
  }

  CArchive& operator<<(unsigned long n)
  {
	fstream::precision(15);
    fstream::operator<< ( n ); fstream::operator<< (" ");
    return ( *this );
  }

  CArchive& operator<<(short n)
  {
    fstream::operator<< ( n ); fstream::operator<< (" ");
    return ( *this );
  }

  CArchive& operator<<(unsigned short n)
  {
    fstream::operator<< ( n ); fstream::operator<< (" ");
    return ( *this );
  }

  CArchive& operator<<(bool b)
  {
    fstream::operator<< ( b ); fstream::operator<< (" ");
    return ( *this );
  }

  CArchive& operator<<(double n)
  {
	fstream::precision(15);
    fstream::operator<< ( n ); fstream::operator<< (" ");
    return ( *this );
  }

  CArchive& operator<<(float n)
  {
	fstream::precision(15);
    fstream::operator<< ( n ); fstream::operator<< (" ");
    return ( *this );
  }

  CArchive& operator<<(long double n)
  {
	fstream::precision(20);
    fstream::operator<< ( n ); fstream::operator<< (" ");
    return ( *this );
  }

  char * ReadString ( char * lpsz, unsigned int nMax )
  {
    getline  ( lpsz, nMax );
    return lpsz;
  }

  void WriteString ( char * lpsz )
  {
    fstream::operator<< ( lpsz );
  }
  

 private:
  bool m_storing;
};

typedef class CArchive CStdioFile;

class __declspec(dllimport) CObject 
{
public:
	virtual void Serialize ( CArchive &ar ) { };
};


#endif // MSVSDEFS_H
