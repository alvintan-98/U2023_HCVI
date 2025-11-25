#ifndef ECCfgItem_h_included
#define ECCfgItem_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       ECCfgItem.h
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
//  Description:    GEM equipment configuration XML file EC(Equipment Constant) 
//					section parser.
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

#include "VarCfgItem.h"

/**
* GEM equipment configuration XML file EC (Equipment Constant) section 
* parser.
*/
class ECCfgItem :public VarCfgItem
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
	ECCfgItem(xmlNodePtr& XMLNode) throw (CGEMErr);

    /**
    * Destructor
    */    
	virtual ~ECCfgItem();

    /**
    * Gets the minimum value of an equipment constant.
    *
    * @return   minimum value of equipment constant, represented as CDataItem.
    */
    const CDataItem& getMinValue() const 
    {
        return m_diMinValue;
    }

    /**
    * Gets the maximum value of an equipment constant.
    *
    * @return   maximum value of equipment constant, represented as CDataItem.
    */
    const CDataItem& getMaxValue() const 
    {
        return m_diMaxValue;
    }

    /**
    * Gets the default value of an equipment constant.
    *
    * @return   default value of equipment constant, represented as CDataItem.
    */
    const CDataItem& getDefaultValue() const 
    {
        return m_diDefValue;
    }

    /**
    * Gets the variable value change notification flag of an equipment constant.
    *
    * @return   true if application should be notified about 
    *           variable value change, false otherwise.
    */
    bool getNotifyFlag() const
    {
        return m_bNotify;
    }

private:
    void validate(xmlNodePtr cur) throw (CGEMErr);
	
    CDataItem m_diDefValue;
    CDataItem m_diMinValue;
    CDataItem m_diMaxValue;
    bool m_bNotify;
};

#endif // #ifndef ECCfgItem_h_included

