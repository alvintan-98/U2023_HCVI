#ifndef CfgItemHSMS_h_included
#define CfgItemHSMS_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       CfgItemHSMS.h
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
//                  DEVICE section parser (HSMS driver configuration).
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

#include "cfgequip.h"
#include "libxml/parser.h"

namespace cgem
{

/**
* GEM equipment configuration XML file DEVICE section parser 
* (HSMS driver configuration).
*/
class CCFGEQUIP_API CfgItemHSMS  
{
public:

    /**
    * Constructor.
    *
    * @param    XMLNode reference of xmlNodePtr object represents current
    *           node in configuration file.
    *
    * @throws   CGEMErr exception.
    */
    CfgItemHSMS(const xmlNodePtr& XMLNode) throw (CGEMErr);

    /**
    * Destructor.
    */
    virtual ~CfgItemHSMS();

    /**
    * Gets ID of GEM equipment.
    *
    * @return   id of GEM equipment.
    */
    inline short getId() const 
    {
        return m_nId;
    }

    /**
    * Gets network port number of GEM equipment.
    *
    * @return   GEM equipment TCP/IP port number.
    */
    inline unsigned short getNetPort() const 
    {
        return m_unNetPort;
    }

    /**
    * Gets SECS2 message buffer size allocated by HSMS driver.
    *
    * @return   SECS2 message buffer size allocated by HSMS driver.
    */
    inline unsigned long getMsgBufferSize() const 
    {
        return m_ulBufSize;
    }

    /**
    * Gets SECS2 message buffers total count allocated by HSMS driver.
    *
    * @return   SECS2 message buffers total count allocated by HSMS driver.
    */
    inline unsigned long getMsgBufferCount() const 
    {
        return m_ulBufCount;
    }

    /**
    * Gets max number of messages in that can contain the spool file.
    *
    * @return   max number of messages in that can contain the spool file.
    */
    inline unsigned long getMaxSpooledCount() const 
    {
        return m_ulMaxSpooledCount;
    }

    /**
    * Gets HSMS driver's T3 timeout value.
    *
    * @return   HSMS driver's T3 timeout value.
    */
    inline unsigned long getT3() const 
    {
        return m_ulT3;
    }

    /**
    * Gets HSMS driver's T7 timeout value.
    *
    * @return   HSMS driver's T7 timeout value.
    */
    inline unsigned long getT7() const 
    {
        return m_ulT7;
    }

protected:

    void parseXMLNode(xmlNodePtr& XMLNode) throw (CGEMErr);

    short m_nId;
    unsigned short m_unNetPort;
    unsigned long m_ulBufSize;
    unsigned long m_ulBufCount;
    unsigned long m_ulMaxSpooledCount;
    unsigned long m_ulT3;
    unsigned long m_ulT7;
};

}//namespace cgem

#endif // #ifndef CfgItemHSMS_h_included