#ifndef CGEMErr_h_included
#define CGEMErr_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       CGEMErr.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           21/5/2004
//
//  Author:         Armen Margaryan
//
//  Description:    Exception classes used by CGEM application
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           21/5/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <string>

/**
* Class used for exception generation by CGEM application
*/
class CGEMErr
{
public:
	
	/**
	* Constructor.
	*/
    CGEMErr()
    {
        m_sErrDesc = "Unknown Error";
    }
	
	/**
	* Constructor
	*
	* @param    sErrDesc reference to std::string, which represents the
	*			error description string
	*/
	
    CGEMErr(const std::string& sErrDesc)
    {
        m_sErrDesc = sErrDesc;
    }
	
	/**
	* Destructor
	*/
    virtual ~CGEMErr()
	{
		
	}
	
	/**
	* Gets the error description string.
	*
	* @param    pointer to zero terminated string, which represents the 
	*			error description string.
	*/
    virtual const char* what() const
    {
        return m_sErrDesc.c_str();
    }

private:
    std::string m_sErrDesc;
};


/**
* Stream 9 error codes
*/
enum S9ErrTypes
{
	/**
	* Unrecognized device type S9F1
	*/
    cgS9_UDN,
	
	/**
	* Unrecognized stream type S9F3
	*/
    cgS9_USN,

	/**
	* Unrecognized function type S9F5
	*/
    cgS9_UFN,
	
	/**
	* Illegal data S9F7
	*/
    cgS9_IDN,

	/**
	* Transaction timer timeout S9F9
	*/
    cgS9_TTN,

	/**
	* Data too long S9F11
	*/
    cgS9_DLN,

	/**
	* Conversation timeout S9F13
	*/
    cgS9_CTN,

	/**
	* Unknown S9 error code
	*/
    cgS9_UNKNOWN
};

/**
* Class used for exception generation by CGEM application
* while processing SECS message
*/
class CGEMMsgErr
{
public:

	/**
	* Constructor
	*/
    CGEMMsgErr()
    {
        m_err = cgS9_UNKNOWN;
    }
	
	/**
	* Constructor
	*
	* @param    err the Stream 9 error code
	*/
    CGEMMsgErr(S9ErrTypes err)
    {
        m_err = err;
    }
	
	/**
	* Destructor
	*/	
    virtual ~CGEMMsgErr()
	{
		
	}
    
	/**
	* Gets the error description string.
	*
	* @param    pointer to zero terminated string, which represents the 
	*			error description string.
	*/
    virtual const char* getDesc() const
    {
        if (m_err == cgS9_UDN)
        {
            return "Unrecognized device type";
        }
        else if(m_err == cgS9_USN)
        {
            return "Unrecognized stream type";
        }
        else if(m_err == cgS9_UFN)
        {
            return "Unrecognized function type";
        }
        else if(m_err == cgS9_IDN)
        {
            return "Illegal data";
        }
        else if(m_err == cgS9_TTN)
        {
            return "Transaction timer timeout";
        }
        else if(m_err == cgS9_DLN)
        {
            return "Data too long";
        }
        else if(m_err == cgS9_CTN)
        {
            return "Conversation timeout S9F13";
        }
        else
        {
            return "Unknown S9 error";
        }
    }
	
	/**
	* Gets the Stream 9 error code.
	*
	* @param    Stream 9 error code.
	*/
    virtual S9ErrTypes getType() const
    {
        return m_err;
    }

private:
    S9ErrTypes m_err;
};

enum eSendErr
{
	MSG_SEND_OK,
	MSG_SEND_TIMEOUT,
	MSG_SEND_CANCELED,
	MSG_SEND_ALLOWED,
	MSG_SEND_NOT_ALLOWED,
	MSG_SEND_SPOOLED,
	MSG_SEND_PENDING,
    MSG_SEND_THREAD_ERR,
    MSG_SEND_UNKNOWN,
};

#endif //#ifndef CGEMErr_h_included

