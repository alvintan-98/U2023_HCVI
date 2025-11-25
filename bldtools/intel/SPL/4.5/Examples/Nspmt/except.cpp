
/*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//  VSS
//    $Workfile:: Except.cpp                             $
//    $Revision:: 18                                     $
//    $Modtime:: 30.04.98 0:50            $ $Nokeywords: $
//
//  Created: 15.04.98 15:54:43 by Vladimir V. Dudnik
//
*/


#include "StdAfx.h"
#ifndef __AFXWIN_H__
#include "AfxWin.h"
#endif
#ifndef __EXCEPT_H__
#include "Except.h"
#endif


#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif


#pragma warning(disable:4711) // selected for automatic inline expansion




static CMyException _simpleMyException;


void AfxThrowMyException(PSTR msg,PSTR file,UINT line)
{
  _simpleMyException.InitString(msg,file,line);

  throw &_simpleMyException;

  return;
} // AfxThrowMyException()


void AfxThrowMyException(LPCTSTR msg,PSTR file,UINT line)
{
  _simpleMyException.InitString(msg,file,line);

  throw &_simpleMyException;

  return;
} // AfxThrowMyException()


IMPLEMENT_DYNAMIC(CMyException,CException)


CMyException::CMyException()
{
  memset(m_msg,0,MAX_MSG);

#ifdef _DEBUG
  memset(m_file,0,MAX_FILE);
  memset(m_line,0,MAX_LINE);
#endif

  return;
} // CMyException::CMyException() ctor


void CMyException::ReportError(void)
{
  TRACE("in CMyException::ReportError()\n");

  #ifdef _DEBUG
  UINT mode = MB_ABORTRETRYIGNORE|MB_ICONSTOP;
  #else
  UINT mode = MB_OK|MB_ICONSTOP;
  #endif

  int res = AfxMessageBox(m_msg,mode);
  if(IDABORT == res || IDOK == res || res == 0) {
    exit(3);
  }

  if(IDRETRY == res) {
    AfxDebugBreak();
  }

  return;
} // CMyException::ReportError()


void CMyException::InitString(PSTR msg,PSTR file,UINT line)
{
  TRACE("in CMyException::InitString()\n");

  sprintf(m_msg,"ERROR\t:\t%s\n",msg);

  if(NULL != file) {
    #ifdef _DEBUG
    sprintf(m_file,"FILE\t:\t%s\n",file);
    strcat(m_msg,m_file);
    #endif
  }

  if(0 != line) {
    #ifdef _DEBUG
    sprintf(m_line,"LINE\t:\t%d\n",line);
    strcat(m_msg,m_line);
    #endif
  }

  return;
} // CMyException::InitString()


void CMyException::InitString(LPCTSTR msg,PSTR file,UINT line)
{
  TRACE("in CMyException::InitString()\n");

  sprintf(m_msg,"ERROR\t:\t%s\n",msg);

  if(NULL != file) {
    #ifdef _DEBUG
    sprintf(m_file,"FILE\t:\t%s\n",file);
    strcat(m_msg,m_file);
    #endif
  }

  if(0 != line) {
    #ifdef _DEBUG
    sprintf(m_line,"LINE\t:\t%d\n",line);
    strcat(m_msg,m_line);
    #endif
  }

  return;
} // CMyException::InitString()


void CMyException::AddString(PSTR msg,PSTR file,UINT line)
{
  TRACE("in CMyException::AddString()\n");

  char str[256];

  sprintf(str,"ADDED\t:\t%s\n",msg);
  strcat(m_msg,str);

  if(NULL != file) {
    #ifdef _DEBUG
    sprintf(m_file,"FILE\t:\t%s\n",file);
    strcat(m_msg,m_file);
    #endif
  }

  if(0 != line) {
    #ifdef _DEBUG
    sprintf(m_line,"LINE\t:\t%d\n",line);
    strcat(m_msg,m_line);
    #endif
  }

  return;
} // CMyException::AddString()

