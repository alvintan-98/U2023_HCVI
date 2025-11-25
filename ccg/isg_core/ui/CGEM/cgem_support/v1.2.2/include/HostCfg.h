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

#include "DefFAH.h"
#include "HostCfgItem.h"

namespace fah
{

typedef std::vector<HostCfgItem*> VecHostItems;

/**
* Parses given XML configuration file, reads items, that are representing 
* configuration data and stores them internally for later use.
*/
class FAHAPI_API HostCfg  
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
    * @throws   FAHErr exception if configuration file content is 
    *           invalid.
    */
    HostCfg(const char* pszConfigFile) throw (FAHErr);
    
    /**
    * Destructor.
    */
    virtual ~HostCfg();

    /**
    * Gets HostCfgItem configuration items count.
    *
    * @return   The number of HostCfgItem configuration items.
    */
    unsigned long getHostCfgCount() const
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
    * @throws   FAHErr exception if configuration file content is 
    *           invalid.
    */
    void loadXML(const char* pszConfigFile) throw (FAHErr);
    
    /**
    * Gets HostCfgItem configuration item with given ID.
    *
    * @param    ulID the ID of HostCfgItem configuration item to
    *           be retrieved.
    *
    * @return   pointer to HostCfgItem object, NULL if there is no
    *           configuration item exists.
    */
    HostCfgItem* getHostCfgAt(unsigned long ulID) const;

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
