#ifndef __APGCOMMRAMINTERFACE_H__
#define __APGCOMMRAMINTERFACE_H__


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
//   $Workfile: CSCPG_APGCommRAMInterface.h $
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2006
//
//   Version:       1.0
//
//   Date:          May, 23, 2006
//
//   Author:        Hanna Cai
//
//   Description:   CSCAPGCommRAMInterface class defines an abstract interface
//                  to the user for accessing the PG Communication RAM 
//
//-----------------------------------------------------------------------------
//
//   Change log:
//
//   Date     Rev ID.      Author  Description
//   -------- ----------   ------  --------------------------------------------
//   05/23/06 1.0          hcai    Created
//
//=============================================================================


#include <string>
#include <vector>
#include <iostream>
#include "CSCPG_APGCommRAMPerSignalInterface.h"

/**
 Description:
 \n The Algorithmic Pattern Generator (APG) Communication RAM Interface class defines the interfaces
 allowing users to access the APG Communication RAM APIs. It is a pure abstract interface class which gets 
 exposed and included in the end user's test program to enable access to the APG Communication RAM API's.
*/
class CSCAPGCommRAMInterface{
public:
    virtual ~CSCAPGCommRAMInterface() {}

  /**
     Retrieves the per signal APGCommRAMPerSignal object for the specified signal or signal group.
     \par synopsis cscTester->APGCommRAM()->Signal(const std::string & name)
     \param[in] name - specfied signal name
     \return CSCAPGCommRAMPerSignalInterface * 
     \par Example 
     \code
     CSCAPGCommRAMPerSignalInterface* pCommRAMPerSignal; 
     pCommRAMPerSignal = cscTester->APGCommRAM()->Signal("APGSig24"); 
     pCommRAMPerSignal->clear(); 

     //or it can be used in combination as follows:
     cscTester->APGCommRAM()->Signal("APGSig24")->clear();
     \endcode
  */
  virtual CSCAPGCommRAMPerSignalInterface* Signal(
                                                  // Description:The name of the signal
                                                  // whose APG Comm RAM is to be access
                                                  // Direction: Pass In
                                                  const std::string& name) = 0;


};

#endif
