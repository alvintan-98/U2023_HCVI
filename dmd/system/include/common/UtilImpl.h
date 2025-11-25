//*****************************************************************************
//
//  $Workfile: UtilImpl.h $
//
//-----------------------------------------------------------------------------
//
// Copyright (C) 2007 Credence Systems Corporation
// All rights reserved
//
// @Version:
//*****************************************************************************

#ifndef INCLUDE_UTILIMPL_H
#define INCLUDE_UTILIMPL_H

#include "Util.h"

/**
//     This class provides utility functions for Diamond Software.
//
 */ 
class CSCUtilImpl:public CSCUtil {

public:

   ~CSCUtilImpl();

#if !defined(_MSC_VER)  //The following functions only works on linux OS
   
	/**
      Provides a delay in program execution to allow for tester
      settling time, such as that required for voltage settling or for closing/opening a relay switch.
      No range validation occurs. The suggested appropriate range is from 1us to seconds.
      This function provides more accurate and predictable wait time as it counts CPU
      clock ticks.  There is also a separate calibration routine executed to ensure the consistency of
      the wait time
      Synopsis cscUtil->finewait(double time)
      Param [in] time
      UNIT seconds 
      Example 
      cscUtil->finewait(100.0e-6); // wait for 100us 
   */

	static void DMD_wait(double time);

	//calibrate the CPU timer
	static void calibrateWait();

	//Getting the ticks from the CPU
	static unsigned long long getNanoSecTime();

#endif

	CSCUtilImpl();
};

#endif // INCLUDE_UTILIMPL_H
