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
//
#ifndef CSC_HDVICARDIMP__H
#define CSC_HDVICARDIMP__H
#include <iostream>
#include "CscDmdApi.h"
#include "CardImpBase.h"
#include "CSCBasicTypes.h"
#include "CSCInstrumentTypes.h"
#include "CErrorException.h"
#include "CException.h"
#include "CSCGenericException.h"
#include "CSCHDVIRegDef.h"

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
            if(m_startBlock->m_next->m_next == NULL)                            // list is empty
                return addBlock(m_startBlock, size, wfName);                    // add from the beginning
            else
                return addBlock(m_startBlock->m_next, size, wfName);            // add from the first added item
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
                std::vector<unsigned long>& addresses, 
                std::vector<unsigned long>& sizes)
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
    };
    
    class grp_Info
    {
    public:
        CSC::DMD::CSCHDVIMode m_Mode;
        
        bool        m_UsesOddChans,
                    m_UsesEvenChans;
        
        double      m_VLimitLo,
                    m_VLimitHi,
                    m_ILimitLo,
                    m_ILimitHi;
        
        csc::UINT32 m_VClampValueHi,
                    m_VClampValueLo,
                    m_VClampRange,
                    m_IClampValueSrc,
                    m_IClampValueSink;
        
        bool        m_VClampsEnabled,
                    m_IClampsEnabled;
        
        double      m_IRange,
                    m_VRange;
        
        unsigned long m_SampleAverageCount;
        
        CSC::DMD::CSCForceMode m_Forcemode;
        
        csc::UINT32 m_groupchan[4];
        
        wfmemManagement* m_WaveformMemManager;
        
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
    
    struct measData
    {
        csc::UINT32             m_numSamples;
        double*                 m_data;
        CSC::DMD::CSCForceMode  m_mode;
        double                  m_range;
    };

public:
    CSCHDVICardImpl(
        LTXC::Core::InstrumentInfo const * instInfo,
        csc::UINT32 module,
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
    virtual bool loadSiteMap(char *&arrSiteMap, csc::UINT32 uiSiteMapWidth, csc::UINT32 uiSiteMapDepth);
    virtual bool loadJobWideSignalMap(char *&arrJobSigMap, csc::UINT32 uiWidth, csc::UINT32 uiDepth);
    virtual bool setQualifySite(int siteCount, csc::UINT32 *qualifiedSiteBits);
    virtual bool updateQualifySite(int siteCount, int wordOffset, int wordCount, csc::UINT32 *qualifiedSiteBits);
    virtual bool getQualifySite(int &siteCount, csc::UINT32 *qualifiedSiteBits);
    virtual void clearQualifySite();
    virtual void loadInit();
    virtual void sot();
    virtual void eot();
    
    virtual csc::UINT32 readReg(const csc::UINT32 address);
    virtual void writeReg(const csc::UINT32 address, const csc::UINT32 data);
    
    virtual void burstRead(const csc::UINT32 address, unsigned long nElements, unsigned long *pData);
    virtual void burstWrite(const csc::UINT32 address, unsigned long nElements, unsigned long *data);
    
    bool enableAlarm(CSC::DMD::CSCHDVIAlarmCond toBeEnabled);
    bool disableAlarm(CSC::DMD::CSCHDVIAlarmCond toBeDisabled);
    bool getAlarmEnableStatus(CSC::DMD::CSCHDVIAlarmCond& alarmCond);
    bool getRealtimeAlarm(bool& alarm);
    bool getLatchedAlarm(bool& alarm);
    bool resetAlarm(CSC::DMD::CSCHDVIAlarmCond toBeReset);
    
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
    bool setGroupMode(const csc::UINT32 grpID, CSC::DMD::CSCHDVIMode mode);
    bool getGroupMode(const csc::UINT32 grpID, CSC::DMD::CSCHDVIMode& mode);
    
    bool close(const csc::UINT32 grpID, CSC::DMD::CSCHDVIVISConns connection);
    bool open(const csc::UINT32 grpID, CSC::DMD::CSCHDVIVISConns connection);
    bool getConnectedStatus(const csc::UINT32 grpID,CSC::DMD::CSCHDVIVISConns& status);

    bool setForceMode(const csc::UINT32 grpID, const CSC::DMD::CSCForceMode mode);
    bool getForceMode(const csc::UINT32 grpID, CSC::DMD::CSCForceMode& rmode);
    
    bool setVForce(const csc::UINT32 grpID, const double range, const double value );
    bool getVForce(const csc::UINT32 grpID, double &rvalue);
    
    bool setForceVRange(const csc::UINT32 grpID, double value);
    bool getForceVRange(const csc::UINT32 grpID, double &rvalue);
    
    bool setIForce(const csc::UINT32 grpID, const double range, const double value );
    bool getIForce(const csc::UINT32 grpID, double &rvalue);
    
    bool setIRange(const csc::UINT32 grpID, double range);
    bool getIRange(const csc::UINT32 grpID, double &rrange);
    
    bool measure(const csc::UINT32 grpID, double& measuredValue);
    bool acquire(const csc::UINT32 grpID);
    bool getCapturedSampleCount(const csc::UINT32 grpID, unsigned long& count);
    bool setSampleAverageCount(const csc::UINT32 grpID, const unsigned long numberOfSamples);
    bool getSampleAverageCount(const csc::UINT32 grpID, unsigned long& numberOfSamples);
    bool getCapturedDataBySite(const csc::UINT32 grpID, const unsigned long siteNum, std::vector<double>& measuredvalues);
    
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

    bool getAvailableIRanges(const csc::UINT32 grpID, std::vector<double>& availableIRanges);
    bool getAvailableVRanges(const csc::UINT32 grpID, std::vector<double>& availableVRanges);
    
    bool setOnOffStatus(const csc::UINT32 grpID, CSC::DMD::CSCHDVIOnOffStatus onoff);
    bool getOnOffStatus(const csc::UINT32 grpID, CSC::DMD::CSCHDVIOnOffStatus &ronoff);

    bool doVM(const csc::UINT32 grpID, csc::UINT32 avgcnt, double &rvalue);
    bool doIM(const csc::UINT32 grpID, csc::UINT32 avgcnt, double irange, double &rvalue);
    bool getRawADC(const csc::UINT32 grpID, csc::UINT32 multiplier, csc::UINT32 avgcnt, double &rvalue);
    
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
    bool unloadWaveform(const csc::UINT32 grpID, const std::string waveformName);
    bool unloadAllWaveforms(const csc::UINT32 grpID);
    bool getLoadedWaveforms(const csc::UINT32 grpID, std::vector<std::string>& waveformNames, 
                    std::vector<unsigned long>& addresses, std::vector<unsigned long>& sizes);
        
    bool setStartAddress(const csc::UINT32 grpID, const unsigned long startAddress);
    bool getStartAddress(const csc::UINT32 grpID, unsigned long& address);
    bool setStopAddress(const csc::UINT32 grpID, const unsigned long stopAddress);
    bool getStopAddress(const csc::UINT32 grpID, unsigned long& address);
    
    bool setClockFrequency(const csc::UINT32 grpID, const double clockFrequency);
    bool getClockFrequency(const csc::UINT32 grpID, double& frequency);
    
    void connectCal(const CSCHDVI::calRelayOptions toBeConnected);
    void disconnectCal(const CSCHDVI::calRelayOptions toBeDisconnected);
    CSCHDVI::calRelayOptions getCalConnectedStatus();
    
    void connectCalLoad(const CSCHDVI::calLoadOptions toBeConnected);
    void disconnectCalLoad(const CSCHDVI::calLoadOptions toBeDisconnected);
    CSCHDVI::calLoadOptions getCalLoadConnectedStatus();
    
    bool DumpGroupSelection();
private:
    csc::UINT32 read(csc::UINT32 pageSel, const csc::UINT32 address);

    void write(csc::UINT32 pageSel, const csc::UINT32 address, const csc::UINT32 data);
	
private:
    csc::UINT32 m_CurrentSelection;

    void selectBrdGrp(const csc::UINT32 grpID);
  
    bool resetSettings();
    bool resetConnections();
    
    void PASWrite(const csc::UINT32 address, const csc::UINT32 data);
    csc::UINT32 PASRead(const csc::UINT32 address);
	
    double VIS_hex2doubleV(csc::UINT32 hexval, double range);
    csc::UINT32 VIS_double2hexV(double realval, double range);
    double VIS_hex2doubleI(csc::UINT32 hexval, double range);
    csc::UINT32 VIS_double2hexI(double realval, double range);
    double PAS_hex2doubleV(csc::UINT32 hexval, double range);
    csc::UINT32 PAS_double2hexV(double realval, double range);
    
    double ADC_hex2double(csc::UINT32 hexval, csc::UINT32 multiplier);
    
    // Local admin
    csc::UINT32 m_ActiveSites[8];
    csc::UINT08 m_SiteToChannel[256][9];
    
    measData m_MeasureData[72];
    
    wfmemManagement* m_PASWaveformMemManager[2];
     
    grp_Info m_pGroupInfo[CSCHDVI::IC_SG_GRP_MAX + 1];
    bool isVISChannel(const csc::UINT32 grpID) {
            if(grpID < CSCHDVI::IC_SG_GRP_MAX) 
                return m_pGroupInfo[grpID].m_Mode == CSC::DMD::HDVI_VIS;
            else return false;
    };
    bool isPASChannel(const csc::UINT32 grpID) {
            if(grpID < CSCHDVI::IC_SG_GRP_MAX) 
                return m_pGroupInfo[grpID].m_Mode == CSC::DMD::HDVI_PAS;
            else return false;
    };
    void checkBusy(const csc::UINT32 grpID) //TODO: need for a timeout?
    {
        csc::UINT32 status, mask, cntr;
        
        if(isVISChannel(grpID))      mask = 0x4;
        else if(isPASChannel(grpID)) mask = 0x2;
        else return;
        
        cntr = 0;
        status = readReg(CSCHDVI::REGDEF::CSCHDVI_IC_ICStatus) & 0x6;
        while((status & mask) > 0)
        {
            if(cntr >= 1000)
            {
                CSCErrorHardwareFailureException e("CSCHDVICardImpl::checkBusy() - timeout waiting for the hardware");
                e.setFormattedMessage(e.getFormat(), "waiting for the hardware, timeout");
                THROW_FORMAT(e);  
            }
            usleep(1);
            status = readReg(CSCHDVI::REGDEF::CSCHDVI_IC_ICStatus) & 0x6;
            ++cntr;
        }
    };
    
    std::vector<csc::UINT32> getActiveChannels();
    std::vector<csc::UINT32> getActiveSites();
    csc::UINT32 getChannelForSite(csc::UINT32 siteNum);
};


#endif
