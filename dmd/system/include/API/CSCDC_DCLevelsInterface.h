//##ModelId=3F2ED3020215
#ifndef __CSCDCLEVELSINTERFACE_H__
#define __CSCDCLEVELSINTERFACE_H__

#include <string>
#include <vector>
#include "CSCDC_DCLevelsPerSignalInterface.h"

/**
 The DC Levels interface class defines the interfaces allowing the user to access DC Levels APIs. 
 It is a pure abstract interface class which gets exposed and included in the end 
 user's test program to allow access to DC Levels APIs.
*/                       
class CSCDCLevelsInterface{
public:
    virtual ~CSCDCLevelsInterface() {}

   //##ModelId=3F2ED30500C4
    //##Documentation
    //##*********************************************************
    //## Name: apply()
    //## 
    //## Synopsis:
    //##    void
    //##        cscTester->DCLevels(const string& name)
    //##                 ->apply();
    //##
    //## Return Value:
    //##    void   
    //##
    //## Arguments:
    //##    none
    //##
    //## Description:
    //##    The DCLevels block with the specified name must already exist
    //##    when this function is called.
    //##    It sends to the hardware all the DCLevels data within the DCLevels block 
    //##    name specified. The function does not display the data being sent.
    //## 
    //## Irregular condition:
    //##    (need to fill this in later)
    //##
    //## Example:
    //##    void main(){
    //##        cscTester->DCLevels("myLevels")->apply();        
    //##        ...
    //##        }
    //##*********************************************************
    /// \remarks concealed

 //   virtual void apply(const CSCApplyType type) = 0;

   //##ModelId=3F2ED30500CF
    //##Documentation
    //##*********************************************************
    //## Name: retrieve()
    //## 
    //## Synopsis:
    //##    void
    //##        cscTester->DCLevels(const string& name)
    //##                 ->retrieve();
    //##
    //## Return Value:
    //##    void   
    //##
    //## Arguments:
    //##    none
    //##
    //## Description:
    //##    The DCLevels block with the specified name must already exist
    //##    when this function is called.
    //##    It gets from the hardware all of the DCLevels data within the DCLevels block 
    //##    name specified. The function does not display the data it gets.
    //## 
    //## Irregular condition:
    //##    (need to fill this in later)
    //##
    //## Example:
    //##    void main(){
    //##        cscTester->DCLevels("myLevels")->retrieve();        
    //##        ...
    //##        }
    //##*********************************************************
    /// \remarks concealed
  //  virtual void retrieve() = 0;
	       
    //##ModelId=3F4FF89C0306
    /**
    Returns a list of all the signals that are associated with the DC levels block. 
    \par Synopsis cscTester->DCLevels()->getSignalNames(std::vector<std::string>& nameList)
    \param [out] nameList - list of signal (or signal group) names associated with the DCLevels object.
    \return void
    \par Example 
    \code
    CSCDCLevelsInterface* myDCs = cscTester->DCLevels();
    vector<string> nameList;
    vector<string>::iterator iter; 
    myDCs->getSignalNames(nameList);
    cout << "DCLevels - "SignalNames: "; 
    for (iter = nameList.begin(); iter != nameList.end(); ++iter) {
       cout << *iter << " ";
    }
    cout << endl; 
    \endcode
    Output: DCLevels - SignalNames: sig0 sig1 ...
    */
    virtual void getSignalNames(std::vector<std::string>& nameList) const = 0;

    //##ModelId=3F2ED30500E4
    /**
    Retrieves the per signal DCLevels object with the given signal name or signal group. 
    \par synopsis cscTester->DCLevels()->Signal(const std::string& sigName)
    \param [in] sigName - specified signal name
    \return CSCDCLevelsPerSignalInterface* -  returns the pointer for the Per Signal DC Levels object. 
    \par Example 
    \code
    CSCDCLevelsPerSignalInterface* perSignalDClevels;
    perSignalDClevels = cscTester->DCLevels()->Signal("mySignal");
    perSignalDClevels->setVIH(2.0, 8.0);

    //or it can be used in combination as follows:
    cscTester->DCLevels()->Signal("mySignal")->setVIH(2.0, 8.0);}   
    \endcode
    */ 
    virtual CSCDCLevelsPerSignalInterface* Signal(const std::string& sigName) = 0;

};

#endif

