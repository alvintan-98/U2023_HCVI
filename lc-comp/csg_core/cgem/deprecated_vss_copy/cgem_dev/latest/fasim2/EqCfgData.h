// EqCfgData.h: interface for the CEqCfgData class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_EQCFGDATA_H__B560FF87_BB3D_4AF0_AFE0_83E96E45FE78__INCLUDED_)
#define AFX_EQCFGDATA_H__B560FF87_BB3D_4AF0_AFE0_83E96E45FE78__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

struct INIT_H_E_DATA_PARAMS
    {
//    struct HOST_DATA{
        UINT CA;                    // Circuit assurance frequency
std::string m_sCA;

        UINT T6;                    // Control transaction timeout
std::string m_sT6;

        UINT T5;                    // Connect separation timeout
std::string m_sT5;

        char szServerAddr[256];     // server address
std::string m_sNetAddress;        

// common data for both DEVICE_HOST and DEVICE_EQUIPMENT
        
/**
*  Indicates the current device type: DEVICE_HOST or DEVICE_EQUIPMENT.
*/  
        //DEVICE_TYPE device_type;
/**
*  Port to listen or to connect.
*/  
        unsigned short Port;
std::string m_sNetPort;

/**
*  Device ID.
*/
        short ID;
std::string m_sDeviceID;

/**
*  Number of initial buffers.
*/
        UINT init_data_vector_size;
std::string m_sBufVectorSize;

/**
*  Size of initial buffers.
*/
        UINT init_data_buf_size;
std::string m_sBufSize;

/**
*  Reply timeout in seconds.
*/
        UINT T3;
std::string m_sT3;
    };


class CEqCfgData : public CObject  
{
public:
    CWnd*               m_pWnd;
    bool            m_bCorrect;

private:
    int                     m_nEqIndex;
    std::string             m_sEqName;
    INIT_H_E_DATA_PARAMS    m_EqData;
    
public:
	CEqCfgData();
	virtual ~CEqCfgData();

    virtual void Serialize(CArchive& ar);

private:
    //    INIT_H_E_DATA_PARAMS* GetHEDataPrms();
    void SetData(INIT_H_E_DATA_PARAMS* pHEData);
    INIT_H_E_DATA_PARAMS* GetData(void);

public:
    void SetEqIndex(int nEqIndex);
    int  GetEqIndex(void);

    void CEqCfgData::SetEqName(void);

    const char* CEqCfgData::GetEqName(void);



/**
* Gets ID of CEqCfgData object
*
* @return ID of CEqCfgData object
*/
UINT GetID() const;

const char* GetIDStr() const;

//static const char* GetIDStr(short DeviceId);

/**
* Sets ID of CEqCfgData object
*
* @param ID of CEqCfgData object
*/
void SetID(UINT anID);

void SetID(const char* pszDeviceID);

/**
* Gets network address of GEM equipment
*
* @return   zero terminated string represents equipment's TCP/IP address
*/
const char* GetNetAddress() const;

/**
* Sets network address of GEM equipment
*
* @param zero terminated string represents equipment's TCP/IP address.
*/
void SetNetAddress(const char* pAddress);

/**
* Gets network port number of GEM equipment
*
* @return   GEM equipment TCP/IP port number
*/
unsigned short GetNetPort() const;

const char* GetNetPortStr() const;

/**
* Sets network port number of GEM equipment
*
* @param GEM equipment TCP/IP port number
*/
void SetNetPort(unsigned short usPort);

void SetNetPort(const char* pszPort);

/**
* Gets SECS2 message buffer size allocated by HSMS driver
*
* @return SECS2 message buffer size allocated by HSMS driver
*/
UINT GetSECSMsgBufferSize() const;

const char* CEqCfgData::GetSECSMsgBufferSizeStr() const;

/**
* Sets SECS2 message buffer size allocated by HSMS driver
*
* @param SECS2 message buffer size allocated by HSMS driver
*/
void SetSECSMsgBufferSize(UINT uiBufSize);

void SetSECSMsgBufferSize(const char* pszBufSize);

/**
* Gets SECS2 message buffers total count allocated by HSMS driver
*
* @return SECS2 message buffers total count allocated by HSMS driver
*/
UINT GetSECSMsgBufferCount() const;

const char* GetSECSMsgBufferCountStr() const;

/**
* Sets SECS2 message buffers total count allocated by HSMS driver
*
* @param SECS2 message buffers total count allocated by HSMS driver
*/
void SetSECSMsgBufferCount(UINT uiVecSize);

void SetSECSMsgBufferCount(const char* pszVecSize);

/**
* Gets HSMS driver's T3 timeout value
*
* @return HSMS driver's T3 timeout value
*/
UINT GetT3Value() const;

const char* GetT3ValueStr() const;

/**
* Sets HSMS driver's T3 timeout value
*
* @param HSMS driver's T3 timeout value
*/
void SetT3Value(UINT uiT3);

void SetT3Value(const char* pszT3);

/**
* Gets HSMS driver's T5 timeout value
*
* @return   HSMS driver's T5 timeout value
*/
UINT GetT5Value() const;

const char* GetT5ValueStr() const;

/**
* Sets HSMS driver's T5 timeout value
*
* @param HSMS driver's T5 timeout value.
*/
void SetT5Value(UINT uiT5);

void SetT5Value(const char* pszT5);

/**
* Gets HSMS driver's T6 timeout value
*
* @return   HSMS driver's T6 timeout value
*/
UINT GetT6Value() const;

const char* GetT6ValueStr() const;

/**
* Sets HSMS driver's T6 timeout value
*
* @param HSMS driver's T6 timeout value
*/
void SetT6Value(UINT uiT6);

void SetT6Value(const char* pszT6);

/**
* Gets HSMS driver's CA timeout value
*
* @return   HSMS driver's CA timeout value
*/
UINT GetCAValue() const;

const char* GetCAValueStr() const;

/**
* Sets HSMS driver's CA timeout value
*
* @param HSMS driver's CA timeout value
*/
void SetCAValue(UINT uiCA);

void SetCAValue(const char* pszCA);


//  Operations   

/**
* Compares this CEqCfgData object with another equipment using 
* the device ID, IP address and Port.
*
* @param The other equipment used for comparison.
*
* @return Zero if the equipments are identical,
* 1, 2 or 3 if their device IDs, IP addresses or Port numbers are different,
*
*/
    int Compare(CEqCfgData* pEqCfgData);

    void WriteEquipmentData(const char* pCfgFileName);

private:
    void ReadEquipmentData(CFile* pCfgFile);

    void  InitEqData();

// Implementation
protected:
    DECLARE_SERIAL(CEqCfgData)
};

#endif // !defined(AFX_EQCFGDATA_H__B560FF87_BB3D_4AF0_AFE0_83E96E45FE78__INCLUDED_)
