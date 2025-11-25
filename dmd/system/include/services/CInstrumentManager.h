#pragma once
//*******************************************************************
//
// Revision Information:
// $Revision: 1$
// $Date: 2/25/03 4:26p $
// $Author: Cko $
//
//*******************************************************************
//
//	$Workfile: CInstrumentManager.h $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2003 Credence Systems Corporation
//
// Version: 1.0
//
// Date:	July, 15th, 2003
//
// Author: Charles Ko
//
// Description: Instrument Manager class is a singleton class which controls the life cycle
//              of each instrument type objects. Instrument Manager creates Instrument Type object
//              according the information given by Resource Map.
//
//
// Revisions:
// 07/15/03 cko  Created.
// 08/22/03 hcai Added setPeriod function
// 02/26/04 KS  Added startADCConversion() and getADCMeasResult() function.
// 03/4/04 gschaps added setTriggerCondition() & setCaptureCycles()
//
//------------------------------------------------------------------------

#ifndef INCLUDE_SERVICES_CINSTRUMENTMANAGER_H_HEADER_INCLUDED_C0C548EA
#define INCLUDE_SERVICES_CINSTRUMENTMANAGER_H_HEADER_INCLUDED_C0C548EA

#include<vector>
#include <memory>
#include <map>
#include <set>
#include <iostream>

#include "CSCBasicTypes.h"
#include "CSCInstrumentTypes.h"
#include "CInstrumentException.h"
#include "CSCCalException.h"
#include "CInstrumentType.h"
#include "CardImpBase.h"
#include "DPS16Type.h"
#include "CSCRM_ServicesResMapInterface.h"
#include "CSCTHConfigMap.h"
#include "CscDmdApi.h"
#include "CSCAddrCycleConv.h"
#include "CSCAPGCounterGroupBase.h"
#include "CSCAPGDataGenInMuxBase.h"
#include "system/include/common/CSCAPGCmnConstants.h"
#include "CSCAPGDataGenRamBase.h"
#include "CSCDPIN96VMCOpCode.h"
#include "CSCPT_SeqBuf.h"
#include "BPMSpiInterfaceImp.h"
#include "core/testerbus/instrument/InstrumentInfo.h"
#include <cosmlib/bitmask/BitMask.h>
#include "CSCInstrumentPlugin.h"


// CLASS 
// 
//     CSCInstrumentManger
// 
// DESCRIPTIONS
// 
//     Instrument Manager class is a singleton class which controls the life
// cycle of each instrument type objects. Instrument Manager creates Instrument
// Type object according to the information given by Resource Map object.
//     
class CSCInstrumentManager
{
 private:
    

 public:
   // destructor
   ~CSCInstrumentManager();

   // -------------------------------------------------------------------
   // NAME
   // 
   //      getIMInstance
   // 
   // SYNOPSIS
   //       static InstrumentManager *getIMInstance( )    
   // 
   // 
   // RETURN VALUE
   // 
   //     InstrumentManager *       
   // 
   // ARGUMENTS
   // 
   //     N/A
   // 
   // 
   // DESCRIPTIONS:
   //  
   //       This method gets the InstrumentManager class pointer.
   // 
   // -------------------------------------------------------------------
   static CSCInstrumentManager* getIMInstance();

   // -------------------------------------------------------------------
   // NAME
   // 
   //     initResourceMap
   // 
   // SYNOPSIS
   //       void        initResourceMap(   CSCRM_ServicesResMapInterface*
   //                                      pSrvRsMapInterface,          
   //                                      std::vector<csc::UINT32  &failSlotVec,
   //                                      std::vector<csc::UINT32> &failInstVec  );
   // 
   //       Note: 3 vectors rather than 1 signle ResID vector was agree with
   //             Suren, because Services doens't have access to create
   //             resource ID.
   // 
   // RETURN VALUE
   // 
   //     void
   // 
   // ARGUMENTS
   // 
   //     IN:         CSCRM_ServicesResMapInterface*  pSrvRsMapInterface
   //                  object pass by caller 
   //
   //     
   //     OUT:     std::vector<csc::UINT32> &failSlotVec
   //                  This is a vector of FailResource
   //                  If the return value is true, the vector will be empty.
   //                  If the return value is false, IM records those
   //                  unequality Resource 
   //                  between Resource Map and Test head configuration
   // 
   //     OUT:     std::vector<csc::UINT32> &failInstVec
   //                  This is a vector of Fail Instrument
   //                  If the return value is true, the vector will be empty.
   //                  If the return value is false, IM records those
   //                  unequality Resource 
   //                  between Resource Map and Test head configuration
   // 
   // DESCRIPTIONS
   // 
   //     This method  has two  tasks
   //     1) Validates the resource map's resouces with the actual test head
   // configurtion  
   //     2) Instantiates each instrument type object by Resource Map
   // specification.  
   //     If the result of task 1 is fail, it will return failRsVec and skip
   // the task 2.
   // 
   // 
   // -------------------------------------------------------------------
   void initResourceMap(CSCRM_ServicesResMapInterface* pSrvRsMapInterface, 
                                std::vector<csc::UINT32>  &failSlotVec,
                                std::vector<csc::UINT32> &failInstVec)
    ;

   // -------------------------------------------------------------------
   // NAME
   //
   //    initIM 
   //
   //
   // SYNOPSIS
   //
   //     void initIM(void)
   //
   // RETURN VALUE
   //
   //     void
   //
   // ARGUMENTS
   //
   //     None
   //
   // DESCRIPTIONS: initialize the IM members for initializing the instruments.
   // -------------------------------------------------------------------
   void initIM();

   void setUpBackPlaneType ( );

   // -------------------------------------------------------------------
   // NAME
   // 
   //     getArrayOfInstTypePtr
   // 
   // 
   // SYNOPSIS
   //       
   //     void getArrayOfInstTypePtr(CSCInstrumentType **&ppInstType,  int
   // &size );
   // 
   // 
   // RETURN VALUE
   // 
   //     void
   // 
   // ARGUMENTS
   // 
   //     IN   CSCInstrumentType **& ppInstType  Array pointer to
   // CSCInstrumentType
   // 
   //     IN   int        &size
   // size of array pointer
   // 
   // 
   // 
   // DESCRIPTIONS:
   //  
   //    VFM ( virtaul fail memory )  will call this method to get the array
   // pointer to CSCInstrumentType. The method returns the array pointer and
   // the size of array.
   //  
   // 
   // Note:
   //    
   //     Do NOT delete this array pointer
   // 
   // -------------------------------------------------------------------
   void getArrayOfInstTypePtr(CSCInstrumentType**& ppInstType, int &size) ;

   // -------------------------------------------------------------------
   // NAME
   // 
   //     getInstrumentTypePtr
   // 
   // 
   // SYNOPSIS
   //    CSCInstrumentType * getInstrumentTypePtr(csc::teInstrumentType instType );
   //     
   // 
   // RETURN VALUE
   //     the pointer to the CSCInstrumentType of the instrumet requested 
   //     indecated by the argument instType
   // 
   // ARGUMENTS
   //    csc::teInstrumentType instType 
   //     
   // 
   // DESCRIPTIONS:
   //     This function returns the CSCInstrumentType of the instrument 
   //     indecated by the argument instType
   //
   // Note:
   //    
   //     Do NOT delete the returned pointer
   // 
   // -------------------------------------------------------------------
   CSCInstrumentType * getInstrumentTypePtr(csc::teInstrumentType instType );


   // -------------------------------------------------------------------
   // NAME
   // 
   //      detachedInstrumentManager
   // 
   // SYNOPSIS
   //
   //       
   //    void detachedInstrumentManager()
   // 
   // RETURN VALUE
   // 
   //     void
   // 
   // ARGUMENTS
   // 
   //   N/A
   // 
   // 
   // DESCRIPTIONS:
   // 
   // This method will be called at end of using InstrumentManager instance.
   // The method will reset all the necessary InstrumentType pointer and
   // Device Pointer inside the Resource Map.
   // 
   //  
   // 
   // -------------------------------------------------------------------
   void  detachedInstrumentManager()     
        ;


   // -------------------------------------------------------------------
   // NAME
   // 
   //      setQualifySite
   // 
   // SYNOPSIS
   //       
   //       void setQualifySite( int &siteCount, csc::UINT32
   // *qualifiedSiteBits);
   // 
   // 
   // RETURN VALUE
   // 
   //    void 
   // 
   // ARGUMENTS
   // 
   //     int &siteCount                           number of site
   // are going to set
   //     csc::UINT32 *qualifiedSiteBits            qualified site bits
   // 
   // 
   // DESCRIPTIONS:
   //  
   //       This method talks to hardware to set the qualify site for each 
   // board in ResMap 
   // 
   // -------------------------------------------------------------------  
   void  setQualifySite(int siteCount, csc::UINT32 *qualifiedSiteBits)
            ;
   void  updateQualifySite(CSCInstrumentType *instr, int siteCount, int wordOffset, int wordCount, csc::UINT32 *qualifiedSiteBits)
            ;

   // -------------------------------------------------------------------
   // NAME
   // 
   //      startSequencer
   // 
   // SYNOPSIS
   //       
   //       void startSequencer()
   // 
   // 
   // RETURN VALUE
   // 
   //    void 
   // 
   // ARGUMENTS
   // 
   //   N/A
   //   
   // DESCRIPTIONS:
   //  
   //       This method is NOT finalized. It is short term solution. The method
   // will be 
   //       modified when we get THMB board.
   //       This method starts sequencer for the first card of DPIN128.
   // -------------------------------------------------------------------
   void startSequencer() ;

   // -------------------------------------------------------------------
   // NAME
   // 
   //      stopSequencer
   // 
   // SYNOPSIS
   //       
   //       void stopSequencer()
   // 
   // 
   // RETURN VALUE
   // 
   //    void 
   // 
   // ARGUMENTS
   // 
   //   N/A
   //   
   // DESCRIPTIONS:
   //  
   //       This method forces sequencer to stop.
   // -------------------------------------------------------------------
   void stopSequencer() ;

   // -------------------------------------------------------------------
   // NAME
   // 
   //      getSeqRunSeqStatus
   // 
   // SYNOPSIS
   //       
   //       void getSeqRunSeqStatus()
   // 
   // RETURN VALUE
   // 
   //    void
   // 
   // ARGUMENTS
   // 
   //   bool &status   : status of sequencer 's run
   //   
   // DESCRIPTIONS:
   //  
   //   This method will traverse all the functional boards which 
   // specified by RsMap. Take the Sequencer Run bit  result and report in a
   // single status.
   // -------------------------------------------------------------------
   void  getSeqRunStatus(bool &runStatus)
       ;


   // -------------------------------------------------------------------
   // NAME
   // 
   //      resume
   // 
   // SYNOPSIS
   //       
   //       void resume()
   // 
   // RETURN VALUE
   // 
   //    void
   // 
   // ARGUMENTS
   // 
   //   void   : N/A
   //   
   // DESCRIPTIONS:
   //  
   //  this method resumes the pattern from pause state and lets the pattern generator proceed to next instruction.
   //  This function only takes effect when sequencer is in 'PAUSED' state.
   // -------------------------------------------------------------------
   void resume()
	   ;


   void setSeqStartAddress( csc::VecMemAddr startAddr, 
			    CSCPT_SeqBuf* pBuf, 
			    csc::VecMemAddr uiScanPtr, 
			    csc::UINT32 uiScanOffs, 
			    bool bChangeStartAddr,
			    std::vector<csc::UINT32>& vecJTC, 
			    std::vector<csc::VecMemAddr> &vecAddr,
			    csc::VecMemAddr uiCapStorePtr );
   void flush_now_capture_store_cache();


   // -------------------------------------------------------------------
   // NAME
   //
   //      initInstruments
   //
   // SYNOPSIS 
   //        
   //      void initInstruments(void)
   //
   // RETURN VALUE
   //
   //    void
   //
   // ARGUMENTS
   //
   //     N/A 
   //
   // DESCRIPTIONS: 
   //   
   //       It calls each instrument type to initialize the board.
   //
   // -------------------------------------------------------------------
   void initInstruments();

   // -------------------------------------------------------------------
   // NAME
   //
   //     sot
   //
   // SYNOPSIS
   //
   //      void sot(void)
   //
   // RETURN VALUE
   //
   //    void
   //
   // ARGUMENTS
   //
   //     N/A
   //
   // DESCRIPTIONS:
   //
   //       It calls each instrument type sot for each board.
   //
   // -------------------------------------------------------------------
   void sot();


   // -------------------------------------------------------------------
   // NAME
   //
   //     eot 
   //
   // SYNOPSIS
   //
   //      void eot(void)
   //
   // RETURN VALUE
   //
   //    void
   //
   // ARGUMENTS
   //
   //     N/A
   //
   // DESCRIPTIONS:
   //
   //       It calls each instrument type to shutdown each board.
   //
   // -------------------------------------------------------------------
   void eot();



    // Routines are used to manipulate the cal bus of DMD system be tri-state or not. 
    void disableTrigTriState();
    void enableTrigTriState();


   // -------------------------------------------------------------------
   // NAME
   //
   //     loadInit 
   //
   // SYNOPSIS
   //
   //      void loadInit(void)
   //
   // RETURN VALUE
   //
   //    void
   //
   // ARGUMENTS
   //
   //     N/A
   //
   // DESCRIPTIONS:
   //
   //       It calls each instrument type to do load time init.
   //
   // -------------------------------------------------------------------
   void loadInit();
   
   // -------------------------------------------------------------------
   // NAME
   //
   //    unload 
   //
   // SYNOPSIS
   //
   //      void unload(void)
   //
   // RETURN VALUE
   //
   //    void
   //
   // ARGUMENTS
   //
   //     N/A
   //
   // DESCRIPTIONS:
   //
   //       It calls each instrument type to unload or shut down the instrument
   //       to a safe state.
   //
   // -------------------------------------------------------------------
   void unload();


   // -------------------------------------------------------------------
   // NAME
   //
   //    initCleanup 
   //
   // SYNOPSIS
   //
   //      void initCleanup(void)
   //
   // RETURN VALUE
   //
   //    void
   //
   // ARGUMENTS
   //
   //     N/A
   // 
   // DESCRIPTIONS:
   //
   //       It calls each instrument type to shutdown each board.
   //
   // -------------------------------------------------------------------
   void initCleanup();

   // -------------------------------------------------------------------
   // NAME
   // 
   //    isTesterAvailable
   //    
   // SYNOPSIS
   // 
   //      bool isTesterAvailable(void)
   //      
   // RETURN VALUE
   //
   //    true - on the tester.
   //    false - offline
   //
   // ARGUMENTS
   //
   //     N/A
   //
   // DESCRIPTIONS:
   //
   //       It calls CSCTesterMode->getTesterMode(). If on tester, return true, 
   // otherwise return false.
   //
   // -------------------------------------------------------------------
   bool isTesterAvailable();



   // -------------------------------------------------------------------
   // NAME
   //
   //      chooseMaster    
   //
   // SYNOPSIS
   //
   //      void chooseMaster()
   //
   // RETURN VALUE
   //
   //    void
   //
   // ARGUMENTS
   //
   //     N/A
   //
   //
   // DESCRIPTIONS: This method checks collection of board. Assign the
   //               master board in the configuration
   //
   // -------------------------------------------------------------------
   void choosePGMaster();

 public:
   // -------------------------------------------------------------------
   // NAME
   //
   //      loadResource
   //
   // SYNOPSIS
   //       
   //      void loadResource()
   // 
   // RETURN VALUE
   //
   //    void
   //
   // ARGUMENTS
   //
   //     N/A
   //
   // 
   // DESCRIPTIONS:
   //    
   //       This method loads the resource from the data member (m_pRsMap) pass
   // at getIMInstance time( job load ).
   //
   // -------------------------------------------------------------------
   void loadResource( int lastLoaded = -1 );

   void updateResource( const std::map<csc::ResID, std::set<csc::SignalID> > & mapResSigID );


   // -------------------------------------------------------------------
   // NAME
   //
   //      setCaptureMode
   //
   // SYNOPSIS
   //       
   //      void setCaptureMode(const CSCCaptureMode)
   // 
   // RETURN VALUE
   //
   //    void
   //
   // ARGUMENTS
   //
   //    an enumerated capture mode 
   // 
   // DESCRIPTIONS:
   //    
   //    This method loads the capture mode 
   //
   // -------------------------------------------------------------------
   void setCaptureMode(const CSC::DMD::CSCCaptureMode mode) ;

   // -------------------------------------------------------------------
   // NAME
   //
   //      getCaptureMode
   //
   // SYNOPSIS
   //       
   //      void getCaptureMode(CSCCaptureMode &mode)
   // 
   // RETURN VALUE
   //
   //    void
   //
   // ARGUMENTS
   //
   //    a capture mode reference
   // 
   // DESCRIPTIONS:
   //    
   //    This method gets the capture mode 
   //
   // -------------------------------------------------------------------
   void getCaptureMode(CSC::DMD::CSCCaptureMode& mode) ;

   //   temporary function to pass sequencer instruction buffer
   //   into services and then each instrument will deal with these 
   //   instructions with its specific methods
   //void addSeqBuffer(const csc::teInstrumentType type, const csc::ResID resID, const csc::VecMemAddr startAddr, char* pBuffer, csc::UINT32 uiBufSize) ;

   //   temporary function to modify sequencer instruction buffer
   //void modifySeqBuffer(const csc::ResID resID, const csc::VecMemAddr startAddr, char* pBuffer, csc::UINT32 uiBufSize) ;

   //   temporary function to remove all sequencer instruction buffers
   //void clearSeqBuffer();


   // -------------------------------------------------------------------
   // NAME
   //
   //      getPGMasterSlot
   //
   // SYNOPSIS
   //       
   //     UINT32 getPGMasterSlot()
   // 
   // RETURN VALUE
   //
   //    UINT32
   //
   // ARGUMENTS
   //
   //    N/A
   // 
   // DESCRIPTIONS:
   //    
   //    This function returns PG Master Slot number
   //
   // -------------------------------------------------------------------
   csc::UINT32 getPGMasterSlot();


   // Modifies loop count field value at the given VMem address
   void writeLoopCount(const csc::VecMemAddr addr, csc::UINT32 uiLoopCount);


   void writeDSMVectorData(const csc::ResID resID, const csc::Channel channel, const csc::VecMemAddr addr, 
       const csc::UINT32 scanBus, const csc::UINT32 offset, const csc::UINT32 scanMode, 
       const std::vector<csc::UINT32>& bits, bool writeScanID = false);

   void initScanBusID(csc::SignalID sigID, const csc::VecMemAddr startAddr, csc::UINT32 numAddr, csc::UINT32 scanBusID);

   void getDPIN96VMCInstruction(const csc::VecMemAddr addr,
     enum CSC::DMD::DPIN96VMCOpCode& opCode, csc::UINT32& operand);
   void setDPIN96VMCInstruction(const csc::VecMemAddr addr,
				enum CSC::DMD::DPIN96VMCOpCode opCode, csc::UINT32 operand, 
				enum CSC::DMD::DPIN96VMCCond cond = CSC::DMD::UnCond);


   // set Firmware revision information to Test Head Config
   void setBoardInfoToTHConfig();

   
   csc::UINT32 getCaptureCycleCount();

   // APG APIs

   // APIs for APG
   

   csc::UINT32 getTotalCycleCount();
   csc::UINT32 getOmniCycleCount();
   csc::UINT32 getInhibitCycleCount();


    // Set smallest version of the loaded pattern files.
   void setPatFileMinVer(csc::UINT32 uiVersion)
        { m_uiPatFileMinVer = uiVersion; }

    // Return smallest version of the loaded pattern files.
   csc::UINT32 getPatFileMinVer()
        { return m_uiPatFileMinVer; }

   // Returns BPM interface class for given module.
   // May return NULL if DIBU is not present or BPM version does not support event routing.
   CSC::Services::BPMSpiInterfaceImp* getBPMInterface(csc::UINT32 module);


   // Returns hardware backplane configuration.
   // Note that moduleCount returns number of modules in the system, not how many of them are used.
   void getConfig(CSC::Services::eBpmType& bpmType, csc::UINT32& moduleCount, bool& bTHMBPresent);


    void setDCMCaptureStartAddress(unsigned long long address);

    void unsetDCMCaptureStartAddress();

    csc::VecMemSize getVMemDepth(csc::teInstrumentType instType, csc::UINT32 slot);


    void setStopCounter(const csc::UINT32 stopCounter);

    csc::UINT32 getStopCounter();

    void enableStopCounter();

    void disableStopCounter();

    CSC::DMD::CSCEnableStatus getStopCounterStatus();

    void selectCaptureAttribute(const CSC::DMD::CSCDCMAttr attribute, int mc_num = 3);

    CSC::DMD::CSCDCMAttr getCaptureAttribute();

    void setArmControl(const CSC::DMD::CSCDCMArm armCtrl);

    CSC::DMD::CSCDCMArm getArmControl();

    void setArmAddr(const unsigned long long vMemAddr);

    void getArmAddr(unsigned long long &vMemAddr);

    void setTrigCycle(const csc::UINT32 cycle);  

    csc::UINT32 getTrigCycle();

    void setTrigControl(const CSC::DMD::CSCDCMTrig trig);

    CSC::DMD::CSCDCMTrig getTrigControl();

    void resetArmTrig();

    void setDCMQualifyMode(const csc::UINT32 mode);

    void saveMatchLoops(std::map<csc::VecMemAddr, csc::UINT32> &matchLoops);


    // get relative address.
    void getMatchLoops(std::map<csc::VecMemAddr, csc::UINT32> &matchLoops);
    // get vmem address.
    void getMatchLoopsVmem(std::map<csc::VecMemAddr, csc::UINT32> &matchLoops);

    void setMatchCaptureMode(CSC::DMD::CSCMatchCaptureMode value);

    CSC::DMD::CSCMatchCaptureMode getMatchCaptureMode();


   // -------------------------------------------------------------------
   // NAME
   //
   //      setupBPM
   //
   // SYNOPSIS
   //       
   //     void setupBPM()
   // 
   // RETURN VALUE
   //
   //    void
   //
   // ARGUMENTS
   //
   //    N/A
   // 
   // DESCRIPTIONS:
   //    
   //    This function is to setup appropiate BPM (back plan mezzane)
   // fail group, and global fail mask.
   // BPM communication is through DIBU board with I2C protocode.
   // This function can only be called after loadResource 
   // -------------------------------------------------------------------
   void setupBPM( );

    // -------------------------------------------------------------------
    // NAME
    // 
    //      loadScanConfigMap
    // 
    // SYNOPSIS
    // 
    // 
    //      loadScanConfigMap()
    // 
    //           
    // 
    // 
    // RETURN VALUE
    // 
    //    bool 
    // 
    // ARGUMENTS
    // 
    //    IN  bool scanConfigMap  flag indicating whether we are loading scan or DSM configuration
    //    IN  CSCRM_ScanChainMap * pScanChainMap  pointer which hold ScanChainMap
    //    IN  csc::UINT32 uiScanMode    scan mode
    // 
    // DESCRIPTIONS:
    //  
    //       This method loads the Scan Map registers with either scan or DSM configuration.
    // -------------------------------------------------------------------
   bool loadScanConfigMap(bool scanConfigMap, const csc::ResID resID, CSCRM_ScanChainMap *pScanChainMap, csc::UINT32 uiScanMode, bool unload = false);


    // -------------------------------------------------------------------
    // NAME
    // 
    //      reloadScanConfigMap
    // 
    // SYNOPSIS
    // 
    // 
    //      reloadScanConfigMap()
    // 
    //           
    // 
    // 
    // RETURN VALUE
    // 
    //    void 
    // 
    // ARGUMENTS
    // 
    //    IN  bool unload  unload this scan config map, instead of reload
    //
    // DESCRIPTIONS:
    //  
    //       This method reloads(unloads) the Scan Map registers with Scan configuration.
    // -------------------------------------------------------------------
    void reloadScanConfigMap(bool unload = false);

    bool hasScanOnThisSegmentChanged( const int scanSetup, std::set<int> & lastLoaded );

    void setLastLoadedScanSetup( int lastLoaded );

    void clearScanConfig( void );


   bool isDcmDefaultCaptureRangeSet() { return m_dcmCaptureSet; }


    void setMasterBoardTriggerLinesDriven(csc::UINT32 trigMask, bool state);

    // DPIN96 additions for Unison on Diamond
    void setIgnoreFailCount(csc::UINT32 ignoreCount);


    void setIgnoreFailCountEnable(bool flag);


    void setTriggerOnCountEnable(bool flag);
    
    void setMaxFailModeEnable(bool flag);
    bool getMaxFailModeEnable();
    bool isFirmwareValidForMaxFailModeEnable();
    
    void connectPatternTrigger(csc::UINT32 brdIndex, csc::UINT32 vmcNum, csc::UINT32 eventLine, bool isPGMaster);
    void disconnectPatternTrigger(csc::UINT32 brdIndex, csc::UINT32 vmcNum, csc::UINT32 eventLine);
    void setStopOnFailEnable(bool flag);


    void setFccRegisterEnable(bool flag);


    csc::UINT32 getSeqCurrIptr();
    csc::UINT32 getPinFailCounter(csc::Site site, csc::SignalID sigID);


    void setTimingStoredStateTsetBitmap(const std::vector<csc::UINT32> & timesets);
    bool getTimingStoredStateTsetBitmap(std::vector<csc::UINT32> & timesets);
    void setTimingStoredStateFsetBitmap(const std::vector<csc::UINT32> & formatSets);
    bool getTimingStoredStateFsetBitmap(std::vector<csc::UINT32> & formatSets);

    void saveTimingStoredState(csc::VecMemAddr captStartAddr, csc::UINT32 vmcNum);
    void restoreTimingStoredState(csc::VecMemAddr captStartAddr, csc::UINT32 vmcNum);
    bool getNumTimingStoredStateRecordsTransferred(int & records, int & headers);

    bool getSequencerFlagBySite(csc::Site site, unsigned int flagNum);
    void setSequencerFlag(unsigned int flagNum, bool value);


    bool getFailStatusBySite(csc::SignalID sigId, csc::Site site);
    bool getMatchTimeOutStatusBySite(csc::Site site);
    void getPinFailCntBySite(csc::SignalID sigID, csc::Site site, std::vector<csc::UINT32> & failCounts);


    void clearPinFailCountFilter();
    void addToPinFailCountFilter(csc::SignalID sigID);

    void validateDPIN96FPGAVersions();


    void configDigitalSetup(int digiSetupId, csc::UINT32 vSegId, csc::UINT32 siteNum, csc::SignalID sigID);
    void setDigitalSetup(int section, int digiSetupId, csc::UINT32 vSegId, csc::UINT32 siteNum);
    void enableDigitalSetup(int section, int digiSetupId, csc::UINT32 vSegId, csc::UINT32 siteNum);
    void releaseDigitalSetup(int section, int digiSetupId, csc::UINT32 vSegId, csc::UINT32 siteNum);
    bool isThereResourceConflictInDigitalSetup(int digiSetupId, 
					       csc::UINT32 vSegId_1, 
					       csc::UINT32 siteNum_1,
					       csc::SignalID sigID_1,
					       csc::UINT32 vSegId_2, 
					       csc::UINT32 siteNum_2,
					       csc::SignalID sigID_2,
					       std::vector<int> & vec_intersect);
    bool isThereResourceConflictBetweenDigitalSetups(int digiSetupId_1, 
						     csc::SignalID sigID_1,
						     csc::UINT32 digiSetupId_2, 
						     csc::SignalID sigID_2,
						     std::vector<int> & vec_intersect);
    bool getDPIN96ExtendedDSPStatus();


    void setUseLegacyScanDspBits(bool flag);

    // for debug print of VMC CGEN register contents
    virtual void dumpVMC_CGEN();

    void registerPlugin(CSCInstrumentPlugin *plugin);

    // HDVI function to select the VIS memory mode
    void selectVISMemoryMode(const csc::SignalID sigID, bool isForceCurrent, bool isGang);

    // HDVI function to close or open the DUT-GND.
    // This function should only be used for the VI.Connect and VI.Disconnect DIAG APIs.
    void connectDutGnd(const csc::SignalID sigID, bool isConnect);

 private:

   // private constructor for singleton inplementation
   CSCInstrumentManager();

   // -------------------------------------------------------------------
   // NAME
   //
   //      testHeadConfigValidation
   //
   // SYNOPSIS
   //       
   //     void testHeadConfigValidation()
   // 
   // RETURN VALUE
   //
   //    void
   //
   // ARGUMENTS
   //
   //   std::vector<csc::UINT32> &failSlotVec,
   //   std::vector<csc::UINT32> &failInstVec
   // 
   // DESCRIPTIONS:
   //    
   //    This function test the current Test Head Configuration.
   // The function will be called during initResource.
   //
   // Exception will be thrown when not matching(super set) between 
   // Test Head config and resource job file occurs
   //
   // Warning message will be displayed when No DIBU board found and
   // DPIN96 board is other than slot 0,1 2
   //
   // -------------------------------------------------------------------
   void testHeadConfigValidation(
				  std::vector<csc::UINT32> &failSlotVec,
				  std::vector<csc::UINT32> &failInstVec );

   // -------------------------------------------------------------------
   // NAME
   //
   //      unsetBPM
   //
   // SYNOPSIS
   //       
   //     void unsetBPM()
   // 
   // RETURN VALUE
   //
   //    void
   //
   // ARGUMENTS
   //
   //    N/A
   // 
   // DESCRIPTIONS:
   //    
   //    This function is to unset BPM to init default state
   // -------------------------------------------------------------------
   void unsetBPM();

   bool checkAndCreateMasterDibuInstrument( );

   void clearInstrumentTypeArr();

   void setDPIN96ExtendedDSPStatus(bool status);

   CSCRM_ServicesResMapInterface *m_pSrvRsMapInterface;

   CSCRM_ResMapInterface *m_pRsMap;

   CSCInstrumentType * m_arrInstType[csc::keInstrumentType_NumberOfInstruments];

   CSCInstrumentPlugin *m_pluginMap[csc::keInstrumentType_NumberOfInstruments];

   //master type board of the system
   csc::UINT32 m_uiPGMasterType;

   // pointer to PG Master
   CSCCardImpBase *m_pPGMasterCardImp;

   // Smallest version of the loaded pattern files.
   csc::UINT32 m_uiPatFileMinVer;

   std::map<csc::VecMemAddr, csc::UINT32> m_matchLoops;

   std::map<csc::VecMemAddr, csc::UINT32> m_matchLoopsVmem;

   CSC::DMD::CSCMatchCaptureMode m_matchCaptureMode;

   std::map<int, CSC::DMD::CSCCmpStatus> m_savedComparatorStatusMap;
   bool m_scanConfigMapLoaded;

   // we cache BPM interfaces for all modules (0-3) and for THMB (chassis 4)
   CSC::Services::BPMSpiInterfaceImp* m_arrBpmIfs[csc::KMAX_CHASSIS];

   bool m_dcmCaptureSet;

   bool m_DPIN96ExtendedDSP;
};



#endif /* INCLUDE_SERVICES_CINSTRUMENTMANAGER_H_HEADER_INCLUDED_C0C548EA */
