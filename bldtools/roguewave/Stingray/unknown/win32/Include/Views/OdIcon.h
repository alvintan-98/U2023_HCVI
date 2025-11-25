/////////////////////////////////////////////////////////////////////////////
//@doc ODIcon
//@module OdIcon.h | Functions to load icons from resources and files.
//
// Objective Views<tm>
// <nl>Copyright (C) 1999, 2002 Rogue Wave Software Inc.               
//
// This source code is only intended as a supplement to the Objective 
// Views User's Guide and related electronic documentation provided with 
// the library. See these sources for detailed information regarding the 
// Objective Views product.
//
// Author: Jeff Boenig
// <nl>Created: 1/98
//
/////////////////////////////////////////////////////////////////////////////
#ifndef __ODICON_H__
#define __ODICON_H__

//
// OV Extension DLL
// Initialize declaration context
//

#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA    SEC_DATAEXT
#endif //_OVDLL

//
// The following structures are used to read icons from a file
// or as a module resource.
//

//@struct ICONIMAGE | Used to read icons from a file.
typedef struct
{
	UINT            Width;       //@field Icon width.
	UINT            Height;      //@field Icon height.
	UINT            Colors;      //@field Number of colors.
	LPBYTE			lpBits;      //@field Pointer to DIB bits.
	DWORD			dwNumBytes;  //@field Number of bytes.
	LPBITMAPINFO	lpbi;        //@field Pointer to bitmap header.
	LPBYTE			lpXOR;       //@field Pointer to XOR image bits.
	LPBYTE			lpAND;       //@field Pointer to AND image bits.
} ICONIMAGE, *LPICONIMAGE;
//@type LPICONIMAGE | Pointer to a <t ICONIMAGE> structure.

//@struct ICONRESOURCE | Used to read icons from a module resource.
typedef struct
{
	BOOL        bHasChanged;                     //@field Indicates if image has changed.
	TCHAR       szOriginalICOFileName[MAX_PATH]; //@field Original icon file name.
	TCHAR       szOriginalDLLFileName[MAX_PATH]; //@field Original DLL file name
	UINT        nNumImages;                      //@field Number of images.
	ICONIMAGE   IconImages[1];                   //@field Image entries.
} ICONRESOURCE, *LPICONRESOURCE;
//@type LPICONRESOURCE | Pointer to a <t ICONRESOURCE> structure.
//
// Status codes returned by functions in this module
//

//@enum Status codes returned by functions in this module
enum IconStatus
{
	ICON_NOERROR,          //@emem Function successful.
	ICON_MEMALLOC_ERROR,   //@emem Memory allocation error.
	ICON_RESOURCE_ERROR,   //@emem Resource-related error.
	ICON_FILE_OPEN_ERROR,  //@emem File open error.
	ICON_FILE_READ_ERROR,  //@emem File read error.
	ICON_BAD_ICOHEADER,    //@emem Error processing icon header.
	ICON_INTERNAL_ERROR    //@emem Other internal processing error.
};

//@func Load an icon resource from an .ico file.
//@rdesc Pointer to icon resource.
//@parm File name.
//@parm Return code.
LPICONRESOURCE ReadIconFromFile( LPCTSTR szFileName, IconStatus &statCode );

//@func Load an icon resource from as a module resource
//@rdesc Pointer to icon resource.
//@parm Application instance handle.
//@parm Resource ID.
//@parm Return code.
LPICONRESOURCE ReadIconFromModule( HINSTANCE hInstance, UINT nId, IconStatus &statCode );

//@func Create an icon from an icon resource
//@rdesc Icon handle.
//@parm Pointer to icon resource.
HICON MakeIconFromResource( LPICONIMAGE lpIcon );

//@func Create an SECDib object from an icon resource
//@syntax BOOL CreateDibFromIconRes( SECDib *pDib, LPICONRESOURCE lpIR, const int nImage );
//@syntax BOOL CreateDibFromIconRes( SECDib *pDib, LPICONRESOURCE lpIR, const int nImage, const COLORREF crFill );
//@rdesc Non-zero if successful; otherwise zero.
//@parm SECDib * | pDib | Pointer to structure into which new DIB will be copied.
//@parm LPICONRESOURCE | lpIR | Pointer to <t ICONRESOURCE> object containing icon resource information.
//@parm const int | nImage | Index of image to be used.
//@parm const COLORREF | crFill | Color to use for background of DIB.
BOOL CreateDibFromIconRes( sfl::SECDib *pDib, LPICONRESOURCE lpIR, const int nImage );
BOOL CreateDibFromIconRes( sfl::SECDib *pDib, LPICONRESOURCE lpIR, const int nImage, const COLORREF crFill );

//@func Create an SECDib object from an icon handle
//@syntax BOOL CreateDibFromIcon( SECDib *pDib, HICON hIcon );
//@syntax BOOL CreateDibFromIcon( SECDib *pDib, HICON hIcon, const COLORREF crFill );
//@rdesc Non-zero if successful; otherwise zero.
//@parm SECDib * | pDib | Pointer to structure into which new DIB will be copied.
//@parm HICON | hIcon | Icon handle.
//@parm const COLORREF | crFill | Color to use for background of DIB.
BOOL CreateDibFromIcon( sfl::SECDib *pDib, HICON hIcon );
BOOL CreateDibFromIcon( sfl::SECDib *pDib, HICON hIcon, const COLORREF crFill );

//@func Free an icon resource structure.
//@rdesc void
//@parm Pointer to an icon resource structure.
void FreeIconResource(LPICONRESOURCE lpIR);

//
// OV Extension DLL
// Reset declaration context
//

#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODICON_H__
