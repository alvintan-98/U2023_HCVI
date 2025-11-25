#ifndef CfgItemDV_h_included
#define CfgItemDV_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       CfgItemDV.h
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
//                  DV(Data Variables) section parser.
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

class CCFGEQUIP_API CfgItemDV : public CfgItemVAR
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
    CfgItemDV(const xmlNodePtr& XMLNode) throw (CGEMErr);

    /**
    * Destructor.
    */
    virtual ~CfgItemDV(void);

protected:

    void validate() throw (CGEMErr);
};

}; //namespace cgem 

#endif // #ifndef CfgItemDV_h_included
