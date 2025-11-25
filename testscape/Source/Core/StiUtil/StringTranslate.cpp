/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

//------------------------------------------------------------------------------
// String translate is used to associate an enum with an analogous set of strings
// from the string table.
//
// Initialize a StiStringTranslate instance with the string table ID of the first
// of a contiguous set of strings.  If necessary, add the DLL instance for the 
// string table.
//
// EnumToString adds the enum value to the first string ID, and returns the string
// table entry.
// StringToEnum searches the string table entries until the string is found, the
// ENDOFTABLE string is found, or the MaxEntries has been exceeded.  0 = not found.
// StringToEnum with a max count parameter does not check for the ENDOFTABLE string,
// and is therefore faster.
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "StringTranslate.h"

StiStringTranslate::StiStringTranslate (int firstStringTableEntry, HINSTANCE dllHInst)
{
//------------------------------------------------------------------------------
// Constructor requires string table ID.
//------------------------------------------------------------------------------
    m_firstStringTableEntry = firstStringTableEntry;
    m_HInst = dllHInst;
    m_maxEntries = 256;
}

int StiStringTranslate::StringToEnum (const CString& string, int maxEntries)
{
//------------------------------------------------------------------------------
// Search the string table for the desired string.  Does not exceed the last enum
// defined by maxEntries.  
//------------------------------------------------------------------------------
    for (int i = 0 ; i <= maxEntries ; i++)
        if (string.CompareNoCase  (LoadCString (m_firstStringTableEntry + i)) == 0)
            return i;
    return -1;
}

int StiStringTranslate::StringToEnum (const CString& string)
{
//------------------------------------------------------------------------------
// Search the string table for the desired string.  Does not exceed the predefined
// limit.  Search stops when a string equal to fadman's IDS_STRINGLISTTERMINATOR.
// Use this when you want to insert strings without making any other code changes.
//------------------------------------------------------------------------------
    CString terminator = "X0X";
    for (int i = 0 ; i < m_maxEntries && LoadCString (m_firstStringTableEntry + i) != terminator ; i++)
        if (string.CompareNoCase  (LoadCString (m_firstStringTableEntry + i)) == 0)
            return i;
    return -1;
}

CString StiStringTranslate::EnumToString (int type)
{
//------------------------------------------------------------------------------
// Assumes the type parameter does not exceed the number of strings defined in the
// string table.
//------------------------------------------------------------------------------
    return LoadCString (m_firstStringTableEntry + type);
}

#define MAX_STRINGTABLE_LENGTH ( 4098 * sizeof( TCHAR ) )
CString StiStringTranslate::LoadCString (UINT resourceId)
{
    CString userString;
    if (m_HInst != NULL)
    {
        char string [MAX_STRINGTABLE_LENGTH];
        if (::LoadString (m_HInst, resourceId, string, MAX_STRINGTABLE_LENGTH))
            userString = string;
    }
    else
        userString.LoadString (resourceId);
    return userString;
}

