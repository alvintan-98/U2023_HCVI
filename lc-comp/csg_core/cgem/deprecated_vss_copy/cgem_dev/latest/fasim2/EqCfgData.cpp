// EqCfgData.cpp: implementation of the CEqCfgData class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "fasim2.h"
#include "EqCfgData.h"

#include <stdlib.h>

#include "strMisc.h"

#ifdef DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

#define MAX_DEVICE_COUNT        200
#define MAX_DEVICE_NAME_LEN     10

//////////////////////////////////////////////////////////////////////////
// CEqCfgData class

IMPLEMENT_SERIAL( CEqCfgData, CObject, 1)  //, VERSIONABLE_SCHEMA | 2 )

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CEqCfgData::CEqCfgData()
{

}

CEqCfgData::~CEqCfgData()
{

}

void CEqCfgData::SetData(INIT_H_E_DATA_PARAMS* pHEData)
{
    //    struct HOST_DATA{
    m_EqData.CA = pHEData->CA;              // Circuit assurance frequency
    m_EqData.T6 = pHEData->T6;              // Control transaction timeout
    m_EqData.T5 = pHEData->T5;              // Connect separation timeout
    strcpy(m_EqData.szServerAddr, pHEData->szServerAddr);

    // common data for both DEVICE_HOST and DEVICE_EQUIPMENT
    m_EqData.Port = pHEData->Port;      //  Port to listen or to connect.
    m_EqData.ID = pHEData->ID;          //  Device ID.
    
    m_EqData.init_data_vector_size =    //  Number of initial buffers.
        pHEData->init_data_vector_size; 
    
    m_EqData.init_data_buf_size =       //  Size of initial buffers.
        pHEData->init_data_buf_size;  

    m_EqData.T3 = pHEData->T3;          //  Reply timeout in seconds.
}

INIT_H_E_DATA_PARAMS* CEqCfgData::GetData(void)
{
    return &m_EqData;
}

//////////////////////////////////////////////////////////////////////////
//  
void CEqCfgData::Serialize(CArchive& ar)
{
    CObject::Serialize(ar);

    if (ar.IsStoring())
    {
        // TODO: add storing code here
        //  Storing in a binary file 
        {
            CFile* pFile = ar.GetFile();
            CString szFileName = pFile->GetFileName();
            int nPos = szFileName.Find(".");
            if (nPos >=0)
            {
                szFileName.MakeUpper();
                if ( (szFileName.Find(".INI", nPos) >= 0) ||
                     (szFileName.Find(".XML", nPos) >= 0) )
                {
                    return;
                }
            }
        }

        // HOST_DATA
        ar << m_EqData.CA;                      // Circuit assurance frequency
        ar << m_EqData.T6;                      // Control transaction timeout
        ar << m_EqData.T5;                      // Connect separation timeout

        // server address
        int nLen = strlen(m_EqData.szServerAddr);
        for (int i = 0; i <= nLen; i++)
            ar << m_EqData.szServerAddr[i];   

    // common data for both DEVICE_HOST and DEVICE_EQUIPMENT
        ar << m_EqData.Port;                    //  Port to listen or to connect.
        ar << m_EqData.ID;                      //  Device ID.
        ar << m_EqData.init_data_vector_size;   //  Number of initial buffers.
        ar << m_EqData.init_data_buf_size;      //  Size of initial buffers.
        ar << m_EqData.T3;                      //  Reply timeout in seconds.
    }
    else
    {
        {
            CFile* pFile = ar.GetFile();
            CString szFileName = pFile->GetFileName();
            int nPos = szFileName.Find(".");
            if (nPos >=0)
            {
                szFileName.MakeUpper();
                if (szFileName.Find(".INI", nPos) >= 0)
                {
                    ReadEquipmentData(pFile);
                    InitEqData();
                    return;
                }
                if (szFileName.Find(".XML", nPos) >= 0)
                {
                    return;
                }
            }
        }

        // HOST_DATA
        ar >> m_EqData.CA;                      // Circuit assurance frequency
        ar >> m_EqData.T6;                      // Control transaction timeout
        ar >> m_EqData.T5;                      // Connect separation timeout
        
        // server address
        int i = 0;
        do
        {
            ar >> m_EqData.szServerAddr[i];
        } while(m_EqData.szServerAddr[i++]);

    // common data for both DEVICE_HOST and DEVICE_EQUIPMENT
        ar >> m_EqData.Port;                    //  Port to listen or to connect.
        ar >> m_EqData.ID;                      //  Device ID.
        ar >> m_EqData.init_data_vector_size;   //  Number of initial buffers.
        ar >> m_EqData.init_data_buf_size;      //  Size of initial buffers.
        ar >> m_EqData.T3;                      //  Reply timeout in seconds.

        InitEqData();
    }
}


//////////////////////////////////////////////////////////////////////////
//  Get Configuration data from .INI-type file.
/**
* Get Configuration data from .INI-type file.
* @param pCfgFile A pointer to INI-type file.
*/
void CEqCfgData::ReadEquipmentData(CFile* pCfgFile)
{
    CString szCfgFileName = pCfgFile->GetFileName();
    CString szCfgFilePath = pCfgFile->GetFilePath();
    int nLen = szCfgFileName.GetLength();
    const char* pszConf = (LPCTSTR)szCfgFilePath;//szCfgFileName.GetBuffer(nLen);

    char* sections = new char[MAX_DEVICE_COUNT * MAX_DEVICE_NAME_LEN];
    DWORD dwGet = 
    GetPrivateProfileSectionNames(sections,
                    (MAX_DEVICE_COUNT * MAX_DEVICE_NAME_LEN) - 1, pszConf);
    
    char* psect = sections;
    {
        //HSMS driver settings
        m_EqData.ID = GetPrivateProfileInt(psect, "ID", 0, pszConf);
                    GetPrivateProfileString(psect, "netaddr", "127.0.0.1", 
                                m_EqData.szServerAddr, 256, pszConf);
        m_EqData.Port = GetPrivateProfileInt(psect, "Port", 0, pszConf);
        
        m_EqData.init_data_buf_size = 
                    GetPrivateProfileInt(psect, "buf_size", 0, pszConf);
        m_EqData.init_data_vector_size    = 
                    GetPrivateProfileInt(psect, "vector_size", 0, pszConf);

        m_EqData.T3   = GetPrivateProfileInt(psect, "T3", 0, pszConf);
        m_EqData.T5   = GetPrivateProfileInt(psect, "T5", 0, pszConf);
        m_EqData.T6   = GetPrivateProfileInt(psect, "T6", 0, pszConf);
        m_EqData.CA   = GetPrivateProfileInt(psect, "CA", 0, pszConf);
    }
    delete sections;
}


void CEqCfgData::WriteEquipmentData(const char* pCfgFileName)
{
    CString szSectionName("DEVICE");

	BOOL bRet = WritePrivateProfileString(szSectionName, 
                    "ID", m_EqData.m_sDeviceID.c_str(), pCfgFileName);

    DWORD dwError = GetLastError(); //ERROR_SHARING_VIOLATION , ERROR_ALREADY_EXISTS) 
    {
    LPVOID lpMsgBuf;
    FormatMessage( 
        FORMAT_MESSAGE_ALLOCATE_BUFFER | 
        FORMAT_MESSAGE_FROM_SYSTEM,//| FORMAT_MESSAGE_IGNORE_INSERTS,
        NULL,
        dwError,        //GetLastError(),
        MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), // Default language
        (LPTSTR) &lpMsgBuf,
        0,
        NULL 
    );
    // Process any inserts in lpMsgBuf.
    // ...
    // Display the string.
    //MessageBox( NULL, (LPCTSTR)lpMsgBuf, "Error", MB_OK | MB_ICONINFORMATION );
    // Free the buffer.
    LocalFree( lpMsgBuf );
    }

	bRet = WritePrivateProfileString(szSectionName, 
                    "netaddr", m_EqData.m_sNetAddress.c_str(), pCfgFileName);
    bRet = WritePrivateProfileString(szSectionName, 
                    "Port", m_EqData.m_sNetPort.c_str(), pCfgFileName);
    bRet = WritePrivateProfileString(szSectionName, 
                    "buf_size", m_EqData.m_sBufSize.c_str(), pCfgFileName);
    bRet = WritePrivateProfileString(szSectionName, 
                    "vector_size", m_EqData.m_sBufVectorSize.c_str(), pCfgFileName);
    bRet = WritePrivateProfileString(szSectionName, 
                    "T3", m_EqData.m_sT3.c_str(), pCfgFileName);
    bRet = WritePrivateProfileString(szSectionName, 
                    "T5", m_EqData.m_sT5.c_str(), pCfgFileName);
    bRet = WritePrivateProfileString(szSectionName, 
                    "T6", m_EqData.m_sT6.c_str(), pCfgFileName);
    bRet = WritePrivateProfileString(szSectionName, 
                    "CA", m_EqData.m_sCA.c_str(), pCfgFileName);
}

void  CEqCfgData::InitEqData()//INIT_H_E_DATA_PARAMS* m_EqData)
{
    format(m_EqData.m_sDeviceID, "%d", m_EqData.ID);
    format(m_EqData.m_sNetAddress, "%s", m_EqData.szServerAddr);
    format(m_EqData.m_sNetPort, "%hu", m_EqData.Port);
    format(m_EqData.m_sBufSize, "%u", m_EqData.init_data_buf_size);
    format(m_EqData.m_sBufVectorSize, "%u", m_EqData.init_data_vector_size);
    format(m_EqData.m_sT3, "%u", m_EqData.T3);
    format(m_EqData.m_sT5, "%u", m_EqData.T5);
    format(m_EqData.m_sT6, "%u", m_EqData.T6);
    format(m_EqData.m_sCA, "%u", m_EqData.CA);

    SetEqName();
}
   
int  CEqCfgData::GetEqIndex(void)
{
    return m_nEqIndex;
}

void CEqCfgData::SetEqIndex(int nEqIndex)
{
    m_nEqIndex = nEqIndex;
}

void CEqCfgData::SetEqName()
{
    format(m_sEqName, "Equipment %s (%d)",
            m_EqData.szServerAddr, m_EqData.Port);
}

const char* CEqCfgData::GetEqName()
{
    return m_sEqName.c_str();
}


/**
* Gets ID of CEqCfgData object
*
* @return ID of CEqCfgData object
*/
UINT CEqCfgData::GetID() const 
{
    return m_EqData.ID;
}

const char* CEqCfgData::GetIDStr() const 
{
    return m_EqData.m_sDeviceID.c_str();
}

/**
* Sets ID of CEqCfgData object
*
* @param ID of CEqCfgData object
*/
void CEqCfgData::SetID(UINT anID)
{
    m_EqData.ID = anID;
    format(m_EqData.m_sDeviceID, "%d", anID);
}

void CEqCfgData::SetID(const char* pszDeviceID)
{
    sscanf(pszDeviceID, "%hd", &m_EqData.ID);
    format(m_EqData.m_sDeviceID, "%s", pszDeviceID);
}

/**
* Gets network address of GEM equipment
*
* @return zero terminated string represents equipment's TCP/IP address
*/
const char* CEqCfgData::GetNetAddress() const
{
    //return m_EqData.szServerAddr;
    return m_EqData.m_sNetAddress.c_str();
}


/**
* Sets network address of GEM equipment
*
* @param zero terminated string represents equipment's TCP/IP address.
*/
void CEqCfgData::SetNetAddress(const char* pAddress)
{
    strcpy(m_EqData.szServerAddr, pAddress);
    format(m_EqData.m_sNetAddress, "%s", pAddress);
}

/**
* Gets network port number of GEM equipment.
*
* @return   GEM equipment TCP/IP port number.
*/
unsigned short CEqCfgData::GetNetPort() const 
{
    return m_EqData.Port;
}

const char* CEqCfgData::GetNetPortStr() const
{
    return m_EqData.m_sNetPort.c_str();
}


/**
* Sets network port number of GEM equipment
*
* @param GEM equipment TCP/IP port number
*/
void CEqCfgData::SetNetPort(unsigned short usPort)
{
    m_EqData.Port = usPort;
    format(m_EqData.m_sNetPort, "%hu", usPort);
}

void CEqCfgData::SetNetPort(const char* pszPort)
{
    sscanf(pszPort, "%u", &m_EqData.Port);
    format(m_EqData.m_sNetPort, "%s", pszPort);
}


/**
* Gets SECS2 message buffer size allocated by HSMS driver
*
* @return SECS2 message buffer size allocated by HSMS driver
*/
UINT CEqCfgData::GetSECSMsgBufferSize() const 
{
    return m_EqData.init_data_buf_size;
}

const char* CEqCfgData::GetSECSMsgBufferSizeStr() const
{
    return m_EqData.m_sBufSize.c_str();
}


/**
* Sets SECS2 message buffer size allocated by HSMS driver
*
* @param SECS2 message buffer size allocated by HSMS driver
*/
void CEqCfgData::SetSECSMsgBufferSize(UINT uiBufSize)
{
    m_EqData.init_data_buf_size = uiBufSize;
    format(m_EqData.m_sBufSize, "%u", uiBufSize);
}

void CEqCfgData::SetSECSMsgBufferSize(const char* pszBufSize)
{
    format(m_EqData.m_sBufSize, "%s", pszBufSize);
    sscanf(pszBufSize, "%u", &m_EqData.init_data_buf_size);
}


/**
* Gets SECS2 message buffers total count allocated by HSMS driver
*
* @return SECS2 message buffers total count allocated by HSMS driver
*/
UINT CEqCfgData::GetSECSMsgBufferCount() const 
{
    return m_EqData.init_data_vector_size;
}

const char* CEqCfgData::GetSECSMsgBufferCountStr() const 
{
    return m_EqData.m_sBufVectorSize.c_str();
}

/**
* Sets SECS2 message buffers total count allocated by HSMS driver
*
* @param SECS2 message buffers total count allocated by HSMS driver
*/
void CEqCfgData::SetSECSMsgBufferCount(UINT uiVecSize)
{
    m_EqData.init_data_vector_size = uiVecSize;
    format(m_EqData.m_sBufVectorSize, "%u", uiVecSize);
}

void CEqCfgData::SetSECSMsgBufferCount(const char* pszVecSize)
{
    format(m_EqData.m_sBufVectorSize, "%s", pszVecSize);
    sscanf(pszVecSize, "%u", &m_EqData.init_data_vector_size);
}


/**
* Gets HSMS driver's T3 timeout value
*
* @return HSMS driver's T3 timeout value
*/
UINT CEqCfgData::GetT3Value() const 
{
    return m_EqData.T3;
}

const char* CEqCfgData::GetT3ValueStr() const
{
    return m_EqData.m_sT3.c_str();
}

/**
* Sets HSMS driver's T3 timeout value
*
* @param HSMS driver's T3 timeout value
*/
void CEqCfgData::SetT3Value(UINT uiT3)
{
    m_EqData.T3 = uiT3;
    format(m_EqData.m_sT3, "%u", uiT3);
}

void CEqCfgData::SetT3Value(const char* pszT3)
{
    format(m_EqData.m_sT3, "%s", pszT3);
    sscanf(pszT3, "%u", &m_EqData.T3);
}

/**
* Gets HSMS driver's T5 timeout value
*
* @return HSMS driver's T5 timeout value
*/
UINT CEqCfgData::GetT5Value() const 
{
    return m_EqData.T5;
}

const char* CEqCfgData::GetT5ValueStr() const
{
    return m_EqData.m_sT5.c_str();
}

/**
* Sets HSMS driver's T5 timeout value
*
* @param HSMS driver's T5 timeout value.
*/
void CEqCfgData::SetT5Value(UINT uiT5)
{
    m_EqData.T5 = uiT5;
    format(m_EqData.m_sT5, "%u", uiT5);
}

void CEqCfgData::SetT5Value(const char* pszT5)
{
    format(m_EqData.m_sT5, "%s", pszT5);
    sscanf(pszT5, "%u", &m_EqData.T5);
}


/**
* Gets HSMS driver's T6 timeout value
*
* @return   HSMS driver's T6 timeout value
*/
UINT CEqCfgData::GetT6Value() const
{
    return m_EqData.T6;
}

const char* CEqCfgData::GetT6ValueStr() const
{
    return m_EqData.m_sT6.c_str();
}

/**
* Sets HSMS driver's T6 timeout value
*
* @param HSMS driver's T6 timeout value
*/
void CEqCfgData::SetT6Value(UINT uiT6)
{
    m_EqData.T6 = uiT6;
    format(m_EqData.m_sT6, "%u", uiT6);
}

void CEqCfgData::SetT6Value(const char* pszT6)
{
    format(m_EqData.m_sT6, "%s", pszT6);
    sscanf(pszT6, "%u", &m_EqData.T6);
}


/**
* Gets HSMS driver's CA timeout value
*
* @return   HSMS driver's CA timeout value
*/
UINT CEqCfgData::GetCAValue() const
{
    return m_EqData.CA;
}

const char* CEqCfgData::GetCAValueStr() const
{
    return m_EqData.m_sCA.c_str();
}


/**
* Sets HSMS driver's CA timeout value
*
* @param HSMS driver's CA timeout value
*/
void CEqCfgData::SetCAValue(UINT uiCA)
{
    m_EqData.CA = uiCA;
    format(m_EqData.m_sCA, "%u", uiCA);
}

void CEqCfgData::SetCAValue(const char* pszCA)
{
    format(m_EqData.m_sCA, "%s", pszCA);
    sscanf(pszCA, "%u", &m_EqData.CA);
}



//////////////////////////////////////////////////////////////////////////

int CEqCfgData::Compare(CEqCfgData* pEqCfgData)
{
    if (m_EqData.ID != pEqCfgData->m_EqData.ID)
        return 1;
    if ( strcmp(m_EqData.szServerAddr, pEqCfgData->m_EqData.szServerAddr) )
        return 2;
    if ( m_EqData.Port != pEqCfgData->m_EqData.Port)
        return 3;
    return 0;
}

