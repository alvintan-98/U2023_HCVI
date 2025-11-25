#ifndef EquipCfg_h_included
#define EquipCfg_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       EquipCfg.h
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
//  Description:    GEM Equipment configuration and database.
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

#include "TypeDef.h"
#include "CGEMErr.h"

#include "DrvCfgItem.h"
#include "cgemStatesDef.h"

#include "ECCfgItem.h"
#include "SVCfgItem.h"
#include "DVCfgItem.h"
#include "ALCfgItem.h"
#include "CECfgItem.h"

#include "CfgNVM.h"
#include "GemUtil.h"

#define ECNVM_FILE      "zec.nvm"
#define ALNVM_FILE      "zal.nvm"
#define CENVM_FILE      "zce.nvm"
#define RPTNVM_FILE     "zrp.nvm"
#define LIMNVM_FILE     "zlm.nvm"

class VarMaterialize;

struct LimitPrm
{
    SECS_B          LIMITID;
    CDataItem       diUpperDB;
    CDataItem       diLowerDB;
    eCGLimitState   ls;

    LimitPrm(){LIMITID = 0; ls = cgNoZone;}
};

typedef std::list<LimitPrm*>                                ListLimit;

typedef std::map<std::string, VID, std::less<std::string> > MapObjName;
typedef std::pair<std::string, VID>                         PairObjName;

typedef std::map<VID, VarCfgItem*, std::less<VID> >         MapVar;
typedef std::pair<VID, VarCfgItem*>                         PairVar;

typedef std::map<VID, VarMaterialize*, std::less<int> >     MapVarMat;
typedef std::pair<VID, VarMaterialize*>                     PairVarMat;

typedef std::map<VID, ALCfgItem*, std::less<VID> >          MapAL;
typedef std::pair<VID, ALCfgItem*>                          PairAL;

typedef std::map<VID, CECfgItem*, std::less<VID> >          MapCE;
typedef std::pair<VID, CECfgItem*>                          PairCE;

typedef std::list<VID>                                      ListVID;
typedef std::list<std::string>                              ListPPID;

typedef std::map<RPTID, ListVID, std::less<RPTID> >         MapRep;
typedef std::pair<RPTID, ListVID>                           PairRep;

typedef std::map<VID, ListVID, std::less<VID> >             MapCERep;
typedef std::pair<VID, ListVID>                             PairCERep;

typedef std::map<uint32, Thread*, std::less<uint32> >       MapTrace;
typedef std::pair<uint32, Thread*>                          PairTrace;

typedef std::map<VID, ListLimit, std::less<VID> >           MapLimit;
typedef std::pair<VID, ListLimit>                           PairLimit;

class EquipCfg;

struct TracePrm
{
    uint32    m_uiTRID;
    uint32    m_uiDSPER;
    uint32    m_uiTOTSMP;
    uint32    m_uiREPGSZ; 
    ListVID   m_lstVID;
    EquipCfg* m_pEquipCfg;
};

struct IDPrm
{
    uint32    m_uiID;
    EquipCfg* m_pEquipCfg;
};
/**
* GEM Equipment configuration and database.
*/
class EquipCfg : public GemUtil
{
public:

    /**
    * Constructor.
    */
	EquipCfg();
    
    /**
    * Destructor.
    */
	virtual ~EquipCfg();

    /**
    * Constructor.
    *
    * @param    pszConfigFile pointer to zero terminated string represents
    *           configuration file full name.
    *
    * @throws   CGEMErr exception.
    */
	EquipCfg(const char* pszConfigFile) throw (CGEMErr);

    /**
    * Initializes the EquipCfg object. This incudes loading
    * of configuration XML file and non-volatile memory initialization.
    *
    * @param    pszConfigFile pointer to zero terminated string represents
    *           configuration XML file full name.
    *
    * @throws   CGEMErr exception.
    */
    void init(const char* pszConfigFile) throw (CGEMErr);

    /**
    * Terminates the EquipCfg object
    *
    * @param    pszConfigFile pointer to zero terminated string represents
    *           configuration XML file full name.
    *
    * @throws   CGEMErr exception.
    */
    void terminate();

    /**
    * Gets stored in database configuration items count.
    *
    * @return   The number of configuration items stored in 
    *           database.
    */
    uint32 getVarCfgItemsCount() const;

    /**
    * Gets VarCfgItem configuration item, which represents a GEM variable.
    *
    * @param    uiID variable ID.
    *
    * @return   pointer to VarCfgItem object, represents GEM variable.
    *           NULL pointer, if no variable exist with given ID.
    *
    * @throws   CGEMErr exception.
    */
    const VarCfgItem* getVarCfgItem(VID uiID) throw (CGEMErr);

    /**
    * Gets VarCfgItem configuration item, which represents a GEM variable.
    *
    * @param    sVarName reference to string, contains the name of variable.
    *
    * @return   pointer to VarCfgItem object, represents GEM variable.
    *           NULL pointer, if no variable exist with given ID.
    *
    * @throws   CGEMErr exception.
    */
    const VarCfgItem* getVarCfgItem(const std::string& sVarName) throw (CGEMErr);

    /**
    * Gets GEM variable value.
    *
    * @param    uiID variable ID.
    *
    * @param    pValue pointer to memory block, that contains the variable value.
    *
    * @return   Actual number of elements in pValue buffer.
    *
    * @throws   CGEMErr exception.
    */
    SECS_COUNT getVarValue(VID uiID, void* pValue) throw (CGEMErr);

    /**
    * Gets GEM variable value.
    *
    * @param    sVarName reference to string, contains the name of variable.
    *
    * @param    pValue pointer to memory block, that contains the variable value.
    *
    * @return   Actual number of elements in pValue buffer.
    *
    * @throws   CGEMErr exception.
    */
    SECS_COUNT getVarValue(const std::string& sVarName, void* pValue) throw (CGEMErr);

    const CDataItem* getVarValue(VID uiID) throw (CGEMErr);
    
    const CDataItem* getVarValue(const std::string& sVarName) throw (CGEMErr);

    /**
    * Sets GEM variable value.
    *
    * @param    uiID variable ID.
    *
    * @param    pValue pointer to memory block, that contains the variable value.
    *
    * @param    nCount number of elements in memory block, that 
    *           contains the variable value.
    *
    * @throws   CGEMErr exception.
    */
    void setVarValue(VID uiID, const void* pValue, 
        SECS_COUNT nCount = 1) throw (CGEMErr);

    /**
    * Sets GEM variable value.
    *
    * @param    sVarName reference to string, contains the name of variable.
    *
    * @param    pValue pointer to memory block, that contains the variable value.
    *
    * @param    nCount number of elements in memory block, that 
    *           contains the variable value.
    *
    * @throws   CGEMErr exception.
    */
    void setVarValue(const std::string& sVarName, const void* pValue, 
        SECS_COUNT nCount = 1) throw (CGEMErr);

    /**
    * Host sets GEM variable value.
    *
    * @param    uiID variable ID.
    *
    * @param    diValue variable value
    *
    * @return   EAC code.
    *
    * @throws   CGEMErr exception.
    */
    SECS_BYTE setVarValueHost(VID uiID, CDataItem& diValue) throw (CGEMErr);

    /**
    * Gets GEM variable ID.
    *
    * @param    sVarName reference to string, contains the name of variable.
    *
    * @return   variable ID.
    *
    * @throws   CGEMErr exception if no variable exist with given name.
    */
    VID getVarID(const std::string& sVarName) throw (CGEMErr);

    /**
    * Checks if GEM variable with given ID exist.
    *
    * @param    uiID variable ID.
    *
    * @return   true is variable with given ID exist, false otherwise.
    */
    bool isVarExist(VID uiID);
    
    /**
    * Gets GEM variable name.
    *
    * @param    uiID variable ID.
    *
    * @return   reference to string, contains the name of variable.
    *
    * @throws   CGEMErr exception if no variable exist with given ID.
    */
    const std::string& getVarName(VID uiID) throw (CGEMErr);

    /**
    * Gets the list of variables id.
    *
    * @param    lstVID reference to list of VID.
    *
    * @param    varType eGemVarType value, represents the type of
    *           variables, which id should be included in the list
    *
    * @param    bPublic true if only public variables id's will be used,
    *           false - all variable ids
    */
    void getVIDList(ListVID& lstVID, eGemVarType varType, bool bPublic = true);

    /**
    * Gets the list of variables id.
    *
    * @param    lstVID reference to list of VID.
    */
    void getAllVIDList(ListVID& lstVID);

    /**
    * Sets variable value materialization object
    *
    * @param    sVarName reference to string, contains the name of variable.
    *
    * @param    pVarMat pointer to VarMaterialize object
    */
    void setVarMaterialization(const std::string& sVarName, 
        VarMaterialize* pVarMat) throw (CGEMErr);

    /**
    * Gets AL configuration item
    *
    * @param    uiID alarm ID.
    *
    * @return   pointer to ALCfgItem object
    *
    * @throws   CGEMErr exception.
    */
    const ALCfgItem* getALCfgItem(VID uiID) throw (CGEMErr);

    /**
    * Gets AL configuration item
    *
    * @param    sALName reference to string, contains the name of alarm.
    *
    * @return   pointer to ALCfgItem object
    */
    const ALCfgItem* getALCfgItem(const std::string& sALName) throw (CGEMErr);

    /**
    * Gets AL variable ID.
    *
    * @param    sALName reference to string, contains the name of alarm.
    *
    * @return   alarm ID.
    *
    * @throws   CGEMErr exception if no alarm exist with given name.
    */
    VID getALID(const std::string& sALName) throw (CGEMErr);

    /**
    * Gets the list of alarm id.
    *
    * @param    lstALID reference to list of alarm ID.
    */
    void getALIDList(ListVID& lstALID);

    /**
    * Gets the list of enabled alarm id.
    *
    * @param    lstALID reference to list of enabled alarm ID.
    */
    void getALIDEnabledList(ListVID& lstALID);

    /**
    * Sets or clears the alarm.
    *
    * @param    uiID alarm ID
    *
    * @param    bOn true if alarm should be set, false otherwise
	*
	* @return
    *
    * @throws   CGEMErr exception.
    */
    int setAlarm(VID uiID, bool bOn) throw (CGEMErr);

    /**
    * Sets or clears the alarm.
    *
    * @param    sALName reference to string, contains the name of alarm.
    *
    * @param    bOn true if alarm should be set, false otherwise
	*
	* @return
    *
    * @throws   CGEMErr exception.
    */
    int setAlarm(const std::string& sALName, bool bOn) throw (CGEMErr);

    /**
    * Sets or clears the alarm enable status.
    *
    * @param    uiID alarm ID
    *
    * @param    bEnable true if alarm should be enabled, false otherwise
    *
    * @throws   CGEMErr exception.
    */
    void setAlarmStatus(VID uiID, bool bEnable) throw (CGEMErr);

    /**
    * Sets or clears the alarm enable status.
    *
    * @param    sALName reference to string, contains the name of alarm.
    *
    * @param    bEnable true if alarm should be enabled, false otherwise
    *
    * @throws   CGEMErr exception.
    */
    void setAlarmStatus(const std::string& sALName, bool bEnable) 
        throw (CGEMErr);

    /**
    * Checks if alarm with given ID exist.
    *
    * @param    uiID alarm ID.
    *
    * @return   true is alarm with given ID exist, false otherwise.
    */
    bool isALExist(VID uiID);

    /**
    * Gets CE configuration item.
    *
    * @param    uiID collection event ID.
    *
    * @return   pointer to CECfgItem object.
    *
    * @throws   CGEMErr exception.
    */
    const CECfgItem* getCECfgItem(VID uiID) throw (CGEMErr);

    /**
    * Gets CE configuration item
    *
    * @param    sCEName reference to string, contains the name of 
    *           collection event.
    *
    * @return   pointer to CECfgItem object.
    *
    * @throws   CGEMErr exception if no collection event 
    *           exist with given name.
    */
    const CECfgItem* getCECfgItem(const std::string& sCEName) throw (CGEMErr);

    /**
    * Gets CE variable ID.
    *
    * @param    sCEName reference to string, contains the name of 
    *           collection event.
    *
    * @return   collection event ID.
    *
    * @throws   CGEMErr exception if no collection event 
    *           exist with given name.
    */
    VID getCEID(const std::string& sCEName) throw (CGEMErr);

    /**
    * Gets the list of collection events id.
    *
    * @param    lstCEID reference to list of collection events ID.
    */
    void getCEIDList(ListVID& lstCEID);

    /**
    * Checks if collection event with given ID exist.
    *
    * @param    uiID collection event ID.
    *
    * @return   true is variable with given ID exist, false otherwise.
    */
    bool isCEExist(VID uiID);

    /**
    * Sets the collection event, sends event report to the host if enabled.
    *
    * @param    uiID collection event ID.
    *
    * @throws   CGEMErr exception.
    */
    int setEvent(CEID uiID, bool bSendBlocking = false) throw (CGEMErr);

    /**
    * Sets or clears the collection event enable status.
    *
    * @param    uiID collection event ID
    *
    * @param    bEnable true if collection event should be enabled, 
    *           false otherwise
    *
    * @throws   CGEMErr exception.
    */
    void setEventStatus(VID uiID, bool bEnable) throw (CGEMErr);

    /**
    * Sets or clears the collection event enable status.
    *
    * @param    sCEName reference to string, contains the name of 
    *           collection event.
    *
    * @param    bEnable true if collection event should be enabled, 
    *           false otherwise
    *
    * @throws   CGEMErr exception.
    */
    void setEventStatus(const std::string& sCEName, 
        bool bEnable) throw (CGEMErr);


    SECS_BYTE defineReport(RPTID uiID, 
        const ListVID& lstVID) throw (CGEMErr);

    void deleteReport(RPTID uiID, 
        MapRep::iterator& iter) throw (CGEMErr);

    void deleteAllReports() throw (CGEMErr);

    void deleteCELinkedReport(VID uiCEID) throw (CGEMErr);
    
    SECS_BYTE linkReport(VID uiCEID, 
        const ListVID& lstRPTID) throw (CGEMErr);
    
    SECS_BYTE traceInitialize(uint32 uiTRID, uint32 uiDSPER, 
        uint32 uiTOTSMP, uint32 uiREPGSZ, 
        const ListVID& lstVID) throw (CGEMErr);

    SECS_BYTE traceTerminate(uint32 uiTRID) throw (CGEMErr);

    void prepareEventReport(VID uiCEID, CDataItem& di, 
        bool bIsAnnotated) throw (CGEMErr);

    void prepareIndividualReport(VID uiRPTID, CDataItem& di, 
        bool bIsAnnotated) throw (CGEMErr);
    
    bool isVarHasLimitCapability(VID uiVID) throw (CGEMErr);

    void defineLimit(VID uiVID, 
        const LimitPrm* pLimitPrm) throw (CGEMErr);

    void deleteLimit(VID uiVID, SECS_B LIMITID = 0) throw (CGEMErr);
    
    void deleteAllLimits(bool bUpdateNVM = true) throw (CGEMErr);

    void prepareLimitReport(const ListVID& lstVID, 
        CDataItem& di) throw (CGEMErr);

    bool isLimitIDExist(VID uiVID, SECS_B LIMITID);

    /**
    * Checks if report with given ID exist.
    *
    * @param    uiID report ID.
    *
    * @return   true is variable with given ID exist, false otherwise.
    */
    bool isRptExist(RPTID uiID);

    /**
    * Gets the HSMS driver's configuration.
    *
    * @return   pointer to DrvCfgItem object, contains the HSMS 
    *           driver configuration.
    */
    DrvCfgItem* getDrvCfg()
    {
        return m_pDrvCfg;
    }
  
private:
    void cleanup();
    void initNVM() throw (CGEMErr);
    void initECNVM() throw (CGEMErr);
    void initALNVM() throw (CGEMErr);
    void initCENVM() throw (CGEMErr);
    void initRPTNVM() throw (CGEMErr);
    void initLIMNVM() throw (CGEMErr);

    void addVarToDB(VarCfgItem* pVar) throw (CGEMErr);
    void addALToDB(ALCfgItem* pAL) throw (CGEMErr);
    void addCEToDB(CECfgItem* pCE) throw (CGEMErr);

    VarCfgItem* getVar(VID uiID) throw (CGEMErr);
    ALCfgItem*  getAL(VID uiID) throw (CGEMErr);
    CECfgItem*  getCE(VID uiID) throw (CGEMErr);

    void updateEventsEnabledVar() throw (CGEMErr);
    void updateAlarmsEnabledVar() throw (CGEMErr);
    void updateAlarmsSetVar() throw (CGEMErr);
    void updateLimitNvm(VID uiVID) throw (CGEMErr);

    static int traceVarsThread(void* pvParam, Event* pEvent = NULL);
    static int monitorLimitsThread(void* pvParam, Event* pEvent = NULL);
    
    static int setEventThread(void* pvParam, Event* pEvent = NULL);


	void validateDataBase() throw (CGEMErr);
	void checkBuiltInObjects() throw (CGEMErr);

	void checkVar(const char* pszObjectName, 
				  eGemVarType type,
				  eVarAccess access,
				  eSEMISecsType dataType,
				  int iCountMin = 1,
				  int iCountMax = 1) throw (CGEMErr);

	void checkCE(const char* pszObjectName) throw (CGEMErr);

	void checkAlarmsReferences() throw (CGEMErr);
	

    MapVar m_mapVar;
    MapObjName m_mapVarName;
    MapVarMat m_mapVarMat;

    MapAL m_mapALItems;
    MapObjName m_mapALName;
    
    MapCE m_mapCEItems;
    MapObjName m_mapCEName;
    
    Mutex m_mutVarSet;
    Mutex m_mutReports;
    Mutex m_mutLimits;
    Mutex m_mutAlarm;

    CfgNVM* m_pECNVM;
    CfgNVM* m_pALNVM;
    CfgNVM* m_pCENVM;
    CfgNVM* m_pRPTNVM;
    CfgNVM* m_pLIMNVM;

    DrvCfgItem* m_pDrvCfg;

    MapRep  m_mapRep;
    MapCERep m_mapCERep;

    uint32 m_DATAID;

    MapTrace m_mapTrace;

    bool m_bTerminate;

    MapLimit m_mapLimit;

    Thread* m_pThreadLimit;

};


#endif // #ifndef EquipCfg_h_included
