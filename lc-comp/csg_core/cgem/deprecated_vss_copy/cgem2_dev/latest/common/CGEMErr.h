#ifndef CGEMErr_h_included
#define CGEMErr_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       CGEMErr.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        8/6/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Exception class for CGEM applications.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           8/6/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifdef WIN32
    #pragma warning (disable : 4290)
#endif

#include <string>
#include <exception>

namespace cgem
{

/**
* Used for exception generation by CGEM applications.
*/
class CGEMErr : public std::exception
{
public:

    /**
    * Constructor.
    */
    CGEMErr() throw ()
        : m_sErrDesc("Unknown CGEM error")
    {
    }

    /**
    * Constructor.
    *
    * @param    sErrDesc reference to std::string, which represents the
    *           error description string.
    */
    CGEMErr(const std::string& sErrDesc) throw ()
        : m_sErrDesc(sErrDesc)
    {
    }

    /**
    * Constructor.
    *
    * @param    pszErrDesc pointer to string, which represents the
    *           error description string.
    */
    CGEMErr(const char* pszErrDesc) throw ()
        : m_sErrDesc(pszErrDesc)
    {
    }

    /**
    * Destructor.
    */
    virtual ~CGEMErr() throw ()
    {
    }

    /**
    * Gets the error description string.
    *
    * @return   pointer to zero terminated string, which represents the 
    *           error description string.
    */
    inline virtual const char* what() const throw ()
    {
        return m_sErrDesc.c_str();
    }

protected:

    std::string m_sErrDesc;
};

class CGEMErrCode : public CGEMErr
{
public:
    /**
    * Constructor.
    */
    CGEMErrCode() throw ()
        : CGEMErr() 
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
    CGEMErrCode(const std::string& sErrDesc, int iErrCode) throw ()
        : CGEMErr(sErrDesc)
        , m_iErrCode(iErrCode)
    {
    }

    /**
    * Destructor.
    */
    virtual ~CGEMErrCode() throw ()
    {
    }

    /**
    * Gets the error code.
    *
    * @return   integer, which represents the error code
    */
    inline virtual int err() const throw ()
    {
        return m_iErrCode;
    }

protected:
    int m_iErrCode;
};

}; //namespace cgem

#endif // #ifndef CGEMErr_h_included
