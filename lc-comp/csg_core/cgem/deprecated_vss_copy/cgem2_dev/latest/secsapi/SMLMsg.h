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
//  $Revision:      9 $
//  $Date:          27 June, 2006 $
//  $Author:        Victor Dallakyan $
//  $Reason:        The methods convertDItemToSML() and getSecsPrmList(),
//                  are added to the project.$
//  ---------------------------------------------------------------------------
//
//  $Revision:      8 $
//  $Date:          01 May, 2005 $
//  $Author:        Victor Dallakyan $
//  $Reason:        CStdString references are removed from project.$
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
//  $Workfile:      SMLMsg.h $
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
//  Description:    Interface for the CSMLMsg class.
//
//-----------------------------------------------------------------------------

#if !defined(AFX_SMLMSG_H__B498DDB2_39F0_4E1A_8CCB_80CD126AB7AA__INCLUDED_)
#define AFX_SMLMSG_H__B498DDB2_39F0_4E1A_8CCB_80CD126AB7AA__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "secsapi.h"

#include <vector>
typedef std::vector<char*> VECTOR_SML_Lines;

typedef char*   pchar;

const size_t size_tSML = 100;


//  Error codes in SML message  
/**
* Enumeration, which used to indicate the Error codes into SML message 
* structure.
*/
enum eSMLError
{
    SML_GOOD                       =  0, 
                // No error. SML Message is valid
    SML_EMPTY                      =  1,
                // SML Message is Empty
    SML_ALLCOMMENTS                =  2,
                // SML Message has only comments
    SML_BRACKETS_MISMATCH          =  3,
                // SML Message Brackets mismatch
    SML_BRACKETS_RIGHT_BEFORE_LEFT =  4,
                // The right angle bracket is placed before left bracket
    SML_BRACKETS_NUMBER_MISMATCH   = 5,
                // The numbers of right and left angle brackets are not equal.
//         SML_HEADER_SFW_LINE_ERROR      =  6,
//                // SML Message does not have Header SnFm W line
    SML_HEADER_STREAM_ERROR        =  7,
                // SML Message Header Stream error
    SML_HEADER_FUNCTION_ERROR      =  8,
                // SML Message Header Function error
    SML_UNKNOWN_TYPE_ERROR         =  9,
                // SML Message Item has unknown type
    SML_SET_SECS_ITEM_ERROR        = 10
                // SML Message set SECS Item type
//  SML_ADDITEM_ERROR              = 11  
//  // SML Message Item can not be joined
};


///////////////////////////////////////////////////////////////////////////////
//  SML_error class 

namespace SECSError
{

/**
* Exception classes hierarchy base class.
*
* The SML_error class includes a public members 
* that indicate the cause of the exception. 
*/
class SML_error
{
protected:
    char m_cErrorPosType;   // 'M' Message, 'S' SML Symbol, 'R' - Row,
    // 'D' - Data Item, 'C' - Comment. 'L' - List
    int m_nErrorPosition;
    std::string m_strAdditionaDescription;
public:
    SML_error(char cErrorPosType = '\0',
        int nErrorPosition = 0,
        std::string strAdditionaDescription = "")
    {   m_cErrorPosType = cErrorPosType;
    m_nErrorPosition = nErrorPosition;
    m_strAdditionaDescription = strAdditionaDescription;
    };
    virtual ~SML_error()
    {};
    void setErrorType(char cErrorPosType,
        int nErrorPosition,
        std::string strAdditionaDescription = "")
    {   m_cErrorPosType = cErrorPosType;
    m_nErrorPosition = nErrorPosition;
    m_strAdditionaDescription = strAdditionaDescription;
    };
    const char* ExBaseDescription()
    { 
        static std::string strError;
        if (m_nErrorPosition)
        {
            format(strError, "*** SML Message error (%c%d) :", 
                m_cErrorPosType, m_nErrorPosition);
            return strError.c_str();
        }
        else
            return "*** SML Message error : ";
    };
    virtual const char* ExDescription()
    { return " syntax or logical error.";   };
    const char* ExAdditionalDescription()
    { return m_strAdditionaDescription.c_str();  };
};

// SML Message empty error exception class. 
// SML Message is empty.
/**
* A SML_empty_error object represents an exception condition 
* related to a reading of SML Message.
* A SML_empty_error object is thrown 
* if a SML Message buffer is empty.
*
* The SML_empty_error class includes a public member 
* that indicates the cause of the exception. 
*/
class SML_empty_error : public SML_error
{
public:
    SML_empty_error(char cErrorPosType = '\0',
        int nErrorPosition = 0, 
        std::string strAdditionaDescription = "") : 
    SML_error(cErrorPosType,nErrorPosition,strAdditionaDescription)
    {};
    virtual ~SML_empty_error(){};
    virtual const char* ExDescription()
    { return " message is empty."; };
};

// SML Message is comment error exception class. 
// SML Message has only comments.
/**
* A SML_is_comment_error object represents an exception condition 
* related to a reading of SML Message.
* A SML_is_comment_error object is thrown 
* if a SML Message text has only comment(s).
*
* The SML_is_comment_error class includes a public member 
* that indicates the cause of the exception. 
*/
class SML_is_comment_error : public SML_error
{
public:
    SML_is_comment_error(char cErrorPosType = '\0',
        int nErrorPosition = 0, 
        std::string strAdditionaDescription = "") : 
    SML_error(cErrorPosType,nErrorPosition,strAdditionaDescription)
    {};
    virtual ~SML_is_comment_error(){};
    virtual const char* ExDescription()
    { return " message has only comments."; };
};

// SML Message comment error exception class. 
// SML Message comment is not closed.
/**
* A SML_comment_error object represents an exception condition 
* related to a reading of SML Message.
* A SML_comment_error object is thrown 
* if there is the open commentary pair symbols '/' and '*' in the
* SML Message, but the close commentary pair symbols '*' and '/' are not
* found.
*
* The SML_comment_error class includes a public member 
* that indicates the cause of the exception. 
*/
class SML_comment_error : public SML_error
{
public:
    SML_comment_error(char cErrorPosType = '\0',
        int nErrorPosition = 0, 
        std::string strAdditionaDescription = "") : 
    SML_error(cErrorPosType,nErrorPosition,strAdditionaDescription)
    {};
    virtual ~SML_comment_error(){};
    virtual const char* ExDescription()
    { return " comment is not closed."; };
};

// SML Message right brackets error exception class. 
// SML Message right angle bracket is placed before left bracket.
/**
* A SML_right_brackets_error object represents an exception condition 
* related to a reading of SML Message.
* A SML_right_brackets_error object is thrown 
* if a right angle bracket is placed before left bracket.
*
* The SML_right_brackets_error class includes a public member 
* that indicates the cause of the exception. 
*/
class SML_right_brackets_error : public SML_error
{
public:
    SML_right_brackets_error(char cErrorPosType = '\0',
        int nErrorPosition = 0, 
        std::string strAdditionaDescription = "") : 
    SML_error(cErrorPosType,nErrorPosition,strAdditionaDescription)
    {};
    virtual ~SML_right_brackets_error(){};
    virtual const char* ExDescription()
    { return " The right angle bracket is placed before left bracket.";
    };
};

// SML Message brackets number error exception class. 
// SML Message numbers of right and left angle brackets are not equal.
/**
* A SML_brackets_number_error object represents an exception condition 
* related to a reading of SML Message.
* A SML_brackets_number_error object is thrown 
* if SML Message numbers of right and left angle brackets are not equal.
*
* The SML_brackets_number_error class includes a public member 
* that indicates the cause of the exception. 
*/
class SML_brackets_number_error : public SML_error
{
public:
    SML_brackets_number_error(char cErrorPosType = '\0',
        int nErrorPosition = 0, 
        std::string strAdditionaDescription = "") : 
    SML_error(cErrorPosType,nErrorPosition,strAdditionaDescription)
    {};
    virtual ~SML_brackets_number_error(){};
    virtual const char* ExDescription()
    { return " The numbers of right and left angle brackets are not equal.";
    };
};

// SML Message wrong error exception class. 
// SML Message is wrong.
/**
* A SML_wrong_message_error object represents an exception condition 
* related to a reading of SML Message.
* A SML_wrong_message_error object is thrown 
* if the SML Message contains no space symbols or no comment before 
* stream field. Moreover the SML Message cannot have the no space symbol
* except comment between function field and W-Bit indicator 'W' symbol.
*
* The SML_wrong_message_error class includes a public member 
* that indicates the cause of the exception. 
*/
class SML_wrong_message_error : public SML_error
{
public:
    SML_wrong_message_error
        (char cErrorPosType = '\0',
        int nErrorPosition = 0, 
        std::string strAdditionaDescription = "") : 
    SML_error(cErrorPosType,nErrorPosition,strAdditionaDescription)
    {};
    virtual ~SML_wrong_message_error(){};
    virtual const char* ExDescription()
    { return " wrong message."
    " SML Message contains no space symbols or no comment before\n" 
    " stream field or between function field and W-Bit indicator.";
    };
};

// SML Message end symbol error exception class. 
// SML Message does not have end symbol
/**
* A SML_message_end_error object represents an exception condition 
* related to a reading of SML Message.
* A SML_message_end_error object is thrown 
* if the end symbol '.' is not found in the end of the SML Message.
*
* The SML_message_end_error class includes a public member 
* that indicates the cause of the exception. 
*/
class SML_message_end_error : public SML_error
{
public:
    SML_message_end_error
        (char cErrorPosType = '\0',
        int nErrorPosition = 0, 
        std::string strAdditionaDescription = "") : 
    SML_error(cErrorPosType,nErrorPosition,strAdditionaDescription)
    {};
    virtual ~SML_message_end_error(){};
    virtual const char* ExDescription()
    { 
        return " message end symbol is not found.";
    };
};

// SML Message Stream error       SML_HEADER_STREAM_ERROR
// SML Message stream error exception class. 
// SML Message does not have stream value field, this field is empty,
// has illegal symbol or its value or it is greater than 127.
/**
* A SML_stream_error object represents an exception condition 
* related to a reading of SML Message.
* A SML_stream_error object is thrown 
* if the SML Message does not contain the stream number field, which begins
* with 'S' and finished with 'F' letters, or a stream number field contains 
* less than one or greater than three characters.
*
* The SML_stream_error class includes a public member 
* that indicates the cause of the exception. 
*/
class SML_stream_error : public SML_error
{
public:
    SML_stream_error(char cErrorPosType = '\0',
        int nErrorPosition = 0, 
        std::string strAdditionaDescription = "") : 
    SML_error(cErrorPosType,nErrorPosition,strAdditionaDescription)
    {};
    virtual ~SML_stream_error(){};
    virtual const char* ExDescription()
    {   return " Stream field error.";        };
};

// SML Message Function error     SML_HEADER_FUNCTION_ERROR
// SML Message function error exception class. 
// SML Message does not have function value field, this field is empty,
// has illegal symbol or its value is greater than 255.
/**
* A SML_function_error object represents an exception condition 
* related to a reading of SML Message.
* A SML_function_error object is thrown
* if the SML Message does not contain the function number field, which 
* begins with 'F' letter, or it contains less than one or greater than three
* characters.
*
* The SML_function_error class includes a public member 
* that indicates the cause of the exception. 
*/
class SML_function_error : public SML_error
{
public:
    SML_function_error(char cErrorPosType = '\0',
        int nErrorPosition = 0, 
        std::string strAdditionaDescription = "") : 
    SML_error(cErrorPosType,nErrorPosition,strAdditionaDescription)
    {};
    virtual ~SML_function_error(){};
    virtual const char* ExDescription()
    { return " Function field error.";        };
};

// SML Message Secondary W-Bit error      SML_SECONDARY_WBIT_ERROR
// SML Message secondary W-Bit error exception class. 
// The W-bit of the secondary SML Message is set.
/**
* A SML_secondary_Wbit_error object represents an exception condition 
* related to a reading of SML Message.
* A SML_secondary_Wbit_error object is thrown
* if the secondary SML Message has the set W-Bit indicator 'W' symbol.
*
* The SML_secondary_Wbit_error class includes a public member 
* that indicates the cause of the exception. 
*/
class SML_secondary_Wbit_error : public SML_error
{
public:
    SML_secondary_Wbit_error(char cErrorPosType = '\0',
        int nErrorPosition = 0, 
        std::string strAdditionaDescription = "") : 
    SML_error(cErrorPosType,nErrorPosition,strAdditionaDescription)
    {};
    virtual ~SML_secondary_Wbit_error(){};
    virtual const char* ExDescription()
    { return " W-bit of the Secondary message is set.";
    };
};

// SML Message Item has unknown type     SML_UNKNOWN_TYPE_ERROR
// SML Message unknown type error exception class. 
// SML Message Data Item has unknown type.
/**
* A SML_unknown_type_error object represents an exception condition 
* related to a reading of SML Message.
* A SML_unknown_type_error object is thrown
* if SEMI Format Code (data type) of Data Item type in SML notation 
* is not defined.
*
* The SML_unknown_type_error class includes a public member 
* that indicates the cause of the exception. 
*/
class SML_unknown_type_error : public SML_error
{
public:
    SML_unknown_type_error(char cErrorPosType = '\0',
        int nErrorPosition = 0, 
        std::string strAdditionaDescription = "") : 
    SML_error(cErrorPosType,nErrorPosition,strAdditionaDescription)
    {};
    virtual ~SML_unknown_type_error(){};
    virtual const char* ExDescription()
    { return " Data Item has unknown type.";    };
};

// SML Message list count error
// SML Message list count error exception class. 
// Any list data item of SML Message has count parameter which value is not
// equal to its elements count.
/**
* A SML_list_count_error object represents an exception condition 
* related to a reading of SML Message.
* A SML_list_count_error object is thrown
* if any list type data item of SML Message has count parameter 
* which value is not equal to its elements count.
*
* The SML_list_count_error class includes a public member 
* that indicates the cause of the exception. 
*/
class SML_list_count_error : public SML_error
{
public:
    SML_list_count_error(char cErrorPosType = '\0',
        int nErrorPosition = 0, 
        std::string strAddDesc = "") : 
    SML_error(cErrorPosType,nErrorPosition,strAddDesc)
    { };
    virtual ~SML_list_count_error(){};
    virtual const char* ExDescription()
    { return " syntax error. List count is not equal to its elements count.";
    };
};

// SML Message Item count value error
// SML Message item count error exception class. 
// SML Message Data Item count field contains unacceptable value or symbols.
/**
* A SML_item_count_error object represents an exception condition 
* related to a reading of SML Message.
* A SML_item_count_error object is thrown
* if the count parameter field in SML Message contains not digital symbols.
*
* The SML_item_count_error class includes a public member 
* that indicates the cause of the exception. 
*/
class SML_item_count_error : public SML_error
{
public:
    SML_item_count_error(char cErrorPosType = '\0',
        int nErrorPosition = 0, 
        std::string strAdditionaDescription = "") : 
    SML_error(cErrorPosType,nErrorPosition,strAdditionaDescription)
    {};
    virtual ~SML_item_count_error(){};
    virtual const char* ExDescription()
    { return " syntax error. "
    "Item count field contains unacceptable values or symbols.";
    };
};

// SML Message overflow error
// SML Message overflow error exception class.
// SML Message contains more than one list or item.
/**
* A SML_overflow_error object represents an exception condition 
* related to a reading of SML Message.
* A SML_overflow_error object is thrown
* if SML Message contains more than one list or item.
*
* The SML_overflow_error class includes a public member 
* that indicates the cause of the exception. 
*/
class SML_overflow_error : public SML_error
{
public:
    SML_overflow_error(char cErrorPosType = '\0',
        int nErrorPosition = 0, 
        std::string strAdditionaDescription = "") : 
    SML_error(cErrorPosType,nErrorPosition,strAdditionaDescription)
    {};
    virtual ~SML_overflow_error(){};
    virtual const char* ExDescription()
    { return " Message overflow error."
    " Message contains more than one list or item";
    };
};

// SML Message Item value error
// SML Message item value error exception class.
// SML Message Data Item type is different from 'L' (list), data buffer is empty,
// but count parameter value is greater than zero, or the number of elements 
// of a Data Item is not equal to count value.
/**
* A SML_item_value_error object represents an exception condition 
* related to a reading of SML Message.
* A SML_item_value_error object is thrown
* if the number of elements of a Data Item is not equal to count value or
* if the Data Item type is different from 'L' (list), data buffer is empty,
* but count parameter value is greater than zero.
*
* The SML_item_value_error class includes a public member 
* that indicates the cause of the exception. 
*/
class SML_item_value_error : public SML_error
{
public:
    SML_item_value_error(char cErrorPosType = '\0',
        int nErrorPosition = 0, 
        std::string strAdditionaDescription = "") : 
    SML_error(cErrorPosType,nErrorPosition,strAdditionaDescription)
    {};
    virtual ~SML_item_value_error(){};
    virtual const char* ExDescription()
    { return " Data Item value error.";
    };
};

// SML Message convert from SECS error      SML_CONVERT_ERROR
// SML Message convert from SECS Message error exception class.
// SML Message cannot be obtained from SECS Message.
/**
* A SML_convert_from_SECS_error object represents an exception condition 
* related to a reading of SML Message.
* A SML_convert_from_SECS_error object is thrown
* if there is an error while getting of a next data item value from SECS 
* message or if there is an error while creating CDataItem object.
*
* The SML_convert_from_SECS_error class includes a public member 
* that indicates the cause of the exception. 
*/
class SML_convert_from_SECS_error:public SML_error
{
public:
    SML_convert_from_SECS_error(char cErrorPosType = '\0',
        int nErrorPosition = 0, 
        std::string strAdditionaDescription = "") : 
    SML_error(cErrorPosType,nErrorPosition,strAdditionaDescription)
    {};
    virtual ~SML_convert_from_SECS_error(){};
    virtual const char* ExDescSML_convert_from_SECS_errorription()
    { return " SML Message convert from SECS error.";
    };
};

// SML Message convert to SECS error
// SML Message convert to SECS Message error exception class.
// SML Message cannot be converted to SECS Message.
/**
* A SML_convert_to_SECS_error object represents an exception condition 
* related to a reading of SML Message.
* A SML_convert_to_SECS_error object is thrown
* if there is an error while getting of a next data item value from 
* SECS message to create CSMLMsg object. 
*
* The SML_convert_to_SECS_error class includes a public member 
* that indicates the cause of the exception. 
*/
class SML_convert_to_SECS_error : public SML_error
{
public:
    SML_convert_to_SECS_error(char cErrorPosType = '\0',
        int nErrorPosition = 0, 
        std::string strAdditionaDescription = "") : 
    SML_error(cErrorPosType,nErrorPosition,strAdditionaDescription)
    {};
    virtual ~SML_convert_to_SECS_error(){};
    virtual const char* ExDescription()
    { return " SML Message convert to SECS error.";
    };
};

}


class CSECSMsg;

///////////////////////////////////////////////////////////////////////////////
class SECSAPI_API CSMLMsg  
{
private:
/**
* SML message size.
*/
    size_t          m_size_SMLMsg;
    

/**
* Piece of memory for increase SML message Buffer.
*/
    size_t          m_size_reallocSML;

/**
* The pointer to the SML message character buffer.
*/  
    char*           m_pSMLMessage;

/**
* The pointer to the SECS message object.
*/  
    CSECSMsg*       m_pSECSMessage;
    
public:

///**
//* CSMLMsg object constructor. It initializes a new CSMLMsg object.
//*/
////  CSMLMsg ();
    
    /**
    * CSMLMsg object constructor. It initializes a new CSMLMsg object.
    *
    * @param    pSecsMsg The pointer to an existing CSECSMsg object.
    *
    * @throws   SECSError::SML_convert_from_SECS_error 
    *           if there is an error while getting of a next data item value 
    *           from SECS message to create CSMLMsg object. 
    */
    CSMLMsg(CSECSMsg* pSecsMsg) throw(SECSError::SML_error);

    /**
    * CSMLMsg object constructor. It initializes a new CSMLMsg object.
    *
    * @param    pSMLMessageSource The pointer to a buffer which contains a
    *           SECS message in SML (SECS Message Language) notation.
    *
    * @param    pSECSMsgBuffer A pointer to buffer for creating CSECSMsg object.
    *
    * @param    nSECSBufferLength A length of the buffer for creating CSECSMsg 
    *           object.
    *
    * @throws   SECSError::SML_convert_to_SECS_error
    *           if there is an error while getting of a next data item value 
    *           from SECS message to create CSMLMsg object. 
    */  
    CSMLMsg(const char* pSMLMessageSource, SECS_BYTE* pSECSMsgBuffer, 
        SECS_LENGTH nSECSBufferLength) throw(SECSError::SML_error);
    
    /**
    * CSMLMsg object destructor.
    */  
    virtual ~CSMLMsg();


public:

    /**
    * This function gets a pointer to SML Message buffer.
    *
    * @return   A pointer to the object’s (null-terminated) character SML 
    *           Message buffer.
    */
    char* GetSMLMessage(void);

    /**
    * This function gets a pointer to SECS Message buffer.
    *
    * @return   A pointer to the object’s CSECSMsg buffer.
    */
    CSECSMsg* GetSECSMessage(void);

    /**
    * This function implements a validity check of a SML Message.
    *
    * @param    pszSMLMessageBodySource A pointer to the SML message character
    *           buffer.
    *
    * @throws   SECSError::SML_stream_error
    *           if the SML Message does not contain the stream number field, 
    *           which begins with 'S' and finished with 'F' letters, or a 
    *           stream number field contains less than one or greater than 
    *           three characters.
    *
    * @throws   SECSError::SML_function_error
    *           if the SML Message does not contain the function number field, 
    *           which begins with 'F' letter, or it contains less than one or 
    *           greater than three characters.
    *
    * @throws   SECSError::SML_unknown_type_error
    *           if SEMI Format Code (data type) of Data Item type in SML 
    *           notation is not defined.
    *
    * @throws   SECSError::SML_item_count_error
    *           if the count parameter field in SML Message contains not 
    *           digital symbols.
    *
    * @throws   SECSError::SML_item_value_error
    *           if the Data Item type is different from 'L' (list), data buffer
    *           is empty, but count parameter value is greater than zero.
    *
    * @throws   SECSError::SML_convert_from_SECS_error
    *           if there is an error while creating CSMLMsg object.
    *
    * @comment  This function is helper function and gets a pointer to the
    *           description character buffer of the SML Message validity check.
    */
    static void CSMLMsg::ValiditySMLMsg(const char* pszSMLMessageBodySource)
        throw(SECSError::SML_error);

    /**
    * This function gets a pointer to the description character buffer of the
    * SML Message validity check.
    *
    * @param    Error The error code of the SML Message validity check.
    *
    * @return   A pointer to the description buffer of the error code.
    */
    static char* GetSMLValidityCode(eSMLError Error);

    /**
    * This function gets the Stream number of the SML message.
    *
    * @param pszSMLFirstLine The pointer to the beginning of the SML message.
    *
    * @return The Stream numbers of the SML message.
    */
    static SECS_BYTE GetStream(const char* pszSMLFirstLine);

    /**
    * This function gets the Function number of the SML message.
    *
    * @param    pszSMLFirstLine The pointer to the beginning of the SML message.
    *
    * @return   The Function numbers of the SML message.
    */
    static SECS_BYTE GetFunction(const char* pszSMLFirstLine);

    /**
    * This function gets the W-bit value of the SML message.
    *
    * @param pszSMLFirstLine The pointer to the beginning of the SML message.
    *
    * @return The W-bit value of the SML message.
    */
    static SECS_BIT  GetWBit(const char* pszSMLFirstLine);

    /** 
    * This method converts SEMI data Format Code to SML text code.
    *
    * @param    Type The value of a SEMI data Format Code.
    *
    * @return   The pointer to the text buffer which contains type of the Data 
    * Item in SML notation.
    */
    static const char* SecsTypetoText(eSEMISecsType nType);

    /** 
    * This method converts SECS data item to SML text code.
    *
    * @param    pDataItem A pointer to CDataItem object.
    *
    * @return   sSML reference to string for data item in SML notation.
    */    
    static bool ConvDItemToSML(CDataItem* pDataItem, std::string& sSML);

    /**
    * This method converts SECS Message Data Item to SML text interpretation 
    * taking into account the SEMI data Format Code of the Data Item.
    *
    * @param    pDataItem, The pointer to CDataItem object of the converted 
    *           Data Item of a SECS Message.
    *
    * @param    pType The pointer to the data value type in SML notation.
    *
    * @param    strValue The container std::string object for the converted 
    *           Data Item.
    *
    * @return   true if conversion is done successfully. 
    */
    static bool ConvDItemToString(const CDataItem* pDataItem, const char* pType,
        std::string& strValue);

    static bool ConvDItemToString(const CDataItem* pDataItem, std::string& sValue);

    /**
    * This method converts list type SECS Message Data Item to SML text 
    * interpretation.
    *
    * @param    pDataItem, The pointer to CDataItem object of the converted 
    *           Data Item of a SECS Message.
    *
    * @param    strValue The container std::string object for the converted 
    *           Data Item.
    */
    static void ConvDItemLToString(const CDataItem* pDataItem, std::string& strValue);

    /**
    * This method converts ASCII type SECS Data Item to SML text interpretation.
    *
    * @param    pDataItem, The pointer to CDataItem object of the converted 
    *           Data Item of a SECS Message.
    *
    * @param    strValue The container std::string object for the converted 
    *           Data Item.
    *
    * @throws   SECSError::SML_convert_from_SECS_error
    *           if there is an error during getting of a next data item value 
    *           from SECS message.
    * @comment  Throws the exception 
    *           SECSError::SML_convert_from_SECS_error object
    *           if an error occurs during getting of a next data item value 
    *           from SECS message to create CSMLMsg object.
    */
    static void ConvDItemAToString(const CDataItem* pDataItem, std::string& strValue)
        throw(SECSError::SML_error);

    /**
    * This method converts list type SECS Message Data Item to SML text 
    * interpretation.
    *
    * @param    pDataItem, The pointer to CDataItem object of the converted 
    *           Data Item of a SECS Message.
    *
    * @param    pType The pointer to the data value type in SML notation.
    *
    * @param    strValue The container std::string object for the converted 
    *           Data Item.
    *
    * @throws   SECSError::SML_convert_from_SECS_error
    *           if there is an error while getting of a next data item value 
    *           from SECS message.
    *
    * @comment  Throws the exception 
    *           SECSError::SML_convert_from_SECS_error object
    *           if an error occurs during getting of a next data item value 
    *           from SECS message to create CSMLMsg object.
    */
    static void ConvDItemNoALToString(const CDataItem* pDataItem, const char* pType,
        std::string& strValue) throw(SECSError::SML_error);

    static void convertDItemToSML(const CDataItem& diItem, std::string& sSML, 
        int nLevelZoom = 2);

private:
    /** private 
    * This method gets a pointer to the position into SML Message text 
    * immediately after function number field and checks validation of the 
    * stream and function numbers.
    *
    * @param    pszSMLFirstLine The pointer to the character buffer of the 
    *           SML Message text.
    *
    * @param    nSMLMessageLength The length of testing SML Message or first
    *           part of it.
    *
    * @throws   SECSError::SML_stream_error
    *           if the SML Message does not contain an stream number field, 
    *           which begins * with 'S' and finished with 'F' letters or an 
    *           stream number field contains less than one or greater than 
    *           three characters.
    *
    * @throws   SECSError::SML_function_error
    *           if the SML Message does not contain the function number field, 
    *           which begins with 'F' letter, or it contains less than one or 
    *           greater than three characters.
    *
    * @throws   SECSError::SML_wrong_message_error
    *           if the SML Message contains no space symbols or no comment 
    *           before stream field. Moreover the SML Message cannot have the 
    *           no space symbol except comment between function field and W-Bit
    *           indicator 'W' symbol.
    *
    * @return   A pointer to 'W' symbol or another symbol immediately after 
    *           function value field.
    *
    * @comment  The SML Message has to begin with 'S' symbol which follows 
    *           stream number field. Next there are 'F' letter and function 
    *           number field and 'W' letter as the indicator of the W-bit if it
    *           is. The stream field as well as the W-bit indicator can follow 
    *           the comment.
    */
    static char* ValiditySnFmW(const char* pszSMLFirstLine,
        int nSMLMessageLength) throw(SECSError::SML_error);

    /** private: static
    * This method implements a validity check of a SML Message ending 
    * symbol '.'.
    *
    * @param    pSMLMessage The pointer to a buffer which contains a SML 
    *           Message.
    *
    * @param    pClosing The pointer to the ending bracket ">" symbol of the 
    *           SML Message.
    *
    * @return   The true value if the testing SML Message has ending symbol '.'.
    *           Otherwise, false.
    *
    * @comment  The SML Message has to have the ending symbol '.'.
    */
    static bool ValidityEnd(const char* pSMLMessage, const char* pClosing);

    /** private: static
    * This method returns true if the given character buffer is a particular 
    * representation of a decimal-digit characters.
    *
    * @param pszField The pointer to the buffer with testing field.
    *
    * @param nFieldLength The length of testing buffer. This parameter has 
    * default value, which is equal to -1.
    *
    * @return The true if the given character buffer is a particular 
    * representation of a decimal-digit characters.
    */
    static bool IsIntField(const char* pszField, int nFieldLength = -1);
        
    /** private 
    * This method increases buffer size on the given number of bytes.
    *
    * @param    pBuffer The pointer to the increasing buffer.
    *
    * @param    pCurWritePos The current buffer position.
    *
    * @param    size_Buffer The old size of the buffer.
    *
    * @param    nLen The number of bytes to increase buffer size.
    *
    * @return   The true if the buffer size is increased successfully. 
    *           The false if the buffer size may not be increased or there is 
    *           not enough free memory.
    *
    * @coment   Increases the SML Message buffer size by piece of memory or by 
    *           necessary length.
    */
    bool increaseBufferSize(char*& pBuffer, char*& pCurWritePos, 
        size_t& size_Buffer, const size_t nLen);
    
    /** private 
    * This method gets List type Data Item in SML notation. In case that a
    * Data Item has List type subitem this function uses recursive call of the
    * itself.
    *
    * @param    pDItem The pointer to the current List type Data Item.
    *
    * @param    nL_Level The number of the Data Item level. 
    *
    * @param    pWrite The current position to write Message Data Item in SML 
    *           language notation. 
    */
    void GetSecsPrmList(CDataItem* pDItem, int nL_Level, char*& pWrite);

    /** private 
    * This method adds current SML Code in SML message buffer.
    *
    * @param    pWrite The pointer to current write position.
    *
    * @param    format The pointer to the format control string.
    *
    * @param    pStr The pointer to character buffer to add.
    *
    * @param    nLen The length of the adding string.
    *
    * @param    size_SMLMsg The current size of SML message.
    */
    void AddSMLCode(char*& pWrite, const char* format, const char* pStr,
        const size_t nLen, size_t& size_SMLMsg);

   
    /** private
    * This function creates a SML Message by object's SECS Message.
    *
    * @return A pointer to the object’s (null-terminated) character SML Message
    * buffer.
    */
    char* CreateSML(void);

    /** private
    * This function gets type of a Data Item in SML notation.
    *
    * @param    pDataItem A pointer to the buffer which contains the Data Item
    *           in the SML notation.
    *
    * @return   A pointer to the allocated here buffer to contain Type of the
    *           Data Item.
    */
    static char* GetSMLType(char* pDataItem);
    
    /** private
    * This function gets SEMI data type by a Data Item type in SML notation.
    *
    * @param    pType A pointer to the buffer which contains the Data Item
    *           type in the SML notation.
    *
    * @return   A SEMI data Format Code.
    */
    static eSEMISecsType GetSEMISecsType(const char* pType);
    
    /** private:  static
    * This function gets value(s) of a Data Item and places it (them) into 
    * buffer. Data Item is given in SML notation.
    *
    * @param    iIndex The number (index) of a Data Item in the Message.
    *
    * @param    semiType The SEMI data Format Code of the value(s). 
    *
    * @param    pszDataValue The pointer to the Message Data Item in SML 
    *           notation.
    *
    * @param    nDataItemAmount The amount of the Data Items in the Message.
    *
    * @param    pVectorSMLDataItems The pointer to the vector which every 
    *           element is a pointer to buffer with only one Data Item in SML 
    *           notation.
    *
    * @param    nListCount The pointer to the array which every element 
    *           indicates the number of data values in the Data Item Body.
    *
    * @param    maxct The pointer to the variable which value is equal to the 
    *           number of data values in the Data Item Body.
    *
    * @throws   SECSError::SML_item_count_error
    *           if the count parameter field in SML Message contains not 
    *           digital symbols.
    *
    * @throws   SECSError::SML_item_value_error
    *           if the Data Item type is different from 'L' (list), data buffer
    *           is empty, but count parameter value is greater than zero.
    *
    * @return   The pointer to buffer with data value(s).
    */
    static void* GetItemData(int iIndex, eSEMISecsType semiType, 
        char* pszDataValue, int nDataItemAmount, 
        const VECTOR_SML_Lines* pVectorSMLDataItems, int* nListCount,
        SECS_COUNT* maxct) throw(SECSError::SML_error);

    /** private
    * This function creates SECS Message by object's SML notation message.
    *
    * @throws   SECSError::SML_secondary_Wbit_error
    *           if the secondary SML Message has the set W-Bit indicator 'W' symbol.
    *
    * @throws   SECSError::SML_stream_error
    *           if the SML Message does not contain the stream number field, 
    *           which begins with 'S' and finished with 'F' letters or an 
    *           stream number field contains less than one or greater than 
    *           three characters.
    *
    * @throws   SECSError::SML_function_error
    *           if the SML Message does not contain the function number field, 
    *           which begins with 'F' letter, or it contains less than one or 
    *           greater than three characters.
    *
    * @throws   SECSError::SML_wrong_message_error
    *           if the SML Message contains no space symbols or no comment 
    *           before stream field. Moreover the SML Message cannot have the 
    *           no space symbol except comment between function field and W-Bit 
    *           indicator 'W' symbol.
    *
    * @throws   SECSError::SML_message_end_error
    *           if the end symbol '.' is not found in the end of the SML 
    *           Message.
    *
    * @return   The pointer to CSECSMsg object.
    */
    CSECSMsg* CreateSECS(void) throw(SECSError::SML_error);
    
    /** private:  static
    * This function determines the number of elements (subitems) in the List 
    * type  Data Item in case that the count parameter is absent.
    *
    * @param    iIndex The (List type) Data Item index (number).
    *
    * @param    nListCount The pointer to the array which every element 
    *           indicates the number of data values in the Data Item Body.
    *
    * @param    nDataItemAmount The amount of the Message Data Items.
    *
    * @param    pVectorSMLDataItems The pointer to the vector which every 
    *           element is a pointer to buffer with only one Data Item in SML 
    *           notation.
    *
    * @return   The current Data Item index.
    */ 
    static int FillListCountValue(int iIndex, int* nListCount, 
        int nDataItemAmount, const VECTOR_SML_Lines* pVectorSMLDataItems);

    /** private
    * This function gets minimum and maximum counts of value elements 
    * in the Data Item. The count specifies the number of value elements in the
    * Data Item. Count can range between known limits, it can also be specified
    * as minimum and maximum counts separated by two dots.
    *
    * @param    pszDataValue_1 The pointer to the Message Data Item in SML 
    *           notation.
    *
    * @param    nMinCount The minimum count of value elements.
    *
    * @param    nMaxCount The maximum count of value elements.
    *
    * @return   The new point at the Data Value character buffer.
    */
    static char* GetMinMaxCount(char* pszDataValue_1, int* nMinCount, 
        int* nMaxCount);

    /** private:  static
    * This function gets minimum counts of value elements in the Data Item. 
    * The count specifies the number of value elements in the Data Item. Count 
    * can range between known limits, it can also be specified as minimum and 
    * maximum counts separated by two dots.
    *
    * @param    pszDataValue_1 The pointer to the Message Data Item in SML notation.
    *
    * @param    nMinCount The minimum count of value elements.
    *
    * @return   The new point at the Data Value character buffer.
    */
    static char* GetMinCount(char* pszDataValue_1, int* nMinCount);

    /** private:  static
    * This function gets data values from Data Item, which is given as a string
    * in the SML notation.
    *
    * @param    pszDataValue_v The pointer to a value field of the Data Item.
    *
    * @param    format The format to scan the values.
    *
    * @param    nCount The number of values in the Data Item.
    *
    * @param    nElSize The size of SEMI data type element.
    *
    * @param    pScalarDataValue The pointer to a binary buffer for Data Item 
    *           values.
    *
    * @throws   SECSError::SML_item_value_error
    *           if the number of elements of a Data Item is not equal to count 
    *           value.
    *
    * @return   The pointer at the binary buffer of the Data Item values.
    */
    static void* ReadDataValues(char* pszDataValue_v, const char* format, 
        SECS_COUNT nCount, SECS_SIZE  nElSize, SECS_BYTE* pScalarDataValue)
        throw(SECSError::SML_error);
    
    /** private:  static
    * This function erases comments and spaces after the first "<" or ">" 
    * symbols from a message in SML notation.
    *
    * @param pSMLMessage The pointer to a message in SML notation.
    *
    * @throws   SECSError::SML_comment_error 
    *           if there is the open commentary pair symbols '/' and '*' in the
    *           SML Message, and the close commentary pair symbols '*' and '/' are
    *           not found.
    *
    * @return   The number of deleted symbols from SML message.
    *
    * @comment  Throws the exception SECSError::SML_comment_error object if there 
    *           is the open commentary pair symbols '/' and '*' in the SML Message,
    *           and the close commentary pair symbols '*' and '/' are not found.
    */
    static int EraseComments(char* pSMLMessage) throw(SECSError::SML_error);

    /**
    * throw(SECSError::SML_comment_error)
    */
    //static int EraseCommentsT2(char* pSMLMessage, size_t uiSMLMessageLength);// throw(SECSError::SML_error);


    /** private:  static
    * This function checks the given symbols whether they are the text 
    * value symbol(s) of a A-type data item into the given 
    * part of the SML Message.
    *
    * @param pCheckBegin A pointer to the beginning of the SML message part.
    *
    * @param pCheckEnd A pointer to the end of the SML message part.
    *
    * @param zsSymbols The pointer to checking symbol group.
    *
    * @return The true if the given symbols are the internal text symbols. 
    * Otherwise, false.
    */    
    //static bool IsTextSymbol(const char* pCheckBegin,
    //                         const char* pCheckEnd,
    //                         const char* pSymbols);


    /** private:  static
    * This function combines different lines of the same Data Item into one
    * line (string).
    * 
    * @param pSMLMessage The pointer to a message in the SML notation.
    *
    * @param nSMLMessageLength The SML message length in bytes.
    *
    * @return The number of deleted symbols from the SML message.
    */  
    static int LineCombine(char* pSMLMessage, int nSMLMessageLength);

    /** private:  static
    * This function is helper function and gets the begin symbol of the next 
    * line (string) of the SML message. The symbols "<" or ">" may be the
    * begin symbol in a line. The search begins with current position
    * of the SML message.
    *
    * @param    pLineBegin The pointer to current position of the SML message.
    * 
    * @param    iBeginSymbol The returned code of a begin symbol. The 0 value 
    *           corresponds to the "<" symbol, and 1 value  corresponds to the
    *           ">" symbol.
    *
    * @param    nFromBeginToEnd The size of the SML message remainder from 
    *           current position to the end.
    *
    * @return   The pointer to the found begin symbol for the next line 
    *           (string) of SML message.
    * @comment  This function is helper function and gets begin symbol of the 
    *           next line (string) of the SML message. Only one of the symbols 
    *           "<" or ">" may be the begin symbol in a line. The search begins
    *           with current position of the SML message.
    */
    static char* GetBegin(const char* pLineBegin, int& iBeginSymbol,
        int nFromBeginToEnd);

    /** private:  static
    * This function is helper function and gets the end symbol of the next 
    * line (string) of the SML message. Only one of the symbols "<" or ">" 
    * may be the end symbol in a line. The search begins with current position
    * of the SML message.
    *
    * @param    pLineBegin The pointer to current position of the SML message.
    * 
    * @param    iBeginSymbol A begin symbol code of a SML message next line. 
    *           The 0 value corresponds to the "<" symbol, and 1 value 
    *           corresponds to the ">" symbol.
    *
    * @param    nFromBeginToEnd The size of the SML message remainder from 
    *           current position to the end.
    *
    * @return   The pointer to the found end symbol for the next line (string) 
    *           of SML message.
    *
    * @comment  Here takes account of the fact that the symbols "<" and ">" can
    *           be a part of the A-type Data Item value and can be enclosed by 
    *           double quotes.
    */
    static char* GetEnd(const char* pLineBegin, int iBeginSymbol,
        int nFromBeginToEnd);

    /** private:  static
    * This function is helper function and replaces a white-space character 
    * (0x09 – 0x0D or 0x20) by the 0x00 value character before first not 
    * white-space one.
    * This replacement is implemented for given current line of the SML message
    * from end to begin before first not white-space character.
    *
    * @param    pBegin The begin of the SML message line.
    *
    * @param    pEnd The end of the SML message line.
    *
    * @param    nDeletedBytes The number of replaced characters.
    */
    static void FillZero(char* pBegin, char* pEnd, int& nDeletedBytes);

    /** private:  static
    * This function is helper function and gets the line (string) count of the
    * SML message.
    *
    * @param    nDeletedBytes The number of deleted (replaced by 0x00) 
    *           characters.
    *
    * @param    pszSMLMessageBody The pointer to the begin of the SML message.
    *
    * @param    nSMLMessageLength The SML message length.
    *
    * @throws   SECSError::SML_wrong_message_error
    *           if the SML Message contains no space symbols or no comment 
    *           before stream field. Moreover the SML Message cannot have the 
    *           no space symbol except comment between function field and W-Bit
    *           indicator 'W' symbol.
    *
    * @throws   SECSError::SML_message_end_error
    *           if the end symbol '.' are not found in the end of the SML 
    *           Message.
    *
    * @return   The number of the SML message lines (strings).
    *
    * @comment  This function is helper function and gets the line (string) 
    *           count of the SML message. The first line contains only stream, 
    *           function and w-bit values. The next lines contain only one data
    *           item or closing bracket '>' of a list (L) type data item.
    */
    static int GetSMLLinesCount(int &nDeletedBytes, char* pszSMLMessageBody,
        int nSMLMessageLength) throw(SECSError::SML_error);
    
    /** private:  static
    * This function is helper function and gets the lines (strings) of the
    * SML message and fills the vector which every element is a pointer to
    * the buffer with only one Data Item in SML notation.
    *
    * @param    pVectorSMLDataItems The pointer to the vector which every 
    *           element is a pointer to buffer with only one Data Item in SML 
    *           notation.
    *
    * @param    pSMLMessage The pointer to a message in SML notation.
    *
    * @return   The true if the SML message lines are marked out successfully. 
    *           The false if the SML message doesn't have SnFm W first line.
    *
    * @comment  This function is helper function and gets the lines (strings) 
    *           of the SML message and fills the vector which every element is 
    *           a pointer to the buffer with only one Data Item in SML 
    *           notation. The line can hold only closing right angle bracket in
    *           case that this bracket is closed a list type Data Item.    
    */  
    static bool CreateSMLLines(VECTOR_SML_Lines* pVectorSMLDataItems,
        char* pSMLMessage);
    /** private:  static
    * This function cleans the vector of the pointers to the buffers of
    * the SML Message lines.
    *
    * @param    vectorSMLDataItems The vector which every element is a pointer 
    *               to buffer with only one Data Item in SML notation.
    */  
    static void Clear_vectorSMLDataItems(VECTOR_SML_Lines& vectorSMLDataItems);
    
    /** private:  static
    * This function is helper function and gets the Stream and Function numbers 
    * as well as the W-Bit value of the SML message.
    *
    * @param    pszSMLFirstLine The pointer to the  first line (string) of the 
    *           SML message.
    *
    * @param    uStream The pointer to the Stream number value of the SML 
    *           message.
    *
    * @param    uFunction The pointer to the Function number value of the SML 
    *           message.
    *
    * @param    uWBit The pointer to W-Bit value of the SML message.
    *
    */
    static void GetSnFmW(char* pszSMLFirstLine, unsigned int* uStream,
        unsigned int* uFunction, unsigned int* uWBit);

    /** private:  static
    * This function helper function tests accordance of the angle brackets 
    * in the SML message and finds the ending bracket ">" symbol position.
    *
    * @param    pSMLMessage The pointer to the SML message.
    *
    * @throws   SECSError::SML_right_brackets_error
    *           if a right angle bracket is placed before left bracket.
    *
    * @throws   SECSError::SML_brackets_number_error
    *           if the numbers of right and left angle brackets are not equal.
    *
    * @return   The pointer to the ending bracket symbol ">" or NULL if it is not
    *           in the SML message.
    * @comment  This function is helper function and tests angle brackets 
    *           accordance in the SML message. It does not erase any message symbol.
    */
    static const char* CSMLMsg::BracketsAccordance(const char* pSMLMessage)
        throw(SECSError::SML_error);

    /** private:  static
    * This function is helper function. It simplifies SML message text and 
    * tests its validity.
    *
    * @param    pszSMLMessageBodySource The pointer to the SML message.
    *
    * @param    vectorSMLDataItems A vector<char*> type structure to contain 
    *           the SML message lines.
    *
    * @throws   SECSError::SML_empty_error
    *           if a SML Message buffer is empty.
    *
    * @throws   SECSError::SML_is_comment_error
    *           if a SML Message buffer has only comment(s).
    *
    * @throws   SECSError::SML_message_end_error
    *           if the end symbol '.' is not found in the end of the SML 
    *           Message.
    *
    * @throws   SECSError::SML_wrong_message_error
    *           if the SML Message contains no space symbols or no comment 
    *           before stream field. Moreover the SML Message cannot have the 
    *           no space symbol except comment between function field and W-Bit 
    *           indicator 'W' symbol.
    *
    * @throws   SECSError::SML_right_brackets_error
    *           if a right angle bracket is placed before left bracket.
    *
    * @throws   SECSError::SML_brackets_number_error
    *           if the numbers of right and left angle brackets are not equal.
    */
    static void SimplifySML(const char* pszSMLMessageBodySource,
        VECTOR_SML_Lines& vectorSMLDataItems) throw(SECSError::SML_error);

    /** private:  static
    * This function is helper function, creates binary code for the SECS 
    * message Item and tests validity of SML message Item..
    *
    * @param    vectorSMLDataItems A vector<char*> type structure which 
    *           contains the SML message lines.
    *
    * @param    DItem The reference to CDataItem object to contain binary code 
    *           of the SECS message corresponding to SML message Item.
    *
    * @throws   SECSError::SML_list_count_error object
    *           if list type data item of SML Message has count parameter 
    *           which value is not equal to its elements count.

    * @throws   SECSError::SML_unknown_type_error
    *           if SEMI Format Code (data type) of Data Item type in SML 
    *           notation is not defined.
    *
    * @throws   SECSError::SML_item_count_error
    *           if the count parameter field in SML Message contains not 
    *           digital symbols.
    *
    * @throws   SECSError::SML_item_value_error
    *           if the Data Item type is different from 'L' (list), data buffer
    *           is empty, but count parameter value is greater than zero.
    *
    * @throws   SECSError::SML_convert_from_SECS_error
    *           if there is an error while creating CDataItem object.
    *
    * @throws   SECSError::SML_overflow_error
    *           if SML Message contains more than one list or item.
    */
    static void FillDataItem(VECTOR_SML_Lines& vectorSMLDataItems,
        CDataItem& DItem) throw(SECSError::SML_error);

    static void getSecsPrmList(const CDataItem* pDItem, int nL_Level, 
        std::string& sSML, int nLevelZoom);
};

#endif // !defined(AFX_SMLMSG_H__B498DDB2_39F0_4E1A_8CCB_80CD126AB7AA__INCLUDED_)
