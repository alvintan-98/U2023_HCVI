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

#include <stdlib.h>
#include <memory.h>
#include <ctype.h>
#include <regex.h>
#include "tms/util/rdbu_tms/StringArray.hxx"

String NullString;

String::String(void) : str(NULL), len(0) {
	DEBUG1("String::String()\n");
}

String::String(int size) : str(NULL), len(0) {
	DEBUG1("String::String(int)\n");
	allocate(size);
}

inline
int String::IsNullString() const {
	DEBUG1("String::IsNullString()\n");
	return this == &NullString;
}

void String::append(const char* new_str) {
	append( new_str, new_str ? strlen(new_str) : 0 );
}

void String::append(const char* new_str, int new_len) {
	int   tmp_len = 0;
	char *tmp_str = NULL;

	if( IsNullString() ) return;
	if( new_str == NULL && str == NULL) {
		tmp_str = NULL;
		tmp_len = 0;
	} else if( new_str == NULL ) {
		tmp_str = str;
		tmp_len = len;
	} else if( str == NULL ) {
		tmp_str = new char[ new_len + 1 ];
		memcpy(tmp_str, new_str, new_len + 1 );
		tmp_len = new_len;
	} else {
		tmp_str = new char[ len + new_len + 1 ];
		memcpy(tmp_str, str, len);
		memcpy(tmp_str + len, new_str, new_len);
		*(tmp_str + len + new_len) = '\0';
		tmp_len = new_len + len;
	}

	if( new_str ) clean();
	
	str = tmp_str;
	len = tmp_len;
}


void String::copy(const char *new_str) {
	copy( new_str, new_str ? strlen(new_str) : 0 );
}

void String::copy(const char *new_str, int str_len) {
	if( IsNullString() ) return;
	if( new_str == NULL ) {
           clean();
		str = NULL;
		len = 0;
	} else {
           clean();
		str = new char[ str_len + 1 ];
		len = str_len;
		memcpy(str, new_str, str_len);
		*(str + str_len) = '\0';
	}
}

void String::clean(void) {
	DEBUG1("String::clean() ");
	if( IsNullString() ) return;
	if( str ) delete[] str;
	str = NULL;
	len = 0;
}

int String::length(void) const {
	return len;
}

StringArray String::split(const char break_chr) const {
	StringArray new_arr;
	char *rv, *end = length() + str;
	
	if( str ) {
		rv = strchr(str, break_chr);
		if( rv ) {
			new_arr.append_substr(str, rv - str);
			new_arr.append_substr(rv + 1, end - rv - 1 );
		} else {
			new_arr += str;
		}
	} else {
		new_arr += String();
	}
	return new_arr;
}

StringArray String::explode(const char break_chr) const {
	StringArray new_arr;
	char *rv, *last = str, *end = length() + str;
	
	if( str && break_chr ) {
		do {
			rv = strchr(last, break_chr);
			if( rv ) {
				new_arr.append_substr(last, rv - last);
			} else {
				new_arr.append_substr(last, end - last);
			}
			last = rv + 1;
		} while( rv );
	} else {
		new_arr += String();
	}
	return new_arr;
}

String::String(const char *new_str)
   : str( NULL ),
     len( 0 )
{
	DEBUG1("String::String(char*)");
	copy(new_str);
}

String::String(const String &str_copy)
   : str( NULL ),
     len( 0 )
{
	DEBUG1("String::String(String&)");
	copy(str_copy.str, str_copy.len);
}

String& String::clear(void) {
	clean();
	return *this;
}

String& String::allocate(int size) {
	DEBUG1("String::allocate()\n");
	clean();

	if( size >= 0 ) {
           clean();
		str = new char[ size + 1 ];
		memset( str, 0, size + 1 );
		len = size;
	} else {
		str = NULL;
		len = 0;
	}

	return *this;
}

String String::operator ()(int off1, int off2) const {
	DEBUG1("String::operator ()(int, int)\n");
	int str_len = length(), tmp_len;

	if( off1 < 0 )       off1 += str_len;
	if( off1 < 0 )       off1 = 0;
	if( off1 > str_len ) off1 = str_len - 1;

	if( off2 < 0 )       off2 += str_len;
	if( off2 < 0 )       off2 = 0;
	if( off2 > str_len ) off2 = str_len - 1;

	if( off1 > off2 )
		return String();

	tmp_len = off2 - off1 + 1;

	String tmp(tmp_len);
	strncpy( tmp.str, str + off1, tmp_len );
	*(tmp.str + tmp_len) = '\0';
	tmp.len = tmp_len;

	return tmp;
}

String::~String(void) {
	DEBUG1("String::~String() ");
	clean();
}

String& String::operator =(char *new_str) {
	DEBUG1("String::operator =(char*)");
	if( IsNullString() ) return *this;
	copy(new_str);
	return *this;
}

String& String::operator =(const String &str_copy) {
	DEBUG1("String::operator =(String&)");
	if( IsNullString() ) return *this;
	copy(str_copy.str, str_copy.len);
	return *this;
}

String& String::operator +=(const String &new_str) {
	DEBUG1("String::operator +=(String&)");
	append(new_str.str, new_str.len);
	DEBUG2(" :: Set to \"%s\"\n", str);
	return *this;
}

String& String::operator +=(const char* new_str) {
	DEBUG1("String::operator +=(char*)");
	append(new_str);
	DEBUG2(" :: Set to \"%s\"\n", str);
	return *this;
}

String operator +(const char *str1, const String &str2) {
	DEBUG1("operator +(char*, String&)");
	String tmp_str( (char*) str1);
	tmp_str += str2;
	return tmp_str; 
}

String String::operator +(const char* new_str) const {
	DEBUG1("String::operator +(char*)");
	String tmp_str(str);
	tmp_str += new_str;
	return tmp_str; 
}

String String::operator +(const String& new_str) const {
	DEBUG1("String::operator +(String&)");
	return *this + new_str.str;
}

String::operator const char*(void) const {
	DEBUG1("String::operator const char*()\n");
	return str ? (const char *) str : "";
}

String::operator char*(void) const {
	DEBUG1("String::operator char*()\n");
	return (char*)( str ? str : "" );
}

String String::upper_case(void) const {
	DEBUG1("String::upper_case(void)\n");
	String tmp( *this );
	unsigned char *off = (unsigned char*) tmp.str, *end = off + length();

	if( !length() )
		return tmp;

	while( off <= end ) {
		*off = toupper( *off );
		off++;
	}

	return tmp;
}

String String::trim(TrimFlag flag) const {
	DEBUG1("String::trim()\n");
	int  tlen = length();
	char *ap = str;
	char *bp = str + len - 1;

	if( str ) {
		if( flag & TrimHead ) {
			while( tlen && ap && ( ( !( DontTrimSpaces   & flag ) && *ap == ' '  ) ||
                                               ( !( DontTrimTabs     & flag ) && *ap == '\t' ) ||
                                               ( !( DontTrimNewlines & flag ) && *ap == '\n' ) ))
                           ap++, tlen--;
		}
		if( flag & TrimTail ) {
			while( tlen && bp && ( ( !( DontTrimSpaces   & flag ) && *bp == ' '  ) ||
                                               ( !( DontTrimTabs     & flag ) && *bp == '\t' ) ||
                                               ( !( DontTrimNewlines & flag ) && *bp == '\n' ) ))
                           bp--, tlen--;
		}
	}

	if( tlen ) {
		String new_str(tlen);
		strncpy( new_str.str, ap, tlen );
		*(ap+tlen) = '\0';
		return new_str;
	} else {
		return String();
	}
}

StringArray String::regexp(const char *exp) const {
	StringArray arr;
	regex_t reg_buf;
	regmatch_t match[100];
	char err_buf[1024];
	int iter, err;

	memset( (void*) &reg_buf, 0, sizeof(reg_buf) );

	if( str ) {
		if( (err = regcomp( &reg_buf, exp, REG_EXTENDED ) ) != 0 ) {
			regerror( err, &reg_buf, err_buf, (size_t) 1024 );
			printf("Error: %s\n", err_buf );
			return arr;
		}
	
		if( ( err = regexec( &reg_buf, str, (size_t) 100, match, 0 ) ) != 0 ) {
			if( err != REG_NOMATCH ) {
				regerror( err, &reg_buf, err_buf, (size_t) 1024 );
				printf("Error: %s\n", err_buf );
			}
			regfree( &reg_buf );
			return arr;
		}

		for(iter = 1; iter < 100; iter++) {
			// NOTE: Modified for linux port to use posix std offsets

			// Unused match
			if( match[iter].rm_so == -1 )
				break;

			// Get the matches
			arr.append_substr(str + match[iter].rm_so, match[iter].rm_eo - match[iter].rm_so);
		}
	
		regfree( &reg_buf );
	}

	return arr;
}

