#ifndef STRINGARRAY_HXX
#define STRINGARRAY_HXX

//**************************************************************************
//
//             Copyright (C) LTX Corp. 1998.  All Rights Reserved 
//
//**************************************************************************
//
//  Author:      Eric von Bayer
//  Description: Added functionality for String Arrays
//  History:     
//    11/25/98 EvB Created
//
//**************************************************************************

#include "Array.hxx"
#include "String.hxx"
#include "tms/util/rdbu_tms/StringArray.hxx"

//class String;

class StringArray : public Array<String> {
	friend class String;
protected:
	void append_substr(const char*, int);
public:
	String join(const char*) const;
	String join(const String&) const;
	int member(const char*) const;

	StringArray operator ()(int s, int e) const {
                Array<String> temp = Array<String>::operator ()(s,e);
                StringArray *sarr = (StringArray*) & temp;
		StringArray &ref = *sarr;
		return ref;
	}
};

#endif /* STRINGARRAY_HXX */
