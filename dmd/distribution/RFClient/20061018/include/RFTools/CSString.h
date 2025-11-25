
/*=======================================================*
 |                                                       |
 |  Copyright (C) 2000, Modulation Instruments, Inc.     |
 |  7606 N Union Blvd                                    |
 |  Colorado Springs, CO 80920                           |
 |                                                       |
 |  All rights reserved.                                 |
 |  The source code contained in this file is a          |
 |  proprietary trade secret of Modulation Instruments   |
 |  No part of this program may be copied,               |
 |  transmitted, or duplicated by any means without      |
 |  prior written approval of Modulation Instruments     |
 |                                                       |
 *=======================================================*/

#ifndef CSString_H
#define CSString_H

#include "RFToolsLibrary.h"     // Place before all other Credence header files!

#include "CSTypes.h"
#ifdef __cplusplus

#ifdef MSVC
#pragma warning( disable : 4514)
#endif




extern RFTOOLS_LINKSPEC CSChar scratch512[];
extern RFTOOLS_LINKSPEC CSChar scratch1024[];




#define DEF_CSSTRING_ALLOCATION_LEN 32

class RFTOOLS_LINKSPEC CSString
{

public:

/*============================================================*
    Default constructor.  Constructs an empty string of a
    size specified (defaults to 32 characters if not specified).
 *============================================================*/
    CSString
    (
        int size = DEF_CSSTRING_ALLOCATION_LEN
    );

/*============================================================*
    Constructs a string large enough to hold the character "c"
    repeated "repeatCount" number of times.
 *============================================================*/
    CSString
    (
        CSChar              c,      // [in] Character to repeat
        CSUInt32            count   // [in] Number of times to repeat
    );

/*============================================================*
    Copy constructor from another CSString
 *============================================================*/
    CSString
    (
        const CSString&     string  // [in] String to copy
    );

/*============================================================*
    Copy constructor from a null terminated 'C' string
 *============================================================*/
    CSString
    (
        const CSChar*       string  // [in] String to copy
    );

/*============================================================*
    Substring copy constructor from a null terminated 'C' string.
    Copies "count" characters from "string" to this CSString.
 *============================================================*/
    CSString
    (
        const CSChar*       string, // [in] String to copy
        CSUInt32            count   // [in] Number of chars to copy
    );

/*============================================================*
    destructor
 *============================================================*/
    virtual ~CSString();

    void SetEmpty()
    {
        if (m_pString != 0)
        {
            m_pString[0] = 0;
            m_stringLength = 0;
        }
    }

/*============================================================*
    various gets
 *============================================================*/
    const CSChar* GetString() const {return m_pString;}
    const CSChar* c_str() const {return m_pString;}
    CSUInt32 Length() const {return m_stringLength;}
    CSUInt32 GetLength() const {return m_stringLength;}
    CSBoolean IsEmpty() const {return m_stringLength==0;}

/*============================================================*
    Resizes string to specified allocation size.  If this size
	is less than current value of string, then nothing is done.
	Any current contents are preserved.

	NOTE: This method is useful if you know you have a large 
	number of concatenations to do.
 *============================================================*/
    void Resize
    (
        CSUInt32		newSize
    );

/*============================================================*
    Replace oldStr with newStr
 *============================================================*/
    void Replace( const CSString& oldStr, const CSString& newStr, CSInt32 index=0 );

/*============================================================*
    Remove all single or double quotes from string
 *============================================================*/
    void RemoveQuotes();

/*============================================================*
    Remove leading spaces from head of string
 *============================================================*/
    void RemoveLeadingSpaces();

/*============================================================*
    Remove trailing spaces from tail of string
 *============================================================*/
    void RemoveTrailingSpaces();

/*============================================================*
    Replace all occurances of oldStr with newStr
 *============================================================*/
    void ReplaceAll( const CSString& oldStr, const CSString& newStr );

/*============================================================*
    caseless comparison
    returns: -1 lhs  < rhs
              0 lhs == rhs
              1 lhs > rhs
 *============================================================*/
    int CaselessCompare(const CSChar* rhs) const;

/*============================================================*
    Replace all occurances of blanks with underlines
 *============================================================*/
    void BlanksToUnderlines();

/*============================================================*
    If the current object holds an integer, this returns true
 *============================================================*/
    bool IsInt() const;

/*============================================================*
    Return the value as a CSUInt32
 *============================================================*/
    CSUInt32 ToCSUInt32
    (
        CSBoolean throwOnBadConversion = true
    ) const;

/*============================================================*
    Return the value as a CSInt32
 *============================================================*/
    CSInt32 ToCSInt32
    (
        CSBoolean throwOnBadConversion = true
    ) const;

/*============================================================*
    Return the value as a float32
 *============================================================*/
    CSFloat32 ToCSFloat32
    (
        CSBoolean throwOnBadConversion = true
    ) const;

/*============================================================*
    Return the value as a float64
 *============================================================*/
    CSFloat64 ToCSFloat64
    (
        CSBoolean throwOnBadConversion = true
    ) const;

/*============================================================*
    assignment operators
 *============================================================*/
    CSString& operator = (const CSChar* string);
    CSString& operator = (const CSString& string);

/*============================================================*
    concatenate various things to the string
 *============================================================*/
    CSString& operator << (const CSString& string);
    CSString& operator << (const CSChar* string);
    CSString& operator << (CSChar newChar);
    CSString& operator << (CSBoolean boolToAppend);
    CSString& operator << (CSUInt32 intToAppend);
    CSString& operator << (CSFloat32 floatToAppend);
    CSString& operator << (CSFloat64 doubleToAppend);
    CSString& operator += (const CSString& string){return operator <<(string);}
    CSString& operator += (const CSChar* string){return operator <<(string);}
    CSString& operator += (CSChar newChar){return operator <<(newChar);}

/*============================================================*
    add strings together
 *============================================================*/
    friend RFTOOLS_LINKSPEC CSString operator + (const CSString& string1, const CSString& string2);
    friend RFTOOLS_LINKSPEC CSString operator + (const CSString& string1, const CSChar* string2);
    friend RFTOOLS_LINKSPEC CSString operator + (const CSChar* string1, const CSString& string2);

/*======================================================================*
    Substring operations.  Returns the substring between start and end.
    Throws exceptions under certain conditions when start or end is out
    of range.
 *======================================================================*/
    CSString GetSubstring(CSInt32 start=0, CSInt32 end=-1) const;
    CSString Mid(CSInt32 start, CSInt32 end) const;
    CSString Left(CSInt32 length) const;
    CSString Right(CSInt32 start) const;

/*======================================================================*
    Not operator (returns true if empty)
 *======================================================================*/
    CSBoolean operator!() const { return (GetLength() == 0); }

/*======================================================================*
    Find operations.  Find searches forward from begininning of string by
    default, but you can specify the starting position via the "pos"
    argument.  Returns the position of found argument or -1 if not found.
    Throws exception if pos is out of range.
 *======================================================================*/
    CSBoolean Contains (const CSChar c) const;
    CSBoolean Contains(const CSChar* string) const;
    CSBoolean CaselessContains(const CSChar* string) const;
    CSInt32 Find(CSChar c, CSUInt32 pos=0) const;
    CSInt32 Find(const CSChar* string, CSUInt32 pos=0) const;
    CSInt32 Find(const CSString& string, CSUInt32 pos=0) const;

/*======================================================================*
    Converts string to all uppercase or lower case
 *======================================================================*/
    void ToUpper();
    void ToLower();


// repeat a string
    CSString operator * (int repeatCount) const;

// remove a substring
    CSString operator - (const CSString& string) const;

// get the number of occurances of string
    int operator / (const CSString& string) const;

// various comparison operators
    CSBoolean operator < (const CSChar* string) const;
    CSBoolean operator < (const CSString& string) const
        {return operator<(string.GetString());}

    CSBoolean operator > (const CSChar* string) const;
    CSBoolean operator > (const CSString& string) const
        {return operator>(string.GetString());}

    CSBoolean operator == (const CSChar* string) const;
    CSBoolean operator == (const CSString& string) const
        {return operator==(string.GetString());}

    CSBoolean operator != (const CSChar* string) const
        {return !(operator == (string));}
    CSBoolean operator != (const CSString& string) const
        {return !(operator == (string.GetString()));}

    CSBoolean operator >= (const CSChar* string) const
        {return !(operator <(string));}
    CSBoolean operator >= (const CSString& string) const
        {return !(operator<(string.GetString()));}

    CSBoolean operator <= (const CSChar* string) const
        {return !(operator>(string));}
    CSBoolean operator <= (const CSString& string) const
        {return !(operator>(string.GetString()));}

    CSChar operator[](int arrayIndex) const {return m_pString[arrayIndex];}

/*============================================================*
    Static function to convert a frequency (double) into a
    string format with the proper number of decimal places
    and the proper "Hz", "KHz", "MHz", "GHz" on the end.
    This allocates a 32 character string on the heap and returns
    a pointer to it.  The caller must ensure that this memory
    is properly deleted.
 *============================================================*/
    static CSChar* FrequencyToString
    (
        CSFloat64 frequency // [in]
    );

/*============================================================*
    Static function to convert a real number (double) into a
    string format with the proper number of decimal places
    and the proper "E3", "E6", "E9" on the end.
    This allocates a 32 character string on the heap and returns
    a pointer to it.  The caller must ensure that this memory
    is properly deleted.
 *============================================================*/
    static CSChar* RealToExponent
    (
        CSFloat64 realNumber // [in]
    );

private:

    void ConstructorGuts();
    void Reallocate(int newSize);

//    CSInt4*     m_referenceCount;  // TODO use reference counting on the string
    CSChar*     m_pString;
    CSChar      m_stackString[DEF_CSSTRING_ALLOCATION_LEN];
    CSUInt32    m_stringLength;
    CSUInt32    m_allocationLength;
};

#endif // #ifdef __cplusplus

#endif // #ifndef CSString_H

