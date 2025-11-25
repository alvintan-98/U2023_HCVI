#ifndef DVCfgItem_h_included
#define DVCfgItem_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       DVCfgItem.h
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
//  Description:    GEM equipment configuration XML file DV(Data Variables) 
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

#include "VarCfgItem.h"

/**
* GEM equipment configuration XML file DV (Data Variable) section 
* parser.
*/
class DVCfgItem : public VarCfgItem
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
	DVCfgItem(xmlNodePtr& XMLNode) throw (CGEMErr);
    
    /**
    * Destructor
    */
	virtual ~DVCfgItem();

private:

    void validate(xmlNodePtr cur) throw (CGEMErr);
};

#endif // #ifndef DVCfgItem_h_included
