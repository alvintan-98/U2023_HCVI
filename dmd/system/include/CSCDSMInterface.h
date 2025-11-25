#ifndef INCLUDE_RTOM_CSCDSMInterface_H_HEADER_INCLUDED_BF3ECA24
#define INCLUDE_RTOM_CSCDSMInterface_H_HEADER_INCLUDED_BF3ECA24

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
//  $Workfile:   CSCDSMInterface.h $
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
//  Description:    The CSCDSMInterface class defines an abstract interface
//                  to give access to DSM features. 
//                  This interface is a part of the user API.
//
//--------------------------------------------------------------

#include "CSCDSMConfigInterface.h"
#include "CSCDSMPatternInterface.h"
#include <string>
#include <vector>

/**
 The DSM interface class defines the interfaces allowing users to manipulate DSM 
 memory structure and context.
 It is a pure abstract interface class which gets exposed and included in the end
 user's test program to enable access to DSM-related API's.
*/
class CSCDSMInterface
{
 public:
     virtual ~CSCDSMInterface() {}

   /**
      Retrieves the per configuration DSM object with the given configuration name. 
      The returned pointer can be used to access the CSCDSMConfigInterface API's.
      \par Synopsis cscTester->DSM()->Config(const std::string& configName)
      \param [in] configName - name of the DSM configuration to be retrieved
      \return CSCDSMConfigInterface* - the desired per configuration object 
      \par Example
      \code
      CSCDSMConfigInterface* dsmConfig;
      dsmConfig = cscTester->DSM()->Config("config1");
      dsmConfig->apply();

      //or it can be used in combination as follows:
      cscTester->DSM()->Config("config1")->apply();
      \endcode
   */ 
   virtual CSCDSMConfigInterface* Config(const std::string& configName) = 0;

   /**
      Retrieves the per pattern DSM object with the given pattern name. 
      The returned pointer can be used to access the CSCDSMPatternInterface API's.
      \par Synopsis cscTester->DSM()->Pattern(const std::string& patternName)
      \param [in] patternName - DSM pattern name to be retrieved
      \return CSCDSMPatternInterface* - the desired per pattern object 
      \par Example
      \code
      CSCDSMPatternInterface* pattern;
      pattern = cscTester->DSM()->Pattern("dsmPat1");
      pattern->loadAllSites("./pats/dsm_pattern.dsm", 0);

      //or it can be used in combination as follows:
      cscTester->DSM()->Pattern("dsmPat1")->loadAllSites("./pats/dsm_pattern.dsm", 0);
      \endcode
   */ 
   virtual CSCDSMPatternInterface* Pattern(const std::string& patternName) = 0;

   /**
      Returns the number of DSM patterns.
      \par Synopsis cscTester->DSM()->getPatternCount()
      \return unsigned int - number of loaded DSM patterns
      \par Example
      \code
      unsigned int dsmPatternCount;

      dsmPatternCount = cscTester->DSM()->getPatternCount();
      std::cout << "Number of DSM patterns is: " << dsmPatternCount << std::endl;
      \endcode
   */    
   virtual unsigned int getPatternCount() = 0;

   /**
      Retrieves the list of DSM pattern names.
      \par Synopsis cscTester->DSM()->getPatternNames(std::vector<std::string>& patternNameList)
      \param [out] patternNameList - list of DSM pattern names
      \return void
      \par Example
      \code
      std::vector<std::string> patternNameList;
      std::vector<std::string>::iterator it;

      cscTester->DSM()->getPatternNames( patternNameList );      
      for ( it = patternNameList.begin();
            it != patternNameList.end();
            ++it )
      {
        std::cout << "Found DSM pattern:" << (*it) << std::endl;
      }
      \endcode
   */    
   virtual void getPatternNames(std::vector<std::string>& patternNameList) = 0;

   /**
      Returns the number of DSMConfig blocks.
      \par Synopsis cscTester->DSM()->getConfigCount()
      \return unsigned int - number of DSM config blocks 
      \par Example
      \code
      unsigned int dsmConfigCount;
      dsmConfigCount = cscTester->DSM()->getConfigCount();
      std::cout << "Number of DSM configs is: " << getConfigCount << std::endl;
      \endcode
   */    
   virtual unsigned int getConfigCount() = 0;

   /**
      Retrieves the list of names of all the DSMConfig blocks.
      \par Synopsis cscTester->DSM()->getConfigNames(std::vector<std::string>& configNameList)
      \param [out] configNameList - list of DSM config names
      \return void
      \par Example
      \code
      std::vector<std::string> configNameList;
      std::vector<std::string>::iterator it;

      cscTester->DSM()->getConfigNames( configNameList );      
      for(  it = configNameList.begin();
            it != configNameList.end();
            ++it )
      {
        std::cout << "DSM config name:" << (*it) << std::endl;
      }
      \endcode
   */    
   virtual void getConfigNames(std::vector<std::string>& configNameList) = 0;

   /**
      Returns the name of the currently applied DSM configuration or an empty string if no configuration is applied.
      \par Synopsis cscTester->DSM()->getCurrentConfigName()
      \return std::string - name of currently applied DSM configuration 
      \par Example
      \code
      std::string currentConfigName;
      currentConfigName = cscTester->DSM()->getCurrentConfigName();
      std::cout << "Currently applied DSM configuration is: " << currentConfigName << std::endl;
      \endcode
   */    
   virtual std::string getCurrentConfigName() = 0;
};



#endif /* INCLUDE_RTOM_CSCDSMInterface_H_HEADER_INCLUDED_BF3ECA24 */
