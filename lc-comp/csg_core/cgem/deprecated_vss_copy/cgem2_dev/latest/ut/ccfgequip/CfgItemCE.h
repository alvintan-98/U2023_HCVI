#ifndef CfgItemCE_h_included
#define CfgItemCE_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       CfgItemCE.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        14/6/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    GEM equipment configuration XML file   
//                  CE(Collection Event) section parser.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           14/6/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "CfgItemVAR.h"

namespace cgem
{

class CCFGEQUIP_API CfgItemCE
{
public:

    /**
    * Constructor.
    *
    * @param    XMLNode reference to xmlNodePtr object, which represents the 
    *           current node in configuration file.
    *
    * @throws   CGEMErr exception.
    */
    CfgItemCE(xmlNodePtr& XMLNode) throw (CGEMErr);

    /**
    * Destructor.
    */
    virtual ~CfgItemCE();

    /**
    * Gets the ID of Collection Event.
    *
    * @return   an unsigned integer, which represents the ID of 
    *           Collection Event.
    */
    inline VID getID() const 
    {
        return m_ID;
    }

    /**
    * Gets the name of Collection Event.
    *
    * @return   zero terminated string, which represents the 
    *           name of Collection Event.
    */
    inline const char* getName() const 
    {
        return m_sName.c_str();
    }

    /**
    * Gets the built type of Collection Event.
    *
    * @return   eVarBuilt access type.
    */
  /*  inline eVarBuilt getBuiltType() const 
    {
        return m_BuiltType;
    }
*/
    /**
    * Gets the enable status (enable/disable) of Collection Event. 
    * If the collection event is enabled, the S6F11 will be sent when 
    * Collection Event condition is occurred.
    *
    * @return   true if Collection Event is enabled, false otherwise.
    */
    inline bool getEnableStatus() const
    {
        return m_bIsEnabled;
    }

    /**
    * Sets the enable status (enable/disable) of Collection Event. 
    * If the collection event is enabled, the S6F11 will be sent when 
    * collection event condition is occurred.
    *
    * @param    bEnable true if Collection Event should be enabled, 
    *           false otherwise.
    */
    inline void setEnableStatus(bool bEnable)
    {
        m_bIsEnabled = bEnable;
    }

private:
    VID             m_ID;    
    std::string     m_sName;
  //  eVarBuilt       m_BuiltType;
    bool            m_bIsEnabled;
};

}; //namespace cgem

#endif // #ifndef CfgItemCE_h_included
