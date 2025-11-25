#pragma once
//****************************************************************************
//
//   Revision Information:
//
//   $Revision: 1 $
//   $Date: 04/20/04 $
//   $Author: Rtai $
//
//****************************************************************************
//
//   $Workfile: CSCShmooException.h $
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2003
//
//   Version:        1.0
//
//   Date:           04/20/04
//
//   Author:         Hong Sun
//
//   Description: This is the file includes all the exceptions that happens
//   in shmoo/margin/search engine. 
//
//-----------------------------------------------------------------------------

//##ModelId=40C4F1920338
#ifndef INCLUDE_COMMON_CSCSHMOOEXCEPTION_H_HEADER_INCLUDED
#define INCLUDE_COMMON_CSCSHMOOEXCEPTION_H_HEADER_INCLUDED
#include "CErrorException.h"

// -------------------------------------------------------------------------
// CLASS
//        CSCErrorShmooUnknownSetupException
//
// DESCRIPTIONS
//
//        The exception is for unknow setup for current setup file.  
// 
// -------------------------------------------------------------------------
CSC_DEFINE_EXCEPTION(CSCErrorCmdUnknownSetupException, CSCErrorException)

#endif /* INCLUDE_COMMON_CSCSHMOOEXCEPTION_H_HEADER_INCLUDED */



