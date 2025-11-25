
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
//   $Workfile: CSCDC_PinPMUInterface.h $
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2001
//
//   Version:       1.0
//
//   Date:          July, 18, 2003
//
//   Author:        Hanna Cai
//
//   Description:   CSCPinPMUInterface class exposes the user API to
//                  the PinPMU.
//
//-----------------------------------------------------------------------------
//
//   Change log:
//
//   Date     Rev ID.      Author  Description
//   -------- ----------   ------  --------------------------------------------
//	 07/18/2003		1.0		Hanna Cai		Created
//   10/16/03 KS Changed API return type upon API document.
//   11/04/03 KS CR14846 Changed after PinPMU pass/fail data readback re-design. 
//
//=============================================================================

//##ModelId=3F2ED3030099
#ifndef __CSCPINPMUINTERFACE_H__
#define __CSCPINPMUINTERFACE_H__

#include <string>
#include <vector>
#include "CSCDC_PinPMUPerSignalInterface.h"

/**
 Description:  
 \n The PinPMU interface class defines the interfaces allowing users to access PinPMU API's. 
 It is a pure abstract interface class which gets exposed and included in the end
 user's test program to enable access to PinPMU API's.
 */       
class CSCPinPMUInterface{
public:
    virtual ~CSCPinPMUInterface() {}

#ifndef DOXYGEN_SHOULD_SKIP_THIS
    //##ModelId=3F4BFE820041
    /**
    \remarks concealed
    */
    virtual void        acquireFailData() = 0;
#endif /* DOXYGEN_SHOULD_SKIP_THIS */

    //##ModelId=3F4BFE820054
    /**
    Retrieves the per-signal PinPMU object with the given signal name or signal group. 
    \par Synopsis cscTester->PinPMU()->Signal(const std::string& name)
    \param [in] name - specified signal name or signal group
    \return CSCPinPMUPerSignalInterface* - returns the pointer of for the Per Signal PinPMU object. 
    \par Example 
    \code
    CSCPinPMUPerSignalInterface* perSignalPerPmu = cscTester->PinPMU()->Signal("myPMUsigs");
    perSignalPinPmu->setVLimitHi(1.5, 8.0);

    //or it can be used in combination as follows:
    cscTester->PinPMU()->Signal("myPmuSignals")->setVLimitHi(1.5, 8.0);
    \endcode
    */
    virtual CSCPinPMUPerSignalInterface* Signal(const std::string& name) = 0;
};
#endif
