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
#ifndef _STRINGTRANSLATE_H_
#define _STRINGTRANSLATE_H_

class StiStringTranslate
{
public:
    void SetMaxEntries (int in) {m_maxEntries = in;}
    int  GetMaxEntries (void) const {return m_maxEntries;}
    StiStringTranslate (int firstStringTableEntry, HINSTANCE = NULL);
    int StringToEnum (const CString&, int);     // Faster.
    int StringToEnum (const CString&);
    CString EnumToString (int);
private:
    CString LoadCString (UINT);                 // Load CString with DLL handle.
    int m_maxEntries;
    int m_firstStringTableEntry;
    HINSTANCE m_HInst;                          // For string table.
};

#endif
                       