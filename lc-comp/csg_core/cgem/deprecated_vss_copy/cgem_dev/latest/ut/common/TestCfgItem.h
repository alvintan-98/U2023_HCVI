#ifndef TestCfgItem_h_included
#define TestCfgItem_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       TestCfgItem.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        11/5/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    TestCfgItem class represents test application configuration
//                  data.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           11/5/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "DefFAH.h"
#include "libxml/parser.h"

namespace fah
{

const char szITEM_TEST_ROOT[]                       = "TESTCONF";
const char szITEM_EQTEST_DATA[]                     = "EquipTestData";
const char szPROP_EQTEST_WAITSF[]                   = "WaitSF";
const char szPROP_EQTEST_ESTABCOMMDELAY[]           = "EstabCommDelay";
const char szPROP_EQTEST_T3[]                       = "T3";

struct TestCfgParam
{
    const char* pszWaitSF;
    const char* pszEstabCommDelay;
    const char* pszT3;   
    
    TestCfgParam()
    {
        pszWaitSF = NULL;
        pszEstabCommDelay = NULL;
        pszT3 = NULL;
    }
};

/**
* Reads and keeps information about equipment test configuration item.
*/
class TestCfgItem  
{
public:
    
    /**
    * Constructor.
    */
    TestCfgItem(const TestCfgParam& TestParam);

    /**
    * Constructor.
    *
    * @param    XMLNode reference to xmlNodePtr object, which represents the 
    *           current node in configuration file.
    *
    * @throws   FAHErr exception if configuration data is invalid.
    */
    TestCfgItem(const xmlNodePtr& XMLNode) throw (FAHErr);

    /**
    * Constructor. Loads configuration file, parses its content and 
    * stores configuration data internally.
    *
    * @param    pszConfigFile pointer to zero terminated string, which 
    *           represents configuration file full name.
    *
    * @throws   FAHErr exception if configuration file content is 
    *           invalid.
    */
    TestCfgItem(const char* pszConfigFile) throw (FAHErr);

    /**
    * Saves the host configuration data in XML file.
    *
    * @param    pszXMLFileName pointer to zero terminated string, which 
    *           represents the XML file's full name.
    *
    * @throws   FAHErr exception if configuration file content is 
    *           invalid.
    */
    void saveAsXML(const char* pszXMLFileName) throw (FAHErr);
    
    /**
    * Destructor.
    */
    virtual ~TestCfgItem(){;}
    
    /**
    * Gets Wait for Stream and Function timeout value (in seconds).
    *
    * @return   Wait for Stream and Function timeout value.
    */
    unsigned long getWaitSF() const 
    {
        return m_ulWaitSF;
    }

    /**
    * Gets Establish Communications delay timeout value (in seconds).
    *
    * @return   Establish Communications delay timeout value.
    */
    unsigned long getEstabCommDelay() const 
    {
        return m_ulEstabCommDelay;
    }
   
    /**
    * Gets Equipment T3 timeout value (in seconds).
    *
    * @return   Equipment T3 timeout value.
    */
    unsigned long getT3Value() const 
    {
        return m_ulT3;
    }
    
private:
    
    void loadXML(const char* pszConfigFile) throw (FAHErr);
    void parseContent(const xmlNodePtr& XMLNode) throw (FAHErr);

    static unsigned long strToWaitSF(const char* pszData) throw (FAHErr);
    static unsigned long strToEstabCommDelay(const char* pszData) throw (FAHErr);
    static unsigned long strToT3(const char* pszData) throw (FAHErr);

    unsigned long m_ulWaitSF;
    std::string m_sWaitSF;

    unsigned long m_ulEstabCommDelay;
    std::string m_sEstabCommDelay;

    unsigned long m_ulT3;
    std::string m_sT3;
};

};

#endif // #ifndef TestCfgItem_h_included
