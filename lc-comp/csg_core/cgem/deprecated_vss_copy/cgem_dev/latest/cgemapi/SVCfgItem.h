#ifndef SVCfgItem_h_included
#define SVCfgItem_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       SVCfgItem.h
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
//  Description:    GEM equipment configuration XML file SV(Status Variables) 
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
* GEM equipment configuration XML file SV (Status Variable) section 
* parser.
*/
class SVCfgItem : public VarCfgItem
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
	SVCfgItem(xmlNodePtr& XMLNode) throw (CGEMErr);
    
    /**
    * Destructor.
    */
	virtual ~SVCfgItem();
	
	/**
	* Gets the boolean flag, which represents that the Status Variable has
	* the Limits Monitoring capability.
	*
	* @return	boolean flag, which represents that the Status Variable has
	*			the Limits Monitoring capability.
	*/
    bool isVarHasLimitCapability();

	/**
    * Gets the minimum boundary value for Limits Monitoring for the 
	* Status Variable.
    *
    * @return   minimum boundary value for Limits Monitoring for the, 
	*			Status Variable represented as CDataItem.
    */
    const CDataItem& getLimitsMin() const
    {
        return m_diLimitsMin;
    }
    
	/**
    * Gets the maximum boundary value for Limits Monitoring for the 
	* Status Variable.
    *
    * @return   maximum boundary value for Limits Monitoring for the 
	*			Status Variable, represented as CDataItem.
    */
    const CDataItem& getLimitsMax() const
    {
        return m_diLimitsMax;
    }

	/**
    * Gets the Collection Event name to be signaled, when the value of the 
	* Status Variable crosses any Limits Monitoring boundary.
    *
    * @return   the Collection Event name to be signaled, when the value  
	*			of the Status Variable crosses any Limits Monitoring boundary.
    */
    const std::string& getCELimit() const
    {
        return m_CELimits;
    }

private:

    void validate(xmlNodePtr cur) throw (CGEMErr);

    CDataItem m_diLimitsMin;
    CDataItem m_diLimitsMax;
    std::string     m_CELimits;
};

#endif // #ifndef SVCfgItem_h_included
