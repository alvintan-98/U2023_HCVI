#ifndef fasimDef_h_included
#define fasimDef_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       fasimDef.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        27/3/2006 (dd/mm/yyyy)
//
//  Author:         Victor Dallakyan
//
//  Description:    .
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           27/3/2006
//  Author:         Victor Dallakyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000





//enum eLogFormChange
//{
//    LogCommonCfg = 1,   // Log background is changed.
//    LogBgColour,        // Log background is changed.
//    LogFgColour,        // Log foreground is changed.
//    LogCharFormat,      // Log Font is changed.
//    LogFilter_Prefix    // Log filter or prefix is changed.
//};

#define LOG_FORMAT_NOT_CHANGED  0x0000   // Log Format is not changed.
#define LOG_COMMON_CFG          0x0001   // (Log) Common configuration
#define LOG_BGCOLOR             0x0002   // Log background is changed.
#define LOG_FGCOLOR             0x0004   // Log foreground is changed.
#define LOG_CHARFORMAT          0x0008   // Log Font is changed.
#define LOG_PREFIX              0x0010   // Log prefix is changed.
#define LOG_FILTER              0x0020   // Log filter is changed.


#define COLOR_DEFAULT    RGB(0, 0, 0)       // Color default value.
#define COLOR_OUT_P      RGB(255, 0, 255)   // Color for output primary messages.
#define COLOR_OUT_S      RGB(128, 0, 128)   // Color for output secondary messages.
#define COLOR_IN_P       RGB(0, 0, 255)     // Color for input primary messages.
#define COLOR_IN_S       RGB(0, 0, 128)     // Color for input secondary messages.
#define COLOR_UNSUCCESS  RGB(255, 0, 0)     // Color for unsuccessfully sent messages.
#define COLOR_ERROR      RGB(255, 0, 0)     // Color for errors.
#define COLOR_DIAGNOSTIC RGB(0, 128, 0)     // Color for diagnostic text.



/**
* Used for exception generation by FASim applications.
*/
class FAHSErr
{
public:
    /**
    * Constructor.
    */
    FAHSErr() 
        : m_sErrDesc("Unknown FAHSim error")
    {
    }

    /**
    * Constructor.
    *
    * @param    sErrDesc reference to std::string, which represents the
    *           error description string.
    */
    FAHSErr(const std::string& sErrDesc) 
        : m_sErrDesc(sErrDesc)
    {
    }

//    /**
//    * Constructor.
//    *
//    * @param    pszErrDesc pointer to string, which represents the
//    *           error description string.
//    */
//    FAHSErr(const char* pszErrDesc) 
//        : m_sErrDesc(pszErrDesc)
//    {
//    }

    /**
    * Destructor.
    */
    virtual ~FAHSErr()
    {
    }

    /**
    * Gets the error description string.
    *
    * @return   pointer to zero terminated string, which represents the 
    *           error description string.
    */
    inline virtual const char* what() const
    {
        return m_sErrDesc.c_str();
    }
//    virtual const char* more(void)
//    { return " structure or logical error.";
//    };
protected:

    std::string m_sErrDesc;
};


class FAHSErrCode : public FAHSErr
{
public:
    /**
    * Constructor.
    */
    FAHSErrCode() 
        : FAHSErr() 
        , m_iErrCode(0)
    {
    }

    /**
    * Constructor.
    *
    * @param    sErrDesc reference to std::string, which represents the
    *           error description string.
    *
    * @param    iErrCode an integer, which represents the
    *           error code.
    */
    FAHSErrCode(const std::string& sErrDesc, int iErrCode) 
        : FAHSErr(sErrDesc)
        , m_iErrCode(iErrCode)
    {
    }

    /**
    * Destructor.
    */
    virtual ~FAHSErrCode()
    {
    }

    /**
    * Gets the error code.
    *
    * @return   integer, which represents the error code
    */
    inline virtual int err() const
    {
        return m_iErrCode;
    }

protected:
    int m_iErrCode;
};



enum eFAHSErrCode
{
    illegal_msg_name,       //"Specify the message name.";
    msg_def_error,          //"Define the message.";
    msg_desc_error,         //"Define the description.";
    cmd_param_name_error,   //"Specify the parameter name,";
    cmd_param_type_error,   //"Specify the parameter type,";
    cmd_param_def_error,    //"nInvalid parameter default, min or max value of.";

    unknown_error           //Unknown FAHSim error")
};

/*

/ **
* Message Item Error exception base class.
* /
    class  illegal_msg_name : public FAHSErr
    {
    public:
        illegal_msg_name(int nErrorPosition = 0) : 
          FAHSErr(nErrorPosition)
          {};
        virtual const char* more()
        { return "Specify the message name.";
        };
    };

    class  msg_def_error : public FAHSErr
    {
    public:
        msg_def_error(int nErrorPosition = 0) : 
          FAHSErr(nErrorPosition)
          {};
        virtual const char* more()
        { return "Define the message.";
        };
    };
    
    class  cmd_desc_error : public FAHSErr
    {
    public:
        cmd_desc_error(int nErrorPosition = 0) : 
          FAHSErr(nErrorPosition)
          {};
        virtual const char* more()
        { return "Define the description.";
        };
    };

    class  cmd_param_name_error : public FAHSErr
    {
    public:
        cmd_param_name_error(int nErrorPosition = 0) : 
          FAHSErr(nErrorPosition)
          {};
        virtual const char* more()
        { return "Specify the parameter name,";
        };
    };

    class  cmd_param_type_error : public FAHSErr
    {
    public:
        cmd_param_type_error(int nErrorPosition = 0) : 
          FAHSErr(nErrorPosition)
          {};
        virtual const char* more()
        { return "Specify the parameter type,";
        };
    };

    class  cmd_param_def_error : public FAHSErr
    {
    public:
        cmd_param_def_error(int nErrorPosition = 0) : 
          FAHSErr(nErrorPosition)
          {};
        virtual const char* more()
        { return "nInvalid parameter default, min or max value of.";
        };
    };

*/

#endif // #ifndef fasimDef_h_included
