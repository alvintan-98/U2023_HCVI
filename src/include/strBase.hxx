// simple string class
// 5/96 W. Brune

#ifndef _strBase_hxx_
#define _strBase_hxx_

#include <string.h>

class strBase {

    char *ptr;
    int  len;

public:
    strBase();

    strBase( const char *str); 

    strBase( strBase& );

    virtual ~strBase();

    char *value() { return ptr; }

    int  length() { return len; }

    void operator = ( strBase& );

    void operator = ( const char * );

    int operator == ( strBase& obj) { return( ptr ? strcmp(obj.value(), ptr) : -1 ); }

    strBase& operator + ( char* s );

    void prepend( const char* );

    void truncate( int n ) { if ( n < len ) *(ptr + n) = 0; len = n; };

};

class strBaseList {

  strBase **list;
  int	   count;

public:

  strBaseList() : list(0), count(0) {};

  ~strBaseList() { delete [] list; count = 0; }

  strBaseList(int n) : count(n) { list = new strBase* [ count ]; for( int i = 0; i < count; i++ ) list[i] = new strBase(); };

  strBase* operator [] (int n) { return (n < count ? list[n] : NULL); }

  int entries() { return count; }

};

#endif
