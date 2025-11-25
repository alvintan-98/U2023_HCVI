#pragma once
//*******************************************************************
//
//	$Workfile: hdviType.h $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2007 Salland Engineering
//
// 
// Description: This class represents hdvi type instrument.
//             
// Revision: $Rev: 861 $        
//-------------------------------------------------------------------
//

#if !defined( __HDVI_TYPE_H__ )
#define __HDVI_TYPE_H__


#include "CInstrumentType.h"
#include "CSCMessageDriverInterface.h"
#include "CSCHDVICardImpl.h"

/**
 Description:
 \n This class supports the HDVI instrument type. It is the child of
 CInstrumentType base class. It provides access to HDVI type boards
 to users. Board specific parameters will be checked at this class. On
 this level it searches for board list to operate from resource map
 associated with the qualified sites and given system signal ID. 
 \n
*/

class CSCHDVIType : public CSCInstrumentType
{
public:
    // Constructor, it is instantiated by CSCInsturmentManager 
    // The parameter is passed in is the resource map object
    CSCHDVIType( CSCRM_ResMapInterface* pRsMap );

    // Desctructor, clean up any memory allocated by this class
    virtual ~CSCHDVIType();

    //##Documentation
    //## Returns the instrument Type Id
    csc::teInstrumentType getInstrumentTypeId ( );

    //##Documentation
    //## This method instantiates the HDVICardImpl class and does
    //## the enrollment of device driver for each HDVICardImpl class.
    //## One board is associated with one device driver. It can be invoked
    //## by CSCInstrumentManager at the load time and system init time.
    bool enrollDriver(  csc::UINT32 slotNum, 
                        LTXC::Core::InstrumentInfo const * instInfo);

    //##Documentation
    //## This function will be called at the system init time, when dmd_exe 
    //## is being brought up. It requests each hdvi in the system 
    //## to do board initialization
    void initInstruments();

    //##Documentation
    //## This function will be called at load init, which is when a test
    //## program is being loaded
    //## It requests each hdvi in the system do loadinit
    void loadInit() ;

    //##Documentation
    //## This function will be called when the test program unloads
    //## It requests each hdvi in the system do unload
    void unload() ;

    //##Documentation
    //## This function will be called at the end of Adapterboard Resolve
    //## It requests each hdvi in the system initialize source to VIS
    void initSource() ;

    //##Documentation
    //## The function will be called at the start of test (SOT). 
    //## It requests each hdvi in the system do sot
    virtual void sot();

    //##Documentation
    //## The function will be called at the end of test (EOT). 
    //## It requests each hdvi in the system do eot
    virtual void eot();

    //##Documentation
    //## load the signal and scanchain map 
    virtual bool loadResource( csc::UINT32 slot,
                               CSCRM_SigSiteMap* pSigSiteMap);
    //## Similar to loadResouce method except it loads a single group info only
    virtual bool updateHWPinGrp(csc::UINT32 slot, 
                                csc::UINT32 grpID, 
                                CSCRM_SigSiteMap* pSigSiteMap);

    //## check if there are gang resources available to allocate
    //## since updateHWPinGrp can cause uneven pingrp settings per slot, 
    //## this function must be checked by slot
    //## Returns true when no more internal groupIDs are available to allocate for the gang master group (Need to free up a SignalID (ganged))
    //## Returns false when the are internal groupIDs left to allocated (no need to free up any SignalIDs)
    virtual bool runOutResource(csc::UINT32 slot);
    
    //## Release the resources for a groupID. Will release the gang resource when allocated
    //## Release will always be done on all slot combinations applicable to the SignalID
    //## Returns true when the instrument has freed up an allocation
    //## Returns false the instrument did not free up an allocation.
    //## When false is returned, this means that the provided SignalID did not have an ganged group to free up.
    //## In this case if we have run out of gang resources, another SignalID needs to be freed up (and hope for a freed up gang master group)
    virtual bool releaseSignalID(csc::UINT32 slot, 
                                 csc::UINT32 grpID);
    
    //## returns true if the provided SignalID has an allocated internal groupID for ganging
    virtual bool hasGangGroupAllocation(csc::UINT32 slot, 
                                        csc::UINT32 grpID);

    //##Documentation
    //## Generate signal tabled
    //## Only used when the user links a test program
    virtual bool generateTables(csc::UINT32 sigGroupCount,
                                csc::UINT32 siteCount, 
                                csc::UINT32 channelCount,
                                CSCRM_SigSiteMap* pSigSiteMap);
    //##Documentation
    //## Sets the table info for the signal maps
    //## Only used when the user links a test program
    virtual bool setTableInfo( csc::SignalID sigGroupID, 
                               csc::Site site,
                               csc::Channel channel,
                               CSCRM_SigSiteMap *pSigSiteMap, 
                               bool bGroup, 
                               CSC::DMD::CSCSignalType sigType );
    //##Documentation
    //## Gets the qualified sites
    virtual bool getQualifySite( int &siteCount, csc::UINT32 *qualifiedSiteBits);
    //##Documentation
    //## sets the qualified sites
    virtual bool setQualifySite(int siteCount,  csc::UINT32 *qualifiedSiteBits);
    virtual bool updateQualifySite(int siteCount, int wordOffset, int wordCount,  csc::UINT32 *qualifiedSiteBits);
    //##Documentation
    //## returns if a functional test is available
    virtual bool isFuncTestAvailable() { return false; }
    //##Documentation
    //## returns if idd is available
    virtual bool isIddAvailable() { return false; }

//------------------------------------------------------------------------------
// START USER FUNCTIONS
//------------------------------------------------------------------------------

// HDVI
    //##Documentation
    //## Enable an alarm on all HDVI resources
    virtual void enableAlarm(
                CSC::DMD::CSCHDVIAlarmCond toBeEnabled);
    //##Documentation
    //## Disables an alarm on all HDVI resources
    virtual void disableAlarm(
                CSC::DMD::CSCHDVIAlarmCond toBeDisabled);
    //##Documentation
    //## returns the alarm enable status
    virtual void getAlarmEnableStatus(
                CSC::DMD::CSCHDVIAlarmCond& alarmCond);
    //##Documentation
    //## returns if there is real time alarm
    virtual void getRealtimeAlarm(
                bool& alarm);
    //##Documentation
    //## returns is there is a latched alarm
    virtual void getLatchedAlarm(
                bool& alarm);
    //##Documentation
    //## resets all alarms
    virtual void resetAlarms();

    //##Documentation
    //## read a register
    virtual void readReg(
                const csc::Slot slot, 
                const csc::UINT32 address,
                csc::UINT32& data);
    //##Documentation
    //## write a register
    virtual void writeReg(
                const csc::Slot slot, 
                const csc::UINT32 address, 
                const csc::UINT32 data);
    //##Documentation
    //## burst read
    virtual void burstRead(
                const csc::Slot slot,
                const csc::UINT32 address, 
                csc::UINT32 nElements, 
                csc::UINT32 *pData);
    //##Documentation
    //## burst write
    virtual void burstWrite(
                const csc::Slot slot,
                const csc::UINT32 address, 
                csc::UINT32 nElements, 
                csc::UINT32 *data);
    //##Documentation
    //## aqcuire the captured data
    virtual void acquire(
                const csc::SignalID sigID);
    //##Documentation
    //## select a signal
    virtual void select(
                const csc::SignalID sigID);
    
    //##Documentation
    //## select a predefined board group
    //## valid groups are:
    //##    IC_SG_SYS_BRD_ALL
    //##    IC_SG_SYS_BRD_NONE
    //##    IC_SG_SYS_BRD_ODD
    //##    IC_SG_SYS_BRD_EVEN
    void selectBrdGrp(
                const csc::Slot slot,
                const csc::UINT32 grpID);
    //##Documentation
    //## select a channel (0..72)
    void selectChannel(
                const csc::Slot slot,
                const csc::UINT32 channel);
    //##Documentation
    //## Set group mode to VIS or PAS
    virtual void setGroupMode(
                const csc::UINT32 sigID, 
                CSC::DMD::CSCHDVIMode mode);
    //##Documentation
    //## returns the group mode
    virtual void getGroupMode(
                const csc::UINT32 sigID, 
                CSC::DMD::CSCHDVIMode& mode);
    //##Documentation
    //## Close relays in the connection matrix
    virtual void close(
                const csc::SignalID sigID, 
                CSC::DMD::CSCHDVIVISConns connection);
    //##Documentation
    //## Open relays in the connection matrix
    virtual void open(
                const csc::SignalID sigID, 
                CSC::DMD::CSCHDVIVISConns connection);
    //##Documentation
    //## get the connected status of the relays in the connection matrix
    virtual void getConnectedStatus(
                const csc::SignalID sigID,
                CSC::DMD::CSCHDVIVISConns& status);
    //##Documentation
    //## Close or open the DUT-GND.
    //## This function should only be used for the VI.Connect and VI.Disconnect DIAG APIs.
    void connectDutGnd(
                const csc::SignalID sigID, 
                bool isConnect);
    //##Documentation
    //## Turns the signal on
    virtual void turnOn(
                const csc::SignalID sigID);
    //##Documentation
    //## Turns the signal off
    virtual void turnOff(
                const csc::SignalID sigID);
    //##Documentation
    //## returns the on/off status
    virtual void getOnOffStatus(
                const csc::SignalID sigID,
                CSC::DMD::CSCHDVIOnOffStatus& status);
    virtual void getGangFlag(
                const csc::SignalID sigID,
                bool & flag);
    virtual void setGangFlag(
                const csc::SignalID sigID,
                bool flag);

    //##Documentation
    //## methods to access the status of the dynamic ganging enable flag
    virtual void getDynamicGangingEnable(csc::SignalID sigID, bool & flag);
    virtual void setDynamicGangingEnable(csc::SignalID sigID, bool flag);
    
//HDVI Shared functions between VIS and PAS. Signal->select determines the behaviour of these functions
    //##Documentation
    //## Sets the loopmode
    virtual void setLoopMode(
                const csc::SignalID sigID, 
                const bool loopEnable);
    //##Documentation
    //## gets the loop mode
    virtual void getLoopMode(
                const csc::SignalID sigID,
                bool& mode);
    //##Documentation
    //## Sets the force voltage level and the voltage range
    virtual void setVForce(
                const csc::SignalID sigID, 
                const double range, 
                const double value);
    //##Documentation
    //## returns the forced voltage
    virtual void getVForce(
                const csc::SignalID sigID,
                double& value);
    //##Documentation
    //## Returns the force voltage range
    virtual void getForceVRange(
                const csc::SignalID sigID,
                double& vrange);
    //##Documentation
    //## sets the start and stop addres based on the waveformname
    virtual void setRunParameters(
                    const csc::SignalID sigID,
                    const std::string& waveformName);
    //##Documentation
    //## sets the start address to start sourceing
    virtual void setStartAddress(
                const csc::SignalID sigID, 
                const csc::UINT32 startAddress);
    //##Documentation
    //## gets the start address
    virtual void getStartAddress(
                const csc::SignalID sigID,
                csc::UINT32& address);
    //##Documentation
    //## sets the stop address to stop sourcing
    virtual void setStopAddress(
                const csc::SignalID sigID, 
                const csc::UINT32 stopAddress);
    //##Documentation
    //## gets the stop address
    virtual void getStopAddress(
                const csc::SignalID sigID,
                csc::UINT32& address);
    //##Documentation
    //## returns if the signal is busy
    virtual void isBusy(
                const csc::SignalID sigID,
                bool& isBusy);
    //##Documentation
    //## Load a waveform
    virtual void loadWaveform(
                const csc::SignalID sigID, 
                const std::string& waveformName, 
                const std::vector<double>& samples);
    virtual void loadWaveform(
                const csc::SignalID sigID, 
                const std::string& waveformName, 
                const CSC::DMD::CSCForceMode mode,
                const double & forceRange,
                const double & waveformRange,
                const std::vector<double>& samples);
    //##Documentation
    //## unload a waveform from memory
    virtual void unloadWaveform(
                const csc::SignalID sigID, 
                const std::string& waveformName);
    //##Documentation
    //## Unload all waveforms from memory
    virtual void unloadAllWaveforms(
                const csc::SignalID sigID);
    //##Documentation
    //## gets the info of the loaded waveforms
    virtual void getLoadedWaveforms(
                const csc::SignalID sigID, 
                std::vector<std::string>& waveformNames, 
                std::vector<csc::UINT32>& addresses, 
                std::vector<csc::UINT32>& sizes);
    //##Documentation
    //## Trigger a VIS signal
    virtual void trigger(
                const csc::SignalID sigID,
                const CSC::DMD::CSCHDVIRunDirection runDirection);
    //##Documentation
    //## Trigger a PAS signal
    virtual void trigger(
                const csc::SignalID sigID);
    //##Documentation
    //## returns the available voltage ranges
    virtual void getAvailableVRanges(
                const csc::SignalID sigID, 
                std::vector<double>& availableVRanges);

//HDVI VIS
    //##Documentation
    //## Select the VIS Mode
    virtual void selectVISMode(
                const csc::SignalID sigID, 
                const CSC::DMD::CSCHDVIVISMode mode);
    void selectVISMemoryMode(
                const csc::SignalID sigID, 
                bool isForceCurrent,
                bool isGang);
    //##Documentation
    //## Gets the selected VIS mode
    virtual void getSelectedVISMode(
                const csc::SignalID sigID, 
                CSC::DMD::CSCHDVIVISMode& mode);
    //##Documentation
    //## sets the output mode of the VIS
    virtual void setAccuracyMode(
                const csc::SignalID sigID, 
                const CSC::DMD::CSCHDVIAccuracyMode mode);
    //## gets the output mode of the VIS
    virtual void getAccuracyMode(
                const csc::SignalID sigID, 
                CSC::DMD::CSCHDVIAccuracyMode& mode);
    //##Documentation
    //## sets the force mode
    virtual void setForceMode(
                const csc::SignalID sigID, 
                const CSC::DMD::CSCForceMode mode);
    //##Documentation
    //## sets the force mode and specifies the ganged signals
    virtual void setForceMode(
                const csc::SignalID sigID, 
                const CSC::DMD::CSCForceMode mode, 
                const std::vector<std::string>& gangSlaveSignals);
    //##Documentation
    //## gets the force mode
    virtual void getForceMode(
                const csc::SignalID sigID,
                CSC::DMD::CSCForceMode& mode);
    //##Documentation
    //## Gets the ganged signals
    virtual void getGangedSignals(
                const csc::SignalID sigID, 
                std::vector<std::string>& gangedSignals);
    
    //##Documentation
    //## Connect a differential measure pair
    virtual void connectDiffMeasPair(
                    const csc::SignalID sigID, 
                    const csc::SignalID pairedSigID);
    //##Documentation
    //## Disconnect a differential measure pair
    virtual void disconnectDiffMeasPair(
                    const csc::SignalID sigID);
    //##Documentation
    //## Get the connected differential maisure pair
    virtual void getDiffMeasPair(
                    const csc::SignalID sigID,
                    csc::SignalID& pairedSigID);
    
    //##Documentation
    //## Gets the available current ranges
    virtual void getAvailableIRanges(
                const csc::SignalID sigID, 
                std::vector<double>& availableIRanges);
    //##Documentation
    //## Sets the forec current value and the current range
    virtual void setIForce(
                const csc::SignalID sigID, 
                double range, double value);
    //##Documentation
    //##  Returns the force current value
    virtual void getIForce(
                const csc::SignalID sigID,
                double& value);
    //##Documentation
    //## returns the current range
    virtual void getIRange(
                const csc::SignalID sigID,
                double& irange);
    //##Documentation
    //## sets the high voltage clamp value
    virtual void setVClampHi(
                const csc::SignalID sigID, 
                const double voltage, 
                const double range);
    //##Documentation
    //## Sets the low voltage clamp value
    virtual void setVClampLo(
                const csc::SignalID sigID, 
                const double voltage, 
                const double range);
    //##Documentation
    //## returns the high volatge clamp value
    virtual void getVClampHi(
                const csc::SignalID sigID,
                double& value);
    //##Documentation
    //## returns the low voltage clamp value
    virtual void getVClampLo(
                const csc::SignalID sigID,
                double& value);
    //##Documentation
    //## Sets the current clamp source value
    virtual void setIClampSrc(
                const csc::SignalID sigID, 
                const double current, 
                const double range);
    //##Documentation
    //## Sets the currect clamp sink value
    virtual void setIClampSink(
                const csc::SignalID sigID, 
                const double current, 
                const double range);
    //##Documentation
    //## returns the current clamp source value
    virtual void getIClampSrc(
                const csc::SignalID sigID,
                double& value);
    //##Documentation
    //## gets the current clamp sink value
    virtual void getIClampSink(
                const csc::SignalID sigID,
                double& value);
    //##Documentation
    //## sets the compensation setting
    virtual void setCompensation(
                csc::SignalID sigGroupID, 
                CSC::DMD::CSCCompensationSetting compensation);
    //##Documentation
    //## sets the compensation setting
    virtual void getCompensation(
                csc::SignalID sigGroupID, 
                CSC::DMD::CSCCompensationSetting &compensation);
    //##Documentation
    //## sets the volatge slewrate setting
    virtual void setVoltageSlewRate(
                const csc::SignalID sigID, 
                CSC::DMD::CSCSlewRateSetting voltageSlewRate);
    //##Documentation
    //## returns the voltage slewrate setting
    virtual void getVoltageSlewRate(
                const csc::SignalID sigID,
                CSC::DMD::CSCSlewRateSetting& voltageSlewRate);
    //##Documentation
    //## setVLimitHi set the expected high voltage of the signals 
    //## associated with the signal group.
    virtual void setVLimitHi ( 
                csc::SignalID    sigId,
                double           hiLimit,
                double           vrange );
    //##Documentation
    //## getVLimitHi get the expected high limit of the first channel
    //## associated with the signal group.
    virtual double getVLimitHi ( 
                csc::SignalID    sigId );
    //##Documentation
    //## setVLimitLo set the expected low voltage of the signals 
    //## associated with the signal group.
    virtual void setVLimitLo ( 
                csc::SignalID    sigId,
                double           hiLimit,
                double           vrange );
    //##Documentation
    //## getVLimitHi get the expected low limit of the first channel
    //## associated with the signal group.
    virtual double getVLimitLo ( 
                csc::SignalID    sigId );
    //##Documentation
    //## setILimitHi set the expected high current of the signals 
    //## associated with the signal group.
    virtual void setILimitHi ( 
                csc::SignalID    sigId,
                double           hiLimit,
                double           irange );
    //##Documentation
    //## getILimitHi get the expected high limit of the first channel
    //## associated with the signal group.
    virtual double getILimitHi ( 
                csc::SignalID    sigId );
    //##Documentation
    //## setILimitLo set the expected low current of the signals 
    //## associated with the signal group.
    virtual void setILimitLo ( 
                csc::SignalID    sigId,
                double           loLimit,
                double           irange );
    //##Documentation
    //## getILimitHi get the expected low limit of the first channel
    //## associated with the signal group.
    virtual double getILimitLo ( 
                csc::SignalID    sigId );
    //##Documentation
    //## Enables an alarm for a signal
    virtual void enableAlarm(
                const csc::SignalID sigID, 
                CSC::DMD::CSCHDVIAlarmCond toBeEnabled);
    //##Documentation
    //## Disables an alarm for a signal
    virtual void disableAlarm(
                const csc::SignalID sigID, 
                CSC::DMD::CSCHDVIAlarmCond toBeDisabled);
    //##Documentation
    //## Returns the alarm enable status for a signal
    virtual void getAlarmEnableStatus(
                const csc::SignalID sigID,
                CSC::DMD::CSCHDVIAlarmCond& alarmCond);
    //##Documentation
    //## Returns the realtinme alarm status for a signal
    virtual void getRealtimeAlarmStatus(
                const csc::SignalID sigID,
                CSC::DMD::CSCHDVIAlarmCond& alarmCond);
    //##Documentation
    //## Returns the latched alarm status for a signal
    virtual void getLatchedAlarmStatus(
                const csc::SignalID sigID,
                CSC::DMD::CSCHDVIAlarmCond& alarmCond);
    //##Documentation
    //## Resets a latched alarm for a signal
    virtual void resetAlarm(
                const csc::SignalID sigID, 
                CSC::DMD::CSCHDVIAlarmCond toBeReset);
    //##Documentation
    //## Sets the alarm limit
    virtual void setAlarmLimit(
                const csc::SignalID sigID, 
                CSC::DMD::CSCHDVIAlarmCond alarmType, 
                const double limitValue);
    //##Documentation
    //## Gets the alarm limit
    virtual void getAlarmLimit(
                const csc::SignalID sigID, 
                CSC::DMD::CSCHDVIAlarmCond alarmType,
                double& limit);
    //##Documentation
    //## Trigger a measurement. result is stored in the measurement buffer and is returned.
    virtual void measure(
                const csc::SignalID sigID,
                double& measuredValue);
    //##Documentation
    //## Trigger a measurement.
    virtual void startMeasure(
                const csc::SignalID sigID);
    //##Documentation
    ///## start the measurement with a delay and make sure that a captured count increment by 1
    ///## return true if start measurement is successful; otherwise, false
    virtual void startMeasure(
                const csc::SignalID sigID,
                unsigned int uCpuTrigDelay);
    //##Documentation
    //## Read a measurement. result is stored in the measurement buffer and is returned.
    virtual void readMeasure(
                const csc::SignalID sigID,
                double& measuredValue);
    //##Documentation
    //## Clear measurement memory.
    virtual void clearMeasureMemory(
                const csc::SignalID sigID);
    //##Documentation
    //## returns the number of captured samples
    virtual void getCapturedSampleCount(
                const csc::SignalID sigID,
                csc::UINT32& count);
    //##Documentation
    //## Sets the average count taken for each sample
    virtual void setSampleAverageCount(const csc::SignalID sigID, const csc::UINT32 numberOfSamples);
    //##Documentation
    //## Gets the average count taken for each sample
    virtual void getSampleAverageCount(const csc::SignalID sigID, csc::UINT32& numberOfSamples);
    //##Documentation
    //## returns the captured samples for a site (will be removed/changed te return a vector of doubles)
    virtual void getCapturedDataBySite(
                const csc::SignalID sigID, 
                const csc::UINT32 siteNum, 
                std::vector<double>& measuredvalues);
//HDVI PAS
    //##Documentation
    //## Select the PAS Mode
    virtual void selectPASMode(
                const csc::SignalID sigID, 
                CSC::DMD::CSCHDVIPASMode mode);
    //##Documentation
    //## Get the selected PAS Mode
    virtual void getSelectedPASMode(
                const csc::SignalID sigID, 
                CSC::DMD::CSCHDVIPASMode& mode);
    //##Documentation
    //## Sets the run mode
    virtual void setRunMode(
                const csc::SignalID sigID, 
                CSC::DMD::CSCHDVIRunMode runMode);
    //##Documentation
    //## gets the runmode
    virtual void getRunMode(
                const csc::SignalID sigID,
                CSC::DMD::CSCHDVIRunMode& mode);
    //##Documentation
    //## Sets the clock frequency
    virtual void setClockFrequency(
                const csc::SignalID sigID, 
                const double clockFrequency);
    //##Documentation
    //## gets the clock frequency
    virtual void getClockFrequency(
                const csc::SignalID sigID,
                double& frequency);
    //##Documentation
    //## Do a baseline calibration on the selected channels
    virtual void setBaselineCalibration(
                    const csc::SignalID sigID,
                    signed int interval);
	//##Documentation
    //## Get the interval of the baseline calibration on the selected channels
    virtual void getBaselineCalibration(
                    const csc::SignalID sigID,
                    signed int& interval);

//------------------------------------------------------------------------------
// END USER FUNCTIONS
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// START EVENT FUNCTIONS
//------------------------------------------------------------------------------
    
   //-------------------------------------------------------------------
   //
   // routeEvents routes event lines to event resources on a particular board.
   //
   // [in]  csc::Slot       slot - Instrument slot
   // [in]  const set<const CSCEvent, csc::RouteID, CSCEvent>&  mapEvents - map events to their route IDs
   // [in]  const set<UINT32>&  setEventLines - set of available event lines
   //
   // [out] map<UINT32, const CSCEvent*>&   mapConnections - map event lines to events
   //        after routing
   //
   // return void  
   //-------------------------------------------------------------------
   //
  virtual void routeEvents(const csc::Slot slot, 
      const std::map<const CSCEvent, csc::RouteID, CSCEvent>& mapEvents, 
      const std::set<csc::UINT32>& setEventLines, 
      std::multimap<csc::UINT32, const CSCEvent*>& mapConnections);

   //-------------------------------------------------------------------
   //
   // clearRoutes routes clears all allocated event routing resources on the board.
   //
   // [in]  csc::Slot       slot - Instrument slot
   //
   // return void  
   //-------------------------------------------------------------------
   //
  virtual void clearRoutes(const csc::Slot slot);

  virtual void connectSyncEvent(csc::SignalID sigId, csc::Site site, CSC::DMD::CSCEventType eventType, int syncLine);
  virtual void disconnectSyncEvent(csc::SignalID sigId, csc::Site site, CSC::DMD::CSCEventType eventType, int syncLine);
  virtual void disconnectAllSyncEvents();

//------------------------------------------------------------------------------
// END EVENT FUNCTIONS
//------------------------------------------------------------------------------
  
//------------------------------------------------------------------------------
// START CAL FUNCTIONS
//------------------------------------------------------------------------------
    //##Documentation
    //## Connect calibraion relays
    virtual void connectCal(
            const csc::SignalID sigID,
            const CSCHDVI::calRelayOptions toBeConnected);
    //##Documentation
    //## Disconnect calibraion relays
    virtual void disconnectCal(
            const csc::SignalID sigID,
            const CSCHDVI::calRelayOptions toBeDisconnected);
    //##Documentation
    //## Get the connected status of the calibration ralays
    virtual void getCalConnectedStatus(
            const csc::SignalID sigID,
            CSCHDVI::calRelayOptions& isConnected);
    
    //##Documentation
    //## Connect calibraion load relays
    virtual void connectCalLoad(
            const csc::SignalID sigID,
            const CSCHDVI::calLoadOptions toBeConnected);
    //##Documentation
    //## Disconnect calibraion load relays
    virtual void disconnectCalLoad(
            const csc::SignalID sigID,
            const CSCHDVI::calLoadOptions toBeDisconnected);
    //##Documentation
    //## Get the connected status of the calibration load ralays
    virtual void getCalLoadConnectedStatus(
            const csc::SignalID sigID,
            CSCHDVI::calLoadOptions& isConnected);

    
//------------------------------------------------------------------------------
// END CAL FUNCTIONS
//------------------------------------------------------------------------------
   
    //##Documentation
    //## Resets the instrument settings, connections or both
    virtual void reset(
                const csc::SignalID sigID, 
                CSCHDVI::resetOptions);
    
    //##Documentation
    //## Starts a measurement and returns the voltage result
    virtual void doVM(
                const csc::SignalID sigID, 
                csc::UINT32 avgcnt, 
                double &rvalue);
    
    //##Documentation
    //## Starts a measurement and returns the current result
    virtual void doIM(
                const csc::SignalID sigID, 
                csc::UINT32 avgcnt, 
                double irange, 
                double &rvalue);
    
    //##Documentation
    //## Starts a measurement based on the multiplier and the average count and returns the raw voltage result
    virtual void getRawADC(
                const csc::SignalID sigID, 
                csc::UINT32 multiplier, 
                bool useCalbus, 
                csc::UINT32 avgcnt, 
                double &rvalue);
    
    //##Documentation
    //## Starts a differential measurement based on the multiplier and the average count and returns the raw voltage result
    virtual void getRawADCDiff(
                const csc::SignalID sigID, 
                csc::UINT32 multiplier, 
                csc::UINT32 avgcnt, 
                double &rvalue);
    
    //##Documentation
    //## Dump the Group Selection administration to file
    virtual void DumpGroupSelection(const csc::UINT32 slot);

    virtual csc::UINT32 get_BIRevision(const csc::UINT32 slot);
    virtual csc::UINT32 get_ICRevision(const csc::UINT32 slot);
    virtual csc::UINT32 get_ICBuildDate(const csc::UINT32 slot);

    virtual void disableVISSelectProtection(const csc::SignalID sigID);

    //##Documentation
    //## methods to access the status of the hdvi_reset_at_eot flag
    virtual bool getResetAtEOT();
    virtual bool setResetAtEOT(bool flag);

    // Return the HDVI card instance for the given slot.
    // Warning:  if slot is not valid, the pointer returned will be null!
    CSCHDVICardImpl* getCardImpBySlot(unsigned int slot);
	
    friend class CSCInstrumentManager;

private:
    void init ( );

    CSCMessageDriverInterface *m_MsgDrv;

    std::map<unsigned int, CSCHDVICardImpl*> m_CardImplMap;

    // Signal map section depth. 
    csc::UINT32 m_uiSigMapSectionDepth;
    // Site map section depth. 
    csc::UINT32 m_uiSiteMapSectionDepth;

    // the status of the hdvi_reset_at_eot flag
    static int m_resetAtEotStatus;
    
    void throwHardwareError ( const std::string& funcName )
    {
        std::string msg = "CSCHDVIType::" + funcName + 
            " - Error on writing to hardware.";

        CSCErrorServicesInstrTypeNotSupportAPIException e( msg );

        std::string func = funcName + "()";
        e.setFormattedMessage(e.getFormat(), func.c_str( ) );

        THROW_FORMAT(e);    
    }

};

#define TOALLRESOURCES(funcName, func) \
csc::UINT32 grpID; \
{ \
    csc::ResID  resID = 0; \
    vector<csc::ResID> resIDList; \
    bool status = true; \
    grpID = m_pRsMap->getGroupIDBySignal(sigID); \
    m_pRsMap->getResources(sigID, true, resIDList); \
    for (unsigned int i = 0; i < resIDList.size(); ++i) { \
        resID = resIDList[i]; \
        status = m_CardImplMap[::getSlot(resID)]->func; \
        if(status != true) { \
            throwHardwareError(funcName); \
        } \
    } \
    resIDList.clear(); \
}

#define TOFIRSTRESOURCE(funcName, func) \
{ \
    csc::ResID  resID = 0; \
    vector<csc::ResID> resIDList; \
    bool status = true; \
    csc::UINT32 grpID = m_pRsMap->getGroupIDBySignal(sigID); \
    m_pRsMap->getResources(sigID, true, resIDList); \
    if(resIDList.size() > 0) { \
        resID = resIDList[0]; \
        status = m_CardImplMap[::getSlot(resID)]->func; \
        if(status != true) { \
            throwHardwareError(funcName); \
        } \
    } \
    resIDList.clear(); \
}

#endif // __HDVI_TYPE_H__
