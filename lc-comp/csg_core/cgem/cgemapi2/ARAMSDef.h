#ifndef ARAMSDef_h_included
#define ARAMSDef_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       ARAMSDef.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        14/10/2005 (dd/mm/yyyy)
//
//  Author:         Victor Dallakyan
//
//  Description:    ARAMS Define header file
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           14/10/2005
//  Author:         Victor Dallakyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#define CHAR_F        1
#define CODE_F        4
#define CLOCK_F      16
#define COLHDR_F     20
#define OBJTYPE_F    40
#define ATTRID_F     40
#define OBJID_F      80
#define TEXT_F       80
#define LONG_F      256

#define TABLE_ARAMS_CODE      "TableARAMSCode"
#define TABLE_ARAMS_SYMPTOM   "TableARAMSSymptom"

#include <list>

namespace cgem
{

// ARAMS Basic States
enum eARAMSState
{
    NONE = 0,
    MANUFACTURING = 0,

    PRODUCTIVE = 1,
    STANDBY,
    ENGINEERING,
    SCHEDULED_DOWNTIME,
    UNSCHEDULED_DOWNTIME,
    NON_SCHEDULED_TIME,
    UNDETERMINABLE
};


enum eARAMSStateAbbrev
{
    PRD = 1,
    SBY,
    ENG,
    SDT,
    UDT,
    NST
};


enum eCodeDef
{
    GENERIC_DEFINED,
    USER_DEFINED,
    SUPPLIER_DEFINED,
    UNOWNED,
    UNKNOWN_OWNER
};


class TableMgr;

struct SubStateRow
{
    SubStateRow()
    {
    };
    SubStateRow(const char* pszCode, const char* pszText)
        : m_sCode(pszCode), m_sText(pszText)
    {
    };
    std::string m_sCode;
    std::string m_sText;
};

struct SymptomRow
{
    SymptomRow() : m_uiID(0)
    {
    };
    SymptomRow(
        unsigned int uiId,
        const char* pszIndicator,
        const char* pszText)
        : m_uiID(uiId),
          m_sIndicator(pszIndicator),
          m_sText(pszText)
    {
    };
    unsigned int m_uiID;
    std::string  m_sIndicator;
    std::string  m_sText;
};

struct DowntimeData
{
    DowntimeData() : m_uiAlarmID(0)
    {
    };
    unsigned int m_uiAlarmID;
    std::string  m_sAlarmText;
    std::string  m_sDowntimeData;
};

};  // namespace cgem

#endif  // #ifndef ARAMSDef_h_included
