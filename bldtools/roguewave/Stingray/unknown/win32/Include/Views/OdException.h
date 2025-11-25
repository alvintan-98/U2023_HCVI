/////////////////////////////////////////////////////////////////////////////
//@doc CODException
//@module OdException.h | Exception classes.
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
// <nl>Created: 7/98
// 
/////////////////////////////////////////////////////////////////////////////

#ifndef __ODEXCEPTION_H__
#define __ODEXCEPTION_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
//@doc CODException
//
//@class Base class for exceptions. Derived exception classes override the
// <mf CODException::GetMessageId> method to provide a string resource ID
// for an appropriate error message. The <mf CODException::GetErrorMessage>
// loads the string resource specified by GetMessageId.
//
//@base public | CException
//
class CODException : public CException
{
public:
	//@cmember
	/* Returns a string resource ID containing the error message. */
	virtual UINT GetMessageId() const;
	//@cmember
	/* Returns a string error message for the exception. */
	virtual BOOL GetErrorMessage(LPTSTR lpszError, UINT nMaxError, PUINT pnHelpContext = NULL);
};

/////////////////////////////////////////////////////////////////////////////
//@doc CODPropertyConversionException
//
//@class This exception is thrown when an attempt is made to assign a value
// of an invalid data type to a property object. It indicates a type mismatch.
//
//@base public | CODException
//
class CODPropertyConversionException : public CODException
{
public:
	//@cmember
	/* Returns a string resource ID containing the error message. */
	virtual UINT GetMessageId() const;
};

//@mfunc Returns a string resource ID containing the error message.
//@rdesc Returns IDS_OD_PROPTYPE_ERROR.
inline UINT CODPropertyConversionException::GetMessageId() const
{
	return IDS_OD_PROPTYPE_ERROR;
}

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODEXCEPTION_H__

/////////////////////////////////////////////////////////////////////////////
