#ifndef CfgItemEC_h_included
#define CfgItemEC_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       CfgItemEC.h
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
//                  EC(Equipment Constant) section parser.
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

class CCFGEQUIP_API CfgItemEC : public CfgItemVAR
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
    CfgItemEC(const xmlNodePtr& XMLNode) throw (CGEMErr);

    /**
    * Destructor.
    */
    virtual ~CfgItemEC(void);

    /**
    * Gets the minimum value of an equipment constant.
    *
    * @return   minimum value of equipment constant, represented as CDataItem.
    */
    inline const CDataItem& getMinValue() const 
    {
        return m_diMinValue;
    }

    /**
    * Gets the maximum value of an equipment constant.
    *
    * @return   maximum value of equipment constant, represented as CDataItem.
    */
    inline const CDataItem& getMaxValue() const 
    {
        return m_diMaxValue;
    }

    /**
    * Gets the default value of an equipment constant.
    *
    * @return   default value of equipment constant, represented as CDataItem.
    */
    inline const CDataItem& getDefaultValue() const 
    {
        return m_diDefValue;
    }

    /**
    * Gets the variable value change notification flag of an equipment 
    * constant.
    *
    * @return   true if application should be notified about 
    *           variable value change, false otherwise.
    */
   /* inline bool getNotifyFlag() const
    {
        return m_bNotify;
    }*/

protected:

    void validate() throw (CGEMErr);

    CDataItem   m_diDefValue;
    CDataItem   m_diMinValue;
    CDataItem   m_diMaxValue;
    //bool        m_bNotify;
};

}; //namespace cgem

#endif // #ifndef CfgItemEC_h_included