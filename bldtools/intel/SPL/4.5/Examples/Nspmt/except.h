
/*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//  VSS
//    $Workfile:: Except.h                               $
//    $Revision:: 18                                     $
//    $Modtime:: 14.06.98 15:51           $ $Nokeywords: $
//
//
*/


#ifndef __EXCEPT_H__
#define __EXCEPT_H__


#include "StdAfx.h"
#ifndef __AFXWIN_H__
#include "AfxWin.h"
#endif




//////////////////////////////////////////////////////////////////////////////
// I use own macros, against same MFC macro

#ifdef THROW 
#undef THROW
#endif


#ifdef TRY
#undef TRY
#endif


#ifdef CATCH
#undef CATCH
#endif


#ifdef CATCH_ALL
#undef CATCH_ALL
#endif


#ifdef END_CATCH_ALL
#undef END_CATCH_ALL
#endif


#ifdef AND_CATCH_ALL
#undef AND_CATCH_ALL
#endif


#ifdef END_CATCH
#undef END_CATCH
#endif


#ifdef _DEBUG

#define STR_FILE THIS_FILE
#define INT_LINE __LINE__

#else // _DEBUG

#define STR_FILE NULL
#define INT_LINE 0

#endif


#define THROW(message) \
  AfxThrowMyException(message,STR_FILE,INT_LINE)


#define THROW_IF(expression,message) \
  if(TRUE == (expression)) { \
    THROW(message); \
  }


#define TRY try {

#define CATCH(c_ptr,e) } catch(c_ptr* e) {

#define CATCH_ALL } catch(...) {

#define END_CATCH }

#define AND_CATCH_ALL } catch(...) {

#define END_CATCH_ALL }


//////////////////////////////////////////////////////////////////////////////
// it simple throw static global object CMyException, and
// initialize descriptive string with file name and line (in DEBUG version)

void AfxThrowMyException(PSTR msg,PSTR file,UINT line);

void AfxThrowMyException(LPCTSTR msg,PSTR file,UINT line);


#define MAX_MSG  255


#ifdef _DEBUG

#define MAX_FILE MAX_PATH
#define MAX_LINE 16

#endif



//////////////////////////////////////////////////////////////////////////////
// simple exception object
class CMyException : public CException
{
private:
  CHAR m_msg[MAX_MSG];

#ifdef _DEBUG
  CHAR m_file[MAX_FILE];
  CHAR m_line[MAX_LINE];
#endif

public:
  CMyException();

  void InitString(PSTR msg,PSTR file,UINT line);
  void InitString(LPCTSTR msg,PSTR file,UINT line);
  void AddString(PSTR msg,PSTR file,UINT line);
  void ReportError(void);

public:
  DECLARE_DYNAMIC(CMyException)
};


#endif // __EXCEPT_H__
