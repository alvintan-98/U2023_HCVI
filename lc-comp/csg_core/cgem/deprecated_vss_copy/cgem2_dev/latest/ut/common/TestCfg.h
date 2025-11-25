#ifndef TestCfg_h_included
#define TestCfg_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       TestCfg.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        11/5/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    TestCfg represents test configuration file parser.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           11/5/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

//#include "DefFAH.h"
#include "TestCfgItem.h"

namespace cgem
{

typedef std::vector<TestCfgItem*> VecTestItems;

/**
* Parses given XML configuration file, reads items, that are representing 
* configuration data and stores them internally for later use.
*/
class TestCfg  
{
public:
    
    /**
    * Constructor.
    */
    TestCfg();

    /**
    * Constructor. Loads configuration file, parses its content and 
    * stores configuration data internally.
    *
    * @param    pszConfigFile pointer to zero terminated string, which 
    *           represents configuration file full name.
    *
    * @throws   CGEMErr exception if configuration file content is 
    *           invalid.
    */
    TestCfg(const char* pszConfigFile, const TCHAR* pszConfPath) throw (CGEMErr);
    
    /**
    * Destructor.
    */
    virtual ~TestCfg();

    /**
    * Gets TestCfgItem configuration items count.
    *
    * @return   The number of TestCfgItem configuration items.
    */
    unsigned long getTestCfgCount() const
    {
        return m_vecItems.size();
    }
    
    /**
    * Loads configuration file, parses its content and 
    * stores configuration data internally.
    *
    * @param    pszConfigFile pointer to zero terminated string, which 
    *           represents configuration file full name.
    *
    * @throws   CGEMErr exception if configuration file content is 
    *           invalid.
    */
    void loadXML(const char* pszConfigFile, const TCHAR* pszConfPath) throw (CGEMErr);
    
    /**
    * Gets TestCfgItem configuration item with given ID.
    *
    * @param    ulID the ID of TestCfgItem configuration item to
    *           be retrieved.
    *
    * @return   pointer to TestCfgItem object, NULL if there is no
    *           configuration item exists.
    */
    TestCfgItem* getTestCfgAt(unsigned long ulID) const;

    /**
    * Outputs TestCfgItem configuration items data to standard output.
    */
    void outputTestCfg() const;
    
private:
    TestCfg& operator = (const TestCfg& other);
    TestCfg(const TestCfg& other);
    
    void cleanup();
    
    VecTestItems m_vecItems;
};

};

#endif // #ifndef TestCfg_h_included
