#ifndef INCLUDE_RTOM_CSCDSMConfigInterface_H_HEADER_INCLUDED_BF3ECA24
#define INCLUDE_RTOM_CSCDSMConfigInterface_H_HEADER_INCLUDED_BF3ECA24

//**************************************************************
//
//  Revision Information:
//
//  $Revision: 19 $
//  $Date:  06/02/03 2:15p $
//  $Author:    sbaghdas $
//
//**************************************************************
//
//  $Workfile:   CSCDSMConfigInterface.h $
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2003
//
//  Version:    1.0
//
//  Date:       06/02/03
//
//  Author:     Suren Baghdasaryan
//
//  Description:    The CSCDSMConfigInterface class defines an abstract interface
//                  to give access to DSM configuration features. 
//                  This interface is a part of the user API.
//
//--------------------------------------------------------------
#include "CSCDSMConfigPerSignalInterface.h"

/**
 The DSM configuration interface class defines the interfaces allowing users to get
 DSM configuration information as well as apply it to the hardware.
 It is a pure abstract interface class which gets exposed and included in the end
 user's test program to enable access to DSM configuration-related API's.
*/
class CSCDSMConfigInterface
{
 public:
     virtual ~CSCDSMConfigInterface() {}

   /**
      Function is used to reconfigure DSM memory and apply new DSM configuration as specified in 
      Config block from the STIL pattern.
      \par Synopsis cscTester->DSM()->Config()->apply();
      \return bool - true if the apply was successful, false otherwise
      \par Example
      \code
      cscTester->DSM()->Config("config1")->apply();
      \endcode
   */ 
   virtual bool apply() = 0;
   
   /**
      Returns the number of signals that are associated with the DSMConfig block.
      \par Synopsis cscTester->DSM()->Config()->getSignalCount();
      \return unsigned int - number of signals
      \par Example
      \code
      unsigned int configSignalCount;
      configSignalCount = cscTester->DSM()->Config("config1")->getSignalCount();
      std::cout << "The signal count of DSMConfig \"config1\" is: " << configSignalCount << std::endl;
      \endcode
   */ 
   virtual unsigned int getSignalCount() = 0;

   /**
      Retrieves the list of signal names that are associated with the DSMConfig block.
      \par Synopsis cscTester->DSM()->Config()->getSignalNames(std::vector<std::string>& signalNameList)
      \param [out] signalNameList - list of signal names
      \return void
      \par Example
      \code
      std::vector<std::string> signalNameList;
      std::vector<std::string>::iterator it;
      cscTester->DSM()->Config("config1")->getSignalNames( signalNameList );      
      for ( it = signalNameList.begin();
            it != signalNameList.end();
            ++it )
      {
        std::cout << "Found a DSM signal for \"config1\" config: " << (*it) << std::endl;
      }
      \endcode
   */ 
   virtual void getSignalNames( std::vector<std::string>& signalNameList ) const = 0;

   /**
      Returns a pointer to the signal interface for the specified signal name that is associated with the DSMConfig block.
      \par Synopsis cscTester->DSM()->Config()->Signal(const std::string& signalName)
      \param [in] signalName - the specified signal name
      \return CSCDSMConfigPerSignalInterface* - associated DSMConfig signal interface
      \par Example
      \code
      CSCDSMConfigPerSignalInterface* pDSMConfigSignalInterface;
      pDSMConfigSignalInterface = cscTester->DSM()->Config("config1")->Signal("sigName1");      
      std::cout << (0 != pDSMConfigSignalInterface ? "Found ": "Did not find ") << "a DSM signal for \"config1\" DSMConfig." << std::endl; 
      \endcode
   */ 
   virtual CSCDSMConfigPerSignalInterface* Signal( const std::string& signalName ) = 0;
};



#endif /* INCLUDE_RTOM_CSCDSMConfigInterface_H_HEADER_INCLUDED_BF3ECA24 */
