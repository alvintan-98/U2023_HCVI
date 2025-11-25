//*****************************************************************************
//
//  Revision Information:
//
//  ---------------------------------------------------------------------------
//
//  Date:           12/2/2007
//  Author:         Armen Margaryan
//  Comment:        Modifications, concerning with strchr() function
//                  in GetSMLType, CreateSMLLines, GetSnFmW. Input parameters
//                  of these functions are changed from const char* to char* 
//                  because the functions are modifiing the buffer.
//
//  $Revision:      11 $
//  $Date:          27 June, 2006 $
//  $Author:        Victor Dallakyan $
//  $Reason:        The methods convertDItemToSML() and getSecsPrmList(),
//                  are added to the project.$
//  ---------------------------------------------------------------------------
//
//  $Revision:      10 $
//  $Date:          22 June, 2006$
//  $Author:        Victor Dallakyan $
//  $Reason:        The function CSMLMsg::ConvDItemToSML() is added. $
//  ---------------------------------------------------------------------------
//
//  $Revision:      9 $
//  $Date:          27 December, 2005$
//  $Author:        Victor Dallakyan $
//  $Reason:        The function CSMLMsg::ConvDItemToString() is updated. $
//  ---------------------------------------------------------------------------
//
//  $Revision:      8 $
//  $Date:          01 May, 2005$
//  $Author:        Victor Dallakyan $
//  $Reason:        CStdString references are removed from project.
//                  The getting of the Boolean type is corrected in the method
//                  GetItemData. $
//  ---------------------------------------------------------------------------
//
//  $Revision:      7 $
//  $Date:          31 March, 2005 $
//  $Author:        Armen Margaryan $
//  $Reason:        Correction in GetStream() and GetFunction(). $
//
//  ---------------------------------------------------------------------------
//
//  $Revision:      6 $
//  $Date:          15 Feb, 2005 $
//  $Author:        Armen Margaryan $
//  $Reason:        Correction in GetStream() and GetFunction(). Using %u
//					in sscanf causes stack corruption, replaced by %c. $
//  ---------------------------------------------------------------------------
//
//  $Revision:      5 $
//  $Date:          09.10.04 12:20 $
//  $Author:        Victor Dallakyan $
//  $Reason:        The correction in functions GetItemData: 
//                  The if block for read data values (by ReadDataValues)
//                  is placed in try block. $
//  ---------------------------------------------------------------------------
//
//  $Revision:      4 $
//  $Date:          08.11.04 12:20 $
//  $Author:        Victor Dallakyan $
//  $Reason:        The correction in functions BracketsAccordance (for (...))
//                  and GetItemData (case SEMI_A:)  $
//  ---------------------------------------------------------------------------
//
//  $Revision:      3 $
//  $Date:          03.01.04 17:28 $
//  $Author:        Victor Dallakyan $
//  $Reason:        The static methods
//                  CSMLMsg::ConvDItemToString(), 
//                  CSMLMsg::ConvDItemLToString().
//                  CSMLMsg::ConvDItemAToString().
//                  CSMLMsg::ConvDItemNoALToString()
//                  are added.
//                  The method CSMLMsg::ConvertValueToString() is moved to 
//                  CDataItem and replaced by the
//                  method CDataiTem::ConvertScalarValueToString(). $
//  ---------------------------------------------------------------------------
//
//  $Revision:      2 $
//  $Date:          01.19.04 17:28 $
//  $Author:        Victor Dallakyan $
//  $Reason:        The validity check of a SML messages are added. $
//  ---------------------------------------------------------------------------
//
//  $Revision:      1 $
//  $Date:          13.11.03 19:28 $
//  $Author:        Victor Dallakyan $
//  $Reason:        Initial Submission $
//  
//*****************************************************************************
//
//  $Workfile:      SMLMsg.cpp $
//
//-----------------------------------------------------------------------------
//
//  Copyright(c) Credence Systems Armenia, 2003
//
//  Version:        0.0.0.1
//
//  Date:           05/05/03
//
//  Author:         Victor Dallakyan
//
//  Description:    Implementation of the CSMLMsg class.
//
//-----------------------------------------------------------------------------

#include "SMLMsg.h"
#include <ctype.h>

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////


CSMLMsg::CSMLMsg(CSECSMsg* pSecsMsg)
throw(SECSError::SML_error)     //throw(SECSError::SML_convert_from_SECS_error)
{
    m_pSECSMessage = new CSECSMsg(pSecsMsg);

    // SML text creation by SECS Message object 
    m_size_reallocSML = pSecsMsg->GetLength();
    m_size_SMLMsg = 2 * m_size_reallocSML;
    m_pSMLMessage = (char*)malloc(m_size_SMLMsg + 1);
    memset(m_pSMLMessage, 0, m_size_SMLMsg + 1);
    try
    {
        CreateSML();
    }
    catch(SECSError::SML_error)
    {
        free(m_pSMLMessage);
        delete m_pSECSMessage;
        throw;    //SECSError::SML_convert_from_SECS_error();
    }
}

CSMLMsg::CSMLMsg(const char* pSMLMessageSource, SECS_BYTE* pSECSMsgBuffer,
                 SECS_LENGTH nSECSBufferLength)
throw(SECSError::SML_error)     //throw(SECSError::SML_convert_to_SECS_error)
{
    m_size_SMLMsg = strlen(pSMLMessageSource);
    m_size_reallocSML = 0;
    m_pSMLMessage = (char*)malloc(m_size_SMLMsg + 1);
    memcpy(m_pSMLMessage, pSMLMessageSource, m_size_SMLMsg);
    m_pSMLMessage[m_size_SMLMsg] = 0x00;

    m_pSECSMessage = new CSECSMsg(0,0,1, pSECSMsgBuffer, nSECSBufferLength);
    
    try
    {
        CreateSECS();
    }
    catch(SECSError::SML_error)
    {
        free(m_pSMLMessage);
        delete m_pSECSMessage;
        throw;  // SECSError::SML_convert_to_SECS_error();
    }
}

CSMLMsg::~CSMLMsg(void)
{
    free(m_pSMLMessage);
    delete m_pSECSMessage;
}

char* CSMLMsg::GetSMLMessage(void)
{
    return m_pSMLMessage;
}

CSECSMsg* CSMLMsg::GetSECSMessage(void)
{
    return m_pSECSMessage;
}

///////////////////////////////////////////////////////////////////////////////
//      SECS MESSAGE CONVERSION To SML INTERPRETATION   ///////////////////////
//

char* CSMLMsg::CreateSML(void)
{
    CSECSMsg* pSecsMsg = m_pSECSMessage;
    
    // Create SML structure by Received SECS Message

    SECS_BYTE uiStream = pSecsMsg->GetStream();
    SECS_BYTE uiFunction = pSecsMsg->GetFunction();
    SECS_BYTE uiWBit = pSecsMsg->GetWBit();
    int nBytes = sprintf(m_pSMLMessage, "S%uF%u %s", uiStream, uiFunction,
                            (uiWBit)?"W" : "" );
    char* pWrite = m_pSMLMessage + nBytes;

    CDataItem   DItem(pSecsMsg->GetTextBuffer(), pSecsMsg->GetTextLength());
    while ( DItem.GetAvailableLength() > 0 )
    {
        eSEMISecsType Type = DItem.GetCurDataType();
        
        const char* pType = SecsTypetoText(Type);

        if ( strcmp(pType, "L") == 0 )
        {
            GetSecsPrmList(&DItem, 0, pWrite);
        }
        else
        {
            std::string strDItem;
            if (!ConvDItemToString(&DItem, pType, strDItem))
                return m_pSMLMessage;
            std::string sStr2;
            format(sStr2, "\n   %s", strDItem.c_str()); 
            size_t nLen = sStr2.size();
            AddSMLCode(pWrite, "%s", sStr2.c_str(), nLen, m_size_SMLMsg);
        }
    }

    size_t nLen = 1;
    AddSMLCode(pWrite, "%s", ".", nLen, m_size_SMLMsg);

    return m_pSMLMessage;
}


bool CSMLMsg::ConvDItemToString(const CDataItem* pDataItem, const char* pType,
                                std::string& sValue)
{
    if (pDataItem->isEODI())    //[07.07.06]
        return false;

    if (pDataItem->GetActualLength() == 0)
        return false;

    eSEMISecsType eType = GetSEMISecsType(pType);
    if (eType == SEMI_UNKNOWN)
        return false;

    if (eType == SEMI_L)
        ConvDItemLToString(pDataItem, sValue);
    else if (eType == SEMI_A)
        ConvDItemAToString(pDataItem, sValue);
    else
        ConvDItemNoALToString(pDataItem, pType, sValue);
    return true;
}

//[27.06.06]
//bool CSMLMsg::ConvDItemToString(CDataItem* pDataItem, std::string& sValue)
bool CSMLMsg::ConvDItemToString(const CDataItem* pDataItem, std::string& sValue)
{
    if (pDataItem->isEODI())    //[07.07.06]
        return false;

    if (pDataItem->GetActualLength() == 0)
        return false;

    eSEMISecsType eType = pDataItem->GetDataType();
    if (eType == SEMI_UNKNOWN)
        return false;

    if (eType == SEMI_L)
        ConvDItemLToString(pDataItem, sValue);
    else if (eType == SEMI_A)
        ConvDItemAToString(pDataItem, sValue);
    else
    {
        const char* pType = SecsTypetoText(eType);
        ConvDItemNoALToString(pDataItem, pType, sValue);
    }
    return true;
}

//[27.06.06]
//void CSMLMsg::ConvDItemLToString(CDataItem* pDataItem, std::string& strValue)
void CSMLMsg::ConvDItemLToString(const CDataItem* pDataItem, std::string& strValue)
{
    const char* pType = "L";

    int nL_Count =  pDataItem->GetNextValue(SEMI_L);

    if ( nL_Count > 0)
    {
        std::string strValues;
        CDataItem::ConvValuesToString(SEMI_L, nL_Count, NULL, strValues);
        format(strValue, "<%s [%s]", pType, strValues.c_str() );
    }
    else
    {
        format(strValue, "<%s>", pType);
    }
}

//[27.06.06]
//void CSMLMsg::ConvDItemLToString(CDataItem* pDataItem, std::string& strValue)
void CSMLMsg::ConvDItemAToString(const CDataItem* pDataItem, std::string& strValue)
throw(SECSError::SML_error)   //throw(SECSError::SML_convert_from_SECS_error)   
{
    const char* pType = "A";

    SECS_COUNT maxct =  pDataItem->GetCurCount();
    char* pDataBuffer = new char[maxct + 1];
    memset(pDataBuffer, 0, maxct+1);
    SECS_COUNT iRet = 0;
    try
    {
        iRet = pDataItem->GetNextValue(SEMI_A, pDataBuffer);
                //throw SECSError::different_types_error();
                    //throw SECSError::length_bytes_count_error();
    }
    catch(SECSError::SECS_error)
    {
        delete[] pDataBuffer;
        throw SECSError::SML_convert_from_SECS_error(0);
    }

    if ( iRet > 0)
    {
        std::string strValues;
        CDataItem::ConvValuesToString(SEMI_A, iRet, pDataBuffer, strValues);
        //format(strValue, "<%s [%d] %s>", pType, iRet, strValues.c_str());
        format(strValue, "<%s [%d] \"%s\">", pType, iRet, strValues.c_str());   //[07.07.06]
    }
    else
    {
        format(strValue, "<%s [%d]>", pType, iRet );
    }
    delete[] pDataBuffer;
}

//[27.06.06]
//void CSMLMsg::ConvDItemNoALToString(CDataItem* pDItem, const char* pType,
//                                    std::string& sValue)
void CSMLMsg::ConvDItemNoALToString(const CDataItem* pDItem, const char* pType,
                                    std::string& sValue)
throw(SECSError::SML_error) //throw(SECSError::SML_convert_from_SECS_error)
{
    eSEMISecsType nType = GetSEMISecsType(pType);
                       // throws SECSError::unknown_type_error();
    size_t nStrLen = 0;

    SECS_COUNT nCount = pDItem->GetCurDataCount();
    nStrLen = 1 + strlen(pType) + 2;
                
    SECS_SIZE  nElSize = pDItem->GetSECSTypeSize(nType);
    unsigned char* pValue = (unsigned char*)calloc(nCount + 1, nElSize);

    SECS_COUNT iRet = 0;
    try
    {
        iRet = pDItem->GetNextValue(nType, pValue);
                //throw SECSError::different_types_error();
                    //throw SECSError::length_bytes_count_error();
    }
    catch(SECSError::SECS_error)
    {
        free(pValue);   pValue = NULL;
        throw SECSError::SML_convert_from_SECS_error(0);
    }

    std::string strValues;      char cDelimiter = ' ';
    CDataItem::ConvValuesToString(nType, iRet, pValue, strValues,  cDelimiter);
    free(pValue);
    if ( iRet > 0)
    {
        format(sValue, "<%s [%d] %s>", pType, iRet, strValues.c_str() );
    }
    else
    {
        format(sValue, "<%s [%d]>", pType, iRet );
    }
}

////private////////////////////////////////////////////////////////////////////
bool CSMLMsg::increaseBufferSize(char*& pBuffer, char*& pCurWritePos, 
                                 size_t& size_Buffer, const size_t nLen)
{
    size_t nAdditionLength = nLen + 1;
    if (nAdditionLength < m_size_reallocSML)
        nAdditionLength = m_size_reallocSML;
        
    size_t uiWritePos = pCurWritePos - pBuffer;
    pBuffer = (char*)realloc(pBuffer, size_Buffer + nAdditionLength);
    if ( !pBuffer )
        return false;

    size_Buffer += nAdditionLength; //nLen + 1;
    pCurWritePos = pBuffer + uiWritePos;
    return true;
}

//   private: /////////////////////////////////////////////////////////////////
void CSMLMsg::GetSecsPrmList(CDataItem* pDItem, int nL_Level, char*& pWrite)
{
    // Function is called by CreateSML or recursive by itself

    nL_Level ++;
    std::string szBlank(3*nL_Level, ' ');
    const char* pszBlank = szBlank.c_str();

    int nL_Count =  pDItem->GetNextValue(SEMI_L);
    bool bListFilled = false;

    const char* pType = SecsTypetoText(SEMI_L);

    std::string strValue;
    CDataItem::ConvLValueToString(SEMI_L, nL_Count, strValue);
    int iList = 0;
    if ( nL_Count <= 0 )
    {       
        bListFilled = true;
    }
    std::string sStr;
    format(sStr, "\n%s<%s %s", pszBlank, pType, strValue.c_str());
    size_t nLen = sStr.size();
    AddSMLCode(pWrite, "%s", sStr.c_str(), nLen, m_size_SMLMsg);

    while ( (!bListFilled ) && (pDItem->GetAvailableLength() > 0 ) )
    {
        eSEMISecsType Type = pDItem->GetCurDataType();
        const char* pType = SecsTypetoText(Type);
        if ( strcmp(pType, "L") == 0 )
        {
            GetSecsPrmList(pDItem,nL_Level,pWrite);
        }
        else
        {
            std::string strDItem;
            if (!ConvDItemToString(pDItem, pType, strDItem))
                return;
            std::string sStr2;
            format(sStr2, "\n   %s%s", pszBlank, strDItem.c_str()); 
            size_t nLen = sStr2.size();
            AddSMLCode(pWrite, "%s", sStr2.c_str(), nLen, m_size_SMLMsg);
        }
            
        iList ++;
        if ( iList >= nL_Count)
        {
            bListFilled = true;
        }
    }

    format(sStr, "\n%s>", pszBlank);
    nLen = sStr.size();
    AddSMLCode(pWrite, "%s", sStr.c_str(), nLen, m_size_SMLMsg);
}

void CSMLMsg::AddSMLCode(char*& pWrite, const char* format, const char* pStr,
                         const size_t nLen, size_t& size_SMLMsg)
{
    if ( pWrite + nLen >= m_pSMLMessage + size_SMLMsg )
    {
        increaseBufferSize(m_pSMLMessage, pWrite, size_SMLMsg, nLen);
    }
    pWrite += sprintf(pWrite, format, pStr );
}

const char* CSMLMsg::SecsTypetoText(eSEMISecsType Type)
{
    switch (Type)
    {
    case SEMI_L: 
        return "L";
        break;
    case SEMI_B:
        return "B";
        break;
    case SEMI_BOOL:
        return "BOOLEAN";
        break;
    case SEMI_A:
        return "A";
        break; 
    case SEMI_J:
        return "J";
        break;

    case SEMI_I8:
        return "I8";
        break;
    case SEMI_I1:
        return "I1";
        break;
    case SEMI_I2:
        return "I2";
        break;
    case SEMI_I4:
        return "I4";
        break;

    case SEMI_F8:
        return "F8";
        break;
    case SEMI_F4:
        return "F4";
        break;

    case SEMI_U8:
        return "U8";
        break;
    case SEMI_U1:
        return "U1";
        break;
    case SEMI_U2:
        return "U2";
        break;
    case SEMI_U4:
        return "U4";
        break;

    default : return "Unknown Secs Type";
        break;
    }
}

////////////////////  end of SECS  -> SML /////////////////////////////////////



////////////////////////////////////////////////////////////
//        SML MESSAGE CONVERSION  TO SECS MESSAGE         //
///////////////////////////////////////////////////////////////////////////////

//  private:    ///////////////////////////////////////////////////////////////
CSECSMsg* CSMLMsg::CreateSECS(void)
throw(SECSError::SML_error)
{
    char* pszSMLMessageBody = m_pSMLMessage;
    
    VECTOR_SML_Lines vectorSMLDataItems;
    
    //try
    //{
        SimplifySML(pszSMLMessageBody, vectorSMLDataItems);
    //}
    //catch (SECSError::SML_error)
    //{
    //    throw;
    //}

    unsigned int uStream; unsigned int uFunction; unsigned int uWBit;
    char* pszSMLFirstLine = vectorSMLDataItems[0];
    GetSnFmW(pszSMLFirstLine, &uStream, &uFunction, &uWBit);
    
    CDataItem DItem;
    try
    {
        FillDataItem(vectorSMLDataItems, DItem);
    }
    catch (SECSError::SML_error)
    {
        Clear_vectorSMLDataItems(vectorSMLDataItems);
        throw;
    }
    catch (SECSError::SECS_error)
    {
        Clear_vectorSMLDataItems(vectorSMLDataItems);
        throw SECSError::SML_convert_from_SECS_error();
    }
  
    Clear_vectorSMLDataItems(vectorSMLDataItems);
    
    // Create SECS Message
    m_pSECSMessage->SetWBit(uWBit);
    m_pSECSMessage->SetStream(uStream);
    m_pSECSMessage->SetFunction(uFunction);
    if ( m_pSECSMessage->AddDataItem(&DItem) == SECS_GOOD )
        return m_pSECSMessage;
    return NULL;
}


int CSMLMsg::EraseComments(char* pSMLMessage)
 throw(SECSError::SML_error)
{
    size_t nSMLMessageLength = strlen(pSMLMessage);
    
    //  Erase Comments following type "/* comment */"
    int nDeletedBytes = 0;
    const char* pSML_End = pSMLMessage + nSMLMessageLength;
    
    bool bIgnorableSymbol = false;
    // a symbol is Ignorable if it is not commentary symbol.
    
    bool bisComment = false;
    // true if the current symbol is commentary symbol.
    
    int iComment = 0;   // comment number

    char* pCommentStart = NULL; 
    char* pPos = NULL;
    for (pPos = pSMLMessage; pPos < pSML_End; pPos++)
    {
        if ((*pPos == '\"') && !bisComment)
        {
            bIgnorableSymbol = !bIgnorableSymbol;
            if (!bIgnorableSymbol && (*(pPos - 1) == '\\') )
            {
                bIgnorableSymbol = true;
            }
        }

        if ( strncmp(pPos, "/*", 2) == 0)
        {
            if (!bIgnorableSymbol && !bisComment)
            {
                // comment start
                bisComment = true;
                pCommentStart = pPos;
                iComment ++;
                pPos ++;
            }
        }
        else if ((strncmp(pPos, "*/", 2) == 0))
        {
            if (!bIgnorableSymbol)
            {
                pPos ++;
                bisComment = false;
                size_t nSize = pPos - pCommentStart + 1;
                memset(pCommentStart, 0, nSize);
                nDeletedBytes += nSize;
            }
        }
    }

    if (bisComment)
    {
        std::string sttAddDesc;
        int nLen = strlen(pCommentStart);
        nLen = (nLen > 50) ? 50 : nLen;
        format(sttAddDesc, "\n See %.*s.", nLen, pCommentStart);
        throw SECSError::SML_comment_error('C',iComment,sttAddDesc);
    }

    //  Erase inline comments following type "* comment"
    bIgnorableSymbol = false;
    bisComment = false;
    for (pPos = pSMLMessage; pPos < pSML_End; pPos++)
    {
        if ((*pPos == '\"') && !bisComment)
        {
            bIgnorableSymbol = !bIgnorableSymbol;
            if (!bIgnorableSymbol && (*(pPos - 1) == '\\') )
            {
                bIgnorableSymbol = true;
            }
        }

        if ( *pPos == '*')
        {
            if (!bIgnorableSymbol && !bisComment)
            {
                // comment start
                bisComment = true;
            }
        }
        else if ( *pPos == '\n' && !bIgnorableSymbol)
        {
            bisComment = false;
        }

        if (bisComment)
        {
            *pPos = '\0';
            nDeletedBytes ++;
        }
    }
    return nDeletedBytes;
}


//  private static 
int CSMLMsg::LineCombine(char* pSMLMessage, int nSMLMessageLength)
{
    char* pBegin = pSMLMessage;
    char* pEnd = pSMLMessage + nSMLMessageLength;
    int nDeletedBytes = 0;

    char* pFirstQuote = (char*)memchr(pBegin, '\"', nSMLMessageLength);

    if (pFirstQuote)
    {
        //amargary 11 Apr, 2006, unused variable
        //int nSizeToEnd = nSMLMessageLength - (pFirstQuote - pBegin);

        bool bIgnorableSymbol = false;
        char* pSecondQuote = NULL;
        for (char* pCur = pFirstQuote; pCur < pEnd; pCur++)
        {
            if (*pCur == '\"')
            {
                bIgnorableSymbol = !bIgnorableSymbol;
                if (!bIgnorableSymbol && 
                    (*(pCur - 1) == '\\'))
                {
                    bIgnorableSymbol = true;
                }

                if (!bIgnorableSymbol)
                {
                    if (!pSecondQuote)
                        pSecondQuote = pCur;
                }
                else
                {
                    if (pSecondQuote)
                    {
                        for (char* pPos = pSecondQuote; pPos <= pCur; pPos++)
                        {
                            if (*pPos != '\0')
                            {
                                *pPos = '\0';
                                nDeletedBytes ++;
                            }
                        }
                        pSecondQuote = NULL;
                    }
                }
            }

            if ( (*pCur == '<' || *pCur == '>') && !bIgnorableSymbol)
            {
                    pSecondQuote = NULL;
            }
        }
    }

    return nDeletedBytes;
}

//  private static ////////////////////////////////////////////////////////////
char* CSMLMsg::GetBegin(const char* pLineBegin, int& iBeginSymbol,
                        int nFromBeginToEnd)
{
    char* pBegin = (char*)pLineBegin; 
    char* pBegin_0 = (char*)memchr(pBegin, '<', nFromBeginToEnd);
    char* pBegin_1 = (char*)memchr(pBegin, '>', nFromBeginToEnd);

    if ( !pBegin_0 && !pBegin_1)
        return NULL;

    else if ( pBegin_0 && !pBegin_1)
    {
        pBegin = pBegin_0;
        iBeginSymbol = 0;           //'<'
    }

    else if ( !pBegin_0 && pBegin_1)
    {
        pBegin = pBegin_1;
        iBeginSymbol = 1;           //'>'
    }
    else
    {
        if ( pBegin_0 < pBegin_1 )  // <
        {
            pBegin = pBegin_0;
            iBeginSymbol = 0;
        }
        else                        // >
        {
            pBegin = pBegin_1;
            iBeginSymbol = 1;
        }
    }
    return pBegin;
}

char* CSMLMsg::GetEnd(const char* pLineBegin,
                      int iBeginSymbol,
                      int nFromBeginToEnd)
{
    char* pBegin = (char*)pLineBegin;
    char* pEnd; 

    if (iBeginSymbol == 1 )     // >
        return (pBegin + 1);

    char* pEnd_0 = (char*)memchr(pBegin + 1, '<', nFromBeginToEnd - 1);
    char* pEnd_1 = (char*)memchr(pBegin + 1, '>', nFromBeginToEnd - 1);
 
    // Make more exact the End in case that the symbols '<' or '>' 
    // are part of the text in A-type Item
    if ( *(pBegin + 1) == 'A' )
    {
        // Search Second (End) Quote
        int nLengthToEnd = nFromBeginToEnd  - 1;
        char* pFirstQuote = (char*)memchr(pBegin + 1, '\"', nLengthToEnd);
        // A-type data item may be empty
        if (pFirstQuote)
        {
            nLengthToEnd -= pFirstQuote - (pBegin + 1);
            char* pSecondQuote = 
                (char*)memchr(pFirstQuote + 1, '\"', nLengthToEnd);
            nLengthToEnd -= pSecondQuote - (pFirstQuote + 1);
            if ( ( pEnd_0 > pFirstQuote ) && (pEnd_0 < pSecondQuote ) )
            {
                pEnd_0 = (char*)memchr(pSecondQuote + 1, '<', nLengthToEnd);
            }
            if ( ( pEnd_1 > pFirstQuote ) && (pEnd_1 < pSecondQuote ) )
            {
                pEnd_1 = (char*)memchr(pSecondQuote + 1, '>', nLengthToEnd);
            }
        }
    }

    int iEndSymbol = 0;
    if ( !pEnd_0 && !pEnd_1)
    {
        pEnd = pBegin + 1;
    }
    else if ( !pEnd_0 && pEnd_1)
    {
        pEnd = pEnd_1;
        iEndSymbol = 1;
    }
    else if ( pEnd_0 && !pEnd_1)
    {
        pEnd = pEnd_0;
        iEndSymbol = 0;
    }
    else
    {
        if ( pEnd_0 < pEnd_1 )  // <
        {
            pEnd = pEnd_0;
            iEndSymbol = 0;
        }
        else                        // >
        {
            pEnd = pEnd_1;
            iEndSymbol = 1;
        }
    }

    if (iBeginSymbol == 0 )         // <
    {
        if ( iEndSymbol == 1 )      // < type ... 
        {
            pEnd ++;
        }
    }
    
    return pEnd;
}

void CSMLMsg::FillZero(char* pBegin, char* pEnd, int& nDeletedBytes)
{
    for (char* pCur = pEnd; pCur > pBegin; pCur--)
    {
        if (isspace(*pCur))
        {
            *pCur = '\0';
            nDeletedBytes++;
        }
        else if ( *pCur == '\0')
            continue;
        else
            break;
    }
}

int   CSMLMsg::GetSMLLinesCount(int& nDeletedBytes,
                                char* pszSMLMessageBody,
                                int nSMLMessageLength)
throw (SECSError::SML_error)
{
    int nFromBeginToEnd = nSMLMessageLength;
    // Check validity message from begin before W.
    // The pW is a pointer to W symbol or another symbol immediately after 
    // function value field.
    char* pW = ValiditySnFmW(pszSMLMessageBody,nSMLMessageLength);
                //throw SECSError::SML_wrong_message_error
                //throw SECSError::SML_stream_error();
                //throw SECSError::SML_function_error();
    
    // For SnFm W   SML line
    char* pBegin = (char*)memchr(pszSMLMessageBody, 'S', nSMLMessageLength);

    // Any white-space characters are Filled with zeros
    FillZero(pszSMLMessageBody, pBegin - 1, nDeletedBytes);
    nFromBeginToEnd -= (pBegin - pszSMLMessageBody);

    char* pEndSymbol = pW - 1;
    if (*pW == 'W')
        pEndSymbol = pW - 2;
    FillZero(pBegin, pEndSymbol, nDeletedBytes);

    // Check validity from W before end(.) or first <.
    nFromBeginToEnd -= (pW - pBegin);
    pBegin = pW;
    char* pEnd = (char*)memchr(pBegin, '<', nFromBeginToEnd);
    if ( !pEnd )
    {
        pEnd = (char*)memchr(pBegin, '.', nFromBeginToEnd);
    }
    if ( !pEnd )
        throw SECSError::SML_message_end_error('S',pBegin - pszSMLMessageBody);

    // Check validity from W before first bracket '<'
    char* pSymbol = pW + 1;
    for ( ; pSymbol < pEnd; pSymbol++)
    {
        if (!isspace(*pSymbol) && (*pSymbol != '\0'))
        {
            std::string sttAddDesc;
            int nLen = pEnd - pW;
            nLen = (nLen > 50) ? 50 : nLen;
            format(sttAddDesc, "\n See %.*s.", nLen, pW);
            throw SECSError::SML_wrong_message_error('S',
                    pSymbol - pszSMLMessageBody, sttAddDesc);
        }
    }
    FillZero(pBegin, pEnd - 1, nDeletedBytes);
    //  -----------------------------------------

    nFromBeginToEnd -= (pEnd - pBegin);
    int nLinesAmount = 1;
    pBegin = pEnd;

    int iBeginSymbol = 0;   //  0 or 1 are corresponding to "<" or ">";
    int iDataItem = 0;
    while ( pBegin < pszSMLMessageBody + nSMLMessageLength - 1 )
    {
        pBegin = GetBegin(pBegin,iBeginSymbol, nFromBeginToEnd);
        if ( !pBegin )
        {
            pEnd = (char*)memchr(pEnd, '.', nFromBeginToEnd);
            if (!pEnd)
                throw SECSError::SML_message_end_error('S',
                    pBegin - pszSMLMessageBody);
            break;
        }
        if (iBeginSymbol == 0)
            iDataItem ++;
        if ( *(pEnd - 1) == '>')
        {
            for (char* pSymbol = pEnd; pSymbol < pBegin; pSymbol++)
            {
                if (!isspace(*pSymbol) && (*pSymbol != '\0'))
                {
                    std::string sttAddDesc;
                    int nLen = pBegin - pEnd + 1;
                    nLen = (nLen > 50) ? 50 : nLen;
                    format(sttAddDesc, "\n Inadmissible character in line %.*s.",
                                       nLen, pEnd);
                    throw SECSError::
                        SML_wrong_message_error('D',iDataItem,sttAddDesc);
                }
            }
        }
        FillZero(pEnd, pBegin - 1, nDeletedBytes);
        nFromBeginToEnd -= (pBegin - pEnd );    

        pEnd = GetEnd(pBegin,iBeginSymbol,nFromBeginToEnd);

        pEndSymbol = pEnd - 1;
        if ( *(pEndSymbol) == '>')
        {
            pEndSymbol --;
        }

        FillZero(pBegin, pEndSymbol, nDeletedBytes);

        nFromBeginToEnd -= (pEnd - pBegin );    
        
        nLinesAmount ++;
        pBegin = pEnd;
    }
    return nLinesAmount;
}

//  private static ////////////////////////////////////////////////////////////
bool CSMLMsg::CreateSMLLines(VECTOR_SML_Lines* pVectorSMLDataItems,
                             char* pSMLMessage)
{
    // First  SnFm W  line  
    int nSMLMessageLength = strlen(pSMLMessage);
    int nFromBeginToEnd = nSMLMessageLength;
    char* pBegin = strchr(pSMLMessage,'S');
    nFromBeginToEnd -= (pBegin - pSMLMessage);

    char* pEnd   = strchr(pBegin, '<');
    if ( !pEnd )
    {
        pEnd = (char*)pSMLMessage + nSMLMessageLength;
    }

    int nLength = pEnd - pBegin;

    char* pW = NULL;
    if ( nLength > 0 )
    {
        pW = new char[nLength + 1];
        strncpy(pW,pBegin,nLength);
        pW[nLength] = 0x00;
    }
    pVectorSMLDataItems->push_back(pW);
    //  -------------------------------------------------

    pBegin = pEnd;
    nFromBeginToEnd -= nLength;
    int iBeginSymbol = 0;   //  0 or 1 are corresponding to "<" or ">";
    while ( pBegin < pSMLMessage + nSMLMessageLength - 1 )
    {
        pBegin = GetBegin(pBegin,iBeginSymbol, nFromBeginToEnd);
        if ( !pBegin )
            break;
        nLength = pBegin - pEnd;
        nFromBeginToEnd -= nLength;

        pEnd = GetEnd(pBegin,iBeginSymbol,nFromBeginToEnd);

        nLength = pEnd - pBegin;
        pW = NULL;
        if ( nLength > 0 )
        {
            pW = new char[nLength + 1];
            strncpy(pW,pBegin,nLength);
            pW[nLength] = 0x00;
        }
        pVectorSMLDataItems->push_back(pW);

        nFromBeginToEnd -= nLength;
        pBegin = pEnd;
    }
    return true;
}

//  static private ////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void CSMLMsg::GetSnFmW(char* pszSMLFirstLine, unsigned int* uStream,
                       unsigned int* uFunction, unsigned int* uWBit)
{
    char* pS = strchr(pszSMLFirstLine, 'S');

    int nBytes = 0;
    sscanf(pS, "S%uF%u%n", uStream, uFunction, &nBytes);

    char* pW = strchr(pS, 'W');
    if ( pW )
        *uWBit = 1;
    else
        *uWBit = 0;
}

//  public: static ////////////////////////////////////////////////////////////
SECS_BYTE CSMLMsg::GetStream(const char* pszSMLMessageBodySource)
{
    ValiditySMLMsg(pszSMLMessageBodySource);

    VECTOR_SML_Lines vectorSMLDataItems;

    SimplifySML(pszSMLMessageBodySource, vectorSMLDataItems);
    
    char* pszSMLFirstLine = vectorSMLDataItems[0];

    //amargary
    //SECS_BYTE Stream;
    SECS_U4 uiStream;
    char* pSFW = strchr(pszSMLFirstLine, 'S');
    sscanf(pSFW + 1, "%u", &uiStream);
    
    Clear_vectorSMLDataItems(vectorSMLDataItems);    
    
    return (SECS_BYTE)uiStream;
}

//  public: static ////////////////////////////////////////////////////////////
SECS_BYTE CSMLMsg::GetFunction(const char* pszSMLMessageBodySource)
{
    ValiditySMLMsg(pszSMLMessageBodySource);

    VECTOR_SML_Lines vectorSMLDataItems;

    SimplifySML(pszSMLMessageBodySource, vectorSMLDataItems);
    
    char* pszSMLFirstLine = vectorSMLDataItems[0];

    //amargary
    //SECS_BYTE Function;
    
    SECS_U4 uiFunction;
    char* pSFW = strchr(pszSMLFirstLine, 'F');
    
    sscanf(pSFW + 1, "%u", &uiFunction);
    Clear_vectorSMLDataItems(vectorSMLDataItems);

    return (SECS_BYTE)uiFunction;
}

//  public: static ////////////////////////////////////////////////////////////
SECS_BIT  CSMLMsg::GetWBit(const char* pszSMLMessageBodySource)
{
    ValiditySMLMsg(pszSMLMessageBodySource);

    VECTOR_SML_Lines vectorSMLDataItems;

    SimplifySML(pszSMLMessageBodySource, vectorSMLDataItems);
    
    char* pszSMLFirstLine = vectorSMLDataItems[0];
    
    SECS_BIT WBit = 0;
    char* pSFW = strchr(pszSMLFirstLine, 'W');
    if (pSFW)
        WBit = 1;
    
    Clear_vectorSMLDataItems(vectorSMLDataItems);

    return WBit;
}

//  private:  static    ///////////////////////////////////////////////////////
char* CSMLMsg::GetSMLType(char* pDataItem)
{
    // Get Data Type in "type" and Point at Data Value in pszDataValue_1
    int nTypeFieldLen = 0;
    
    char* pW = strchr(pDataItem, '<');
    
//  <   type  ==> <type
    char* pBlank = NULL;
    if ( pW )
    {
        // shift left and remove blanks after symbol "<"
        while ( pW + 1 == (pBlank = strchr(pDataItem,' ') ) )
        {
            strcpy(pBlank, pBlank + 1);
        }
    }
//  //////////////////////

    char* pBracket = strchr(pDataItem, '[');
    int nPos;
    if ( pBracket && pBlank )
    {
        nPos = pBracket - pBlank;
        pW = ( nPos > 0 )? pBlank : pBracket;
    }
    else if ( pBracket && !pBlank)
    {
        pW = pBracket;
    }
    else 
    {
        pW = pBlank;
    }

    if (pW == NULL) // There is not Data Value
    {
        pW = strchr(pDataItem, '>');    //<L>
        if ( pW )
        {
            nTypeFieldLen = pW - pDataItem - 1; // "<" the first
        }
        else        //<L
        {
            nTypeFieldLen = strlen(pDataItem);  // "<" the first
        }
    }
    else    // There exists the Data Value
    {
        nTypeFieldLen = pW - pDataItem - 1; // "<" the first
    }

    if ( nTypeFieldLen < 0 )
        return NULL;

    char* pType = new char[nTypeFieldLen + 1];
    memset(pType, 0, nTypeFieldLen+1);
    sprintf(pType, "%.*s", nTypeFieldLen, pDataItem + 1);

    return pType;
}

//  private static ////////////////////////////////////////////////////////////
eSEMISecsType CSMLMsg::GetSEMISecsType(const char* pType)
{
    eSEMISecsType semiType = SEMI_UNKNOWN;

    if ( !pType )
        return semiType;

    switch ( pType[0] )
    {
    case 'L':       // List
        if (pType[1] == '\0')
            semiType = SEMI_L;
        break;
    case 'B':       // B (Unspecified Binary) or Boolean (True/False)
        switch (pType[1])
        {
        case '\0':    // Unspecified Binary
            semiType = SEMI_B;
            break;
        case 'o':
            if (strcmp(pType,"Boolean") == 0)
                semiType = SEMI_BOOL;   // Boolean
            break;
        case 'O':   // BOOL
            if (strcmp(pType,"BOOLEAN") == 0)
                semiType = SEMI_BOOL;   // Boolean
            break;
        }
        break;
    case 'A':       // ASCII
        if (pType[1] == '\0')
            semiType = SEMI_A;
        break;
//  case 'J':       // JIS-8 (Katakana)
    case 'U':       //Unsigned Integer
        if (pType[2] == '\0')
            switch ( pType[1] )
            {
                case '1':   // U1   Unsigned Integer, 1-Byte
                    semiType = SEMI_U1;
                    break;
                case '2':   // U2   Unsigned Integer, 2-Byte
                    semiType = SEMI_U2;
                    break;
                case '4':   // U4   Unsigned Integer, 4-Byte
                    semiType = SEMI_U4;
                    break;
                case '8':   // U8   Unsigned Integer, 8-Byte
                    semiType = SEMI_U8;
                    break;
            }
        break;
    case 'I':       //Signed Integer
        if (pType[2] == '\0')
            switch ( pType[1] )
            {
                case '1':   // I1   Signed Integer, 1-Byte
                    semiType = SEMI_I1;
                    break;
                case '2':   // I2   Signed Integer, 2-Byte
                    semiType = SEMI_I2;
                    break;
                case '4':   // I4   Signed Integer, 4-Byte
                    semiType = SEMI_I4;
                    break;
                case '8':   // I8   Signed Integer, 8-Byte
                    semiType = SEMI_I8;
                    break;
            }
        break;
    case 'F':       //FLOAT
        if (pType[2] == '\0')
            switch ( pType[1] )
            {
                case '4':   // F4   Floating Point, 4-Byte
                    semiType = SEMI_F4;
                    break;
                case '8':   // F8   Floating Point, 8-Byte
                    semiType = SEMI_F8;
                    break;
            }
        break;
    default:
        break;
    }//switch

    return semiType;
}

//  private static ////////////////////////////////////////////////////////////
void* CSMLMsg::GetItemData(int iIndex, eSEMISecsType semiType,
                           char* pszDataValue, int nDataItemAmount,
                           const VECTOR_SML_Lines* pVectorSMLDataItems,
                           int* nListCount, SECS_COUNT* maxct)
throw(SECSError::SML_error)
                                //throw(SECSError::SML_item_count_error,
                                //    SECSError::SML_item_value_error)
{
    int nMinCount = -1;
    int nMaxCount = -1;
    while(isspace(pszDataValue[0]) && 
         (isspace(pszDataValue[1]) || pszDataValue[1] == '['))
        pszDataValue++;
    if (isspace(pszDataValue[0]))
        pszDataValue[0] = ' ';
    
    bool bCountInBracket = false;   //[22.05.2006
    bool bListClosedBracket = false;
    char* pszDataValue_2 = pszDataValue;
    char* pCur = NULL;
    switch( pszDataValue[0])
    {
    case '[':           // <<type [c1[..c2]] value>>
        bCountInBracket = true;     //[22.05.2006
        pCur = strchr(pszDataValue + 1, ']');
        if (!pCur)
            throw SECSError::SML_item_count_error('R',iIndex);
            // Exception descriptions are changed in (FillDataItem) 
        if (semiType==SEMI_L)
        {
            char* pField = pszDataValue + 1;
            size_t nLength = strlen(pField) - 1;
            if (pField[nLength] == '>') // in case that <L [0]>
            {
                bListClosedBracket = true;
                nLength --;
            }
            if (!IsIntField(pField, nLength))
            {
                throw SECSError::SML_list_count_error('R',iIndex);
                    // Exception descriptions may be changed in (FillDataItem)
            }
        }
        pszDataValue_2 = GetMinMaxCount(pszDataValue, &nMinCount,&nMaxCount);
        if (bListClosedBracket && nMinCount > 0)
            throw SECSError::SML_list_count_error('R',iIndex);
                    // Exception descriptions are changed in (FillDataItem) 
        if ( (nMinCount != nMaxCount) && (semiType != SEMI_A))
        {
            throw SECSError::SML_item_count_error('R',iIndex);
                    // Exception descriptions are changed in (FillDataItem) 
        }
        if ( (nMinCount < 0 ) || (nMaxCount < 0) )
        {
            throw SECSError::SML_item_count_error('R',iIndex);
                    // Exception descriptions are changed in (FillDataItem) 
        }
        if (nMinCount >  nMaxCount)
        {
            throw SECSError::SML_item_count_error('R',iIndex);
                    // Exception descriptions are changed in (FillDataItem) 
        }
        *maxct = nMinCount;
        nListCount[iIndex] = *maxct;
        break;

    case ' ':           // <<type value>>
        if (semiType==SEMI_L)
        {
            char* pField = pszDataValue + 1;
            size_t nLength = strlen(pField);
            if (pField[nLength - 1] == '>') // in case that <L n>
            {
                bListClosedBracket = true;
                nLength --;
            }
            if (!IsIntField(pField, nLength))
            {
                throw SECSError::SML_list_count_error('R',iIndex);
                    // Exception descriptions may be changed in (FillDataItem) 
            }
        }
        pszDataValue_2 = GetMinCount(pszDataValue, &nMinCount);
        if ( nMinCount < 0 )
        {
            throw SECSError::SML_item_count_error('R',iIndex);
                    // Exception descriptions are changed in (FillDataItem)
        }
        *maxct = nMinCount;
        nListCount[iIndex] = *maxct;
        break;

    case '>':           // <type>
        *maxct = 0;
        nListCount[iIndex] = *maxct;
        break;

    case '\0':          // <L
        *maxct = -2;
        if ( nListCount[iIndex] < 0)
        {
            FillListCountValue( iIndex, nListCount, nDataItemAmount, 
                                pVectorSMLDataItems);
        }
        *maxct = nListCount[iIndex];
        break;
    }
    
    SECS_SIZE  nElSize = CDataItem::GetSECSTypeSize(semiType);

    void* pBuffer = NULL;   
    // There exists the Data Value and pszDataValue_2  point at Value
    char* pStrASCII = NULL;
    unsigned char* pScalarDataValue = NULL;
    //if( nMinCount > 0 && semiType != SEMI_L)
    if (nMinCount > 0 && semiType != SEMI_L && semiType != SEMI_A)
    {
        pScalarDataValue = (unsigned char*)calloc(nMinCount + 1, nElSize);
    }

    try
    {    
    char* pW = NULL;
    if ( pszDataValue[0] && (pszDataValue_2[0] == ' ') )
    {
        switch ( semiType )
        {
        case SEMI_L:    // List  (in case that: <L n )
            {
                char* pField = pszDataValue + 1;
                size_t nLength = strlen(pField);
                if (pField[nLength - 1] == '>')
                    nLength --; // <l 0>
                if (IsIntField(pField,nLength))
                    sscanf(pField, "%d", maxct);
                else
                {
                    throw SECSError::SML_list_count_error('R',iIndex);
                    // Exception descriptions may be changed in (FillDataItem) 
                }
                
                if (bListClosedBracket && *maxct > 0)
                {
                    throw SECSError::SML_list_count_error('R',iIndex);
                            // Exception descriptions are changed in (FillDataItem) 
                }
                nListCount[iIndex] = *maxct;
            }
            // The pBuffer is ignored here. 
            break;

        case SEMI_B:    // B  (Unspecified Binary)
            pBuffer = ReadDataValues(pszDataValue_2, "%hX%n",
                                     *maxct, nElSize, pScalarDataValue);
            break;

        case SEMI_BOOL: // Boolean  (True/False)
            if ( (pszDataValue_2[1]=='T') )
                *pScalarDataValue = true;   //TRUE;
            else if ( (pszDataValue_2[1]=='F') )
                *pScalarDataValue = false;  //FALSE;
            else
            {
                SECS_U2 uiValue;
                sscanf(pszDataValue_2,"%hX", &uiValue);
                *pScalarDataValue = (uiValue)? true : false;
            }
            pBuffer = pScalarDataValue;
            break;

        case SEMI_A:    // ASCII
            // [22.05.2006
            //free(pScalarDataValue);  pScalarDataValue = NULL;
            pW = strchr(pszDataValue_2, '\"');
            if (!pW)
            {
                throw SECSError::SML_item_value_error('R',iIndex);
            }
            pszDataValue_2 = pW + 1;
            //pW = strchr(pszDataValue_2, '\"');
            pW = strrchr(pszDataValue_2, '\"');
            *pW = 0x00;
            *maxct = strlen(pszDataValue_2);

            // [22.05.2006
            if (*maxct == 0 && !bCountInBracket)
            {
                nMinCount = 0;
                break;
            } //[22.05.2006

            if (nMaxCount == -1) 
                nMaxCount = *maxct;
            if (nMinCount > *maxct || *maxct > nMaxCount)
            {
                throw SECSError::SML_item_count_error('R',iIndex);
            }

            pStrASCII = new char[*maxct + 1];
            sprintf(pStrASCII, "%s", pszDataValue_2);

            pBuffer = malloc(strlen(pStrASCII) + 1 );
            memcpy(pBuffer, pStrASCII, strlen(pStrASCII) + 1 );
            delete[] pStrASCII;
            break;

        case SEMI_J:  // JIS-8 (Katakana)
            break;
            
        case SEMI_U1:       // U1   Unsigned Integer, 1-Byte
            pBuffer = ReadDataValues(pszDataValue_2, "%hu%n",
                                     *maxct, nElSize, pScalarDataValue);
            break;

        case SEMI_U2:       // U2   Unsigned Integer, 2-Byte
            pBuffer = ReadDataValues(pszDataValue_2, "%hu%n", 
                                     *maxct, nElSize, pScalarDataValue);
            break;
        case SEMI_U4:       // U4   Unsigned Integer, 4-Byte
            pBuffer = ReadDataValues(pszDataValue_2, "%u%n", 
                                     *maxct, nElSize, pScalarDataValue);
            break;

        case SEMI_U8:       // U8   Unsigned Integer, 8-Byte
            #ifdef  WIN32
                pBuffer = ReadDataValues(pszDataValue_2, "%I64u%n",
                                         *maxct,nElSize, pScalarDataValue);
            #else
                pBuffer = ReadDataValues(pszDataValue_2, "%lU%n", 
                                         *maxct,nElSize, pScalarDataValue);
            #endif
            break;

        case SEMI_I1:       // I1   Signed Integer, 1-Byte
            pBuffer = ReadDataValues(pszDataValue_2, "%hd%n", 
                                     *maxct,nElSize, pScalarDataValue);
            break;

        case SEMI_I2:       // I2   Signed Integer, 2-Byte
            pBuffer = ReadDataValues(pszDataValue_2, "%hd%n",
                                     *maxct,nElSize, pScalarDataValue);
            break;

        case SEMI_I4:       // I4   Signed Integer, 4-Byte
            pBuffer = ReadDataValues(pszDataValue_2, "%d%n",
                                     *maxct,nElSize, pScalarDataValue);
            break;

        case SEMI_I8:       // I8   Signed Integer, 8-Byte
            #ifdef  WIN32
                pBuffer = ReadDataValues(pszDataValue_2, "%I64d%n",
                                         *maxct,nElSize, pScalarDataValue);
            #else
                pBuffer = ReadDataValues(pszDataValue_2, "%ld%n", 
                                         *maxct,nElSize, pScalarDataValue);
            #endif
            break;

        case SEMI_F4:       // F4   Floating Point, 4-Byte
            {
                float fTemp;
                int nBytes = 0;
                for (SECS_COUNT iV=0; iV < *maxct; iV++)
                {
                    sscanf(pszDataValue_2, "%f%n", &fTemp, &nBytes);
                    memcpy(pScalarDataValue+iV*4, &fTemp, 4);
                    pszDataValue_2 += nBytes;
                }
            }
            pBuffer = pScalarDataValue;
            break;

        case SEMI_F8:       // F8   Floating Point, 8-Byte
            {
                double dTemp;
                int nBytes = 0;
                for (SECS_COUNT iV=0; iV < *maxct; iV++)
                {
                    sscanf(pszDataValue_2,"%lf%n", &dTemp, &nBytes);
                    memcpy(pScalarDataValue+iV*8, &dTemp, 8);
                    pszDataValue_2 += nBytes;
                }
            }
            pBuffer = pScalarDataValue;
            break;

        case SEMI_UNKNOWN:
            break;
        }//switch
    } //if (pszDataValue_2[0] == ' ' )
    }   // try
    catch(SECSError::SML_error)
    {
        if (pScalarDataValue)
        {
            free(pScalarDataValue);
            pScalarDataValue = NULL;
        }
        throw SECSError::SML_item_value_error('R',iIndex);
    }

    if ( semiType != SEMI_L && !pBuffer && nMinCount > 0)
    {
        throw SECSError::SML_item_value_error('R',iIndex);
                // Exception descriptions may be changed in (FillDataItem) 
    }

    return pBuffer;
}

//  private static ////////////////////////////////////////////////////////////
char* CSMLMsg::GetMinCount(char* pszDataValue_1, int* nMinCount)
{
    if ( ! pszDataValue_1 )
    {
        *nMinCount = 0;    // Is not defined
        return pszDataValue_1;
    }
    
    *nMinCount = -1;
    char* pszDataValue = pszDataValue_1;
    
    {   // in case that: <type value>
        *nMinCount = 1;
        char* pDataValue = pszDataValue;
        int nLength = strlen(pszDataValue_1);

        char* pW = new char[nLength + 1];
        memset(pW, 0, nLength + 1);
        int i = 0;
        int nBytes = 0;
        for (i = 0; ; i++)
        {
            int iR = sscanf(pDataValue,"%s%n", pW, &nBytes);
            if ( iR == EOF )
                break;
            pDataValue += nBytes;
        }
        if ( pW[0] == '>')
            i --;
        delete[] pW;
        *nMinCount = i;
    }
    return pszDataValue;
}

//  private static ////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
char* CSMLMsg::GetMinMaxCount(char* pszDataValue_1, int* nMinCount,
                              int* nMaxCount)
{
    if ( ! pszDataValue_1 )
    {
        *nMinCount = *nMaxCount = 0;    // Is not defined
        return pszDataValue_1;
    }
    
    *nMinCount = *nMaxCount = -1;
    char* pW = NULL;
    char* pszDataValue = pszDataValue_1;
    
    pW = strchr(pszDataValue_1, '[');   // ) )  // <type [c1[..c2]] value>
    {
        // in case that: <type [c1[..c2]] value>
        int nBytes;
        sscanf(pW + 1, "%d%n", nMinCount, &nBytes);
        *nMaxCount = *nMinCount;
        pszDataValue = pW + 1 + nBytes;
        if ( (pW = strstr(pszDataValue, "..") ) )
        {
            sscanf(pW+2,"%d%n", nMaxCount, &nBytes);
            pszDataValue = pW + 2 + nBytes;     // + 1;
        }
        pszDataValue += 1;
    }

    return pszDataValue;
}

//  private: static ////////////////////////////////////////////////////////////
int CSMLMsg::FillListCountValue(int iIndex, int* nListCount, 
                                int nDataItemAmount,
                                const VECTOR_SML_Lines* pVectorSMLDataItems)
{
    int nTokenCount = 0;
    int jCurItem = 0;
    for (jCurItem = iIndex + 1; jCurItem < nDataItemAmount; jCurItem++)
    {
        char* pDataItem = (*pVectorSMLDataItems)[jCurItem];

        char *token = NULL;
        token = strchr( pDataItem, '<' );
        if ( token != NULL )    // <
        {
            token = strchr( pDataItem, '>' );
            if ( token != NULL )    // <Type ...>
            {
                nTokenCount ++;
                continue;
            }
            else                    // !>  <L  |
            {
                jCurItem = FillListCountValue( jCurItem, nListCount,
                                nDataItemAmount, pVectorSMLDataItems);
                nTokenCount ++;
            }
        }
        else    //  >
        {
            nListCount[iIndex] = nTokenCount;
            return jCurItem;
        }
    }
    return jCurItem;
}

//  private static /////////////////////////////////////////////////////////////
void* CSMLMsg::ReadDataValues(char* pszDataValue_v, const char* format,
                              SECS_COUNT nCount, SECS_SIZE  nElSize, 
                              SECS_BYTE* pScalarDataValue)
throw(SECSError::SML_error)  //      throw(SECSError::SML_item_value_error)
{
    int nBytes = 0;
    for (SECS_COUNT iV=0; iV < nCount; iV++)
    {
        if (*pszDataValue_v == '>')
            // The number of elements is less than count 
            throw SECSError::SML_item_value_error();

        sscanf(pszDataValue_v, format, pScalarDataValue + iV*nElSize, &nBytes);
        if (nBytes == 0)
            break;
        pszDataValue_v += nBytes;
    }
    
    // The number of elements is greater than count parameter value 
    if (*pszDataValue_v != '>')
        throw SECSError::SML_item_value_error();

    return pScalarDataValue;
}

//  private static ////////////////////////////////////////////////////////////
const char* CSMLMsg::BracketsAccordance(const char* pSMLMessage)
throw(SECSError::SML_error)
                        //throw(SECSError::SML_right_brackets_error,
                        //        SECSError::SML_brackets_number_error)
{
    size_t nSMLLength = strlen(pSMLMessage);
    int iLevel = 0;

    const char* pClosing = NULL;
    int nLine = 0;
    bool bIgnorableSymbol = false;
    for (const char* pCur = pSMLMessage; pCur < pSMLMessage + nSMLLength; 
         pCur++)
    {
        if (*pCur == '\"')
        {
            bIgnorableSymbol = !bIgnorableSymbol;
            if (!bIgnorableSymbol && 
                (*(pCur - 1) == '\\'))
            {
                bIgnorableSymbol = true;
            }
        }

        if ( *pCur == '<' )
        {
            if (!bIgnorableSymbol)
            {
                iLevel ++;
                nLine ++;
            }
        }
        else if ( *pCur == '>' )
        {
            if (!bIgnorableSymbol)
            {
                iLevel --;
                pClosing = pCur;
                nLine ++;
            }
            if (iLevel < 0)
            {
                // The right angle bracket is placed before left bracket
                throw SECSError::SML_right_brackets_error('R',nLine/2);
            }
        }
    }

    if ( iLevel != 0 )
        // The numbers of right and left angle brackets are not equal.
        throw SECSError::SML_brackets_number_error(0);

    return pClosing;
}

//  private static ////////////////////////////////////////////////////////////
void CSMLMsg::SimplifySML(const char* pszSMLMessageBodySource,
                          VECTOR_SML_Lines& vectorSMLDataItems)
throw(SECSError::SML_error)
{
    if ( !pszSMLMessageBodySource )
    {
        // SML Message is Empty
        throw SECSError::SML_empty_error();
    }

    int nSMLMessageLength = strlen(pszSMLMessageBodySource);

    char* pszSMLMessageBody = new char[nSMLMessageLength + 1];
    memset(pszSMLMessageBody, 0, nSMLMessageLength + 1);
    strcpy(pszSMLMessageBody, pszSMLMessageBodySource);

    // Erasing comments from SML message
    int nEraseComments  = EraseComments(pszSMLMessageBody);
                //throw SECSError::SML_comment_error();
    if ( nEraseComments == nSMLMessageLength)
    {
        delete[] pszSMLMessageBody;
        // SML Message has only comments
        throw SECSError::SML_is_comment_error();
    }
    
    int nDeletedBytes = LineCombine( pszSMLMessageBody, nSMLMessageLength);
    int nLinesAmount = 0;
    try
    {
        nLinesAmount = 
            GetSMLLinesCount( nDeletedBytes, pszSMLMessageBody,nSMLMessageLength);
                // throw SECSError::SML_message_end_error();
                // throw SECSError::SML_wrong_message_error();
    }
    catch(SECSError::SML_error)
    {
        delete[] pszSMLMessageBody;
        throw;
    }
    
    int nSMLMessageLength_Real = 
                    nSMLMessageLength - nEraseComments - nDeletedBytes;
    char* pSMLMessage = new char[nSMLMessageLength_Real + 1];
    memset(pSMLMessage, 0, nSMLMessageLength_Real+1);
    for (int i1=0,j=0; i1<nSMLMessageLength; i1++)
    {
        if ( pszSMLMessageBody[i1] )
        {
            pSMLMessage[j++] = pszSMLMessageBody[i1];
        }
    }
    pSMLMessage[nSMLMessageLength_Real] = 0x00;
    delete[] pszSMLMessageBody;

    // Trim Message Right
    int nEraseSpaces = 0;
    for (size_t iR = nSMLMessageLength_Real - 1;
                iR >= 0;    iR --)
    {
        if ( isspace(pSMLMessage[iR]))
        {
            pSMLMessage[iR] = '\0';
            nEraseSpaces ++;
        }
        else 
            break;
    }
    nSMLMessageLength_Real -= nEraseSpaces;


    bool bIsEnd = false;
    try
    {
        const char* pClosing = BracketsAccordance(pSMLMessage);
            // throw SECSError::SML_right_brackets_error();
            // throw SECSError::SML_brackets_number_error();
        bIsEnd = ValidityEnd(pSMLMessage,pClosing);
    }
    catch(SECSError::SML_error)
    {
        delete[] pSMLMessage;
        throw;
    }
    if (!bIsEnd)
    {
        delete[] pSMLMessage;
        std::string strAddDesc;
        format(strAddDesc, "\n   Message end symbol is found before message text end.");
        throw SECSError::SML_message_end_error('M',0,strAddDesc);
    }

    // Get the lines (strings) of the SML message and the push their
    // into the vector, which every element is a pointer to the buffer 
    // with only one Data Item in SML notation.
    CreateSMLLines(&vectorSMLDataItems, pSMLMessage);
    delete[] pSMLMessage;
    if ( vectorSMLDataItems.size() == 0 )
        throw SECSError::SML_empty_error();
}

void CSMLMsg::FillDataItem(VECTOR_SML_Lines& vectorSMLDataItems,
                           CDataItem& DItem)
throw(SECSError::SML_error)
                            //throw(SECSError::SML_list_count_error,
                            //    SECSError::SML_unknown_type_error,
                            //    SECSError::SML_item_count_error,
                            //    SECSError::SML_item_value_error,
                            //    SECSError::SML_convert_from_SECS_error,
                            //    SECSError::SML_overflow_error)
{
    int nFirstLine  = 1;
    int nDataItemAmount = vectorSMLDataItems.size();

    // Prepare
    int* nListCount = new int[nDataItemAmount];
    int i=0;
    for (i=0; i < nDataItemAmount; i++)
        nListCount[i] = -2;

    DItem.SetBeginforSetValue();

    // the given number of elements in List
    std::vector<int> VECTOR_SML_List_Count;
    // the real number of elements in List
    std::vector<int> VECTOR_SML_List_Elements;
    VECTOR_SML_List_Elements.push_back(0);
    int iList = 0;
    char* pDataItem;
    int iDataItem = 0;
    for (i = nFirstLine; i < nDataItemAmount; i++)
    {
        // <type> [count] value>
        pDataItem = vectorSMLDataItems[i];
        if ( !pDataItem )
            break;
        char* pType = GetSMLType(pDataItem);
        if ( !pType )
        {        //  >  - End of a list
            int nCount = VECTOR_SML_List_Count[iList - 1];
            int nElements = VECTOR_SML_List_Elements[iList];
            if (nCount != nElements)
            {
                delete[] nListCount;
                std::string strAddDesc;
                format(strAddDesc, "\nList <L %d  has %d elements.",
                                    nCount, nElements);
                throw SECSError::SML_list_count_error('R',i, strAddDesc);
            }
            iList --;
            VECTOR_SML_List_Count.pop_back();
            VECTOR_SML_List_Elements.pop_back();
            VECTOR_SML_List_Elements[iList] ++;
            continue;
        }

        iDataItem ++;   // Data Item index
        eSEMISecsType semiType = GetSEMISecsType(pType);
        if (semiType == SEMI_UNKNOWN)
        {
            std::string strAddDesc;
            int nLen = strlen(pDataItem);
            nLen = (nLen > 50) ? 50 : nLen;
            format(strAddDesc, "\nSee item %.*s.", nLen, pDataItem);
            throw SECSError::SML_unknown_type_error('D',iDataItem, strAddDesc);
        }

        int nTypeFieldLen = strlen(pType);  // "<" the first
        delete[] pType;
        // The pszDataValue points to Count or Value of Data Item
        size_t nLen = strlen(pDataItem);
        char* pDataItemV = new char[nLen + 1];
        strcpy(pDataItemV, pDataItem);
        char* pszDataValue = pDataItemV + 1 + nTypeFieldLen;

        SECS_COUNT maxct = 1;
        int iIndex = i;
        void* ppBuffer = NULL;
        try
        {
        ppBuffer = GetItemData(iIndex, semiType, pszDataValue, nDataItemAmount,
                               &vectorSMLDataItems, nListCount, &maxct);
                        //  throw(SECSError::SML_item_count_error,
                        //        SECSError::SML_item_value_error)
        delete[] pDataItemV;
        }
        catch(SECSError::SML_error& E)
        {
            delete[] pDataItemV;
            std::string sttAddDesc;
            int nLen = strlen(pDataItem);
            nLen = (nLen > 50) ? 50 : nLen;
            format(sttAddDesc, "\n See Data Item %d : %.*s.", 
                                iDataItem, nLen, pDataItem);
            delete[] nListCount;
            if ( ppBuffer )
                free(ppBuffer);
            E.setErrorType('D',iDataItem, sttAddDesc);
            throw;
        }

        try
        {
            DItem.SetNextValue(semiType, ppBuffer, maxct);
                    // throw SECSError::SECS_size_error
        }
        catch(SECSError::SECS_error)
        {
            delete[] nListCount;
            if ( ppBuffer )
                free(ppBuffer);     
            throw SECSError::SML_convert_from_SECS_error('D',iDataItem);
        }
        
        if ( ppBuffer )
            free(ppBuffer);  
        
        if (semiType == SEMI_L)
        {
            if (maxct == 0)
            {
                VECTOR_SML_List_Elements[iList] ++;
            }
            else
            {
            iList ++;
            VECTOR_SML_List_Elements.push_back(0);
            VECTOR_SML_List_Count.push_back(nListCount[i]);
            }
        }
        else
            VECTOR_SML_List_Elements[iList] ++;
    }   // for by i
    
    delete[] nListCount;
    
    if (VECTOR_SML_List_Elements[0] > 1)
    {
        throw SECSError::SML_overflow_error(0);
    }
}

void CSMLMsg::ValiditySMLMsg(const char* pszSMLMessageBodySource)
throw(SECSError::SML_error)
                            //throw(SECSError::SML_stream_error,
                            //    SECSError::SML_function_error,
                            //    SECSError::SML_unknown_type_error,
                            //    SECSError::SML_list_count_error,
                            //    SECSError::SML_item_count_error,
                            //    SECSError::SML_item_value_error,
                            //    SECSError::SML_convert_from_SECS_error,
                            //    SECSError::SML_overflow_error)
{
    // Simplification of the SML message

    VECTOR_SML_Lines vectorSMLDataItems;
    
    SimplifySML(pszSMLMessageBodySource, vectorSMLDataItems);

    unsigned int uStream = 0x00; 
    unsigned int uFunction = 0x00;
    unsigned int uWBit = 0x00;
    char* pszSMLFirstLine = vectorSMLDataItems[0];

    GetSnFmW(pszSMLFirstLine, &uStream, &uFunction, &uWBit);

    CDataItem DItem;
    try
    {
        FillDataItem(vectorSMLDataItems, DItem);
            // throw(SECSError::SML_error)
    }
    catch(SECSError::SML_error)
    {
        Clear_vectorSMLDataItems(vectorSMLDataItems);
        throw;
    }
    Clear_vectorSMLDataItems(vectorSMLDataItems);
}

//  public: static/////////////////////////////////////////////////////////////
char* CSMLMsg::GetSMLValidityCode(eSMLError Error)
{
    switch(Error)
    {
    case SML_GOOD:
        return "SML Message is valid.";
    case SML_EMPTY:
        return "SML Message is Empty.";
    case SML_ALLCOMMENTS:
        return "SML Message has only comments.";
//    case SML_BRACKETS_MISMATCH:
//        return "SML Message Brackets mismatch.";
    case SML_BRACKETS_RIGHT_BEFORE_LEFT:
        return "The right angle bracket is placed before left bracket.";
    case SML_BRACKETS_NUMBER_MISMATCH:
        return "The numbers of right and left angle brackets are not equal.";
//    case SML_HEADER_SFW_LINE_ERROR:
//        return "SML Message does not have Header SnFm W line.";
    case SML_HEADER_STREAM_ERROR:
        return "SML Message Header Stream error.";
    case SML_HEADER_FUNCTION_ERROR:
        return "SML Message Header Function error.";
    case SML_UNKNOWN_TYPE_ERROR:
        return "SML Message Item has unknown type";
    case SML_SET_SECS_ITEM_ERROR:
        return "SML Message set SECS Item type";
//    case SML_ADDITEM_ERROR:
//        return "SML Message Item can not be joined";
    default:
        return "SML Message UNKNOWN ERROR";
    }
}

//  private: static/////////////////////////////////////////////////////////////
void CSMLMsg::Clear_vectorSMLDataItems(VECTOR_SML_Lines& vectorSMLDataItems)
{
    for ( size_t iList=0; iList < vectorSMLDataItems.size(); iList++)
    {
        delete[] vectorSMLDataItems[iList];
    }
    vectorSMLDataItems.clear();
}

//  private: static ///////////////////////////////////////////////////////////
bool CSMLMsg::ValidityEnd(const char* pSMLMessage, const char* pClosing)
{
    size_t nSMLLength = strlen(pSMLMessage);

    const char* pEnd = NULL;
    if (pClosing)
        pEnd = strchr(pClosing, '.');
    else 
        pEnd = strrchr(pSMLMessage, '.');

    if (!pEnd)
        return false;

    if ( pEnd != pSMLMessage + nSMLLength - 1)
        return false;
    return true;
}

//  private: static ///////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
char* CSMLMsg::ValiditySnFmW(const char* pszSMLFirstLine, 
                             int nSMLMessageLength)
throw(SECSError::SML_error)
                                //throw(SECSError::SML_stream_error,
                                //    SECSError::SML_wrong_message_error,
                                //    SECSError::SML_function_error,
                                //    SECSError::SML_secondary_Wbit_error)
{
    // Validation of the Stream representation field.
    // SML message has to contain SnFm [W} 
    int nLen = nSMLMessageLength;
    
    std::string sttErrorAddDesc;
    int nLen1 = (nLen > 50) ? 50 : nLen;
    std::string sttAddDesc;
    format(sttAddDesc, "\n see Header %.*s", nLen1,pszSMLFirstLine);

    char* pS = (char*)memchr(pszSMLFirstLine, 'S', nLen);
    if ( !pS )
        throw SECSError::SML_stream_error('S',1, sttAddDesc);
    
    char* pSymbol = (char*)pszSMLFirstLine;
    for (  ; pSymbol < pS; pSymbol++)
    {
        if (!isspace(*pSymbol) && (*pSymbol != '\0'))
            throw SECSError::SML_wrong_message_error
                            ('S',pSymbol - pszSMLFirstLine, sttAddDesc);
    }
    
    // Validity Function
    nLen -= (pS - pszSMLFirstLine);
    char* pF = (char*)memchr(pS + 1, 'F', nLen);
    if ( !pF )
        throw SECSError::SML_function_error
                        ('S',pSymbol - pszSMLFirstLine, sttAddDesc);

    if ( (pF - pS < 2) || (pF - pS > 4) )
        throw SECSError::SML_stream_error
                        ('S',pSymbol - pszSMLFirstLine,sttAddDesc);

    for (pSymbol = pS + 1; pSymbol < pF; pSymbol++)
    {
        if (!isdigit(*pSymbol))
            throw SECSError::SML_stream_error
                            ('S',pSymbol - pszSMLFirstLine,sttAddDesc);
    }
    nLen -= (pF - pS);

    int nLength = 0;
    for (pSymbol = pF + 1; pSymbol < pF + 5; pSymbol++)
    {
        int nSymbol = pSymbol - pszSMLFirstLine;
        if (isdigit(*pSymbol))
            nLength++;
        else if (isspace(*pSymbol) || *pSymbol == '.' 
                 || *pSymbol == 'W' || *pSymbol == '<')
        {
            if (nLength == 0)
                throw SECSError::SML_function_error('S',nSymbol,sttAddDesc);
            else
                break;
        }
        else
            throw SECSError::SML_function_error('S',nSymbol,sttAddDesc);

        if (nLength > 3)
            throw SECSError::SML_function_error('S',nSymbol,sttAddDesc);
    }
    nLen -= (pF - pS) + nLength;

    int nBytes = 0;
    unsigned int uStream; unsigned int uFunction;
    sscanf(pS, "S%uF%u%n", &uStream, &uFunction, &nBytes);
    if (uStream > 0x7F)
        throw SECSError::SML_stream_error
                        ('S',pS - pszSMLFirstLine,sttAddDesc);
    if (uFunction > 0xFF)
        throw SECSError::SML_function_error
                        ('S',pF - pszSMLFirstLine,sttAddDesc);

    // Validity W
    char* pBracket = (char*)memchr(pSymbol, '<', nLen);
    if (pBracket)
        nLen = pBracket - pSymbol;

    char* pW = (char*)memchr(pSymbol, 'W', nLen);
    if ( pW )
    {
        for (pSymbol = pF + 1 + nLength; pSymbol < pW; pSymbol++)
        {
            if (!isspace(*pSymbol) && (*pSymbol != '\0'))   // '.'  '<''
                throw SECSError::SML_wrong_message_error
                    ('S',pSymbol - pszSMLFirstLine,sttAddDesc);
        }
        if (uFunction%2 == 0)
        {
            throw SECSError::SML_secondary_Wbit_error
                            ('S',pW - pszSMLFirstLine, sttAddDesc);
        }
    }
    // The pW is a pointer to W symbol or another symbol immediately after 
    // function value field.
    if ( pW )
        return pW;
    else
        return pSymbol;
}

//  private: static ///////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
bool CSMLMsg::IsIntField(const char* pszField, int nFieldLength /*= -1*/)
{
    char* pDataValue = (char*)pszField;
    
    if (nFieldLength == -1)
        nFieldLength = strlen(pszField);

    int nDigits = 0;
    bool bSpaceIndex = true;
    for (char* pSymbol = pDataValue; 
               pSymbol < pDataValue + nFieldLength;
               pSymbol++)
    {
        if (isspace(*pSymbol))
        {
            if( nDigits > 0)
                bSpaceIndex = false;
        }
        else
        {
            if ( isdigit(*pSymbol) && bSpaceIndex)
                nDigits ++;
            else
                return false;
        }
    }
    return true;
}

bool CSMLMsg::ConvDItemToSML(CDataItem* pDataItem, std::string& sSML)
{
    sSML.erase(sSML.begin(), sSML.end());
    std::string(sSML).swap(sSML);

    /*
    sSML.erase(sSML.begin(), sSML.end());
    sSML.swap(std::string());
    */

    if (!pDataItem)
        return false;

    pDataItem->SetBeginforGetValue();

    std::string sFirstValue;
    CDataItem diItem;
    if (pDataItem->retrieveFirstDataItem(diItem, false))
    {
        ConvDItemToString(&diItem, sFirstValue);
        sSML += sFirstValue;

        while (pDataItem->retrieveNextDataItem(diItem, false))
        {
            eSEMISecsType eType = diItem.GetDataType();
            if (eType == SEMI_UNKNOWN)
                return false;

            std::string sValue;
            ConvDItemToString(&diItem, sValue);
            sSML += sValue;
        }
    }

    return true;
}


void CSMLMsg::getSecsPrmList(const CDataItem* pDItem, int nL_Level, 
                             std::string& sSML, int nLevelZoom)
{
    // Function is called by CreateSML or recursive by itself
    nL_Level ++;
    std::string sBlank(nLevelZoom*nL_Level, ' ');
    const char* pszBlank = sBlank.c_str();

    int nL_Count =  pDItem->GetNextValue(SEMI_L);
    bool bListFilled = false;

    const char* pType = CSMLMsg::SecsTypetoText(SEMI_L);

    std::string strValue;
    CDataItem::ConvLValueToString(SEMI_L, nL_Count, strValue);
    int iList = 0;
    if ( nL_Count <= 0 )
    {       
        bListFilled = true;
        strValue += ">";
    }

    std::string sStr;
    format(sStr, "\n%s<%s %s", pszBlank, pType, strValue.c_str());
    sSML += sStr;
    if (bListFilled)
        return;

    while ( (!bListFilled ) && (pDItem->GetAvailableLength() > 0 ) )
    {
        eSEMISecsType Type = pDItem->GetCurDataType();
        const char* pType = CSMLMsg::SecsTypetoText(Type);
        if ( strcmp(pType, "L") == 0 )
        {
            getSecsPrmList(pDItem,nL_Level,sSML, nLevelZoom);
        }
        else
        {
            std::string strDItem;
            if (!CSMLMsg::ConvDItemToString(pDItem, pType, strDItem))
                return;
            std::string sStr2;
            std::string sBlank1(nLevelZoom, ' ');
            format(sStr2, "\n%s%s%s", sBlank1.c_str(), pszBlank, 
                strDItem.c_str()); 
            sSML += sStr2;
        }

        iList ++;
        if ( iList >= nL_Count)
        {
            bListFilled = true;
        }
    }

    format(sStr, "\n%s>", pszBlank);
    sSML += sStr;
}

void CSMLMsg::convertDItemToSML(const CDataItem& diItem, std::string& sSML, 
                                int nLevelZoom /*= 2*/)
{
    diItem.SetBeginforGetValue();
    //while ( diItem.GetActualLength() > 0) //[07.07.06]
    while (!diItem.isEODI())    //[07.07.06]
    {
        eSEMISecsType nType = diItem.GetCurDataType();

        const char* pType = CSMLMsg::SecsTypetoText(nType);
        if ( nType == SEMI_L )
        {
            getSecsPrmList(&diItem, 0, sSML, nLevelZoom);
        }
        else
        {
            std::string strDItem;
            if (! CSMLMsg::ConvDItemToString(&diItem, pType, strDItem))
            {
                return;
            }
            std::string sStr2;
            std::string sBlank1(nLevelZoom, ' ');
            format(sStr2, "\n%s%s", sBlank1.c_str(), strDItem.c_str()); 

            sSML += sStr2;
        }
    }
}
