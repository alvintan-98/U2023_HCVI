//*****************************************************************************
//
//  Revision Information:
//
//  ---------------------------------------------------------------------------
//
//  Date:           21/5/2007
//  Author:         Armen Margaryan
//  Comment:        CSECSMsg refactoring, private data members are now 
//                  using "m_" prefix.
//
//  $Revision:      15 $
//  $Date:          6 April, 2006 $
//  $Author:        Victor Dallakyan $
//  $Reason:        The method GetDataValue() is updated. 
//                  The methods CDataItem::skipDataItem(), 
//                  CDataItem::getFirstDataItemPos(), 
//                  CDataItem::getNextDataItemPos() are added. $
//  ---------------------------------------------------------------------------
//
//  $Revision:      14 $
//  $Date:          9 February, 2006 $
//  $Author:        Victor Dallakyan $
//  $Reason:        The methods CDataItem::GetFirstValueEx(), 
//                  CDataItem::GetNextValueEx() are added. 
//                  The method CDataItem::GetNextDataValue() is modified. $
//  ---------------------------------------------------------------------------
//
//  $Revision:      13 $
//  $Date:          30 January, 2006 $
//  $Author:        Victor Dallakyan $
//  $Reason:        The methods CDataItem::getFirstItemPos, 
//                  CDataItem::getNextItemPos, CDataItem::getPosValuesLength,
//                  CDataItem::getPosDataLength(), 
//                  CDataItem::getAllDataLength() are added. $
//  ---------------------------------------------------------------------------
//
//  $Revision:      12 $
//  $Date:          26 January, 2006 $
//  $Author:        Victor Dallakyan $
//  $Reason:        The methods CDataItem::CDataItem(), 
//                  CDataItem::CDataItem(const CDataItem& aDataItem),
//                  CDataItem::IncreaseBuffer(), 
//                  are modified. $
//  ---------------------------------------------------------------------------
//
//  $Revision:      11 $
//  $Date:          18 January, 2006 $
//  $Author:        Victor Dallakyan $
//  $Reason:        The methods CDataItem::operator == (), 
//                  CDataItem::operator != () are modified. $
//  ---------------------------------------------------------------------------
//
//  $Revision:      10 $
//  $Date:          12 January, 2006 $
//  $Author:        Victor Dallakyan $
//  $Reason:        The methods CDataItem::Validate(), 
//                  CDataItem::isListFilled(), CDataItem::isValid_NoL()
//                  are added. $
//  ---------------------------------------------------------------------------
//  $Revision:      9 $
//  $Date:          09 December, 2005 $
//  $Author:        Victor Dallakyan $
//  $Reason:        The methods CDataItem::GetGroupType(), CDataItem::isEODI(),
//                  CDataItem::GetFirstDataItem, CDataItem::GetNextDataItem(),
//                  CDataItem::retrieveFirstDataItem(), 
//                  CDataItem::retrieveNextDataItem(), 
//                  CDataItem::retrieveDataItem() are added. 
//                  The methods CDataItem::GetNextValue(), 
//                  CSECSMsg::DecodeAsString(), 
//                  CSECSMsg::AddFirstDataItem(), CSECSMsg::AddNextDataItem(),
//                  CSECSMsg::AddDataItem() are modified. $
//  ---------------------------------------------------------------------------
//
//  $Revision:      8 $
//  $Date:          01 May, 2005 $
//  $Author:        Victor Dallakyan $
//  $Reason:        CStdString references are removed from project.$
//  ---------------------------------------------------------------------------
//
//  $Revision:      5 $
//  $Date:          07.22.04 16:00 $
//  $Author:        Victor Dallakyan $
//  $Reason:        The method CDataItem::GetValueAsString is added. $
//  ---------------------------------------------------------------------------
//
//  $Revision:      4 $
//  $Date:          03.01.04 17:28 $
//  $Author:        Victor Dallakyan $
//  $Reason:        The methods CSECSMsg::DecodeAsString(), 
//                  CDataItem::GetCurDataPosition(),
//                  CDataItem::ConvValuesToString(),
//                  CDataItem::ConvLValueToString(),
//                  CDataItem::ConvAValueToString(),
//                  CDataItem::ConvNoALValueToString(),
//                  CDataItem::ConvertScalarValueToString
//                  are added.
//                  The function CSECSMsg::GetDataItem(() throws the exception 
//                  SECSError::no_data_item in case that the SECS Message does 
//                  not have a Data. $
//  ---------------------------------------------------------------------------
//
//  $Revision:      3 $
//  $Date:          02.20.04 17:28 $
//  $Author:        Victor Dallakyan $
//  $Reason:        The method CSECSMsg::SetTicket is added. $
//                  
//  ---------------------------------------------------------------------------
//  $Revision:      2 $
//  $Date:          01.22.04 17:28 $
//  $Author:        Victor Dallakyan $
//  $Reason:        The set of R-Bit into the SECS message Header is removed. $
//                  
//  ---------------------------------------------------------------------------
//  $Revision:      1 $
//  $Date:          13.11.03 19:28 $
//  $Author:        Victor Dallakyan $
//  $Reason:        Initial Submission $
//
//*****************************************************************************
//
//  $Workfile:      secsapi.cpp $
//
//-----------------------------------------------------------------------------
//
//  Copyright(c) Credence Systems Armenia, 2003
//
//  Version:        0.0.0.1
//
//  Date:           05/05/03 $
//
//  Author:         Victor Dallakyan $
//
//  Description:    Defines the entry point for the DLL application.
//                  Implementation of the CSECSMsg class.
//                  Implementation of the CDataItem class. $
//-----------------------------------------------------------------------------

#ifdef WIN32
    #include <WINDOWS.H>
    #include <MALLOC.H>
#endif

#include "secsapi.h"


CSECSMsg::CSECSMsg(const CSECSMsg& aCSECSMsg)
{
    m_nBufferLength = aCSECSMsg.m_nBufferLength;
    m_nBufferMaxLength = aCSECSMsg.m_nBufferMaxLength;

    m_pBuffer = new SECS_BYTE[m_nBufferMaxLength];
    memset(m_pBuffer, 0, m_nBufferMaxLength);
    m_bAllocBuffer = true;

    m_pHeader = m_pBuffer + MSGLENGTH_BYTES;
    m_pTextBuffer = m_pHeader + MSGHEADER_BYTES;

    m_nTextLength = m_nBufferLength - MSGLENGTH_BYTES - MSGHEADER_BYTES;

    memcpy(m_pBuffer, aCSECSMsg.m_pBuffer, m_nBufferLength);
  
    SECS_LENGTH     lCurAvailableTextLen = m_nTextLength;

    m_pDataItem = new CDataItem(m_pTextBuffer,lCurAvailableTextLen);
}

CSECSMsg::CSECSMsg(CSECSMsg* pSECSMsg)
throw(SECSError::SECS_error)
{
    if (pSECSMsg == NULL)
    {
        throw SECSError::empty_message_error();
    }

    m_nBufferMaxLength = pSECSMsg->m_nBufferMaxLength;

    m_nBufferLength = pSECSMsg->m_nBufferLength;

    m_pBuffer = new SECS_BYTE[m_nBufferLength];
    memset(m_pBuffer, 0, m_nBufferLength);
    m_bAllocBuffer = true;

    m_pHeader = m_pBuffer + MSGLENGTH_BYTES;
    m_pTextBuffer = m_pHeader + MSGHEADER_BYTES;

    memcpy(m_pBuffer, pSECSMsg->m_pBuffer, m_nBufferLength);

    m_nTextLength = pSECSMsg->GetTextLength();

    m_pDataItem = new CDataItem(m_pTextBuffer,m_nTextLength);
}

CSECSMsg::CSECSMsg(SECS_BYTE aStream,SECS_BYTE aFunction,SECS_BIT aWBit,
                   SECS_BYTE* pSendingMesgBuffer,SECS_LENGTH lMsgMaxLength)
throw(SECSError::SECS_error)
{
    if (pSendingMesgBuffer == NULL  || 
        lMsgMaxLength < MSGLENGTH_BYTES + MSGHEADER_BYTES)
    {
        throw SECSError::empty_message_error();
    }
    
    // Forms SECS message structure to send
    m_nBufferMaxLength = lMsgMaxLength;

    m_pBuffer = pSendingMesgBuffer;
    m_pHeader = m_pBuffer + MSGLENGTH_BYTES;
    m_pTextBuffer = m_pHeader + MSGHEADER_BYTES;

    //Set some Header Fields
    // RBit | Device ID
        ////SetDeviceRBit();
    // W-Bit | Stream
    SetWBit(aWBit);
    SetStream(aStream);
    SetFunction(aFunction);
  
    SetPSType(0x00,0x00);

    m_nBufferLength = MSGLENGTH_BYTES + MSGHEADER_BYTES;
    m_nTextLength = 0;
  
    SetMSGLengthField();

    SECS_LENGTH  lCurAvailableTextLen = 
                    lMsgMaxLength - MSGLENGTH_BYTES - MSGHEADER_BYTES;
    m_bAllocBuffer = false;
    m_pDataItem = new CDataItem(m_pTextBuffer,lCurAvailableTextLen);
    m_pDataItem->SetBeginforSetValue();
}

CSECSMsg::CSECSMsg(SECS_BYTE* pReceivedBuffer, SECS_LENGTH lMsgMaxLength)
throw(SECSError::SECS_error)
{
    if (pReceivedBuffer == NULL  || 
        lMsgMaxLength < MSGLENGTH_BYTES + MSGHEADER_BYTES)
    {
        throw SECSError::empty_message_error();
    }

    m_nBufferMaxLength = lMsgMaxLength;
    m_pBuffer = pReceivedBuffer;
    
    m_pHeader = m_pBuffer + MSGLENGTH_BYTES;
    m_pTextBuffer = m_pHeader + MSGHEADER_BYTES;

    //Get Message length by LTH Field before Header
    m_nBufferLength = GetLength();
    if (m_nBufferLength < MSGLENGTH_BYTES + MSGHEADER_BYTES)
    {
        throw SECSError::invalid_message_error();
    }

    m_nTextLength = m_nBufferLength - MSGLENGTH_BYTES - MSGHEADER_BYTES;

    m_bAllocBuffer = false;
  
    SECS_LENGTH     lCurAvailableTextLen = m_nTextLength;

    m_pDataItem = new CDataItem(m_pTextBuffer,lCurAvailableTextLen);
}

CSECSMsg::~CSECSMsg()
{
    if ( m_bAllocBuffer )
        delete[] m_pBuffer;

    delete m_pDataItem;
}

///////////////////////////////////////////////////////////////
// Methods

SECS_LENGTH CSECSMsg::GetBufferMaxLength() const
{
    return m_nBufferMaxLength;
}

// Set / Get SECS Message Length by Length field before Message Header


void CSECSMsg::SetMSGLengthField()
throw(SECSError::SECS_error)
{
    try
    {
        // Creates Length field (4 bytes for HSMS Message)
        SECS_LENGTH nMSGLength = m_nBufferLength - MSGLENGTH_BYTES;
        SECS_BYTE* pMSGLength = (SECS_BYTE*)&nMSGLength;
        SECS_BYTE* pMSGLengthBytes = m_pBuffer;
        for ( int i = 0; i < MSGLENGTH_BYTES; i++)
            SetMemValue(pMSGLengthBytes++, 0);

        pMSGLengthBytes = m_pBuffer + MSGLENGTH_BYTES - 1;
        for ( size_t iBYTE = 0; iBYTE < sizeof(nMSGLength); iBYTE++)
        {
            SetMemValue(pMSGLengthBytes--, *(pMSGLength++));
        }
    }
    catch(...)
    {
        throw SECSError::buffer_access_error();
    }
}

SECS_LENGTH CSECSMsg::GetLength() const
throw(SECSError::SECS_error)
{
    SECS_LENGTH  nMSGLength = 0;
    SECS_BYTE* pMSGLength = (SECS_BYTE*)(&nMSGLength);
    try
    {
        SECS_BYTE* pMSGLengthBytes = m_pBuffer + MSGLENGTH_BYTES - 1;
        for ( size_t iBYTE = 0; iBYTE < sizeof(nMSGLength); iBYTE++)
        {
            *(pMSGLength++) = GetMemValue(pMSGLengthBytes--);
        }
    }
    catch(...)
    {
        throw SECSError::buffer_access_error();
    }
    return nMSGLength + MSGLENGTH_BYTES;
}

void CSECSMsg::PrepareTransactionAbort()
{
    m_nBufferLength = MSGLENGTH_BYTES + MSGHEADER_BYTES;
    m_nTextLength = 0;
  
    SetMSGLengthField();

    SetWBit( 0 );
    SetFunction( 0 );

    SECS_LENGTH     lCurAvailableTextLen = 0;
    m_bAllocBuffer = false;
    m_pDataItem->AttachBuffer(m_pTextBuffer, lCurAvailableTextLen);
}

void CSECSMsg::PrepareResponseBuffer()
{
    SECS_LENGTH lMsgMaxLength = m_nBufferMaxLength;

    m_nBufferLength = MSGLENGTH_BYTES + MSGHEADER_BYTES;
    m_nTextLength = 0;
  
    SetMSGLengthField();

    SetWBit( 0 );
    SetFunction( GetFunction() + 1);

    SECS_LENGTH     lCurAvailableTextLen = lMsgMaxLength - MSGHEADER_BYTES;
    m_bAllocBuffer = false;
    m_pDataItem->AttachBuffer(m_pTextBuffer, lCurAvailableTextLen);
}

void CSECSMsg::PrepareSendBuffer()
{
    SECS_LENGTH lMsgMaxLength = m_nBufferMaxLength;

    m_nBufferLength = MSGLENGTH_BYTES + MSGHEADER_BYTES;
    m_nTextLength = 0;

    SetMSGLengthField();

    SECS_LENGTH     lCurAvailableTextLen = lMsgMaxLength - MSGHEADER_BYTES;
    m_bAllocBuffer = false;
    m_pDataItem->AttachBuffer(m_pTextBuffer, lCurAvailableTextLen);
}

SECS_BYTE* CSECSMsg::GetBuffer() const
{
    return m_pBuffer;
}

SECS_BYTE*  CSECSMsg::GetHeader() const
{
    return m_pHeader;
}

SECS_BIT CSECSMsg::GetRBit() const
{
    SECS_BYTE   Header_0 = GetMemValue(m_pHeader);
    return (Header_0 >> 7);
}

SECS_WORD CSECSMsg::GetDeviceId() const
{
    SECS_BYTE Header_0 = GetMemValue(m_pHeader);
    SECS_BYTE Header_1 = GetMemValue(m_pHeader + 1);
    SECS_WORD wDeviceID =  Header_1 + ((Header_0 & 0x7F) << 8);
    return wDeviceID;
}

SECS_BIT CSECSMsg::GetWBit() const
{
    SECS_BYTE pHeader_2 = GetMemValue(m_pHeader + 2);
    return ((pHeader_2 & 0x80) >> 7);
}

SECS_BYTE CSECSMsg::GetStream() const
{
    SECS_BYTE pHeader_2 = GetMemValue(m_pHeader + 2);
    return ( pHeader_2 & 0x7F );
}

SECS_BYTE CSECSMsg::GetFunction() const
{
    SECS_BYTE Header_3 = GetMemValue(m_pHeader + 3);
    return Header_3;
}

//  static ////////////////////////////////////////////////////////////////////
SECS_LENGTH CSECSMsg::GetLength(const SECS_POSITION p_Buffer)
throw(SECSError::SECS_error)
{
    SECS_LENGTH  nMSGLength = 0;
    SECS_BYTE* pMSGLength = (SECS_BYTE*)(&nMSGLength);
    try
    {
        SECS_BYTE* pMSGLengthBytes = p_Buffer + MSGLENGTH_BYTES - 1;
        for ( size_t iBYTE = 0; iBYTE < sizeof(nMSGLength); iBYTE++)
        {
            *(pMSGLength++) = GetMemValue(pMSGLengthBytes--);
        }
    }
    catch(...)
    {
        throw SECSError::buffer_access_error();
    }
    return nMSGLength + MSGLENGTH_BYTES;
}

// static ////////////////////////////////////////////////////////////////////
SECS_BIT CSECSMsg::GetWBit(const SECS_POSITION p_Buffer)
{
    SECS_POSITION p_Header = p_Buffer + MSGLENGTH_BYTES;
    SECS_BYTE Header_2 = GetMemValue(p_Header + 2);
    return ((Header_2 & 0x80) >> 7);
}

/// static ////////////////////////////////////////////////////////////////////

SECS_BYTE CSECSMsg::GetStream(const SECS_POSITION p_Buffer)
{
    SECS_POSITION p_Header = p_Buffer + MSGLENGTH_BYTES;
    SECS_BYTE Header_2 = GetMemValue(p_Header + 2);
    return ( Header_2 & 0x7F );
}

/// static ////////////////////////////////////////////////////////////////////
SECS_BYTE CSECSMsg::GetFunction(const SECS_POSITION p_Buffer)
{
    SECS_POSITION p_Header = p_Buffer + MSGLENGTH_BYTES;
    SECS_BYTE Header_3 = GetMemValue(p_Header + 3);
    return Header_3;
}

/// static ////////////////////////////////////////////////////////////////////
SECS_TICKET CSECSMsg::GetTicket(const SECS_POSITION p_Buffer)
{
    SECS_POSITION p_Header = p_Buffer + MSGLENGTH_BYTES;
    SECS_BYTE Header_6 = GetMemValue(p_Header + 6);
    SECS_BYTE Header_7 = GetMemValue(p_Header + 7);
    SECS_BYTE Header_8 = GetMemValue(p_Header + 8);
    SECS_BYTE Header_9 = GetMemValue(p_Header + 9);
    SECS_DWORD  dwSystemBytes = Header_9 + (Header_8<<8) +
                               (Header_7<<16) + (Header_6<<24);
    return dwSystemBytes;
}

SECS_BYTE CSECSMsg::GetPType() const
{
    SECS_BYTE Header_4 = GetMemValue(m_pHeader + 4);
    return ( Header_4 );
}

SECS_BYTE CSECSMsg::GetSType() const
{
    SECS_BYTE Header_5 = GetMemValue(m_pHeader + 5);
    return ( Header_5 );
}

SECS_DWORD  CSECSMsg::GetSystemBytes() const
{
    SECS_BYTE Header_6 = GetMemValue(m_pHeader + 6);
    SECS_BYTE Header_7 = GetMemValue(m_pHeader + 7);
    SECS_BYTE Header_8 = GetMemValue(m_pHeader + 8);
    SECS_BYTE Header_9 = GetMemValue(m_pHeader + 9);
    SECS_DWORD  dwSystemBytes = Header_9 + (Header_8<<8) +
                               (Header_7<<16) + (Header_6<<24);
    return dwSystemBytes;
}

SECS_TICKET CSECSMsg::GetTicket() const
{
    return GetSystemBytes();
}

SECS_MSGID CSECSMsg::GetMsgId() const
{
    SECS_MSGID MsgID = 0;
    SECS_BYTE Stream = GetStream(); 
    SECS_BYTE Function = GetFunction();

    char szSECSMsg_Id[8];
    sprintf(szSECSMsg_Id, "%03d%03d", Stream, Function);
    MsgID = atoi(szSECSMsg_Id);
    return MsgID;
}

//  static  ///////////////////////////////////////////////////////////////////
SECS_MSGID CSECSMsg::GetMsgId(const SECS_POSITION p_Buffer)
{
    SECS_MSGID MsgID = 0;
    SECS_BYTE Stream = GetStream(p_Buffer); 
    SECS_BYTE Function = GetFunction(p_Buffer);

    char szSECSMsg_Id[8];
    sprintf(szSECSMsg_Id, "%03d%03d", Stream, Function);
    MsgID = atoi(szSECSMsg_Id);
    return MsgID;
}

SECS_BYTE*  CSECSMsg::GetTextBuffer() const
{
    return m_pTextBuffer;
}

SECS_LENGTH CSECSMsg::GetTextLength() const
{
    return m_nTextLength;
}

SECS_SIZE CSECSMsg::FillDataItem(CDataItem* paDataItem) const
throw(SECSError::SECS_error)
{
    SECS_POSITION pCurPosition = m_pDataItem->GetCurPosition();
    if ( !pCurPosition )
        throw SECSError::no_data_item();

    SECS_SIZE nOffset = pCurPosition - m_pDataItem->GetBuffer();
    SECS_LENGTH nDILength = m_nTextLength - nOffset;
  
    paDataItem->AttachBuffer(m_pDataItem->GetCurPosition(), nDILength);

    SECS_LENGTH nBytesCount = paDataItem->GetActualLength();

    return nBytesCount;
}

SECS_SIZE CSECSMsg::GetCurDataItem(CDataItem* paDataItem) const
throw(SECSError::SECS_error)
{
    SECS_POSITION pCurPosition = m_pDataItem->GetCurPosition();
    if ( !pCurPosition )
        throw SECSError::no_data_item();

    SECS_SIZE nSize = m_pDataItem->GetCurDataLength();

    SECS_LENGTH nDILength = nSize;
  
    paDataItem->AttachBuffer(m_pDataItem->GetCurPosition(), nDILength);

    SECS_LENGTH nBytesCount = nDILength;

    return nBytesCount;
}

eSEMISecsType CSECSMsg::GetDataType() const
{
    return m_pDataItem->GetDataType();
}

SECS_COUNT CSECSMsg::GetDataCount() const
{
    return m_pDataItem->GetCount();
}

eSEMISecsType CSECSMsg::GetCurDataType() const
{
    return m_pDataItem->GetCurDataType();
}

SECS_BYTE CSECSMsg::GetCurDataFormat() const
{
    return m_pDataItem->GetCurDataFormat();
}

SECS_COUNT CSECSMsg::GetCurDataCount() const
{
    return m_pDataItem->GetCurDataCount();
}

eSEMISecsType CSECSMsg::GetNextDataType() const
{
    return m_pDataItem->GetNextDataType();
}

SECS_BYTE CSECSMsg::GetNextDataFormat() const
{
    return m_pDataItem->GetNextDataFormat();
}

SECS_COUNT CSECSMsg::GetNextDataCount() const
{
    return m_pDataItem->GetNextDataCount();
}

// Settings

void CSECSMsg::SetWBit(SECS_BIT aWBit)
throw(SECSError::SECS_error)
{
    SECS_BYTE Header_2 = GetMemValue(m_pHeader + 2);
                    //throw SECSError::buffer_access_error();

    SECS_BYTE aWStream = (aWBit << 7) + (Header_2 & 0x7F);
    SetMemValue(m_pHeader + 2, aWStream);
}

void CSECSMsg::SetStream(SECS_BYTE aStream)
{
    SECS_BYTE Header_2 = GetMemValue(m_pHeader + 2);
    Header_2 &= 0x80;
    Header_2 |= aStream;
    SetMemValue(m_pHeader + 2, Header_2);
}

void CSECSMsg::SetFunction(SECS_BYTE aFunction)
{
    SetMemValue(m_pHeader + 3, aFunction);
}

void CSECSMsg::SetPSType(SECS_BYTE PType, SECS_BYTE SType)
{
    SetMemValue(m_pHeader + 4, PType);
    SetMemValue(m_pHeader + 5, SType);
}

void CSECSMsg::SetTicket(SECS_TICKET uiTicket)
{
    SECS_BYTE* pbData = (SECS_BYTE*)(m_pHeader + 6);
    SECS_BYTE* pValue = (SECS_BYTE*)(&uiTicket);
    pValue  += sizeof(SECS_TICKET) - 1;
    for (SECS_SIZE iB=0; iB < sizeof(SECS_TICKET); iB++)
    {
        SetMemValue(pbData++, *(pValue--));
    }
}

CSECSMsg& CSECSMsg::operator=(const CSECSMsg& aCSECSMsg)
{
    if ( m_nBufferLength < aCSECSMsg.m_nBufferLength )
    {
        if ( m_bAllocBuffer )
            delete[] m_pBuffer;

        m_pBuffer = new SECS_BYTE[aCSECSMsg.m_nBufferLength];
        memset(m_pBuffer, 0, aCSECSMsg.m_nBufferLength);
        m_bAllocBuffer = true;
    }
    m_pHeader = m_pBuffer + MSGLENGTH_BYTES;
    m_pTextBuffer = m_pHeader + MSGHEADER_BYTES;

    m_nBufferLength = aCSECSMsg.m_nBufferLength;
    m_nTextLength = m_nBufferLength - MSGLENGTH_BYTES - MSGHEADER_BYTES;

    memcpy(m_pBuffer, aCSECSMsg.m_pBuffer, m_nBufferLength);

    m_pDataItem->AttachBuffer(m_pTextBuffer,m_nTextLength);
    return *this;
}


SECS_LENGTH CSECSMsg::AddDataItem(const CDataItem* paDataItem)
throw(SECSError::SECS_error)
{
    SECS_LENGTH nBytesCount = paDataItem->GetActualLength();

    m_pDataItem->CatDataItem(paDataItem);

    m_nTextLength += nBytesCount;
    m_nBufferLength = m_nTextLength + MSGLENGTH_BYTES + MSGHEADER_BYTES;
    SetMSGLengthField();
  
    return nBytesCount; //SECS_GOOD;
}

//private://///////////////////////////////////////////////////////////////////
void CSECSMsg::UpdateSetParameters()
{
    SECS_LENGTH nDILength = m_pDataItem->GetLatestWBytes();

    m_nTextLength += nDILength;
    m_nBufferLength = m_nTextLength + MSGLENGTH_BYTES + MSGHEADER_BYTES;
    SetMSGLengthField();
}

void CSECSMsg::SetMemValue(const SECS_POSITION pMemoryByte,
                           SECS_BYTE ByteValue)
throw(SECSError::SECS_error)
{
    try
    {
        *pMemoryByte = ByteValue;
    }
    catch(...)
    {
        throw SECSError::buffer_access_error();
    }
}

SECS_BYTE   CSECSMsg::GetMemValue(const SECS_POSITION pMemoryByte)
throw(SECSError::SECS_error)
{
    SECS_BYTE ByteValue = 0x00;
    try
    {
        ByteValue = *pMemoryByte;
    }
    catch(...)
    {
        throw SECSError::buffer_access_error();
    }

    return ByteValue;
}

SECS_COUNT CSECSMsg::AddDataItem(eSEMISecsType SEMISecsType, 
                                 const void* pData,
                                 SECS_COUNT lCount)
{
    return AddFirstDataItem(SEMISecsType, pData,lCount);
}

SECS_COUNT CSECSMsg::AddFirstDataItem(eSEMISecsType SEMISecsType,
                                      const void* pData,
                                      SECS_COUNT lCount)
{
    SECS_COUNT nRetCount = 
        m_pDataItem->SetFirstValue(SEMISecsType, pData, lCount);

    //  Date:           23/5/2007
    //  Author:         Armen Margaryan
    //  Comment:        the m_nTextLength is reset to zero to prevent wrong 
    //                  growing of TextLength if AddFirstDataItem is called 
    //                  multiple times.
    m_nTextLength = 0;

    // Update nBufferLength and Message Length Field
    UpdateSetParameters();
    return nRetCount;
}

SECS_COUNT CSECSMsg::AddNextDataItem(eSEMISecsType SEMISecsType,
                                     const void* pData, SECS_COUNT lCount)
{
    SECS_COUNT nRetCount = 
        m_pDataItem->SetNextValue(SEMISecsType, pData, lCount);

    // Update nBufferLength and Message Length Field
    UpdateSetParameters();
    return nRetCount;
}

// Get data values from Message Item Body

SECS_COUNT CSECSMsg::GetDataItemValue(eSEMISecsType SEMISecsType,
                                      void* pData /*=NULL*/)
{
    return GetDataItemFirstValue(SEMISecsType, pData);
}

SECS_COUNT CSECSMsg::GetDataItemFirstValue(eSEMISecsType SEMISecsType,
                                           void* pData /*=NULL*/)
throw(SECSError::SECS_error)                                    
{
    return m_pDataItem->GetFirstValue(SEMISecsType, pData);
                //throw SECSError::Different_Types_Error();
}

SECS_COUNT CSECSMsg::GetDataItemNextValue(eSEMISecsType SEMISecsType,
                                          void* pData /*=NULL*/)
throw(SECSError::SECS_error)
{
    return m_pDataItem->GetNextValue(SEMISecsType, pData);
} 

void CSECSMsg::DecodeAsString(std::string& strValue,
                              eSEMISecsType* eType,
                              SECS_COUNT* nCount,
                              char cDelimiter /*=' '*/)
throw(SECSError::SECS_error)
{
    CDataItem aCurDataItem;
    SECS_SIZE nSize2 = 0;
    bool bReturnByCatch = false;
    try
    {
        nSize2 = GetCurDataItem(&aCurDataItem);
    }
    catch (SECSError::no_data_item)
    {
        strValue = "";  //.erase();
        bReturnByCatch = true;
    }
    if (bReturnByCatch)
        return;

    eSEMISecsType SEMISecsType = aCurDataItem.GetCurDataType();
    SECS_COUNT nCurCount = aCurDataItem.GetCurDataCount();
    
    SECS_POSITION pCurDataPosition = aCurDataItem.GetCurDataPosition();
  
    SECS_SIZE  nElSize = CDataItem::GetSECSTypeSize(SEMISecsType);    
    unsigned char* pData = (unsigned char*)calloc(nCurCount + 1, nElSize);

    if (SEMISecsType != SEMI_L)
        CDataItem::GetDataValue(pCurDataPosition, nCurCount, nElSize, pData);
    
    CDataItem::ConvValuesToString(SEMISecsType, nCurCount, 
                                  pData, strValue, cDelimiter);
    free(pData);
    
    *eType = SEMISecsType;
    *nCount = nCurCount;
}

bool CSECSMsg::ValidityMsg(SECS_BYTE* pReceivedBuffer,
                           SECS_LENGTH lMsgMaxLength)
throw(SECSError::SECS_error)
{
    if (pReceivedBuffer == NULL || 
        lMsgMaxLength < MSGLENGTH_BYTES + MSGHEADER_BYTES)
    {
        throw SECSError::empty_message_error();
    }

    SECS_BYTE*  pBuffer = pReceivedBuffer;

    SECS_BYTE*  pHeader = pBuffer + MSGLENGTH_BYTES;
    SECS_BYTE*  pTextBuffer = pHeader + MSGHEADER_BYTES;

    // Common SECS Message validation.
    //Get Message length by LTH Field before Header
    SECS_LENGTH nBufferLength = CSECSMsg::GetLength(pReceivedBuffer);
            //throw(SECSError::buffer_access_error)
    if (nBufferLength < MSGLENGTH_BYTES + MSGHEADER_BYTES)
    {
        throw SECSError::invalid_message_error();
    }

    //Get Message text length
    SECS_LENGTH nTextLength = 
        nBufferLength - MSGLENGTH_BYTES - MSGHEADER_BYTES;
    SECS_LENGTH lCurAvailableTextLen = nTextLength;

    CDataItem* pDataItem = new CDataItem(pTextBuffer,lCurAvailableTextLen);

    // SECS Message Data validation.
    pDataItem->SetBeginforGetValue();

    if (pDataItem->GetAvailableLength() > 0)
    {
        eSEMISecsType nType = pDataItem->GetCurDataType();
        if (nType == SEMI_UNKNOWN)
        {
            delete pDataItem;
            throw SECSError::unknown_type_error();
        }

        if (nType == SEMI_L)
        {
            if (!IsListFilled(pDataItem))
            {
                delete pDataItem;
                throw SECSError::list_count_error();
            }
        }
        else
        {
            Validity_NoL(pDataItem, nType);
        }
    }

    if (pDataItem->GetAvailableLength() > 0)
    {
        delete pDataItem;
        throw SECSError::message_overflow_error();
    }

    delete pDataItem;
    return true;
}

bool CSECSMsg::IsListFilled(CDataItem* pDItem)
throw(SECSError::SECS_error)    //throw(SECSError::unknown_type_error)
{
    int nL_Count =  pDItem->GetNextValue(SEMI_L);
            //  throw(SECSError::different_types_error)
    bool bListFilled = false;

    int iList = 0;
    if ( nL_Count <= 0 )
    {       
        bListFilled = true;
    }

    while ( (!bListFilled ) && (pDItem->GetAvailableLength() > 0 ) )
    {
        eSEMISecsType nType = pDItem->GetNextDataType();
        if (nType == SEMI_UNKNOWN)
        {
            throw SECSError::unknown_type_error();
        }

        if ( nType == SEMI_L )
        {
            if (!IsListFilled(pDItem))
                continue;
        }
        else
        {
            Validity_NoL(pDItem, nType);
        }

        iList ++;
        if ( iList >= nL_Count)
        {
            bListFilled = true;
        }
    }

    return bListFilled;
}

bool CSECSMsg::Validity_NoL(CDataItem* pDItem,
                            eSEMISecsType nType)
{
    SECS_LENGTH nLength = pDItem->GetCurBytesCount();
    // throw(SECSError::length_bytes_count_error)
    SECS_BYTE* pValue = NULL;

    pValue = new SECS_BYTE[nLength];
    pDItem->GetNextValue(nType, pValue);
    // throw(SECSError::different_types_error)
    delete[] pValue;
    return true;
}

void CSECSMsg::skipDataItem(int nCount) const throw(SECSError::SECS_error)
{
    m_pDataItem->skipDataItem(nCount);    
}


/////////////////   End of class CSECSMsg   ///////////////////////////////////
///////////////////////////////////////////////////////////////////////////////


//////////////////////////////////////////////////////////////////
//  
//      class CDataItem
//  


CDataItem::CDataItem()
{   // Create the CDataItem object to set it
    m_nDataItemBufferLength = DATAITEM_BUF_MIN_SIZE;
    //m_pDataItemBuffer =
    //            (SECS_BYTE*)malloc(m_nDataItemBufferLength * sizeof(SECS_BYTE));
    //m_bIsAllocBuffer = true;
    m_pDataItemBuffer = m_sbDataItemBuffer;
    m_bIsAllocBuffer = false;

    m_uiBufferActualLength = 0;    // Data Item Buffer Actual Length
    m_pCurPos = m_pDataItemBuffer;
    m_lCurAvailableTextLen = m_nDataItemBufferLength;

    m_nWrittenValueLength = 0;
    m_nReadValueLength    = 0;  
}

CDataItem::CDataItem(const CDataItem& aDataItem)
{
    m_nDataItemBufferLength = aDataItem.m_nDataItemBufferLength;
    
    if (m_nDataItemBufferLength < DATAITEM_BUF_MIN_SIZE)
    {
        m_pDataItemBuffer = m_sbDataItemBuffer;
        m_bIsAllocBuffer = false;
    }
    else
    {
        m_pDataItemBuffer =
            (SECS_BYTE*)malloc(m_nDataItemBufferLength * sizeof(SECS_BYTE));
        m_bIsAllocBuffer = true;
    }

    m_uiBufferActualLength = aDataItem.m_uiBufferActualLength;
    memcpy(m_pDataItemBuffer, aDataItem.m_pDataItemBuffer, m_uiBufferActualLength);

    m_pCurPos = m_pDataItemBuffer + m_uiBufferActualLength;
    m_lCurAvailableTextLen = m_nDataItemBufferLength - m_uiBufferActualLength;

    m_nWrittenValueLength = 0;
    m_nReadValueLength    = 0;
}

CDataItem::CDataItem(SECS_BYTE* pBuffer, SECS_LENGTH lAvailableBufferLength)
{ 
    m_pDataItemBuffer = pBuffer;
    m_nDataItemBufferLength = lAvailableBufferLength;
    m_bIsAllocBuffer = false;
  
    m_uiBufferActualLength = lAvailableBufferLength;
    m_pCurPos = m_pDataItemBuffer;
    m_lCurAvailableTextLen = m_nDataItemBufferLength;

    m_nWrittenValueLength = 0;
    m_nReadValueLength    = 0;
};

CDataItem::~CDataItem()
{
    if ( m_bIsAllocBuffer )
        free(m_pDataItemBuffer);
}

void CDataItem::AttachBuffer(SECS_BYTE* pBuffer,
                             SECS_LENGTH lAvailableBufferLength)
{
    if (m_bIsAllocBuffer)
        free(m_pDataItemBuffer);

    m_pDataItemBuffer = pBuffer;
      
    // Data Item Buffer Actual Length
    m_nDataItemBufferLength = lAvailableBufferLength;
    m_bIsAllocBuffer = false;

    m_uiBufferActualLength = lAvailableBufferLength;
    m_pCurPos = m_pDataItemBuffer;
    m_lCurAvailableTextLen = m_uiBufferActualLength;
}

// Operators

CDataItem& CDataItem::operator = (const CDataItem& aDataItem)
{
    if (m_nDataItemBufferLength < aDataItem.m_uiBufferActualLength )
    {
        if (m_bIsAllocBuffer )
            free(m_pDataItemBuffer);
      
        m_pDataItemBuffer =
            (SECS_BYTE*)malloc(aDataItem.m_uiBufferActualLength * sizeof(SECS_BYTE));
  
        m_nDataItemBufferLength = aDataItem.m_uiBufferActualLength;
        m_bIsAllocBuffer = true;
    }
  
    m_uiBufferActualLength = aDataItem.m_uiBufferActualLength;
    memcpy(m_pDataItemBuffer, aDataItem.m_pDataItemBuffer,
                            aDataItem.m_uiBufferActualLength);

    m_pCurPos = m_pDataItemBuffer;
    m_lCurAvailableTextLen = m_nDataItemBufferLength;

    return *this;
}

bool CDataItem::operator == (const CDataItem& d2) const
throw(SECSError::SECS_error)
{
    //  Comparison of Data Item
    if (m_uiBufferActualLength != d2.GetActualLength())
        return false;

    int iComparison = memcmp(m_pDataItemBuffer, d2.GetBuffer(), 
        m_uiBufferActualLength);
    if (iComparison)
        return false;
    return true;
}

bool CDataItem::operator != (const CDataItem& d2) const
throw(SECSError::SECS_error)
{
    //  Comparison of Data Item
    if (m_uiBufferActualLength != d2.GetActualLength())
        return true;

    int iComparison = memcmp(m_pDataItemBuffer, d2.GetBuffer(), 
        m_uiBufferActualLength);
    if (iComparison)
        return true;
    return false;
}


bool CDataItem::operator < (const CDataItem& d2) const
throw(SECSError::SECS_error)
{
    eSEMISecsType d1_Type = GetSECSType();
    eSEMISecsType d2_Type = d2.GetSECSType();
    if ( d1_Type != d2_Type )
        throw SECSError::different_types_error();

    SECS_COUNT d1_Count = GetCount();
    SECS_COUNT d2_Count = d2.GetCount();
    if ( d1_Count != d2_Count )
        throw SECSError::unequal_counts_error();

    if ( d1_Count > 1 )
        throw SECSError::array_incomparableness_error();

    SECS_LENGTH d1_ValueLength = GetValueBytesCount();
    SECS_POSITION pD1 = GetValuePosition();
    SECS_POSITION pD2 = d2.GetValuePosition();
  
    int iComparison = memcmp(pD1, pD2, d1_ValueLength);
    if ( iComparison < 0 )
        return true;
    return false;
}


bool CDataItem::operator <= (const CDataItem& d2) const
throw(SECSError::SECS_error)
{
    eSEMISecsType d1_Type = GetSECSType();
    eSEMISecsType d2_Type = d2.GetSECSType();
    if ( d1_Type != d2_Type )
        throw SECSError::different_types_error();

    SECS_COUNT d1_Count = GetCount();
    SECS_COUNT d2_Count = d2.GetCount();
    if ( d1_Count != d2_Count )
        throw SECSError::unequal_counts_error();

    if ( d1_Count > 1 )
        throw SECSError::array_incomparableness_error();

    SECS_LENGTH d1_ValueLength = GetValueBytesCount();
    SECS_POSITION pD1 = GetValuePosition();
    SECS_POSITION pD2 = d2.GetValuePosition();
  
    int iComparison = memcmp(pD1, pD2, d1_ValueLength);
    if ( iComparison <= 0 )
        return true;
    return false;
}


bool CDataItem::operator > (const CDataItem& d2) const
throw(SECSError::SECS_error)
{
    eSEMISecsType d1_Type = GetSECSType();
    eSEMISecsType d2_Type = d2.GetSECSType();
    if ( d1_Type != d2_Type )
        throw SECSError::different_types_error();

    SECS_COUNT d1_Count = GetCount();
    SECS_COUNT d2_Count = d2.GetCount();
    if ( d1_Count != d2_Count )
        throw SECSError::unequal_counts_error();

    if ( d1_Count > 1 )
        throw SECSError::array_incomparableness_error();

    SECS_LENGTH d1_ValueLength = GetValueBytesCount();
    SECS_POSITION pD1 = GetValuePosition();
    SECS_POSITION pD2 = d2.GetValuePosition();
  
    int iComparison = memcmp(pD1, pD2, d1_ValueLength);
    if ( iComparison > 0 )
        return true;
    return false;
}


bool CDataItem::operator >= (const CDataItem& d2) const
throw(SECSError::SECS_error)
{
    eSEMISecsType d1_Type = GetSECSType();
    eSEMISecsType d2_Type = d2.GetSECSType();
    if ( d1_Type != d2_Type )
        throw SECSError::different_types_error();

    SECS_COUNT d1_Count = GetCount();
    SECS_COUNT d2_Count = d2.GetCount();
    if ( d1_Count != d2_Count )
        throw SECSError::unequal_counts_error();

    if ( d1_Count > 1 )
        throw SECSError::array_incomparableness_error();

    SECS_LENGTH d1_ValueLength = GetValueBytesCount();
    SECS_POSITION pD1 = GetValuePosition();
    SECS_POSITION pD2 = d2.GetValuePosition();
  
    int iComparison = memcmp(pD1, pD2, d1_ValueLength);
    if ( iComparison >= 0 )
        return true;
    return false;
}

void CDataItem::SetBeginforGetValue() const
{
    m_pCurPos = m_pDataItemBuffer;
    m_lCurAvailableTextLen = m_nDataItemBufferLength;
}

void CDataItem::SetBeginforSetValue()
{
    m_uiBufferActualLength = 0;
    
    m_pCurPos = m_pDataItemBuffer;
    m_lCurAvailableTextLen = m_nDataItemBufferLength;
}

bool CDataItem::IncreaseBuffer(SECS_SIZE nBytesCount /*=DATAITEM_BUF_MIN_SIZE*/)
{
    int nCurrentOffset = m_pCurPos - GetBuffer();

    SECS_LENGTH nOldDataItemBufferLength = m_nDataItemBufferLength;

    m_nDataItemBufferLength = nOldDataItemBufferLength +
        static_cast<SECS_LENGTH>(2 * nBytesCount);

    if (m_bIsAllocBuffer)
    {
        m_pDataItemBuffer = (SECS_BYTE*)realloc(m_pDataItemBuffer,
            m_nDataItemBufferLength * sizeof(SECS_BYTE));
        if (!m_pDataItemBuffer)
            return false;
    }
    else
    {
        SECS_BYTE* pDataItemBuffer = 
            (SECS_BYTE*)malloc(m_nDataItemBufferLength * sizeof(SECS_BYTE));
        if (!pDataItemBuffer)
            return false;
        memcpy(pDataItemBuffer, m_pDataItemBuffer, m_uiBufferActualLength);
        m_bIsAllocBuffer = true;
        m_pDataItemBuffer = pDataItemBuffer;
    }

    //if ( !m_pDataItemBuffer )
    //    return false;
    memset(m_pDataItemBuffer + nOldDataItemBufferLength*sizeof(SECS_BYTE), 
        0, nBytesCount * sizeof(SECS_BYTE) );

    m_pCurPos = m_pDataItemBuffer + nCurrentOffset;
    m_lCurAvailableTextLen += nBytesCount;;
    return true;
}


//////////////////////////////////////////////////
// Get Data Item Properties
//////////////////////////////////////////////////
//public:

SECS_BYTE* CDataItem::GetBuffer() const
{
    return m_pDataItemBuffer;
}

SECS_LENGTH CDataItem::GetBufferLength() const
{
    return m_nDataItemBufferLength;
}

SECS_POSITION CDataItem::GetValuePosition() const
{
    return m_pDataItemBuffer + 1 + GetLengthBytesCount();
}

SECS_LENGTH CDataItem::GetActualLength() const
{
    return m_uiBufferActualLength;
}


SECS_LENGTH CDataItem::GetAvailableLength() const
{
    return m_lCurAvailableTextLen;
}


// Recursive function
SECS_LENGTH CDataItem::GetListLength(SECS_POSITION pBufPos) const
{
    SECS_LENGTH nListLength = 0;
    SECS_POSITION pPos = pBufPos;

    // Get Data Format
    SECS_BYTE ucFORMAT = *pPos;
    eSEMISecsType   ucSEMISecsType = (eSEMISecsType)(ucFORMAT >> 2);
    if ( ucSEMISecsType != SEMI_L)
        return 0;   // The Data Item is not List

    // Length Bytes count (nLB)
    SECS_BYTE nLB = ucFORMAT & 0x03;
    pPos ++;

    // Get Data Item bytes count (nBytesCount) from LB bytes
    SECS_SIZE nBytesCount = GetDataValueLength(nLB, pPos);
      
    pPos += nLB;
    nListLength = 1 + nLB;

    SECS_SIZE nSECSTypeSize = GetSECSTypeSize(ucSEMISecsType);
    SECS_COUNT lCount = nBytesCount / static_cast<SECS_COUNT>(nSECSTypeSize);

    // Get Next Data Item Lengths from List-type Data Item
    for (SECS_COUNT iItem = 0; iItem < lCount; iItem++)
    {
        SECS_BYTE ucFORMAT = *pPos;

        eSEMISecsType   ucSEMISecsType = (eSEMISecsType)(ucFORMAT >> 2);
        if ( ucSEMISecsType == SEMI_L)
        {
            SECS_LENGTH nLength = GetListLength(pPos);
            nListLength += nLength;
            pPos += nLength;    // for next Data Item
            continue;
        }
  
        // Length Bytes count (nLB)
        SECS_BYTE nLB = ucFORMAT & 0x03;
        pPos ++;

        // Get Data Item bytes count (nBytesCount)
        SECS_SIZE nBytesCount = GetDataValueLength(nLB, pPos);
        pPos += nLB;

        nListLength += 1 + nLB + nBytesCount;
        pPos += nBytesCount;
    }
    return nListLength;
}

SECS_SIZE CDataItem::GetSECSTypeSize(eSEMISecsType eSEMIType)
{
    int nSize = 0;
    int nLowBits = eSEMIType & 07;
    switch (eSEMIType)
    {
    case SEMI_L:  
    case SEMI_B:    case SEMI_BOOL:
    case SEMI_A:    case SEMI_J:
        nSize = 1;
        break;
    default:
        if ( nLowBits == 0)
            nSize = 8;
        else
            nSize = nLowBits;
    }
    return nSize;
}

eSEMISecsType CDataItem::GetDataType() const
{
    return GetPosDataType(m_pDataItemBuffer);
}

eSEMISecsType CDataItem::GetSECSType() const
{
    return GetDataType();
}

eSEMISecsType CDataItem::GetPosDataType(SECS_POSITION pPos) const
{
    SECS_BYTE uchType = ( *pPos >> 2);
    switch (uchType)
    {
    case SEMI_L:    case SEMI_B:    case SEMI_BOOL:
    case SEMI_A:    case SEMI_J:  
    case SEMI_I8:   case SEMI_I1:   case SEMI_I2:   case SEMI_I4:
    case SEMI_F8:   case SEMI_F4: 
    case SEMI_U8:   case SEMI_U1:   case SEMI_U2:   case SEMI_U4:
        break;
    default:
        uchType = (SECS_BYTE)SEMI_UNKNOWN;
    };
    return (eSEMISecsType)uchType;
}

SECS_BYTE CDataItem::GetPosDataLBCount(SECS_POSITION pPos) const
throw(SECSError::SECS_error)
{
    SECS_BYTE uiFORMAT = *(pPos);
    SECS_BYTE nLBCount =  (uiFORMAT & 0x03);
    if (nLBCount < 1)
        throw SECSError::length_bytes_count_error();
    return nLBCount;
}

bool CDataItem::IsDataTypeInGroup(eSEMISecsType eSEMIType,
                                  unsigned char uGroupCode)
{
    unsigned char sType = (unsigned char)eSEMIType;
    if ( uGroupCode < 010 )
    {
        if ( (sType >> 3) == uGroupCode )
            return true;
        else
            return false;
    }
    else
    {
        if ( sType == uGroupCode )
            return true;
        else
            return false;
    }
}

SECS_BYTE CDataItem::GetFormat() const
{
    return (*m_pDataItemBuffer);
}

SECS_BYTE CDataItem::GetLengthBytesCount() const
{
    return GetPosDataLBCount(m_pDataItemBuffer);
}

SECS_SIZE CDataItem::GetValueBytesCount() const
{
    SECS_BYTE nLB = GetLengthBytesCount();
    return GetDataValueLength(nLB, m_pDataItemBuffer + 1);
}

SECS_COUNT  CDataItem::GetCount() const
{
    eSEMISecsType eSECSType = GetSECSType();
    if ( eSECSType == SEMI_UNKNOWN )
        return 0;
    SECS_SIZE   nSECSTypeSize = GetSECSTypeSize( eSECSType );
    SECS_SIZE   nBytesCount = GetValueBytesCount();
    SECS_COUNT lCount =  static_cast<SECS_COUNT>(nBytesCount/nSECSTypeSize);
    return lCount;
}

SECS_LENGTH     CDataItem::GetLength() const
{
    SECS_LENGTH nDataItemLength = 1 + GetLengthBytesCount();
  
    // Get Data Item Value Length in bytes
    if ( GetSECSType() != SEMI_L)
    {
        nDataItemLength += GetValueBytesCount();
    }
    return nDataItemLength;
}

bool CDataItem::IsEmpty() const
{
    if (m_uiBufferActualLength == 0)
        return true;
    else
        return false;
}

SECS_LENGTH CDataItem::GetDataValueLength(SECS_BYTE nLB,
                                          SECS_POSITION pPos)
{
    SECS_LENGTH nBytesCount = 0;
    pPos += nLB - 1;
    SECS_BYTE* pBCount = (SECS_BYTE*)&nBytesCount;
    for (SECS_BYTE i=0; i < nLB; i++)
    {
        *pBCount = *pPos;
        pPos--;
        pBCount++;
    }
    return nBytesCount;
}

bool CDataItem::IsNextValueExist() const
{
    if (m_lCurAvailableTextLen > 0)
        return true;
    else
        return false;
}

// END of functions to Get Data from Data Item begin



SECS_LENGTH CDataItem::GetLatestWBytes  () const
{
    return m_nWrittenValueLength;
}

SECS_LENGTH CDataItem::GetLatestRBytes  () const
{
    return m_nReadValueLength;
}


// Get properties from current position without change it

SECS_POSITION CDataItem::GetCurPosition() const
{
    if (m_lCurAvailableTextLen > 0)
        return m_pCurPos;
    else
        return NULL;
}

eSEMISecsType CDataItem::GetCurDataType() const
{
    return GetPosDataType(m_pCurPos);
}

SECS_BYTE CDataItem::GetCurDataFormat() const
throw(SECSError::SECS_error)
{
    GetCurDataType();
    GetCurDataLBCount();    // throw SECSError::length_bytes_count_error();
    return (*m_pCurPos);
}

SECS_BYTE CDataItem::GetCurDataLBCount() const
throw(SECSError::SECS_error)
{
    return GetPosDataLBCount(m_pCurPos);
                //throw(SECSError::length_bytes_count_error)
}

SECS_LENGTH CDataItem::GetCurBytesCount() const
throw(SECSError::SECS_error)
{
    SECS_BYTE nLB = GetCurDataLBCount();
                    // throw SECSError::length_bytes_count_error();
  
    return GetDataValueLength(nLB, m_pCurPos + 1);
}

SECS_COUNT CDataItem::GetCurDataCount() const
{
    SECS_SIZE   nSECSTypeSize = GetSECSTypeSize( GetCurDataType() );

    SECS_COUNT  nBytesCount = GetCurBytesCount();
    SECS_COUNT lCount = nBytesCount / static_cast<SECS_COUNT>(nSECSTypeSize);
    return lCount;
}

SECS_COUNT CDataItem::GetCurCount() const
{
    return GetCurDataCount();
}

SECS_LENGTH CDataItem::GetCurDataLength() const 
throw(SECSError::SECS_error)
{
    // Length Bytes count (nLB)
    SECS_BYTE nLB = GetCurDataLBCount();
                    // throw SECSError::Length_Bytes_Count_Error();
  
    SECS_LENGTH nDataItemLength = 1 + nLB;

    // Get Data Length in bytes
    if ( GetCurDataType() != SEMI_L)
            // throw SECSError::Unknown_Type_Error();
    {
        nDataItemLength += GetCurBytesCount();
    }
    return nDataItemLength;
}

SECS_POSITION CDataItem::GetCurDataPosition() const
{
    // Length Bytes count (nLB)
    SECS_BYTE nLB = GetCurDataLBCount();
                    // throw SECSError::Length_Bytes_Count_Error();
  
    SECS_POSITION pPosition = m_pCurPos + 1;
    
    if ( GetCurDataType() != SEMI_L)
            // throw SECSError::Unknown_Type_Error();
    {
        pPosition += nLB;
    }
    return pPosition;
}


// Get NEXT (in current position) Data Item SEMI Secs type

eSEMISecsType CDataItem::GetNextDataType() const
{
    return GetCurDataType();
}

SECS_BYTE CDataItem::GetNextDataFormat() const
{
    return GetCurDataFormat();
}

SECS_BYTE CDataItem::GetNextDataLBCount() const
{
    return GetCurDataLBCount();
}

SECS_COUNT CDataItem::GetNextDataCount() const
{
    return GetCurDataCount();
}

SECS_COUNT CDataItem::GetNextBytesCount() const
{
    return GetCurBytesCount();
}

SECS_COUNT CDataItem::GetNextCount() const
{ 
    return GetCurCount();
}

SECS_LENGTH CDataItem::GetNextDataLength() const
{
    return GetCurDataLength();
}

void CDataItem::GetNextDataValue (SECS_COUNT lCount,
                                  SECS_SIZE nSECSTypeSize,
                                  void* pData) const
throw(SECSError::SECS_error)
{
    if ((m_pCurPos - m_pDataItemBuffer) + lCount * nSECSTypeSize > 
        m_uiBufferActualLength)
    {
        throw SECSError::SECS_size_error();
    }

    GetDataValue(m_pCurPos, lCount, nSECSTypeSize, pData);
}

SECS_COUNT CDataItem::DeleteFirstDataItems(int nDataItems /*=1*/)
{
    SetBeginforGetValue();
  
    int iDItem = 0;
    for (iDItem = 0; iDItem < nDataItems; iDItem++ )
    {
        if ((int)m_lCurAvailableTextLen < 0)
            return (SECS_COUNT)iDItem;

        eSEMISecsType pSEMISecsType = GetCurDataType();

        // Length Bytes count (nLB)
        SECS_BYTE nLB = GetCurDataLBCount();
                            // throw SECSError::Length_Bytes_Count_Error();

        SECS_SIZE sizeDelete = 1 + nLB;
        if ( pSEMISecsType != SEMI_L)
        {
            // Get Data Value Length in bytes (nBytesCount)
            sizeDelete += GetCurBytesCount();
        }

        m_uiBufferActualLength -= sizeDelete;
        memcpy( m_pDataItemBuffer, m_pDataItemBuffer + sizeDelete,
                                                m_uiBufferActualLength);

        m_lCurAvailableTextLen -= sizeDelete;
    }

    return (SECS_COUNT)iDItem;
}

SECS_COUNT CDataItem::GetValue(eSEMISecsType pSEMISecsType,
                               void* pValue /*=NULL*/)  const
throw(SECSError::SECS_error)
{
    return GetFirstValue(pSEMISecsType, pValue);  
                        //throw SECSError::Different_Types_Error();
}

// Get First Data Item Value

SECS_COUNT CDataItem::GetFirstValue(eSEMISecsType pSEMISecsType,
                                    void* pValue /*=NULL*/) const
throw(SECSError::SECS_error)                                    
{
    SetBeginforGetValue();
    return GetNextValue(pSEMISecsType,pValue);
                //throw SECSError::Different_Types_Error();
}

SECS_COUNT CDataItem::GetFirstValueEx(eSEMISecsType pSEMISecsType,
                                      void* pValue,
                                      SECS_COUNT nReqCount /*=-1*/) const
throw(SECSError::SECS_error)
{
    SetBeginforGetValue();
    return GetNextValueEx(pSEMISecsType, pValue, nReqCount);
}

SECS_COUNT CDataItem::GetNextValueEx(eSEMISecsType pSEMISecsType,
                                     void* pValue,
                                     SECS_COUNT nReqCount/*=-1*/) const
throw(SECSError::SECS_error)
{
    SECS_COUNT nCount = GetCurCount();
    if (nReqCount >= 0 && nReqCount != nCount)
    {
        throw SECSError::SECS_size_error();
    }
    return GetNextValue(pSEMISecsType, pValue);
}


///////////////////////////////////////////////////////////////////////////////
//  SECS_COUNT CDataItem::GetNextValue(eSEMISecsType pSEMISecsType,
//                                          void* pValue /*=NULL*/)
//
//  Description:        Get next Data Item value(s)
//
//  Arguments:  IN      eSEMISecsType pSEMISecsType -
//                      SEMI SECS Data Type
//
//              OUT     void* pValue -
//                      Pointer to the buffer for a value set of this Data Item
//
//  Return Value:       SECS_COUNT: number of gotten values or error code.
//
//  Comments:           This function gets value(s) from next Data Item Body
//                      and place it in the buffer
//                      if Data Item has different SEMI data type than given
//                      as parameter the exception
//                      SECSError::different_types_error is thrown.
//
///////////////////////////////////////////////////////////////////////////////
/**
* This function gets values from next Data Item Body and place them in 
* the buffer.
*
* @param pSEMISecsType SEMI Data Type (Format Code).
*
* @param pValue A pointer to the buffer.
*
* @throws   SECSError::different_types_error
*           if Data Item has different SEMI data type than given as parameter.
*
* @throws   SECSError::length_bytes_count_error
*
* @return The number of gotten values or error code.
*/
SECS_COUNT CDataItem::GetNextValue(eSEMISecsType pSEMISecsType,
                                   void* pValue /*=NULL*/) const
throw(SECSError::SECS_error)
{
    m_nReadValueLength = 0;

    SECS_COUNT lCount = 0;
    if ((int)m_lCurAvailableTextLen < 0 )
        throw SECSError::no_data_item();

    eSEMISecsType pRealDataType = GetNextDataType();
    if (pRealDataType != pSEMISecsType )
        throw SECSError::different_types_error();
  
    // Length Bytes count (nLB)
    SECS_BYTE nLB = GetNextDataLBCount();     
                // throw SECSError::length_bytes_count_error();
  
    // Get Data Value Length in bytes (nBytesCount)
    SECS_SIZE nBytesCount = GetNextBytesCount();
    m_pCurPos ++; m_lCurAvailableTextLen --;    // for FORMAT (with) nLB
    m_pCurPos += nLB;
    m_lCurAvailableTextLen -= static_cast<SECS_LENGTH>(nLB);
    m_nReadValueLength += 1 + static_cast<SECS_LENGTH>(nLB);

    if ((int)m_lCurAvailableTextLen < 0)
        //return SECS_ERRSS;      // SECS Size Error
        throw SECSError::SECS_size_error();

    SECS_SIZE nSECSTypeSize = GetSECSTypeSize(pSEMISecsType);
    lCount = nBytesCount / static_cast<SECS_COUNT>(nSECSTypeSize);

    if (pSEMISecsType == SEMI_L)
        return lCount;

    // Get Data Values
    GetNextDataValue(lCount, nSECSTypeSize, pValue);

    m_lCurAvailableTextLen -= nBytesCount;
    m_nReadValueLength += nBytesCount;

    if ((int)m_lCurAvailableTextLen < 0)
        throw SECSError::end_of_data_item();

    return lCount;
}

void CDataItem::GetValueAsString(std::string& stringValue,
                                 char cDelimiter /*=' '*/) const
throw(SECSError::SECS_error)
{
    if (!IsNextValueExist())
    {
        stringValue.assign("");
        return;
    }

    std::string strValue;

    eSEMISecsType SEMISecsType = GetCurDataType();
    SECS_COUNT nCurCount = GetCurDataCount();
    
    SECS_POSITION pCurDataPosition = GetCurDataPosition();
  
    SECS_SIZE  nElSize = GetSECSTypeSize(SEMISecsType);   
    
    unsigned char* pData = (unsigned char*)calloc(nCurCount + 1, nElSize);
    
    if (SEMISecsType != SEMI_L)
        GetDataValue(pCurDataPosition, nCurCount, nElSize, pData);
    
    ConvValuesToString(SEMISecsType, nCurCount, pData, strValue, cDelimiter);

    if (pData)
    {
        free(pData);    pData = NULL;
    }

    stringValue.assign(strValue.c_str());
}

void CDataItem::GetDataValue(SECS_POSITION& pCurPos, SECS_COUNT lCount,
                             SECS_SIZE nSECSTypeSize, void* pData)
throw(SECSError::SECS_error)
{
    if (pData == NULL)
    {
        throw SECSError::get_value_error();
    }
    // Data Values
    SECS_BYTE* pbData = (SECS_BYTE*)pData;
    for (SECS_COUNT iL = 0; iL < lCount; iL++)
    {
        SECS_BYTE* pDataValue = pCurPos;
        pDataValue  += nSECSTypeSize - 1;
        for (SECS_SIZE iB=0; iB < nSECSTypeSize; iB++)
        {
            *(pbData++) = *(pDataValue--);
        }
        pCurPos += nSECSTypeSize;
    }
}

void CDataItem::SetDataValue(SECS_POSITION& pCurPos, 
                             SECS_COUNT lCount,
                             SECS_SIZE nSECSTypeSize,
                             const void* pData)
{
    // Write Data Item Values
    for (SECS_COUNT iL=0; iL < lCount; iL++)
    {
        SECS_BYTE*  pDataValue = (SECS_BYTE*)pData + (iL+1)*nSECSTypeSize - 1;
        for (SECS_SIZE iB=0; iB < nSECSTypeSize; iB++)
        {
            *(pCurPos++) = *(pDataValue--);
        }
    }
}

SECS_COUNT CDataItem::SetValue(eSEMISecsType SEMISecsType,
                               const void* pValue, SECS_COUNT lCount)
throw(SECSError::SECS_error)
{
    return SetFirstValue( SEMISecsType, pValue,lCount);
                //throw SECSError::SECS_size_error();
}

SECS_COUNT CDataItem::SetFirstValue(eSEMISecsType SEMISecsType,
                                    const void* pValue, SECS_COUNT lCount)
throw(SECSError::SECS_error)
{
    SetBeginforSetValue();
    return SetNextValue( SEMISecsType, pValue, lCount);
            //throw SECSError::SECS_size_Error();
}

SECS_COUNT CDataItem::SetNextValue(eSEMISecsType SEMISecsType,
                                   const void* pValue,
                                   SECS_COUNT lCount)
throw(SECSError::SECS_error)
{
    m_nWrittenValueLength = 0;

    SECS_BYTE nLB = 1;
    if ( lCount <= 0xFF )           nLB = 0x01;
    else if ( lCount <= 0xFFFF )    nLB = 0x02;
    else                            nLB = 0x03;

    // Write FORMAT (Item Header)
    if (m_lCurAvailableTextLen < static_cast<SECS_LENGTH>(1 + nLB))
        if (!IncreaseBuffer(DATAITEM_BUF_MIN_SIZE))    //1 + nLB))
            throw SECSError::SECS_size_error();
  
    SECS_BYTE uiFORMAT = (SEMISecsType << 2) + nLB;
    *m_pCurPos = uiFORMAT;
    m_pCurPos ++;
    m_lCurAvailableTextLen --;
    m_uiBufferActualLength ++;
    m_nWrittenValueLength ++;

    // Write Length bytes (Item Header)
    SECS_SIZE nSECSTypeSize = GetSECSTypeSize (SEMISecsType); 
    SECS_SIZE nBytesCount = lCount * static_cast<SECS_COUNT>(nSECSTypeSize);

    SECS_POSITION pUC = ((SECS_POSITION)(&nBytesCount)) + nLB - 1;
    for ( SECS_BYTE i=0; i<nLB; i++)
    {
        *(m_pCurPos++) = *(pUC--);
    }
    m_lCurAvailableTextLen -= static_cast<SECS_LENGTH>(nLB);
    m_uiBufferActualLength +=  static_cast<SECS_LENGTH>(nLB);
    m_nWrittenValueLength +=  static_cast<SECS_LENGTH>(nLB);

    // Item Body
    if ( SEMISecsType != SEMI_L)
    {
        // Data Values
        if (m_lCurAvailableTextLen < static_cast<SECS_LENGTH>(nBytesCount))
            if ( !IncreaseBuffer(nBytesCount) )
                throw SECSError::SECS_size_error();

        SetDataValue(m_pCurPos,lCount,nSECSTypeSize, pValue);

        m_lCurAvailableTextLen -= static_cast<SECS_LENGTH>(nBytesCount);
        m_uiBufferActualLength += static_cast<SECS_LENGTH>(nBytesCount);
        m_nWrittenValueLength += static_cast<SECS_LENGTH>(nBytesCount);
    }

    return lCount;
}


void CDataItem::CatDataItem(const CDataItem* paDataItem)
throw(SECSError::SECS_error)
{
    SECS_LENGTH nLength = paDataItem->GetActualLength();
    if (m_lCurAvailableTextLen < nLength)
    {
        if ( !IncreaseBuffer(nLength) )
            throw SECSError::SECS_size_error();
    }
  
    SECS_BYTE* paBuffer = paDataItem->GetBuffer();
  
    memcpy(m_pCurPos, paBuffer, nLength);
  
    m_lCurAvailableTextLen -= nLength;
    m_uiBufferActualLength += nLength;
    m_pCurPos += nLength;
}

void CDataItem::ConvValuesToString(eSEMISecsType eType,
                                   SECS_COUNT lCount,
                                   const void* pDataBuffer,
                                   std::string& strValue,
                                   char cDelimiter /*=' '*/)
{
    if (eType == SEMI_L)
        ConvLValueToString(eType, lCount, strValue);
    else if (eType == SEMI_A)
        ConvAValueToString(eType, lCount, pDataBuffer, strValue);
    else
        ConvNoALValueToString(eType, lCount, pDataBuffer, strValue, cDelimiter);
}

void CDataItem::ConvLValueToString(eSEMISecsType eType,
                                   SECS_COUNT lCount,
                                   std::string& strValue)
{
    if ( eType != SEMI_L )
    {
        strValue = "";//.erase();
        return;
    }
    ConvertScalarValueToString(&lCount, SEMI_I4, strValue);
}

void CDataItem::ConvAValueToString(eSEMISecsType eType,
                                   SECS_COUNT lCount,
                                   const void* pDataBuffer,
                                   std::string& strValue)
{
    strValue = "";
    if ( eType != SEMI_A )
        return;

    if ( lCount > 0)
    {
        char* pValue = NULL;
        SECS_COUNT nWidth = 72;
        if (lCount <= nWidth)
        {
            pValue = new char[lCount + 1];
            memcpy(pValue, pDataBuffer, lCount);
            pValue[lCount] = 0x00;
        }
        else
        {
            char* pPrefix = "            \"";   char* pSuffix = "\"\n";
            size_t nPrefixLength = strlen(pPrefix);
            size_t nSuffixLength = strlen(pSuffix);
            int nTransfers = lCount/nWidth;
            int nRemainder = lCount % nWidth;;
            SECS_SIZE nSize = 
                nTransfers*(nPrefixLength + nSuffixLength) + nSuffixLength + lCount;
            pValue = new char[nSize + 1];
            char* pPosValue = pValue;
            char* pPosDataBuffer = (char*)pDataBuffer;

            memcpy(pValue, pDataBuffer, nWidth);
            pPosValue += nWidth;
            pPosDataBuffer += nWidth;
            for (int iT = 1; iT <= nTransfers; iT++)
            {
                memcpy(pPosValue, pSuffix, nSuffixLength);
                pPosValue += nSuffixLength;
                memcpy(pPosValue, pPrefix, nPrefixLength);
                pPosValue += nPrefixLength;
                if (iT == nTransfers)
                    nWidth = nRemainder;
                memcpy(pPosValue, pPosDataBuffer, nWidth);
                pPosValue += nWidth;
                pPosDataBuffer += nWidth;
            }
            memcpy(pPosValue, "\"", 1);
            pPosValue += 1;
            *pPosValue = 0x00;
        }

        format(strValue, "%s", pValue );
        delete[] pValue;
    }
}

void CDataItem::ConvNoALValueToString(eSEMISecsType eType,
                                      SECS_COUNT lCount,
                                      const void* pDataBuffer,
                                      std::string& strValue,
                                      char cDelimiter)
{
    SECS_COUNT nCount = lCount;
                
    SECS_SIZE  nElSize = CDataItem::GetSECSTypeSize(eType);

    unsigned char* pValue = (unsigned char*)pDataBuffer;
    strValue = "";
    if ( nCount > 0 )
    {
        for (SECS_COUNT iVar=0; iVar < nCount; iVar++)
        {
            unsigned char* pVarValue = pValue + iVar*nElSize;
            std::string strCurStrVal;
            ConvertScalarValueToString(pVarValue, eType, strCurStrVal);
            if (iVar != 0)
                strValue += cDelimiter;
            strValue += strCurStrVal;
        }
    }
}

void CDataItem::ConvertScalarValueToString(const void* pScalarVariable,
                                           eSEMISecsType SecsType,
                                           std::string& sValue)
{
    switch(SecsType)
    {
    case SEMI_L:
        format(sValue, "[%u]", *((unsigned char*)pScalarVariable) );
        break;
    case SEMI_B:
        format(sValue, "0x%02x", *((unsigned char*)pScalarVariable) );
        break;
    case SEMI_BOOL:
        format(sValue, "%s", 
                       *((unsigned char*)pScalarVariable)? "TRUE" :"FALSE");
        break;
    case SEMI_A:
            //"No Scalar Value ");
        format(sValue, "%c", *((unsigned char*)pScalarVariable) );
        break;
    case SEMI_J:
            //"No Scalar Value ");
        format(sValue, "%c", *((unsigned char*)pScalarVariable) );
        break;

    case SEMI_I8:
        #ifdef  WIN32
            format(sValue, "%I64d", *((__int64*)pScalarVariable) );
        #else
            format(sValue, "%ld", *((long long*)pScalarVariable) );
        #endif
        break;
    case SEMI_I1:
        format(sValue, "%i", *((char*)pScalarVariable) );
        break;
    case SEMI_I2:
        format(sValue, "%hd", *((short*)pScalarVariable) );
        break;
    case SEMI_I4:
        format(sValue, "%i", *((int*)pScalarVariable) );
        break;

    case SEMI_F8:
        format(sValue, "%lg", *((double*)pScalarVariable) );
        break;
    case SEMI_F4:
        format(sValue, "%g", *((float*)pScalarVariable) );
        break;

    case SEMI_U8:
        #ifdef  WIN32
            format(sValue, "%I64u", *((unsigned __int64*)pScalarVariable) );
        #else
            format(sValue, "%lu", *((unsigned long long*)pScalarVariable) );
        #endif
        break;
    case SEMI_U1:
        format(sValue, "%u", *((unsigned char*)pScalarVariable) );
        break;
    case SEMI_U2:
        format(sValue, "%hu", *((unsigned short*)pScalarVariable) );
        break;
    case SEMI_U4:
        format(sValue, "%u",  *((unsigned int*)pScalarVariable) );
        break;

    default:
        format(sValue, "Invalid Value ");
    }
}


//////////  end of SECS  -> SML ////////////////////////////


eSEMIGroupType CDataItem::GetGroupType(eSEMISecsType eSEMIType)
{
    eSEMIGroupType nGroupCode;
    unsigned char sType = (unsigned char)eSEMIType;

    nGroupCode = (eSEMIGroupType)(sType >> 3);

    return nGroupCode;
}

// Is End of data item.
bool  CDataItem::isEODI() const
{
    bool bIsEODI = false;
    if (m_pCurPos >= m_pDataItemBuffer + m_uiBufferActualLength)
        bIsEODI = true; //The end of data item is reached.
    return bIsEODI;
}

void CDataItem::SetFirstDataItem(const CDataItem& aDataItem)
throw(SECSError::SECS_error)
{
    SetBeginforSetValue();
    SetNextDataItem(aDataItem);
}

void CDataItem::SetNextDataItem(const CDataItem& aDataItem)
throw(SECSError::SECS_error)
{
    CatDataItem(&aDataItem);
}


void CDataItem::GetFirstDataItem(CDataItem& aDataItem) const
throw(SECSError::SECS_error)
{
    SetBeginforGetValue();
    GetNextDataItem(aDataItem);
}

void CDataItem::GetNextDataItem(CDataItem& aDataItem) const
throw(SECSError::SECS_error)
{
    if (isEODI())
        throw SECSError::end_of_data_item();

    eSEMISecsType pSEMISecsType = GetCurDataType();

    // Length Bytes count (nLB)
    SECS_BYTE nLB = GetCurDataLBCount();
    // throw SECSError::Length_Bytes_Count_Error();

    SECS_SIZE uiSize = 1 + nLB;
    if ( pSEMISecsType != SEMI_L)
    {
        // Get Data Value Length in bytes (nBytesCount)
        uiSize += GetCurBytesCount();
    }
    else
    {
        SECS_LENGTH uiListLength = GetListLength(m_pCurPos);
        uiSize = uiListLength;
    }

    SECS_BYTE*  pNewBuffer = new SECS_BYTE[uiSize + 1];
    memcpy(pNewBuffer, m_pCurPos, uiSize);
    CDataItem diTemp(pNewBuffer, uiSize);
    aDataItem = diTemp;
    delete[] pNewBuffer;

    m_pCurPos += uiSize;
    m_lCurAvailableTextLen -= uiSize;
}

SECS_SIZE CDataItem::retrieveFirstDataItem(CDataItem& aDataItem, bool bList) const
throw(SECSError::SECS_error)
{
    m_uiRetrieveOffset = 0;
    return retrieveDataItem(aDataItem, bList);
}

SECS_SIZE CDataItem::retrieveNextDataItem(CDataItem& aDataItem, bool bList)  const
throw(SECSError::SECS_error)
{
    return retrieveDataItem(aDataItem, bList);
}

SECS_SIZE CDataItem::retrieveDataItem(CDataItem& aDataItem, bool bList) const
throw(SECSError::SECS_error)
{
    SECS_SIZE uiSize = 0;

    SECS_POSITION pPos = m_pDataItemBuffer + m_uiRetrieveOffset;
    SECS_LENGTH uiActLength = m_uiBufferActualLength;//  lCurAvailableTextLen;

    SECS_SIZE uiNewSize = uiActLength - m_uiRetrieveOffset;
    if (uiNewSize == 0)
        return uiSize;

    eSEMISecsType pSEMISecsType = GetPosDataType(pPos);
    if (pSEMISecsType == SEMI_UNKNOWN)
        throw SECSError::unknown_type_error();


    // Length Bytes count (nLB)
    SECS_BYTE nLB = GetPosDataLBCount(pPos);
    // throw SECSError::Length_Bytes_Count_Error();

    uiSize = 1 + nLB;   //if (pSEMISecsType == SEMI_L && !bList)
    if ( pSEMISecsType == SEMI_L && bList)
    {
        SECS_LENGTH uiListLength = GetListLength(pPos);
        uiSize = uiListLength;
    }
    else if (pSEMISecsType != SEMI_L)
    {
        // Get Data Value Length in bytes (nBytesCount)
        uiSize += GetDataValueLength(nLB, pPos + 1);
    }

    uiNewSize = uiSize;
    SECS_BYTE*  pNewBuffer = new SECS_BYTE[uiNewSize + 1];
    memcpy(pNewBuffer, pPos, uiNewSize);
    CDataItem diTemp(pNewBuffer, uiNewSize);
    aDataItem = diTemp;
    delete[] pNewBuffer;

    m_uiRetrieveOffset += uiSize;

    return uiSize;
}


void CDataItem::Validate(CDataItem& diItem)
throw(SECSError::SECS_error)
{
    CDataItem diTemp = diItem;

    diTemp.SetBeginforGetValue();

    if (diTemp.GetAvailableLength() > 0)
    {
        eSEMISecsType nType = diTemp.GetCurDataType();
        if (nType == SEMI_UNKNOWN)
        {
            throw SECSError::unknown_type_error();
        }

        if (nType == SEMI_L)
        {
            if (!isListFilled(diTemp))
            {
                throw SECSError::list_count_error();
            }
        }
        else
        {
            isValid_NoL(diTemp, nType);
        }
    }

    if (!diTemp.isEODI())
        throw SECSError::data_item_overflow_error();
}

bool CDataItem::isListFilled(CDataItem& diItem)
throw(SECSError::SECS_error)    //throw(SECSError::unknown_type_error)
{
    int nL_Count =  diItem.GetNextValue(SEMI_L);
    //  throw(SECSError::different_types_error)
    bool bListFilled = false;

    int iList = 0;
    if ( nL_Count <= 0 )
    {       
        bListFilled = true;
    }

    while ( (!bListFilled ) && (diItem.GetAvailableLength() > 0 ) )
    {
        eSEMISecsType nType = diItem.GetNextDataType();
        if (nType == SEMI_UNKNOWN)
        {
            throw SECSError::unknown_type_error();
        }

        if ( nType == SEMI_L )
        {
            if (!isListFilled(diItem))
                continue;
        }
        else
        {
            isValid_NoL(diItem, nType);
        }

        iList ++;
        if ( iList >= nL_Count)
        {
            bListFilled = true;
        }
    }

    return bListFilled;
}

bool CDataItem::isValid_NoL(CDataItem& diItem,
                            eSEMISecsType nType)
{
    SECS_LENGTH nLength = diItem.GetCurBytesCount();
    // throw(SECSError::length_bytes_count_error)
    SECS_BYTE* pValue = NULL;

    pValue = new SECS_BYTE[nLength];
    diItem.GetNextValue(nType, pValue);
            // throw(SECSError::different_types_error)
    delete[] pValue;
    return true;
}



SECS_POSITION CDataItem::getFirstItemPos() const
throw(SECSError::SECS_error)
{
    if (!m_uiBufferActualLength)
        throw SECSError::no_data_item();

    m_uiRetrieveOffset = 0;
    return m_pDataItemBuffer;
}

SECS_POSITION CDataItem::getNextItemPos() const
throw(SECSError::SECS_error)
{
    if (isEODI())
        throw SECSError::end_of_data_item();

    SECS_POSITION pPrevItemPos = m_pDataItemBuffer + m_uiRetrieveOffset;

    // get length of previous item.
    SECS_LENGTH uidiLength = 1;
    SECS_BYTE sbLB = GetPosDataLBCount(pPrevItemPos);
                           //throw(SECSError::length_bytes_count_error)
    SECS_LENGTH uiLength = sbLB;
    eSEMISecsType nSEMI_Type = GetPosDataType(pPrevItemPos);
    if (nSEMI_Type != SEMI_L)
    {
        uiLength += CDataItem::GetDataValueLength(sbLB, pPrevItemPos + 1);
    }
    uidiLength += uiLength;

    // next item position and offset
    SECS_POSITION pNextItemPos = NULL;
    m_uiRetrieveOffset += uidiLength;
    if (m_uiRetrieveOffset < m_uiBufferActualLength)
    {
        pNextItemPos = pPrevItemPos + uidiLength;
    }
    else
    {
        throw SECSError::no_data_item();
    }

    return pNextItemPos;
}

// get length of the data item Value (or Count for List) field for item in 
//given position
SECS_LENGTH CDataItem::getPosValuesLength(SECS_POSITION pdiPos) const
throw(SECSError::SECS_error)
{
    SECS_BYTE sbLB = GetPosDataLBCount(pdiPos);
                     //throw(SECSError::length_bytes_count_error)

    eSEMISecsType nSEMI_Type = GetPosDataType(pdiPos);
    
    SECS_LENGTH uiDataLength = sbLB;
    if (nSEMI_Type != SEMI_L)
    {
        uiDataLength = CDataItem::GetDataValueLength(sbLB, pdiPos + 1);
    }

    return uiDataLength;
}

// get length (DataLength) of the Value field for item in given position
SECS_LENGTH CDataItem::getPosDataLength(SECS_POSITION pdiPos) const
throw(SECSError::SECS_error)
{
    SECS_BYTE sbLB = GetPosDataLBCount(pdiPos);
                     //throw(SECSError::length_bytes_count_error)

    eSEMISecsType nSEMI_Type = GetPosDataType(pdiPos);
    
    SECS_LENGTH uiDataLength = 0;//sbLB;
    if (nSEMI_Type != SEMI_L)
    {
        uiDataLength = CDataItem::GetDataValueLength(sbLB, pdiPos + 1);
    }

    return uiDataLength;
}


SECS_LENGTH CDataItem::getAllDataLength() const
throw(SECSError::SECS_error)
{
    SECS_LENGTH uidiDataLength = 0;
    SECS_POSITION pItemPos = getFirstItemPos();
    while (pItemPos)
    {
        uidiDataLength += getPosDataLength(pItemPos);
        pItemPos = getNextItemPos();
    }

    return uidiDataLength;
}


SECS_POSITION CDataItem::getFirstDataItemPos() const
throw(SECSError::SECS_error)
{
    return getFirstItemPos();
}

SECS_POSITION CDataItem::getNextDataItemPos() const
throw(SECSError::SECS_error)
{
    if (isEODI())
        throw SECSError::end_of_data_item();

    SECS_POSITION pPrevItemPos = m_pDataItemBuffer + m_uiRetrieveOffset;

    // get length of previous item.
    SECS_LENGTH uidiLength = 1;
    SECS_BYTE sbLB = GetPosDataLBCount(pPrevItemPos);
                                //throw(SECSError::length_bytes_count_error)
    SECS_LENGTH uiLength = sbLB;
    eSEMISecsType nSEMI_Type = GetPosDataType(pPrevItemPos);
    if (nSEMI_Type != SEMI_L)
    {
        uiLength += CDataItem::GetDataValueLength(sbLB, pPrevItemPos + 1);
    }
    else
    {
        uidiLength = 0;
        uiLength = GetListLength(pPrevItemPos);
    }
    uidiLength += uiLength;

    // next item position and offset
    SECS_POSITION pNextItemPos = NULL;
    m_uiRetrieveOffset += uidiLength;
    if (m_uiRetrieveOffset <= m_uiBufferActualLength)
    {
        pNextItemPos = pPrevItemPos + uidiLength;
    }
    else
    {
        throw SECSError::no_data_item();
    }

    return pNextItemPos;
}


void CDataItem::skipDataItem(int nCount /*=1*/) const
throw(SECSError::SECS_error)
{
    SECS_POSITION pCurPos = NULL;
    int iCount = 0;
    if (nCount > 0)
    {
        if (!m_uiBufferActualLength)
            throw SECSError::no_data_item();

        pCurPos = GetCurPosition();
        if (pCurPos)
        {
            // update m_uiRetrieveOffset after possible get value.
            m_uiRetrieveOffset = pCurPos - GetBuffer();
        }
        else
            throw SECSError::no_data_item();
    }

    for (iCount = 0; iCount < nCount; iCount++)
    {
        if (pCurPos)
        {
            // updates also m_uiRetrieveOffset
            SECS_POSITION pNextItemPos = getNextDataItemPos();
            m_pCurPos = pNextItemPos;
        }
        else
        {
            throw SECSError::end_of_data_item();
        }
        pCurPos = GetCurPosition();
    }
}
