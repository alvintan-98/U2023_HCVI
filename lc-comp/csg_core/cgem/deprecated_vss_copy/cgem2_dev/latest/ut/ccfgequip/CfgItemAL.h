#ifndef CfgItemAL_h_included
#define CfgItemAL_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       CfgItemAL.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        14/6/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    GEM Equipment configuration XML file  
//                  AL(Alarm) section parser.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           14/6/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "CfgItemVAR.h"

namespace cgem
{

class CCFGEQUIP_API CfgItemAL
{
public:

    /**
    * Constructor.
    *
    * @param    XMLNode reference to xmlNodePtr object, which represents the 
    *           current node in configuration file.
    *
    * @throws   CGEMErr exception.
    */
    CfgItemAL(xmlNodePtr& XMLNode) throw (CGEMErr);

    /**
    * Destructor
    */
    virtual ~CfgItemAL();

    /**
    * Gets the ID of alarm.
    *
    * @return   an unsigned integer, which represents the ID of alarm.
    */
    inline VID getID() const 
    {
        return m_ID;
    }

    /**
    * Gets the name of alarm.
    *
    * @return   zero terminated string, which represents the 
    *           name of alarm.
    */
    inline const char* getName() const 
    {
        return m_sName.c_str();
    }

    /**
    * Gets the built type of alarm.
    *
    * @return   eVarBuilt access type.
    */
    inline eVarBuilt getBuiltType() const 
    {
        return m_BuiltType;
    }

    /**
    * Gets the alarm code byte
    *
    * @return   alarm code byte
    *           bit 8 = 1 means alarm set
    *           bit 8 = 0 means alarm cleared
    *           bit 7-1 is alarm category
    *           0 = Not used
    *           1 = Personal safety
    *           2 = Equipment safety
    *           3 = Parameter control warning
    *           4 = Parameter control error
    *           5 = Irrecoverable error
    *           6 = Equipment status warning
    *           7 = Attention flags
    *           8 = Data integrity
    *           >8 = Other categories
    *           9-63 Reserved
    */
    inline unsigned char getALCD() const 
    {
        return m_ALCD;
    }

    /**
    * Gets the alarm text (limited to 40 symbols)
    *
    * @return   zero terminated string, which represents the text of alarm
    */
    inline const char* getALTX() const 
    {
        return m_ALTX.c_str();
    }

    /**
    * Gets the Collection Event ON name
    *
    * @return   zero terminated string, which represents the name of 
    *           Collection Event ON event
    */
    inline const char* getCEON() const 
    {
        return m_CEON.c_str();
    }

    /**
    * Gets the Collection Event OFF name
    *
    * @return   zero terminated string, which represents the name of 
    *           Collection Event OFF event
    */
    inline const char* getCEOFF() const 
    {
        return m_CEOFF.c_str();
    }

    /**
    * Sets the alarm status (on/off). This function sets the 8-th
    * bit of m_ALCD if the alarm is ON and clears the same bit, if
    * alarm is OFF.
    *
    * @param    bAlarmOn true if alarm should be set, false otherwise.
    */
    inline void setAlarmStatus(bool bAlarmOn)
    {
        bAlarmOn ? m_ALCD |= 0x80 : m_ALCD &= 0x7F;
    }

    /**
    * Gets the alarm status (on/off). This function gets the 8-th
    * bit of m_ALCD.
    *
    * @return   true if alarm is set, false otherwise.
    */
    inline bool getAlarmStatus() const
    {
        return m_ALCD > 0x7F;
    }

    /**
    * Gets the alarm enable status (enable/disable). If the alarm is enabled,
    * the S5F1 will be sent when alarm condition is occurred.
    *
    * @return   true if alarm is enabled, false otherwise.
    */
    inline bool getEnableStatus() const
    {
        return m_bIsEnabled;
    }

    /**
    * Sets the alarm enable status (enable/disable). If the alarm is enabled,
    * the S5F1 will be sent when alarm condition is occurred.
    *
    * @param    bEnable true if alarm should be enabled, false otherwise.
    */
    inline void setEnableStatus(bool bEnable)
    {
        m_bIsEnabled = bEnable;
    }

private:

    void validate() throw (CGEMErr);

    std::string     m_sName;
    VID             m_ID;    
    eVarBuilt       m_BuiltType;
    unsigned char   m_ALCD;
    std::string     m_ALTX;
    std::string     m_CEON;
    std::string     m_CEOFF;
    bool            m_bIsEnabled;
};

};//namespace cgem

#endif // #ifndef CfgItemAL_h_included
