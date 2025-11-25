#ifndef CECfgItem_h_included
#define CECfgItem_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       CECfgItem.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           21/5/2004
//
//  Author:         Armen Margaryan
//
//  Description:    GEM equipment configuration XML file  CE(Collection Event) 
//					section parser
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           21/5/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <string>

#include "libxml/parser.h"

#include "CGEMErr.h"
#include "strMisc.h"
#include "TypeDef.h"
#include "VarHelper.h"

/**
* GEM equipment configuration XML file CE(Collection Event) section parser
*/
class CECfgItem  
{
public:
    
    /**
    * Constructor.
    *
    * @param    XMLNode reference to xmlNodePtr object, which represents the current
    *           node in configuration file.
    *
    * @throws   CGEMErr exception.
    */
	CECfgItem(xmlNodePtr& XMLNode) throw (CGEMErr);

    /**
    * Destructor.
    */
	virtual ~CECfgItem();

    /**
    * Gets the ID of Collection Event.
    *
    * @return   an unsigned integer, which represents the ID of Collection Event.
    */
    VID getID() const 
    {
        return m_ID;
    }

    /**
    * Gets the name of Collection Event.
    *
    * @return   zero terminated string, which represents the 
    *           name of Collection Event.
    */
    const char* getName() const 
    {
        return m_sName.c_str();
    }

    /**
    * Gets the built type of Collection Event.
    *
    * @return   eVarBuilt access type.
    */
    eVarBuilt getBuiltType() const 
    {
        return m_BuiltType;
    }

    /**
    * Gets the enable status (enable/disable) of Collection Event . 
    * If the collection event is enabled, the S6F11 will be sent when 
    * Collection Event condition is occured.
    *
    * @return   true if Collection Event is enabled, false otherwise.
    */
    bool getEnableStatus() const
    {
        return m_bIsEnabled;
    }

    /**
    * Sets the enable status (enable/disable) of Collection Event. 
    * If the collection event is enabled, the S6F11 will be sent when 
    * collection event condition is occured.
    *
    * @param    bEnable true if Collection Event should be enabled, 
	*			false otherwise.
    */
    void setEnableStatus(bool bEnable)
    {
        m_bIsEnabled = bEnable;
    }

private:
    VID             m_ID;    
    std::string     m_sName;
    eVarBuilt       m_BuiltType;
    bool            m_bIsEnabled;
};

#endif // #ifndef CECfgItem_h_included
