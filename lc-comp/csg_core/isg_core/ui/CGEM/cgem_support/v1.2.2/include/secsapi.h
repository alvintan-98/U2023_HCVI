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
//                  
//  ---------------------------------------------------------------------------
//  $Revision:      4 $
//  $Date:          03.01.04 17:28 $
//  $Author:        Victor Dallakyan $
//  $Reason:        The methods CSECSMsg::DecodeAsString(), 
//                  CDataItem::ConvValuesToString(),
//                  CDataItem::ConvLValueToString(),
//                  CDataItem::ConvAValueToString(),
//                  CDataItem::ConvNoALValueToString(),
//                  CDataiTem::ConvertScalarValueToString(),
//                  CDataItem::GetCurDataPosition()
//                  are added.
//                  The function CSECSMsg::GetDataItem() is renamed as 
//                  FillDataItem and throws the exception 
//                  SECSError::no_data_item in case that the SECS Message does 
//                  not have a Data. $
//
//  ---------------------------------------------------------------------------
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
//  $Workfile:      secsapi.h $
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
//  Description:    Defines the entry point for the DLL application.
//                  Defines the CSECSMsg and CDataItem classes.
//
//-----------------------------------------------------------------------------

#ifndef _SECSAPI_H
#define _SECSAPI_H


#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifdef WIN32
    #pragma warning (disable : 4290)
#endif

// The following ifdef block is the standard way of creating macros which make
// exporting from a DLL simpler. All files within this DLL are compiled with 
// the SECSAPI_EXPORTS symbol defined on the command line. this symbol should
// not be defined on any project that uses this DLL. This way any other project
// whose source files include this file see SECSAPI_API functions as being 
// imported from a DLL, whereas this DLL sees symbols defined with this macro
// as being exported.

#ifdef  WIN32
    #ifdef SECSAPI_EXPORTS
    #define SECSAPI_API __declspec(dllexport)
    #else
    #define SECSAPI_API __declspec(dllimport)
    #endif
#else
    #define SECSAPI_API 
#endif

#include "strMisc.h"


#define MSGLENGTH_BYTES     4
#define MSGHEADER_BYTES     10
#define MSGSYSTEM_BYTES     4   

#define DATAITEM_BUF_MIN_SIZE   64

typedef unsigned char       BYTE;
typedef long                LONG;

typedef unsigned int        SECS_MSGID;

typedef unsigned int        SECS_TICKET;
typedef unsigned int        SECS_LENGTH;
typedef unsigned int        SECS_SIZE;
typedef int                 SECS_COUNT;
typedef int                 SECS_ERROR;

typedef unsigned int        SECS_VARID;
typedef unsigned int        SECS_DATAID;

typedef unsigned int        SECS_ALID;
typedef unsigned char       SECS_ALCD;

typedef unsigned int        SECS_CEID;
typedef unsigned int        SECS_RPTID;

typedef unsigned char       SECS_BIT;
typedef char                SECS_CHAR;
typedef unsigned char       SECS_BYTE;
typedef unsigned short      SECS_WORD;
typedef unsigned int        SECS_DWORD;

typedef SECS_BYTE*          SECS_POSITION;

typedef unsigned char       SECS_B;
typedef bool                SECS_BOOL;
typedef std::string         SECS_A;
typedef std::wstring        SECS_J;

#ifdef  WIN32
    typedef __int64         SECS_I8;
#else
    typedef long long       SECS_I8;
#endif
typedef char                SECS_I1;
typedef short               SECS_I2;
typedef int                 SECS_I4;

typedef double              SECS_F8;
typedef float               SECS_F4;

#ifdef  WIN32
    typedef unsigned __int64    SECS_U8;
#else
    typedef unsigned long long  SECS_U8;
#endif
typedef unsigned char       SECS_U1;
typedef unsigned short      SECS_U2;
typedef unsigned int        SECS_U4;

//  SEMI Item Format Codes
/**
* Enumeration, which used to indicate the SEMI Item Format Codes.
*/
enum eSEMISecsType {SEMI_L          = 000,
                    SEMI_B          = 010,
                    SEMI_BOOL       = 011,
                    SEMI_A          = 020,
                    SEMI_J          = 021,
                    SEMI_I8         = 030,
                    SEMI_I1         = 031,
                    SEMI_I2         = 032,
                    SEMI_I4         = 034,
                    SEMI_F8         = 040,
                    SEMI_F4         = 044,
                    SEMI_U8         = 050,
                    SEMI_U1         = 051,
                    SEMI_U2         = 052,
                    SEMI_U4         = 054,
                    SEMI_UNKNOWN    = 071
                    };

//  SEMI Group Formats (Types) 
/**
* Enumeration, which used to indicate the SEMI Item Format Codes.
* SEMI E5: The notation "3()" indicates any of the signed integer
*          formats (030, 031, 032, 034). The notation "3()" are called 
*          Group Format or Group Type.
*/
enum eSEMIGroupType {SEMI_GL        = 00,
                     SEMI_GB        = 01,       // 1()
                     SEMI_GA        = 02,       // 2()
                     SEMI_GI        = 03,       // 3()
                     SEMI_GF        = 04,       // 4()
                     SEMI_GU        = 05,       // 5()
                    };

//  Error codes  
/**
* Enumeration, which used to indicate the Error codes into SECS message 
* structure.
*/
enum eSECSError     {SECS_GOOD       =  0,       // No error
                     SECS_ERRDI      = -1,       // Data Item Error
                     SECS_ERRSS      = -2,       // SECS Size Error
                     SECS_ERRAS      = -3,       // Array Size Error
                     SECS_ERRTY      = -4,       // Data Item Type Error
                     SECS_ERRCV      = -5        // Data Conversion Error
};


namespace SECSError
{

/**
* Exception classes hierarchy base class.
*/
class  SECS_error
{
protected:
    int m_nErrorPosition;
public:
    SECS_error(int nErrorPosition = 0)
    {   m_nErrorPosition = nErrorPosition;
    };
    const char* ExBaseDescription(void)
    {
        static std::string strError;
        if (m_nErrorPosition)
        {
            format(strError, "*** SECS Message error (P%d) :", 
                            m_nErrorPosition);
            return strError.c_str();
        }
        else
            return "*** SECS Message error : ";
    }
    virtual const char* ExDescription(void)
    { return " structure or logical error.";
    };
};

/**
* Message Item Error exception base class.
*/
    class  illegal_data_item_error : public SECS_error
    {
    public:
        illegal_data_item_error(int nErrorPosition = 0) : 
          SECS_error(nErrorPosition)
          {};
        virtual const char* ExDescription()
        { return " illegal data item.";
        };
    };

/**
* A no_data_item object represents an exception condition related to an 
* SECS Message reading operation.
* A no_data_item object is thrown if SECS Message does not have 
* the Data Item in the current position. 
*
* The no_data_item class includes a public member that indicates 
* the cause of the exception. 
*/
    class  no_data_item          :public illegal_data_item_error
    {
    public:
        no_data_item(int nErrorPosition=0) : 
          illegal_data_item_error(nErrorPosition) {};
        virtual const char* ExDescription()
        { return " Message does not have the Data Item in current position.";
        };
    };


// Data Item type (format) error exception class 
// (Data Item values have unknown type).
/**
* A unknown_type_error object represents an exception condition related to an 
* SECS Message reading operation.
* A unknown_type_error object is thrown if Data Item values have unknown type. 
*
* The unknown_type_error class includes a public member that indicates 
* the cause of the exception. 
*/

    class  unknown_type_error    :public illegal_data_item_error
    {
    public:
        unknown_type_error(int nErrorPosition=0) : 
          illegal_data_item_error(nErrorPosition) {};
        virtual const char* ExDescription()
        { return " unknown type error.";
        };
    };

// Data Item type (format) error exception class. Data Item values have 
// different type than it uses.
// (Data Item values have different type).
//
/**
* A different_types_error object represents an exception condition related to
* a comparison operation of the SECS Message Data Items.
* A different_types_error object is thrown if Data Item values have 
* different type than it uses.
*
* The different_types_error class includes a public member that indicates 
* the cause of the exception. 
*/

    class  different_types_error :public illegal_data_item_error
    {
    public:
        different_types_error(int nErrorPosition=0) : 
        illegal_data_item_error(nErrorPosition)
        {};
        virtual const char* ExDescription()
        { return " different type error.";
        };
    };
        
// Data Item Count Parameter error exception class. 
// Compared Data Items have unequal count parameters. 
/**
* A unequal_counts_error object represents an exception condition related to a
* comparison operation of the SECS Message Data Items.
* A unequal_counts_error object is thrown if Compared Data Items have 
* unequal count parameters.
*
* The unequal_counts_error class includes a public member that indicates 
* the cause of the exception. 
*/

    class  unequal_counts_error  :public illegal_data_item_error
    {
    public:
        unequal_counts_error(int nErrorPosition=0) : 
          illegal_data_item_error(nErrorPosition)
          {};
        virtual const char* ExDescription()
        { return " Compared Data Items have unequal count parameters.";
        };
    };
        

// Data Item comparison error exception class. 
// At the least one of the count parameters in compared Data Items
// is greater than one.
// (Data Item values are arrays and they are incomparable).
/**
* A array_incomparableness_error object represents an exception condition 
* related to a comparison operation of the SECS Message Data Items.
* A array_incomparableness_error object is thrown 
* if at the least one of the count parameters in compared Data Items
* is greater than one.
*
* The array_incomparableness_error class includes a public member 
* that indicates the cause of the exception. 
*/
    class  array_incomparableness_error  :public illegal_data_item_error
    {
    public:
        array_incomparableness_error(int nErrorPosition=0) : 
          illegal_data_item_error(nErrorPosition)
          {};
        virtual const char* ExDescription()
        { return " Compared Data Items are arrays and they are incomparable.";
        };
    };
        

// Data Item Header length bytes count error exception class. 
// Data Item Header length bytes count can be equal to zero.
// (Item Header Length Bytes Count error (Format error)).
/**
* A length_bytes_count_error object represents an exception condition 
* related to a getting Length Bytes count of the SECS Message Data Items.
* A length_bytes_count_error object is thrown 
* if length bytes count is equal to zero.
*
* The length_bytes_count_error class includes a public member 
* that indicates the cause of the exception. 
*/
    class  length_bytes_count_error  :public illegal_data_item_error
    {
    public:
        length_bytes_count_error(int nErrorPosition = 0) : 
          illegal_data_item_error(nErrorPosition)
          {};
        virtual const char* ExDescription()
        { return " length bytes count is equal to zero.";
        };
    };

// Data Item list count error exception class. 
// List type Data Item count is greater than the number of its items.
/**
* A list_count_error object represents an exception condition 
* related to a getting of the SECS Message Data Items.
* A list_count_error object is thrown 
* if List type Data Item count parameter value is greater than the 
* number of its items.
*
* The list_count_error class includes a public member 
* that indicates the cause of the exception. 
*/
    class  list_count_error          :public illegal_data_item_error
    {
    public:
        list_count_error(int nErrorPosition=0) : 
          illegal_data_item_error(nErrorPosition)
          {};
        virtual const char* ExDescription()
        { return " List count is greater than the number of its items";
        };
    };

// SECS Message Data Item overflow error exception class. 
// SECS Message contains more than one list or item.
/**
* A message_overflow_error object represents an exception condition 
* related to a getting of the SECS Message.
* A message_overflow_error object is thrown 
* if SECS Message is read, but message available length is great than zero.
*
* The message_overflow_error class includes a public member 
* that indicates the cause of the exception. 
*/
    class  message_overflow_error    :public illegal_data_item_error
    {
    public:
        message_overflow_error(int nErrorPosition=0) : 
          illegal_data_item_error(nErrorPosition) {};
        virtual const char* ExDescription()
        { return " Message contains more than one list or item";
        };
    };

// Data Item Header length bytes count error exception class. 
// Current available Data Item Text buffer length is less than the value
// to add to CDataItem object 
// (SECS_ERRSS - SECS Size Error).
/**
* A SECS_size_error object represents an exception condition 
* related to a setting of the SECS Message.
* A SECS_size_error object is thrown 
* if available size of Data Item Body is not enough.
*
* The SECS_size_error class includes a public member 
* that indicates the cause of the exception. 
*/
    class  SECS_size_error       :public SECS_error
    {
    public:
        SECS_size_error(int nErrorPosition=0) : 
          SECS_error(nErrorPosition) {};
        virtual const char* ExDescription()
        { return " available Data Item Text buffer is too small.";
        };
    };

// SECS Message buffer length bytes count error exception class. 
// SECS Message buffer is empty or its length is less than enough value
// (SECS_ERRSS - empty_message_error).
/**
* A empty_message_error object represents an exception condition 
* related to a creating of the SECS Message.
* A empty_message_error object is thrown 
* if SECS Message buffer is empty or its length is less than enough value.
*
* The empty_message_error class includes a public member 
* that indicates the cause of the exception. 
*/
    class  empty_message_error   :public SECS_error
    {
    public:
        empty_message_error(int nErrorPosition=0) : 
          SECS_error(nErrorPosition) {};
        virtual const char* ExDescription()
        { return " Message buffer is empty or"
                 " its length is less than enough value.";
        };
    };

// SECS Message Header Stream error exception class. 
// SECS Message Header Stream value is greater than 127.
/**
* A stream_error object represents an exception condition 
* related to a reading of the SECS Message.
* A stream_error object is thrown 
* if SECS Message Header Stream value is greater than 127.
*
* The stream_error class includes a public member 
* that indicates the cause of the exception. 
*/
    class  stream_error           :public SECS_error
    {
    public:
        stream_error(int nErrorPosition=0) : 
          SECS_error(nErrorPosition) {};
        virtual const char* ExDescription()
        { return " Stream value is greater than 127.";
        };
    };

// SECS Message Header Function error exception class. 
// SECS Message Header Function value is greater than 255.
/**
* A function_error object represents an exception condition 
* related to a reading of the SECS Message.
* A function_error object is thrown 
* if SECS Message Header Function value is greater than 255.
*
* The function_error class includes a public member 
* that indicates the cause of the exception. 
*/
    class  function_error         :public SECS_error
    {
    public:
        function_error(int nErrorPosition=0) : 
          SECS_error(nErrorPosition) {};
        virtual const char* ExDescription()
        { return " Function value is greater than 255.";
        };
    };

// SECS Message invalid error exception class. 
// SECS Message buffer length is less than enough value 
// (MSGLENGTH_BYTES + MSGHEADER_BYTES).
/**
* A invalid_message_error object represents an exception condition 
* related to a reading of the SECS Message.
* A invalid_message_error object is thrown 
* if the SECS Message buffer length is less than the count of bytes for the 
* message length and message header.
*
* The invalid_message_error class includes a public member 
* that indicates the cause of the exception. 
*/
    class  invalid_message_error  :public SECS_error
    {
    public:
        invalid_message_error(int nErrorPosition=0) : 
          SECS_error(nErrorPosition) {};
        virtual const char* ExDescription()
        { return " SECS Message: invalid message error.";
        };
    };

// SECS Message buffer access error exception class. 
// SECS Message buffer access error.
// The access is denied to pointed memory position.
/**
* A buffer_access_error object represents an exception condition 
* related to an access to SECS Message buffer memory..
* A buffer_access_error object is thrown 
* if the access to pointed memory position is denied .
*
* The buffer_access_error class includes a public member 
* that indicates the cause of the exception. 
*/
    class  buffer_access_error    :public SECS_error
    {
    public:
        buffer_access_error(int nErrorPosition=0) : 
          SECS_error(nErrorPosition) {};
        virtual const char* ExDescription()
        { return " SECS Message: buffer access error.";
        };
    };


///////////////////////////////////////////////////////////////////////////////
//  SML_error class 
    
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
    const char* ExBaseDescription(void)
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
    virtual const char* ExDescription(void)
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
    class SML_empty_error           :public SML_error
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
    class  SML_is_comment_error      :public SML_error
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
    class  SML_comment_error         :public SML_error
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
    class  SML_right_brackets_error  :public SML_error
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
    class  SML_brackets_number_error :public SML_error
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
    class  SML_wrong_message_error    :public SML_error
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
    class  SML_message_end_error      :public SML_error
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
    class  SML_stream_error           :public SML_error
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
    class  SML_function_error         :public SML_error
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
    class  SML_secondary_Wbit_error   :public SML_error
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
    class  SML_unknown_type_error     :public SML_error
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
    class  SML_list_count_error       :public SML_error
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
    class  SML_item_count_error       :public SML_error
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
    class  SML_overflow_error         :public SML_error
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
    class  SML_item_value_error       :public SML_error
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
    class  SML_convert_from_SECS_error:public SML_error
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
    class  SML_convert_to_SECS_error  :public SML_error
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

////////////////////////////////////////////////////////////////////////////////
class CDataItem;

// This class is exported from the secslib.dll
class SECSAPI_API CSECSMsg
{
public:
// Constructors
    
/**
* CSECSMsg object copy constructor. It initializes a new CSECSMsg object.
*
* @param aCSECSMsg An existing CSECSMsg object to be copied into this 
* CSECSMsg object.
*/
    CSECSMsg    (const CSECSMsg& aCSECSMsg);
    
/**
* CSECSMsg object constructor. It initializes a new CSECSMsg object.
*
* @param pSECSMsg The pointer to an existing CSECSMsg object.
*
* @throws SECSError::empty_message_error 
* in case that the pointer to the existing CSECSMsg object is equal
* to NULL.
*/
    CSECSMsg    (CSECSMsg* pSECSMsg)
            throw(SECSError::empty_message_error);

/**
* CSECSMsg object constructor. It initializes a new CSECSMsg object, which is
* used to send SECS message.
*
* @param aStream A Message stream number.
*
* @param aFunction A Message function number.
*
* @param aWBit A Message W-Bit value.
*
* @param pSendingMesgBuffer The pointer to Sending message buffer.
*
* @param lMsgMaxLength A maximum length of the buffer, which contains the 
* Message.
*
* @param pSendingMesgBuffer The pointer to Sending message buffer.
*
* @throws SECSError::empty_message_error
* in case that the given message buffer length is less than the count 
* of bytes for SECS Message Length bytes and SECS message header.
*
* @comment  Method constructs a CSECSMsg object in the given message sending 
*           buffer.
*           In case that the given message buffer length is less than the count
*           of bytes for SECS Message Length bytes and SECS message header the 
*           exception SECSError::empty_message_error is thrown.
*/
    CSECSMsg    (SECS_BYTE aStream, SECS_BYTE aFunction, SECS_BIT aWBit,
                 SECS_BYTE* pSendingMesgBuffer, SECS_LENGTH lMsgLength)
            throw(SECSError::empty_message_error);

/**
* CSECSMsg object constructor which is used to process received SECS message.
*
* @param pReceivedBuffer Received Buffer address.
*
* @param lMsgMaxLength A maximum length of the buffer, which contains the 
* Message.
*
* @throws SECSError::empty_message_error 
* if the given message buffer maximum available length 
* is less than the count of bytes for SECS Message Length bytes 
* and SECS message header.
*
* @throws SECSError::invalid_message_error 
* if the message length by LTH Field before message header buffer is less 
* than the count of bytes for SECS Message Length bytes and SECS message 
* header.
*/
    CSECSMsg    (SECS_BYTE* pReceivedBuffer, SECS_LENGTH lMsgMaxLength)
            throw(SECSError::empty_message_error,
                  SECSError::invalid_message_error);

/**
* CSECSMsg object destructor.
*/
    ~CSECSMsg   (void);

private:

/**
* Pointer to Message Buffer.
*/
    SECS_BYTE*  pBuffer;

/**
* Max Available Buffer Length
*/
    SECS_LENGTH nBufferMaxLength;

/**
* Message Buffer Length
*/
    SECS_LENGTH nBufferLength;

/**
* Pointer to Header of Message
*/
    SECS_BYTE*  pHeader;

/**
* Pointer to Message Text Buffer
*/
    SECS_BYTE*  pTextBuffer;

/**
* Text Message Buffer Length
*/
    SECS_LENGTH nTextLength;

/**
* The boolean flag which specifies memory allocation for Message buffer.
* It has true value if the Message Buffer was allocated due to creation of 
* this CSECSMsg object.
*/
    bool            bAllocBuffer;

/**
* The pointer to (main and single complex) Data Item of SECS Message.
*/
    CDataItem*      pDataItem;

public:

    // Attributes & Operations
    
/**
* This function sets Message Length and specifies the number of bytes in the 
* Message Header plus the Message Text. Message Length is transmitted most
* significant byte first and least significant byte last.
*
* @throws SECSError::buffer_access_error
* in case that the SECS Message buffer occupies the memory with
* denied access.
*/
    void            SetMSGLengthField   (void)
            throw(SECSError::buffer_access_error);

/**
* This function gets and returns the pointer to Message Buffer.
*
* @return The pointer to Message Buffer.
*/
    SECS_BYTE*      GetBuffer       (void) const;

/**
* This function gets and returns the allocated memory size of the Message Buffer.
*
* @return The allocated memory size of the Message Buffer.
*/
    SECS_LENGTH GetBufferMaxLength(void) const;

/**
* This function gets and returns the length of the Message Buffer. The length
* is defined by LTH Length Bytes field value and the size of this field
* (MSGLENGTH_BYTES)
*
* @throws SECSError::buffer_access_error 
* in case that the SECS Message buffer occupies the memory with 
* denied access.
*
* @return The Message length plus the length of the LTH field.
*/
    SECS_LENGTH GetLength       (void) const
        throw(SECSError::buffer_access_error);
/**
* This static function gets and returns the length of the Message Buffer.
* The length is defined by LTH Length Bytes field value and the size of 
* this field (MSGLENGTH_BYTES)
*
* @throws SECSError::buffer_access_error
* in case that the access is denied to pointed memory position for
* SECS Message buffer.
*
* @return The Message length plus the length of the LTH field.
*/
    static SECS_LENGTH GetLength(SECS_POSITION p_Buffer)
                throw(SECSError::buffer_access_error);

//  Message Header

/**
* This function gets and returns the pointer to the SECS Message Header
*
* @return The pointer to Message Header.
*/
    SECS_BYTE*  GetHeader       (void) const;

/**
* This function gets and returns the R-Bit value, which embedded in the 
* Device ID field of the SECS Message Header and defines the direction of the
* message (0 - host to equipment; 1 - equipment to host).
*
* @return The R-Bit value.
*/
    SECS_BIT    GetRBit         (void) const;   // Get R-Bit value 

/**
* This function gets and returns the Device ID value, which indicates the 
* source or destination of a message.
*
* @return The DeviceId (witout R-Bit).
*/
    SECS_WORD   GetDeviceId     (void) const;

/**
* This function gets and returns the W-Bit value, which embedded in the 
* Stream field and identifies whether a reply is expected. If W-Bit is "1"
* a reply is expected. If W-Bit is "0" no reply is expected.
*
* @return The W-Bit value.
*/
    SECS_BIT    GetWBit         (void) const;

/**
* This static function gets and returns the W-Bit value, which embedded in the 
* SECS Message Stream field and identifies whether a reply is expected. 
* If W-Bit is "1" a reply is expected. If W-Bit is "0" no reply is expected.
*
* @param p_Buffer A pointer to the SECS Message buffer, which is begun with
* SECS Message length bytes. 
*
* @return The W-Bit value.
*/
    static SECS_BIT  GetWBit    (SECS_POSITION p_Buffer);

/**
* This function gets and returns the SECS Message Stream value.
*
* @return The Stream number.
*/
    SECS_BYTE   GetStream       (void) const;
    
/**
* This static function gets and returns the SECS Message Stream value.
*
* @param p_Buffer A pointer to the SECS Message buffer, which is begun with
* SECS Message length bytes. 
*
* @return The Stream number.
*/
    static SECS_BYTE   GetStream    (SECS_POSITION p_Buffer);

/**
* This function gets and returns the SECS Message Function value.
*
* @return The Function number.
*/
    SECS_BYTE   GetFunction     (void) const;

/**
* This static function gets and returns the SECS Message Function value.
*
* @param p_Buffer A pointer to the SECS Message buffer, which is begun with
* SECS Message length bytes. 
*
* @return The Function number.
*/
    static SECS_BYTE   GetFunction     (SECS_POSITION p_Buffer);

/**
* This function gets and returns the Message PType (Presentation Type) value
* from HSMS Message Header. 
* Only PType = 0 is defined by HSMS to infer SECS-II message encoding.
*
* @return The PType byte value.
*/
    SECS_BYTE   GetPType        (void) const;

/**
* This function gets and returns the SECS Message SType (Session Type) value
* from HSMS Message Header. SType whether message is an HSMS Data
* Message (value = 0) or one of the HSMS Control messages (other).
*
* @return The SType byte value.
*/
    SECS_BYTE   GetSType        (void) const;

/**
* This function gets and returns the SECS Message System Bytes value as 
* unsigned integer from last four bytes of the SECS-II message Header.
*
* @return The Message System Bytes value as unsigned integer.
*/
    SECS_DWORD  GetSystemBytes  (void) const;

/**
* This function gets and returns the SECS Message Ticket value  
*
* @return The Message Ticket value as unsigned integer.
*/
    SECS_TICKET GetTicket       (void) const;

/**
* This function gets and returns the SECS Message Ticket value  
*
* @param p_Buffer A pointer to the SECS Message buffer, which is begun with
* SECS Message length bytes. 
*
* @return The Message Ticket value as unsigned integer.
*/
    static SECS_TICKET GetTicket(const SECS_POSITION p_Buffer);

/**
* This function gets and returns the SECS Message ID value.
*
* @return The Message ID value as unsigned integer.
*/    
    SECS_MSGID CSECSMsg::GetMsgId() const;

/**
* This function gets and returns the SECS Message ID value.
*
* @param p_Buffer A pointer to the SECS Message buffer, which is begun with
* SECS Message length bytes. 
*
* @return The Message ID value as unsigned integer.
*/    
    static SECS_MSGID GetMsgId(const SECS_POSITION p_Buffer);


/**
* This function gets and returns the pointer to SECS Message Text buffer
*
* @return The pointer to Message Item buffer.
*/
    SECS_BYTE*  GetTextBuffer   (void) const;

/**
* This function gets and returns the SECS Message Text buffer Length
*
* @return The Message Item length.
*/
    SECS_LENGTH GetTextLength   (void) const;


/**
* This function sets in the W-Bit value into the SECS Message Header
*
* @param aWBit. The W-Bit value to set in Message Header.
*/
    void    SetWBit         (SECS_BIT   aWBit);

/**
* This function sets in the Stream value into the SECS Message Header
*
* @param aStream. A Stream number
*/
    void    SetStream       (SECS_BYTE  aStream);

/**
* This function sets in the Function value into the SECS Message Header.
*
* @param aFunction. A Function number.
*/
    void    SetFunction     (SECS_BYTE  aFunction);

/**
* This function sets in the PType and SType values into the SECS Message 
* Header.
*
* @param PType. A PType value.
*
* @param SType. A SType value.
*/
    void    SetPSType       (SECS_BYTE PType, SECS_BYTE SType);
    
/**
* This function sets in the Ticket value into the SECS Message Header.
*
* @param uiTicket. A Ticket value.
*/
    void    SetTicket(const SECS_TICKET uiTicket);

/**
* This function prepares the SECS Message Header and Item to reply
* message.
*/
    void    PrepareResponseBuffer   (void);

/**
* This function prepares the transaction abort
*/
    void    PrepareTransactionAbort (void);

/**
* The assignment (=) operator reinitializes an existing CSECSMsg object 
* with new data.
*
* @param aCSECSMsg. An existing CSECSMsg object to be assigned into this 
* CSECSMsg object.
*
* @return The reference to this CSECSMsg object.
*/
    CSECSMsg& operator=(const CSECSMsg& aCSECSMsg);

public:


/**
* This method gets current Data Item of the Message.
*
* @return The size of the Data Item.
*/
    SECS_SIZE GetCurDataItem(CDataItem* paDataItem) const
            throw(SECSError::no_data_item);

/**
* This method gets (first) Data Item type of the Message.
*
* @return SEMI SECS type of the first Data value.
*/
    eSEMISecsType   GetDataType         (void) const;

/**
* This method gets Data Item Count parameter indicates the number of 
* elements into first Data Item.
*
* @return The count of elements in first Data Item of the message.
*/
    SECS_COUNT      GetDataCount        (void) const;

/**
* This method gets SEMI type of the current Data Item.
*
* @return SEMI type of data in current Data Item of the message.
*/
    eSEMISecsType   GetCurDataType      (void) const;

/**
* This method gets SEMI Format of the current Data Item.
*
* @return SEMI Format of data in current Data Item of the message..
*/
    SECS_BYTE       GetCurDataFormat    (void) const;

/**
* This method gets count of elements in the current Data Item.
*
* @return count of elements in current Data Item of the message.
*/
    SECS_COUNT      GetCurDataCount     (void) const;

/**
* This method gets SEMI type of the next Data Item.
*
* @return SEMI type of data in current Data Item of the message.
*/
    eSEMISecsType   GetNextDataType     (void) const;

/**
* This method gets SEMI Format of the next Data Item. 
*
* @return SEMI Format of data in next Data Item of the message.
*/
    SECS_BYTE       GetNextDataFormat   (void) const;
    
/**
* This method gets count of elements in the next Data Item 
*
* @return count of elements in next Data Item of the message.
*/  
    SECS_COUNT      GetNextDataCount    (void) const;

    
private:

/**
* This method updates parameters of CSECSMsg object
*
*/
    void        UpdateSetParameters (void);

public:
/**
* This method sets SECS_BYTE type value by the pointer to a memory byte.
*
* @param pMemoryByte The pointer to memory position to obtain access.
*
* @param ByteValue A setting value.
*
* @throws SECSError::buffer_access_error
* in case that the access is denied to pointed memory position.
*/
    static void   SetMemValue(const SECS_POSITION pMemoryByte,
                             SECS_BYTE ByteValue)
                throw(SECSError::buffer_access_error);

/**
* This method gets SECS_BYTE type value by the pointer to a memory byte.
*
* @param pMemoryByte The pointer to memory position to obtain access.
*
* @throws SECSError::buffer_access_error
* in case that the access is denied to pointed memory position.

* @return  A value of the pointed memory byte.
*/
    static SECS_BYTE   GetMemValue(const SECS_POSITION pMemoryByte)
                        throw(SECSError::buffer_access_error);

public:
    // Add Data Item

/**
* This method adds Data Item as CDataItem object to CSECSMsg object.
*
* @param paDataItem. A pointer to the CDataItem object which is added to 
* this CSECSMsg object.
*
* @return Status of adding a Data Item or an error code.
*/
    SECS_ERROR  AddDataItem         (const CDataItem* paDataItem);

/**
* This method adds the first data value(s) to CSECSMsg object.
*
* @param SEMISecsType The SEMI Type of adding data value(s).
* 
* @param pData The pointer to buffer of Data Item value(s).
* 
* @param lCount The count of adding values.
*
* @return status of adding data values or an error code.
*/  
    SECS_COUNT  AddDataItem         (eSEMISecsType SEMISecsType, 
                                     const void* pData, SECS_COUNT lCount);

/**
* This method adds the first data value(s) to CSECSMsg object.
*
* @param SEMISecsType The SEMI Type of adding data value(s).
* 
* @param pData The pointer to buffer of Data Item value(s).
* 
*.@param lCount The count of adding values.
*
* @return status of adding data values or an error code
*/  
    SECS_COUNT  AddFirstDataItem    (eSEMISecsType SEMISecsType,
                                     const void* pData, SECS_COUNT lCount);

/**
* This method adds the next data value(s) to CSECSMsg object
*
* @param SEMISecsType The SEMI Type of adding data value(s).
* 
* @param pData The pointer to buffer of Data Item value(s).
* 
* @param lCount The count of adding values
*
* @return status of adding data value(s) or an error code
*/
    SECS_COUNT  AddNextDataItem     (eSEMISecsType SEMISecsType,
                                     const void* pData, SECS_COUNT lCount);

public: 
    // Get Data Item or data values from Message Item Body

/**
* This method fills (gets) Data Item from current position of this 
* SECS message CSECSMsg object.
*
* @param pDataItem The pointer to CDataItem object to get the current Data
* Item value.
*
* @throws SECSError::no_data_item
* in case that the SECS Message does not have a Data Item in current
* position.
*
* @return the actual size (count of bytes) for this Data Items
*/ 
    SECS_SIZE  FillDataItem     (CDataItem* pDataItem)  const        
                    throw(SECSError::no_data_item);

/**
* This method gets data values of the first Data Item from this SECS message
* CSECSMsg object.
*
* @param SEMISecsType The SEMI Type of data value(s).
* 
* @param pData The pointer to buffer for Data Item value(s).
* 
* @return the count parameter of the first Data Item or an error code.
*/
    SECS_COUNT  GetDataItemValue    (eSEMISecsType pSEMISecsType,
                                     void* pData=NULL);

/**
* This method gets data values of the first Data Item from this SECS message
* CSECSMsg object.
*
* @param SEMISecsType The SEMI Type of data value(s).
* 
* @param pData The pointer to buffer for Data Item value(s).
* 
* @return the count parameter of the first Data Item or an error code.
*/
    SECS_COUNT  GetDataItemFirstValue   (eSEMISecsType pSEMISecsType, 
                                         void* pData=NULL);

/**
* This method gets data values of the next Data Item from this SECS message
* CSECSMsg object.
*
* @param SEMISecsType The SEMI Type of data value(s).
* 
* @param pData The pointer to buffer for Data Item value(s).
* 
* @return the count parameter of the next Data Item or an error code.
*/
    SECS_COUNT  GetDataItemNextValue    (eSEMISecsType pSEMISecsType,
                                         void* pData=NULL);

/**
* This method decodes SECS message Data Item values of the current position 
* and represents values in text kind. Array digital values separate with help
* of the delimiters, which default value is space symbol (' ').
*
* @param strValue The string for text representation of the Data Item values 
* in the SECS message current position.
* 
* @param pnType The pointer to buffer for Data Item value SEMI type..
* 
* @param pnCount The pointer to buffer for Data Item value count.
*
* @param cDelimiter The delimiter to separate the array data values.
*/
    void DecodeAsString(std::string& strValue,
                        eSEMISecsType* pnType,
                        SECS_COUNT* pnCount,
                        char cDelimiter = ' ');
    
/**
* This method implements a validity check of a (binary) Message as SECS Message.
*
* @param pReceivedBuffer A pointer to received message buffer.
* 
* @param lMsgMaxLength The length of the received message.
* 
* @throws SECSError::empty_message_error
* if the pointer to the message buffer is NULL or 
* if SECS Message buffer available length is less than the count of the bytes for
* the message length and message header.
*
* @throws SECSError::invalid_message_error 
* if the SECS Message buffer length is less than the count of bytes for the 
* message length and message header.
*
* @throws SECSError::unknown_type_error
* if SEMI Format Code (data type) of Data Item is not defined.
*
* @throws SECSError::list_count_error
* if list does not have all its elements or they are not read successfully.
*
* @throws SECSError::message_overflow_error
* if SECS Message is read, but message available length is great than zero.
*
* @return the true if the tested message is correct SECS Message. 
* Otherwise function returns false.
*/
    static bool ValidityMsg(SECS_BYTE* pReceivedBuffer,
                            SECS_LENGTH lMsgMaxLength)
                throw(SECSError::empty_message_error,
                      SECSError::invalid_message_error,
                      SECSError::unknown_type_error,
                      SECSError::list_count_error,
                      SECSError::message_overflow_error);

/**
* This method tests a list type CDataItem object
* for the existing and readable of all its elements.
*
* @param pDItem The pointer to a buffer for tested Data Item.
* 
* @throws SECSError::unknown_type_error
* if SEMI Format Code (data type) of Data Item is not defined.
*
* @return the true if the tested data item is correct 
* (if list has all its elements and they are readable).
* Otherwise function returns false.
*/
    static bool IsListFilled(CDataItem* pDItem)
            throw(SECSError::unknown_type_error);
    
/**
* This method implements a validity check of a data item in the SECS Message.
*
* @param pDItem The pointer to buffer for Data Item in SECS message.
*
* @param nType SEMI Type of Data Item Value.
* 
* @return the true if the tested data item is correct.
* Otherwise function returns false.
*/
    static bool Validity_NoL(CDataItem* pDItem,
                             eSEMISecsType nType);

};



class SECSAPI_API CDataItem
{
private:

/**
* Pointer to Begin of the Data Item Buffer
*/
    SECS_BYTE*      pDataItemBuffer;

/**
* Data Item Buffer whole Length
*/
    SECS_LENGTH     nDataItemBufferLength;
    
/**
* The boolean flag which specifies memory allocation for Data Item buffer.
* It has true value if the Data Item Buffer was allocated due to creation of 
* this CDataItem object.
*/
    bool            bIsAllocBuffer;

/**
* Data Item Buffer Actual length
*/
    SECS_LENGTH     nBufferActualLength;

/**
* The pointer to Current Position of the Data Item Buffer
*/
    //SECS_POSITION   pCurPos;
    mutable SECS_POSITION   pCurPos;

/**
* Available Message text length in Current Position
*/
    //SECS_LENGTH     lCurAvailableTextLen;
    mutable SECS_LENGTH     lCurAvailableTextLen;

/**
* The length of the latest written Data Item value(s).
*/
    SECS_LENGTH     nWrittenValueLength;

/**
* The length of the latest read Data Item value(s).
*/
    //SECS_LENGTH     nReadValueLength;
    mutable SECS_LENGTH     nReadValueLength;

public:

/**
* Constructs CDataItem object.
*/
    CDataItem   (void);
    
/**
*   CDataItem object copy constructor
*/
    CDataItem   (const CDataItem& aDataItem);

/**
*   CDataItem object constructor by given buffer
*/
    CDataItem   (SECS_BYTE* pBuffer, SECS_LENGTH lAvailableBufferLength);
    
/**
*   CDataItem object destructor
*/
    ~CDataItem  (void);

public:

/**
* This method sets current position of the Data Item pointer to begin.
* It is necessary to get value of the Data Item
*
*/
    void            SetBeginforGetValue (void) const;

/**
* This method sets current position of the Data Item pointer to begin.
* It is necessary to set value into the Data Item
*
*/
    void            SetBeginforSetValue (void);

private:

/**
* This method increases buffer size of this CDataItem object by given byte 
* count.
*
* @param nBytesCount The byte count to increase buffer size.
* 
* @return The true if the buffer size is increased successfully. 
* The false if the buffer size may not be increased or there are not enough
* free memory.
*/
    bool    IncreaseBuffer  (SECS_LENGTH nBytesCount = 
                                        DATAITEM_BUF_MIN_SIZE);

public:

/**
* This function gives the amount of storage, in bytes, associated with a SEMI 
* Data Type (Format).
*
* @param eSEMIType The SEMI Data Type (Format Code).
* 
* @return The SEMI SECS Data type size value of type SECS_SIZE.
*/
    static SECS_SIZE    GetSECSTypeSize (eSEMISecsType eSEMIType);


public:

/**
* This function gets buffer of the CDataItem object.
*
* @return The pointer to the buffer of this CDataItem object.
*/
    SECS_BYTE*      GetBuffer           (void) const;
    
/**
* This function gets length, in bytes, of the buffer of the CDataItem object.
*
* @return The allocated length of the buffer of this CDataItem object.
*/
    SECS_LENGTH     GetBufferLength     (void) const;
    
/**
* This function gets the begin position of Data Item Body in this 
* CDataItem object.
*
* @return The begin position of the Item Body.
*/
    SECS_POSITION   GetValuePosition    (void) const;
    
/**
* This function gets the actual length, in bytes, of the Data Item Body
* in this CDataItem object.
*
* @return The actual length of the Data Item Body.
*/
    SECS_LENGTH     GetActualLength     (void) const;
    
/**
* This function gets the length of the available space in the Item Body.
*
* @return The available space length of the Data Item Body.
*/
    SECS_LENGTH     GetAvailableLength  (void) const;
    
/**
* This function gets the length, in bytes,  of the List type Data Item 
* with all subitems.
*
* @return The length, in bytes,  of the List type Data Item.
*/
    SECS_LENGTH     GetListLength       (SECS_POSITION pBufPos) const;

public:

/**
* This function gets the SEMI Type (Format Code) of this Data Item 
*
* @return The SEMI Type (Format Code) of this Data Item.
*/
    eSEMISecsType   GetSECSType         (void) const;
    
/**
* This function gets the SEMI Type (Format Code) of this Data Item 
*
* @return The SEMI Type (Format Code) of this Data Item.
*/
    eSEMISecsType   GetDataType         (void) const;
    
/**
* This function gets the Length Bytes count of the Data Item.
*
* @return The Length Bytes count of the Data Item.
*/
    SECS_BYTE       GetLengthBytesCount (void) const;

public: 

/**
* This function determines whether the associated SEMI Data Type (Format Code)
* belongs to SEMI Group Type as well as is equal to SEMI Data Type 
* given as second argument.
*
* @param eSEMIType The SEMI Data Type (Format Code) for compare
*
* @param uGroupCode The SEMI Data Type (Format Code or Group Code)
*
* @return true if given SEMI Data Type Code, given as first argument, 
* belongs to SEMI SECS Group Code given as second argument, or if this code 
* is equal to SEMI Data Type Code, given as second argument.
* Otherwise function returns false.
*/
    static bool     IsDataTypeInGroup   (eSEMISecsType eSEMIType, 
                                         unsigned char uGroupCode);

/**
* This function tests a CDataItem object for the existing of next value.
*
* @return true if this CDataItem object has next value.
* otherwise, it is false. 
*/
    bool            IsNextValueExist    (void) const;
    
    bool  CDataItem::isEODI() const;
    
/**
* This function gets a Format Code of this Data Item
*
* @return   The Format Code of this Data Item
*/
    SECS_BYTE       GetFormat           (void) const;
    
/**
* This function gets bytes count of the Data Item Body (Value field) or the 
* count of elements in List type Data Item
* The Item length refers to the number of bytes following the item header, 
* called the Item Body (IB), which is the actual data of the Item. The Data 
* Item length refers only to the Item Body not including the Item Header.
* The length bytes refer to the number of elements in the list rather than 
* to the number of bytes. The list structure allows grouping Data Items of 
* related information which may have different formats into a useful structure.
*
* @return Number of bytes of Data Item Body or the count of elements 
* for List type Data Item
*/
    SECS_SIZE       GetValueBytesCount  (void) const;
    
/**
* This function gets Data Item Count parameter value.
*
* @return Data Item Count parameter
*/
    SECS_COUNT      GetCount            (void) const;
    
/**
* This function gets Data Item length, in bytes, including Data Item 
* Header and Body.
*
* @return Data Item Data Item length.
*/
    SECS_LENGTH     GetLength           (void) const;
    
/**
* This function tests a CDataItem object for the empty condition.
*
* @return The true if this CDataItem object is empty; otherwise, it is false.
*/  
    bool            IsEmpty             (void) const;


public:

/**
* This function gets Length, in bytes, of the Data Item Body (value field).
*
* @param nLB The number of the length bytes of Data Item Header.
*
* @param pPos The position of the length bytes in this Data Item Header.
*
* @return The length of the Data Item Body.
*/
    static SECS_LENGTH  GetDataValueLength(SECS_BYTE nLB,
                                           SECS_POSITION pPos);

/**
* This function gets the latest written bytes number during last data writing.
*
* @return The recent number of bytes, which were written into Data Item.
*/
    SECS_LENGTH     GetLatestWBytes     (void) const;

/**
* This function gets the latest read bytes number during last data reading.
*
* @return The recent number of bytes, which were read from Data Item.
*/
    SECS_LENGTH     GetLatestRBytes     (void) const;


public:

/**
* This function gets the current position of the internal pointer of the
* CDataItem object to get the data value from Data Item.
*
* @return The current position of the internal pointer of the CDataItem object.
*/
    SECS_POSITION   GetCurPosition(void) const;
    
/**
* This function gets the SEMI data type of the current Data Item 
*
* @return The SEMI data type
*/
    eSEMISecsType   GetCurDataType(void) const;

/**
* This function gets the SEMI Data Item Format byte of the current Data Item.
* 
* @return The value of the Data Item Header Format byte.
*/
    SECS_BYTE       GetCurDataFormat(void) const;
                            //throw SECSError::unknown_type_error();

/**
* This function gets Length Bytes count of the current Data Item Header.
* 
* @return The Length Bytes count of the current Data Item Header.
*/  
    SECS_BYTE       GetCurDataLBCount(void) const;

/**
* This function gets Count parameter value of the current Data Item Header.
* 
* @return The Data Item Count parameter value.
*/
    SECS_COUNT      GetCurDataCount(void) const;    
                            // - //throw SECSError::unknown_type_error();

/**
* This function gets Count parameter value of the current Data Item Header.
* 
* @return The Data Item Count parameter value.
*/  
    SECS_COUNT      GetCurCount(void) const;
                            // - //throw SECSError::unknown_type_error();

/**
* This function gets the length of the current Data Item Body. If Data Item is
* a List it returns the number of elements in list.
* 
* @return The length of the Data Item Body by Length bytes of the Data 
* Item Header.
*/  
    SECS_LENGTH      GetCurBytesCount(void) const;

/**
* This function gets the length of the current Data Item.
* If Data Item is a List it returns the count of elements in list.
* 
* @return The length of the Data Item.
*/
    SECS_LENGTH     GetCurDataLength(void) const;
                            //throw SECSError::unknown_type_error();

/**
* This function gets the current position of the data value(s) of the
* CDataItem object to get the data value(s) of the Data Item.
*
* @return The current position of the internal pointer of the data buffer 
* of the CDataItem object.
*/
    SECS_POSITION   GetCurDataPosition(void) const;

    
/**
* This function gets the Data type of the next (current) Data Item.
* 
* @return The SEMI data type.
*/
    eSEMISecsType   GetNextDataType     (void) const;
                            // - //throw SECSError::unknown_type_error();

/**
* This function gets the SEMI Data Item Format byte of the next (current)
* Data Item.
* 
* @return The value of the Data Item Header Format byte.
*/
    SECS_BYTE       GetNextDataFormat   (void) const;
                            //throw SECSError::unknown_type_error();
    
/**
* This function gets Length Bytes count of the next (current) Data Item Header.
* 
* @return The Length Bytes count of the next (current) Data Item Header.
*/
    SECS_BYTE       GetNextDataLBCount  (void) const;
    
/**
* This function gets Count parameter value of the next (current) Data Item 
* Header.
* 
* @return The value of the Data Item Count parameter .
*/
    SECS_COUNT      GetNextDataCount    (void) const;
                            //throw SECSError::unknown_type_error();

/**
* This function gets the length of the next (current) Data Item Body. 
* Moreover if Data Item is a List it returns the number of elements in list.
* 
* @return The length of the Data Item Body by Length bytes of the Data 
* Item Header.
*/  
    SECS_COUNT      GetNextBytesCount   (void) const;

/**
* This function gets Count parameter value of the next (current) Data Item
* Header.
* 
* @return The Data Item Count parameter value.
*/  
    SECS_COUNT      GetNextCount        (void) const;
                            //throw SECSError::unknown_type_error();

/**
* This function gets the length of the next (current) Data Item.
* If Data Item is a List it returns the count of elements in list.
* 
* @return The length of the Data Item.
*/  
    SECS_LENGTH     GetNextDataLength   (void) const;
                            //throw SECSError::unknown_type_error();

/**
* This function deletes given number of the first Data Items
*
* @param nDataItems The number of deleting Data Items from begin of the Data
* Item.
*
* @return The number of removed Data Items.
*/  
    SECS_COUNT      DeleteFirstDataItems(int nDataItems = 1);
    
private:

/**
* This function gets SEMI Data Item type by given position.
* The Data Type corresponds to Format Code (Bits 3 through 8 of the format byte 
* of the Data Item header.
*
* @param pPos The position of the Data Item.
*
* @return SEMI Data type (Format Code).
*/
    eSEMISecsType   GetPosDataType      (SECS_POSITION pPos) const;

/**
* This function gets Length Bytes count of the Data Item by given position.
*
* @param pPos The begin position of the Data Item.
*
* @throws SECSError::length_bytes_count_error 
* if Length Bytes count is not equal to 1,2 or 3.
*
* @return SEMI Data type (Format Code).
*/
    SECS_BYTE       GetPosDataLBCount   (SECS_POSITION pPos) const
                    throw(SECSError::length_bytes_count_error);


public:

/**
* This function assigns a new value to a CDataItem object.
*
* @param aDataItem An existing CDataItem object to be assigned into this 
* CDataItem object.
*
* @return The reference to this CDataItem object
*/
    CDataItem&      operator =      (const CDataItem& aDataItem);


// Comparison

/**
* This function is a comparison operator.
*
* @param aDataItem An existing CDataItem object to be compared with a 
* CDataItem object.
*
* @throws SECSError::different_types_error 
* if compared Data Items have different SEMI data types.
*
* @throws SECSError::unequal_counts_error 
* if compared Data Items have unequal count parameters.
*
* @return true, if the tested value of CDataItem object is equal to 
* value of this object, and false otherwise
*/
    bool            operator ==     (const CDataItem& aDataItem)
                throw(SECSError::different_types_error,
                      SECSError::unequal_counts_error);

/**
* This function is a comparison operator.
*
* @param aDataItem An existing CDataItem object to be compared with a 
* CDataItem object.
*
* @throws SECSError::different_types_error 
* if compared Data Items have different SEMI data types.
*
* @throws SECSError::unequal_counts_error
* if compared Data Items have unequal count parameters.
*
* @return true, if the tested value of CDataItem object is not equal
* to value of this object, and false otherwise
*/
    bool            operator !=     (const CDataItem& aDataItem)
                throw(SECSError::different_types_error,
                      SECSError::unequal_counts_error);

/**
* This function is a comparison operator.
*
* @param aDataItem An existing CDataItem object to be compared with a
* CDataItem object.
*
* @throws SECSError::different_types_error 
* if compared Data Items have different SEMI data types.
*
* @throws SECSError::unequal_counts_error
* if compared Data Items have unequal count parameters.
*
* @throws SECSError::array_incomparableness_error
* if compared Data Items have count parameters which are great than one.
*
* @return true, if the value of tested scalar CDataItem object is less
* than the value of this object, and false otherwise
*/
    bool            operator <      (const CDataItem& aDataItem)
                throw(SECSError::different_types_error,
                      SECSError::unequal_counts_error,
                      SECSError::array_incomparableness_error);
    
/**
* This function is a comparison operator.
*
* @param aDataItem An existing CDataItem object to be compared with a 
* CDataItem object.
*
* @throws SECSError::different_types_error 
* if compared Data Items have different SEMI data types.
*
* @throws SECSError::unequal_counts_error 
* if compared Data Items have unequal count parameters.
*
* @throws SECSError::array_incomparableness_error
* if compared Data Items have count parameters which are great than one.
*
* @return true, if the value of tested scalar CDataItem object is less
* than or equal to the value of this object, and false otherwise.
*/
    bool            operator <=     (const CDataItem& aDataItem)
                throw(SECSError::different_types_error,
                      SECSError::unequal_counts_error,
                      SECSError::array_incomparableness_error);
    
/**
* This function is a comparison operator.
*
* @param aDataItem An existing CDataItem object to be compared with a
* CDataItem object.
*
* @throws SECSError::different_types_error
* if compared Data Items have different SEMI data types.
*
* @throws SECSError::unequal_counts_error
* if compared Data Items have unequal count parameters.
*
* @throws SECSError::array_incomparableness_error
* if compared Data Items have count parameters which are great than one.
*
* @return true, if the value of tested scalar CDataItem object is greater
* than the value of this object, and false otherwise.
*/
    bool            operator >      (const CDataItem& aDataItem)
                throw(SECSError::different_types_error,
                      SECSError::unequal_counts_error,
                      SECSError::array_incomparableness_error);
    
/**
* This function is a comparison operator.
*
* @param aDataItem An existing CDataItem object to be compared with this 
* CDataItem object.
*
* @throws SECSError::different_types_error
* if compared Data Items have different SEMI data types.
*
* @throws SECSError::unequal_counts_error
* if compared Data Items have unequal count parameters.
*
* @throws SECSError::array_incomparableness_error
* if compared Data Items have count parameters which are great than one.
*
* @return true, if the value of tested scalar CDataItem object is greater
* than or equal to the value of this object, and false otherwise.
*/
    bool            operator >=     (const CDataItem& aDataItem)
                throw(SECSError::different_types_error,
                      SECSError::unequal_counts_error,
                      SECSError::array_incomparableness_error);


public:

/**
* This function attaches buffer to a Data Item object.
*
* @param pBuffer An pointer to the existing buffer.
*
* @param lAvailableBufferLength An available buffer length.
*/
    void            AttachBuffer    (SECS_BYTE* pBuffer, 
                                     SECS_LENGTH lAvailableBufferLength);
    
public:

/**
* This function gets values from first Data Item Body and place them in 
* the buffer.
*
* @param pSEMISecsType SEMI Data Type (Format Code).
*
* @param pValue A pointer to the buffer.
*
* @return The number of gotten values or error code.
*/
    SECS_COUNT      GetValue        (eSEMISecsType pSEMISecsType, 
                                     void* pValue = NULL);

/**
* This function gets values from the first Data Item Body and place them in 
* the buffer.
*
* @param pSEMISecsType SEMI Data Type (Format Code).
*
* @param pValue A pointer to the buffer.
*
* @return The number of gotten values or error code.
*/
    SECS_COUNT      GetFirstValue   (eSEMISecsType pSEMISecsType,
                                     void* pValue=NULL);
    
/**
* This function gets values from next Data Item Body and place them in 
* the buffer.
*
* @param pSEMISecsType SEMI Data Type (Format Code).
*
* @param pValue A pointer to the buffer.
*
* @throws SECSError::different_types_error
* if Data Item has different SEMI data type than given as parameter.
*
* @return The number of gotten values or error code.
*/
    SECS_COUNT      GetNextValue    (eSEMISecsType pSEMISecsType,
                                     void* pValue=NULL) const
                    throw(SECSError::different_types_error);

/**
* This function gets values from Data Item Body as string.
*
* @param cDelimiter The delimiter to separate the array data. The delimiter
* default value is space symbol (' ').
*
* @param stringValue Data Item value(s) as string. 
* In case of array different values are separated off by
* given delimiter.
*/
    void CDataItem::GetValueAsString(std::string& stringValue,
                                     char cDelimiter = ' ') const;

/**
* This function gets values from next Data Item Body and place them in 
* the buffer.
*
* @param lCount Number of elements in next Data Item.

* @param nSECSTypeSize Size of SEMI Data Type element.
*
* @param pData A pointer to the buffer.
*/
    void            GetNextDataValue(SECS_COUNT lCount, 
                                     SECS_SIZE nSECSItemSize, 
                                     void* pData) const;

/**
* This function seta Data Item value(s) into the Data Item Body from a buffer.
* Correspondingly the Data Item Header is changed.
*
* @param SEMISecsType SEMI data type (Format Code) of the data value(s). 

* @param pValue A pointer to the buffer of the value set.
*
* @param lCount Number of elements which will be writing in the Data
* Item Body.
* 
* @return Actual number of converted values.
*/  
    SECS_COUNT      SetValue        (eSEMISecsType SEMISecsType, 
                                     const void* pValue,
                                     SECS_COUNT lCount);
    
/**
* This function seta first value(s) into the Data Item Body from a buffer.
* Correspondingly the Data Item Header is changed.
*
* @param SEMISecsType SEMI data type (Format Code) of the data value(s). 

* @param pValue A pointer to the buffer of the value set.
*
* @param lCount Number of elements which will be writing in the Data
* Item Body.
* 
* @return Actual number of converted values.
*/  
    SECS_COUNT      SetFirstValue   (eSEMISecsType SEMISecsType,
                                     const void* pValue,
                                     SECS_COUNT lCount);

/**
* This function seta next value(s) into the Data Item Body from a buffer.
*
* @param SEMISecsType SEMI data type (Format Code) of the data value(s). 

* @param pValue A pointer to the buffer of the value set.
*
* @param lCount Number of elements which will be writing in the Data
* Item Body.
* 
* @throws SECSError::SECS_size_error
* if available size of Data Item Body is not enough.
*
* @return Actual number of converted values.
*/  
    SECS_COUNT      SetNextValue    (eSEMISecsType SEMISecsType, 
                                     const void* pValue,
                                     SECS_COUNT lCount)
                    throw(SECSError::SECS_size_error);

/**
* This static function gets Data Item value(s) from the Data Item Body.
*
* @param pCurPos A pointer to current position of the Data Item Body.
*
* @param lCount Number of reading elements from a Data Item Body.
*
* @param nSECSTypeSize Size of SEMI Data Type element.
*
* @param pData A pointer to the value set buffer.
*/  
    static void     GetDataValue    (SECS_POSITION& pCurPos,
                                     SECS_COUNT lCount,
                                     SECS_SIZE nSECSItemSize,
                                     void* pData);

/**
* This static function seta data value(s) into the Data Item Body.
*
* @param pCurPos A pointer to current position of the Data Item Body.
*
* @param lCount Number of writing elements in a Data Item Body.
*
* @param nSECSTypeSize Size of SEMI Data Type element.
*
* @param pData A pointer to the value set buffer.
*/  
    static void     SetDataValue    (SECS_POSITION& pCurPos,
                                     SECS_COUNT lCount,
                                     SECS_SIZE nSECSItemSize,
                                     const void* pData);

/**
* This function concatenates a new Data Item to the end of a Data Item.
*
* @param paDataItem A pointer to a new CDataItem object.
*
* @throws SECSError::SECS_size_error
* if available size of Data Item Body is not enough.
*/
    void CatDataItem(const CDataItem* paDataItem)
         throw(SECSError::SECS_size_error);

/**
* This method converts data value(s) of the SECS Message Data Item from 
* binary to text interpretation with taking into account the SEMI data 
* Format Code of data. The delimiter is used in case of array data.
*
* @param SecsType SEMI data Format Code of data.
*
* @param lCount the count of data.
*
* @param pDataBuffer A pointer to converted data value(s).
*
* @param stsValue The container std::string object for the converted value(s).
*
* @param cDelimiter The delimiter to separate the array data. The default 
* value is space symbol (' ').
*/
    static void ConvValuesToString(eSEMISecsType SecsType,
                                   SECS_COUNT lCount,
                                   const void* pDataBuffer,
                                   std::string& strValue,
                                   char cDelimiter = ' ');

/**
* This method converts list type data value (count parameter) to text
* interpretation.
*
* @param SecsType SEMI data Format Code of data.
*
* @param lCount the count of data
*
* @param stsValue The container std::string object for the converted value(s).
*/
    static void ConvLValueToString(eSEMISecsType SecsType,
                                   SECS_COUNT lCount,
                                   std::string& strValue);

/**
* This method converts ASCII type data value(s) to text interpretation.
*
* @param SecsType SEMI data Format Code of data.
*
* @param lCount The count of data.
*
* @param pDataBuffer A pointer to converted data value(s).
*
* @param stsValue The container std::string object for the converted value(s).
*/
    static void ConvAValueToString(eSEMISecsType SecsType,
                                   SECS_COUNT lCount,
                                   const void* pDataBuffer,
                                   std::string& strValue);

/**
* This method converts values of the SECS Message Data Item except ASCII 
* and List type to text interpretation. The delimiter is used in case of 
* array data. 
*
* @param SecsType SEMI data Format Code of data.
*
* @param lCount The count of data.
*
* @param pDataBuffer A pointer to converted data value(s).
*
* @param stsValue The container std::string object for the converted value(s).
*
* @param cDelimiter The delimiter to separate the array data. The default 
* value is space symbol (' ').
*/
    static void ConvNoALValueToString(eSEMISecsType SecsType,
                                      SECS_COUNT lCount,
                                      const void* pDataBuffer,
                                      std::string& strValue,
                                      char cDelimiter);

/**
* This method converts scalar data value to text interpretation 
* taking into account the SEMI data Format Code of data.
*
* @param pScalarVariable A pointer to converted data value.
*
* @param SecsType SEMI data Format Code of data.
*
* @param sValue The container std::string object for the converted data.
*/
    static void ConvertScalarValueToString(const void* pScalarVariable, 
                                           eSEMISecsType SecsType,
                                           std::string& sValue);

};

#endif //_SECSAPI_H
