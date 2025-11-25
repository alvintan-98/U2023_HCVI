#ifndef INCLUDE_RTOM_CSCDCMPERSIGNALINTERFACE_H_HEADER_INCLUDED
#define INCLUDE_RTOM_CSCDCMPERSIGNALINTERFACE_H_HEADER_INCLUDED

#include <vector>
/**
 Description:
 \n CSCDCMPerSignalInterface is the abstract class with which the user can 
 access the Data Capture Memory (DCM) information per VMC (Virtual Memory Controller) based on the specified signal.
 **/
class CSCDCMPerSignalInterface
{
 public:
     virtual ~CSCDCMPerSignalInterface() {}

   /**
    ***************************************************************************************************************** 
      \brief Gets the number of captured cycle count from a particular Data Capture Memory by given the signal name. 
      Each DPIN96 has two Data Capture Memory which is identified by signal name. If the signal is a group
      signal, it uses the first elemental signal of the first active site. 
      \par Synopsis cscTester->DCM()->Signal()->getCapturedCycleCount()
      \return unsigned int
      \par Example 
      \code
      CSCDCMPerSignalInterface *DCM = cscTester->DCM()->Signal("sigA");
      cout << DCM->getCaptureCycleCount() << endl;
      \endcode
     ***************************************************************************************************************** 
    */ 
   virtual unsigned int getCapturedCycleCount() = 0;

   /**
    ***************************************************************************************************************** 
      \brief Gets the number of failed cycle count from a particular Data Capture Memory by given the signal name. 
      Each DPIN96 has two Data Capture Memory which is identified by signal name. If the signal is a
      group signal, it uses the first elemental signal of the first active site. The number of failed cycle count
      is per VMC, not per signal.  
      \par Synopsis cscTester->DCM()->Signal()->getCapturedCycleCount()
      \return unsigned int
      \par Example 
      \code
      CSCDCMPerSignalInterface *DCM = cscTester->DCM()->Signal("sigA");
      cout << DCM->getFailedCycleCount() << endl;
      \endcode
     ***************************************************************************************************************** 
    */ 
   virtual unsigned int getFailedCycleCount() = 0;
};



#endif /* INCLUDE_RTOM_CSCDCMPERSIGNALINTERFACE_H_HEADER_INCLUDED_BF3EFA5C */
