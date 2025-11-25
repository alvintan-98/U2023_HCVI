#ifndef SMLCfgItem_h_included
#define SMLCfgItem_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       SMLCfgItem.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           3/5/2004
//
//  Author:         Armen Margaryan
//
//  Description:    SML messages XML configuration file SML message 
//                  section parser
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           3/5/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <string>
#include "libxml/parser.h"


/**
* SML messages XML configuration file SML message section parser
*/
class SMLCfgItem  
{
public:
    
    /**
    * Constructor
    *
    * @param    XMLNode reference of xmlNodePtr object represents current
    *           node in configuration file
    */
	SMLCfgItem(xmlNodePtr& XMLNode);
    
    /**
    * Destructor
    */
	virtual ~SMLCfgItem();

    /**
    * Gets SML message description (header)
    *
    * @return   zero terminated string represents SML message description (header)
    */
    const char* getSMLHeader() const {return m_sSMLMsgHeader.c_str();}

    /**
    * Gets SML message content
    *
    * @return   zero terminated string represents SML message content
    */
    const char* getSMLContent() const {return m_sSMLMsgContent.c_str();}

private:
    std::string m_sSMLMsgHeader;
    std::string m_sSMLMsgContent;

};

#endif // #ifndef SMLCfgItem_h_included
