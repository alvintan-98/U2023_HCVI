//////////////////////////////////////////////////////////////////////////////
// File:		utility.h
// Class:		
// Purpose:	 	Utility functions not associated with a particular class
// Maintainer:  John Jerger
// Created:	 	2003-08-13
// Copyright:   (c) Credence System Corpoation
// Licence:	 	wxWindows licence
//////////////////////////////////////////////////////////////////////////////
#ifndef UTILITY_H
#define UTILITY_H


//----------------------------------------------------------------------------
// information
//----------------------------------------------------------------------------

// This file was created with vi tabstop=4 and shiftwidth=4
// Use these settings for best view

//----------------------------------------------------------------------------
// headers
//----------------------------------------------------------------------------
#include <string>
#include <wx/wx.h>
#include <wx/filename.h>

//----------------------------------------------------------------------------
// declarations
//----------------------------------------------------------------------------

// stringTowstring: used to convert between a std:string and std:wstring
void stringTowstring(const std::string& s, std::wstring& ws);

// wstringTostring: used to convert between a std:wstring and std:string
void wstringTostring(const std::wstring& ws, std::string& s);

// stringTowstring: used to convert between a std:string and wxString
void stringTowxString(const std::string& s, wxString& ws);

// wxStringTostring: used to convert between a wxString and std:string
void wxStringTostring(const wxString& ws, std::string& s);

// GetSysdefFilename: determines the full path to the Sysdef file, e.g. $DMD/sysdef.bin
bool GetSysdefFilename(wxFileName& sysdef, wxString& errmsg);

// Convert a file path into a array of strings
void PathToArray(wxString path, wxArrayString& arr);

// DumpHexData: dumps out 'dlen' bytes of 'dptr' in both HEX and ASCII formats.
void DumpHexData(unsigned char *dptr,int dlen);
void DumpHexData(char *dptr,int dlen);
void DumpHexData(void *dptr,int dlen);

// Multiline text control split into array of strings
void SplitMultiLineTextIntoArray(wxArrayString& array, wxString text);
#endif
