#ifndef ARAMSCtrl_h_included
#define ARAMSCtrl_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       ARAMSCtrl.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        14/10/2005 (dd/mm/yyyy)
//
//  Author:         Victor Dallakyan
//
//  Description:    interface for the ARAMSCtrl class.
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

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "cgemapi2.h"
#include "ARAMSDef.h"

namespace cgem
{
class Table;
class TableMgr;

class CGEMAPI2_API ARAMSCtrl
{
public:
    ARAMSCtrl();
	virtual ~ARAMSCtrl();

    const char* getBasicStateDesc(eARAMSState nState) const;

	//////////////////////////////////////////////////////////////////////////
    // Table modifications

    const CDataItem* getSubstateRowDI(const Table* pARAMSTable,
        const char* pszCodeKey) const throw (CGEMErr);

    const CDataItem* getSymptomRowDI(Table* pARAMSTable,
        unsigned int uiIDKey) const throw (CGEMErr);

    void getARAMSSubstateDesc(const char* pszSubstateCode,
        std::string& sDesc) const;
    /**
	* reset to zero the set of ARAMS Accumulators EngTime, InterruptionCtr, 
    * PrdTime, NSTime, SbyTime, SDTime, and UDTime.
    */
    void resetAccumulators() throw (CGEMErr);

    /**
    * Get Current ARAMS State/substate Code.
    *
    * @return   The pointer to text string buffer of the current ARAMS 
    *           State/substate Code.
    */
    const char* getCurSubstateCode() const;

    /**
    * Get descriptive text corresponding to current ARAMS State/substate code.
    *
    * @return   The pointer to text string buffer of the descriptive text 
    *           corresponding to current ARAMS State/substate code.
    */
    const char* getCurSubstateText() const;

    /**
    * Get ARAMS Substate Code corresponding to state prior to last state 
    * transition.
    *
    * @return   The pointer to text string buffer of the ARAMS Substate Code 
    *           corresponding to state prior to last state transition.
    */
    const char* getPrevSubstateCode() const;

    /**
    * Get the last ARAMS code specified by the user for PRODUCTIVE.
    *
    * @return   The pointer to text string buffer of the last ARAMS code 
    *           specified by the user for PRODUCTIVE.
    */
    const char* getPrdSubstateCode() const;

    /**
    * Get the last ARAMS code for STANDBY.
    *
    * @return   The pointer to text string buffer of the last ARAMS code 
    *           for STANDBY.
    */
    const char* getSbySubstateCode() const;
    
    //bool canSwitchTo(const char* pszNewSubstateCode, bool bEqDetect) 
    //    throw (CGEMErr);

    //bool switchTo(const char* pszNewSubstateCode, bool bEqDetect);

    /**
    * switch current ARAMS state/substae to new substate
    *
    * @param    pszNewSubstateCode A pointer to a text string of the new ARAMS 
    *           substate/state code.
    *
    * @param    bEqDetect true if new ARAMS state/substate is specified by 
    *           Equipment (automatically), and false if new code is specified 
    *           by user.
    *
    * @param    uiSymptomID  A numeric identifier of a symptom selected by the 
    *           user when requesting the equipment to change states. A value of
    *           zero is Code for equivalent to a selection of "no symptom".
    * 
    * @param    pszSymptomText A pointer to the descriptive text for the 
    *           symptom selected by the user when requesting the equipment to 
    *           change states. A zero-length string corresponds to a selection 
    *           of "no symptom".
    *
    * @param    pDowntimeData A pointer to an Equipment-defined text associated
    *           with transitions to downtime state and/or substate. 
    *
    * @param    bCheckCode true if it is necessary to check existence of new
    *           ARAMS state/substate and symptom validation.
    *
    * @throws   CGEMErr exception
    *           if unable to unpack row of ARAMS Substate Table.  
    *
    * @return   true if ARAMS State is changed, false otherwise. 
    */
    bool switchTo(const char* pszNewSubstateCode, bool bEqDetect, 
        unsigned int uiSymptomID = 0, const char* pszSymptomText = NULL, 
        DowntimeData* pDowntimeData = NULL, bool bCheckCode = false)
        throw (CGEMErr);
    
    static eARAMSState getARAMSBasicState(const char* pszARAMSSubstateCode);

    /**
    * This static function gets Basic State Description by substate code.
    *
    * @param    pszSubstateCode A pointer to a buffer of an ARAMS Substate Code
    *           text string.
    *
    * @return   The pointer to the text string buffer of an ARAMS State Code
    *           of the given ARAMS Substate Code.
    */
    static const char* getARAMSBasicStateCode(const char* pszSubstateCode);

    /**
    * This static function gets Basic State Description by substate code.
    *
    * @param    enState An ARAMS State Code which is given as enumerator of the
    *           enumerated type eARAMSState.
    *
    * @return   The pointer to the text string buffer of an ARAMS State Code.
    */
    static const char* getARAMSBasicStateCode(eARAMSState enState);

    /**
    * This static function gets Basic State Description by substate code.
    *
    * @param    pszSubstateCode A pointer to a text string buffer of an ARAMS 
    *           Substate Code.
    *
    * @return   The pointer to the text string buffer of an ARAMS State Code
    *           Description of the given ARAMS Substate Code.
    */
    static const char* getARAMSBasicStateDesc(const char* pszSubstateCode);

    /**
    * This static function gets Basic State Description by its state 
    * enumeration code.
    *
    * @param    enState An ARAMS State Code which is given as enumerator of the
    *           enumerated type eARAMSState.
    *
    * @return   The pointer to the text string buffer of an ARAMS State Code
    *           Description of the given ARAMS State Code.
    */
    static const char* getARAMSBasicStateDesc(eARAMSState nState);

    /**
    * This static function gets abbreviation of the ARAMS State.
    *
    * @param    enState An ARAMS State Code which is given as enumerator of the
    *           enumerated type eARAMSState.
    *
    * @return   The pointer to the text string buffer of an ARAMS State Code
    *           Description of the given ARAMS State Code.
    */
    static const char* getARAMSBasicStateAbbrev(eARAMSState nState);

    /**
    * This static function checks if the given ARAMS Substate Code is valid.
    *
    * @param    pszSubstateCode Pointer to zero-terminated string of the ARAMS 
    *           Substate Code.
    *
    * @return   true if ARAMS Substate Code is valid, false otherwise.
    *
    * @comment  A valid ARAMS Substate Code is defined as any code with four 
    *           alphanumeric characters where the first character is a digit 
    *           between 1 and 6 and the second character is a digit between 0 
    *           and 9.
    */
    static bool isValidSubstateCode(const char* pszSubstateCode);

    /**
    * This static function checks if the given Object Specifier (ObjSpec) 
    * is pointed to an ARAMS Substate Table object instance.
    *
    * @param    pszTableObjSpec A pointer to zero-terminated string of the 
    *           ARAMS Substate Table Specifier.
    *
    * @param    sTableType a reference to the text string to hold Table Type.
    *
    * @param    sTableID a reference to the text string to hold Table ID.
    *
    * @return   true if given Object Specifier indicates ARAMS Substate Table 
    *           by type "ARAMSSuctateCode", false otherwise. The parameters 
    *           sTableType and sTableID return Table type and Table identifier.
    *
    * @comment  A valid Object Specifier indicates ARAMS Substate Table by type
    *           "ARAMSSuctateCode".
    */
    static bool isValidSubsTable(const char* pszTableObjSpec, 
        std::string& sTableType, std::string& sTableID) throw (CGEMErrCode);

    /**
    * This static function checks if the given Object Specifier (ObjSpec) 
    * is pointed to an ARAMS Symptom Table object instance.
    *
    * @param    pszTableObjSpec A pointer to zero-terminated string of the 
    *           ARAMS Symptom Table Specifier.
    *
    * @param    sTableType a reference to the text string to hold Table Type.
    *
    * @param    sTableID a reference to the text string to hold Table ID.
    *
    * @return   true if given Object Specifier indicates ARAMS Substate Table 
    *           by type "TableARAMSSymptom", false otherwise. The parameters 
    *           sTableType and sTableID return Table type and Table identifier.
    *
    * @comment  A valid Object Specifier indicates ARAMS Substate Table by type
    *           "TableARAMSSymptom".
    */
    static bool isValidSympTable(const char* pszTableObjSpec, 
        std::string& sTableType, std::string& sTableID) throw (CGEMErrCode);

    /**
    * Gets Substate Code definer (owner) as enumeration by the code string.
    *
    * @param    pCode The pointer to zero terminated string of substate code.
    * 
    * @return   enumeration value of substate code definer (owner).
    */
    static eCodeDef getCodeOwner(const char* pszCode);

   
    bool isExistedSubstate(const char* pszSubstateCode) const
        throw (CGEMErrCode);

    bool isExistedSubstate(const Table* pTable, const char* pszSubstateCode) 
        const throw (CGEMErrCode);

    /**
    *   The member function returns true if the given substate code is found in the 
    *   given ARAMS Substate Table; false otherwise. 
    *   The row of this ARAMS Substate Table is returned in the SubStateRow 
    *   structure object.
    *
    * @param    pTable A pointer to the given ARAMS Substate Table.
    *
    * @param    pszSubstateCode A pointer to the given buffer of the ARAMS Substate
    *           Code.
    *
    * @param    subStateRow A pointer to the given buffer of the ARAMS Substate
    *           Code.
    *
    * @return   true if the given substate code is found in an available ARAMS 
    *           Substate Table; false otherwise. 
    */
    bool findSubstateRow(const Table* pTable, const char* pszSubstateCode,
        SubStateRow& subStateRow) const throw (CGEMErrCode);

    /**
    *   The member function returns true if the given substate code is found in an 
    *   available ARAMS Substate Table; false otherwise. The row of this ARAMS 
    *   Substate Table is returned in the SubStateRow structure object.
    *
    * @param    pszSubstateCode A pointer to the given buffer of the ARAMS Substate
    *           Code.
    *
    * @param    subStateRow A reference to the SubStateRow object to hold found
    *           ARAMS Substate Table row.
    *
    * @return   true if the given substate code is found in an available ARAMS 
    *           Substate Table; false otherwise. 
    */
    bool findSubstateRow(const char* pszSubstateCode, SubStateRow& subStateRow)
        const throw (CGEMErrCode);



    bool isExistedSymptomID(unsigned int uiSymptom) const throw (CGEMErrCode);

    bool isExistedSymptomText(const char* pszSymptomText) const 
        throw (CGEMErrCode);

    bool isExistedSymptomID(const Table* pTable, unsigned int uiSymptom)
        const throw (CGEMErrCode);

    bool isExistedSymptomText(const Table* pTable, const char* pszSymptomText)
        const throw (CGEMErrCode);

    bool validateSymptom(unsigned int uiSymptomID, const char* pszSymptomText, 
        SymptomRow& symptomRow) const throw (CGEMErrCode);

    bool findSymptomRow(const Table* pTable, unsigned int uiSymptom,
        SymptomRow& symptomRow) const throw (CGEMErrCode);

    bool findSymptomRow(unsigned int uiSymptomID, SymptomRow& symptomRow) const
        throw (CGEMErrCode);

    bool findSymptomRow(const Table* pTable, const char* pszSymptomText,
        SymptomRow& symptomRow) const throw (CGEMErrCode);

    bool findSymptomRow(const char* pszSymptomText, SymptomRow& symptomRow) 
        const throw (CGEMErrCode);


    /**
    * Get Substate Code definer (owner) in text notation by the code string.
    *
    * @param    nDefinitions_Owner An enumeration value of substate code definer 
    *           (owner).
    */
    static const char* getCodeOwnerStr(eCodeDef nDefinitions_Owner);

    static void packARAMSTableAttrDI(CDataItem& diTableAttr,
        const char* pszAttrName, unsigned int uiAttrValue) throw (CGEMErr);

    static void packARAMSTableCodeRowDI(CDataItem& diTableRow,
        const char* pszCode, const char* pszText) throw (CGEMErr);

    static void packARAMSTableSympRowDI(CDataItem& diTableRow,
        unsigned int uiID, const char* pszIndicator, const char* pszText)
        throw (CGEMErr);

    static void unpackARAMSTableCodeRowDI(CDataItem& diValue, std::string& sCode,
        std::string& sText) throw (CGEMErr);

    static void unpackARAMSTableSympRowDI(CDataItem& diValue, unsigned int& uiID,
        std::string& sIndicator, std::string& sText) throw (CGEMErr);


    /**
    * get EQUIPMENT RELIABILITY parameters.
    *
    * @param    dMTBFp reference to variable which will content the value of 
    *           MTBFp - mean (productive) time between failures.
    *
    * @param    dEqMTBFp reference to variable which will content the value of
    *           E-MTBFp - mean (productive) time between equipment-related 
    *           failures.
    *
    * @param    dMCBF reference to variable which will content the value of
    *           MCBF - mean cycles between failures.
    *
    * @param    dEqMCBF reference to variable which will content the value of
    *           E-MCBF of the mean cycles between equipment-related failures.
    *
    * @throws   CGEMErr exception.   
    */
    void getEqRealibility(double& dMTBFp, double& dEqMTBFp, double& dMCBF,
        double& dEqMCBF)  const throw (CGEMErr);

    /**
    * get EQUIPMENT AVAILABILITY parameters.
    *
    * @param    dEqDepUptimeP reference to variable which will content the 
    *           value of equipment dependent uptime (in %).
    *
    * @param    dSupplierDepUptimeP reference to variable which will content 
    *           the value of supplier dependent uptime (in %).
    *
    * @param    dOperationalUptimeP reference to variable which will content 
    *           the value of operational uptime (in %).
    *
    * @throws   CGEMErr exception.
    */
    void getEqAvailability(double& dEqDepUptimeP, double& dSupplierDepUptimeP, 
        double& dOperationalUptimeP) const throw (CGEMErr);

    /**
    * .get EQUIPMENT MAINTAINABILITY parameters.
    *
    * @param    dMTTR reference to variable which will content the value of the
    *           mean time to repair.
    *
    * @param    dEqMTTR reference to variable which will content the value of 
    *           the mean time to repair for equipment-related.
    *
    * @param    dMTOL reference to variable which will content the value of the
    *           mean time off-line;
    *
    * @param    dEqDepSDTimeP reference to variable which will content the 
    *           value of the equipment dependent scheduled downtime (in %).
    *
    * @param    dSuppDepSDTimeP reference to variable which will content the 
    *           value of the supplier dependent scheduled downtime (in %).
    *
    * @throws   CGEMErr exception.
    */
    void getEqMaintainability(double& dMTTR, double& dEqMTTR, double& dMTOL,
        double& dEqDepSDTimeP, double& dSuppDepSDTimeP)  const throw (CGEMErr);

    /**
    * get EQUIPMENT UTILIZATION parameters.
    *
    * @param    dOperationalUutilizationP reference to variable which will 
    *           content the value of the operational utilization (in %).
    *
    * @param    dTotalUtilizationP reference to variable which will content 
    *           the value of the total utilization (in %).
    *
    * @throws   CGEMErr exception.
    */
    void getEqUtilization(double& dOperationalUutilizationP, 
        double& dTotalUtilizationP)  const throw (CGEMErr);

protected:
    void init(cgem::TableMgr* pTableMgr) throw (CGEMErr);
    void done();

    virtual bool onBeforeStateChange(const char* pszCurState, 
        const char* pszNewState) = 0;

    virtual bool onAfterStateChange(const char* pszPrevState, 
        const char* pszCurState) = 0;

    virtual void setVarValue(const char* pszVarName, const void* pValue, 
        SECS_COUNT nCount = 1) throw (CGEMErr) = 0;

    virtual SECS_COUNT getVarValue(const char* pszVarName, void* pValue)  const 
        throw (CGEMErr) = 0;

    virtual void getTimestamp(char* pszTimestamp) const throw (CGEMErr);

    virtual void noteEvent(const char* pszCEName) throw (CGEMErr) = 0;
    
    virtual void noteAlarm(const char* pszALName, bool bOn) throw (CGEMErr) = 0;

    virtual void getAlarmData(const char* pszALName, VID& nID, 
        std::string& sAlarmText) throw (CGEMErr) = 0;

    virtual void onError(const char* pszFrom, const char* pszMsg) = 0;

    bool isValidTimestamp(const char* pszTimestamp) const
        throw (CGEMErr);

    Table* getTable(const char* pszTableObjSpec) const throw (CGEMErrCode);

    int getTransition() const;

    void getLCTimeByStamp(const char* pszTimestamp, struct tm* pWhen) const
        throw (CGEMErr);

    bool isInterruptionCtr() const;
    void incrementInterruptionCtr() throw (CGEMErr);
   
    int         m_nTransition;
    TableMgr*   m_pTableMgr;

private:
    typedef std::map<int, std::string> MapBasicCode;
    typedef std::pair<int, std::string> PairBasicCode;

    bool isFoundSubstateRow(const Table* pTable, const char* pszSubstateCode, 
        SubStateRow* pSubStateRow = NULL) const throw (CGEMErrCode);

    bool isFoundSymptomRow(const Table* pTable, unsigned int uiSympId,
        SymptomRow* pSymptomRow = NULL) const throw (CGEMErrCode);
    
    bool isFoundSymptomRow(const Table* pTable, const char* pszSympText,
        SymptomRow* pSymptomRow = NULL) const throw (CGEMErrCode);

    bool switchTo(const char* pszNewSubstateCode, const char* pszCurTimestamp,
        bool bEqDetect, unsigned int uiSymptomID = 0,
        const char* pszSymptomText = NULL, DowntimeData* pDowntimeData = NULL,
        bool bCheckCode = false) throw (CGEMErr);

    void initSubstates() throw (CGEMErr);

    void initPowerdown(char* pszOldARAMSState, const char* pszLastPowerdoun)
        throw (CGEMErr);

    void initBasicStates();

    bool canSwitchTo(const char* pszNewSubstateCode, bool bEqDetect) 
        throw (CGEMErr);

    bool canSwitchTo(eARAMSState NewBasicState, bool bEqDetect) const 
        throw (CGEMErr);

    void correctMNFSubstate(char* pszNewSubstateCode, bool bEqDetect)
        throw (CGEMErr);

    void changeTransitionNum(eARAMSState PrevBasicState,
        eARAMSState CurBasicState);

    //Table* getTable(const char* pszTableObjSpec) const throw (CGEMErrCode);

    void calculateAccums(const char* pszPrevARAMSState,
        const char* pszPrevTimestamp,
        const char* pszCurTimestamp) throw (CGEMErr);

    void setDowntimeVars(unsigned int uiDowntimeAlarm,
        const char* pszDowntimeAlarmText,
        const char* pszDowntimeData) throw (CGEMErr);
    
    void resetDowntimeVars() throw (CGEMErr);

//    bool isChangedBasicState() const;
    bool isFailureOccurred() const;
    bool isDowntimeEvent() const;
    bool isDowntimeAlarm() const;
    //bool isInterruptionCtr() const;
    //	bool        isInterruptionTotal() const;
    //bool isExceptionExists() const;
    
   // Accumulate Accumulators
    void incrementVarCtr(const std::string& sVarName) throw (CGEMErr);
    //void incrementInterruptionCtr() throw (CGEMErr);
    //	void incrementInterruptionTotal(void);
    void incrementDTEventCtr() throw (CGEMErr);
    void incrementEqRelInterruptionCtr() throw (CGEMErr);
    void incrementFailureCtr() throw (CGEMErr);
    void incrementEqRelatedFailureCtr() throw (CGEMErr);

    void updateCurStateTime(unsigned int uiTime);

    void accumulateStateTime(const char* pszPrevARAMSSubstate, 
        unsigned int uiTime) throw (CGEMErr);
    
    unsigned int getRound(unsigned int& uiElapsed_State_Time,
        unsigned int uiElapsed_Time) const;

//    void initSubstateMaps() throw (CGEMErr);

    //void initSymptomMaps() throw (CGEMErr);

    /*void getLCTimeByStamp(const char* pszTimestamp, struct tm* pWhen) const;*/
    time_t  getTimeByStamp(const char* pszsTimestamp) const throw (CGEMErr);

    void    signalCompletion();
    static void* thPollPowerLoss(void* pvParam);
    static void* thCurStateTimeCalc(void* pvParam);

    void setCurSubstate(const char* pszCode) throw (CGEMErr);
    void setPrevSubstate(const char* pszCode) throw (CGEMErr);
    void setPrdSubstate(const char* pszCode) throw (CGEMErr);
    void setSbySubstate(const char* pszCode);
    void setSymptomVars(unsigned int uiSymptomID, const char* pszSymptomText) 
        throw (CGEMErr);

    unsigned int getManufacturingTime() const throw (CGEMErr);
    unsigned int getUptime() const throw (CGEMErr);
    unsigned int getDowntime() const throw (CGEMErr);
    unsigned int getOperTime() const throw (CGEMErr);
    unsigned int getTotalTime() const throw (CGEMErr);

    double getMeanEstimate(double dFactor, int nFails) const;

    double getPercent(double dValue, double dBase) const;

    bool            m_bQuit;
    amcl::mt::Event     m_evtQuit;
    amcl::mt::Mutex     m_mutQuit;
    amcl::mt::Thread*   m_pThPollPowerLoss;
    amcl::mt::Thread*   m_pThCurStateTimeCalc;

    mutable amcl::mt::MutexRec     m_mutState;
    amcl::mt::Mutex     m_mutAccum;

    bool            m_bEqDetect;
    
    MapBasicCode    m_mapBasicCodeToDesc;

    std::string m_sCurSubstate;
    std::string m_sCurSubstateText;
    std::string m_sPrevSubstate;
    std::string m_sPrdSubstate;
    std::string m_sSbySubstate;

    unsigned int    m_uiCurStateTime;
};

}; //namespace cgem

#endif // #ifndef ARAMSCtrl_h_included
