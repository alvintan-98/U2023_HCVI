#ifndef CfgItemSV_h_included
#define CfgItemSV_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       CfgItemSV.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        13/6/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    GEM equipment configuration XML file 
//                  SV(Status Variables) section parser.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           13/6/2005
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

class CGEMAPI2_API CfgItemSV : public CfgItemVAR
{
public:

    /**
    * Constructor.
    *
    * @param    XMLNode reference to xmlNodePtr object, which represents 
    *           the current node in configuration file.
    *
    * @throws   CGEMErr exception.
    */
    CfgItemSV(const xmlNodePtr& XMLNode) throw (CGEMErr);
    
    /**
    * Destructor.
    */
    virtual ~CfgItemSV(void);

    /**
    * Gets the boolean flag, which represents that the Status Variable has
    * the Limits Monitoring capability.
    *
    * @return   boolean flag, which represents that the Status Variable has
    *           the Limits Monitoring capability.
    */
    bool isVarHasLimitCapability();

    /**
    * Gets the minimum boundary value for Limits Monitoring for the 
    * Status Variable.
    *
    * @return   minimum boundary value for Limits Monitoring for the, 
    *           Status Variable represented as CDataItem.
    */
    inline const CDataItem& getLimitsMin() const
    {
        return m_diLimitsMin;
    }

    /**
    * Gets the maximum boundary value for Limits Monitoring for the 
    * Status Variable.
    *
    * @return   maximum boundary value for Limits Monitoring for the 
    *           Status Variable, represented as CDataItem.
    */
    inline const CDataItem& getLimitsMax() const
    {
        return m_diLimitsMax;
    }

    /**
    * Gets the Collection Event name to be signaled, when the value of the 
    * Status Variable crosses any Limits Monitoring boundary.
    *
    * @return   the Collection Event name to be signaled, when the value  
    *           of the Status Variable crosses any Limits Monitoring boundary.
    */
    inline const char* getCELimit() const
    {
        return m_sCELimits.c_str();
    }

protected:

    void validate() throw (CGEMErr);

    CDataItem   m_diLimitsMin;
    CDataItem   m_diLimitsMax;
    std::string m_sCELimits;
};

};//namespace cgem

#endif // #ifndef CfgItemSV_h_included
