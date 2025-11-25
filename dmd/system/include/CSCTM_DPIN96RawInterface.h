#ifndef __DPIN96RAWINTERFACE_H__
#define __DPIN96RAWINTERFACE_H__

//****************************************************************************
//
//   Revision Information:
//
//   $Revision: 3 $
//   $Date: 3/06/03 9:21p $
//   $Author: Hcai $
//
//****************************************************************************
//
//   $Workfile: CSCTM_DPIN96RawInterface.h $
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2001
//
//   Version:       1.0
//
//   Date:          Oct, 18, 2004
//
//   Author:        Hanna Cai
//
//   Description:   CSCDPIN96RawInterface class defines an abstract 
//                  interface that allows the user to access the hardware oriented  
//                  timing data.
//
//-----------------------------------------------------------------------------
//
//   Change log:
//
//   Date     Rev ID.      Author  Description
//   -------- ----------   ------  --------------------------------------------
//   10/18/04 1.0          hcai    Created
//
//=============================================================================

//##ModelId=417E9723026B
#include <string>

class CSCDPIN96RawInterface{
public:
    virtual ~CSCDPIN96RawInterface() {}

  //This function returns the edge placement of a zero based edgenum
  //For DPIN96, the edge number is from 0 to 3 since there are 4 edges
  //in each cycle
  //##ModelId=417E97270322
   virtual double getEdgePlacement(const unsigned int edgeNum) = 0;

  //This function returns the format mnemonic of a zero based edgenum
  //For DPIN96, the edge number is from 0 to 3 since there are 4 edges
  //in each cycle
  //##ModelId=417E97270325
   virtual std::string getFormat(const unsigned int edgeNum) = 0;

  //This function returns the translated bits of the wfc
  //##ModelId=417E9727032E
   virtual unsigned int getVectorBits() = 0;

  //This function return the time of the cycle when the driver gets enabled
  //or disabled.  This function will not show whether the driver will be
  //enabled or disabled, but only when the action is done.  wether the driver
  //is enabled or disabled will often depend on the vector data bit
  //##ModelId=417E97270336
   virtual double getDriveEnableTime() = 0;
};

#endif
