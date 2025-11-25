#ifndef HostCfgItem_h_included
#define HostCfgItem_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       HostCfgItem.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        12/12/2004 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    HostCfgItem class represents host application configuration
//                  data.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           12/12/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "DefFAH.h"
#include "libxml/parser.h"



namespace fah
{

const char szITEM_ROOT[]            = "FAHCONF";
const char szITEM_HOST_DATA[]       = "HostData";
const char szPROP_DEVICE_ID[]       = "EqDeviceID";
const char szPROP_NET_ADDR[]        = "EqNetAddress";
const char szPROP_NET_PORT[]        = "EqNetPort";
const char szPROP_MSGBUF_SIZE[]     = "MsgBufferSize";
const char szPROP_MSGBUF_COUNT[]    = "MsgBuffersCount";
const char szPROP_T3[]              = "T3";
const char szPROP_T5[]              = "T5";
const char szPROP_T6[]              = "T6";
const char szPROP_CA[]              = "CA";

struct FAHAPI_API HostCfgParam
{
    const char* pszDeviceID;
    const char* pszNetAddress;
    const char* pszNetPort;
    const char* pszMsgBufSize;
    const char* pszMsgBufCount;   
    const char* pszT3;   
    const char* pszT5;   
    const char* pszT6;   
    const char* pszCA;   
    
    HostCfgParam()
    {
        pszDeviceID = NULL;
        pszNetAddress = NULL;
        pszNetPort = NULL;
        pszMsgBufSize = NULL;
        pszMsgBufCount = NULL;
        pszT3 = NULL;
        pszT5 = NULL;
        pszT6 = NULL;
        pszCA = NULL;
    }
};

/**
* Reads and keeps information about HostData configuration item.
*/
class FAHAPI_API HostCfgItem  
{
public:
    
    /**
    * Constructor.
    */
    HostCfgItem(const HostCfgParam& HostParam);

    /**
    * Constructor.
    *
    * @param    XMLNode reference to xmlNodePtr object, which represents the 
    *           current node in configuration file.
    *
    * @throws   FAHErr exception if configuration data is invalid.
    */
    HostCfgItem(const xmlNodePtr& XMLNode) throw (FAHErr);

    /**
    * Constructor. Loads configuration file, parses its content and 
    * stores configuration data internally.
    *
    * @param    pszConfigFile pointer to zero terminated string, which 
    *           represents configuration file full name.
    *
    * @throws   FAHErr exception if configuration file content is 
    *           invalid.
    */
    HostCfgItem(const char* pszConfigFile) throw (FAHErr);

    /**
    * Saves the host configuration data in XML file.
    *
    * @param    pszXMLFileName pointer to zero terminated string, which 
    *           represents the XML file's full name.
    *
    * @throws   FAHErr exception if configuration file content is 
    *           invalid.
    */
    void saveAsXML(const char* pszXMLFileName) throw (FAHErr);
    
    void getXMLAsString(std::string& sXMLContent) throw (FAHErr);
    
    /**
    * Destructor.
    */
    virtual ~HostCfgItem(){;}
    
    /**
    * Gets ID of HostCfgItem object.
    *
    * @return   ID of HostCfgItem object.
    */
    short getId() const 
    {
        return m_nId;
    }

    /**
    * Gets network address of GEM equipment to which the HSMS link should
    * be established.
    *
    * @return   zero terminated string, which represents 
    *           equipment's TCP/IP address.
    */
    const char* getNetAddress() const 
    {
        return m_sNetAddress.c_str();
    }

    /**
    * Gets network port number of GEM equipment to which the HSMS link should
    * be established.
    *
    * @return   GEM equipment TCP/IP port number.
    */
    unsigned short getNetPort() const 
    {
        return m_nNetPort;
    }

    /**
    * Gets TCP/IP port number(string representation) of GEM equipment to 
    * which the HSMS link should be established.
    *
    * @return   zero terminated string, which represents GEM equipment's 
    *           TCP/IP port number.
    */
    const char* getNetPortStr() const 
    {
        return m_sNetPort.c_str();
    }

    /**
    * Gets SECSII message buffer size, allocated by HSMS driver.
    *
    * @return   SECSII message buffer size, allocated by HSMS driver.
    */
    unsigned long getSECSMsgBufferSize() const 
    {
        return m_ulBufSize;
    }

    /**
    * Gets SECSII message buffers total count, allocated by HSMS driver.
    *
    * @return   SECSII message buffers total count, allocated by HSMS driver.
    */
    unsigned long getSECSMsgBufferCount() const 
    {
        return m_ulBufVectorSize;
    }

    /**
    * Gets HSMS driver's T3 timeout value.
    *
    * @return   HSMS driver's T3 timeout value.
    */
    unsigned long getT3Value() const 
    {
        return m_ulT3;
    }

    /**
    * Gets HSMS driver's T5 timeout value.
    *
    * @return   HSMS driver's T5 timeout value.
    */
    unsigned long getT5Value() const 
    {
        return m_ulT5;
    }

    /**
    * Gets HSMS driver's T6 timeout value.
    *
    * @return   HSMS driver's T6 timeout value.
    */
    unsigned long getT6Value() const 
    {
        return m_ulT6;
    }

    /**
    * Gets HSMS driver's CA timeout value.
    *
    * @return   HSMS driver's CA timeout value.
    */
    unsigned long getCAValue() const 
    {
        return m_ulCA;
    }

    /**
    * Wether the given IP address string is valid.
    *
    * @param    sIPAddress reference to std::string, which represents
    *           the IP address, that should be validated.
    *
    * @return   true if IP address is valid, false otherwise.
    */
    static bool isIPAddressValid(const std::string& sIPAddress);

    /**
    * Gets device description string.
    *
    * @return   std::string reference, which represents the 
    *           device description in the IP:PORT:DEVICEID format.
    */
    const std::string& getDesc() const
    {
        return m_sDescStr;
    }

private:
    
    xmlDocPtr createXML() throw (FAHErr);
    void loadXML(const char* pszConfigFile) throw (FAHErr);
    void parseContent(const xmlNodePtr& XMLNode) throw (FAHErr);

    static short strToDeviceID(const char* pszData) throw (FAHErr);
    static const char* strToNetAddress(const char* pszData) throw (FAHErr);
    static unsigned short strToNetPort(const char* pszData) throw (FAHErr);
    static unsigned long strToMsgBufSize(const char* pszData) throw (FAHErr);
    static unsigned long strToMsgBufCount(const char* pszData) throw (FAHErr);
    static unsigned long strToT3(const char* pszData) throw (FAHErr);
    static unsigned long strToT5(const char* pszData) throw (FAHErr);
    static unsigned long strToT6(const char* pszData) throw (FAHErr);
    static unsigned long strToCA(const char* pszData) throw (FAHErr);


    short m_nId;
    std::string m_sId;

    unsigned short m_nNetPort;
    std::string m_sNetPort;
    
    std::string m_sNetAddress;
        
    unsigned long m_ulBufSize;
    std::string m_sBufSize;

    unsigned long m_ulBufVectorSize;
    std::string m_sBufVectorSize;

    unsigned long m_ulT3;
    std::string m_sT3;

    unsigned long m_ulT5;
    std::string m_sT5;

    unsigned long m_ulT6;
    std::string m_sT6;

    unsigned long m_ulCA;
    std::string m_sCA;

    std::string m_sDescStr;
};

};

#endif // #ifndef HostCfgItem_h_included
