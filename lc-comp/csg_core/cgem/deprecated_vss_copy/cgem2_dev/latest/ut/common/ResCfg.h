#ifndef ResCfg_h_included
#define ResCfg_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       ResCfg.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        10/11/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    .
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           10/11/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

//#include "DefFAH.h"
#include "ResCfgItem.h"

namespace cgem
{

typedef std::vector<ResCfgItem*> VecResItems;

/**
* Parses given XML configuration file, reads items, that are representing 
* configuration data and stores them internally for later use.
*/
class ResCfg  
{
public:
    
    /**
    * Constructor.
    */
    ResCfg();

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
    ResCfg(const char* pszConfigFile) throw (CGEMErr);
    
    /**
    * Destructor.
    */
    virtual ~ResCfg();

    /**
    * Gets ResCfgItem configuration items count.
    *
    * @return   The number of ResCfgItem configuration items.
    */
    unsigned long getResCfgCount() const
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
    void loadXML(const char* pszConfigFile) throw (CGEMErr);
    
    /**
    * Gets ResCfgItem configuration item with given ID.
    *
    * @param    ulID the ID of ResCfgItem configuration item to
    *           be retrieved.
    *
    * @return   pointer to ResCfgItem object, NULL if there is no
    *           configuration item exists.
    */
    ResCfgItem* getResCfgAt(unsigned long ulID) const;

    /**
    * Outputs ResCfgItem configuration items data to standard output.
    */
    void outputResCfg() const;

    
private:
    ResCfg& operator = (const ResCfg& other);
    ResCfg(const ResCfg& other);
    
    void cleanup();
    
    VecResItems m_vecItems;
};

};

#endif // #ifndef ResCfg_h_included
