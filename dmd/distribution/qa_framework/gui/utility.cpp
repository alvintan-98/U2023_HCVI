//////////////////////////////////////////////////////////////////////////////
// File:		utility.cpp
// Class:		
// Purpose:	 	Utility functions not associated with a particular class
// Maintainer:  John Jerger
// Created:	 	2003-08-13
// Copyright:   (c) Credence System Corpoation
// Licence:	 	wxWindows licence
//////////////////////////////////////////////////////////////////////////////


//----------------------------------------------------------------------------
// information
//----------------------------------------------------------------------------

// This file was created with vi tabstop=4 and shiftwidth=4
// Use these settings for best view

//----------------------------------------------------------------------------
// headers
//----------------------------------------------------------------------------
#include <string>
using namespace std;
#include <wx/wx.h>
#include <wx/app.h>
#include "utility.h"

//----------------------------------------------------------------------------
// declarations
//----------------------------------------------------------------------------

//----------------------------------------------------------------------------
// implementation
//----------------------------------------------------------------------------

// stringTowstring: used to convert between a std:string and std:wstring
void stringTowstring(const string& s, wstring& ws)
{
	const char *sp = s.c_str();
	ws.clear();
	for(unsigned int i=0; i<s.length(); i++)
		ws += (wchar_t)*sp++;
}

// wstringTostring: used to convert between a std:wstring and std:string
void wstringTostring(const wstring& ws, string& s)
{
	const wchar_t *wsp = ws.c_str();
	s.clear();
	for(unsigned int i=0; i<ws.length(); i++)
	 	s += (char)*wsp++;
}

// stringTowxString: used to convert between a std:string and wxString
void stringTowxString(const string& s, wxString& ws)
{
	const char *sp = s.c_str();
	ws.clear();
	for(unsigned int i=0; i<s.length(); i++)
		ws += (wxChar)*sp++;
}
// wxStringTostring: used to convert between a wxString and std:string
void wxStringTostring(const wxString& ws, string& s)
{
	const wxChar *wsp = ws.c_str();
	s.clear();
	for(unsigned int i=0; i<ws.Length(); i++)
	 	s += (char)*wsp++;
}

bool GetSysdefFilename(wxFileName& sysdef, wxString& errmsg)
{
	bool success = true;

	wxString qaf;
	if (!wxGetEnv(wxT("DMD_QA_FRAMEWORK"), &qaf))
	{
		errmsg = wxT("Your environment variable \"DMD_QA_FRAMEWORK\" is not set.\n");
		success = false;
	}
	else
	{
		wxString base = qaf + wxFileName::GetPathSeparator() + "sys" +
		  wxFileName::GetPathSeparator() + "sysdef.";
		sysdef.Assign(base + wxT("bin"));
		if (!sysdef.FileExists())
		{
			sysdef.Assign(base + wxT("txt"));
			if (!sysdef.FileExists())
			{
				errmsg = wxT("Can't locate sysdef.bin or sysdef.txt\n");
				success = false;
			}
		}
	}

	return success;
}

void PathToArray(wxString path, wxArrayString& arr)
{
	wxFileName fileName(path);
	arr = fileName.GetDirs();
	if (fileName.GetFullName().IsEmpty() == false) {
		arr.Add(fileName.GetFullName());
	}
}

//----------------------------------------------------------------------------
//				   PUT IT IN FRONT OF THE METHOD INVOCATION INSTEAD
//----------------------------------------------------------------------------

static int tohex(int val)
{
	if (val > 9)
		return val - 10 + 'A';
	return val + '0';
}

static void _DumpHexData(unsigned char *dptr,int dlen)
{
	char	hexbuf[100],textbuf[100],*hptr,*tptr;
	int		bytes,ch,address;

	address = 0;
	while (dlen > 0)
	{
		/* initialize the buffers */
		sprintf(hexbuf,"%8.8X  ",address);
		hptr = hexbuf + strlen(hexbuf);
		tptr = textbuf;

		/* fill in the hex and ASCII data */
		for (bytes = 0; (dlen > 0) && (bytes++ < 16); address++,dlen--)
		{
			ch = *dptr++;
			*hptr++ = tohex((ch >> 4) & 0x0F);
			*hptr++ = tohex(ch & 0x0F);
			*hptr++ = ' ';
			switch (bytes)
			{
			case 4:
			case 8:
			case 12:
				*hptr++ = ' ';
			}
			*tptr++ = ((isascii(ch) && isprint(ch)) ? ch : '.');
		}

		/* output this line of data */
		if (bytes > 0)
		{
			*hptr = *tptr = '\0';
			printf("%-61s %s\n",hexbuf,textbuf);
		}
	}
}

void DumpHexData(unsigned char *dptr,int dlen)
{
	_DumpHexData(dptr,dlen);
}

void DumpHexData(char *dptr,int dlen)
{
	_DumpHexData((unsigned char *) dptr,dlen);
}

void DumpHexData(void *dptr,int dlen)
{
	_DumpHexData((unsigned char *) dptr,dlen);
}

void SplitMultiLineTextIntoArray(wxArrayString& array, wxString text)
{
	wxString lineBuf = wxT("");
	for (unsigned int indx = 0; ; indx++)
	{
		char ch = text.GetChar(indx);
		if ((ch == '\n') || (ch == '\0'))
		{
			lineBuf.Trim(TRUE);
			lineBuf.Trim(FALSE);
			if (lineBuf.Length() > 0)
				array.Add(lineBuf);
			lineBuf.Empty();
		}
		else
		{
			lineBuf += ch;
		}
		if (ch == '\0')
			break;
	}
}
