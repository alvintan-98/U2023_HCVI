//*****************************************************************************
//
//  Revision Information:
//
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

#include "secsapi.h"

#ifdef WIN32
#include <WINDOWS.H>
#include <MALLOC.H>
#endif


///////////////////////////////////////////////////////////////////////////////
//  CSECSMsg::CSECSMsg(const CSECSMsg& aCSECSMsg)
//
//  Description:        copy constructor
//
//  Arguments:  IN      const CSECSMsg& aCSECSMsg -
//                      An existing CSECSMsg object to be copied into this
//                      CSECSMsg object.
//
//              OUT     N/A                   
//
//  Return Value:       N/A
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
CSECSMsg::CSECSMsg(const CSECSMsg& aCSECSMsg)
{
    nBufferLength = aCSECSMsg.nBufferLength;
    nBufferMaxLength = aCSECSMsg.nBufferMaxLength;

    pBuffer = new SECS_BYTE[nBufferMaxLength];
    memset(pBuffer, 0, nBufferMaxLength);
    bAllocBuffer = true;

    pHeader = pBuffer + MSGLENGTH_BYTES;
    pTextBuffer = pHeader + MSGHEADER_BYTES;

    nTextLength = nBufferLength - MSGLENGTH_BYTES - MSGHEADER_BYTES;

    memcpy(pBuffer, aCSECSMsg.pBuffer, nBufferLength);
  
    SECS_LENGTH     lCurAvailableTextLen = nTextLength;

    pDataItem = new CDataItem(pTextBuffer,lCurAvailableTextLen);
}

///////////////////////////////////////////////////////////////////////////////
//  CSECSMsg::CSECSMsg(CSECSMsg* pSECSMsg)
//
//  Description:        CSECSMsg object constructor
//
//  Arguments:  IN      CSECSMsg* pSECSMsg -
//                      The pointer to an existing CSECSMsg object.
//
//              OUT     N/A                   
//
//  Return Value:       N/A
//
//  Comments:           Method constructs a CSECSMsg object by an existing 
//                      CSECSMsg object.
//                      In case that the pointer to the existing CSECSMsg 
//                      object is equal to NULL the exception 
//                      SECSError::empty_message_error is throwed.
//
///////////////////////////////////////////////////////////////////////////////
CSECSMsg::CSECSMsg(CSECSMsg* pSECSMsg)
    throw(SECSError::empty_message_error)
{
    if (pSECSMsg == NULL)
    {
        throw SECSError::empty_message_error();
    }

    nBufferMaxLength = pSECSMsg->nBufferMaxLength;

    nBufferLength = pSECSMsg->nBufferLength;

    pBuffer = new SECS_BYTE[nBufferLength];
    memset(pBuffer, 0, nBufferLength);
    bAllocBuffer = true;

    pHeader = pBuffer + MSGLENGTH_BYTES;
    pTextBuffer = pHeader + MSGHEADER_BYTES;

    memcpy(pBuffer, pSECSMsg->pBuffer, nBufferLength);

    nTextLength = pSECSMsg->GetTextLength();

    pDataItem = new CDataItem(pTextBuffer,nTextLength);
}

///////////////////////////////////////////////////////////////////////////////
//  CSECSMsg::CSECSMsg(SECS_BYTE aStream,
//                      SECS_BYTE aFunction,
//                      SECS_BYTE aWBit,
//                      SECS_BYTE* pSendingMesgBuffer,
//                      SECS_LENGTH lMsgMaxLength)
//            throw SECSError::empty_message_error();
//
//  Description:        CSECSMsg object constructor.
//
//  Arguments:  IN      SECS_BYTE aStream -
//                      Message stream number.
//
//                      SECS_BYTE aFunction -
//                      Message function number.
//
//                      SECS_BIT aWBit -
//                      Message W-Bit value.
//
//                      SECS_LENGTH lMsgMaxLength -
//                      the maximum length of the buffer, which contains the
//                      SECS-II message.
//
//              OUT     SECS_BYTE* pSendingMesgBuffer -
//                      The pointer to Sending message buffer.
//
//  Return Value:       N/A
//
//  Comments:           Method constructs a CSECSMsg object in the given.
//                      message sending buffer.
//                      In case that the given message buffer length is less 
//                      than the count of bytes for SECS Message Length bytes 
//                      and SECS message header the exception 
//                      SECSError::empty_message_error is thrown.
//
///////////////////////////////////////////////////////////////////////////////
CSECSMsg::CSECSMsg(SECS_BYTE aStream,SECS_BYTE aFunction,SECS_BIT aWBit,
                   SECS_BYTE* pSendingMesgBuffer,SECS_LENGTH lMsgMaxLength)
            throw(SECSError::empty_message_error)
{
    if (pSendingMesgBuffer == NULL  || 
        lMsgMaxLength < MSGLENGTH_BYTES + MSGHEADER_BYTES)
    {
        throw SECSError::empty_message_error();
    }
    
    // Forms SECS message structure to send
    nBufferMaxLength = lMsgMaxLength;

    pBuffer = pSendingMesgBuffer;
    pHeader = pBuffer + MSGLENGTH_BYTES;
    pTextBuffer = pHeader + MSGHEADER_BYTES;

    //Set some Header Fields
    // RBit | Device ID
        ////SetDeviceRBit();
    // W-Bit | Stream
    SetWBit(aWBit);
    SetStream(aStream);
    SetFunction(aFunction);
  
    SetPSType(0x00,0x00);

    nBufferLength = MSGLENGTH_BYTES + MSGHEADER_BYTES;
    nTextLength = 0;
  
    SetMSGLengthField();

    SECS_LENGTH  lCurAvailableTextLen = 
                    lMsgMaxLength - MSGLENGTH_BYTES - MSGHEADER_BYTES;
    bAllocBuffer = false;
    pDataItem = new CDataItem(pTextBuffer,lCurAvailableTextLen);
    pDataItem->SetBeginforSetValue();
}

///////////////////////////////////////////////////////////////////////////////
//  CSECSMsg::CSECSMsg( SECS_BYTE* pReceivedBuffer,
//                      SECS_LENGTH lMsgMaxLength)
//            throw SECSError::empty_message_error();
//
//  Description:        CSECSMsg object constructor
//
//  Arguments:  IN      SECS_BYTE* pReceivedBuffer -
//                      Received Buffer address.
//
//                      SECS_LENGTH lMsgMaxLength -
//                      The maximum length of the buffer, which contains the
//                      SECS-II message.
//
//              OUT     N/A                   
//
//  Return Value:       N/A
//
//  Comments:           Constructor is used to process received SECS message.
//                      Throws the exceptions:
//                      SECSError::empty_message_error object
//                       if the given message buffer maximum available length 
//                       is less than the count of bytes for 
//                       SECS Message Length bytes and SECS message header
//                      SECSError::invalid_message_error
//                       if the message length by LTH Field before 
//                       message header buffer is less than the count of bytes 
//                       for SECS Message Length bytes and SECS message header.
//
///////////////////////////////////////////////////////////////////////////////
CSECSMsg::CSECSMsg(SECS_BYTE* pReceivedBuffer, SECS_LENGTH lMsgMaxLength)
            throw(SECSError::empty_message_error,
                  SECSError::invalid_message_error)
{
    if (pReceivedBuffer == NULL  || 
        lMsgMaxLength < MSGLENGTH_BYTES + MSGHEADER_BYTES)
    {
        throw SECSError::empty_message_error();
    }

    nBufferMaxLength = lMsgMaxLength;
    pBuffer = pReceivedBuffer;
    
    pHeader = pBuffer + MSGLENGTH_BYTES;
    pTextBuffer = pHeader + MSGHEADER_BYTES;

    //Get Message length by LTH Field before Header
    nBufferLength = GetLength();
    if (nBufferLength < MSGLENGTH_BYTES + MSGHEADER_BYTES)
    {
        throw SECSError::invalid_message_error();
    }

    nTextLength = nBufferLength - MSGLENGTH_BYTES - MSGHEADER_BYTES;

    bAllocBuffer = false;
  
    SECS_LENGTH     lCurAvailableTextLen = nTextLength;

    pDataItem = new CDataItem(pTextBuffer,lCurAvailableTextLen);
}

///////////////////////////////////////////////////////////////////////////////
//  CSECSMsg::~CSECSMsg(void)
//
//  Description:        CSECSMsg object destructor
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
CSECSMsg::~CSECSMsg(void)
{
    if ( bAllocBuffer )
        delete[] pBuffer;

    delete pDataItem;
}

///////////////////////////////////////////////////////////////
// Methods

///////////////////////////////////////////////////////////////////////////////
//  SECS_LENGTH CSECSMsg::GetBufferMaxLength() const
//
//  Description:        Get Buffer Maximum Available Length.
//                      This buffer may be allocated by Driver.
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       SECS_LENGTH: Buffer Maximum Available Length.
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
SECS_LENGTH CSECSMsg::GetBufferMaxLength() const
{
    return nBufferMaxLength;
}

// Set / Get SECS Message Length by Length field before Message Header

///////////////////////////////////////////////////////////////////////////////
//  void CSECSMsg::SetMSGLengthField(void)
//                 throw SECSError::buffer_access_error();
//
//  Description:        Set Message Length before Message Header.
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           This function sets Message Length. Message Length
//                      specifies the number of bytes in the Message Header
//                      plus the Message Text.
//                      Message Length is transmitted most significant byte
//                      first and least significant byte last.
//                      In case that the SECS Message buffer occupies the memory
//                      with denied access the exception 
//                      SECSError::buffer_access_error is throwed.
//
///////////////////////////////////////////////////////////////////////////////
void CSECSMsg::SetMSGLengthField(void)
        throw(SECSError::buffer_access_error)
{
    try
    {
        // Creates Length field (4 bytes for HSMS Message)
        SECS_LENGTH nMSGLength = nBufferLength - MSGLENGTH_BYTES;
        SECS_BYTE* pMSGLength = (SECS_BYTE*)&nMSGLength;
        SECS_BYTE* pMSGLengthBytes = pBuffer;
        for ( int i = 0; i < MSGLENGTH_BYTES; i++)
            SetMemValue(pMSGLengthBytes++, 0);

        pMSGLengthBytes = pBuffer + MSGLENGTH_BYTES - 1;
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

///////////////////////////////////////////////////////////////////////////////
//  SECS_LENGTH CSECSMsg::GetLength(void) const
//
//  Description:        Get whole SECS-II message length with length of LTH field
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       SECS_LENGTH: SECS-II message length with length of the
//                      LTH field
//
//  Comments:           The length is defined by LTH Length Bytes field value
//                      and the size of this field (MSGLENGTH_BYTES).
//                      Function throws a SECSError::buffer_access_error
//                      exception in case that the SECS Message buffer occupies
//                      the memory with denied access.
//
///////////////////////////////////////////////////////////////////////////////
SECS_LENGTH CSECSMsg::GetLength(void) const
        throw(SECSError::buffer_access_error)
{
    SECS_LENGTH  nMSGLength = 0;
    SECS_BYTE* pMSGLength = (SECS_BYTE*)(&nMSGLength);
    try
    {
        SECS_BYTE* pMSGLengthBytes = pBuffer + MSGLENGTH_BYTES - 1;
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

///////////////////////////////////////////////////////////////////////////////
//  void CSECSMsg::PrepareTransactionAbort(void)
//
//  Description:        Prepare Transaction Abort
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
void    CSECSMsg::PrepareTransactionAbort()
{
    nBufferLength = MSGLENGTH_BYTES + MSGHEADER_BYTES;
    nTextLength = 0;
  
    SetMSGLengthField();

    SetWBit( 0 );
    SetFunction( 0 );

    SECS_LENGTH     lCurAvailableTextLen = 0;
    bAllocBuffer = false;
    pDataItem->AttachBuffer(pTextBuffer, lCurAvailableTextLen);
}

///////////////////////////////////////////////////////////////////////////////
//  void    CSECSMsg::PrepareResponseBuffer(void)
//
//  Description:        Prepare response buffer to send secondary message
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
void    CSECSMsg::PrepareResponseBuffer()
{
    SECS_LENGTH lMsgMaxLength = nBufferMaxLength;

    nBufferLength = MSGLENGTH_BYTES + MSGHEADER_BYTES;
    nTextLength = 0;
  
    SetMSGLengthField();

    SetWBit( 0 );
    SetFunction( GetFunction() + 1);

    SECS_LENGTH     lCurAvailableTextLen = lMsgMaxLength - MSGHEADER_BYTES;
    bAllocBuffer = false;
    pDataItem->AttachBuffer(pTextBuffer, lCurAvailableTextLen);
}

///////////////////////////////////////////////////////////////////////////////
//  SECS_BYTE*  CSECSMsg::GetBuffer(void) const
//
//  Description:        Get pointer to buffer which contains the SECS message
//                      with LTH byte field
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       SECS_BYTE*: Pointer to whole SECS-II message buffer
//                      which following LTH byte field
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
SECS_BYTE*  CSECSMsg::GetBuffer(void) const
{
    return pBuffer;
}

///////////////////////////////////////////////////////////////////////////////
//  SECS_BYTE*  CSECSMsg::GetHeader(void) const
//
//  Description:        Get pointer to SECS-II message Header
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       SECS_BYTE*: Pointer to SECS-II message Header
//                      which following LTH byte field
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
SECS_BYTE*  CSECSMsg::GetHeader(void) const
{
    return pHeader;
}

///////////////////////////////////////////////////////////////////////////////
//  SECS_BIT    CSECSMsg::GetRBit(void) const
//
//  Description:        Get R-Bit value from SECS-II message Header
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       SECS_BIT: R-Bit value
//
//  Comments:           This function gets and returns the R-Bit value, which
//                      embedded in the field Device ID of the Message Header and
//                      defines the direction of the message
//                      (0 - host to equipment; 1 - equipment to host)
//
///////////////////////////////////////////////////////////////////////////////
SECS_BIT    CSECSMsg::GetRBit(void) const
{
    SECS_BYTE   Header_0 = GetMemValue(pHeader);
    return (Header_0 >> 7);
}

///////////////////////////////////////////////////////////////////////////////
//  SECS_WORD   CSECSMsg::GetDeviceId(void) const
//
//  Description:        Get Device ID value from SECS-II message Header
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       SECS_WORD: Device ID
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
SECS_WORD   CSECSMsg::GetDeviceId(void) const
{
    SECS_BYTE Header_0 = GetMemValue(pHeader);
    SECS_BYTE Header_1 = GetMemValue(pHeader + 1);
    SECS_WORD wDeviceID =  Header_1 + ((Header_0 & 0x7F) << 8);
    return wDeviceID;
}

///////////////////////////////////////////////////////////////////////////////
//  SECS_BIT    CSECSMsg::GetWBit(void) const
//
//  Description:        Get W-Bit value from SECS-II message Header
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       SECS_BIT: W-Bit value
//
//  Comments:           This function gets and returns the W-Bit value, which
//                      embedded in the Stream field and identifies whether a
//                      reply (for a Primary message) is expected.
//                      If W-Bit is "1" a reply is expected.
//                      If W-Bit is "0" no reply is expected.
//
///////////////////////////////////////////////////////////////////////////////
SECS_BIT    CSECSMsg::GetWBit(void) const
{
    SECS_BYTE pHeader_2 = GetMemValue(pHeader + 2);
    return ((pHeader_2 & 0x80) >> 7);
}

///////////////////////////////////////////////////////////////////////////////
//  SECS_BYTE   CSECSMsg::GetStream(void) const
//
//  Description:        Get stream number from SECS-II message Header
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       SECS_BYTE: stream number
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
SECS_BYTE   CSECSMsg::GetStream(void) const
{
    SECS_BYTE pHeader_2 = GetMemValue(pHeader + 2);
    return ( pHeader_2 & 0x7F );
}

///////////////////////////////////////////////////////////////////////////////
//  SECS_BYTE   CSECSMsg::GetFunction(void) const
//
//  Description:        Get function number from SECS-II message Header
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       SECS_BYTE: function number
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
SECS_BYTE   CSECSMsg::GetFunction(void) const
{
    SECS_BYTE Header_3 = GetMemValue(pHeader + 3);
    return Header_3;
}

//  static ////////////////////////////////////////////////////////////////////
//  SECS_LENGTH CSECSMsg::GetLength(const SECS_POSITION p_Buffer)
//            throw(SECSError::buffer_access_error)
//
//  Description:        Get whole SECS-II message length with length of LTH field
//
//  Arguments:  IN      const SECS_POSITION p_Buffer -
//                      A pointer to the SECS Message buffer, which is begun
//                      with SECS Message length bytes. 
//
//              OUT     N/A
//
//  Return Value:       SECS_LENGTH: SECS-II message length with length of the
//                      LTH field
//
//  Comments:           The length is defined by LTH Length Bytes field value
//                      and the size of this field (MSGLENGTH_BYTES).
//                      The exception SECSError::buffer_access_error is throwed 
//                      in case that the access is denied to pointed memory
//                      position.
//
///////////////////////////////////////////////////////////////////////////////
SECS_LENGTH CSECSMsg::GetLength(const SECS_POSITION p_Buffer)
            throw(SECSError::buffer_access_error)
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
//  SECS_BIT    CSECSMsg::GetWBit(const SECS_POSITION p_Buffer)
//
//  Description:        Get W-Bit value from SECS-II message buffer
//
//  Arguments:  IN      SECS_POSITION p_Buffer -
//                      A pointer to the SECS Message buffer, which is begun
//                      with SECS Message length bytes. 
//
//              OUT     N/A
//
//  Return Value:       SECS_BIT: W-Bit value
//
//  Comments:           This function gets and returns the W-Bit value, which
//                      embedded in the Stream field and identifies whether a
//                      reply (for a Primary message) is expected.
//                      If W-Bit is "1" a reply is expected.
//                      If W-Bit is "0" no reply is expected.
//
///////////////////////////////////////////////////////////////////////////////
SECS_BIT    CSECSMsg::GetWBit(const SECS_POSITION p_Buffer)
{
    SECS_POSITION p_Header = p_Buffer + MSGLENGTH_BYTES;
    SECS_BYTE Header_2 = GetMemValue(p_Header + 2);
    return ((Header_2 & 0x80) >> 7);
}

/// static ////////////////////////////////////////////////////////////////////
//  SECS_BYTE   CSECSMsg::GetStream(const SECS_POSITION p_Buffer)
//
//  Description:        Get stream number from SECS-II message Header
//
//  Arguments:  IN      SECS_POSITION p_Buffer -
//                      A pointer to the SECS Message buffer, which is begun
//                      with SECS Message length bytes. 
//
//              OUT     N/A
//
//  Return Value:       SECS_BYTE: stream number
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
SECS_BYTE   CSECSMsg::GetStream(const SECS_POSITION p_Buffer)
{
    SECS_POSITION p_Header = p_Buffer + MSGLENGTH_BYTES;
    SECS_BYTE Header_2 = GetMemValue(p_Header + 2);
    return ( Header_2 & 0x7F );
}

/// static ////////////////////////////////////////////////////////////////////
//  SECS_BYTE   CSECSMsg::GetFunction(const SECS_POSITION p_Buffer)
//
//  Description:        Get function number from SECS-II message Header
//
//  Arguments:  IN      SECS_POSITION p_Buffer -
//                      A pointer to the SECS Message buffer, which is begun
//                      with SECS Message length bytes. 
//
//              OUT     N/A
//
//  Return Value:       SECS_BYTE: function number
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
SECS_BYTE   CSECSMsg::GetFunction(const SECS_POSITION p_Buffer)
{
    SECS_POSITION p_Header = p_Buffer + MSGLENGTH_BYTES;
    SECS_BYTE Header_3 = GetMemValue(p_Header + 3);
    return Header_3;
}

///////////////////////////////////////////////////////////////////////////////
//  static SECS_BYTE   GetTicket     (const SECS_POSITION p_Buffer)
//
//  Description:        Get Ticket of SECS-II message
//
//  Arguments:  IN      const SECS_POSITION p_Buffer -
//                      A pointer to the SECS Message buffer, which is begun
//                      with SECS Message length bytes. 
//
//              OUT     N/A
//
//  Return Value:       SECS_TICKET: Ticket of SECS-II message
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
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

///////////////////////////////////////////////////////////////////////////////
//  SECS_BYTE   CSECSMsg::GetPType(void) const
//
//  Description:        Get PType (Presentation Type) value from SECS-II message
//                      Header
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       SECS_BYTE: PType (Presentation Type) value from SECS-II
//                      message Header. Only PType = 0 is defined by HSMS to
//                      infer SECS-II message encoding.
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
SECS_BYTE   CSECSMsg::GetPType(void) const
{
    SECS_BYTE Header_4 = GetMemValue(pHeader + 4);
    return ( Header_4 );
}

///////////////////////////////////////////////////////////////////////////////
//  SECS_BYTE   CSECSMsg::GetSType(void) const
//
//  Description:        Get SType (Session Type) value from SECS-II message
//                      Header
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       SECS_BYTE: SType (Session Type) value from SECS-II
//                      message Header. SType whether message is an HSMS Data
//                      Message (value = 0) or one of the HSMS Control messages
//                      (other).
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
SECS_BYTE   CSECSMsg::GetSType(void) const
{
    SECS_BYTE Header_5 = GetMemValue(pHeader + 5);
    return ( Header_5 );
}

///////////////////////////////////////////////////////////////////////////////
//  SECS_DWORD  CSECSMsg::GetSystemBytes(void) const
//
//  Description:        Get System Bytes value from SECS-II message Header
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       SECS_DWORD: System Bytes value from SECS-II message
//                      Header. This value is a ticket of message.
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
SECS_DWORD  CSECSMsg::GetSystemBytes(void) const
{
    SECS_BYTE Header_6 = GetMemValue(pHeader + 6);
    SECS_BYTE Header_7 = GetMemValue(pHeader + 7);
    SECS_BYTE Header_8 = GetMemValue(pHeader + 8);
    SECS_BYTE Header_9 = GetMemValue(pHeader + 9);
    SECS_DWORD  dwSystemBytes = Header_9 + (Header_8<<8) +
                               (Header_7<<16) + (Header_6<<24);
    return dwSystemBytes;
}

///////////////////////////////////////////////////////////////////////////////
//  SECS_TICKET CSECSMsg::GetTicket(void) const
//
//  Description:        Get Ticket of SECS-II message
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       SECS_TICKET: Ticket of SECS-II message
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
SECS_TICKET CSECSMsg::GetTicket(void) const
{
    return GetSystemBytes();
}

///////////////////////////////////////////////////////////////////////////////
//  SECS_MSGID CSECSMsg::GetMsgId(void) const
//
//  Description:        Get Message ID.
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       SECS_MSGID: SECS message ID
//
//  Comments:           Message ID is determined by the SECS message Stream 
//                      and Function values.
//
///////////////////////////////////////////////////////////////////////////////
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
//  SECS_MSGID CSECSMsg::GetMsgId(const SECS_POSITION p_Buffer)
//
//  Description:        Get Message ID.
//
//  Arguments:  IN      const SECS_POSITION p_Buffer -
//                      A pointer to the SECS Message buffer, which is begun
//                      with SECS Message length bytes. 
//
//              OUT     N/A
//
//  Return Value:       SECS_MSGID: SECS message ID
//
//  Comments:           Message ID is determined by the SECS message Stream 
//                      and Function values.
//
///////////////////////////////////////////////////////////////////////////////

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

///////////////////////////////////////////////////////////////////////////////
//  SECS_BYTE*  CSECSMsg::GetTextBuffer(void) const
//
//  Description:        Get pointer to text of SECS-II message
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       SECS_BYTE*: Pointer to text of SECS-II message
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
SECS_BYTE*  CSECSMsg::GetTextBuffer(void) const
{
    return pTextBuffer;
}

///////////////////////////////////////////////////////////////////////////////
//  SECS_LENGTH CSECSMsg::GetTextLength(void) const
//
//  Description:        Get Message Text Buffer Length
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       SECS_LENGTH: Length of text buffer of SECS-II message
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
SECS_LENGTH CSECSMsg::GetTextLength(void) const
{
    return nTextLength;
}

///////////////////////////////////////////////////////////////////////////////
//  SECS_SIZE CSECSMsg::FillDataItem(CDataItem* paDataItem) const
//                      throw SECSError::no_data_item();
//
//  Description:        Fill Data Item from Current position of this 
//                      SECS message
//
//  Arguments:  IN      N/A
//
//              OUT     CDataItem* paDataItem -
//                      Pointer to buffer for Data Item in current position
//                      of this SECS message
//
//  Return Value:       SECS_COUNT: Actual Length of Data Item
//
//  Comments:           Function returns the size (count of bytes) for Data Items.
//                      In case that the SECS Message does not have a Data 
//                      Item in current position the exception 
//                      SECSError::no_data_item is throwed.
//
///////////////////////////////////////////////////////////////////////////////
SECS_SIZE CSECSMsg::FillDataItem(CDataItem* paDataItem) const
            throw(SECSError::no_data_item)
{
    SECS_POSITION pCurPosition = pDataItem->GetCurPosition();
    if ( !pCurPosition )
        throw SECSError::no_data_item();

    SECS_SIZE nOffset = pCurPosition - pDataItem->GetBuffer();
    SECS_LENGTH nDILength = nTextLength - nOffset;
  
    paDataItem->AttachBuffer(pDataItem->GetCurPosition(), nDILength);

    SECS_LENGTH nBytesCount = paDataItem->GetActualLength();

    return nBytesCount;
}

///////////////////////////////////////////////////////////////////////////////
//  SECS_SIZE CSECSMsg::GetCurDataItem(CDataItem* paDataItem) const
//                      throw SECSError::no_data_item();
//
//  Description:        Get Data Item from Current position of this SECS message
//
//  Arguments:  IN      N/A
//
//              OUT     CDataItem* paDataItem -
//                      Pointer to buffer for Data Item in current position
//                      of this SECS message
//
//  Return Value:       SECS_COUNT: Actual Length of Data Item
//
//  Comments:           Function returns the size (count of bytes) for current
//                      Data Item.
//                      In case that the SECS Message does not have
//                      a Data Item in current position the exception 
//                      SECSError::no_data_item is throwed.
//
///////////////////////////////////////////////////////////////////////////////
SECS_SIZE CSECSMsg::GetCurDataItem(CDataItem* paDataItem) const
            throw(SECSError::no_data_item)
{
    SECS_POSITION pCurPosition = pDataItem->GetCurPosition();
    if ( !pCurPosition )
        throw SECSError::no_data_item();

    SECS_SIZE nSize = pDataItem->GetCurDataLength();

    SECS_LENGTH nDILength = nSize;
  
    paDataItem->AttachBuffer(pDataItem->GetCurPosition(), nDILength);

    SECS_LENGTH nBytesCount = nDILength;

    return nBytesCount;
}


///////////////////////////////////////////////////////////////////////////////
//  eSEMISecsType   CSECSMsg::GetDataType(void) const
//
//  Description:        Get first Data Item type
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       eSEMISecsType: first Data Item type of SECS-II message
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
eSEMISecsType   CSECSMsg::GetDataType(void) const
{
    return pDataItem->GetDataType();
}

///////////////////////////////////////////////////////////////////////////////
//  SECS_COUNT      CSECSMsg::GetDataCount(void) const
//
//  Description:        Get Data Item Count parameter
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       SECS_COUNT: Count parameter of SECS-II message Data Item
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
SECS_COUNT      CSECSMsg::GetDataCount(void) const
{
    return pDataItem->GetCount();
}

///////////////////////////////////////////////////////////////////////////////
//  SECS_COUNT      CSECSMsg::GetDataCount(void) const
//
//  Description:        Get Current Data Item type
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       eSEMISecsType: Type of current Data Item
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
eSEMISecsType   CSECSMsg::GetCurDataType() const
{
    return pDataItem->GetCurDataType();
}

///////////////////////////////////////////////////////////////////////////////
//  SECS_BYTE   CSECSMsg::GetCurDataFormat(void) const
//
//  Description:        Get Current Data Item Format
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       SECS_BYTE: Format code of current Data Item
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
SECS_BYTE   CSECSMsg::GetCurDataFormat() const
{
    return pDataItem->GetCurDataFormat();
}

///////////////////////////////////////////////////////////////////////////////
//  SECS_COUNT  CSECSMsg::GetCurDataCount() const
//
//  Description:        Get Current Data Item Count
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       SECS_BYTE: Count parameter of current SECS-II message
//                      Data Item
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
SECS_COUNT  CSECSMsg::GetCurDataCount() const
{
    return pDataItem->GetCurDataCount();
}

///////////////////////////////////////////////////////////////////////////////
//  eSEMISecsType   CSECSMsg::GetNextDataType(void) const
//
//  Description:        Get next Data Item type
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       eSEMISecsType: Type of next Data Item
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
eSEMISecsType   CSECSMsg::GetNextDataType() const
{
    return pDataItem->GetNextDataType();
}

///////////////////////////////////////////////////////////////////////////////
//  SECS_BYTE   CSECSMsg::GetNextDataFormat(void) const
//
//  Description:        Get next Data Item Format
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       SECS_BYTE: Format code of next Data Item
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
SECS_BYTE   CSECSMsg::GetNextDataFormat() const
{
    return pDataItem->GetNextDataFormat();
}

///////////////////////////////////////////////////////////////////////////////
//  SECS_COUNT  CSECSMsg::GetNextDataCount(void) const
//
//  Description:        Get next Data Item count
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       SECS_BYTE: Count parameter of next SECS-II message
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
SECS_COUNT  CSECSMsg::GetNextDataCount() const
{
    return pDataItem->GetNextDataCount();
}

// Settings

///////////////////////////////////////////////////////////////////////////////
//  void    CSECSMsg::SetWBit(SECS_BIT aWBit)
//          throw SECSError::buffer_access_error();
//
//  Description:        Set W-bit value
//
//  Arguments:  IN      SECS_BIT aWBit -
//                      new W-Bit value
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
void    CSECSMsg::SetWBit(SECS_BIT aWBit)
{
    SECS_BYTE Header_2 = GetMemValue(pHeader + 2);
    SECS_BYTE aWStream = (aWBit << 7) + (Header_2 & 0x7F);
    SetMemValue(pHeader + 2, aWStream);
}

///////////////////////////////////////////////////////////////////////////////
//  void    CSECSMsg::SetStream(SECS_BYTE aStream)
//
//  Description:        Set Stream Number
//
//  Arguments:  IN      SECS_BYTE aStream -
//                      stream number of SECS-II message
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           W-Bit is not changed, but other bits are set to 0.
//
///////////////////////////////////////////////////////////////////////////////
void    CSECSMsg::SetStream(SECS_BYTE aStream)
{
    SECS_BYTE Header_2 = GetMemValue(pHeader + 2);
    Header_2 &= 0x80;
    Header_2 |= aStream;
    SetMemValue(pHeader + 2, Header_2);
}

///////////////////////////////////////////////////////////////////////////////
//  void    CSECSMsg::SetFunction(SECS_BYTE aFunction)
//
//  Description:        Set Function Number
//
//  Arguments:  IN      SECS_BYTE aFunction -
//                      Function number of SECS-II message
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
void    CSECSMsg::SetFunction(SECS_BYTE aFunction)
{
    SetMemValue(pHeader + 3, aFunction);
}

///////////////////////////////////////////////////////////////////////////////
//  void    CSECSMsg::SetFunction(SECS_BYTE aFunction)
//
//  Description:        Set PType and SType values into the SECS Message Header.
//
//  Arguments:  IN      SECS_BYTE PType -
//                      A PType value.
//
//                      SECS_BYTE SType -
//                      A SType value.
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
void    CSECSMsg::SetPSType(SECS_BYTE PType, SECS_BYTE SType)
{
    SetMemValue(pHeader + 4, PType);
    SetMemValue(pHeader + 5, SType);
}

///////////////////////////////////////////////////////////////////////////////
//  void    CSECSMsg::SetTicket(const SECS_TICKET uiTicket)
//
//  Description:        Set Function Number
//
//  Arguments:  IN      const SECS_TICKET uiTicket -
//                      Ticket value for SECS-II message
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
void    CSECSMsg::SetTicket(const SECS_TICKET uiTicket)
{
    SECS_BYTE* pbData = (SECS_BYTE*)(pHeader + 6);
    SECS_BYTE* pValue = (SECS_BYTE*)(&uiTicket);
    pValue  += sizeof(SECS_TICKET) - 1;
    for (SECS_SIZE iB=0; iB < sizeof(SECS_TICKET); iB++)
    {
        SetMemValue(pbData++, *(pValue--));
    }
}


///////////////////////////////////////////////////////////////////////////////
//  CSECSMsg& CSECSMsg::operator=(const CSECSMsg& aCSECSMsg)
//
//  Description:        Assigns a new value to a CSECSMsg object
//
//  Arguments:  IN      const CSECSMsg& aCSECSMsg -
//                      An existing CSECSMsg object to be assigned into this
//                      CSECSMsg object.
//
//              OUT     N/A
//
//  Return Value:       CSECSMsg&: reference to this CSECSMsg object
//
//  Comments:           The CSECSMsg assignment (=) operator reinitializes an
//                      existing CSECSMsg object with new data.
//
///////////////////////////////////////////////////////////////////////////////
CSECSMsg& CSECSMsg::operator=(const CSECSMsg& aCSECSMsg)
{
    if ( nBufferLength < aCSECSMsg.nBufferLength )
    {
        if ( bAllocBuffer )
            delete[] pBuffer;

        pBuffer = new SECS_BYTE[aCSECSMsg.nBufferLength];
        memset(pBuffer, 0, aCSECSMsg.nBufferLength);
        bAllocBuffer = true;
    }
    pHeader = pBuffer + MSGLENGTH_BYTES;
    pTextBuffer = pHeader + MSGHEADER_BYTES;

    nBufferLength = aCSECSMsg.nBufferLength;
    nTextLength = nBufferLength - MSGLENGTH_BYTES - MSGHEADER_BYTES;

    memcpy(pBuffer, aCSECSMsg.pBuffer, nBufferLength);

    pDataItem->AttachBuffer(pTextBuffer,nTextLength);
    return *this;
}

///////////////////////////////////////////////////////////////////////////////
//  SECS_ERROR CSECSMsg::AddDataItem(const CDataItem* paDataItem)
//
//  Description:        Add Data Item as CDataItem object to CSECSMsg object
//
//  Arguments:  IN      const CDataItem* paDataItem -
//                      A pointer to the CDataItem object which is added to
//                      this CSECSMsg object
//
//              OUT     N/A
//
//  Return Value:       SECS_ERROR: status of adding a Data Item or an error
//                      code
//
//  Comments:           Function returns the status of adding a Data Item to
//                      the SECS-II message, or an error code.
//
///////////////////////////////////////////////////////////////////////////////
SECS_ERROR CSECSMsg::AddDataItem(const CDataItem* paDataItem)
{
    SECS_LENGTH nBytesCount = paDataItem->GetActualLength();

    pDataItem->CatDataItem(paDataItem);

    nTextLength += nBytesCount;
    nBufferLength = nTextLength  +  MSGLENGTH_BYTES + MSGHEADER_BYTES;
    SetMSGLengthField();
  
    return SECS_GOOD;
}

//private://///////////////////////////////////////////////////////////////////
//  void CSECSMsg::UpdateSetParameters(void)
//
//  Description:        Updates parameters of CSECSMsg object
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
void CSECSMsg::UpdateSetParameters(void)
{
    SECS_LENGTH nDILength = pDataItem->GetLatestWBytes();

    nTextLength += nDILength;
    nBufferLength = nTextLength  +  MSGLENGTH_BYTES + MSGHEADER_BYTES;
    SetMSGLengthField();
}

//private://///////////////////////////////////////////////////////////////////
//  SECS_BYTE CSECSMsg::SetMemValue(SECS_POSITION pMemoryByte) const
//            throws SECSError::buffer_access_error();
//
//  Description:        Set SECS_BYTE type value by the pointer to a memory.
//
//  Arguments:  IN      const SECS_POSITION pMemoryByte -
//                      The pointer to memory position to obtain access.
//
//                      SECS_BYTE ByteValue -
//                      A setting value.
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           The exception SECSError::buffer_access_error is throwed 
//                      in case that the access is denied to pointed memory
//                      position.
//
///////////////////////////////////////////////////////////////////////////////
void   CSECSMsg::SetMemValue(const SECS_POSITION pMemoryByte,
                             SECS_BYTE ByteValue)
            throw(SECSError::buffer_access_error)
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

//private://///////////////////////////////////////////////////////////////////
//  SECS_BYTE CSECSMsg::GetMemValue(SECS_POSITION pMemoryByte) const
//            throws SECSError::buffer_access_error();
//
//  Description:        Get SECS_BYTE type value by the pointer to a memory.
//
//  Arguments:  IN      const SECS_POSITION pMemoryByte -
//                      The pointer to memory position to obtain access.
//
//              OUT     N/A
//
//  Return Value:       SECS_BYTE: A value of the pointed memory byte.
//
//  Comments:           The exception SECSError::buffer_access_error is throwed 
//                      in case that the access is denied to pointed memory
//                      position.
//
///////////////////////////////////////////////////////////////////////////////
SECS_BYTE   CSECSMsg::GetMemValue(const SECS_POSITION pMemoryByte)
                    throw(SECSError::buffer_access_error)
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


///////////////////////////////////////////////////////////////////////////////
//  SECS_ERROR CSECSMsg::AddDataItem(eSEMISecsType SEMISecsType,
//                                   const void* pData,
//                                   SECS_COUNT lCount)
//
//  Description:        Add first Data value(s) to this CSECSMsg object
//
//  Arguments:  IN      eSEMISecsType SEMISecsType -
//                      SEMI Type of adding data value(s)
//
//                      const void* pData -
//                      Pointer to buffer of Data Item Value
//
//                      SECS_COUNT lCount -
//                      the count of adding values
//
//              OUT     N/A
//
//  Return Value:       SECS_ERROR: status of adding data values or an error code
//
//  Comments:           Function returns the status of adding data values to
//                      the SECS-II message, or an error code
//
///////////////////////////////////////////////////////////////////////////////
SECS_ERROR CSECSMsg::AddDataItem(eSEMISecsType SEMISecsType, const void* pData,
                                 SECS_COUNT lCount)
{
    return AddFirstDataItem(SEMISecsType, pData,lCount);
}

///////////////////////////////////////////////////////////////////////////////
//  SECS_ERROR CSECSMsg::AddFirstDataItem(eSEMISecsType SEMISecsType,
//                                   const void* pData,
//                                   SECS_COUNT lCount)
//
//  Description:        Add first data value(s) to this CSECSMsg object
//
//  Arguments:  IN      eSEMISecsType SEMISecsType -
//                      SEMI Type of adding data value(s)
//
//                      const void* pData -
//                      Pointer to buffer of data value(s)
//
//                      SECS_COUNT lCount -
//                      the count of adding values
//
//              OUT     N/A
//
//  Return Value:       SECS_ERROR: status of adding data values or
//                      an error code
//
//  Comments:           Function returns the status of adding data values to
//                      the SECS-II message, or an error code
//
///////////////////////////////////////////////////////////////////////////////
SECS_ERROR CSECSMsg::AddFirstDataItem(eSEMISecsType SEMISecsType,
                                      const void* pData,
                                      SECS_COUNT lCount)
{
    SECS_ERROR nRetCount =
        pDataItem->SetFirstValue(SEMISecsType, pData, lCount);

    if ( nRetCount == SECS_ERRSS )
        return SECS_ERRSS;

    // Update nBufferLength and Message Length Field
    UpdateSetParameters();
    return SECS_GOOD;
}

///////////////////////////////////////////////////////////////////////////////
//  SECS_ERROR CSECSMsg::AddNextDataItem(eSEMISecsType SEMISecsType,
//                                       const void* pData,
//                                       SECS_COUNT lCount)
//
//  Description:        Add next Data Item as CDataItem object to this
//                      CSECSMsg object
//
//  Arguments:  IN      eSEMISecsType SEMISecsType -
//                      SEMI Type of adding Data Item
//
//                      const void* pData -
//                      Pointer to buffer of Data Item Value
//
//                      SECS_COUNT lCount -
//                      the count of adding values
//
//              OUT     N/A
//
//  Return Value:       SECS_ERROR: status of adding data values or an error code
//
//  Comments:           Function returns the count of adding Data Items to
//                      the SECS-II message, or an error code
//
///////////////////////////////////////////////////////////////////////////////
SECS_ERROR CSECSMsg::AddNextDataItem(eSEMISecsType SEMISecsType,
                                     const void* pData, SECS_COUNT lCount)
{
    SECS_COUNT nRetCount = 0;
    try
    {
        nRetCount = pDataItem->SetNextValue(SEMISecsType, pData, lCount);
    }
    catch(SECSError::SECS_error)
    {
        throw;
    }
//    if ( nRetCount == SECS_ERRSS )
//        return SECS_ERRSS;

    // Update nBufferLength and Message Length Field
    UpdateSetParameters();
    return nRetCount;   //SECS_GOOD;
}

// Get data values from Message Item Body

///////////////////////////////////////////////////////////////////////////////
//  SECS_COUNT CSECSMsg::GetDataItemValue(eSEMISecsType SEMISecsType,
//                                        void* pData /*=NULL*/)
//
//  Description:        Get values of the first Data Item from this SECS message
//
//  Arguments:  IN      eSEMISecsType SEMISecsType -
//                      SEMI Type of Data Item Value
//
//              OUT     void* pData -
//                      Pointer to the buffer for Data Item values
//
//  Return Value:       SECS_COUNT: Count parameter of Data Item or an error
//                      code
//
//  Comments:           Function returns the count parameter of the first Data
//                      Items or an error code.
//
///////////////////////////////////////////////////////////////////////////////
SECS_COUNT CSECSMsg::GetDataItemValue(eSEMISecsType SEMISecsType,
                                      void* pData /*=NULL*/)
{
    return GetDataItemFirstValue(SEMISecsType, pData);
}

///////////////////////////////////////////////////////////////////////////////
//  SECS_COUNT CSECSMsg::GetDataItemFirstValue(eSEMISecsType SEMISecsType,
//                                             void* pData /*=NULL*/)
//
//  Description:        Get values of the first Data Item from this SECS message
//
//  Arguments:  IN      eSEMISecsType SEMISecsType -
//                      SEMI Type of Data Item values
//
//              OUT     void* pData -
//                      Pointer to the buffer for Data Item value
//
//  Return Value:       SECS_COUNT: Count parameter of Data Item or an error
//                      code.
//
//  Comments:           Function returns the count parameter of the first Data
//                      Items or an error code.
//
///////////////////////////////////////////////////////////////////////////////
SECS_COUNT CSECSMsg::GetDataItemFirstValue(eSEMISecsType SEMISecsType,
                                           void* pData /*=NULL*/)
{
    SECS_COUNT  nRetCount = pDataItem->GetFirstValue(SEMISecsType, pData);
    return nRetCount;
}

///////////////////////////////////////////////////////////////////////////////
//  SECS_COUNT CSECSMsg::GetDataItemNextValue(eSEMISecsType SEMISecsType,
//                                            void* pData /*=NULL*/)
//
//  Description:        Get values of the next Data Item from this SECS message
//
//  Arguments:  IN      eSEMISecsType SEMISecsType -
//                      SEMI Type of Data Item values
//
//                      const void* pData -
//                      Pointer to the buffer for Data Item values
//
//              OUT     void* pData -
//                      Pointer to the buffer for Data Item value
//
//  Return Value:       SECS_COUNT: Count parameter of Data Item or an error
//                      code
//
//  Comments:           Function returns the count parameter of the Data
//                      Items or an error code.
//
///////////////////////////////////////////////////////////////////////////////
SECS_COUNT CSECSMsg::GetDataItemNextValue(eSEMISecsType SEMISecsType,
                                          void* pData /*=NULL*/)
{
    SECS_COUNT  nRetCount = pDataItem->GetNextValue(SEMISecsType, pData);
    if ( nRetCount == SECS_ERRSS )
        return nRetCount;
    return nRetCount;
}


////////////////////////////////////////////////////////////////////////////////
//  void CSECSMsg::DecodeAsString(std::string& strValue,
//                                eSEMISecsType* eType,
//                                SECS_COUNT* nCount,
//                                char cDelimiter /*=' '*/)
//
//  Description:        Get values of the current Data Item from this SECS message
//
//  Arguments:  IN      char cDelimiter -
//                      Delimiter of array values.
//
//              OUT     std::string& strValue -
//                      Pointer to the buffer for Data Item value
//
//                      eSEMISecsType* eType -
//                      A pointer to the SEMI Type value of Data Item values.
//
//                      SECS_COUNT* nCount -
//                      A pointer to the current Data Item count value.
//
//  Return Value:       N/A
//
//  Comments:           N/A
//
////////////////////////////////////////////////////////////////////////////////
void CSECSMsg::DecodeAsString(std::string& strValue,
                              eSEMISecsType* eType,
                              SECS_COUNT* nCount,
                              char cDelimiter /*=' '*/)
{
    CDataItem aCurDataItem;
    SECS_SIZE nSize2 = 0;
    try
    {
        nSize2 = GetCurDataItem(&aCurDataItem);
    }
    catch (SECSError::no_data_item)
    {
        strValue = "";//.erase();
        return;
    }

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

/////////////////   End of class CSECSMsg   ///////////////////////////////////
///////////////////////////////////////////////////////////////////////////////


//////////////////////////////////////////////////////////////////
//  
//      class CDataItem
//  

///////////////////////////////////////////////////////////////////////////////
//  CDataItem::CDataItem()
//
//  Description:        CDataItem object constructor
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
CDataItem::CDataItem()
{   // Create the CDataItem object to set it
    nDataItemBufferLength = DATAITEM_BUF_MIN_SIZE;
    pDataItemBuffer =
                (SECS_BYTE*)malloc(nDataItemBufferLength * sizeof(SECS_BYTE));
    bIsAllocBuffer = true;

    nBufferActualLength = 0;    // Data Item Buffer Actual Length
    pCurPos = pDataItemBuffer;
    lCurAvailableTextLen = nDataItemBufferLength;

    nWrittenValueLength = 0;
    nReadValueLength    = 0;  
}

///////////////////////////////////////////////////////////////////////////////
//  CDataItem::CDataItem()
//
//  Description:        CDataItem object copy constructor
//
//  Arguments:  IN      const CDataItem& aDataItem -
//                      An existing CDataItem object to be copied into this
//                      CDataItem object.
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
CDataItem::CDataItem(const CDataItem& aDataItem)
{
    nDataItemBufferLength = aDataItem.nDataItemBufferLength;
  
    pDataItemBuffer =
        (SECS_BYTE*)malloc(nDataItemBufferLength * sizeof(SECS_BYTE));
  
    bIsAllocBuffer = true;

    nBufferActualLength = aDataItem.nBufferActualLength;
    memcpy(pDataItemBuffer, aDataItem.pDataItemBuffer, nBufferActualLength);

    pCurPos = pDataItemBuffer + nBufferActualLength;
    lCurAvailableTextLen = nDataItemBufferLength - nBufferActualLength;

    nWrittenValueLength = 0;
    nReadValueLength    = 0;
}

///////////////////////////////////////////////////////////////////////////////
//  CDataItem::CDataItem(SECS_BYTE* pBuffer,
//                       SECS_LENGTH lAvailableBufferLength)
//
//  Description:        Creates Data Item object with given length
//                      to read or write values.
//
//  Arguments:  IN      SECS_BYTE* pBuffer -
//                      An pointer to the existing buffer to read or write
//                      Data Item
//
//                      SECS_LENGTH lAvailableBufferLength -
//                      Available Buffer Length to read or write Data Item
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           CDataItem object constructor by given buffer
//
///////////////////////////////////////////////////////////////////////////////
CDataItem::CDataItem(SECS_BYTE* pBuffer, SECS_LENGTH lAvailableBufferLength)
{ 
    pDataItemBuffer = pBuffer;
    nDataItemBufferLength = lAvailableBufferLength;
    bIsAllocBuffer = false;
  
    nBufferActualLength = lAvailableBufferLength;
    pCurPos = pDataItemBuffer;
    lCurAvailableTextLen = nDataItemBufferLength;

    nWrittenValueLength = 0;
    nReadValueLength    = 0;
};

///////////////////////////////////////////////////////////////////////////////
//  CDataItem::~CDataItem(void)
//
//  Description:        CDataItem object destructor
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
CDataItem::~CDataItem()
{
    if ( bIsAllocBuffer )
        free(pDataItemBuffer);
}

///////////////////////////////////////////////////////////////////////////////
//  void        CDataItem::AttachBuffer(SECS_BYTE* pBuffer,
//                                      SECS_LENGTH lAvailableBufferLength)
//
//  Description:        Attaches buffer to a CDataItem object
//
//  Arguments:  IN      SECS_BYTE* pBuffer -
//                      An pointer to the existing buffer to read or write
//                      Data Item
//
//                      SECS_LENGTH lAvailableBufferLength -
//                      Available buffer length
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
void        CDataItem::AttachBuffer(SECS_BYTE* pBuffer,
                                    SECS_LENGTH lAvailableBufferLength)
{
if ( bIsAllocBuffer )
    free(pDataItemBuffer);

    pDataItemBuffer = pBuffer;
      
    // Data Item Buffer Actual Length
    nDataItemBufferLength = lAvailableBufferLength;
    bIsAllocBuffer = false;

    nBufferActualLength = lAvailableBufferLength;
    pCurPos = pDataItemBuffer;
    lCurAvailableTextLen = nBufferActualLength;
}

// Operators
///////////////////////////////////////////////////////////////////////////////
//  CDataItem& CDataItem::operator = (const CDataItem& aDataItem)
//
//  Description:        Assigns a new value to a CDataItem object.
//
//  Arguments:  IN      const CDataItem& aDataItem -
//                      An existing CDataItem object to be assigned into this
//                      CDataItem object.
//
//              OUT     N/A
//
//  Return Value:       CDataItem&: reference to this CDataItem object
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
CDataItem& CDataItem::operator = (const CDataItem& aDataItem)
{
    if ( nDataItemBufferLength < aDataItem.nBufferActualLength )
    {
        if ( bIsAllocBuffer )
            free(pDataItemBuffer);
      
        pDataItemBuffer =
            (SECS_BYTE*)malloc(aDataItem.nBufferActualLength * sizeof(SECS_BYTE));
  
        nDataItemBufferLength = aDataItem.nBufferActualLength;
        bIsAllocBuffer = true;
    }
  
    nBufferActualLength = aDataItem.nBufferActualLength;
    memcpy(pDataItemBuffer, aDataItem.pDataItemBuffer,
                            aDataItem.nBufferActualLength);

    pCurPos = pDataItemBuffer;
    lCurAvailableTextLen = nDataItemBufferLength;

    return *this;
}

///////////////////////////////////////////////////////////////////////////////
//  bool    CDataItem::operator == ( const CDataItem& d2 )
//          throw SECSError::different_types_error();
//          throw SECSError::unequal_counts_error();
//
//  Description:        Comparison operator
//
//  Arguments:  IN      const CDataItem& d2 -
//                      An existing CDataItem object to be compare with this
//                      CDataItem object.
//
//              OUT     N/A
//
//  Return Value:       bool: true if the tested value of CDataItem object
//                      is equal to value of object and false otherwise
//
//  Comments:           if compared Data Items have different SEMI types then
//                      exception SECSError::different_types_error is throwed.
//                      if compared Data Items have unequal count parameters
//                      then exception SECSError::unequal_counts_error is
//                      throwed.
//
///////////////////////////////////////////////////////////////////////////////
bool    CDataItem::operator == ( const CDataItem& d2 )
                throw(SECSError::different_types_error,
                      SECSError::unequal_counts_error)
{
    //  Comparison of Data Item
    eSEMISecsType d1_Type = GetSECSType();
    eSEMISecsType d2_Type = d2.GetSECSType();
    if ( d1_Type != d2_Type )
        throw SECSError::different_types_error();

    SECS_COUNT d1_Count = GetCount();
    SECS_COUNT d2_Count = d2.GetCount();
    if ( d1_Count != d2_Count)
        throw SECSError::unequal_counts_error();

    SECS_LENGTH d1_ValueLength = GetValueBytesCount();
    SECS_POSITION pD1 = GetValuePosition();
    SECS_POSITION pD2 = d2.GetValuePosition();
  
    int iComparison = memcmp(pD1, pD2, d1_ValueLength);
    if ( !iComparison )
        return true;
    return false;
}

///////////////////////////////////////////////////////////////////////////////
//  bool    CDataItem::operator != ( const CDataItem& d2 )
//          throw SECSError::different_types_error();
//          throw SECSError::unequal_counts_error();
//
//  Description:        Comparison operator
//
//  Arguments:  IN      const CDataItem& d2 -
//                      An existing CDataItem object to be compare with this
//                      CDataItem object.
//
//              OUT     N/A
//
//  Return Value:       bool: true if the value of CDataItem object tested
//                      is not equal to value of this object and false
//                      otherwise
//
//  Comments:           if compared Data Items have different SEMI types then
//                      exception SECSError::different_types_error is throwed.
//                      if compared Data Items have unequal count parameters
//                      then exception SECSError::unequal_counts_error is
//                      throwed.
//
///////////////////////////////////////////////////////////////////////////////
bool    CDataItem::operator != ( const CDataItem& d2 )
                throw(SECSError::different_types_error,
                      SECSError::unequal_counts_error)
{
    //  Comparison of Data Item
    eSEMISecsType d1_Type = GetSECSType();
    eSEMISecsType d2_Type = d2.GetSECSType();
    if ( d1_Type != d2_Type )
        throw SECSError::different_types_error();

    SECS_COUNT d1_Count = GetCount();
    SECS_COUNT d2_Count = d2.GetCount();
    //there is no comparison between them
    if ( d1_Count != d2_Count)
        throw SECSError::unequal_counts_error();
        //there is no comparison between them

    SECS_LENGTH d1_ValueLength = GetValueBytesCount();
    SECS_POSITION pD1 = GetValuePosition();
    SECS_POSITION pD2 = d2.GetValuePosition();
  
    int iComparison = memcmp(pD1, pD2, d1_ValueLength);
    if ( !iComparison )
        return false;
    return true;
}

///////////////////////////////////////////////////////////////////////////////
//  bool    CDataItem::operator < ( const CDataItem& d2 )
//          throw SECSError::different_types_error();
//          throw SECSError::unequal_counts_error();
//          throw SECSError::array_incomparableness_error();
//
//  Description:        Comparison operator
//
//  Arguments:  IN      const CDataItem& d2 -
//                      An existing CDataItem object to be compare with this
//                      CDataItem object.
//
//              OUT     N/A
//
//  Return Value:       bool: true if the value of scalar CDataItem object
//                      tested is less than the value of this object and false
//                      otherwise
//
//  Comments:           if compared Data Items have different SEMI types then
//                      exception SECSError::different_types_error is throwed.
//                      if compared Data Items have unequal count parameters
//                      then exception SECSError::unequal_counts_error is
//                      throwed.
//                      if compared Data Items have count parameters which are
//                      great than one then exception
//                      SECSError::array_incomparableness_error is throwed.
//
///////////////////////////////////////////////////////////////////////////////
bool    CDataItem::operator < ( const CDataItem& d2 )
                throw(SECSError::different_types_error,
                      SECSError::unequal_counts_error,
                      SECSError::array_incomparableness_error)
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

///////////////////////////////////////////////////////////////////////////////
//  bool    CDataItem::operator <= ( const CDataItem& d2 )
//          throw SECSError::different_types_error();
//          throw SECSError::unequal_counts_error();
//          throw SECSError::array_incomparableness_error();
//
//  Description:        Comparison operator
//
//  Arguments:  IN      const CDataItem& d2 -
//                      An existing CDataItem object to be compare with this
//                      CDataItem object.
//
//              OUT     N/A
//
//  Return Value:       bool: true if the value of scalar CDataItem object
//                      tested is less than or equal to the value of this
//                      object and false otherwise
//
//  Comments:           if compared Data Items have different SEMI types then
//                      exception SECSError::different_types_error is throwed.
//                      if compared Data Items have unequal count parameters
//                      then exception SECSError::unequal_counts_error is
//                      throwed.
//                      if compared Data Items have count parameters which are
//                      great than one then exception
//                      SECSError::array_incomparableness_error is throwed.
//
///////////////////////////////////////////////////////////////////////////////
bool    CDataItem::operator <= ( const CDataItem& d2 )
                throw(SECSError::different_types_error,
                      SECSError::unequal_counts_error,
                      SECSError::array_incomparableness_error)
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

///////////////////////////////////////////////////////////////////////////////
//  bool    CDataItem::operator > ( const CDataItem& d2 )
//          throw SECSError::different_types_error();
//          throw SECSError::unequal_counts_error();
//          throw SECSError::array_incomparableness_error();
//
//  Description:        Comparison operator
//
//  Arguments:  IN      const CDataItem& d2 -
//                      An existing CDataItem object to be compare with this
//                      CDataItem object.
//
//              OUT     N/A
//
//  Return Value:       bool: true if the value of scalar CDataItem object
//                      tested is great than the value of this
//                      object and false otherwise
//
//  Comments:           if compared Data Items have different SEMI types then
//                      exception SECSError::different_types_error is throwed.
//                      if compared Data Items have unequal count parameters
//                      then exception SECSError::unequal_counts_error is
//                      throwed.
//                      if compared Data Items have count parameters which are
//                      great than one then exception
//                      SECSError::array_incomparableness_error is throwed.
//
///////////////////////////////////////////////////////////////////////////////
bool    CDataItem::operator > ( const CDataItem& d2 )
                throw(SECSError::different_types_error,
                      SECSError::unequal_counts_error,
                      SECSError::array_incomparableness_error)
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

///////////////////////////////////////////////////////////////////////////////
//  bool    CDataItem::operator >= ( const CDataItem& d2 )
//          throw SECSError::different_types_error();
//          throw SECSError::unequal_counts_error();
//          throw SECSError::array_incomparableness_error();
//
//  Description:        Comparison operator
//
//  Arguments:  IN      const CDataItem& d2 -
//                      An existing CDataItem object to be compare with this
//                      CDataItem object.
//
//              OUT     N/A
//
//  Return Value:       bool: true if the value of scalar CDataItem object
//                      tested is great than or equal to the value of this
//                      object and false otherwise
//
//  Comments:           if compared Data Items have different SEMI types then
//                      exception SECSError::different_types_error is throwed.
//                      if compared Data Items have unequal count parameters
//                      then exception SECSError::unequal_counts_error is
//                      throwed.
//                      if compared Data Items have count parameters which are
//                      great than one then exception
//                      SECSError::array_incomparableness_error is throwed.
//
///////////////////////////////////////////////////////////////////////////////
bool    CDataItem::operator >= ( const CDataItem& d2 )
                throw(SECSError::different_types_error,
                      SECSError::unequal_counts_error,
                      SECSError::array_incomparableness_error)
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

//  private:
///////////////////////////////////////////////////////////////////////////////
//  void        CDataItem::SetBeginforGetValue(void)
//
//  Description:        Set begin position for get value of the Data Item
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           The value of the nBufferActualLength is leaved same.
//
///////////////////////////////////////////////////////////////////////////////
void        CDataItem::SetBeginforGetValue(void) const
{
    pCurPos = pDataItemBuffer;
    lCurAvailableTextLen = nDataItemBufferLength;
}

///////////////////////////////////////////////////////////////////////////////
//  void        CDataItem::SetBeginforSetValue(void)
//
//  Description:        Set begin position for set value into the Data Item
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           The value of the nBufferActualLength is set to zero.
//
///////////////////////////////////////////////////////////////////////////////
void        CDataItem::SetBeginforSetValue(void)
{
    nBufferActualLength = 0;
    pCurPos = pDataItemBuffer;
    lCurAvailableTextLen = nDataItemBufferLength;

}

//private:
///////////////////////////////////////////////////////////////////////////////
//  bool CDataItem::IncreaseBuffer(SECS_SIZE nBytesCount 
//                                      /*=DATAITEM_BUF_MIN_SIZE*/)
//
//  Description:        Increase buffer size for this CDataItem object at
//                      given count of bytes
//
//  Arguments:  IN      SECS_SIZE nBytesCount -
//                      Count of bytes for increase buffer size
//                    
//
//              OUT     N/A
//
//  Return Value:       bool:
//                          true if the buffer size is increased successfully.
//                          false if the buffer size may not be increase or
//                          there are not free memory.
//
//  Comments:           Function increases buffer size for this CDataItem
//                      object by byte count given as argument. Argument has
//                      default value DATAITEM_BUF_MIN_SIZE.
//
///////////////////////////////////////////////////////////////////////////////
bool CDataItem::IncreaseBuffer(SECS_SIZE nBytesCount /*=DATAITEM_BUF_MIN_SIZE*/)
{
    if ( ! bIsAllocBuffer )
        return false;
    int nCurrentOffset = pCurPos - GetBuffer();

    SECS_LENGTH nOldDataItemBufferLength = GetBufferLength();

    nDataItemBufferLength = nOldDataItemBufferLength +
                            static_cast<SECS_LENGTH>(nBytesCount);

    pDataItemBuffer = (SECS_BYTE*)realloc(pDataItemBuffer,
                                    nDataItemBufferLength * sizeof(SECS_BYTE));
    if ( !pDataItemBuffer )
        return false;
    
    memset(pDataItemBuffer + nOldDataItemBufferLength*sizeof(SECS_BYTE), 
                            0, nBytesCount*sizeof(SECS_BYTE) );
       
    pCurPos = pDataItemBuffer + nCurrentOffset;
    lCurAvailableTextLen += nBytesCount;;
    return true;
}

//////////////////////////////////////////////////
// Get Data Item Properties
//////////////////////////////////////////////////
//public:

///////////////////////////////////////////////////////////////////////////////
//  SECS_BYTE*  CDataItem::GetBuffer    (void) const
//
//  Description:        Get pointer to Data Item buffer
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       SECS_BYTE*: pointer to Data Item buffer of this
//                      CDataItem object
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
SECS_BYTE*  CDataItem::GetBuffer    (void) const
{
    return pDataItemBuffer;
}

///////////////////////////////////////////////////////////////////////////////
//  SECS_LENGTH CDataItem::GetBufferLength(void) const
//
//  Description:        Get Data Item whole buffer length
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       SECS_LENGTH: length of buffer of this CDataItem object
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
SECS_LENGTH CDataItem::GetBufferLength(void) const
{
    return nDataItemBufferLength;
}

///////////////////////////////////////////////////////////////////////////////
//  SECS_POSITION   CDataItem::GetValuePosition(void) const
//
//  Description:        Get begin position of the Data Item Body (value)
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       SECS_POSITION: Position of the begin position for the
//                      value field of this CDataItem object
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
SECS_POSITION   CDataItem::GetValuePosition(void) const
{
    return pDataItemBuffer + 1 + GetLengthBytesCount();
}

///////////////////////////////////////////////////////////////////////////////
//  SECS_LENGTH CDataItem::GetActualLength(void) const
//
//  Description:        Get Data Item Actual length in bytes
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       SECS_LENGTH: Buffer actual length
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
SECS_LENGTH CDataItem::GetActualLength(void) const
{
    return nBufferActualLength;
}

///////////////////////////////////////////////////////////////////////////////
//  SECS_LENGTH CDataItem::GetActualLength(void) const
//
//  Description:        Get Data Item available message text length in current
//                      position
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       SECS_LENGTH: Available text buffer length
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
SECS_LENGTH CDataItem::GetAvailableLength(void) const
{
    return lCurAvailableTextLen;
}


// Recursive function
///////////////////////////////////////////////////////////////////////////////
//  SECS_LENGTH CDataItem::GetListLength(SECS_POSITION pBufPos) const
//
//  Description:        Get List type Data Item whole length
//
//  Arguments:  IN      SECS_POSITION pBufPos -
//                      List type Data Item begin position
//
//              OUT     N/A
//
//  Return Value:       SECS_LENGTH: List type Data Item length in bytes
//
//  Comments:           Function gets whole length in bytes of List type
//                      Data Item
//
///////////////////////////////////////////////////////////////////////////////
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

///////////////////////////////////////////////////////////////////////////////
//  SECS_SIZE       CDataItem::GetSECSTypeSize(eSEMISecsType eSEMIType)
//
//  Description:        Get SEMI SECS Data Type size
//
//  Arguments:  IN      eSEMISecsType eSEMIType -
//                      SEMI SECS Data Type
//
//              OUT     N/A
//
//  Return Value:       SECS_SIZE: SEMI SECS Data type size
//
//  Comments:           This static function gets SEMI SECS Data Type size
//                      in bytes
//
///////////////////////////////////////////////////////////////////////////////
SECS_SIZE       CDataItem::GetSECSTypeSize(eSEMISecsType eSEMIType)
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

///////////////////////////////////////////////////////////////////////////////
//  eSEMISecsType   CDataItem::GetDataType(void) const
//
//  Description:        Get Data Item SEMI SECS type
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       eSEMISecsType: SEMI SECS Data type
//
//  Comments:           Function gets SEMI SECS Data Type
//
///////////////////////////////////////////////////////////////////////////////
eSEMISecsType   CDataItem::GetDataType(void) const
{
    return GetPosDataType(pDataItemBuffer);
}

///////////////////////////////////////////////////////////////////////////////
//  eSEMISecsType   CDataItem::GetSECSType(void) const
//
//  Description:        Get Data Item SEMI SECS type
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       eSEMISecsType: SEMI SECS Data type
//
//  Comments:           Function gets SEMI SECS Data Type
//
///////////////////////////////////////////////////////////////////////////////
eSEMISecsType   CDataItem::GetSECSType(void) const
{
    return GetDataType();
}

///////////////////////////////////////////////////////////////////////////////
//  eSEMISecsType   CDataItem::GetPosDataType(SECS_POSITION pPos) const
//
//  Description:        Get Data Item SEMI SECS type
//
//  Arguments:  IN      SECS_POSITION pPos -
//                      Position of Data Item
//
//              OUT     N/A
//
//  Return Value:       eSEMISecsType: SEMI SECS Data type
//
//  Comments:           Function gets SEMI SECS Data Type, which corresponds
//                      with Format Code (Bits 3 through 8 of the format byte
//                      of the Data Item header.
//
///////////////////////////////////////////////////////////////////////////////
eSEMISecsType   CDataItem::GetPosDataType(SECS_POSITION pPos) const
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

///////////////////////////////////////////////////////////////////////////////
//  SECS_BYTE       CDataItem::GetPosDataLBCount(SECS_POSITION pPos) const
//                  throw SECSError::length_bytes_count_error();
//
//  Description:        Get Length bytes count for given Data Item
//
//  Arguments:  IN      SECS_POSITION pPos -
//                      Begin position of Data Item
//
//              OUT     N/A
//
//  Return Value:       SECS_BYTE: Length bytes count
//                      This value may be equal to 1,2 or 3.
//                      Otherwise the exception
//                      SECSError::length_bytes_count_error is throwed.
//
//  Comments:           Function gets Length bytes count for given Data Item.
//
///////////////////////////////////////////////////////////////////////////////
SECS_BYTE       CDataItem::GetPosDataLBCount(SECS_POSITION pPos) const
                    throw(SECSError::length_bytes_count_error)
{
    SECS_BYTE uiFORMAT = *(pPos);
    SECS_BYTE nLBCount =  (uiFORMAT & 0x03);
    if (nLBCount < 1)
        throw SECSError::length_bytes_count_error();
    return nLBCount;
}

///////////////////////////////////////////////////////////////////////////////
//  bool        CDataItem::IsDataTypeInGroup(eSEMISecsType eSEMIType,
//                                           unsigned char uGroupCode)
//
//  Description:        Determines whether the associated SEMI SECS Type
//                      belongs to SEMI SECS type group as well as is equal to
//                      SEMI SECS type given as second argument.
//
//  Arguments:  IN      eSEMISecsType SEMISecsType -
//                      SEMI Type Data Item for compare
//
//                      unsigned char uGroupCode -
//                      Group code for SEMI SECS type or SEMI SECS type code
//
//              OUT     N/A
//
//  Return Value:       bool: true if given SEMI SECS type code, given as
//                      first argument, belong to SEMI SECS Group code or
//                      if this code is equal to SEMI SECS Type code, given
//                      as second argument.
//                      Otherwise return value is false
//
//  Comments:           Function determines whether the associated SEMI SECS
//                      Data type code, which is given as first argument,
//                      belongs to SEMI SECS type group code, which is given
//                      as second argument. The value of second argument can be
//                      the SEMI SECS type code.
//                      For example, the SEMI SECS data type codes for
//                      signed integer values are SEMI_I1 (octal 031),
//                      SEMI_I2 (octal 032), SEMI_I4 (octal 032),
//                      SEMI_I8 (octal 030), at the same time the SEMI SECS
//                      data type group code for signed integer values is
//                      SEMI_GI octal 03 (binary - 011)
//
///////////////////////////////////////////////////////////////////////////////
bool        CDataItem::IsDataTypeInGroup(eSEMISecsType eSEMIType,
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

///////////////////////////////////////////////////////////////////////////////
//  SECS_BYTE       CDataItem::GetFormat(void) const
//
//  Description:        Get Data Item Format byte of Data Item
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       SECS_BYTE: Format byte of the Data Item
//
//  Comments:           Function gets Format byte of Data Item.
//                      Bits 3 through 8 of the Format byte of the Data Item
//                      header define the format of the data.
//
///////////////////////////////////////////////////////////////////////////////
SECS_BYTE       CDataItem::GetFormat() const
{
    return (*pDataItemBuffer);
}

///////////////////////////////////////////////////////////////////////////////
//  SECS_BYTE       CDataItem::GetLengthBytesCount(void) const
//
//  Description:        Get Length Bytes count of the Data Item
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       SECS_BYTE: Length Bytes count
//
//  Comments:           The Data Item header consists of the Format Byte and
//                      the length byte(s).
//                      Bits 1 and 2 of the Format byte of the Data Item header
//                      define how many of the following bytes refer to the
//                      length of the Data Item. This feature allows for long
//                      items without requiring the byte overhead for shorter
//                      items. The Item length refers to the number of bytes
//                      following the item header (Item Body), which is the
//                      actual data of the Item.
//
///////////////////////////////////////////////////////////////////////////////
SECS_BYTE       CDataItem::GetLengthBytesCount(void) const
{
    return GetPosDataLBCount(pDataItemBuffer);
}

///////////////////////////////////////////////////////////////////////////////
//  SECS_SIZE   CDataItem::GetValueBytesCount(void) const
//
//  Description:        Get bytes count of the Data Item Body (Value field) or the
//                      count of elements in list
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       SECS_SIZE: Number of bytes of Data Item Body or
//                      the count of elements for list type Data Item
//
//  Comments:           The Item length refers to the number of bytes
//                      following the item header, called the Item Body (IB),
//                      which is the actual data of the Item. The Data Item
//                      length refers only to the Item Body not including the
//                      Item Header.
//                      The length bytes refer to the number of elements in
//                      the list rather than to the number of bytes. The list
//                      structure allows grouping Data Items of related
//                      information which may have different formats into a
//                      useful structure.
//
///////////////////////////////////////////////////////////////////////////////
SECS_SIZE   CDataItem::GetValueBytesCount(void) const
{
    SECS_BYTE nLB = GetLengthBytesCount();
    return GetDataValueLength(nLB, pDataItemBuffer + 1);
}

///////////////////////////////////////////////////////////////////////////////
//  SECS_COUNT  CDataItem::GetCount(void) const
//
//  Description:        Get Data Item Count parameter
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       SECS_COUNT: Data Item Count parameter
//
//  Comments:           Data Item Count parameter indicates the number of
//                      elements into given Data Item
//
///////////////////////////////////////////////////////////////////////////////
SECS_COUNT  CDataItem::GetCount(void) const
{
    eSEMISecsType eSECSType = GetSECSType();
    if ( eSECSType == SEMI_UNKNOWN )
        return 0;
    SECS_SIZE   nSECSTypeSize = GetSECSTypeSize( eSECSType );
    SECS_SIZE   nBytesCount = GetValueBytesCount();
    SECS_COUNT lCount =  static_cast<SECS_COUNT>(nBytesCount/nSECSTypeSize);
    return lCount;
}

///////////////////////////////////////////////////////////////////////////////
//  SECS_COUNT  CDataItem::GetCount(void) const
//
//  Description:        Get Data Item Length, in bytes, including Data Item
//                      Header and Body
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       SECS_LENGTH: Get Data Item Length in bytes
//
//  Comments:           Get Data Item Length, in bytes, including Data Item
//                      Header and Body
//
///////////////////////////////////////////////////////////////////////////////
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

///////////////////////////////////////////////////////////////////////////////
//  bool            CDataItem::IsEmpty(void) const
//
//  Description:        The IsEmpty method tests a CDataItem object for the
//                      empty condition.
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       bool: true if this CDataItem object is empty;
//                      otherwise, it is false.
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
bool            CDataItem::IsEmpty(void) const
{
    if ( nBufferActualLength == 0)
        return true;
    else
        return false;
}

///////////////////////////////////////////////////////////////////////////////
//  SECS_LENGTH     CDataItem::GetDataValueLength(SECS_BYTE nLB,
//                                                SECS_POSITION pPos)
//
//  Description:        Get Data Item Body (value field) Length in bytes
//
//  Arguments:  IN      SECS_BYTE nLB -
//                      Number of the length bytes of this Data Item Header
//
//                      SECS_POSITION pPos -
//                      The position of the length bytes in this Data Item
//                      Header
//
//              OUT     N/A
//
//  Return Value:       SECS_LENGTH: Data Item Body length
//
//  Comments:           This static function gets Data Item Body
//                      (only value field) length in bytes from length byte(s)
//                      of the Data Item Header.
//
///////////////////////////////////////////////////////////////////////////////
SECS_LENGTH     CDataItem::GetDataValueLength(SECS_BYTE nLB,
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

///////////////////////////////////////////////////////////////////////////////
//  bool        CDataItem::IsNextValueExist(void) const
//
//  Description:        The IsNextValueExist method tests a CDataItem object
//                      for the existing of next value (from current position).
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       bool: true if this CDataItem object has next value;
//                      otherwise, it is false.
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
bool    CDataItem::IsNextValueExist(void) const
{
    if ( lCurAvailableTextLen > 0)
        return true;
    else
        return false;
}

// END of functions to Get Data from Data Item begin



///////////////////////////////////////////////////////////////////////////////
//  SECS_LENGTH     CDataItem::GetLatestWBytes  (void) const
//
//  Description:        Get Latest written bytes during last data writing
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       SECS_LENGTH: Recent number of bytes, which are written
//                      into Data Item
//
//  Comments:           This function gets recent number of bytes, which are
//                      written into Data Item.
//
///////////////////////////////////////////////////////////////////////////////
SECS_LENGTH     CDataItem::GetLatestWBytes  (void) const
{
    return nWrittenValueLength;
}

///////////////////////////////////////////////////////////////////////////////
//  SECS_LENGTH     CDataItem::GetLatestRBytes  (void) const
//
//  Description:        Get Latest read bytes during last data reading
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       SECS_LENGTH: Recent number of bytes, which are read
//                      from Data Item
//
//  Comments:           This function gets recent number of bytes, which are
//                      read from Data Item.
//
///////////////////////////////////////////////////////////////////////////////
SECS_LENGTH     CDataItem::GetLatestRBytes  (void) const
{
    return nReadValueLength;
}


// Get properties from current position without change it

///////////////////////////////////////////////////////////////////////////////
//  SECS_POSITION   CDataItem::GetCurPosition(void) const
//
//  Description:        Get current position of the pointer to get the data
//                      value from Data Item
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       SECS_POSITION: Current position
//
//  Comments:           This function gets current position of the pointer in
//                      this Data Item to get the data value from it.
//
///////////////////////////////////////////////////////////////////////////////
SECS_POSITION   CDataItem::GetCurPosition(void) const
{
    if ( lCurAvailableTextLen > 0 )
        return pCurPos;
    else
        return NULL;
}

///////////////////////////////////////////////////////////////////////////////
//  eSEMISecsType   CDataItem::GetCurDataType() const
//
//  Description:        Get SEMI Secs type of the current Data Item
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       eSEMISecsType: SEMI Secs type
//
//  Comments:           This function gets SEMI Secs type of the current
//                      Data Item. Method is used for List type Data Item
//
///////////////////////////////////////////////////////////////////////////////
eSEMISecsType   CDataItem::GetCurDataType() const
{
    return GetPosDataType(pCurPos);
}

///////////////////////////////////////////////////////////////////////////////
//  SECS_BYTE   CDataItem::GetCurDataFormat(void) const
//
//  Description:        Get Format of the current Data Item
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       SECS_BYTE: SEMI Data Item Format byte
//
//  Comments:           This function gets SEMI SECS Format byte
//                      of the current Data Item Header
//
///////////////////////////////////////////////////////////////////////////////
SECS_BYTE       CDataItem::GetCurDataFormat(void) const
{
    GetCurDataType();
    GetCurDataLBCount();    // throw SECSError::length_bytes_count_error();
    return (*pCurPos);
}

///////////////////////////////////////////////////////////////////////////////
//  SECS_BYTE   CDataItem::GetCurDataLBCount(void) const
//
//  Description:        Get Length Bytes count of the current Data Item
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       SECS_BYTE: Data Item Length Bytes count
//
//  Comments:           This function gets Length Bytes count of the current
//                      Data Item
//
///////////////////////////////////////////////////////////////////////////////
SECS_BYTE       CDataItem::GetCurDataLBCount(void) const
{
    return GetPosDataLBCount(pCurPos);
}

///////////////////////////////////////////////////////////////////////////////
//  SECS_LENGTH  CDataItem::GetCurBytesCount(void) const
//
//  Description:        Get current Data Item length by Data Item Header
//                      length byte(s).
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       SECS_COUNT: Data Item Length Bytes count
//
//  Comments:           This function gets the length, in bytes, of the Data
//                      Item Body.
//                      If Data Item is a List this function
//                      returns the count of elements in list.
//
///////////////////////////////////////////////////////////////////////////////
SECS_LENGTH  CDataItem::GetCurBytesCount(void) const
{
    SECS_BYTE nLB = GetCurDataLBCount();
                    // throw SECSError::length_bytes_count_error();
  
    return GetDataValueLength(nLB, pCurPos + 1);
}

///////////////////////////////////////////////////////////////////////////////
//  SECS_COUNT      CDataItem::GetCurDataCount(void) const
//
//  Description:        Get Count parameter of the current Data Item
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       SECS_COUNT: Data Item Count parameter
//
//  Comments:           This function gets count parameter of the current
//                      Data Item
//
///////////////////////////////////////////////////////////////////////////////
SECS_COUNT      CDataItem::GetCurDataCount(void) const
{
    SECS_SIZE   nSECSTypeSize = GetSECSTypeSize( GetCurDataType() );

    SECS_COUNT  nBytesCount = GetCurBytesCount();
    SECS_COUNT lCount = nBytesCount / static_cast<SECS_COUNT>(nSECSTypeSize);
    return lCount;
}

///////////////////////////////////////////////////////////////////////////////
//  SECS_COUNT  CDataItem::GetCurCount(void) const
//
//  Description:        Get Count parameter of the current Data Item
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       SECS_COUNT: Data Item Count parameter
//
//  Comments:           This function gets count parameter of the current
//                      Data Item
//
///////////////////////////////////////////////////////////////////////////////
SECS_COUNT  CDataItem::GetCurCount(void) const
{
    return GetCurDataCount();
}

///////////////////////////////////////////////////////////////////////////////
//  SECS_LENGTH     CDataItem::GetCurDataLength(void) const
//
//  Description:        Get current Data Item length
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       SECS_COUNT: Data Item length
//
//  Comments:           This function gets length of the current Data Item
//                      If Data Item is a List this function returns the
//                      count of elements in list.
//
///////////////////////////////////////////////////////////////////////////////
SECS_LENGTH     CDataItem::GetCurDataLength(void) const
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

SECS_POSITION     CDataItem::GetCurDataPosition(void) const
{
    // Length Bytes count (nLB)
    SECS_BYTE nLB = GetCurDataLBCount();
                    // throw SECSError::Length_Bytes_Count_Error();
  
    SECS_POSITION pPosition = pCurPos + 1;
    
    if ( GetCurDataType() != SEMI_L)
            // throw SECSError::Unknown_Type_Error();
    {
        pPosition += nLB;
    }
    return pPosition;
}


// Get NEXT (in current position) Data Item SEMI Secs type

///////////////////////////////////////////////////////////////////////////////
//  eSEMISecsType   CDataItem::GetNextDataType(void) const
//
//  Description:        Get SEMI Secs type of the next Data Item
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       eSEMISecsType: SEMI Secs type
//
//  Comments:           This function gets SEMI Secs type
//                      of the next Data Item
//
///////////////////////////////////////////////////////////////////////////////
eSEMISecsType   CDataItem::GetNextDataType(void) const
{
    return GetCurDataType();
}

///////////////////////////////////////////////////////////////////////////////
//  SECS_BYTE       CDataItem::GetNextDataFormat(void) const
//
//  Description:        Get Format of the next Data Item
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       SECS_BYTE: SEMI SECS Format Code
//
//  Comments:           This function gets SEMI SECS Format Code
//                      of the next Data Item
//
///////////////////////////////////////////////////////////////////////////////
SECS_BYTE       CDataItem::GetNextDataFormat(void) const
{
    return GetCurDataFormat();
}

///////////////////////////////////////////////////////////////////////////////
//  SECS_BYTE       CDataItem::GetNextDataLBCount(void) const
//
//  Description:        Get Length Bytes count of the next Data Item
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       SECS_BYTE: Data Item Length Bytes count
//
//  Comments:           This function gets Length Bytes count of the next
//                      Data Item
//
///////////////////////////////////////////////////////////////////////////////
SECS_BYTE       CDataItem::GetNextDataLBCount(void) const
{
    return GetCurDataLBCount();
}

///////////////////////////////////////////////////////////////////////////////
//  SECS_COUNT      CDataItem::GetNextDataCount(void) const
//
//  Description:        Get Count parameter of the next Data Item
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       SECS_COUNT: Data Item Count parameter
//
//  Comments:           This function gets count parameter of the next
//                      Data Item
//
///////////////////////////////////////////////////////////////////////////////
SECS_COUNT      CDataItem::GetNextDataCount(void) const
{
    return GetCurDataCount();
}

///////////////////////////////////////////////////////////////////////////////
//  SECS_COUNT  CDataItem::GetNextBytesCount(void) const
//
//  Description:        Get next Data Item bytes count from length byte(s)
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       SECS_COUNT: Data Item Length Bytes count
//
//  Comments:           This function gets Length Bytes count of the next
//                      Data Item
//                      If Data Item is a List this function
//                      returns the count of elements in list.
//
///////////////////////////////////////////////////////////////////////////////
SECS_COUNT  CDataItem::GetNextBytesCount(void) const
{
    return GetCurBytesCount();
}

///////////////////////////////////////////////////////////////////////////////
//  SECS_COUNT  CDataItem::GetNextCount(void) const
//
//  Description:        Get Count parameter of the next Data Item
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       SECS_COUNT: Data Item Count parameter
//
//  Comments:           This function gets count parameter of the next
//                      Data Item
//
///////////////////////////////////////////////////////////////////////////////
SECS_COUNT  CDataItem::GetNextCount(void) const
{ 
    return GetCurCount();
}

///////////////////////////////////////////////////////////////////////////////
//  SECS_LENGTH     CDataItem::GetNextDataLength(void) const
//
//  Description:        Get next Data Item length
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       SECS_COUNT: Data Item length
//
//  Comments:           This function gets length of the next Data Item.
//                      If Data Item is a List this function returns the
//                      count of elements in list.
//
///////////////////////////////////////////////////////////////////////////////
SECS_LENGTH     CDataItem::GetNextDataLength(void) const
{
    return GetCurDataLength();
}

///////////////////////////////////////////////////////////////////////////////
//  void        CDataItem::GetNextDataValue (SECS_COUNT lCount,
//                                           SECS_SIZE nSECSTypeSize,
//                                           void* pData)
//
//  Description:        Get next Data Item value(s)
//
//  Arguments:  IN      SECS_COUNT lCount -
//                      Number of elements in next Data Item
//
//                      SECS_SIZE nSECSTypeSize -
//                      size of SEMI SECS Data Type element
//
//              OUT     void* pData -
//                      Pointer to the buffer for a value set of this Data Item
//
//  Return Value:       N/A
//
//  Comments:           This function gets value(s) from next Data Item Body
//                      and place it in the buffer
//
///////////////////////////////////////////////////////////////////////////////
void        CDataItem::GetNextDataValue (SECS_COUNT lCount,
                                         SECS_SIZE nSECSTypeSize,
                                         void* pData) const
{
    GetDataValue(pCurPos, lCount, nSECSTypeSize, pData);
}


///////////////////////////////////////////////////////////////////////////////
//  SECS_COUNT  CDataItem::DeleteFirstDataItems(int nDataItems /*=1*/)
//
//  Description:        Delete given number first Data Items
//
//  Arguments:  IN      int nDataItems -
//                      Number of removed Data Items
//
//              OUT     N/A
//
//  Return Value:       SECS_COUNT: Number of removed Data Items
//
//  Comments:           This function removes Data Items from begin of the
//                      Data Item
//
///////////////////////////////////////////////////////////////////////////////
SECS_COUNT  CDataItem::DeleteFirstDataItems(int nDataItems /*=1*/)
{
    SetBeginforGetValue();
  
    int iDItem = 0;
    for (iDItem = 0; iDItem < nDataItems; iDItem++ )
    {
        if ( (int)lCurAvailableTextLen < 0 )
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

        nBufferActualLength -= sizeDelete;
        memcpy( pDataItemBuffer, pDataItemBuffer + sizeDelete,
                                                nBufferActualLength);

        lCurAvailableTextLen -= sizeDelete;
    }

    return (SECS_COUNT)iDItem;
}

///////////////////////////////////////////////////////////////////////////////
//  SECS_COUNT      CDataItem::GetValue(eSEMISecsType pSEMISecsType,
//                                      void* pValue /*=NULL*/)
//
//  Description:        Get first Data Item value(s)
//
//  Arguments:  IN      eSEMISecsType pSEMISecsType -
//                      SEMI SECS Data Type
//
//              OUT     void* pValue -
//                      Pointer to the buffer for a value set of this Data Item
//
//  Return Value:       SECS_COUNT:
//
//  Comments:           This function gets value(s) from next Data Item Body
//                      and place it in the buffer
//
///////////////////////////////////////////////////////////////////////////////
SECS_COUNT      CDataItem::GetValue(eSEMISecsType pSEMISecsType,
                                    void* pValue /*=NULL*/)
{
    return GetFirstValue(pSEMISecsType, pValue);  
                        //throw SECSError::Different_Types_Error();
}

// Get First Data Item Value
///////////////////////////////////////////////////////////////////////////////
//  SECS_COUNT      CDataItem::GetFirstValue(eSEMISecsType pSEMISecsType,
//                                           void* pValue /*=NULL*/)
//
//  Description:        Get first Data Item value(s)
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
//                      and place it in the buffer.
//
///////////////////////////////////////////////////////////////////////////////
SECS_COUNT      CDataItem::GetFirstValue(eSEMISecsType pSEMISecsType,
                                         void* pValue /*=NULL*/)
{
    SetBeginforGetValue();
    return GetNextValue(pSEMISecsType,pValue);
                //throw SECSError::Different_Types_Error();
}

///////////////////////////////////////////////////////////////////////////////
//  SECS_COUNT      CDataItem::GetNextValue(eSEMISecsType pSEMISecsType,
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
//                      SECSError::different_types_error is throwed.
//
///////////////////////////////////////////////////////////////////////////////
SECS_COUNT      CDataItem::GetNextValue(eSEMISecsType pSEMISecsType,
                                        void* pValue /*=NULL*/) const 
                    throw(SECSError::different_types_error)
{
    nReadValueLength = 0;

    SECS_COUNT lCount = 0;  //SECS_ERRDI;   //-3L;
    if ( (int)lCurAvailableTextLen < 0 )
        return SECS_ERRDI;  //lCount;   // Data Item Error

    eSEMISecsType pRealDataType = GetNextDataType();
    if ( pRealDataType != pSEMISecsType )
        throw SECSError::different_types_error();
  
    // Length Bytes count (nLB)
    SECS_BYTE nLB = GetNextDataLBCount();     
                // throw SECSError::length_bytes_count_error();
  
    // Get Data Value Length in bytes (nBytesCount)
    SECS_SIZE nBytesCount = GetNextBytesCount();
    pCurPos ++; lCurAvailableTextLen --;    // for FORMAT (with) nLB
    pCurPos += nLB;
    lCurAvailableTextLen -= static_cast<SECS_LENGTH>(nLB);
    nReadValueLength += 1 + static_cast<SECS_LENGTH>(nLB);

    if ( (int)lCurAvailableTextLen < 0 )
        return SECS_ERRSS;      // SECS Size Error

    SECS_SIZE nSECSTypeSize = GetSECSTypeSize (pSEMISecsType);
    lCount = nBytesCount / static_cast<SECS_COUNT>(nSECSTypeSize);

    if ( pSEMISecsType == SEMI_L)
        return lCount;

    // Get Data Values
    GetNextDataValue(lCount, nSECSTypeSize, pValue);

    lCurAvailableTextLen -= nBytesCount;
    nReadValueLength += nBytesCount;

    if ( (int)lCurAvailableTextLen < 0 )
        return SECS_ERRDI;   // Data Item Error

    return lCount;
}

////////////////////////////////////////////////////////////////////////////////
//  void CDataItem::GetValueAsString(std::string& stringValue,
//                                   char cDelimiter /*=' '*/) const
//
//  Description:        Get values of the current Data Item from as string.
//
//  Arguments:  IN      char cDelimiter -
//                      Delimiter of array values. The delimiter default value 
//                      is space symbol (' ').
//
//              OUT     std::string& stdstringValue -
//                      Data Item value(s) as string. 
//                      In case of array different values are separated off by
//                      given delimiter, which default value is space symbol 
//                      (' ').
//
//  Return Value:       N/A
//
//  Comments:           To get correct value to call SetBeginforGetValue()
//                      method.
////////////////////////////////////////////////////////////////////////////////
void CDataItem::GetValueAsString(std::string& stringValue,
                                 char cDelimiter /*=' '*/) const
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




///////////////////////////////////////////////////////////////////////////////
//  static void CDataItem::GetDataValue(SECS_POSITION& pCurPos,
//                                  SECS_COUNT lCount,
//                                  SECS_SIZE nSECSTypeSize,
//                                  void* pData)
//
//  Description:        Get Data Item value(s) from Data Item Body
//
//  Arguments:  IN      SECS_COUNT lCount -
//                      Number of elements in this Data Item
//
//                      SECS_SIZE nSECSTypeSize -
//                      size of SEMI SECS Data Type element
//
//              OUT     SECS_POSITION& pCurPos -
//                      Pointer to position of the Data Item Body
//
//                      void* pData -
//                      Pointer to the buffer for a value set of this Data Item
//
//  Return Value:       N/A
//
//  Comments:           This static function gets given SEMI type value(s)
//                      from Data Item Body and place it in the buffer
//
///////////////////////////////////////////////////////////////////////////////
void    CDataItem::GetDataValue(SECS_POSITION& pCurPos, SECS_COUNT lCount,
                                SECS_SIZE nSECSTypeSize, void* pData)
{
    // Data Values
    SECS_BYTE* pbData = (SECS_BYTE*)pData;
    for (SECS_COUNT iL=0; iL < lCount; iL++)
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

///////////////////////////////////////////////////////////////////////////////
//  static void CDataItem::SetDataValue(SECS_POSITION& pCurPos,
//                                  SECS_COUNT lCount,
//                                  SECS_SIZE nSECSTypeSize,
//                                  const void* pData)
//
//  Description:        Set Data Item value(s) into the Data Item Body
//
//  Arguments:  IN      SECS_COUNT lCount -
//                      Number of elements which will be writing to the Data
//                      Item
//
//                      SECS_SIZE nSECSTypeSize -
//                      size of SEMI SECS Data Type element
//
//                      const void* pData -
//                      Pointer to the buffer of the value set
//
//              OUT     SECS_POSITION& pCurPos -
//                      Pointer to current position of the Data Item Body
//
//  Return Value:       N/A
//
//  Comments:           This static function sets given SEMI type value(s)
//                      into the Data Item Body from the buffer
//
///////////////////////////////////////////////////////////////////////////////
void    CDataItem::SetDataValue(SECS_POSITION& pCurPos, SECS_COUNT lCount,
                                SECS_SIZE nSECSTypeSize, const void* pData)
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

///////////////////////////////////////////////////////////////////////////////
//  SECS_COUNT CDataItem::SetValue (eSEMISecsType SEMISecsType,
//                                  const void* pValue,
//                                  SECS_COUNT lCount)
//
//  Description:        Set Data Item value(s) into the Data Item Body
//
//  Arguments:  IN      eSEMISecsType SEMISecsType -
//                      SEMI SECS type of the data value(s)
//
//                      const void* pData -
//                      Pointer to the buffer of the value set
//                    
//                      SECS_COUNT lCount -
//                      Number of elements which will be writing in the Data
//                      Item Body
//
//              OUT     N/A
//
//  Return Value:       SECS_COUNT: actual number of values converted
//
//  Comments:           This function sets given SEMI type value(s)
//                      into the Data Item Body from the buffer.
//
///////////////////////////////////////////////////////////////////////////////
SECS_COUNT CDataItem::SetValue(eSEMISecsType SEMISecsType,
                               const void* pValue, SECS_COUNT lCount)
{
    return SetFirstValue( SEMISecsType, pValue,lCount);
                //throw SECSError::SECS_Size_Error();
}

///////////////////////////////////////////////////////////////////////////////
//  SECS_COUNT CDataItem::SetFirstValue(eSEMISecsType SEMISecsType,
//                                      const void* pValue,
//                                      SECS_COUNT lCount)
//
//  Description:        Set first Data Item value(s) into the Data Item Body
//
//  Arguments:  IN      eSEMISecsType SEMISecsType -
//                      SEMI SECS type of the data value(s)
//
//                      const void* pData -
//                      Pointer to the buffer of the value set
//                    
//                      SECS_COUNT lCount -
//                      Number of elements which will be writing in the Data
//                      Item Body
//
//              OUT     N/A
//
//  Return Value:       SECS_COUNT: actual number of values converted
//
//  Comments:           This function sets given SEMI type value(s)
//                      into the Data Item Body from the buffer.
//
///////////////////////////////////////////////////////////////////////////////
SECS_COUNT CDataItem::SetFirstValue(eSEMISecsType SEMISecsType,
                                    const void* pValue, SECS_COUNT lCount)
{
    SetBeginforSetValue();
    return SetNextValue( SEMISecsType, pValue, lCount);
            //throw SECSError::SECS_size_Error();
}

///////////////////////////////////////////////////////////////////////////////
//  SECS_COUNT CDataItem::SetNextValue( eSEMISecsType SEMISecsType,
//                                      const void* pValue,
//                                      SECS_COUNT lCount)
//              throw SECSError::SECS_size_error();
//
//  Description:        Set next Data Item value(s) into the Data Item Body.
//
//  Arguments:  IN      eSEMISecsType SEMISecsType -
//                      SEMI SECS type of the data value(s)
//
//                      const void* pData -
//                      Pointer to the buffer of the value set
//                    
//                      SECS_COUNT lCount -
//                      Number of elements which will be writing in the Data
//                      Item Body
//
//              OUT     N/A
//
//  Return Value:       SECS_COUNT: actual number of values converted
//
//  Comments:           This function sets given SEMI type value(s)
//                      into the Data Item Body from the buffer.
//                      if available size of Data Item Body is not enough
//                      then exception SECSError::SECS_size_error is throwed.
//
///////////////////////////////////////////////////////////////////////////////
SECS_COUNT CDataItem::SetNextValue(eSEMISecsType SEMISecsType,
                                   const void* pValue,
                                   SECS_COUNT lCount)
                    throw(SECSError::SECS_size_error)
{
    nWrittenValueLength = 0;

    SECS_BYTE nLB = 1;
    if ( lCount <= 0xFF )           nLB = 0x01;
    else if ( lCount <= 0xFFFF )    nLB = 0x02;
    else                            nLB = 0x03;

    // Write FORMAT (Item Header)
    if ( lCurAvailableTextLen < static_cast<SECS_LENGTH>(1 + nLB) )
        if ( !IncreaseBuffer(1 + nLB) )
            throw SECSError::SECS_size_error();
  
    SECS_BYTE uiFORMAT = (SEMISecsType << 2) + nLB;
    *pCurPos = uiFORMAT;
    pCurPos ++;
    lCurAvailableTextLen --;
    nBufferActualLength ++;
    nWrittenValueLength ++;

    // Write Length bytes (Item Header)
    SECS_SIZE nSECSTypeSize = GetSECSTypeSize (SEMISecsType); 
    SECS_SIZE nBytesCount = lCount * static_cast<SECS_COUNT>(nSECSTypeSize);

    SECS_POSITION pUC = ((SECS_POSITION)(&nBytesCount)) + nLB - 1;
    for ( SECS_BYTE i=0; i<nLB; i++)
    {
        *(pCurPos++) = *(pUC--);
    }
    lCurAvailableTextLen -= static_cast<SECS_LENGTH>(nLB);
    nBufferActualLength +=  static_cast<SECS_LENGTH>(nLB);
    nWrittenValueLength +=  static_cast<SECS_LENGTH>(nLB);

    // Item Body
    if ( SEMISecsType != SEMI_L)
    {
        // Data Values
        if ( lCurAvailableTextLen < static_cast<SECS_LENGTH>(nBytesCount) )
            if ( !IncreaseBuffer(nBytesCount) )
                throw SECSError::SECS_size_error();

        SetDataValue(pCurPos,lCount,nSECSTypeSize, pValue);

        lCurAvailableTextLen -= static_cast<SECS_LENGTH>(nBytesCount);
        nBufferActualLength += static_cast<SECS_LENGTH>(nBytesCount);
        nWrittenValueLength += static_cast<SECS_LENGTH>(nBytesCount);
    }

    return lCount;
}

///////////////////////////////////////////////////////////////////////////////
//  void CDataItem::CatDataItem(const CDataItem* paDataItem)
//          throw SECSError::SECS_size_error();
//
//  Description:        Concatenates a new Data Item to the end of a Data Item
//
//  Arguments:  IN      const CDataItem* paDataItem -
//                      A Data Item to concatenate to this Data Item.
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           This method joins Data Item to the end of this Data
//                      Item. You should be aware that (memory) exceptions may
//                      occur whenever you use this concatenation because new
//                      storage may be allocated for Data Item added to this
//                      CDataItem object.
//                      if available size of Data Item Body is not enough
//                      then exception SECSError::SECS_size_error is throwed.
//
///////////////////////////////////////////////////////////////////////////////
void CDataItem::CatDataItem(const CDataItem* paDataItem)
                    throw(SECSError::SECS_size_error)
{
    SECS_LENGTH nLength = paDataItem->GetActualLength();
    if ( lCurAvailableTextLen < nLength)
    {
        if ( !IncreaseBuffer(nLength) )
            throw SECSError::SECS_size_error();
    }
  
    SECS_BYTE* paBuffer = paDataItem->GetBuffer();
  
    memcpy(pCurPos, paBuffer, nLength);
  
    lCurAvailableTextLen -= nLength;
    nBufferActualLength += nLength;
    pCurPos += nLength;
}



///////////////////////////////////////////////////////////////////////////////
//  void CDataItem::ConvValuesToString(eSEMISecsType eType,
//                                   SECS_COUNT lCount,
//                                   const void* pDataBuffer,
//                                   std::string& strValue,
//                                   char cDelimiter /*=' '*/)
//
//  Description:        Convert values of the SECS Message Data Item from 
//                      binary to text interpretation with using the delimiter
//                      for array data.
//
//  Arguments:  IN      eSEMISecsType eType -
//                      The value of a SEMI data Format Code.
//
//                      SECS_COUNT lCount -
//                      The count of value elements.
//
//                      const void* pDataBuffer -
//                      The pointer to the buffer of the SECS Message values in 
//                      binary interpretation.
//
//                      char cDelimiter -
//                      The delimiter to separate the array data. The default 
//                      value is space symbol (' ').
//
//              OUT     std::string& strValue -
//                      The container std::string object for the converted value(s).
//
//  Return Value:       N/A
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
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

///////////////////////////////////////////////////////////////////////////////
//  void CDataItem::ConvLValueToString(eSEMISecsType eType,
//                                   SECS_COUNT lCount,
//                                   std::string& strValue)
//
//  Description:        Convert list type data value (count parameter) to text
//                      interpretation.
//
//  Arguments:  IN      eSEMISecsType eType -
//                      The value of a SEMI data Format Code.
//
//                      SECS_COUNT lCount -
//                      The count of value elements.
//
//              OUT     std::string& strValue -
//                      The container std::string object for the converted value(s).
//
//  Return Value:       N/A
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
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

///////////////////////////////////////////////////////////////////////////////
//  void CDataItem::ConvAValueToString(eSEMISecsType eType,
//                                   SECS_COUNT lCount,
//                                   const void* pDataBuffer,
//                                   std::string& strValue)
//
//  Description:        Convert ASCII type data value(s) to text interpretation.
//
//  Arguments:  IN      eSEMISecsType eType -
//                      The value of a SEMI data Format Code.
//
//                      SECS_COUNT lCount -
//                      The count of value elements.
//
//                      const void* pDataBuffer -
//                      The pointer to the buffer of the SECS Message values in 
//                      binary interpretation.
//
//              OUT     std::string& strValue -
//                      The container std::string object for the converted value(s).
//
//  Return Value:       N/A
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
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

        format(strValue, "\"%s\"", pValue );
        delete[] pValue;
    }
}

///////////////////////////////////////////////////////////////////////////////
//  void CDataItem::ConvNoALValueToString(eSEMISecsType eType,
//                                      SECS_COUNT lCount,
//                                      const void* pDataBuffer,
//                                      std::string& strValue,
//                                      char cDelimiter)
//
//  Description:        Convert values of the SECS Message Data Item except 
//                      ASCII and List type to text interpretation. 
//                      The delimiter is used in case of array data.
//
//  Arguments:  IN      eSEMISecsType eType -
//                      The value of a SEMI data Format Code.
//
//                      SECS_COUNT lCount -
//                      The count of value elements.
//
//                      const void* pDataBuffer -
//                      The pointer to the buffer of the SECS Message values in 
//                      binary interpretation.
//
//                      char cDelimiter -
//                      The delimiter to separate the array data. The default 
//                      value is space symbol (' ').
//
//              OUT     std::string& strValue -
//                      The container std::string object for the converted value(s).
//
//  Return Value:       N/A
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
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
            if ( iVar == 0 )
                strValue += " ";
            else
                strValue += cDelimiter;
            strValue += strCurStrVal;
        }
    }
}

///////////////////////////////////////////////////////////////////////////////
//  void CDataItem::ConvertValueToString(void* pScalarVariable,
//                                     eSEMISecsType SecsType,
//                                     char* sValue )
//
//  Description:        Converts scalar data value to text interpretation 
//                      taking into account the SEMI data Format Code of data.
//
//  Arguments:  IN      const void* pScalarVariable - 
//                      A pointer to converted data value.
//
//                      eSEMISecsType SecsType -
//                      SEMI data Format Code of data.
//
//              OUT     std::string& sValue -
//                      TThe container std::string object for the converted data.
//
//  Return Value:       N/A
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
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


///////////////////////////////////////////////////////////////////////////////
//  bool CSECSMsg::ValidityMsg(SECS_BYTE* pReceivedBuffer,
//                             SECS_LENGTH lMsgMaxLength)
//              throw(SECSError::empty_message_error,
//                    SECSError::invalid_message_error,
//                    SECSError::unknown_type_error,
//                    SECSError::list_count_error,
//                    SECSError::message_overflow_error)
//
//  Description:        Implement a validity check of a Message as SECS Message.
//
//  Arguments:  IN      SECS_BYTE* pReceivedBuffer -
//                      A pointer to received message buffer.
//
//                      SECS_LENGTH lMsgMaxLength -
//                      The length of the received message.
//
//              OUT     N/A
//
//  Return Value:       bool: true if the tested message is correct SECS 
//                      Message.
//
//  Comments:           The SECSError objects represent exception conditions.
//                      The following exceptions are throwed.
//                      SECSError::empty_message_error
//                       if the pointer to the message buffer is NULL or 
//                       if SECS Message buffer available length is less than 
//                       message length and message header bytes count.
//                      SECSError::invalid_message_error
//                       if the SECS Message buffer length is less than 
//                       message length and message header bytes count.
//                      SECSError::unknown_type_error
//                       if SEMI Format Code (data type) of Data Item  
//                       is not defined.
//                      SECSError::list_count_error
//                       if list does not have all its elements or they 
//                       are not read successfully.
//                      SECSError::message_overflow_error
//                       if SECS Message is read, but message available length
//                       is great than zero.
//
///////////////////////////////////////////////////////////////////////////////
bool CSECSMsg::ValidityMsg(SECS_BYTE* pReceivedBuffer,
                           SECS_LENGTH lMsgMaxLength)
                throw(SECSError::empty_message_error,
                      SECSError::invalid_message_error,
                      SECSError::unknown_type_error,
                      SECSError::list_count_error,
                      SECSError::message_overflow_error)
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

///////////////////////////////////////////////////////////////////////////////
//  bool CSECSMsg::IsListFilled(CDataItem* pDItem)
//        throw(SECSError::unknown_type_error)
//
//
//  Description:        Tests a list type CDataItem object
//                      for the existing and readable of all its elements.
//
//  Arguments:  IN      N/A
//
//              OUT     CDataItem* pDItem -
//                      The pointer to buffer for tested Data Item.
//
//  Return Value:       bool: true if the tested data item is correct. 
//                      Otherwise function returns false.
//
//  Comments:           The SECSError objects represent exception conditions.
//                      In case that the SEMI Format Code (data type) of Data Item  
//                      is not defined the exception SECSError::unknown_type_error
//                      is throwed.
//
///////////////////////////////////////////////////////////////////////////////
bool CSECSMsg::IsListFilled(CDataItem* pDItem)
        throw(SECSError::unknown_type_error)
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

///////////////////////////////////////////////////////////////////////////////
//  bool CSECSMsg::Validity_NoL(CDataItem* pDItem,
//                              eSEMISecsType nType)
//
//  Description:        Implement a validity check of a data item in 
//                      SECS Message.
//
//  Arguments:  IN      eSEMISecsType nType -
//                      SEMI Type of Data Item Value.
//
//              OUT     CDataItem* pDItem -
//                      The pointer to buffer for Data Item in current position
//                      of SECS message.
//
//  Return Value:       bool: true if the tested data item is correct. 
//                      Otherwise function returns false.
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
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


// Is End of data item.
bool  CDataItem::isEODI() const
{
    bool bIsEODI = false;
    if (pCurPos >= pDataItemBuffer + nBufferActualLength)
        bIsEODI = true; //The end of data item is reached.
    return bIsEODI;
}