#pragma once
//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CSCHDVICardImpl.h $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2007 Salland Engineering
//
// Version: 1.0
// 
// Date:	$12/05/06
// Author:  $N.Colijn
//
// Description:  This is the common base class of HDVI Instrument CardImp.
//
// Revision: $Rev: 879 $           
//
#ifndef CSC_HDVICARDIMP__H
#define CSC_HDVICARDIMP__H
#include <iostream>
#include "CardImpBase.h"
#include "timer.h"
#include "CSCHDVIRegDef.h"
#include "CpuTickTime.h"

#include <map>
#include <set>
#include "CSCEvent.h"

class CSCHDVICardImpl: public CSCCardImpBase
{
    class wfmemManagement
    {
    public: 
        class wfMemBlock
        {
        public:
            csc::UINT32 m_startAddr;
            csc::UINT32 m_size;
            wfMemBlock* m_next;
            wfMemBlock* m_prev;
            std::string m_wfName;
            
            wfMemBlock() {
                m_startAddr = 0;
                m_size = 0;
                m_next = NULL;
                m_prev = NULL;
                m_wfName = "";
            }
            
            wfMemBlock(wfMemBlock* next, wfMemBlock* prev, csc::UINT32 size, std::string wfName) {
                m_next = next;
                m_prev = prev;
                m_startAddr = m_prev->m_startAddr + m_prev->m_size;
                m_size = size;
                next->m_prev = this;
                prev->m_next = this;
                m_wfName = wfName;
            }
            
            ~wfMemBlock() {
                if(m_prev != NULL)
                    delete m_prev;
            }
        };

        wfMemBlock* m_startBlock;
        wfMemBlock* m_endBlock;
   
        wfmemManagement(csc::UINT32 size){
            m_startBlock = new wfMemBlock();
            m_endBlock = new wfMemBlock();
            m_startBlock->m_next = m_endBlock;
            m_endBlock->m_prev = m_startBlock;
            m_endBlock->m_startAddr = size;
        }
        
        ~wfmemManagement(){
            if(m_endBlock != NULL)
                delete m_endBlock; //start chain reaction
        }
        
        wfMemBlock* addBlock(wfMemBlock* base, csc::UINT size, std::string wfName)
        {
            if((base->m_next->m_startAddr - (base->m_startAddr + base->m_size)) >= size)           //found some space
            {
                return new wfMemBlock(base->m_next, base, size, wfName);        //add a new block between this the next and this one
            }
            else
            {
                if(base->m_next->m_next == NULL)                                // we hit the wall (m_endBlock), no more space left
                    return NULL;
                else
                    return addBlock(base->m_next, size, wfName);                // I love recursion, some more space to check left
            }
        }
        
        wfMemBlock* addBlock(csc::UINT size, std::string wfName)
        {
                return addBlock(m_startBlock, size, wfName);                    // add from the beginning
        }

        wfMemBlock* addBlock(csc::UINT32 startAddr, csc::UINT size, std::string wfName)
        {
            wfMemBlock* iter = m_startBlock;
            while(iter->m_next != NULL)                                         //continue untill m_endBlock is reached
            {
                if((iter->m_next->m_startAddr - iter->m_startAddr + iter->m_size - 1) > (startAddr + size))
                {
                    wfMemBlock* tmp = new wfMemBlock(iter->m_next, iter, size, wfName);
                    tmp->m_startAddr = startAddr;
                    return tmp;
                }
                iter = iter->m_next;
            }
            return NULL;
        }
        
        void removeBlock(wfMemBlock* remblk)
        {
            if(remblk == m_startBlock)      //fail safe
                return;
            if(remblk == m_endBlock)        //fail safe
                return;
            
            if(remblk->m_next != NULL && remblk->m_prev != NULL)
            {
                remblk->m_prev->m_next = remblk->m_next;
                remblk->m_next->m_prev = remblk->m_prev;
                remblk->m_next = NULL;
                remblk->m_prev = NULL;
            }
            if(remblk->m_prev != NULL)  // should never occur...
            {
                remblk->m_prev->m_next = NULL;
                remblk->m_prev = NULL;
            }
            if(remblk->m_next != NULL)  // should never occur...
            {
                remblk->m_next->m_prev = NULL;
                remblk->m_next = NULL;
            }
            delete remblk;
        }
        
        void removeBlock(std::string wfName)
        {
            wfMemBlock* iter = m_startBlock->m_next;                            //dont check the start block
            while(iter->m_next != NULL)                                         //continue untill m_endBlock is reached
            {
                if(iter->m_wfName == wfName)
                {
                    removeBlock(iter);
                    return;
                }
                iter = iter->m_next;
            }
        }
        
        void getLoadedBlocks(                                                   //dont clear the vectors!
                std::vector<std::string>& waveformNames, 
                std::vector<csc::UINT32>& addresses, 
                std::vector<csc::UINT32>& sizes)
        {
            wfMemBlock* iter = m_startBlock->m_next;
            while(iter->m_next != NULL)                                         //continue untill m_endBlock is reached
            {
                waveformNames.push_back(iter->m_wfName);
                addresses.push_back(iter->m_startAddr);
                sizes.push_back(iter->m_size);
                iter = iter->m_next;
            }
        }

        wfMemBlock* findBlock(std::string wfName)
        {
            wfMemBlock* iter = m_startBlock->m_next;                            //dont check the start block
            while(iter->m_next != NULL)                                         //continue untill m_endBlock is reached
            {
                if(iter->m_wfName == wfName)
                {
                    return iter;
                }
                iter = iter->m_next;
            }
            return NULL;
        }
    };
    
    // register admin to avoid reads and rmw's
    struct registerAdminVIS
    {
        csc::UINT32 m_ulVoltageClamps;
        csc::UINT32 m_ulMeasurementUnit;
        csc::UINT32 m_ulIRange;
        csc::UINT32 m_ulForceVoltage;
        csc::UINT32 m_ulMonitorFeedback;
        csc::UINT32 m_ulMode;
        csc::UINT32 m_ulForceSense;
        csc::UINT32 m_ulSlewRate;
        csc::UINT32 m_ulKelvinClampsAlarm;
        csc::UINT32 m_ulTemperatureAlarm;
        csc::UINT32 m_ulAlarmControl;
        csc::UINT32 m_ulRTDACRange;
        csc::UINT32 m_ulRTDACControl;
        csc::UINT32 m_ulDACForce0Value;
        csc::UINT32 m_ulDACForce1Value;
        csc::UINT32 m_ulIClampSource;
        csc::UINT32 m_ulIClampSink;
        csc::UINT32 m_ulVClampHigh;
        csc::UINT32 m_ulVClampLow;
        csc::UINT32 m_ulStartMeasurement;
        csc::UINT32 m_ulMeasurementConfig;
        csc::UINT32 m_ulTempAlarmControl;
        csc::UINT32 m_ulTestCommand;
        csc::UINT32 m_ulRelays;
        csc::UINT32 m_ulWaveBufferStart;
        csc::UINT32 m_ulWaveBufferStop;
        csc::UINT32 m_ulEventControl;
        csc::UINT32 m_ulMeasBufControl;
        csc::UINT32 m_ulDACCorrection;
        csc::UINT32 m_ulLimitVHi;
        csc::UINT32 m_ulLimitVLo;   
        csc::UINT32 m_ulLimitIHi;   
        csc::UINT32 m_ulLimitILo;
        csc::UINT32 m_ulVISSelect;
//        csc::UINT32 m_ulPASBaselineInterval;
		csc::UINT32 m_ulDiffPair;
    };
    
    struct registerAdminPAS
    {
        csc::UINT32               m_ulPASTriggerMux;
        CSC::DMD::CSCHDVIRunMode    m_PASRunMode;
        csc::UINT08                 m_TriggerEvent;
    };

	struct measData
    {
        csc::UINT32             m_numSamples;
        double*                 m_data;
        CSC::DMD::CSCForceMode  m_mode;
        double                  m_range;
    };

	enum powerConf
	{
		POWER_FI 		= 1,
		POWER_FI_RANGE 	= 2,
		POWER_FV 		= 3,
		POWER_PAS 		= 4
	};

    class grp_Info
    {
    public:
        bool        m_UsesOddChans,
                    m_UsesEvenChans;

        csc::UINT32 m_groupchan[4];

        std::map<csc::UINT,csc::UINT>  m_GangingAdmin;
        csc::UINT32 m_GangingMasterGroup;

	csc::UINT32 m_BaselineCalInterval;
        csc::UINT32 m_BaselineCalTimestamp;
		
	bool m_IsGanged;
	bool m_IsDynamicGangingEnable;
		
	bool m_HasSharedGangChannels;

    public:
        std::vector<csc::UINT32> getChannels(){
            std::vector<csc::UINT32> chans;
            for(int i = 0; i < 4; i++){
                for(int j = 0; j < 18; j++){
                    if((m_groupchan[i] & (1 << j)) > 0)
                        chans.push_back(i * 18 + j);
                }
            }
            return chans;
        }
    };

	class chan_Info
	{
	public:
        registerAdminVIS m_RegAdminVIS;
		measData m_MeasureData;
		wfmemManagement* m_WaveformMemManager;
		csc::UINT32 m_VISEvents;
		csc::UINT32 m_VISMeasEvents;
        registerAdminVIS m_StoredVISState;
		registerAdminVIS m_StoredPASState;
	};

public:
    CSCHDVICardImpl(
        LTXC::Core::InstrumentInfo const * instInfo,
        csc::UINT32 slot, 
        csc::teInstrumentType insTrumentType, 
        std::string &resName);
    ~CSCHDVICardImpl();
    
    bool loadSysSignalMap();
    bool setSysDiagMap();
    bool setSysDefMap();
    bool setBrdDefMap();
    
    bool reset(const csc::UINT32 grpID, CSCHDVI::resetOptions);
        
    virtual bool loadSignalMap(char *&arrSigMap, csc::UINT32 uiSigMapWidth, csc::UINT32 uiSigMapDepth);
    virtual bool updateHWPinGrp(char *&arrSigMap, csc::UINT32 uiSigMapWidth, csc::UINT32 uiSigMapDepth, csc::UINT32 uiGrpID );
    virtual bool runOutResource();
    virtual bool releaseGroupID(const csc::UINT32 grpID);
    virtual bool hasGangGroupAllocation(const csc::UINT32 grpID);
    virtual bool loadSiteMap(char *&arrSiteMap, csc::UINT32 uiSiteMapWidth, csc::UINT32 uiSiteMapDepth);
    virtual bool loadJobWideSignalMap(char *&arrJobSigMap, csc::UINT32 uiWidth, csc::UINT32 uiDepth);
    virtual bool setQualifySite(int siteCount, csc::UINT32 *qualifiedSiteBits);
    virtual bool updateQualifySite(int siteCount, int wordOffset, int wordCount, csc::UINT32 *qualifiedSiteBits);
    virtual bool getQualifySite(int &siteCount, csc::UINT32 *qualifiedSiteBits);
    virtual void clearQualifySite();
    virtual void init();
    virtual void loadInit();
    void initSource();
    virtual void sot(bool resetAtEotStatus);
    virtual void eot(bool resetAtEotStatus);
    
    bool initGangingConfig();
    bool updateGangingConfig(csc::UINT32 grpID);
	bool changeGanging(csc::UINT32 grpID, bool enableGanging);
    
    void updatePowerConsumption(powerConf cur_cfg, powerConf new_cfg, double newval, bool connecting = false, bool disconnecting = false, bool needToSubtractPowerForSlave = false);
    
    csc::UINT32 readReg(const csc::UINT32 address);
    void writeReg(const csc::UINT32 address, const csc::UINT32 data);
    
    void burstRead(const csc::UINT32 address, csc::UINT32 nElements, csc::UINT32 *pData);
    void burstWrite(const csc::UINT32 address, csc::UINT32 nElements, csc::UINT32 *data);

    bool enableAlarm(CSC::DMD::CSCHDVIAlarmCond toBeEnabled);
    bool disableAlarm(CSC::DMD::CSCHDVIAlarmCond toBeDisabled);
    bool getAlarmEnableStatus(CSC::DMD::CSCHDVIAlarmCond& alarmCond);
    bool getRealtimeAlarm(bool& alarm);
    bool getLatchedAlarm(bool& alarm);
    bool resetAlarms();
    
    bool enableAlarm(const csc::UINT32 grpID, CSC::DMD::CSCHDVIAlarmCond toBeEnabled);
    bool disableAlarm(const csc::UINT32 grpID, CSC::DMD::CSCHDVIAlarmCond toBeDisabled);
    bool getAlarmEnableStatus(const csc::UINT32 grpID, CSC::DMD::CSCHDVIAlarmCond& alarmCond);
    bool getRealtimeAlarmStatus(const csc::UINT32 grpID, CSC::DMD::CSCHDVIAlarmCond& alarmCond);
    bool getLatchedAlarmStatus(const csc::UINT32 grpID, CSC::DMD::CSCHDVIAlarmCond& alarmCond);
    bool resetAlarm(const csc::UINT32 grpID, CSC::DMD::CSCHDVIAlarmCond toBeReset);
    bool setAlarmLimit(const csc::UINT32 grpID, CSC::DMD::CSCHDVIAlarmCond alarmType, const double limitValue);
    bool getAlarmLimit(const csc::UINT32 grpID, CSC::DMD::CSCHDVIAlarmCond alarmType, double& limit);
    
    bool isBusy(const csc::UINT32 grpID, bool &isBusy);
    
    bool select(const csc::UINT32 grpID);
    void selectBrdGrp(const csc::UINT32 grpID);
    void selectChannel(const csc::UINT32 channel);
    bool setGroupMode(const csc::UINT32 grpID, CSC::DMD::CSCHDVIMode mode);
    bool getGroupMode(const csc::UINT32 grpID, CSC::DMD::CSCHDVIMode& mode);
    
    bool close(const csc::UINT32 grpID, CSC::DMD::CSCHDVIVISConns connection);
    bool open(const csc::UINT32 grpID, CSC::DMD::CSCHDVIVISConns connection);
    bool getConnectedStatus(const csc::UINT32 grpID,CSC::DMD::CSCHDVIVISConns& status);

    bool connectDutGnd(const csc::UINT32 grpID, bool isConnect);

    bool setForceMode(const csc::UINT32 grpID, const CSC::DMD::CSCForceMode mode);
    bool getForceMode(const csc::UINT32 grpID, CSC::DMD::CSCForceMode& rmode);
    
    bool setVForce(const csc::UINT32 grpID, const double range, const double value );
    bool getVForce(const csc::UINT32 grpID, double &rvalue);
    
    bool getVRange(const csc::UINT32 grpID, double &rvalue);
    bool setFVRange(const csc::UINT32 grpID, double range, bool switchViaZero);
    bool getFVRange(const csc::UINT32 grpID, double &rvalue);
    bool setMVRange(const csc::UINT32 grpID, double value);
    bool getMVRange(const csc::UINT32 grpID, double &rvalue);
    
    bool setIForce(const csc::UINT32 grpID, const double range, const double value );
    bool getIForce(const csc::UINT32 grpID, double &rvalue, bool adjustForGang = true);
    
    bool setIRange(const csc::UINT32 grpID, double range);
    bool getIRange(const csc::UINT32 grpID, double &rrange);
    
    bool measure(const csc::UINT32 grpID, double& measuredValue);
    bool startMeasure(const csc::UINT32 grpID);
    bool startMeasure(const csc::SignalID sigID, unsigned int uCpuTrigDelay);
    bool readMeasure(const csc::UINT32 grpID, double& measuredValue);
    bool clearMeasureMemory(const csc::UINT32 grpID);
    bool acquire(const csc::UINT32 grpID);
    bool getCapturedSampleCount(const csc::UINT32 grpID, csc::UINT32& count);
    bool setSampleAverageCount(const csc::UINT32 grpID, const csc::UINT32 numberOfSamples);
    bool getSampleAverageCount(const csc::UINT32 grpID, csc::UINT32& numberOfSamples);
    bool getCapturedDataBySite(const csc::UINT32 grpID, const csc::UINT32 siteNum, std::vector<double>& measuredvalues);
    
    bool setCompensation(const csc::UINT32 grpID, CSC::DMD::CSCCompensationSetting compensation);
    bool getCompensation(const csc::UINT32 grpID, CSC::DMD::CSCCompensationSetting &compensation);
    bool setVoltageSlewRate(const csc::UINT32 grpID, CSC::DMD::CSCSlewRateSetting voltageSlewRate);
    bool getVoltageSlewRate(const csc::UINT32 grpID, CSC::DMD::CSCSlewRateSetting& voltageSlewRate);
    
    bool setVLimitHi(const csc::UINT32 grpID, double hiLimit, double vrange);
    bool getVLimitHi(const csc::UINT32 grpID, double& limit);
    bool setVLimitLo(const csc::UINT32 grpID, double loLimit, double vrange);
    bool getVLimitLo(const csc::UINT32 grpID, double& limit);
    bool setILimitHi(const csc::UINT32 grpID, double hiLimit, double irange);
    bool getILimitHi(const csc::UINT32 grpID, double& limit);
    bool setILimitLo(const csc::UINT32 grpID, double loLimit, double irange);
    bool getILimitLo(const csc::UINT32 grpID, double& limit);

    bool connectDiffMeasPair(const csc::UINT32 grpID, const csc::UINT32 pairedGrpID);
    bool disconnectDiffMeasPair(const csc::UINT32 grpID);
    bool getDiffMeasPair(const csc::UINT32 grpID, csc::UINT32& pairedGrpID);
    
    bool getAvailableIRanges(const csc::UINT32 grpID, std::vector<double>& availableIRanges);
    bool getAvailableVRanges(const csc::UINT32 grpID, std::vector<double>& availableVRanges);
    
    bool setOnOffStatus(const csc::UINT32 grpID, CSC::DMD::CSCHDVIOnOffStatus onoff);
    bool getOnOffStatus(const csc::UINT32 grpID, CSC::DMD::CSCHDVIOnOffStatus &ronoff);

    bool getGangFlag(const csc::SignalID grpID, bool & flag);
    bool setGangFlag(const csc::SignalID grpID, bool flag);

    bool getDynamicGangingEnable(csc::SignalID sigID, bool & flag);
    bool setDynamicGangingEnable(csc::SignalID sigID, bool flag);

    bool doVM(const csc::UINT32 grpID, csc::UINT32 avgcnt, double &rvalue);
    bool doIM(const csc::UINT32 grpID, csc::UINT32 avgcnt, double irange, double &rvalue);
    bool getRawADC(const csc::UINT32 grpID, csc::UINT32 multiplier, bool useCalbus, bool differential, csc::UINT32 avgcnt, double &rvalue);
    
    bool setVClampRange(const csc::UINT32 grpID, const double range);
    bool getVClampRange(const csc::UINT32 grpID, double& range);
    bool setVClampHi(const csc::UINT32 grpID, const double voltage, const double range);
    bool setVClampLo(const csc::UINT32 grpID, const double voltage, const double range);
    bool getVClampHi(const csc::UINT32 grpID, double& value);
    bool getVClampLo(const csc::UINT32 grpID, double& value);
    bool enableVClamp(const csc::UINT32 grpID);
    bool disableVClamp(const csc::UINT32 grpID);
    bool getVClampStatus(const csc::UINT32 grpID, CSC::DMD::CSCVClampStatus& status);
    
    bool setIClampSrc(const csc::UINT32 grpID, const double current, const double range);
    bool setIClampSink(const csc::UINT32 grpID, const double current, const double range);
    bool getIClampSrc(const csc::UINT32 grpID, double& value);
    bool getIClampSink(const csc::UINT32 grpID, double& value);
    bool enableIClamp(const csc::UINT32 grpID);
    bool disableIClamp(const csc::UINT32 grpID);
    bool getIClampStatus(const csc::UINT32 grpID, CSC::DMD::CSCIClampStatus& status);
    
    bool setLoopMode(const csc::UINT32 grpID, const bool loopEnable);
    bool getLoopMode(const csc::UINT32 grpID, bool& mode);
    
    bool loadWaveform(const csc::UINT32 grpID, const std::string& waveformName, 
                    const std::vector<double>& samples);
    bool loadWaveform(const csc::UINT32 grpID,
                      const std::string& waveformName, 
                      const CSC::DMD::CSCForceMode mode,
                      const double & forceRange,
                      const double & waveformRange,
                      const std::vector<double>& samples);
    bool unloadWaveform(const csc::UINT32 grpID, const std::string waveformName);
    bool unloadAllWaveforms(const csc::UINT32 grpID);
    bool getLoadedWaveforms(const csc::UINT32 grpID, std::vector<std::string>& waveformNames, 
                    std::vector<csc::UINT32>& addresses, std::vector<csc::UINT32>& sizes);
    bool trigger(const csc::UINT32 grpID, const CSC::DMD::CSCHDVIRunDirection runDirection);  
    bool trigger(const csc::UINT32 grpID);

    bool setRunParameters(const csc::UINT32 grpID, const std::string& waveformName);
    bool setStartAddress(const csc::UINT32 grpID, const csc::UINT32 startAddress);
    bool getStartAddress(const csc::UINT32 grpID, csc::UINT32& address);
    bool setStopAddress(const csc::UINT32 grpID, const csc::UINT32 stopAddress);
    bool getStopAddress(const csc::UINT32 grpID, csc::UINT32& address);
    
    bool setRunMode(const csc::UINT32 grpID, CSC::DMD::CSCHDVIRunMode runMode);
    bool getRunMode(const csc::UINT32 grpID, CSC::DMD::CSCHDVIRunMode& mode);
    bool setClockFrequency(const csc::UINT32 grpID, const double clockFrequency);
    bool getClockFrequency(const csc::UINT32 grpID, double& frequency);
    
    bool setBaselineCalibration(const csc::UINT32 grpID, signed int interval);
	bool getBaselineCalibration(const csc::UINT32 grpID, signed int& interval);

    bool selectVISMode(const csc::UINT32 grpID, const CSC::DMD::CSCHDVIVISMode mode);
    bool selectVISMemoryMode(const csc::SignalID sigID, bool isForceCurrent, bool isGang);
    bool getSelectedVISMode(const csc::UINT32 grpID, CSC::DMD::CSCHDVIVISMode& mode);
    
    bool selectPASMode(const csc::UINT32 grpID, CSC::DMD::CSCHDVIPASMode mode);
    bool getSelectedPASMode(const csc::UINT32 grpID, CSC::DMD::CSCHDVIPASMode& mode);
    
    bool setAccuracyMode(const csc::UINT32 grpID, CSC::DMD::CSCHDVIAccuracyMode mode);
    bool getAccuracyMode(const csc::UINT32 grpID, CSC::DMD::CSCHDVIAccuracyMode& mode);
    
    void connectCal(const CSCHDVI::calRelayOptions toBeConnected);
    void disconnectCal(const CSCHDVI::calRelayOptions toBeDisconnected);
    CSCHDVI::calRelayOptions getCalConnectedStatus();
    
    void connectCalLoad(const CSCHDVI::calLoadOptions toBeConnected);
    void disconnectCalLoad(const CSCHDVI::calLoadOptions toBeDisconnected);
    CSCHDVI::calLoadOptions getCalLoadConnectedStatus();
    
    bool DumpGroupSelection();
    
    void routeEvents(
            const std::map<const CSCEvent, csc::RouteID, CSCEvent>& mapEvents, 
            const std::set<csc::UINT32>& setEventLines, 
            std::multimap<csc::UINT32, const CSCEvent*>& mapConnections);
    void clearRoutes();

    bool connectSyncEvent(csc::Channel channel, CSC::DMD::CSCEventType eventType, int syncLine);
    bool disconnectSyncEvent(csc::Channel channel, CSC::DMD::CSCEventType eventType, int syncLine);
    void disconnectAllSyncEvents();
    
    csc::UINT32 get_BIRevision(){ return m_BIRevision; };
    csc::UINT32 get_ICRevision(){ return m_ICRevision; };
    csc::UINT32 get_ICBuildDate(){ return m_ICBuildDate; };

    void disableVISSelectProtection() { m_disableVISSelectProtection = true; };


private:
    // SPR189744: HDVI waveform (and name) must unique for a source type.
    std::map<std::string, CSC::DMD::CSCHDVIMode> m_modesByLoadedWfName; // [wfname]=HDVIMode, recording the mode while loading the waveform.
    csc::UINT32 m_CurrentSelection;
    bool m_ActiveSiteChanged;
    
    bool m_DoHardwareRead;
    bool m_TesterOnline;
  
    bool m_OverridePowerConsumption;
  
    // Used to keep the current qualified sites
    int         m_siteCountShadow;
    csc::UINT32 m_siteBitsShadow[32]; // 32 site registers, 32 sites per register
    bool m_isConnectStateDbg;
    bool m_isSotCalledFirstTime;
    
    void printConnectState(std::string msg);
    bool resetSettings(const csc::UINT32 grpID);
    bool resetConnections(const csc::UINT32 grpID);
    
    void VISWrite(const csc::UINT32 address, const csc::UINT32 data, const csc::UINT32 mask);
    csc::UINT32 VISRead(const csc::UINT32 address);
    
    void PASWrite(const csc::UINT32 address, const csc::UINT32 data);
    csc::UINT32 PASRead(const csc::UINT32 address);
	
    double VIS_hex2doubleV(csc::UINT32 hexval, double range);
    csc::UINT32 VIS_double2hexV(double realval, double range);
    double VIS_hex2doubleI(csc::UINT32 hexval, double range);
    csc::UINT32 VIS_double2hexI(double realval, double range);
    double PAS_hex2doubleV(csc::UINT32 hexval, double range);
    csc::UINT32 PAS_double2hexV(double realval, double range);
    
    double ADC_hex2double(csc::UINT32 hexval, csc::UINT32 multiplier);
    
    bool DoBaselineCalibration(const csc::UINT32 grpID);
    double getAdcPasValue(int iChannel, double PasRange, double forcedPasValue);
    csc::UINT32 getJupiterPasDirectCalFactor(int iPasChannel, int PasRange, bool GetOffset);
    int setJupiterPasHexCalFactor(int iChannel, int PasRange, csc::UINT32 hexOffset, csc::UINT32 hexGain);
    
    std::vector<csc::UINT32> m_ActiveChannels;
    std::set<csc::UINT32> m_FreeGangGroups;

    wfmemManagement* m_PASWaveformMemManager[2];
    registerAdminPAS m_PASSettings[2];
    CSC::DMD::CSCHDVIPASMode m_PASMode;

    double m_PowerConsumption;
    
    csc::UINT32 m_BIRevision;
    csc::UINT32 m_ICRevision;
    csc::UINT32 m_ICBuildDate;

    bool m_disableVISSelectProtection;

    CSCHDVI::hardwareID m_HARDWARE_ID;
    
    csc::UINT32 m_resID;
    
    grp_Info m_GroupInfo[CSCHDVI::IC_SG_GRP_MAX + 1];
    chan_Info m_ChannelInfo[CSCHDVI::HDVI_NUMBEROFCHANNELS+1];

    // TBD - need to remove after FPGA support read/mask register on BI_BP_EVENT_CTRL
    csc::UINT32 m_biBpEventCtrlReg; // BI_BP_EVENT_CTRL cache 

    bool isVISChannel(const csc::UINT32 grpID) {
        CSC::DMD::CSCHDVIMode mode;
        getGroupMode(grpID, mode);
        return (mode == CSC::DMD::HDVI_VIS);
    };
    bool isPASChannel(const csc::UINT32 grpID) {
        CSC::DMD::CSCHDVIMode mode;
        getGroupMode(grpID, mode);
        return (mode == CSC::DMD::HDVI_PAS);
    };
    
    void checkBusy(CSCHDVI::busyFlags flags);
    inline void checkBusy(const csc::UINT32 grpID)
    {
        checkBusy(CSCHDVI::BUSY_ALL);
    };
    
    //std::vector<csc::UINT32> getActiveChannels();
    
    
    void updateActiveChannels();
    std::vector<csc::UINT32>* getActiveChannels(){ return &m_ActiveChannels; };
    std::vector<csc::UINT32> getActiveChannels2(csc::UINT32 grpID);
    
    std::vector<csc::UINT32> getActiveSites();
    csc::UINT32 getChannelForSite(csc::UINT32 siteNum);

    csc::UINT32 m_StoredSelection;
    inline void storeSelection()
    {
        m_StoredSelection = m_CurrentSelection;
    }
    
    inline void restoreSelection()
    {
        if(m_StoredSelection != 0xFFFFFFFF)
        {
            select(m_StoredSelection);
            m_StoredSelection = 0xFFFFFFFF;
        }
    }

    void setAdminReg(const csc::UINT32 grpID, const csc::UINT32 address, const csc::UINT32 value, const csc::UINT32 mask);
    bool getAdminReg(const csc::UINT32 grpID, const csc::UINT32 address, csc::UINT32& value);
	bool getAdminRegChannel(const csc::UINT32 channel, const csc::UINT32 address, csc::UINT32& value);

    bool startVM(const csc::UINT32 grpID, csc::UINT32 avgcnt);
    bool readVM(const csc::UINT32 grpID, csc::UINT32 avgcnt, double &rvalue); 
    bool startIM(const csc::UINT32 grpID, csc::UINT32 avgcnt);
    bool readIM(const csc::UINT32 grpID, csc::UINT32 avgcnt, double irange, double &rvalue);
    
private: // debug for time measurements
    int TimerMode;	// set this to ON or OFF in your main() function
    double cpuFreq;
    unsigned long long cpuCnt;
    unsigned long long startCnt [TIMER_ARRAY];
    unsigned long long stopCnt;
    unsigned long long elapsedCnt;
    unsigned long long elapsedTime;
    
    unsigned long long uwait_start;
    unsigned long long uwait_cntr;
    inline void uwait(csc::UINT32 usec)
    {
        unsigned long long wait_cycles = (unsigned long long)(usec * cpuFreq * 1000);
        GET_CPU_CNT(uwait_start);
        GET_CPU_CNT(uwait_cntr);
        while((uwait_cntr - uwait_start) < wait_cycles)
            GET_CPU_CNT(uwait_cntr);
    }
};


#endif
