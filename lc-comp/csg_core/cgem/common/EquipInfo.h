#ifndef EquipInfo_h_included
#define EquipInfo_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       EquipInfo.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           22/4/2004
//
//  Author:         Armen Margaryan
//
//  Description:    Represents equipment information
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           22/4/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifdef WIN32
    #pragma warning (disable:4786)
#endif

#include <string>
#include <vector>

#include "Threads.h"

typedef std::vector<std::string> StringVec;

/**
* Represents connected equipment information, including
* Process, Control and Link states, list of available process
* programs, etc...
*/
class EquipInfo
{
public:

    /**
    * Constructor
    */
    EquipInfo();
    
    /**
    * Destructor
    */
    virtual ~EquipInfo();

    /**
    * Sets equipment process state
    *
    * @param    pszProcessState zero terminated string, represents
    *           equipment's process state
    */
    void setProcessState(const char* pszProcessState)
    {m_sProcessState = pszProcessState;}

    /**
    * Gets equipment process state
    *
    * @return   zero terminated string, represents
    *           equipment's process state
    */
    const char* getProcessState()
    {return m_sProcessState.c_str();}

    /**
    * Sets equipment control state
    *
    * @param    pszControlState zero terminated string, represents
    *           equipment's control state
    */
    void setControlState(const char* pszControlState)
    {m_sControlState = pszControlState;}

    /**
    * Gets equipment control state
    *
    * @return   zero terminated string, represents
    *           equipment's control state
    */
    const char* getControlState()
    {return m_sControlState.c_str();}

    /**
    * Sets equipment link state
    *
    * @param    bIsEnabled true if link state is enabled, false
    *           otherwise
    */    
    void setLinkState(bool bIsEnabled)
    {m_bIsEnabled = bIsEnabled;}

    /**
    * Gets equipment link state
    *
    * @return   true if link state is enabled, false
    *           otherwise
    */
    bool getLinkState(){return m_bIsEnabled;}
    
    /**
    * Gets equipment process programs vector
    *
    * @return   Pointer to StringVec vector, contains equipment's
    *           process programs ID as std::string objects
    */
    StringVec* getPPVector()
    {return &m_arrPP;}

    /**
    * Locks equipment information update (should be used when
    * it is necessary to update this information from different threads)
    */
    void lockUpdate()
    {m_lock.lock();}

    /**
    * Unlocks equipment information update (should be used when
    * it is necessary to update this information from different threads)
    */
    void unlockUpdate(){m_lock.unlock();}

private:
    std::string  m_sProcessState;
    std::string  m_sControlState;
    bool         m_bIsEnabled;
    StringVec    m_arrPP;
    Mutex        m_lock;
};

#endif // #ifndef EquipInfo_h_included
