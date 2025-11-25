//****************************************************************************
//
//   Revision Information:
//
//   $Revision: 7 $
//   $Date: 05/15/03 3:25p $
//   $Author: Hsun $
//
//****************************************************************************
//
//   $Workfile: CWarningException.h $
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2003
//
//   Version:        1.0
//
//   Date:           07/19/03
//
//   Author:         Hong Sun
//
//   Description: CSC warning exception class..
//
//-----------------------------------------------------------------------------


// **********************************************************************
// Class
//       CSCWarningException
// Description
//       This is the warning exception base class. It will continue at the
// place catch, it does not need shutdown the device. It just print out the
// message.
// 
// **********************************************************************
#ifndef CSCWARNING_EXCEPTION_H
#define CSCWARNING_EXCEPTION_H

#include "CException.h"

//##ModelId=3EBAEC8300BE
class CSCWarningException : public CSCException 
{
 public:
    //##ModelId=3EBAEC83012F
  CSCWarningException(const std::string &message_in );

   //##ModelId=3F1D7E830245
  CSCWarningException();

    //##ModelId=3EBAEC830131
  ~CSCWarningException()throw(); 

   //##ModelId=3FC2927300DB
  virtual std::string getMessage();
  
 };


#endif
