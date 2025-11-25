#ifndef HostCfg_h_included
#define HostCfg_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       HostCfg.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        12/12/2004 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    HostCfg represents host configuration file parser.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           12/12/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "fahapi2.h"
#include "HostCfgItem.h"

namespace cgem
{

typedef std::vector<HostCfgItem*> VecHostItems;

/**
* Parses given XML configuration file, reads items, that are representing 
* configuration data and stores them internally for later use.
*/
class FAHAPI2_API HostCfg  
{
public:
    
    /**
    * Constructor.
    */
    HostCfg();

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
    HostCfg(const char* pszConfigFile) throw (CGEMErr);
    
    /**
    * Destructor.
    */
    virtual ~HostCfg();

    /**
    * Gets HostCfgItem configuration items count.
    *
    * @return   The number of HostCfgItem configuration items.
    */
    size_t getHostCfgCount() const
    {
        return m_vecHostItems.size();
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
    void loadXML(const char* pszConfigFile) throw (CGEMErr);
    
    /**
    * Gets HostCfgItem configuration item with given ID.
    *
    * @param    ulID the ID of HostCfgItem configuration item to
    *           be retrieved.
    *
    * @return   reference to const HostCfgItem object.
    */
    const HostCfgItem& getHostCfgAt(unsigned long ulID) const throw (CGEMErr);

    /**
    * Outputs HostCfgItem configuration items data to standard output.
    */
    void outputHostCfg() const;
    
private:
    HostCfg& operator = (const HostCfg& other);
    HostCfg(const HostCfg& other);
    
    void cleanup();
    
    VecHostItems m_vecHostItems;
};

};

#endif // #ifndef HostCfg_h_included
