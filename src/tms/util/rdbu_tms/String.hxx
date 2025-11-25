#ifndef STRING_HXX
#define STRING_HXX

//**************************************************************************
//
//             Copyright (C) LTX Corp. 1998.  All Rights Reserved 
//
//**************************************************************************
//
//  Author:      Eric von Bayer
//  Description: String class with manipulations.
//  History:     
//    11/25/98 EvB Created
//
//**************************************************************************

#include <stdio.h>
#include <string.h>
#include "ArrayElem.hxx"

#if 0
#define NULLWRAP(x) ( x ? x : "(null)" )
#define DEBUG1(x) printf(x)
#define DEBUG2(x,y1) printf(x,NULLWRAP(y1))
#define DEBUG3(x,y1,y2) printf(x,NULLWRAP(y1),NULLWRAP(y2))
#define DEBUG4(x,y1,y2,y3) printf(x,NULLWRAP(y1),NULLWRAP(y2),NULLWRAP(y3))
#else
#define DEBUG1(x)
#define DEBUG2(x,y1)
#define DEBUG3(x,y1,y2)
#define DEBUG4(x,y1,y2,y3)
#endif


class StringArray;

enum TrimFlag { TrimHead = 1, TrimTail = 2, TrimBoth = 3, DontTrimTabs = 4,
	DontTrimSpaces = 8, DontTrimNewlines = 16 };

class String : public ArrayElem {
	friend class StringArray;
private:
    char *str;
	int len;

    void copy(const char*);
    void copy(const char*, int);
    void append(const char*);
    void append(const char*, int);
	int strcmp(const char*) const;
    void clean(void);
    int IsNullString() const;
public:

    String(void);
    String(const char*);
    String(int);
    String(const String&);
    ~String(void);
    
    String& allocate(int);
    String& resize(int);
	String& clear(void);
	String upper_case(void) const;
	int length(void) const;
	StringArray split(const char) const;
	StringArray split(const String&) const;
	StringArray explode(const char) const;
	StringArray explode(const String&) const;
    String trim(TrimFlag = TrimBoth) const;
    StringArray regexp(const char*) const;
    
    String& operator =(char*);
    String& operator =(const String&);
    String& operator +=(const char*);
    String& operator +=(const String&);
    
    String operator +(const String&) const;
    String operator +(const char*) const;
    friend String operator +(const char *str1, const String &str2);
    String operator ()(int, int) const;
    
    int operator ==(const String&) const;
    int operator <=(const String&) const;
    int operator >=(const String&) const;
    int operator <(const String&) const;
    int operator >(const String&) const;
    int operator ==(const char*) const;
    int operator <=(const char*) const;
    int operator >=(const char*) const;
    int operator <(const char*) const;
    int operator >(const char*) const;

    operator const char*(void) const;
    operator char*(void) const;
};


extern String NullString;

inline
int String::strcmp(const char *str2) const {
	return ::strcmp(str ? str : "", str2 ? str2 : "");
}

inline
int String::operator ==(const String& cmp_str) const {
	DEBUG1("String::operator== (String&)");
	return strcmp(cmp_str.str) == 0;
}

inline
int String::operator <(const String& cmp_str) const {
	DEBUG1("String::operator< (String&)");
	return strcmp(cmp_str.str) < 0;
}

inline
int String::operator >(const String& cmp_str) const {
	DEBUG1("String::operator> (String&)");
	return strcmp(cmp_str.str) > 0;
}

inline
int String::operator >=(const String& cmp_str) const {
	DEBUG1("String::operator> (String&)");
	return strcmp(cmp_str.str) >= 0;
}

inline
int String::operator <=(const String& cmp_str) const {
	DEBUG1("String::operator> (String&)");
	return strcmp(cmp_str.str) <= 0;
}

inline
int String::operator ==(const char *cmp_str) const {
	DEBUG1("String::operator== (char*)");
	return strcmp(cmp_str) == 0;
}

inline
int String::operator <(const char *cmp_str) const {
	DEBUG1("String::operator< (char*)");
	return strcmp(cmp_str) < 0;
}

#endif /* STRING_HXX */
