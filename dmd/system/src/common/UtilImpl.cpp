//*****************************************************************************
//
//  $Workfile: UtilImpl.cpp $
//
//-----------------------------------------------------------------------------
//
// Copyright (C) 2007 Credence Systems Corporation
// All rights reserved
//
// Description: 
// This class is cscUtilImpl implementation
//
//
// Author: Eric Nguyen
// Version:
//*****************************************************************************
#include "UtilImpl.h"
#include "CSCGenericException.h"
#include <iostream>
#if !defined(_MSC_VER)
#include <unistd.h>
#include <sys/time.h>
#endif

using namespace std;        
    
#if !defined(_MSC_VER)

unsigned long long CSCUtilImpl::getNanoSecTime(){
  return CSCUtil::getNanoSecTime();
}

void CSCUtilImpl::calibrateWait(){
	//The First call of the wait() function will automatically calibrate the timer
	CSCUtil::wait(1e-6);
}

void CSCUtilImpl::DMD_wait(double time){
	CSCUtil::wait(time);
}

#endif


CSCUtilImpl::CSCUtilImpl()
{
    //empty
}


CSCUtilImpl::~CSCUtilImpl()
{
    //empty
}

