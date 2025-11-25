#ifndef INCLUDE_RTOM_CSCDSMConfigPerSignalInterface_H_HEADER_INCLUDED_BF3ECA24
#define INCLUDE_RTOM_CSCDSMConfigPerSignalInterface_H_HEADER_INCLUDED_BF3ECA24

//**************************************************************
//
//  Revision Information:
//
//  $Revision: 19 $
//  $Date:  20/12/07 2:15p $
//  $Author:    hhovsepy $
//
//**************************************************************
//
//  $Workfile:   CSCDSMConfigPerSignalInterface.h $
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2007
//
//  Version:    1.0
//
//  Date:       20/12/07
//
//  Author:     Hayk Hovsepyan
//
//  Description:    The CSCDSMConfigPerSignalInterface class defines an abstract interface
//                  to give access to DSM configuration's signal features. 
//                  This interface is a part of the user API.
//
//--------------------------------------------------------------
#include "CSCDSMPatternPerSignalInterface.h"
#include <string>
#include <vector>
/**
 The DSM configuration signal interface class defines the interfaces allowing users to get
 DSM configuration signal information as well as apply it to the hardware.
 It is a pure abstract interface class which gets exposed and included in the end
 user's test program to enable access to DSM configuration-signal-related API's.
*/
class CSCDSMConfigPerSignalInterface
{
 public:
     virtual ~CSCDSMConfigPerSignalInterface() {}

   /**
      Returns the site dependency status from the signals DSM configuration
      \par Synopsis cscTester->DSM()->Config()->Signal()->isSiteDependent();
      \return bool
      \arg true - if the signal can hold site unique value
      \arg false - if the signal shares the same values across all sites.
      \par Example
      \code
      bool bIsSiteDependent;
      bIsSiteDependent = cscTester->DSM()->Config("config1")->Signal("signal1")->isSiteDependent();
      std::cout << "The signal of the DSMConfig \"config1\" signal-\"signal1\" is " << (bIsSiteDependent ? "":"not") << " site-dependent" << std::endl;
      \endcode
   */ 
   virtual bool isSiteDependent() const = 0 ;

   /**
      Returns the number of patterns associated with the signal.
      \par Synopsis cscTester->DSM()->Config()->Signal()->getPatternCount();
      \return unsigned int - number of patterns associated with the signal
      \par Example
      \code
      unsigned int patternCount;
      patternCount = cscTester->DSM()->Config("config1")->Signal()->getPatternCount();
      std::cout << "The umber of patterns associated for the signal of DSMConfig \"config1\" is " << patternCount << std::endl;
      \endcode
   */ 
   virtual unsigned int getPatternCount() const = 0;

   /**
      Returns the pattern names associated with the signal.
      \par Synopsis cscTester->DSM()->Config()->Signal()->getPatternNames(std::vector<std::string>& patternNameList)
      \param [out] patternNameList - list of pattern names associated with the signal
      \return void
      \par Example
      \code
      std::vector<std::string> patternNameList;
      std::vector<std::string>::iterator it;
      cscTester->DSM()->Config("config1")->Signal()->getPatternCount( patternNameList );      
      for ( it = patternNameList.begin();
            it != patternNameList.end();
            ++it )
      {
        std::cout << "Found DSM pattern for the \"config1\" config:" << (*it) << std::endl;
      }
      \endcode
   */ 
   virtual void getPatternNames( std::vector<std::string>& patternNameList ) const = 0;

   /**
      Returns the signals pattern object for the specifed pattern name.
      \par Synopsis cscTester->DSM()->Config()->Signal()->Pattern(const string& DSMPatternName);
      \param  [in] DSMPatternName - name of DSM pattern
      \return CSCDSMPatternPerSignalInterface* - pointer to of interface
      \par Example
      \code
      CSCDSMPatternPerSignalInterface* pDSMPatternPerSignalInterface;
      pDSMPatternPerSignalInterface = cscTester->DSM()->Config("config1")->Signal("signal1")->Pattern( "pattern1" );      
      std::cout << ( 0 != pDSMPatternPerSignalInterface ? "":"IS NOT ") << "Found a DSM pattern per-signal interface for pattern1" << std::endl;
      \endcode
   */ 
   virtual CSCDSMPatternPerSignalInterface* Pattern(const std::string& DSMPatternName) = 0;
};

#endif /* INCLUDE_RTOM_CSCDSMConfigPerSignalInterface_H_HEADER_INCLUDED_BF3ECA24 */
