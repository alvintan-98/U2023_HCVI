//**************************************************************************
//
//             Copyright (C) LTX Corp. 1998.  All Rights Reserved 
//
//**************************************************************************
//
//  Author:      Eric von Bayer
//  Description: Added functionality for String Arrays.
//  History:     
//    11/25/98 EvB Created
//
//**************************************************************************

#include "StringArray.hxx"

void StringArray::append_substr(const char *str, int len) {
	resize( length() + 1 );
	String *elem = &( array()[ length() - 1 ] );
	elem->copy(str, len);
}

int StringArray::member(const char *str) const {
	for(int iter = 0; iter < length(); iter++) {
		if( array()[iter] == str )
			return iter;
	}
	return -1;
}

String StringArray::join(const char *sep) const {
	String tmp;

	for(int iter = 0; iter < length(); iter++) {
		if( iter ) 
			tmp += sep;
		tmp += operator[](iter);
	}
	return tmp;
}

