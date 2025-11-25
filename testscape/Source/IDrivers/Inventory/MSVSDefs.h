#ifndef MSVSDEFS_H
#define MSVSDEFS_H

// ******************************************************************************
// This file provides support for SOLARIS port. No NT stuff should be placed here.

#ifndef WIN32
#define UNIX_STATIC static
#else
#define UNIX_STATIC
#endif

#ifndef _AFXDLL

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifndef WIN32 //added for porting to ASLX
#include <strings.h>
#include <sys/ioctl.h>
#include <sys/time.h>
#endif // WIN32 //added for porting to ASLX
#include <time.h>

#ifdef __cplusplus
#include <fstream>
#include <iostream>
#endif

typedef int              BOOL;
typedef int                OLD_BOOL;
typedef unsigned int       UINT;
typedef unsigned int       ULONG;
typedef unsigned short     USHORT;
typedef unsigned char      UCHAR;
typedef unsigned int       DWORD;
typedef char               CHAR;
typedef short              SHORT;

//typedef int              WORD;
typedef unsigned short     WORD;

typedef signed int         LONG;

typedef ULONG *PULONG;
typedef USHORT *PUSHORT;

#define _BIG_ENDIAN

#ifndef FALSE
#define FALSE               0
#endif

#ifndef TRUE
#define TRUE                1
#endif

#if ( __GNUC__ * 10000 + __GNUC_MINOR__ * 100 + __GNUC_PATCHLEVEL__ ) >= 30400 && defined(__cplusplus)

// Having max() and min() be macros is detrimental to STL because it utilizes
// std::max() and std::min().  The preprocessor will replace max() with the
// body of the macro leaving a std:: before it.  This obviously doesn't compile
// Use the std template functions instead.  This isn't quite as flexible, but
// should generally work right.

#include <algorithm>
using std::max;
using std::min;

#else

#ifndef max
#define max(a,b)            (((a) > (b)) ? (a) : (b))
#endif

#ifndef min
#define min(a,b)            (((a) < (b)) ? (a) : (b))
#endif

#endif

#define far

#ifdef __cplusplus
#define DRIVER_API extern "C"
#else
#define DRIVER_API extern
#endif

#ifndef ASSERT
#define ASSERT(f)          ((void)0)
#endif

#ifdef __cplusplus


/*
 * This overwrites MFC classes CArchive, CStdioFile & CObject to make serialization code available under UNIX
 */
 
class CFile : public std::fstream
{
public:
	enum SeekPosition { begin = 0x0, current = 0x1, end = 0x2 };
};

class CArchive : public std::fstream
{
 public:
  using std::basic_istream<char, std::char_traits<char> >::operator>>;
  using std::basic_ostream<char, std::char_traits<char> >::operator<<;
  
  const bool IsStoring () const { return m_storing; };
  void SetStoring ( const bool storing ) { m_storing = storing; };
  CArchive(CFile* pFile=NULL, UINT nMode=0, int nBufSize = 4096, void* lpBuf = NULL) //to ensure Windows compatibility)
	{ m_storing = false; };

  UINT Read( void* lpBuf, UINT nCount )
  {
	  read( static_cast<char*>(lpBuf), nCount );
	  return gcount();
  }

  void Write( const void* lpBuf, UINT nCount )
  {
	  write( static_cast<const char*>(lpBuf), nCount );
  }

  CArchive& operator>>(char& c)
  {
	char t = 0;
    std::fstream::get( c ); std::fstream::get (t);
    return ( *this );
  }

  CArchive& operator>>(unsigned char& c)
  {
	char t = 0;
	char a = 0;
    //std::fstream::get( c ); //std::fstream::get (t);
	std::fstream::get(a);
	c=(unsigned char)a;
	std::fstream::get (t);
    return ( *this );
  }

  CArchive& operator>>(signed char& c)
  {
	char t = 0;
	char a = 0;
    //std::fstream::get( c ); //std::fstream::get (t);
	std::fstream::get(a);
	c=(unsigned char)a;
	std::fstream::get (t);
    return ( *this );
  }


  CArchive& operator>>(int& n)
  {
	std::fstream::operator>> ( n );
	char t = 0;
	std::fstream::get (t);
	if (t!=' ') std::fstream::putback(t);
    return ( *this );
  }

  CArchive& operator>>(unsigned int& n)
  {
    std::fstream::operator>> ( n );
	char t = 0;
	std::fstream::get (t);
	if (t!=' ') std::fstream::putback(t);
    return ( *this );
  }

  CArchive& operator>>(long& n)
  {
    std::fstream::operator>> ( n );
	char t = 0;
	std::fstream::get (t);
	if (t!=' ') std::fstream::putback(t);
    return ( *this );
  }

  CArchive& operator>>(unsigned long& n)
  {
    std::fstream::operator>> ( n );
	char t = 0;
	std::fstream::get (t);
	if (t!=' ') std::fstream::putback(t);
    return ( *this );
  }

  CArchive& operator>>(short& n)
  {
    std::fstream::operator>> ( n );

	char t = 0;
	std::fstream::get (t);
	if (t!=' ') std::fstream::putback(t);

    return ( *this );
  }

  CArchive& operator>>(unsigned short& n)
  {

    std::fstream::operator>> ( n );

	char t = 0;
	std::fstream::get (t);
	if (t!=' ') std::fstream::putback(t);

    return ( *this );
  }

#ifndef WIN32
  CArchive& operator>>(bool& b)
  {
    std::fstream::operator>> ( b );
	char t = 0;
	std::fstream::get (t);
	if (t!=' ') std::fstream::putback(t);
	return ( *this );
  }
#endif

  CArchive& operator>>(double& n)
  {
    std::fstream::operator>> ( n );
	char t = 0;
	std::fstream::get (t);
	if (t!=' ') std::fstream::putback(t);
    return ( *this );
  }

  CArchive& operator>>(float& n)
  {
    std::fstream::operator>> ( n );
	char t = 0;
	std::fstream::get (t);
	if (t!=' ') std::fstream::putback(t);
	return ( *this );
  }

  CArchive& operator>>(long double& n)
  {
    std::fstream::operator>> ( n );
	char t = 0;
	std::fstream::get (t);
	if (t!=' ') std::fstream::putback(t);
    return ( *this );
  }


//////////////

  CArchive& operator<<(char c)
  {
    std::fstream::put ( c ); std::fstream::put (' ');
    return ( *this );
  }

  CArchive& operator<<(unsigned char c)
  {
    std::fstream::put ( c ); std::fstream::put (' ');
    return ( *this );
  }

  CArchive& operator<<(signed char c)
  {
    std::fstream::operator<< ( c ); std::fstream::put (' ');
    return ( *this );
  }

  CArchive& operator<<(int n)
  {
	std::fstream::precision(15);
    std::fstream::operator<< ( n ); std::fstream::put (' ');
    return ( *this );
  }

  CArchive& operator<<(unsigned int n)
  {
	std::fstream::precision(15);
    std::fstream::operator<< ( n ); std::fstream::put (' ');
    return ( *this );
  }

  CArchive& operator<<(long n)
  {
	std::fstream::precision(15);
    std::fstream::operator<< ( n ); std::fstream::put (' ');
    return ( *this );
  }

  CArchive& operator<<(unsigned long n)
  {
	std::fstream::precision(15);
    std::fstream::operator<< ( n ); std::fstream::put (' ');
    return ( *this );
  }

  CArchive& operator<<(short n)
  {
    std::fstream::operator<< ( n ); std::fstream::put (' ');
    return ( *this );
  }

  CArchive& operator<<(unsigned short n)
  {

    std::fstream::operator<< ( n ); 

    std::fstream::put (' ');
    return ( *this );
  }

  CArchive& operator<<(bool b)
  {
    std::fstream::operator<< ( b ); std::fstream::put (' ');
    return ( *this );
  }

  CArchive& operator<<(double n)
  {
	std::fstream::precision(15);
    std::fstream::operator<< ( n ); std::fstream::put (' ');
    return ( *this );
  }

  CArchive& operator<<(float n)
  {
    std::fstream::precision(15);

    std::fstream::operator<< ( n ); 

    std::fstream::put (' ');
    return ( *this );
  }

  CArchive& operator<<(long double n)
  {
    std::fstream::precision(20);
    std::fstream::operator<< ( n ); std::fstream::put (' ');
    return ( *this );
  }

  char * ReadString ( char * lpsz, unsigned int nMax )
  {
    getline  ( lpsz, nMax );
    return lpsz;
  }

  void WriteString ( const char * lpsz )
  {
    write( lpsz, strlen(lpsz));
    //std::ostream::put (' ');
  }

  void Close()
  {
	  close();
  }


 private:
  bool m_storing;
};


class CStdioFile : public CArchive
{
};

#ifdef WIN32
class __declspec(dllimport) CObject
#else
class CObject
#endif
{
public:
	virtual void Serialize ( CArchive & /*ar*/ ) { };
};

#endif // __cplusplus

#else

#define  DRIVER_API extern

#endif // _AFXDLL

#endif // MSVSDEFS_H
