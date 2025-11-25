//-----------------------------------------------------------------------------
//
//  Workfile:       ARAMSCtrl.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        14/10/2005 (dd/mm/yyyy)
//
//  Author:         Victor Dallakyan
//
//  Description:    implementation of the ARAMSCtrl class.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           11/4/2007
//  Author:         Armen Margaryan
//  Comment:        modification in switchTo() private function, 
//                  see comment in the function.
//
//  Date:           14/10/2005
//  Author:         Victor Dallakyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "ARAMSCtrl.h"
#include "TableMgr.h"
#include "Table.h"

#include <cassert>

//AramsUpdatePeriod;
#define ARAMS_UPDATE_PERIOD         60000
#define ARAMS_UPDATE_CUR_STATE_TIME 60000

using namespace cgem;
using namespace amcl::mt;

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

ARAMSCtrl::ARAMSCtrl()
    : m_pTableMgr(NULL)
    , m_bQuit(false)
{
}

ARAMSCtrl::~ARAMSCtrl()
{ 
}

void ARAMSCtrl::init(cgem::TableMgr* pTableMgr) 
throw (CGEMErr)
{
    m_pTableMgr = pTableMgr;

    initBasicStates();
    initSubstates();
//    initSubstateMaps();
//    initSymptomMaps();

    // PowerUp 

    m_nTransition = 1;
    m_uiCurStateTime = 0;

    // LastPowerdown := PowerdownTime
    // PowerdownTime := Clock
    // Elapsed time before powerdown = LastPowerdown - ARAMSTimestamp (t6 - t0)
    // ARAMSTimestamp:= LastPowerdown (t6) 
    // PrevARAMSState:= ARAMSState ("1100") 
    // ARAMSState:= "5000" ("UDT")
    // PrdTime:= PrdTime + elapsed time (t6-t0)

    // init AramsPowerupState variable

    SECS_COUNT nCount;
    
    // LastPowerdown := PowerdownTime
    //
    char szTimestamp[CLOCK_F + 1];
    getTimestamp(szTimestamp);

    char szLastPowerdown[CLOCK_F + 1];
    nCount = getVarValue("AramsPowerdownTimeNVM", szLastPowerdown);
    szLastPowerdown[nCount] = '\0';
    if (!isValidTimestamp(szLastPowerdown))
    {
        //if the value in PowerdownTime does not represent a valid date and 
        //time, it shall be set to a string of all zeros.
        //strcpy(szLastPowerdown, "0000000000000000");
        strcpy(szLastPowerdown, szTimestamp);
    }
    nCount = strlen(szLastPowerdown);
    setVarValue("AramsLastPowerdown", szLastPowerdown, nCount);;
    setVarValue("AramsLastPowerdownNVM", szLastPowerdown, nCount);

    // PowerdownTime := Clock
    nCount = strlen(szTimestamp);
    setVarValue("AramsPowerdownTime", szTimestamp, nCount);
    setVarValue("AramsPowerdownTimeNVM", szTimestamp, nCount);

    // Initialized to "1000" at Transition 1.
    char szPrdSubstate[CODE_F + 1];
    nCount = getVarValue("AramsPrdState", szPrdSubstate);
    szPrdSubstate[nCount] = '\0';
    m_sPrdSubstate = szPrdSubstate;

    // change substate on Powerdown
    char szOldARAMSState[CODE_F + 1];
    initPowerdown(szOldARAMSState, szLastPowerdown);

    // change substate on Powerup
    // Powerup ARAMS state Depends upon the state in which on powerdown 
    // occurred.
    eARAMSState  nNewARAMSState = getARAMSBasicState(szOldARAMSState);
    if (nNewARAMSState == PRODUCTIVE ||
        nNewARAMSState == STANDBY)
    {   
        // new ARAMS state is PowerupState (STANDBY or UNSCHEDULED_DOWNTIME
        char szPowerupState[CHAR_F + 1];
        nCount = getVarValue("AramsPowerupState", szPowerupState);
        szPowerupState[nCount] = '\0';

        nNewARAMSState = (szPowerupState[0] == '2') 
            ? STANDBY : UNSCHEDULED_DOWNTIME;
    }
    else if (nNewARAMSState == UNDETERMINABLE || nNewARAMSState == NONE)
    {
        nNewARAMSState = NON_SCHEDULED_TIME;
    }

    char szPowerupTimestamp[CLOCK_F + 1];
    getTimestamp(szPowerupTimestamp);

    // continue the Transition 1
    m_nTransition = 1;
    const char* pszNewARAMSState = getARAMSBasicStateCode(nNewARAMSState);
    
    //amargary 10 Apr, 2006 
    //last argument can not be NULL

    //switchTo(pszNewARAMSState, szPowerupTimestamp, false, NULL);

    switchTo(pszNewARAMSState, szPowerupTimestamp, false);

    char szARAMSAccumResetTimestamp[CLOCK_F + 1];
    getVarValue("AramsARAMSAccumResetNVM", szARAMSAccumResetTimestamp);
    setVarValue("AramsARAMSAccumReset", szARAMSAccumResetTimestamp, CLOCK_F);

    m_pThPollPowerLoss = new Thread(thPollPowerLoss, this);
    m_pThCurStateTimeCalc = new Thread(thCurStateTimeCalc, this);
}

void ARAMSCtrl::done()
{
    signalCompletion();
    delete m_pThPollPowerLoss;
    delete m_pThCurStateTimeCalc;
}

void ARAMSCtrl::initBasicStates()
{
    for (int iBState = 1; iBState <= 6; iBState++)
    {
        eARAMSState nBState = (eARAMSState)iBState;
        m_mapBasicCodeToDesc.insert(MapBasicCode::value_type(nBState, 
            getARAMSBasicStateDesc(nBState)));
    }
}

void ARAMSCtrl::initSubstates()
throw (CGEMErr)
{
    //init Current substate
    m_sCurSubstate = "0000"; 
    m_sCurSubstateText = "undeterminable";

    //init previous substate
    m_sPrevSubstate = "0000";

    //init last user-specified ARAMS Substate.
    setPrdSubstate("1000");

    //init standby substate
    setSbySubstate("2000");
}


void ARAMSCtrl::initPowerdown(char* szOldARAMSState, 
                              const char* pszLastPowerdown)
throw (CGEMErr)
{
    // change substate on Powerdown
    char szARAMS_PDState[CODE_F + 1];
    SECS_COUNT nCount = getVarValue("AramsPowerdownState", szARAMS_PDState);
    szARAMS_PDState[nCount] = '\0';
    strcpy(szARAMS_PDState + 1, "000");
    if (!isValidSubstateCode(szARAMS_PDState))
    {
        strcpy(szARAMS_PDState, getARAMSBasicStateCode(NON_SCHEDULED_TIME));
    }

    //init current substate
    
    //amargary 10 Apr, 2006, commented out the line below, 
    //szOldARAMSState is an argument of function, should not be redefined

    //szOldARAMSState[CODE_F + 1];

    nCount = getVarValue("AramsARAMSStateNVM", szOldARAMSState);
    szOldARAMSState[nCount] = '\0';
    if (!isValidSubstateCode(szOldARAMSState))
    {
        nCount = getVarValue("AramsARAMSState", szOldARAMSState);
        szOldARAMSState[nCount] = '\0';
        if (!isValidSubstateCode(szOldARAMSState))
        {
            strcpy(szOldARAMSState, getARAMSBasicStateCode(NON_SCHEDULED_TIME));
        }
    }

    setCurSubstate(szOldARAMSState);
    DowntimeData downtimeData;
    downtimeData.m_sDowntimeData = "Power Loss";
    switchTo(szARAMS_PDState, pszLastPowerdown, false, 0, NULL, &downtimeData); 
}


const char* ARAMSCtrl::getBasicStateDesc(eARAMSState nState) const
{
    const char* pszARAMSText = NULL;
    MapBasicCode::const_iterator iter;
    iter = m_mapBasicCodeToDesc.find(nState);

    if (iter != m_mapBasicCodeToDesc.end())
    {
        const std::string& s = iter->second;
        pszARAMSText = s.c_str();
    }

    return pszARAMSText;
}

const char* ARAMSCtrl::getARAMSBasicStateDesc(const char* pszSubstate)
{
    eARAMSState nState = getARAMSBasicState(pszSubstate);
    return getARAMSBasicStateDesc(nState);
}

const char* ARAMSCtrl::getARAMSBasicStateDesc(eARAMSState nState)
{
    const char* pszARAMSText = NULL;
    switch (nState)
    {
    case MANUFACTURING:
        pszARAMSText = "MANUFACTURING"; 
        break;
    case PRODUCTIVE:
        pszARAMSText = "PRODUCTIVE";
        break;
    case STANDBY:
        pszARAMSText = "STANDBY";
        break;
    case ENGINEERING:
        pszARAMSText = "ENGINEERING";
        break;
    case SCHEDULED_DOWNTIME:
        pszARAMSText = "SCHEDULED DOWNTIME";
        break;
    case UNSCHEDULED_DOWNTIME:
        pszARAMSText = "UNSCHEDULED DOWNTIME";
        break;
    case NON_SCHEDULED_TIME:
        pszARAMSText = "NON-SCHEDULED TIME";
        break;
    default:
        pszARAMSText = "undeterminable";
        break;
    }

    return pszARAMSText;
}

const char* ARAMSCtrl::getARAMSBasicStateAbbrev(eARAMSState nState)
{
    const char* pszARAMSText = NULL;
    switch (nState)
    {
    case MANUFACTURING:
        pszARAMSText = "MAN"; 
        break;
    case PRODUCTIVE:
        pszARAMSText = "PRD";
        break;
    case STANDBY:
        pszARAMSText = "SBY";
        break;
    case ENGINEERING:
        pszARAMSText = "ENG";
        break;
    case SCHEDULED_DOWNTIME:
        pszARAMSText = "SDT";
        break;
    case UNSCHEDULED_DOWNTIME:
        pszARAMSText = "UDT";
        break;
    case NON_SCHEDULED_TIME:
        pszARAMSText = "NST";
        break;
    default:
        pszARAMSText = "UND";
        break;
    }

    return pszARAMSText;
}

eARAMSState ARAMSCtrl::getARAMSBasicState(const char* pszARAMSSubstateCode)
{
    eARAMSState enBasicState;
    switch (pszARAMSSubstateCode[0] )
    {
    case '0':
        enBasicState = NONE;
        break;
    case '1':
        enBasicState = PRODUCTIVE;
        break;
    case '2':
        enBasicState = STANDBY;
        break;
    case '3':
        enBasicState = ENGINEERING;
        break;
    case '4':
        enBasicState = SCHEDULED_DOWNTIME;
        break;
    case '5':
        enBasicState = UNSCHEDULED_DOWNTIME;
        break;
    case '6':
        enBasicState = NON_SCHEDULED_TIME;
        break;
    default:
        enBasicState = UNDETERMINABLE;
        break;
    };

    return enBasicState;
}

const char* ARAMSCtrl::getARAMSBasicStateCode(eARAMSState enState)
{
    char* pARAMSState = NULL;
    switch (enState)
    {
    case NONE:
        pARAMSState = "0000";
        break;
    case PRODUCTIVE:
        pARAMSState = "1000";
        break;
    case STANDBY:
        pARAMSState = "2000";
        break;
    case ENGINEERING:
        pARAMSState = "3000";
        break;
    case SCHEDULED_DOWNTIME:
        pARAMSState = "4000";
        break;
    case UNSCHEDULED_DOWNTIME:
        pARAMSState = "5000";
        break;
    case NON_SCHEDULED_TIME:
        pARAMSState = "6000";
        break;
    case UNDETERMINABLE:
        pARAMSState = "0000";
        break;
    }

    return pARAMSState;
}

const char* ARAMSCtrl::getARAMSBasicStateCode(const char* pszARAMSSubstateCode)
{
    char* pszARAMSState = NULL;  

    switch (pszARAMSSubstateCode[0] )
    {
    case '0':
        pszARAMSState = "0000";
        break;

    case '1':
        pszARAMSState = "1000";
        break;

    case '2':
        pszARAMSState = "2000";
        break;

    case '3':
        pszARAMSState = "3000";
        break;

    case '4':
        pszARAMSState = "4000";
        break;

    case '5':
        pszARAMSState = "5000";
        break;

    case '6':
        pszARAMSState = "6000";
        break;
    };

    return pszARAMSState;
}

bool ARAMSCtrl::isValidSubstateCode(const char* pszSubstateCode)
{
    //9.4 Valid ARAMS Substate Code - A valid ARAMS Substate Code is defined as
    //any code with four alphanumeric characters where the first character is 
    //a digit between 1 and 6 and the second character is a digit between 0 and 9.
    if (strlen(pszSubstateCode) != 4)
        return false;

    if ( (pszSubstateCode[0] >= '1' && pszSubstateCode[0] <= '6') &&
         (pszSubstateCode[1] >= '0' && pszSubstateCode[1] <= '9') )
    {
        return true;
    }
    else
    {
        return false;
    }
}

eCodeDef ARAMSCtrl::getCodeOwner(const char* pszCode)
{
    eCodeDef nDefinitions_Owner = UNKNOWN_OWNER;

    if (pszCode[0] < '1' || pszCode[0] > '6' ||
        pszCode[1] < '0' || pszCode[1] > '9' )
    {
        nDefinitions_Owner = UNKNOWN_OWNER;
    }

    else if (pszCode[2] == '0' && pszCode[3] == '0' )
    {
        nDefinitions_Owner = GENERIC_DEFINED;
    }

    else if ((pszCode[2] >= '0' && pszCode[2] <= '9')  &&
            ((pszCode[3] >= '0' && pszCode[3] <= '9') || 
             (pszCode[3] >= 'A' && pszCode[3] <= 'Z') ||
             (pszCode[3] >= 'a' && pszCode[3] <= 'z')))
    {
        //The user is free to assign values between "01" and "9z" 
        //as the third and fourth characters,
        nDefinitions_Owner = USER_DEFINED;
    }

    else if (((pszCode[2] >= 'A' && pszCode[2] <= 'Z') ||
              (pszCode[2] >= 'a' && pszCode[2] <= 'z'))  &&
             ((pszCode[3] >= '0' && pszCode[3] <= '9') || 
              (pszCode[3] >= 'A' && pszCode[3] <= 'Z') ||
              (pszCode[3] >= 'a' && pszCode[3] <= 'z')))
    {
        //The supplier may assign values between "A0" and "zz" 
        //as the third and fourth characters,.
        nDefinitions_Owner = SUPPLIER_DEFINED;
    }

    return nDefinitions_Owner;
}

// static
const char* ARAMSCtrl::getCodeOwnerStr(eCodeDef nDefinitions_Owner)
{
    const char* pszTableDefOwner;
    switch(nDefinitions_Owner)
    {
    case GENERIC_DEFINED:
        pszTableDefOwner = "generic definitions";
        break;
    case USER_DEFINED:
        pszTableDefOwner = "user-defined definitions";
        break;
    case SUPPLIER_DEFINED:
        pszTableDefOwner = "supplier-defined definitions";
        break;
    default:
        pszTableDefOwner = "unowned definitions";
        break;
    }
    return pszTableDefOwner;
}

void ARAMSCtrl::setCurSubstate(const char* pszCode)
throw (CGEMErr)
{
    m_sCurSubstate = pszCode;
    SECS_COUNT nCount = strlen(pszCode);
    setVarValue("AramsARAMSState", pszCode, nCount);//strlen(pszCode));
    setVarValue("AramsARAMSStateNVM", pszCode, nCount);//strlen(pszCode));

    std::string sDesc;
    getARAMSSubstateDesc(pszCode, sDesc);
    if (sDesc.size() < 3)
        m_sCurSubstateText = "undeterminable";
    else
        m_sCurSubstateText = sDesc;

    setVarValue("AramsARAMSText", m_sCurSubstateText.c_str(),
        m_sCurSubstateText.size());
}

void ARAMSCtrl::setPrevSubstate(const char* pszCode)
throw (CGEMErr)
{
    m_sPrevSubstate = pszCode;
    setVarValue("AramsPrevARAMSState", pszCode, strlen(pszCode));
    setVarValue("AramsPrevARAMSStateNVM", pszCode, strlen(pszCode));
}

void ARAMSCtrl::setPrdSubstate(const char* pszCode)
throw (CGEMErr)
{
    m_sPrdSubstate = pszCode;
    setVarValue("AramsPrdState", pszCode, strlen(pszCode));
}

void ARAMSCtrl::setSbySubstate(const char* pszCode)
{
    m_sSbySubstate = pszCode;
}

void ARAMSCtrl::setSymptomVars(unsigned int uiSymptomID,
                               const char* pszSymptomText)
throw (CGEMErr)
{
    setVarValue("AramsSymptomID", &uiSymptomID);
    setVarValue("AramsSymptomText", pszSymptomText, strlen(pszSymptomText));
}


void ARAMSCtrl::resetAccumulators()
throw (CGEMErr)
{
    // Reset Accumulators
    MutexLock lock(m_mutAccum);

    unsigned int uiValue = 0;

    // reset static variables
    accumulateStateTime(NULL, 0);

    // The number of transitions to UNSCHEDULED DOWNTIME from PRODUCTIVE.
    setVarValue("AramsInterruptionCtr", &uiValue);

    // Time in PRODUCTIVE.
    setVarValue("AramsPrdTime", &uiValue);
    
    // Time in STANDBY.
    setVarValue("AramsSbyTime", &uiValue);

    // Time in ENGINEERING.
    setVarValue("AramsEngTime", &uiValue);

    // Time in SCHEDULED DOWNTIME.
    setVarValue("AramsSDTime", &uiValue);

    // Time in UNSCHEDULED DOWNTIME.
    setVarValue("AramsUDTime", &uiValue);
    
    // Time in NON-SCHEDULED TIME.
    setVarValue("AramsNSTime", &uiValue);

    setVarValue("AramsUserMaintDelayDT", &uiValue);
    setVarValue("AramsSuppMaintDelayDT", &uiValue);
    setVarValue("AramsRepairTime", &uiValue);
    setVarValue("AramsOutOfSpecInputDT", &uiValue);
    setVarValue("AramsFacilitiesRelDT", &uiValue);
    
    setVarValue("AramsDTEventCtr", &uiValue);
    setVarValue("AramsEqRelInterruptionCtr", &uiValue);
    setVarValue("AramsFailureCtr", &uiValue);
    setVarValue("AramsEqRelFailureCtr", &uiValue);

    // set the timestamp of when the set of accumulators were reset to zero.
    char szCurTimestamp[CLOCK_F + 1];
    getTimestamp(szCurTimestamp);
    setVarValue("AramsARAMSAccumReset", szCurTimestamp, CLOCK_F);
    setVarValue("AramsARAMSAccumResetNVM", szCurTimestamp, CLOCK_F);
}

void ARAMSCtrl::calculateAccums(const char* pszPrevARAMSState,
                                const char* pszPrevTimestamp,
                                const char* pszCurTimestamp)
throw (CGEMErr)
{
    MutexLock lock(m_mutAccum);

    unsigned int uiState_Elapsed_Seconds = 0;
    if (m_nTransition == 1)
    {
        // calculate elapsed time of the previous state
        time_t  tPrevStateTime = getTimeByStamp(pszPrevTimestamp);
        time_t  tCurStateTime  = getTimeByStamp(pszCurTimestamp);

        //get a double with the time in seconds between two times
        double elapsed_time = difftime( tCurStateTime, tPrevStateTime);
        //TRACE(_T("**** elapsed time: %6.0f seconds.\n"), elapsed_time);
        if (elapsed_time < 0.)
        {
            elapsed_time = -elapsed_time;
            // elapsed_time < 0 in that case, when LastPowerdown value is less than
            // value of AramsARAMSTimestamp. 
        }
        uiState_Elapsed_Seconds = (unsigned int)elapsed_time;
    }
    else
    {
        uiState_Elapsed_Seconds = m_uiCurStateTime;
    }

    m_uiCurStateTime = 0;
    accumulateStateTime(pszPrevARAMSState, uiState_Elapsed_Seconds);

    // Interruption triggering
    bool bIsInterruptionCtr = isInterruptionCtr();
    if (bIsInterruptionCtr)
    {
        incrementInterruptionCtr();
        const char* pszCurSubstate = m_sCurSubstate.c_str();
        if (strcmp(pszCurSubstate, "5300") == 0)   //5300 UDT/Repair)
            incrementEqRelInterruptionCtr();
    }
    //if (bIsInterruptionCtr || isInterruptionTotal())
    //{
    //    incrementInterruptionTotal();
    //}
    if (isFailureOccurred())
    {
        incrementFailureCtr();
        const char* pszCurSubstate =  m_sCurSubstate.c_str();
        if ( (strcmp(pszCurSubstate, "5300") == 0))   //5300 UDT/Repair))
            incrementEqRelatedFailureCtr();
    }
}

void ARAMSCtrl::incrementInterruptionCtr()
throw (CGEMErr)
{
    // Increment the number of transitions to UNSCHEDULED DOWNTIME from PRODUCTIVE.
    incrementVarCtr("AramsInterruptionCtr");

    //unsigned int uiValue = 0;
    //getVarValue("AramsPrdTime", &uiValue);  // minutes
    //std::string sExactPrdFailureTimeLine;
    //getVarValueStr("AramsExactPrdFailureTimeLine", sExactPrdFailureTimeLine);
    //double dValue = (double)uiValue / 60.;
    //std::string sTime;
    //format(sTime, "  %.2f", dValue);
    //sExactPrdFailureTimeLine += sTime;
    //int nSize = sExactPrdFailureTimeLine.size();
    //setVarValue("AramsExactPrdFailureTimeLineSize", &nSize);
    //setVarValue("AramsExactPrdFailureTimeLine", sExactPrdFailureTimeLine.c_str());
}

void ARAMSCtrl::incrementEqRelInterruptionCtr()
throw (CGEMErr)
{
    // Increment the number of transitions to UNSCHEDULED DOWNTIME from PRODUCTIVE.
    incrementVarCtr("AramsEqRelInterruptionCtr");
}

void ARAMSCtrl::incrementDTEventCtr()
throw (CGEMErr)
{
    // Increment the number of transitions to downtime from uptime state.
    //4.1.5 downtime event ? a detectable occurrence significant to the 
    //equipment that causes the equipment to go from an uptime state to either 
    //a UNSCHEDULED DOWNTIME or an UNSCHEDULED DOWNTIME state.
    incrementVarCtr("AramsDTEventCtr");
}

void ARAMSCtrl::incrementFailureCtr()
throw (CGEMErr)
{
    //4.1.6 failure - any unscheduled downtime event that changes the equipment
    //to a condition where it cannot perform its intended function. Any part 
    //failure, software or process recipe problem, facility or utility supply
    incrementVarCtr("AramsFailureCtr");
}

void ARAMSCtrl::incrementEqRelatedFailureCtr()
throw (CGEMErr)
{
    //4.1.7 equipment-related failure - any unplanned event that changes 
    // the equipment to a condition where it cannot perform its intended 
    //function solely caused by the equipment.
    incrementVarCtr("AramsEqRelFailureCtr");
}

void ARAMSCtrl::incrementVarCtr(const std::string& sVarName)
throw (CGEMErr)
{
    unsigned int uiValue = 0;
    getVarValue(sVarName.c_str(), &uiValue);
    uiValue ++;
    setVarValue(sVarName.c_str(), &uiValue);
}

void ARAMSCtrl::accumulateStateTime(const char* pPrevARAMSSubstate, 
                                    unsigned int uiTime)
throw (CGEMErr)
{
    // Accumulate state time in the corresponding variable
    static unsigned int uiPRD_Sec = 0;
    static unsigned int uiSBY_Sec = 0;
    static unsigned int uiENG_Sec = 0;
    static unsigned int uiSDT_Sec = 0;
    static unsigned int uiUDT_Sec = 0;
    static unsigned int uiNST_Sec = 0;

    //SCHEDULED_DOWNTIME
    static unsigned int uiUserMaintDelaySDT_Sec = 0;
    static unsigned int uiSuppMaintDelaySDT_Sec = 0;
    static unsigned int uiFacilitiesRelSDT_Sec = 0;

    //UNSCHEDULED_DOWNTIME
    static unsigned int uiUserMaintDelayUDT_Sec = 0;
    static unsigned int uiSuppMaintDelayUDT_Sec = 0;
    static unsigned int uiRepairUDT_Sec = 0;
    static unsigned int uiOutOfSpecInputUDT_Sec = 0;
    static unsigned int uiFacilitiesRelUDT_Sec = 0;

    if (!pPrevARAMSSubstate)
    {
        // reset Accumulators
        uiPRD_Sec = 0;
        uiSBY_Sec = 0;
        uiENG_Sec = 0;
        uiSDT_Sec = 0;
        uiUDT_Sec = 0;
        uiNST_Sec = 0;

        uiUserMaintDelaySDT_Sec = 0;
        uiSuppMaintDelaySDT_Sec = 0;
        uiFacilitiesRelSDT_Sec = 0;

        uiUserMaintDelayUDT_Sec = 0;
        uiSuppMaintDelayUDT_Sec = 0;
        uiRepairUDT_Sec = 0;
        uiOutOfSpecInputUDT_Sec = 0;
        uiFacilitiesRelUDT_Sec = 0;
        return;
    }

    //amargary 10 Apr, 2006
    //commented out the line below, unused variable

    //unsigned int uiElapsed_Seconds = 0;

    unsigned int uiMinutes = 0;
    unsigned int uiSubsMinutes = 0 ;
    
    eARAMSState nPrevState = ARAMSCtrl::getARAMSBasicState(pPrevARAMSSubstate);

    const char* pszVarName = NULL;
    const char* pszSubSubstateVarName = NULL;
    switch (nPrevState)
    {
    case NONE:
        break;
    case PRODUCTIVE:
        pszVarName = "AramsPrdTime";
        uiMinutes = getRound(uiPRD_Sec, uiTime);
        break;
    case STANDBY:
        pszVarName = "AramsSbyTime";
        uiMinutes = getRound(uiSBY_Sec, uiTime);
        break;
    case ENGINEERING:
        pszVarName = "AramsEngTime";
        uiMinutes = getRound(uiENG_Sec, uiTime);
        break;
    case SCHEDULED_DOWNTIME:
        pszVarName = "AramsSDTime";
        uiMinutes = getRound(uiSDT_Sec, uiTime);
        if (strcmp(pPrevARAMSSubstate, "4100") == 0)
        {
            pszSubSubstateVarName = "AramsUserMaintDelayDT";
            uiSubsMinutes = getRound(uiUserMaintDelaySDT_Sec, uiTime);
        }
        else if (strcmp(pPrevARAMSSubstate, "4200") == 0)
        {
            pszSubSubstateVarName = "AramsSuppMaintDelayDT";
            uiSubsMinutes = getRound(uiSuppMaintDelaySDT_Sec, uiTime);
        }
        else if (strcmp(pPrevARAMSSubstate, "4700") == 0)
        {
            pszSubSubstateVarName = "AramsFacilitiesRelDT";
            uiSubsMinutes = getRound(uiFacilitiesRelSDT_Sec, uiTime);
        }
        break;
    case UNSCHEDULED_DOWNTIME:
        pszVarName = "AramsUDTime";
        uiMinutes = getRound(uiUDT_Sec, uiTime);
        if (strcmp(pPrevARAMSSubstate, "5100") == 0)
        {
            pszSubSubstateVarName = "AramsUserMaintDelayDT";
            uiSubsMinutes = getRound(uiUserMaintDelayUDT_Sec, uiTime);
        }
        else if (strcmp(pPrevARAMSSubstate, "5200") == 0)
        {
            pszSubSubstateVarName = "AramsSuppMaintDelayDT";
            uiSubsMinutes = getRound(uiSuppMaintDelayUDT_Sec, uiTime);
        }
        else if (strcmp(pPrevARAMSSubstate, "5300") == 0)
        {
            pszSubSubstateVarName = "AramsRepairTime";
            uiSubsMinutes = getRound(uiRepairUDT_Sec, uiTime);
        }
        else if (strcmp(pPrevARAMSSubstate, "5400") == 0)
        {
            pszSubSubstateVarName = "AramsOutOfSpecInputDT";
            uiSubsMinutes = getRound(uiOutOfSpecInputUDT_Sec, uiTime);
        }
        else if (strcmp(pPrevARAMSSubstate, "5600") == 0)
        {
            pszSubSubstateVarName = "AramsFacilitiesRelDT";
            uiSubsMinutes = getRound(uiFacilitiesRelUDT_Sec, uiTime);
        }
        break;
    case NON_SCHEDULED_TIME:
        pszVarName = "AramsNSTime";
        uiMinutes = getRound(uiNST_Sec, uiTime);
        break;
    case UNDETERMINABLE:
        break;
    }

    unsigned int uiValue = 0;
    if (uiMinutes && pszVarName)
    {
        getVarValue(pszVarName, &uiValue);
        uiValue += uiMinutes;   //uiTime;
        setVarValue(pszVarName, &uiValue);
    }

    if (uiSubsMinutes && pszSubSubstateVarName)
    {
        getVarValue(pszSubSubstateVarName, &uiValue);
        uiValue += uiSubsMinutes;   //uiTime;
        setVarValue(pszSubSubstateVarName, &uiValue);
    }
}

unsigned int ARAMSCtrl::getRound(unsigned int& uiElapsed_State_Time,
                                 unsigned int uiElapsed_Time) const
{
    uiElapsed_State_Time += uiElapsed_Time;
    unsigned int uiMinutes = uiElapsed_State_Time / 60;
    if (uiMinutes)
        uiElapsed_State_Time -= uiMinutes * 60;
    return uiMinutes;
}

const char* ARAMSCtrl::getCurSubstateCode() const
{
    MutexRecLock lock(m_mutState);
    return m_sCurSubstate.c_str();
}

const char* ARAMSCtrl::getCurSubstateText() const
{
    MutexRecLock lock(m_mutState);
    return m_sCurSubstateText.c_str();
}

const char*  ARAMSCtrl::getPrevSubstateCode() const
{
    MutexRecLock lock(m_mutState);
    return m_sPrevSubstate.c_str();
}

const char*  ARAMSCtrl::getPrdSubstateCode() const
{
    MutexRecLock lock(m_mutState);
    return m_sPrdSubstate.c_str();
}

const char*  ARAMSCtrl::getSbySubstateCode() const
{
    MutexRecLock lock(m_mutState);
    return m_sSbySubstate.c_str();
}

void ARAMSCtrl::getARAMSSubstateDesc(const char* pszSubstateCode,
                                     std::string& sDesc) const
{
    std::list<Table*> lstTable;
    m_pTableMgr->getAllTables(lstTable);

    std::list<Table*>::const_iterator it;
    for (it = lstTable.begin(); it != lstTable.end(); it++)
    {
        const Table* pTable = *it;
        const char* pszTableType = pTable->getTableType();
        if (strcmp(pszTableType, TABLE_ARAMS_CODE) != 0)
        {
            continue;
        }

        SubStateRow subStateRow;
        if (findSubstateRow(pTable, pszSubstateCode, subStateRow))
        {
            sDesc = subStateRow.m_sText;
            return;
        }

        //const std::list<CDataItem>& lstRows = pTable->getRows();
        //std::list<CDataItem>::const_iterator itRow;
        //for (itRow = lstRows.begin(); itRow != lstRows.end(); itRow++)
        //{
        //    const CDataItem& diTableRow = (*itRow);
        //    std::string sCode;
        //    CDataItem diRowVar = diTableRow;
        //    unpackARAMSTableCodeRowDI(diRowVar, sCode, sDesc);
        //    if (sCode.compare(pszSubstateCode) == 0)
        //    {
        //        return;
        //    }
        //}
    }
}


bool ARAMSCtrl::validateSymptom(unsigned int uiSymptomID,   // /*= 0*/,
                                const char* pszSymptomText, // /*= NULL*/,
                                SymptomRow& symptomRow) const
throw (CGEMErrCode)
{
    if (uiSymptomID == 0 && 
        (pszSymptomText == NULL || strlen(pszSymptomText) == 0))
    {
        return true;
    }

    else if (uiSymptomID > 0 && 
            (pszSymptomText == NULL || strlen(pszSymptomText) == 0))
    {
        if (findSymptomRow(uiSymptomID, symptomRow))
        {
            pszSymptomText = symptomRow.m_sText.c_str();
            return true;
        }
    }
    else if (uiSymptomID == 0 && 
            (pszSymptomText != NULL && strlen(pszSymptomText) > 0))
    {
        if (findSymptomRow(pszSymptomText, symptomRow))
        {
            uiSymptomID = symptomRow.m_uiID;
            return true;
        }
    }
    else    // if (uiSymptomID > 0 && 
            //    (pszSymptomText != NULL && strlen(pszSymptomText) > 0)))
    {
        if (findSymptomRow(uiSymptomID, symptomRow))
        {
            if (strcmp(pszSymptomText, symptomRow.m_sText.c_str()) == 0)
            {
                return true;
            }
            else
            {
                return false;
            }
        }
    }
    return false;
}


bool ARAMSCtrl::isExistedSubstate(const char* pszSubstateCode) const
throw (CGEMErrCode)
{
    // is substate existed in ARAMS Substate tables?
    std::list<Table*> lstTable;
    m_pTableMgr->getAllTables(lstTable);

    std::list<Table*>::const_iterator it;
    for (it = lstTable.begin(); it != lstTable.end(); it++)
    {
        const Table* pTable = *it;
        const char* pszTableType = pTable->getTableType();
        if (strcmp(pszTableType, TABLE_ARAMS_CODE) != 0)
        {
            continue;
        }

        if (isExistedSubstate(pTable, pszSubstateCode))
        {
            return true;
        }
    }
    return false;
}

bool ARAMSCtrl::isExistedSubstate(const Table* pTable,
                                  const char* pszSubstateCode) const
throw (CGEMErrCode)
{
    return isFoundSubstateRow(pTable, pszSubstateCode, NULL);
}

/**
*   The member function returns true if the given substate code is found in an 
*   available ARAMS Substate Table; false otherwise. The row of this ARAMS 
*   Substate Table is returned in the SubStateRow structure object.
*
* @param    pszSubstateCode A pointer to the given bufer of the ARAMS Substate
*           Code.
*
* @param    subStateRow A pointer to the given bufer of the ARAMS Substate
*           Code.
*
* @return   true if the given substate code is found in an available ARAMS 
*           Substate Table; false otherwise. 
*/
bool ARAMSCtrl::findSubstateRow(const char* pszSubstateCode,
                                SubStateRow& subStateRow) const
throw (CGEMErrCode)
{
    // is substate existed in ARAMS Substate tables?
    std::list<Table*> lstTable;
    m_pTableMgr->getAllTables(lstTable);

    std::list<Table*>::const_iterator it;
    for (it = lstTable.begin(); it != lstTable.end(); it++)
    {
        const Table* pTable = *it;
        const char* pszTableType = pTable->getTableType();
        if (strcmp(pszTableType, TABLE_ARAMS_CODE) != 0)
        {
            continue;
        }

        if (isFoundSubstateRow(pTable, pszSubstateCode, &subStateRow))
        {
            return true;
        }
    }
    return false;
}


bool ARAMSCtrl::findSubstateRow(const Table* pTable,
                                const char* pszSubstateCode,
                                SubStateRow& subStateRow) const
throw (CGEMErrCode)
{
    return isFoundSubstateRow(pTable, pszSubstateCode, &subStateRow);
}


bool ARAMSCtrl::isFoundSubstateRow(const Table* pTable,
                                   const char* pszSubstateCode,
                                   SubStateRow* pSubStateRow /*=NULL*/) const
throw (CGEMErrCode)
{
    const std::list<CDataItem>& lstRows = pTable->getRows();
    std::list<CDataItem>::const_iterator itRow;
    for (itRow = lstRows.begin(); itRow != lstRows.end(); itRow++)
    {
        const CDataItem& diTableRow = (*itRow);
        std::string sCode;
        std::string sDescText;
        CDataItem diRowVar = diTableRow;
        ARAMSCtrl::unpackARAMSTableCodeRowDI(diRowVar, sCode, sDescText);
        if (sCode.compare(pszSubstateCode) == 0)
        {
            if (pSubStateRow)
            {
                pSubStateRow->m_sCode = sCode;
                pSubStateRow->m_sText = sDescText;
            }
            return true;
        }
    }
    return false;
}


bool ARAMSCtrl::isExistedSymptomID(unsigned int uiSymptomID) const
throw (CGEMErrCode)
{
    std::list<Table*> lstTable;
    m_pTableMgr->getAllTables(lstTable);

    std::list<Table*>::const_iterator it;
    for (it = lstTable.begin(); it != lstTable.end(); it++)
    {
        const Table* pTable = *it;
        const char* pszTableType = pTable->getTableType();
        if (strcmp(pszTableType, TABLE_ARAMS_SYMPTOM) != 0)
        {
            continue;
        }

        if (isExistedSymptomID(pTable, uiSymptomID))
        {
            return true;
        }
    }
    return false;
}

bool ARAMSCtrl::isExistedSymptomID(const Table* pTable,
                                   unsigned int uiSymptomID) const
throw (CGEMErrCode)
{
    return isFoundSymptomRow(pTable, uiSymptomID, NULL);
}

bool ARAMSCtrl::isExistedSymptomText(const Table* pTable,
                                     const char* pszSymptomText) const
throw (CGEMErrCode)
{
    return isFoundSymptomRow(pTable, pszSymptomText, NULL);
}


bool ARAMSCtrl::findSymptomRow(unsigned int uiSymptomID,
                               SymptomRow& symptomRow) const
throw (CGEMErrCode)
{
    // is symptom existed in ARAMS Symptom tables?
    std::list<Table*> lstTable;
    m_pTableMgr->getAllTables(lstTable);

    std::list<Table*>::const_iterator it;
    for (it = lstTable.begin(); it != lstTable.end(); it++)
    {
        const Table* pTable = *it;
        const char* pszTableType = pTable->getTableType();
        if (strcmp(pszTableType, TABLE_ARAMS_SYMPTOM) != 0)
        {
            continue;
        }

        if (isFoundSymptomRow(pTable, uiSymptomID, &symptomRow))
        {
            return true;
        }
    }
    return false;
}

bool ARAMSCtrl::findSymptomRow(const char* pszSymptomText,
                               SymptomRow& symptomRow) const
                               throw (CGEMErrCode)
{
    // is substate existed in ARAMS Substate tables?
    std::list<Table*> lstTable;
    m_pTableMgr->getAllTables(lstTable);

    std::list<Table*>::const_iterator it;
    for (it = lstTable.begin(); it != lstTable.end(); it++)
    {
        const Table* pTable = *it;
        const char* pszTableType = pTable->getTableType();
        if (strcmp(pszTableType, TABLE_ARAMS_SYMPTOM) != 0)
        {
            continue;
        }

        if (isFoundSymptomRow(pTable, pszSymptomText, &symptomRow))
        {
            return true;
        }
    }
    return false;
}

bool ARAMSCtrl::findSymptomRow(const Table* pTable,
                               const char* pszSymptomText,
                               SymptomRow& symptomRow) const
                               throw (CGEMErrCode)
{
    return isFoundSymptomRow(pTable, pszSymptomText, &symptomRow);
}

bool ARAMSCtrl::findSymptomRow(const Table* pTable,
                               unsigned int uiSymptomID,
                               SymptomRow& symptomRow) const
throw (CGEMErrCode)
{
    return isFoundSymptomRow(pTable, uiSymptomID, &symptomRow);
}

bool ARAMSCtrl::isFoundSymptomRow(const Table* pTable,
                                  unsigned int uiSymptomID,
                                  SymptomRow* pSymptomRow /*=NULL*/) const
throw (CGEMErrCode)
{
    const std::list<CDataItem>& lstRows = pTable->getRows();
    std::list<CDataItem>::const_iterator itRow;
    for (itRow = lstRows.begin(); itRow != lstRows.end(); itRow++)
    {
        const CDataItem& diTableRow = (*itRow);
        unsigned int uiID;
        std::string sIndicator;
        std::string sText;
        CDataItem diRow = diTableRow;
        ARAMSCtrl::unpackARAMSTableSympRowDI(diRow, uiID, sIndicator, sText);
        std::string sCode;
        if (uiID == uiSymptomID)
        {
            if (pSymptomRow)
            {
                pSymptomRow->m_uiID = uiID;
                pSymptomRow->m_sIndicator = sIndicator;
                pSymptomRow->m_sText = sText;
            }
            return true;
        }
    }
    return false;
}
bool ARAMSCtrl::isFoundSymptomRow(const Table* pTable,
                                  const char* pszSymptomText,
                                  SymptomRow* pSymptomRow /*=NULL*/) const
throw (CGEMErrCode)
{
    const std::list<CDataItem>& lstRows = pTable->getRows();
    std::list<CDataItem>::const_iterator itRow;
    for (itRow = lstRows.begin(); itRow != lstRows.end(); itRow++)
    {
        const CDataItem& diTableRow = (*itRow);
        unsigned int uiID;
        std::string sIndicator;
        std::string sText;
        CDataItem diRow = diTableRow;
        ARAMSCtrl::unpackARAMSTableSympRowDI(diRow, uiID, sIndicator, sText);
        std::string sCode;
        if (sText.compare(pszSymptomText) == 0)
        {
            if (pSymptomRow)
            {
                pSymptomRow->m_sIndicator = uiID;
                pSymptomRow->m_sIndicator = sIndicator;
                pSymptomRow->m_sText = sText;
            }
            return true;
        }
    }
    return false;
}


bool ARAMSCtrl::canSwitchTo(const char* pszNewSubstateCode,
                            bool bEqDetect)
throw (CGEMErr)
{
    if (!isValidSubstateCode(pszNewSubstateCode))
        return false;

    eARAMSState nNewBasicState = getARAMSBasicState(pszNewSubstateCode);

    return canSwitchTo(nNewBasicState, bEqDetect);
}

//private;
bool    ARAMSCtrl::canSwitchTo(eARAMSState nNewBasicState,
                               bool bEqDetect) const
throw (CGEMErr)
{
    if (!bEqDetect) // user-select
        return true;

    bool bRight = false;

    eARAMSState CurBasicState = getARAMSBasicState(m_sCurSubstate.c_str());
    if (CurBasicState == PRODUCTIVE)
    {
        // Transitions 4, 5, 13
        // 4    Equipment detects a standby condition.
        if (nNewBasicState == STANDBY)
        {
            bRight = true;
        }
        // 5    Equipment detects an exception.
        else if (nNewBasicState == UNSCHEDULED_DOWNTIME)
        {
            bRight = true;
        }
        // 13 Equipment detects a change in productive conditions.
        if (nNewBasicState == PRODUCTIVE)
        {
            bool bSubstateSelect;
            getVarValue("AramsSubstateSelect", &bSubstateSelect);
            bRight = bSubstateSelect;
        }
    }

    else if (CurBasicState == STANDBY)
    {
        // Transitions 3, 7, 9, 12

        // 3 Equipment detects that all its production criteria are satisfied.
        if (nNewBasicState == PRODUCTIVE)
            bRight = true;

        // 7 Equipment detects fault condition.
        else if (nNewBasicState == UNSCHEDULED_DOWNTIME)
            bRight = true;

        // 9    A monitored parameter has reached a pre-defined limit.
        else if (nNewBasicState == SCHEDULED_DOWNTIME)
        {
            bool bEnableTransition_09 = true;
            //getVarValue("AramsEnableTransition_09", &bEnableTransition_09);
            bRight = bEnableTransition_09;
        }

        //12    Equipment detects a change in standby conditions. 
        else if (nNewBasicState == STANDBY)
        {
            bool bSubstateSelect;
            getVarValue("AramsSubstateSelect", &bSubstateSelect);
            bRight = bSubstateSelect;
        }
        return true;
    }

    else if (CurBasicState == ENGINEERING)
    {
        // Transition 14
        //14 Equipment detects a fault condition.
        if (nNewBasicState == UNSCHEDULED_DOWNTIME)
        {
            bool bEngInterrupt = false;
            getVarValue("AramsEngInterrupt", &bEngInterrupt);
            bRight = bEngInterrupt;
        }
    }

    else if (CurBasicState == SCHEDULED_DOWNTIME)
    {
        //return false; // No transitions
    }

    else if (CurBasicState == UNSCHEDULED_DOWNTIME)
    {
        // Transitions 6, 8, 15
        // All fault conditions have been cleared.

        if (nNewBasicState == PRODUCTIVE)
        {
            // Transitions 6
            if (m_nTransition == 5)
            {
                bool bPrdRecovery = false;
                getVarValue("AramsPrdRecovery", &bPrdRecovery );
                bRight = bPrdRecovery;
            }
        }
        else if (nNewBasicState == STANDBY)
        {
            // Transitions 8
            if (m_nTransition == 7)
            {
                bool bSbyRecovery = false;
                getVarValue("AramsSbyRecovery", &bSbyRecovery );
                bRight = bSbyRecovery;
            }
        }
        else if (nNewBasicState == ENGINEERING)
        {
            // Transitions 15
            if (m_nTransition == 14)
            {
                bool bEngRecovery = false;
                getVarValue("AramsEngRecovery", &bEngRecovery );
                bool bEngInterrupt = false;
                getVarValue("AramsEngInterrupt", &bEngInterrupt );
                bRight = bEngRecovery && bEngInterrupt;
            }
        }
    }
    else if (CurBasicState == NON_SCHEDULED_TIME)
    {
        //return false; // No transitions
    }

    return bRight;
}

//public:
bool ARAMSCtrl::switchTo(const char* pszNewSubstateCode, 
                         bool bEqDetect, 
                         unsigned int uiSymptomID /*= 0*/,
                         const char* pszSymptomText /*= NULL*/,
                         DowntimeData* pDowntimeData /*= NULL*/,
                         bool bCheckCode /*=false*/)
throw (CGEMErr)
{
    const char* pCurTimestamp = NULL;

    if (bCheckCode && !isExistedSubstate(pszNewSubstateCode))
        return false;

    SymptomRow symptomRow;
    if (!bEqDetect && bCheckCode && ((uiSymptomID != 0) || 
        ((pszSymptomText != NULL) && strlen(pszSymptomText) == 0)))
    {
        if (validateSymptom(uiSymptomID, pszSymptomText, symptomRow))
        {
            uiSymptomID = symptomRow.m_uiID;
            pszSymptomText = symptomRow.m_sText.c_str();
        }
        else 
        {
            return false;
        }
    }

    return switchTo(pszNewSubstateCode, pCurTimestamp, bEqDetect, 
        uiSymptomID, pszSymptomText, pDowntimeData);
}

//private:
bool ARAMSCtrl::switchTo(const char* pszNewSubstateCode, 
                         const char* pszCurTimestamp,
                         bool bEqDetect,
                         unsigned int uiSymptomID /*= 0*/,
                         const char* pszSymptomText /*= NULL*/,
                         DowntimeData* pDowntimeData /*= NULL*/,
                         bool bCheckCode /*=false*/)
throw (CGEMErr)
{
    // LastPowerdown:= PowerdownTime
    // PowerdownTime:= Clock
    // Elapsed time before powerdown = LastPowerdown - ARAMSTimestamp (t6 - t0)
    // ARAMSTimestamp:= LastPowerdown (t6) 
    // PrevARAMSState:= ARAMSState ("1100") 
    // ARAMSState:= "5000" ("UDT")
    // PrdTime:= PrdTime + elapsed time (t6-t0)

    char szCurSubstate[CODE_F + 1];
    strcpy(szCurSubstate, pszNewSubstateCode);
    char* pszCurSubstate = szCurSubstate;

    MutexRecLock lock(m_mutState);

    if (!canSwitchTo(pszNewSubstateCode, bEqDetect))
        return false;

    if (!pszCurTimestamp)
    {
        //cals one time only from init
        const char* pszActState = m_sCurSubstate.c_str();
        if (!onBeforeStateChange(pszActState, pszNewSubstateCode))
            return false;
    }

    if (m_nTransition == 1)
    {
        // Initialized PrdSubstate to "1000" at Transition 1.
        setPrdSubstate("1000");
    }

    correctMNFSubstate(pszCurSubstate, bEqDetect);

    // set previous ARAMS State by current substate.
    setPrevSubstate(m_sCurSubstate.c_str());
    char szPrevTimestamp[CLOCK_F + 1];
  //SECS_COUNT nCount = getVarValue("AramsARAMSTimestamp", szPrevTimestamp);
    SECS_COUNT nCount = getVarValue("AramsARAMSTimestampNVM", szPrevTimestamp);
    szPrevTimestamp[nCount] = '\0';
    if (!isValidTimestamp(szPrevTimestamp))
    {
//        strcpy(szPrevTimestamp, "0000000000000000");
        getTimestamp(szPrevTimestamp);
    }

    // set current ARAMS State and description
    setCurSubstate(pszCurSubstate);

    // set current substate time 
    char szCurTimestamp[CLOCK_F + 1];
    if (pszCurTimestamp)
    {
        strncpy(szCurTimestamp, pszCurTimestamp, CLOCK_F);
        szCurTimestamp[CLOCK_F] = '\0';
    }
    else
    {
        getTimestamp(szCurTimestamp);
        pszCurTimestamp = szCurTimestamp;
    }
    setVarValue("AramsARAMSTimestampNVM", szCurTimestamp, strlen(szCurTimestamp));
    setVarValue("AramsARAMSTimestamp", szCurTimestamp, strlen(szCurTimestamp));

    eARAMSState nPrevBasicState = getARAMSBasicState(m_sPrevSubstate.c_str());
    eARAMSState nCurBasicState = getARAMSBasicState(m_sCurSubstate.c_str());

    //if (bEqDetect)
    //    changeTransitionNum(nPrevBasicState, nCurBasicState);
    //else
    //    m_nTransition = 10; // user defined transition.

    // set PrdState if new state is PRODUCTIVE
    if (nCurBasicState == PRODUCTIVE && !bEqDetect)
    {
        setPrdSubstate(pszCurSubstate);
    }

    // set Symptom data
    if (bEqDetect)
        uiSymptomID = 0;
    if (uiSymptomID == 0)
        pszSymptomText = "";
    setSymptomVars(uiSymptomID, pszSymptomText);

    // Accumulators are used.
    calculateAccums(m_sPrevSubstate.c_str(), szPrevTimestamp, pszCurTimestamp);

    if (nCurBasicState == SCHEDULED_DOWNTIME ||
        nCurBasicState == UNSCHEDULED_DOWNTIME)
    {
        if (pDowntimeData)
        {
            setDowntimeVars(pDowntimeData->m_uiAlarmID,
                pDowntimeData->m_sAlarmText.c_str(), 
                pDowntimeData->m_sDowntimeData.c_str());
        }
    }
    else
    {
        resetDowntimeVars();
    }

    // Downtime triggering
    if (isDowntimeEvent())
    {
        incrementDTEventCtr();
    }
    
    // reset substate code value for STANDBY state
//    if (BasicNewState == STANDBY)
    {
        const char* pszSbySubstateCode = getARAMSBasicStateCode(STANDBY);
        setSbySubstate(pszSbySubstateCode);
    }
    
    //  Date:           11/4/2007
    //  Author:         Armen Margaryan
    //  Comment:        moved the commented block below here.
    if (bEqDetect)
        changeTransitionNum(nPrevBasicState, nCurBasicState);
    else
        m_nTransition = 10; // user defined transition.

    if (m_nTransition != 1)
    {
        std::string sTransition;
        format(sTransition, "ARAMSTrans%02d", m_nTransition);
        noteEvent(sTransition.c_str());

        noteEvent("ARAMSStateChange");

        onAfterStateChange(m_sPrevSubstate.c_str(), m_sCurSubstate.c_str());
    }

    //  Date:           11/4/2007
    //  Author:         Armen Margaryan
    //  Comment:        commented out the block below.
    
    /*
    if (bEqDetect)
        changeTransitionNum(nPrevBasicState, nCurBasicState);
    else
        m_nTransition = 10; // user defined transition.
    */
    
    return true;
}

void ARAMSCtrl::correctMNFSubstate(char* pszNewSubstateCode,
                                   bool bEqDetect)
throw (CGEMErr)
{
    // Correct MANUFACTURING Substate in value, which is dependent on 
    // SubstateSelect variable value.

    eARAMSState NewBasicState = getARAMSBasicState(pszNewSubstateCode);

    if (NewBasicState == PRODUCTIVE ||
        NewBasicState == STANDBY)
    {
        //the equipment is responsible for determining when its production
        //criteria are satisfied.
        //if (!bEqDetect && (NewBasicState == PRODUCTIVE))
        if (!bEqDetect && (strcmp(pszNewSubstateCode, "1000") == 0))// NewBasicState == PRODUCTIVE))
        {
            strcpy(pszNewSubstateCode, m_sPrdSubstate.c_str());
        }

        bool bSubstateSelect = false;
        getVarValue("AramsSubstateSelect", &bSubstateSelect);
        if (bEqDetect && !bSubstateSelect)
        {
            strcpy(pszNewSubstateCode, getARAMSBasicStateCode(pszNewSubstateCode));
        }
    }
}

void ARAMSCtrl::changeTransitionNum(eARAMSState PrevBasicState,
                                    eARAMSState CurBasicState)
{
    if (PrevBasicState == PRODUCTIVE)
    {
        // Transitions 4, 5, 13
        // 4    Equipment detects a standby condition.
        if (CurBasicState == STANDBY)
            m_nTransition = 4;

        // 5    Equipment detects an exception.
        else if (CurBasicState == UNSCHEDULED_DOWNTIME)
            m_nTransition = 5;

        // 13 Equipment detects a change in productive conditions.
        if (CurBasicState == PRODUCTIVE)
            m_nTransition = 13;
    }
    else if (PrevBasicState == STANDBY)
    {
        // Transitions 3, 7, 9, 12

        // 3 Equipment detects that all its production criteria are satisfied.
        if (CurBasicState == PRODUCTIVE)
            m_nTransition = 3;

        // 7 Equipment detects fault condition.
        else if (CurBasicState == UNSCHEDULED_DOWNTIME)
            m_nTransition = 7;

        // 9    A monitored parameter has reached a pre-defined limit.
        else if (CurBasicState == SCHEDULED_DOWNTIME)
            m_nTransition = 9;

        //12    Equipment detects a change in standby conditions. 
        else if (CurBasicState == STANDBY)
        {
            m_nTransition = 12;
        }
}
    else if (PrevBasicState == ENGINEERING)
    {
        // Transition 14
        //14 Equipment detects a fault condition.
        if (CurBasicState == UNSCHEDULED_DOWNTIME)
            m_nTransition = 14;
    }
    else if (PrevBasicState == SCHEDULED_DOWNTIME)
    {
        // No transitions
    }
    else if (PrevBasicState == UNSCHEDULED_DOWNTIME)
    {
        // Transitions 6, 8, 15
        // All fault conditions have been cleared.

        if (CurBasicState == PRODUCTIVE)
            m_nTransition = 6;
        else if (CurBasicState == STANDBY)
            m_nTransition = 8;
        else if (CurBasicState == ENGINEERING)
            m_nTransition = 15;
    }
    else if (CurBasicState == NON_SCHEDULED_TIME)
    {
        // No transitions
    }
}

int ARAMSCtrl::getTransition() const
{
    return m_nTransition;
}


bool ARAMSCtrl::isValidTimestamp(const char* pTimestamp) const
throw (CGEMErr)
{
    bool bIsValid = false;
    struct tm when;
    getLCTimeByStamp(pTimestamp, &when);
    struct tm* pLCTime =  &when;

    if ((pLCTime->tm_mon  >= 0 && pLCTime->tm_mon  <= 11) && 
        (pLCTime->tm_mday >= 1 && pLCTime->tm_mday <= 31) &&
        (pLCTime->tm_hour >= 0 && pLCTime->tm_hour <= 23) &&
        (pLCTime->tm_min  >= 0 && pLCTime->tm_min  <= 59) &&
        (pLCTime->tm_sec  >= 0 && pLCTime->tm_sec  <= 59) 
        )
        bIsValid = true;

    return bIsValid;
}
//
//bool ARAMSCtrl::isChangedBasicState() const
//{
//    eARAMSState nCurBasicState = getARAMSBasicState(m_sCurSubstate.c_str());
//    eARAMSState nPrevBasicState = getARAMSBasicState(m_sPrevSubstate.c_str());
//    if (nCurBasicState != nPrevBasicState)
//        return true;    
//    else
//        return false;
//
//}

bool ARAMSCtrl::isDowntimeEvent() const
{
    // 4.1.5 downtime event - a detectable occurrence significant to the 
    //equipment that causes the equipment to go from an uptime state to either 
    // a SCHEDULED DOWNTIME or an UNSCHEDULED DOWNTIME state.
    eARAMSState nBasicPrevState = getARAMSBasicState(m_sPrevSubstate.c_str());
    eARAMSState nBasicCurState = getARAMSBasicState(m_sCurSubstate.c_str());
    bool bIsDowntimeEvent = (nBasicPrevState == STANDBY || 
                             nBasicPrevState == PRODUCTIVE ||
                             nBasicPrevState == ENGINEERING) &&
                            (nBasicCurState  == SCHEDULED_DOWNTIME || 
                             nBasicCurState  == UNSCHEDULED_DOWNTIME);

    return bIsDowntimeEvent;
}

bool ARAMSCtrl::isDowntimeAlarm() const
{
    // 11.2.8 DowntimeAlarm - Identifier of the most recent alarm or exception 
    // triggering an equipment-initiated transition to SCHEDULED DOWNTIME or 
    // UNSCHEDULED DOWNTIME from the PRODUCTIVE or STANDBY states.
    //
    // This value is reset to zero for all other ARAMS state transitions to 
    // indicate "no associated alarm/exception". Form: unsigned integer.
    bool bDowntimeAlarm = 
        isDowntimeEvent() && 
        (getARAMSBasicState(m_sPrevSubstate.c_str()) != ENGINEERING);
    return bDowntimeAlarm;
}

bool ARAMSCtrl::isFailureOccurred() const
{
    // 4.1.5 downtime event - a detectable occurrence significant to the equipment
    // that causes the equipment to go from an uptime state to either 
    // a scheduled or an unscheduled downtime state.
    //
    // 4.1.6 failure - any unscheduled downtime event that changes the equipment 
    // to a condition where it cannot perform its intended function.
    //
    // 8.3.2.6.1 Any transition from PRODUCTIVE to UNSCHEDULED DOWNTIME, 
    // whether equipment or user initiated, counts as a SEMI E10 failure.
    // Equipment detects an exception.  (fault)
    bool bFailure = isDowntimeEvent() &&
        (getARAMSBasicState(m_sCurSubstate.c_str()) == UNSCHEDULED_DOWNTIME);
    return bFailure;
}

bool ARAMSCtrl::isInterruptionCtr() const
{
    // 11.5.5 InterruptionCtr - The number of transitions to UNSCHEDULED 
    // DOWNTIME from PRODUCTIVE. 
    // NOTE 20: This includes the equipment-initiated Transition 5, 
    // a user-initiated transition covered by Transition 10, and the powerdown 
    // Transition 11, when occurring from PRODUCTIVE.
    bool bInterruptionCtr = false;
    eARAMSState nBasicCurState = getARAMSBasicState(m_sCurSubstate.c_str());
    eARAMSState nBasicPrevState = getARAMSBasicState(m_sPrevSubstate.c_str());
    if ((nBasicPrevState == PRODUCTIVE) &&
        (nBasicCurState  == UNSCHEDULED_DOWNTIME))
    {
        bInterruptionCtr = true;
    }
    return bInterruptionCtr;
}

void ARAMSCtrl::setDowntimeVars(unsigned int uiDowntimeAlarm,
                                const char* pDowntimeAlarmText,
                                const char* pDowntimeData)
throw (CGEMErr)
{
    // Downtime triggering
    setVarValue("AramsDowntimeAlarm", &uiDowntimeAlarm);
    setVarValue("AramsDowntimeAlarmText", pDowntimeAlarmText, 
        strlen(pDowntimeAlarmText));
    setVarValue("AramsDowntimeData", pDowntimeData, strlen(pDowntimeData));
}

void ARAMSCtrl::resetDowntimeVars()
throw (CGEMErr)
{
    unsigned int uiDowntimeAlarm = 0;
    setVarValue("AramsDowntimeAlarm", &uiDowntimeAlarm);
    setVarValue("AramsDowntimeAlarmText", "", 0);
    setVarValue("AramsDowntimeData", "", 0);
}

void ARAMSCtrl::signalCompletion()
{
	MutexLock lock(m_mutQuit);
	m_bQuit = true;
	m_evtQuit.broadcast();// .signal();
}

void* ARAMSCtrl::thPollPowerLoss(void* pvParam)
{
    ARAMSCtrl* pPrm = (ARAMSCtrl*)pvParam;
    assert(pPrm != NULL);
    
    MutexLock lock(pPrm->m_mutQuit);
    while(!pPrm->m_bQuit)
    {
        if (pPrm->m_evtQuit.wait(pPrm->m_mutQuit, ARAMS_UPDATE_PERIOD))
        {
            if(pPrm->m_bQuit)
            {
                break;
            }
        }

        try
        {
            char szTimestamp[CLOCK_F + 1];
            pPrm->getTimestamp(szTimestamp);
            pPrm->setVarValue("AramsPowerdownTime", szTimestamp, 
                strlen(szTimestamp));
            pPrm->setVarValue("AramsPowerdownTimeNVM", szTimestamp, 
                strlen(szTimestamp));
        }
        catch(CGEMErr& E)
        {
            pPrm->onError("ARAMSCtrl", E.what());
        }
    }
	return NULL;
}

void* ARAMSCtrl::thCurStateTimeCalc(void* pvParam)
{
    ARAMSCtrl* pPrm = (ARAMSCtrl*)pvParam;
    assert(pPrm != NULL);

    MutexLock lock(pPrm->m_mutQuit);
    while(!pPrm->m_bQuit)
    {
        if (pPrm->m_evtQuit.wait(pPrm->m_mutQuit, ARAMS_UPDATE_CUR_STATE_TIME))
        {
            if(pPrm->m_bQuit)
            {
                break;
            }
        }

        pPrm->updateCurStateTime(ARAMS_UPDATE_CUR_STATE_TIME);

    }
    return NULL;
}

void ARAMSCtrl::updateCurStateTime(unsigned int uiTime)
{
    MutexLock lock(m_mutAccum);
    m_uiCurStateTime += uiTime/1000;
}


Table* ARAMSCtrl::getTable(const char* pszTableObjSpec) const
throw (CGEMErrCode)
{
    std::string sTableType;
    Table::retrieveTableType(pszTableObjSpec, sTableType);
    const char* pszTableType = sTableType.c_str();

    std::string sTableID;
    Table::retrieveTableID(pszTableObjSpec, sTableID);
    const char* pszTableID = sTableID.c_str();

    return m_pTableMgr->getTable(pszTableType, pszTableID);
}

void  ARAMSCtrl::getTimestamp(char* pszTimestamp) const
throw (CGEMErr)
{
    char szGemDateTime[CLOCK_F + 1];
    SECS_COUNT nCount = getVarValue("GemDateTime", szGemDateTime);
    szGemDateTime[nCount] = '\0';
    if (nCount == 16)
    {
        strcpy(pszTimestamp, szGemDateTime);
    }
    else if (nCount == 12)
    {
        sprintf(pszTimestamp, "20%s00", szGemDateTime);
    }
    else
    {
        strcpy(pszTimestamp, "0000000000000000");
    }
}

void ARAMSCtrl::getLCTimeByStamp(const char* pTimestamp,
                                 struct tm* pWhen) const
throw (CGEMErr)
{
    // static struct tm when;
    char aa[5];

    unsigned char ucGemTimeFormat = 0;
    getVarValue("GemTimeFormat", &ucGemTimeFormat);

    if (ucGemTimeFormat)
    {
        strncpy(aa, pTimestamp, 4);   
        aa[4] = '\0';

        pWhen->tm_year = atoi(aa) - 1900;
    }
    else
    {
        strncpy(aa, pTimestamp, 2);   
        aa[4] = '\0';
        pWhen->tm_year = atoi(aa);
    }

    strncpy(aa, pTimestamp + 4, 2);   
    aa[2] = '\0';

    pWhen->tm_mon = atoi(aa) - 1;

    //Day of month (1 ? 31)
    strncpy(aa, pTimestamp + 6, 2);   
    aa[2] = '\0';

    pWhen->tm_mday = atoi(aa);

    //tm_hour Hours since midnight (0 - 23) 
    strncpy(aa, pTimestamp + 8, 2);   
    aa[2] = '\0';

    pWhen->tm_hour = atoi(aa);

    // tm_min Minutes after hour (0 - 59) 
    strncpy(aa, pTimestamp + 10, 2);   
    aa[2] = '\0';

    pWhen->tm_min = atoi(aa);

    // tm_sec Seconds after minute (0 - 59) 
    strncpy(aa, pTimestamp + 12, 2);   
    aa[2] = '\0';

    pWhen->tm_sec = atoi(aa);
}

time_t  ARAMSCtrl::getTimeByStamp(const char* pTimestamp) const
throw (CGEMErr)
{
    struct tm when = {0};
    getLCTimeByStamp(pTimestamp, &when);

    time_t result = mktime( &when );
    return result;
}

void ARAMSCtrl::packARAMSTableAttrDI(CDataItem& diTableAttr,
                                     const char* pszAttrName,
                                     unsigned int uiAttrValue)
throw (CGEMErr)
{
    try
    {
    diTableAttr.SetFirstValue(SEMI_L, NULL, 2);
    diTableAttr.SetNextValue(SEMI_A, pszAttrName, strlen(pszAttrName));
    diTableAttr.SetNextValue(SEMI_U4, &uiAttrValue, 1);
    }
    catch(SECSError::SECS_error)
    {
        throw CGEMErr("Unable to set ARAMS Table Attribute, SECS error!"); 
    }
}

void ARAMSCtrl::packARAMSTableCodeRowDI(CDataItem& diTableRow,
                                        const char* pszCode,
                                        const char* pszText)
throw (CGEMErr)
{
    try
    {
        // TableRow
        unsigned int uiNumCols = 2;
        diTableRow.SetFirstValue(SEMI_L, NULL, uiNumCols);
        //TableElem
        diTableRow.SetNextValue(SEMI_A, pszCode, strlen(pszCode));
        diTableRow.SetNextValue(SEMI_A, pszText, strlen(pszText));
    }
    catch(SECSError::SECS_error)
    {
        throw CGEMErr("Unable to pack ARAMS Substate Table row, SECS error!"); 
    }
}

void ARAMSCtrl::packARAMSTableSympRowDI(CDataItem& diTableRow,
                                        unsigned int uiID,
                                        const char* pszIndicator,
                                        const char* pszText)
throw (CGEMErr)
{
    try
    {
        CDataItem* pdiTableRow = &diTableRow;
        // TableRow
        unsigned int uiNumCols = 3;
        pdiTableRow->SetFirstValue(SEMI_L, NULL, uiNumCols);

        //TableElem
        pdiTableRow->SetNextValue(SEMI_U4, &uiID, 1);
        pdiTableRow->SetNextValue(SEMI_A, pszIndicator, strlen(pszIndicator));
        pdiTableRow->SetNextValue(SEMI_A, pszText, strlen(pszText));
    }
    catch(SECSError::SECS_error)
    {
        throw CGEMErr("Unable to pack ARAMS Symptom Table row, SECS error!"); 
    }
}

void ARAMSCtrl::unpackARAMSTableCodeRowDI(CDataItem& diTableRow,
                                          std::string& sCode,
                                          std::string& sText) //const
throw (CGEMErr)
{
    try
    {
        // TableRow
        diTableRow.GetFirstValue(SEMI_L);

        //TableElem
        char pszValue[LONG_F + 1];
        eSEMISecsType nSEMISecsType = diTableRow.GetCurDataType();
        SECS_COUNT nCount = diTableRow.GetCurDataLength();
        nCount = diTableRow.GetNextValue(SEMI_A, pszValue);
        pszValue[nCount] = '\0';

        sCode = pszValue;

        nSEMISecsType = diTableRow.GetCurDataType();
        nCount = diTableRow.GetCurDataLength();
        nCount = diTableRow.GetNextValue(SEMI_A, pszValue);
        
        pszValue[nCount] = '\0';

        sText = pszValue;
    }
    catch(SECSError::SECS_error)
    {
        throw CGEMErr("Unable to unpack row of ARAMS Substate Table, SECS error!");
    }
}

void ARAMSCtrl::unpackARAMSTableSympRowDI(CDataItem& diTableRow,
                                       unsigned int& uiID,
                                       std::string& sIndicator,
                                       std::string& sText) //const
throw (CGEMErr)
{
    try
    {
        CDataItem* pdiTableRow = &diTableRow;
        // TableRow
        
        pdiTableRow->GetFirstValue(SEMI_L);

        //TableElem
        pdiTableRow->GetNextValue(SEMI_U4, &uiID);

        char pszValue[LONG_F + 1];
        eSEMISecsType nSEMISecsType = pdiTableRow->GetCurDataType();
        SECS_COUNT nCount = pdiTableRow->GetCurDataLength();
        nCount = pdiTableRow->GetNextValue(SEMI_A, pszValue);
        pszValue[nCount] = '\0';

        sIndicator = pszValue;

        nSEMISecsType = pdiTableRow->GetCurDataType();
        nCount = pdiTableRow->GetCurDataLength();
        nCount = pdiTableRow->GetNextValue(SEMI_A, pszValue);
        
        pszValue[nCount] = '\0';

        sText = pszValue;
    }
    catch(SECSError::SECS_error)
    {
        throw CGEMErr("Unable to unpack row of ARAMS Symptom Table, SECS error!");
    }
}

bool ARAMSCtrl::isValidSubsTable(const char* pszObjSpec,
                                 std::string& sTableType,
                                 std::string& sTableID)
throw (CGEMErrCode)
{
    Table::retrieveTableType(pszObjSpec, sTableType);
    if (strcmp(sTableType.c_str(), TABLE_ARAMS_CODE))
        return false;

    Table::retrieveTableID(pszObjSpec, sTableID);
    return true;
}

bool ARAMSCtrl::isValidSympTable(const char* pszObjSpec,
                                 std::string& sTableType, 
                                 std::string& sTableID)
throw (CGEMErrCode)
{
    Table::retrieveTableType(pszObjSpec, sTableType);
    if (strcmp(sTableType.c_str(), TABLE_ARAMS_SYMPTOM))
        return false;

    Table::retrieveTableID(pszObjSpec, sTableID);
    return true;
}

const CDataItem* ARAMSCtrl::getSubstateRowDI(const Table* pARAMSTable,
                                             const char* pszCodeKey) const
throw (CGEMErr)
{
    const CDataItem* pdiRow = NULL;
    const std::list<CDataItem>& lstRows = pARAMSTable->getRows();
    std::list<CDataItem>::const_iterator it;
    for (it = lstRows.begin(); it != lstRows.end(); it++)
    {
        const CDataItem& diRow = (*it);
        std::string sCode;
        std::string sText;
        CDataItem diRowVar = diRow;
        unpackARAMSTableCodeRowDI(diRowVar, sCode, sText);

        if (strcmp(pszCodeKey, sCode.c_str()) == 0)
        {
            pdiRow = &diRow;
            break;
        }
    }
    return pdiRow;
}

const CDataItem* ARAMSCtrl::getSymptomRowDI(Table* pARAMSTable,
                                            unsigned int uiIDKey) const
throw (CGEMErr)
{
    const CDataItem* pdiRow = NULL;
    const std::list<CDataItem>& lstRows = pARAMSTable->getRows();
    std::list<CDataItem>::const_iterator it;
    for (it = lstRows.begin(); it != lstRows.end(); it++)
    {
        const CDataItem& diRow = *it;
        unsigned int uiID;
        std::string sIndicator;
        std::string sText;
        CDataItem diRowVar = diRow;
        unpackARAMSTableSympRowDI(diRowVar, uiID, sIndicator, sText);
        if (uiIDKey == uiID)
        {
            pdiRow = &diRow;
            break;
        }
    }
    return pdiRow;
}

void ARAMSCtrl::getEqRealibility(double& dMTBFp, double& dEqMTBFp, 
                                 double& dMCBF, double& dEqMCBF)  const
throw (CGEMErr)
{
    // get needing values
    
    unsigned int uiValue = 0;

    // productive time (Time in PRODUCTIVE).
    unsigned int uiProductive = 0;
    getVarValue("AramsPrdTime", &uiProductive);

    getVarValue("AramsCycleCtr", &uiValue);
    unsigned int uiCycleCtr = uiValue;

    //# of failures that occur during productive time
    unsigned int uiInterruptionss = 0;
    getVarValue("AramsInterruptionCtr", &uiInterruptionss);
    
    //# of equipment-related failures that occur during productive time
    unsigned int uiEqRelInterruptionss = 0;
    getVarValue("AramsEqRelInterruptionCtr", &uiEqRelInterruptionss); //??

    unsigned int uiFails = 0;
    getVarValue("AramsFailureCtr",  &uiFails);

    unsigned int uiEqRelFails = 0;
    getVarValue("AramsEqRelFailureCtr", &uiEqRelFails);
    
    // get EQUIPMENT RELIABILITY parameters
    dMTBFp    = getMeanEstimate(uiProductive, uiInterruptionss);
    dEqMTBFp  = getMeanEstimate(uiProductive, uiEqRelInterruptionss);
    dMCBF     = getMeanEstimate(uiCycleCtr, uiFails);
    dEqMCBF   = getMeanEstimate(uiCycleCtr, uiEqRelFails);
}

void ARAMSCtrl::getEqAvailability(double& dEquipmentDependentUptimeP,
                                  double& dSupplierDependentUptimeP,
                                  double& dOperationalUptimeP)  const
throw (CGEMErr)
{
    // 6.3 EQUIPMENT AVAILABILITY — 
    // The probability that the equipment will be in a condition to perform 
    // its intended function when required.

    //unsigned int uiValue = 0;
    // get Equipment Uptime
    unsigned int uiEquipmentUptime = getUptime();// / 60.;

    // get operations time
    unsigned int uiOperTime = uiEquipmentUptime + getDowntime();// / 60.;

    // get (all maint-delay DT + out-of-spec input DT + fac-rel DT)
    unsigned int uiUserMaintDelayDT = 0;
    getVarValue("AramsUserMaintDelayDT", &uiUserMaintDelayDT);
    
    unsigned int uiSuppMaintDelayDT = 0;
    getVarValue("AramsSuppMaintDelayDT", &uiSuppMaintDelayDT);

    unsigned int uiOutOfSpecInputDT = 0;
    getVarValue("AramsOutOfSpecInputDT", &uiOutOfSpecInputDT);

    unsigned int uiFacRelDT = 0;
    getVarValue("AramsFacilitiesRelDT", &uiFacRelDT);

    unsigned int uiOperSubTime_Eq = uiOperTime - 
        (uiUserMaintDelayDT + uiSuppMaintDelayDT + uiOutOfSpecInputDT + 
         uiFacRelDT);
    
    unsigned int uiOperSubTime_Supp = uiOperTime - 
        (uiUserMaintDelayDT + uiOutOfSpecInputDT + uiFacRelDT);

    // get EQUIPMENT AVAILABILITY parameters

    // Equipment Dependent Uptime (%)
    dEquipmentDependentUptimeP = getPercent(uiEquipmentUptime, uiOperSubTime_Eq);

    // Supplier Dependent Uptime  (%)
    dSupplierDependentUptimeP = getPercent(uiEquipmentUptime, uiOperSubTime_Supp);

    // Operational Uptime (%)
    dOperationalUptimeP = getPercent(uiEquipmentUptime, uiOperTime);
}

void ARAMSCtrl::getEqMaintainability(double& dMTTR, double& dEqMTTR, 
                                     double& dMTOL, double& dEqDepSDTimeP,
                                     double& dSuppDepSDTimeP) const
throw (CGEMErr)
{
    // 6.4 EQUIPMENT MAINTAINABILITY — 
    // The probability that the equipment will be retained in, or restored to, 
    // a condition where it can perform its intended function within a 
    // specified period of time.

    // number of failures
    unsigned int uiFails = 0;
    getVarValue("AramsInterruptionCtr", &uiFails);
    
    // number of equipment-related failures
    unsigned int uiEqRFails = 0; 
    getVarValue("AramsEqRelFailureCtr", &uiEqRFails);
    
    // number of DT events
    unsigned int uiDT_Events = 0;
    getVarValue("AramsDTEventCtr", &uiDT_Events);

    // get Equipment Downtime
    unsigned int uiSDTime = 0;
    getVarValue("AramsSDTime", &uiSDTime);
    unsigned int uiUDTime = 0;
    getVarValue("AramsUDTime", &uiUDTime);
    unsigned int uiTotalDowntime = uiSDTime + uiUDTime;

    // get operations time
    unsigned int uiOperTime = getOperTime();// / 60.;

    //total repair time
    unsigned int uiTotalRepairTime = 0; 
    getVarValue("AramsRepairTime", &uiTotalRepairTime);

    //total repair time for equipment-related failures
    unsigned int uiTotalRepairTimeEqRF = 0;
    getVarValue("AramsRepairTime", &uiTotalRepairTimeEqRF); //??

    // get (all maint-delay DT + out-of-spec input DT + fac-rel DT)

    unsigned int uiUserMaintDelayDT = 0;
    getVarValue("AramsUserMaintDelayDT", &uiUserMaintDelayDT);
    
    unsigned int uiSuppMaintDelayDT = 0;
    getVarValue("AramsSuppMaintDelayDT", &uiSuppMaintDelayDT);

    unsigned int uiOutOfSpecInputDT = 0;
    getVarValue("AramsOutOfSpecInputDT", &uiOutOfSpecInputDT);
    
    unsigned int uiFacRelDT = 0;
    getVarValue("AramsFacilitiesRelDT", &uiFacRelDT);

    unsigned int uiValue = uiUserMaintDelayDT + uiOutOfSpecInputDT + uiFacRelDT;
    unsigned int uiOperSubTime_Eq = uiOperTime - (uiValue + uiSuppMaintDelayDT);
    
    unsigned int uiOperSubTime_Supp = uiOperTime - uiValue;

    // get EQUIPMENT MAINTAINABILITY parameters

    // MTTR — Mean time to repair;
    dMTTR = getMeanEstimate(uiTotalRepairTime, uiFails);

    // E-MTTR — Mean time to repair equipment-related failures;
    dEqMTTR = getMeanEstimate(uiTotalRepairTimeEqRF, uiEqRFails);

    // MTOL — Mean time off-line;
    dMTOL = getMeanEstimate(uiTotalDowntime, uiDT_Events);

    // equipment scheduled downtime = 100 / 
    //  (oper-time - (all maint-delay DT + out-of-spec input DT + fac-rel DT))
    dEqDepSDTimeP = getPercent(uiSDTime, uiOperSubTime_Eq);

    // supplier dependent scheduled downtime (%) = equipment scheduled downtime * 100 /
    //  (oper-time – (user maint-delay DT + out-of-spec input DT + fac-rel DT)
    dSuppDepSDTimeP = getPercent(uiSDTime, uiOperSubTime_Supp);    
}

void ARAMSCtrl::getEqUtilization(double& dOperationalUutilizationP,
                                 double& dTotalUtilizationP) const
throw (CGEMErr)
{
    // 6.5 EQUIPMENT UTILIZATION - 
    // The percent of time the equipment is performing its intended function 
    // during a specified time period.

    // get Equipment Uptime
    unsigned int uiEquipmentUptime = getUptime();

    unsigned int uiPrdTime = 0;
    getVarValue("AramsPrdTime", &uiPrdTime);

    // get Equipment Downtime
    unsigned int uiEquipmentDowntime = getDowntime();

    // get operations time
    unsigned int uiOperTime = uiEquipmentUptime + uiEquipmentDowntime;

    unsigned int uiNSTime = 0;
    getVarValue("AramsNSTime", &uiNSTime);
    //double dNSTime = uiValue;// / 60.;

    unsigned int uiTotalTime = uiEquipmentUptime + uiEquipmentDowntime + 
        uiNSTime;

    // get EQUIPMENT UTILIZATION parameters
    //operational utilization (%) = productive time ? 100/ operations time
    dOperationalUutilizationP = getPercent(uiPrdTime, uiOperTime);

    // total utilization (%) = productive time ? 100 / total time
    dTotalUtilizationP = getPercent(uiPrdTime, uiTotalTime);
}

unsigned int ARAMSCtrl::getManufacturingTime() const
throw (CGEMErr)
{
    unsigned int uiManufacturingTime = 0;
    unsigned int uiValue = 0;
    getVarValue("AramsPrdTime", &uiValue);
    uiManufacturingTime += uiValue;

    getVarValue("AramsSbyTime", &uiValue);
    uiManufacturingTime += uiValue;
    return uiManufacturingTime;
}

unsigned int ARAMSCtrl::getUptime() const
throw (CGEMErr)
{
    // uptime — the time when the equipment is in a condition to perform 
    // its intended function. It includes productive, standby, and engineering 
    // time, and does not include any portion of non-scheduled time.
    unsigned int uiUpTime = getManufacturingTime();
    unsigned int uiValue = 0;
    getVarValue("AramsEngTime", &uiValue);
    uiUpTime += uiValue;
    return uiUpTime;
}

unsigned int ARAMSCtrl::getDowntime() const
throw (CGEMErr)
{
    // get Downtime
    // downtime (DT) — the time when the equipment is not in a condition, or 
    // is not available, to perform its intended function. 
    // It does not include any portion of non-scheduled time.
    unsigned int uiDownTime = 0;
    unsigned int uiValue = 0;
    getVarValue("AramsSDTime", &uiValue);
    uiDownTime += uiValue;
    getVarValue("AramsUDTime", &uiValue);
    uiDownTime += uiValue;
    return uiDownTime;
}

unsigned int ARAMSCtrl::getOperTime() const
throw (CGEMErr)
{
    // get Operation time
    // operations time (oper-time) — total time minus non-scheduled time.
    unsigned int uiOperTime = getUptime() + getDowntime();
    return uiOperTime;
}

unsigned int ARAMSCtrl::getTotalTime() const
throw (CGEMErr)
{
    // get Total time
    // total time — all time (at the rate of 24 hrs/day, 7 days/week) 
    // during the period being measured. In order to have a valid 
    // representation of total time, all six basic equipment states must be 
    // accounted for and tracked accurately.

    unsigned int uiTotalTime = getOperTime();
    unsigned int uiValue = 0;
    getVarValue("AramsNSTime", &uiValue);
    uiTotalTime += uiValue;
    return uiTotalTime;
}

double ARAMSCtrl::getMeanEstimate(double dFactor, int nFails)  const
{
    // standard estimate of Factor (MTBFp, E–MTBFp, MCBF, E-MCBF)
    double dMeanEstimate = 
        (nFails > 0)? dFactor / (double)nFails 
        : dFactor;
    return dMeanEstimate;
}

double ARAMSCtrl::getPercent(double dValue, double dBase) const
{
    double dPercent = 0.;
    double dZero = 0.001; // 1/100 < 1/60 = 1 minute
    if (dValue > dZero)
        dPercent = (dBase < dZero) ? 100. : dValue * 100. / dBase;
    return dPercent;
}



//////////////////////////////////////////////////////////////////////////


//
//bool ARAMSCtrl::isExistentSubstateCode(const char* pszTableObjSpec,
//                                       const char* pSubstateCode) const
//{
//    MapTbl_ListSubsR::const_iterator it = m_mapTbl_ListSubsR.find(pszTableObjSpec);
//    if (it != m_mapTbl_ListSubsR.end())
//    {
//        const ListSubsRows& lstSubsRows = it->second;
//        //find substate Row
//        ListSubsRows::const_iterator iter;
//        for (iter = lstSubsRows.begin(); iter != lstSubsRows.end(); iter++)
//        {
//            const SubStateRow& substateRow = *iter;
//            if (substateRow.m_sCode.compare(pSubstateCode) == 0)
//            {
//                return true;
//            }
//        }
//    }
//    return false;
//}

//bool ARAMSCtrl::isExistentSymptomID(const char* pszTableObjSpec,
//                                    unsigned int uiIDKey) const
//{
//    MapTbl_ListSympR::const_iterator it = m_mapTbl_ListSympR.find(pszTableObjSpec);
//    if (it != m_mapTbl_ListSympR.end())
//    {
//        const ListSympRows& lstSympRows = it->second;
//        ListSympRows::const_iterator iter;
//        for (iter = lstSympRows.begin(); iter != lstSympRows.end(); iter++)
//        {
//            const SymptomRow& symptomRow = *iter;
//            if (symptomRow.m_uiID == uiIDKey)
//            {
//                return true;
//            }
//        }
//    }
//    return false;
//}



//void ARAMSCtrl::initSubstateMaps()
//throw (CGEMErr)
//{
//    //Init the map m_mapTbl_MapCode Table point to its map Code To Description.
//    std::list<Table*> lstTable;
//    std::list<Table*>::iterator it;
//    m_pTableMgr->getAllTables(lstTable);
//    for (it = lstTable.begin(); it != lstTable.end(); it++)
//    {
//        Table* pARAMSTable = *it;
//        const char* pszTableType = pARAMSTable->getTableType();
//        if (strcmp(pszTableType, TABLE_ARAMS_CODE) == 0)
//        {
//            ListSubsRows lstSubsRows;
//            fillMapTbl_ListSubsRows(pARAMSTable, lstSubsRows);
//
//            const char* pszTableObjSpec = pARAMSTable->getObjSpec();
//            m_mapTbl_ListSubsR.insert(
//                MapTbl_ListSubsR::value_type(pszTableObjSpec,
//                lstSubsRows));
//        }
//    }
//}

////void ARAMSCtrl::fillMapTbl_ListSubsRows(Table* pARAMSTable,
////                                        ListSubsRows& lstSubsRows)
////throw (CGEMErr)
////{
////    std::list<CDataItem> lstRows = pARAMSTable->getRows();
////    std::list<CDataItem>::iterator it;
////    for (it = lstRows.begin(); it != lstRows.end(); it++)
////    {
////        CDataItem& diRow = *it;
////        std::string sCode;
////        std::string sText;
////        unpackARAMSTableCodeRowDI(diRow, sCode, sText);
////
////        SubStateRow substateRow(sCode.c_str(), sText.c_str());
////        lstSubsRows.push_back(substateRow);
////    }
////}

//Table* ARAMSCtrl::getTableByCode(const char* pszSubstateCode) const
//throw (CGEMErrCode)
//{
//    Table* pTable = NULL;
//    MapTbl_ListSubsR::const_iterator itCurCodeTbl;
//    for (itCurCodeTbl = m_mapTbl_ListSubsR.begin(); 
//         itCurCodeTbl != m_mapTbl_ListSubsR.end(); itCurCodeTbl++)
//    {
//        const std::string& sTableObjSpec = itCurCodeTbl->first;
//        const ListSubsRows& lstSubsRows = itCurCodeTbl->second;
//        ListSubsRows::const_iterator      itCurListSubsRows;
//        for (itCurListSubsRows = lstSubsRows.begin(); 
//            itCurListSubsRows != lstSubsRows.end(); itCurListSubsRows++)
//        {
//            const SubStateRow& substateRow = *itCurListSubsRows;
//            if (substateRow.m_sCode.compare(pszSubstateCode) == 0)
//            {
//                pTable = getTable(sTableObjSpec.c_str());
//                break;
//            }
//        }
//    }
//    return pTable;
//}

//const char* ARAMSCtrl::getTableObjSpecByCode(const char* pszSubstateCode) const
//throw (CGEMErrCode)
//{
//    const Table* pTable = getTableByCode(pszSubstateCode);
//    if (pTable)
//        return pTable->getObjSpec();
//    else
//        return NULL;
//}

//void ARAMSCtrl::getAllSubstates(std::list<SubStateRow>& lstSubstateRow)
//{
//    lstSubstateRow.clear();
//    MapTbl_ListSubsR::iterator itCurCodeTbl;
//    for (itCurCodeTbl = m_mapTbl_ListSubsR.begin(); 
//        itCurCodeTbl != m_mapTbl_ListSubsR.end(); itCurCodeTbl++)
//    {
//        ListSubsRows& lstSubsRows = itCurCodeTbl->second;
//        lstSubstateRow.insert(lstSubstateRow.begin(), 
//            lstSubsRows.begin(), lstSubsRows.end());
//    }
//}

//void ARAMSCtrl::getSubstateList(const char* pszTableObjSpec,
//                                std::list<SubStateRow>& lstSubstateRow)
//{
//    lstSubstateRow.clear();
//    MapTbl_ListSubsR::iterator itCurCodeTbl = 
//        m_mapTbl_ListSubsR.find(pszTableObjSpec);
//
//    if (itCurCodeTbl != m_mapTbl_ListSubsR.end())
//    {
//        ListSubsRows& lstSubsRows = itCurCodeTbl->second;
//        lstSubstateRow.insert(lstSubstateRow.begin(), 
//            lstSubsRows.begin(), lstSubsRows.end());
//    }
//}


//void ARAMSCtrl::updateSubstates()
//throw (CGEMErr)
//{
//    // Update all Substate table
//    m_mapTbl_ListSubsR.erase(m_mapTbl_ListSubsR.begin(), m_mapTbl_ListSubsR.end());
//    initSubstateMaps();
//}

//void ARAMSCtrl::initSymptomMaps()
//throw (CGEMErr)
//{
//    std::list<Table*> lstTable;
//    std::list<Table*>::iterator it;
//    m_pTableMgr->getAllTables(lstTable);
//    for (it = lstTable.begin(); it != lstTable.end(); it++)
//    {
//        Table* pARAMSTable = *it;
//        const char* pszTableType = pARAMSTable->getTableType();
//        if (strcmp(pszTableType, TABLE_ARAMS_SYMPTOM) == 0)
//        {
//            ListSympRows lstSympRows;
//            fillMapTbl_ListSympRows(pARAMSTable, lstSympRows);
//
//            const char* pszTableObjSpec = pARAMSTable->getObjSpec();
//            m_mapTbl_ListSympR.insert(MapTbl_ListSympR::value_type(pszTableObjSpec,
//                lstSympRows));
//        }
//    }
//}

//void ARAMSCtrl::fillMapTbl_ListSympRows(Table* pARAMSTable,
//                                        ListSympRows& lstSympRows)
//throw (CGEMErr)
//{
//    std::list<CDataItem> lstRows = pARAMSTable->getRows();
//    std::list<CDataItem>::iterator it;
//    for (it = lstRows.begin(); it != lstRows.end(); it++)
//    {
//        CDataItem& diRow = *it;
//        unsigned int uiID;
//        std::string sIndicator;
//        std::string sText;
//        unpackARAMSTableSympRowDI(diRow, uiID, sIndicator, sText);
//
//        SymptomRow sympRow(uiID, sIndicator.c_str(), sText.c_str());
//        lstSympRows.push_back(sympRow);
//    }
//}

//Table* ARAMSCtrl::getTableBySympID(unsigned int uiSymptomID) const
//throw (CGEMErrCode)
//{
//    Table* pTable = NULL;
//    MapTbl_ListSympR::const_iterator itCurSympTbl;
//    ListSympRows::iterator  itCurListSympRows;
//    for (itCurSympTbl = m_mapTbl_ListSympR.begin(); 
//         itCurSympTbl != m_mapTbl_ListSympR.end(); itCurSympTbl++)
//    {
//        const std::string& sTableObjSpec = itCurSympTbl->first;
//        const ListSympRows& lstSympRows = itCurSympTbl->second;
//        ListSympRows::const_iterator      itCurListSympRows;
//        for (itCurListSympRows = lstSympRows.begin(); 
//             itCurListSympRows != lstSympRows.end(); itCurListSympRows++)
//        {
//            const SymptomRow& symptomRow = *itCurListSympRows;
//            if (symptomRow.m_uiID == uiSymptomID)
//            {
//                pTable = getTable(sTableObjSpec.c_str());
//                break;
//            }
//        }
//    }
//    return pTable;
//}

//const char* ARAMSCtrl::getTableObjSpecBySympID(unsigned int uiSymptomID) const
//throw (CGEMErrCode)
//{
//    const Table* pTable = getTableBySympID(uiSymptomID);
//    if (pTable)
//        return pTable->getObjSpec();
//    else
//        return NULL;
//}

//void ARAMSCtrl::getAllSymptoms(std::list<SymptomRow>& lstSymptomRow)
//{
//    lstSymptomRow.clear();
//    MapTbl_ListSympR::iterator itCurSympTbl;
//    for (itCurSympTbl = m_mapTbl_ListSympR.begin(); 
//         itCurSympTbl != m_mapTbl_ListSympR.end(); itCurSympTbl++)
//    {
//        ListSympRows& lstSympRows = itCurSympTbl->second;
//        lstSymptomRow.insert(lstSymptomRow.begin(), 
//            lstSympRows.begin(), lstSympRows.end());
//    }
//}

//void ARAMSCtrl::getSymptomList(const char* pszTableObjSpec,
//                               std::list<SymptomRow>& lstSymptomRow)
//{
//    lstSymptomRow.clear();
//
//    MapTbl_ListSympR::iterator itCurSympTbl = 
//        m_mapTbl_ListSympR.find(pszTableObjSpec);
//
//    if (itCurSympTbl != m_mapTbl_ListSympR.end())
//    {
//        ListSympRows& lstSympRows = itCurSympTbl->second;
//        lstSymptomRow.insert(lstSymptomRow.begin(), 
//            lstSympRows.begin(), lstSympRows.end());
//    }
//}

//void ARAMSCtrl::updateSymptoms()
//throw (CGEMErr)
//{
//    m_mapTbl_ListSympR.erase(m_mapTbl_ListSympR.begin(), m_mapTbl_ListSympR.end());
//    initSymptomMaps();
//}



/**
* Find
The member function returns an iterator that designates the earliest element in the controlled sequence whose sort key equals key. If no such element exists, the iterator equals end().

The static member function determines the lowest N in the range [0, n) for which eq(x[N], y) is true. If successful, it returns x + N. Otherwise, it returns a null pointer.

find
template<class InIt, class T>
InIt find(InIt first, InIt last, const T& val);
The template function determines the lowest value of N in the range [0, last - first) for which the predicate *(first + N) == val is true. It then returns first + N. If no such value exists, the function returns last. It evaluates the predicate once, at most, for each N.

The member function returns an ARAMS Substate Table Row by given substate code.iterator that designates the earliest element in 
Returns

*   The member function returns true if the given substate code is found in an 
*   available ARAMS Substate Table; false otherwise. The row of this ARAMS 
*   Substate Table is returned in the SubStateRow structure object.
*
* @param    pszSubstateCode A pointer to the given bufer of the ARAMS Substate
*           Code.
*
* @param    subStateRow A pointer to the given bufer of the ARAMS Substate
*           Code.
*
* @return   true if the given substate code is found in an available ARAMS 
*           Substate Table; false otherwise. 
* /



The member function get returns an ARAMS Substate Table Row by given substate code.iterator that designates the earliest element in 
the controlled sequence whose sort key equals key. If no such element exists, the iterator equals end().
*/
