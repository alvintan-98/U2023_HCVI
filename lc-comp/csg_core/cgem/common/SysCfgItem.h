#ifndef SysCfgItem_h_included
#define SysCfgItem_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       SysCfgItem.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           7/4/2004
//
//  Author:         Armen Margaryan
//
//  Description:    SysCfgItem class represents host application configuration
//					data
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           7/4/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "TypeDef.h"
#include <string>
#include "libxml/parser.h"

/**
* Represents host application 'system' configuration data
*/
class SysCfgItem  
{
public:
	/**
    * Constructor
    *
    * @param XMLNode reference of xmlNodePtr object represents current
    * node in configuration file
    */
	SysCfgItem(xmlNodePtr& XMLNode);

	/**
    * Destructor
    */
	virtual ~SysCfgItem();

	/**
    * Gets max simultaneously running threads count
    *
    * @return number of threads, that can run simultaneously 
    */
    uint32 getMaxThreadCount() const 
    {return m_uiMaxThreadCount;}

	/**
    * Gets status of garbage collector usage(use or not)
    *
    * @return true if garbage collector should be used, false otherwise
    */
    bool getGarbageCollectorStatus() const 
    {return m_bUseGarbageCollector;}

    /**
    * Gets type of SECS message handlers (synchronous or asynchronous)
    *
    * @return true if synchronous processing is choosed, false otherwise
    */
    bool getMessageHandlersStatus() const 
    {return m_bUseSyncMessageHandlers;}

private:
	uint32 m_uiMaxThreadCount;
	bool m_bUseGarbageCollector;
    bool m_bUseSyncMessageHandlers;

};

#endif // #ifndef SysCfgItem_h_included
