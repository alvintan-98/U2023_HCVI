#pragma once
//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: DPIN96Type.h $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2003 Credence Systems Corporation
//
// Version: 1.0
// 
// Date:	
// Author: 
//
// Description: This is the DPIN96 Digital Test Card Interface class. 
// Middleware and diag component will call this class to access DPIN96
// hardware.
//             
//
// 05/08/03 KS: Created.
// 07/08/03 KS: Fixed build errors. No new code added on.
// 12/03/03 CK: Remove old the obsolete code
// 3/04/04  gls add setTriggerCondition()
// 03/24/04 RT: Added DPIN96 fail read back fucntions
// 3/29/04  gls add setCaptureMode()
//

#if defined (_MSC_VER) && (_MSC_VER >= 1000)
#pragma once
#endif
#ifndef __DPIN96TYPE_H__
#define __DPIN96TYPE_H__

#include <stack>

#include "DPIN96CardImp.h"

// for scanIn signals only bit 0 is used
const csc::UINT32 SCANIN_MASK = 0x1;
// for scanOut signals only bits 1 & 2 are used
const csc::UINT32 SCANOUT_MASK = 0x6;

class CSCDPIN96Type : public CSCInstrumentType
  
{
private:
    
    // private constructor to prevent caller to use it	
	CSCDPIN96Type();

    int getSlotIndex(CSCRM_ResChannelPair* pRsChannelPair);
    
    void getSlotIndexList ( const std::string&     funcName,
			    const csc::SignalID    sigID,
			    std::vector<int>&      brdIndexList );

    void sortElementalSigIDByResource(  std::vector<csc::SignalID>& vecElementalSigID,
					csc::UINT32 siteNum,
					std::vector<csc::ResID>& vecResID,
					std::multimap<csc::ResID, csc::SignalID> &mapSigID,
					std::multimap<csc::ResID, csc::Channel> &mapChannel );
public:

 
    CSCDPIN96Type(CSCRM_ResMapInterface* pRsMap);

	~CSCDPIN96Type();

	// Operator overloading
	CSCDPIN96Type& operator=(CSCDPIN96Type& rhs);
  // -------------------------------------------------------------------
    // NAME
    // 
    //     getMaxScanBusCount
    // 
    // SYNOPSIS
    // 
    //      getMaxScanBusCount( )
    // 
    // RETURN VALUE
    // 
    //    int 
    // 
    // ARGUMENTS
    // 
    //
    // DESCRIPTIONS:
    //  
    //       This method returns the maximum  scan bus number per board accross all used boards.
    //       Example: If one board has 8 and another  has 16, this function will return 8 
    // -------------------------------------------------------------------
    virtual int getMaxScanBusCount();

  // -------------------------------------------------------------------
    // NAME
    // 
    //     getMaxScanChains
    // 
    // SYNOPSIS
    // 
    //      getMaxScanChains( )
    // 
    // RETURN VALUE
    // 
    //    int 
    // 
    // ARGUMENTS
    // 
    //
    // DESCRIPTIONS:
    //  
    //       This method returns the maximum  scan chain number per board accross all used boards.
    //       Example: If one board has 256 and another  has 1024, this function will return 256 
    // -------------------------------------------------------------------
    virtual int getMaxScanChains();


    // -------------------------------------------------------------------
    // NAME
    // 
    //     getVMemDepth
    // 
    // SYNOPSIS
    // 
    //      getVMemDepth(UINT32 slotNum)
    // 
    // RETURN VALUE
    // 
    //    VecMemAddr 
    // 
    // ARGUMENTS
    // 
    //     IN  UINT32 slot                slot number
    //
    // DESCRIPTIONS:
    //  
    //       This method get the VM size of current version 
    // -------------------------------------------------------------------
    virtual csc::VecMemAddr getVMemDepth(csc::UINT32 slotNum);

    // -------------------------------------------------------------------
    // NAME
    // 
    //     enrollDriver
    // 
    // SYNOPSIS
    // 
    //      enrollDriver(UINT32 slotNum, Core::InstrumentInfo *)
    // 
    // RETURN VALUE
    // 
    //    bool 
    // 
    // ARGUMENTS
    // 
    //     IN  UINT32 slot                slot number
    //     IN  Core::InstrumentInfo      pointer to the TesterBus instrument info.
    // 
    // DESCRIPTIONS:
    //  
    //       This method do the enrolment of device driver with CSCDPIN96
    // CardImp class
    // -------------------------------------------------------------------
    bool enrollDriver(csc::UINT32 slotNum, LTXC::Core::InstrumentInfo const * instInfo);

    bool checkFPGAVersionForExtendedDSP(csc::UINT32 slotNum);

    // -------------------------------------------------------------------
    // NAME
    // 
    //      loadScanMode
    // 
    // SYNOPSIS
    // 
    // 
    //      loadScanMode(csc::UINT32 uiScanMode)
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
    //    IN  csc::UINT32 uiScanMode    scan mode
    // 
    // DESCRIPTIONS:
    //  
    //       This method loads the Scan Mode register.
    // -------------------------------------------------------------------
    //virtual bool loadScanMode(csc::UINT32 uiScanMode);

    // -------------------------------------------------------------------
    // NAME
    // 
    //      loadScanConfigMap
    // 
    // SYNOPSIS
    // 
    // 
    //      loadScanConfigMap(csc::UINT32 slot, CSCRM_ScanChainMap *pScanChainMap, csc::UINT32 uiScanMode)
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
    //    IN  csc::UINT32 slot      slot
    //    IN  CSCRM_ScanChainMap * pScanChainMap  pointer which hold ScanChainMap
    //    IN  csc::UINT32 uiScanMode    scan mode
    // 
    // DESCRIPTIONS:
    //  
    //       This method loads the Scan Mode register.
    // -------------------------------------------------------------------
    virtual bool loadScanConfigMap(csc::UINT32 slot, CSCRM_ScanChainMap *pScanChainMap, 
       csc::UINT32 uiScanMode, bool unload);

    // -------------------------------------------------------------------
    // NAME
    // 
    //      loadResource
    // 
    // SYNOPSIS
    // 
    // 
    //      loadResource(csc::UINT32 slot, CSCRM_SigSiteMap *
    // pSigSiteMap)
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
    //    IN  csc::UINT32 slot      slot
    //    IN  CSCRM_SigSiteMap * pSigSiteMap  pointer which hold SigMap and SiteMap
    // 
    // DESCRIPTIONS:
    //  
    //       This method loads the Signal Map and Site Map information from
    // RsMap down to hardware through the CSCDPIN96CardImp class.
    // -------------------------------------------------------------------
    virtual bool loadResource(csc::UINT32 slot, CSCRM_SigSiteMap* pSigSiteMap);

    virtual bool updateHWPinGrp(csc::UINT32 slot, 
				csc::UINT32 groupID, CSCRM_SigSiteMap* pSigSiteMap);

    virtual bool getInstantiatedBrdList( std::vector<csc::UINT32> &brdLst );


    virtual bool generateTables(csc::UINT32 sigGroupCount, csc::UINT32 siteCount, csc::UINT32 channelCount,
                   CSCRM_SigSiteMap* pSigSiteMap);
     
    virtual bool setTableInfo( csc::SignalID sigGroupID, csc::Site site, csc::Channel channel,
                               CSCRM_SigSiteMap* pSigSiteMap, bool bGroup, CSC::DMD::CSCSignalType sigType);

    virtual bool chooseMaster() ;

   // -------------------------------------------------------------------
   // NAME
   // 
   //      getFuncFailBrdList
   // 
   // SYNOPSIS
   // 
   // 
   //      void getFuncFailBrdList(std::vector<csc::UINT32> &param_in);
   //           
   // 
   // 
   // RETURN VALUE
   // 
   //    void
   // 
   // ARGUMENTS
   // 
   //     OUT vector<csc::UINT32> &param_in   vector of FailBrdList.
   //                                         slot are 
   //                                         encoded inside UINT32
   //                                         Please use RsMap's decode
   //                                         method
   // 
   // DESCRIPTIONS:
   //  
   //       This method enumberate each DPIN96 board and returns a vector of
   // failed functional test board list
   // -------------------------------------------------------------------
   virtual void getFuncFailBrdList(std::vector<csc::UINT32> &param_in);

   
   // -------------------------------------------------------------------
   // NAME
   // 
   //      getCumPinFail
   // 
   // SYNOPSIS
   // 
   // 
   //      void getCumPinFail(csc::Slot slot, 
   //                         csc::UINT32 &numByte, csc::UINT08 *& pData)
   //           
   // RETURN VALUE
   // 
   //    void
   // 
   // ARGUMENTS
   // 
   // IN  csc::Slot slot          : slot num
   // OUT csc::UINT32 &numByte    : number of bytes for the data
   // OUT csc::UINT08 *&pData     : a pointer to an array of data
   // 
   // DESCRIPTIONS:
   //  
   //       This method returns the accumulative fail status for each pin
   //       by given the slot. In DPIN96, the number of bytes
   //       returned should be 12. Each bit in the data represents 1 for
   //       PASS and 0 for FAIL.
   // -------------------------------------------------------------------
   virtual void getCumPinFail(csc::Slot slot, 
                               csc::UINT32 &numByte, csc::UINT08 *& pData);

   virtual void getPinFailBits(csc::Slot slot, 
                               csc::UINT32 &numByte, csc::UINT08 *& pData);


   // -------------------------------------------------------------------
   // NAME
   // 
   //      getFailNumCounter
   // 
   // SYNOPSIS
   // 
   // 
   //      void getFailNumCounter(csc::Slot slot, 
   //                         csc::UINT32 &failCount)
   //           
   // RETURN VALUE
   // 
   //    void
   // 
   // ARGUMENTS
   // 
   // IN  csc::Slot slot          : slot num
   // OUT csc::UINT32 &failCount  : number of fails
   // 
   // DESCRIPTIONS:
   //  
   //       This method returns the depth of the history RAM which is 64,
   //       since there is no board level fail count. There is fail count
   //       per channel based. The function is used to support VFM to decide
   //       the capture depth on the fail read back.
   // -------------------------------------------------------------------
   virtual void getFailNumCounter(csc::Slot slot, 
                                   csc::UINT32 &failCount);


   // -------------------------------------------------------------------
   // NAME
   // 
   //      getFailCycleCounter
   // 
   // SYNOPSIS
   // 
   // 
   // virtual void getFailCycleCount(csc::Slot slot, 
   //         std::vector<csc::CycleCount> &cycleList, csc::UINT32 depth)
   //           
   // RETURN VALUE
   // 
   //    void
   // 
   // ARGUMENTS
   // 
   // IN  csc::Slot slot          : slot num
   // OUT std::vector<CycleCount> &cycleList  : a list of cycle counts
   // IN  cscUINT32 depth         : capture depth
   // 
   // DESCRIPTIONS:
   //  
   //       This method returns the fail cycle list by given the
   //       slot and the capture depth.
   // -------------------------------------------------------------------
   virtual void getFailCycleCount(csc::Slot slot, 
                                   std::vector<csc::CycleCount> &cycleList, csc::UINT32 depth);

   // -------------------------------------------------------------------
   // NAME
   // 
   //    getFailPinAdd
   //    
   // SYNOPSIS
   // 
   // virtual void getFailPinAdd(csc::Slot slot, 
   //             std::vector<csc::VecMemAddr>& vMemAddr, csc::UINT32 depth )
   // 
   // RETURN VALUE
   // 
   //    void 
   // 
   // ARGUMENTS
   // 
   //   IN  csc::Slot slot          - slot num
   //   OUT std::vector<csc::VecMemAddr> - a list of vector address
   //   IN  csc::UINT32 depth -  capture depth
   // 
   // DESCRIPTIONS:
   //  
   //       This method returns the fail vector address list by given the 
   //       module, slot and capture depth.
   // -------------------------------------------------------------------
   virtual void getFailPinAdd(csc::Slot slot, 
                              std::vector<csc::VecMemAddr>& vMemAddr, csc::UINT32 depth );


   // -------------------------------------------------------------------
   // NAME
   // 
   //    getFailPin
   // 
   // SYNOPSIS
   // 
   //    virtual void getFailPin(csc::Slot slot, 
   //       csc::UINT32 &numBytes, csc::UINT08 *&data, csc::UINT32 depth )
   // 
   // RETURN VALUE
   // 
   //    void 
   // 
   // ARGUMENTS
   // 
   //   IN  csc::Slot slot          - slot num
   //   OUT UINT32 &numBytes - number of bytes in the data
   //   OUT UINT08 *&data - an array of data
   //   IN  csc::UINT32 depth -  capture depth
   // 
   // DESCRIPTIONS:
   //  
   //       This method returns fail pin data by given the module, slot and capture depth.
   //       The number of bytes returned should be 12 because 12 * 8 is 96
   //       Each bit in the data represents 1 for FAIL and 0 for PASS.
   //       The data size is numBytes * depth
   // -------------------------------------------------------------------
   virtual void getFailPin(csc::Slot slot, 
                           csc::UINT32 &numBytes, csc::UINT08 *&data, csc::UINT32 depth );
   virtual void getFailInfo(csc::Slot slot, 
                            csc::UINT32 depth, csc::UINT32 &numOfChan,
                            bool *&failResult, CSC::DMD::CSCCompareState *&actual, 
                            CSC::DMD::CSCCompareState *&expect,
                            std::vector<CSC::DMD::CSCCompareState> &actualPerEdge1,
                            std::vector<CSC::DMD::CSCCompareState> &actualPerEdge2,
                            std::vector<CSC::DMD::CSCCompareState> &actualPerEdge3,
                            std::vector<CSC::DMD::CSCCompareState> &actualPerEdge4,
                            std::vector<CSC::DMD::CSCCompareState> &expectPerEdge1,
                            std::vector<CSC::DMD::CSCCompareState> &expectPerEdge2,
                            std::vector<CSC::DMD::CSCCompareState> &expectPerEdge3,
                            std::vector<CSC::DMD::CSCCompareState> &expectPerEdge4);

   virtual void getFailInfoFromDCM(csc::Slot slot, 
                                 csc::UINT32 depth, csc::UINT32 mc_num,
                                 bool *&failResult, CSC::DMD::CSCCompareState *&actual, 
                                 CSC::DMD::CSCCompareState *&expect, std::vector<csc::CycleCount> &cycleList, 
                                 csc::UINT32 &actualDepth,
                                 csc::UINT32 &chanStart,
                                 csc::UINT32 &chanEnd);

   virtual void getFailInfoFromDCM(csc::Slot slot, 
                                 csc::UINT32 depth, csc::UINT32 mc_num,
                                 bool *&failResult, CSC::DMD::CSCCompareState *&actual, 
                                 CSC::DMD::CSCCompareState *&expect, std::vector<csc::CycleCount> &cycleList, 
                                 std::vector<csc::VecMemAddr> &addrList, csc::UINT32 &actualDepth,
                                 csc::UINT32 &chanStart,
                                 csc::UINT32 &chanEnd);
   virtual void getCapInfoFromDCM( csc::Slot slot, csc::UINT32 depth,
                                   std::map<int, csc::VecMemAddr> &cycAddrMap,
                                   std::set<std::pair<csc::UINT32, csc::UINT32> > &tsetFset,
                                   std::map< csc::VecMemAddr, csc::UINT32 > &vmemPeriod);
   // -------------------------------------------------------------------
   // NAME
   // 
   //      getQualifySite
   // 
   // SYNOPSIS
   //       
   //       bool getQualifySite( int &siteCount, csc::UINT32
   // *qualifiedSiteBits);
   // 
   // 
   // RETURN VALUE
   // 
   //    bool 
   // 
   // ARGUMENTS
   // 
   //     int &siteCount                                      number of site
   // are using 
   //     csc::UINT32 *qualifiedSiteBits            qualified site bits
   // 
   // 
   // DESCRIPTIONS:
   //  
   //       This method talks to hardware to get the qualify site
   // 
   // -------------------------------------------------------------------
   virtual bool getQualifySite( int &siteCount, csc::UINT32 *qualifiedSiteBits);

   // -------------------------------------------------------------------
   // NAME
   // 
   //      setQualifySite
   // 
   // SYNOPSIS
   //       
   //       bool setQualifySite( int &siteCount, csc::UINT32
   // *qualifiedSiteBits);
   // 
   // 
   // RETURN VALUE
   // 
   //    bool 
   // 
   // ARGUMENTS
   // 
   //     int &siteCount                                      number of site
   // are going to set
   //     csc::UINT32 *qualifiedSiteBits            qualified site bits
   // 
   // 
   // DESCRIPTIONS:
   //  
   //       This method talks to hardware to set the qualify site
   // 
   // -------------------------------------------------------------------  
   virtual bool setQualifySite(  int siteCount,  csc::UINT32 *qualifiedSiteBits);
   virtual bool updateQualifySite(  int siteCount, int wordOffset, int wordCount,  csc::UINT32 *qualifiedSiteBits);


   /**
    *
    * \brief Description:
    *  This API will be called during CSCInstrumentManager::initInstruments()
    *  This API will call cardImp->init() function
    *
    * \par Synopsis:
    *  void initInstruments(void)
    *
    * \return void
    */
   void initInstruments();
   
   /**
    *
    * \brief Description:
    *  This API will be called at the end of initInstruments() function
    *
    * \par Synopsis:
    *  void initInstruemntsBoardTypeCheck(void)
    *
    * \return void
    */
   void validate_initInstruments();
   
   // -------------------------------------------------------------------
   // NAME
   //
   //      sot
   //
   // SYNOPSIS
   //
   //      void sot(void)
   //
   // RETURN VALUE
   //
   //    None
   //
   // ARGUMENTS
   //
   //    None
   //
   // DESCRIPTIONS:
   //
   //      Shutdown each card by calling cardImpl->sot(). And be ready for next device test.
   //
   // -------------------------------------------------------------------   
   void sot() ;

   // -------------------------------------------------------------------
   // NAME
   //
   //      eot
   //
   // SYNOPSIS
   //
   //      void eot(void)
   //
   // RETURN VALUE
   //
   //    None
   //
   // ARGUMENTS
   //
   //    None
   //
   // DESCRIPTIONS:
   //
   //      Shutdown each card by calling cardImpl->eot(). 
   //
   // -------------------------------------------------------------------
   void eot() ;

   // called at end of site
   void eos();

   // -------------------------------------------------------------------
   // NAME
   //
   //      loadInit
   //
   // SYNOPSIS
   //
   //      void loadInit(void)
   //
   // RETURN VALUE
   //
   //    None
   //
   // ARGUMENTS
   //
   //    None
   //
   // DESCRIPTIONS:
   //
   //      load time init for each boards. 
   //
   // -------------------------------------------------------------------
   void loadInit() ;

   void loadFixtureCal ( PerInstrumentTypeFixtureCalMap& perInstrumentFixtureCalMap, bool measTDR );
  void measurePathLengths(PerInstrumentTypeFixtureCalMap &perInstrTypeCals, double vih, double vil);

   void unload();

   // -------------------------------------------------------------------
   // NAME
   // 
   //      isFuncTestAvailable
   // 
   // SYNOPSIS
   // 
   // 
   //       bool isFuncTestAvailable()          
   // 
   // 
   // RETURN VALUE
   // 
   //    bool 
   // 
   // ARGUMENTS
   // 
   //      N/A
   // 
   // DESCRIPTIONS:
   //  
   //       This method return true for DPIN96 Instrument Type
   // -------------------------------------------------------------------
   virtual bool isFuncTestAvailable();


   // -------------------------------------------------------------------
   // NAME
   // 
   //      isADCTestAvailable
   // 
   // SYNOPSIS
   // 
   // 
   //       bool isADCTestAvailable()          
   // 
   // 
   // RETURN VALUE
   // 
   //    bool 
   // 
   // ARGUMENTS
   // 
   //      N/A
   // 
   // DESCRIPTIONS:
   //  
   //       This method return true for DPIN96 Instrument Type
   // -------------------------------------------------------------------
   virtual bool isADCTestAvailable();


   // -------------------------------------------------------------------
   // NAME
   // 
   //      isPinPMUTestAvailable
   // 
   // SYNOPSIS
   // 
   // 
   //       bool isPinPMUTestAvailable()          
   // 
   // 
   // RETURN VALUE
   // 
   //    bool 
   // 
   // ARGUMENTS
   // 
   //      N/A
   // 
   // DESCRIPTIONS:
   //  
   //       This method return true for  DPIN96 Instrument Type
   // -------------------------------------------------------------------
   virtual bool isPinPMUTestAvailable();

   // -------------------------------------------------------------------
   // NAME
   // 
   //      isIddAvailable
   // 
   // SYNOPSIS
   // 
   // 
   //       bool isIddAvailable          
   // 
   // 
   // RETURN VALUE
   // 
   //    bool 
   // 
   // ARGUMENTS
   // 
   //      N/A
   // 
   // DESCRIPTIONS:
   //  
   //       This method return false for DPIN96 Instrument Type
   // -------------------------------------------------------------------
   virtual bool isIddAvailable();

   // -------------------------------------------------------------------
   // NAME
   // 
   //      isCaptureMemoryAvailable
   // 
   // SYNOPSIS
   // 
   // 
   //       bool isIddAvailable          
   // 
   // 
   // RETURN VALUE
   // 
   //    bool 
   // 
   // ARGUMENTS
   // 
   //      N/A
   // 
   // DESCRIPTIONS:
   //  
   //       This method returns true for DPIN96 Instrument Type
   // -------------------------------------------------------------------
   virtual bool isCaptureMemoryAvailable();


   virtual bool isAPGAvailable();

   // APG APIs
     // APIs for APG
   // ------------------------------------------------------------------
   // NAME
   // 
   //      getAPGCounterGroupCounter
   // 
   // SYNOPSIS
   //       
   //      int getAPGCounterGroupCounter(csc::UINT32 chan_num,CSCAPGCounterGroup cg, unsigned & z, unsigned &y, unsigned &z)
   // 
   // 
   // RETURN VALUE
   // 
   //    OK (0) or ERROR (-1)
   // 
   // ARGUMENTS
   // 
   //   IN   cg:  which counter group
   //        z, y, x : the read back value of the counter 
   //   
   // DESCRIPTIONS:
   //  
   //   This function gets the counter value of APG
   // -------------------------------------------------------------------
   virtual int getAPGCounterGroupCounter(csc::UINT32 chan_num,CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x) ;

  // ------------------------------------------------------------------
   // NAME
   // 
   //      setAPGCounterGroupCounter
   // 
   // SYNOPSIS
   //       
   //       int setAPGCounterGroupCounter(CSCAPGCounterGroup cg, unsigned z, unsigned y, unsigned z)
   // 
   // 
   // RETURN VALUE
   // 
   //    OK (0) or ERROR (-1)
   // 
   // ARGUMENTS
   // 
   //   IN   cg:  which counter group
   //        z, y, x : the value write to the counter 
   //   
   // DESCRIPTIONS:
   //  
   //   This function sets the counter value of APG
   // -------------------------------------------------------------------
   virtual int setAPGCounterGroupCounter(CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 z, csc::UINT32 y, csc::UINT32 x) ;

   // ------------------------------------------------------------------
   // NAME
   // 
   //      getAPGCounterGroupIdx
   // 
   // SYNOPSIS
   //       
   //       void getAPGCounterGroupIdx(csc::UINT32 chan_num,CSCAPGCounterGroup cg, unsigned & z, unsigned &y, unsigned &z)
   // 
   // 
   // RETURN VALUE
   // 
   //    OK (0) or ERROR (-1)
   // 
   // ARGUMENTS
   // 
   //   IN   cg:  which counter group
   //        z, y, x : the read back value of the index counter
   //   
   // DESCRIPTIONS:
   //  
   //   This function gets the counter value of index counter APG
   // -------------------------------------------------------------------
   virtual int getAPGCounterGroupIdx(csc::UINT32 chan_num,CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x) ;

   // ------------------------------------------------------------------
   // NAME
   // 
   //      setAPGCounterGroupIdx
   // 
   // SYNOPSIS
   //       
   //       void setAPGCounterGroupIdx(CSCAPGCounterGroup cg, unsigned z, unsigned y, unsigned z)
   // 
   // 
   // RETURN VALUE
   // 
   //    OK (0) or ERROR (-1)
   // 
   // ARGUMENTS
   // 
   //   IN   cg:  which counter group
   //        z, y, x : the value write to the index counter 
   //   
   // DESCRIPTIONS:
   //  
   //   This function sets the counter value of index counter of APG
   // -------------------------------------------------------------------
   virtual int setAPGCounterGroupIdx(CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 z, csc::UINT32 y, csc::UINT32 x) ;
   
   // ------------------------------------------------------------------
   // NAME
   // 
   //      getAPGCounterGroupCmp
   // 
   // SYNOPSIS
   //       
   //       void getAPGCounterGroupCmp(csc::UINT32 chan_num,CSCAPGCounterGroup cg, unsigned & z, unsigned &y, unsigned &z)
   // 
   // 
   // RETURN VALUE
   // 
   //    OK (0) or ERROR (-1)
   // 
   // ARGUMENTS
   // 
   //   IN   cg:  which counter group
   //        z, y, x : the read back value of the compare counter
   //   
   // DESCRIPTIONS:
   //  
   //   This function gets the counter value of compare counter APG
   // -------------------------------------------------------------------
   virtual int getAPGCounterGroupCmp(csc::UINT32 chan_num,CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x) ;

   // ------------------------------------------------------------------
   // NAME
   // 
   //      setAPGCounterGroupCmp
   // 
   // SYNOPSIS
   //       
   //       void setAPGCounterGroupCmp(CSCAPGCounterGroup cg, unsigned z, unsigned y, unsigned z)
   // 
   // 
   // RETURN VALUE
   // 
   //    OK (0) or ERROR (-1)
   // 
   // ARGUMENTS
   // 
   //   IN   cg:  which counter group
   //        z, y, x : the value write to the compare counter 
   //   
   // DESCRIPTIONS:
   //  
   //   This function sets the counter value of compare counter of APG
   // -------------------------------------------------------------------
   virtual int setAPGCounterGroupCmp(CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 z, csc::UINT32 y, csc::UINT32 x) ;

   // ------------------------------------------------------------------
   // NAME
   // 
   //      getAPGCounterGroupMsk
   // 
   // SYNOPSIS
   //       
   //       int getAPGCounterGroupMsk(csc::UINT32 chan_num,CSCAPGCounterGroup cg, unsigned & z, unsigned &y, unsigned &z)
   // 
   // 
   // RETURN VALUE
   // 
   //    OK (0) or ERROR (-1)
   // 
   // ARGUMENTS
   // 
   //   IN   cg:  which counter group
   //        z, y, x : the read back value of the enable counter 
   //   
   // DESCRIPTIONS:
   //  
   //   This function get the counter value from enable counter of APG
   // -------------------------------------------------------------------
   virtual int getAPGCounterGroupMsk(csc::UINT32 chan_num,CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x) ;

   // ------------------------------------------------------------------
   // NAME
   // 
   //      setAPGCounterGroupMsk
   // 
   // SYNOPSIS
   //       
   //       int setAPGCounterGroupMsk(CSCAPGCounterGroup cg, unsigned z, unsigned y, unsigned z)
   // 
   // 
   // RETURN VALUE
   // 
   //    OK (0) or ERROR (-1)
   // 
   // ARGUMENTS
   // 
   //   IN   cg:  which counter group
   //        z, y, x : the value write to the enable counter 
   //   
   // DESCRIPTIONS:
   //  
   //   This function get the counter value of enable counter of APG
   // -------------------------------------------------------------------
   virtual int setAPGCounterGroupMsk(CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 z, csc::UINT32 y, csc::UINT32 x) ;

  // ------------------------------------------------------------------
   // NAME
   // 
   //      getAPGCounterGroupPre
   // 
   // SYNOPSIS
   //       
   //       int getAPGCounterGroupPre(csc::UINT32 chan_num,CSCAPGCounterGroup cg, unsigned & z, unsigned &y, unsigned &z)
   // 
   // 
   // RETURN VALUE
   // 
   //    OK (0) or ERROR (-1)
   // 
   // ARGUMENTS
   // 
   //   IN   cg:  which counter group
   //        z, y, x : the read back value of the preset counter 
   //   
   // DESCRIPTIONS:
   //  
   //   This function gets the counter value from preset counter of APG
   // -------------------------------------------------------------------
   virtual int getAPGCounterGroupPre(csc::UINT32 chan_num,CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x) ;

   // ------------------------------------------------------------------
   // NAME
   // 
   //      setPGCounterGroupPre
   // 
   // SYNOPSIS
   //       
   //       int setPGCounterGroupPre(CSCAPGCounterGroup cg, unsigned z, unsigned y, unsigned z)
   // 
   // 
   // RETURN VALUE
   // 
   //    OK (0) or ERROR (-1)
   // 
   // ARGUMENTS
   // 
   //   IN   cg:  which counter group
   //        z, y, x : the value write to the enable counter 
   //   
   // DESCRIPTIONS:
   //  
   //   This function sets the counter value of preset counter of APG
   // -------------------------------------------------------------------
   virtual int setAPGCounterGroupPre(CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 z, csc::UINT32 y, csc::UINT32 x) ;

   // ------------------------------------------------------------------
    // NAME
    // 
    //      getAPGLoopCounter
    // 
    // SYNOPSIS
    //       
    //       int getAPGLoopCounter(csc::UINT32 chan_num,CSCAPGLoopCounter lc, unsigned & loopcnt)
    // 
    // 
    // RETURN VALUE
    // 
    //    OK (0) or ERROR (-1)
    // 
    // ARGUMENTS
    // 
    //   IN   lc:  which loop counter  -- could be one of (APG_LC0, APG_LC1, APG_LC2, APG_LC3)
    //        loopcnt : the read back value of the enable counter 
    //   
    // DESCRIPTIONS:
    //  
    //   This function get the value loop counter of APG
    // -------------------------------------------------------------------
   virtual int getAPGLoopCounter(csc::UINT32 chan_num,CSC::DMD::CSCAPGLoopCounter lc, csc::UINT32 &loopcnt) ;

   // ------------------------------------------------------------------
   // NAME
   // 
   //      setAPGLoopCountsetupader
   // 
   // SYNOPSIS
   //       
   //       int setAPGLoopCounter(CSCAPGLoopCounter lc, unsigned loopcnt)
   // 
   // 
   // RETURN VALUE
   // 
   //    OK (0) or ERROR (-1)
   // 
   // ARGUMENTS
   // 
   //   IN   lc:  which loop counter -- could be one of (APG_LC0, APG_LC1, APG_LC2, APG_LC3)
   //        loopcnt: the value write to the enable counter 
   //   
   // DESCRIPTIONS:
   //  
   //   This function sets the value of loop counter of APG
   // -------------------------------------------------------------------
   virtual int setAPGLoopCounter(CSC::DMD::CSCAPGLoopCounter lc, csc::UINT32 loopcnt) ;

  

   // ------------------------------------------------------------------
   // NAME
   // 
   //      getAPGDgramOutWord
   // 
   // SYNOPSIS
   //       
   //       int getAPGDgramOutWord(csc::UINT32 chan_num,CSCAPGDG dg, unsigned addr, unsigned &outword)
   // 
   // 
   // RETURN VALUE
   // 
   //    OK (0) or ERROR (-1)
   // 
   // ARGUMENTS
   // 
   //   IN   dg :  which dg -- could be one of (APG_DGA or APG_DGB)
   //        addr : 0 - 63
   //        loopcnt: the value read back from the dg ram outword  
   //   
   // DESCRIPTIONS:
   //  
   //   This function gets the value of Dg ram outword of APG
   // -------------------------------------------------------------------
   virtual int getAPGDgramOutWord(csc::UINT32 chan_num,CSC::DMD::CSCAPGDG dg, csc::UINT32 addr, unsigned long long &word) ;

   // ------------------------------------------------------------------
   // NAME
   // 
   //      setAPGDgramOutWord
   // 
   // SYNOPSIS
   //       
   //       int  setAPGDgramOutWord(CSCAPGDG dg, unsigned addr, unsigned outword)
   // 
   // 
   // RETURN VALUE
   // 
   //    OK (0) or ERROR (-1)
   // 
   // ARGUMENTS
   // 
   //   IN   dg :  which dg -- could be one of (APG_DGA or APG_DGB)
   //        addr : 0 - 63
   //        loopcnt: the value write to the dg ram outword  
   //   
   // DESCRIPTIONS:
   //  
   //   This function sets the value of Dg ram outword of APG
   // -------------------------------------------------------------------
   virtual int setAPGDgramOutWord(CSC::DMD::CSCAPGDG dg, csc::UINT32 addr, unsigned long long word) ;


   // ------------------------------------------------------------------
   // NAME
   // 
   //      getAPGDgramInputDataWord
   // 
   // SYNOPSIS
   //       
   //       int getAPGDgramInputDataWord(csc::UINT32 chan_num,CSCAPGDG dg, unsigned addr, unsigned &word)
   // 
   // 
   // RETURN VALUE
   // 
   //    OK (0) or ERROR (-1)
   // 
   // ARGUMENTS
   // 
   //   IN   dg :  which dg -- could be one of (APG_DGA or APG_DGB)
   //        addr : 0 - 63
   //        word: the value read back from the dg ram input dataword  
   //   
   // DESCRIPTIONS:
   //  
   //   This function gets the value of Dg ram input dataword of APG
   // -------------------------------------------------------------------
   virtual int getAPGDgramInWord(csc::UINT32 chan_num,CSC::DMD::CSCAPGDG dg, csc::UINT32 addr, unsigned long long &word) ;

   // ------------------------------------------------------------------
   // NAME
   // 
   //      setAPGDgramInputDatWord
   // 
   // SYNOPSIS
   //       
   //       int  setAPGDgramInputDataWord(CSCAPGDG dg, unsigned addr, unsigned word)
   // 
   // 
   // RETURN VALUE
   // 
   //    OK (0) or ERROR (-1)
   // 
   // ARGUMENTS
   // 
   //   IN   dg :  which dg -- could be one of (APG_DGA or APG_DGB)
   //        addr : 0 - 63
   //        word: the value write to the dg ram input dataword  
   //   
   // DESCRIPTIONS:
   //  
   //   This function sets the value of Dg ram input dataword of APG
   // -------------------------------------------------------------------
   virtual int setAPGDgramInWord(CSC::DMD::CSCAPGDG dg, csc::UINT32 addr, unsigned long long word) ;


   // ------------------------------------------------------------------
   // NAME
   // 
   //       getUramLoadValField
   // 
   // 
   // SYNOPSIS
   //       
   //      int getUramLoadValField(csc::UINT32 chan_num,unsigned pc, CSCUramLoadField fd, unsigned& loadval)
   // 
   // 
   // RETURN VALUE
   // 
   //    OK (0) or ERROR (-1)
   // 
   // ARGUMENTS
   // 
   //   IN   pc :  0 -1023 (Uram addr)
   //        fd : one of (X_LoadField, Y_LoadField, Z_LoadField)
   //        loadval: the value read back from the uram6 and first byte of uram7.
   //   
   // DESCRIPTIONS:
   //  
   //   This function gets the value of load val from uram
   // -------------------------------------------------------------------
   virtual int getUramLoadValField(csc::UINT32 chan_num,csc::UINT32 pc, CSC::DMD::CSCUramLoadField fd,  csc::UINT32 &loadval) ;

   // ------------------------------------------------------------------
   // NAME
   // 
   //       modifyUramLoadValField
   // 
   // 
   // SYNOPSIS
   //       
   //      int modifyUramLoadValField(unsigned pc, CSCUramLoadField fd, unsigned loadval)
   // 
   // 
   // RETURN VALUE
   // 
   //    OK (0) or ERROR (-1)
   // 
   // ARGUMENTS
   // 
   //   IN   pc :  0 - 1023 (Uram addr)
   //        fd : one of (X_LoadField, Y_LoadField, Z_LoadField)
   //        loadval: the value writes to the corresponding field of load value of uram
   //   
   // DESCRIPTIONS:
   //  
   //   This function writes the corresponding field of load val to uram
   // -------------------------------------------------------------------
   virtual int modifyUramLoadValField(csc::UINT32 pc, CSC::DMD::CSCUramLoadField fd,  csc::UINT32 loadval) ;

 // end of APG Apis

    //////////////////////////////////////////////
    // Sequencer Control
    // 
	//   
    //////////////////////////////////////////////


    // -------------------------------------------------------------------
    // NAME
    // 
    //      setSeqStartAddress
    // 
    // SYNOPSIS
    //       
    //      setSeqStartAddress(csc::VecMemAddr startAddr, 
    //          csc::VecMemAddr patStartAddr, csc::CycleCount startCycle, 
    //          csc::CycleCount patStartCycle)
    // 
    // 
    // RETURN VALUE
    // 
    //    void
    // 
    // ARGUMENTS
    // 
    //   IN   csc::VecMemAddr  startAddress:  starting address
    //   IN   csc::VecMemAddr  patStartAddress:  starting address of the pattern
    //   IN   csc::CycleCount  startCycle:  cycle count of the starting address (if running from vmem address 0
    //   IN   csc::CycleCount  patStartCycle:  starting cycle of the pattern (if running from vmem address 0
    // 
    // 
    // DESCRIPTIONS:
    //  
    //     This method sets the sequencer starting address
    // 
    // -------------------------------------------------------------------  
	virtual void setSeqStartAddress(csc::VecMemAddr startAddr, CSCPT_SeqBuf* pBuf, 
                                    csc::VecMemAddr uiScanPtr, csc::UINT32 uiScanOffs, 
                                    csc::UINT32 uiPatFileVer, bool bChangeStartAddr) ;

   virtual void setSeqStartAddress(csc::VecMemAddr startAddr, CSCPT_SeqBuf* pBuf, 
				   csc::VecMemAddr uiScanPtr, csc::UINT32 uiScanOffs, 
				   csc::UINT32 uiPatFileVer, bool bChangeStartAddr,
				   csc::VecMemAddr uiCapStrAddr) ;

   virtual void setCaptureStoreAddr( csc::VecMemAddr uiCapStorePtr );

   virtual void flush_now_capture_store_cache ();

   // ------------------------------------------------------------------
   // NAME
   // 
   //      setStopOnFail
   // 
   // SYNOPSIS
   //       
   //       void setStopOnFail(bool bStop)
   // 
   // 
   // RETURN VALUE
   // 
   //    void 
   // 
   // ARGUMENTS
   // 
   //   IN   bool bStop:  stop on fail flag value
   //   
   // DESCRIPTIONS:
   //  
   //   This function will set the stop on fail condition.
   // -------------------------------------------------------------------
   virtual void setStopOnFail(bool bStop) ;

   // ------------------------------------------------------------------
   // NAME
   // 
   //      isStopOnFail
   // 
   // SYNOPSIS
   //       
   //       bool isStopOnFail()
   // 
   // 
   // RETURN VALUE
   // 
   //    bool 
   // 
   // ARGUMENTS
   // 
   // DESCRIPTIONS:
   //  
   //   This function returns whether PG stops on fail or not.
   // -------------------------------------------------------------------
   virtual bool isStopOnFail() ;

    // -------------------------------------------------------------------
    // NAME
    // 
    //      getSeqFailStatus
    // 
    // SYNOPSIS
    //       
    //      getSeqFailStatus(  CSCControlFlags& status)
    // 
    // 
    // RETURN VALUE
    // 
    //    void
    // 
    // ARGUMENTS
    // 
    //     OUT bool status : return value for Seq Fail Status
    // 
    // 
    // DESCRIPTIONS:
    //  
    //      
    // 
    // -------------------------------------------------------------------  
   virtual void getSeqFailStatus(  bool & status)
        ;

    // -------------------------------------------------------------------
    // NAME
    // 
    //      startSequencer
    // 
    // SYNOPSIS
    //       
    //      startSequencer()
    // 
    // 
    // RETURN VALUE
    // 
    //    void
    // 
    // ARGUMENTS
    // 
    //    N/A
    // 
    // 
    // DESCRIPTIONS:
    //  
    //       
    // 
    // ------------------------------------------------------------------- 
    virtual void startSequencer()
        ;

    // -------------------------------------------------------------------
    // NAME
    // 
    //      stopSequencer
    // 
    // SYNOPSIS
    //       
    //      stopSequencer()
    // 
    // 
    // RETURN VALUE
    // 
    //    void
    // 
    // ARGUMENTS
    // 
    //    N/A
    // 
    // 
    // DESCRIPTIONS:
    //  
    //       
    // 
    // ------------------------------------------------------------------- 
    virtual void stopSequencer()
        ;

    // -------------------------------------------------------------------
    // NAME
    // 
    //      fireTrigger
    // 
    // SYNOPSIS
    //       
    //      fireTrigger()
    // 
    // 
    // RETURN VALUE
    // 
    //    void
    // 
    // ARGUMENTS
    // 
    //    uiTrigNo - trigger number (0 - 2)
    // 
    // 
    // DESCRIPTIONS:
    //  
    //       
    // 
    // ------------------------------------------------------------------- 
   void fireTrigger(csc::UINT32 uiTrigNo);
   void setTrigEvFolder (const char *fname);
   void setLegacyTriggerMode(const bool flag);

    // -------------------------------------------------------------------
    // NAME
    // 
    //      getPGMasterBoard
    // 
    // SYNOPSIS
    //       
    //      getPGMasterBoard()
    // 
    // 
    // RETURN VALUE
    // 
    //    CSCCardImpBase*
    // 
    // ARGUMENTS
    // 
    //    N/A
    // 
    // 
    // DESCRIPTIONS:
    //  
    //    Returns reference to the master board or NULL.
    // 
    // ------------------------------------------------------------------- 
    virtual CSCCardImpBase *getPGMasterBoard();

    // -------------------------------------------------------------------
    // NAME
    // 
    //      getSeqRunStatus
    // 
    // SYNOPSIS
    //       
    //      void getSeqRunStatus(bool &curr_status )
    // 
    // 
    // RETURN VALUE
    // 
    //    void
    // 
    // ARGUMENTS
    // 
    //    bool &curr_status:  status bit of Seq Run.
    // 
    // 
    // DESCRIPTIONS:
    //  
    //      
    // 
    // ------------------------------------------------------------------- 
   virtual void getSeqRunStatus(bool &curr_status );

  // -------------------------------------------------------------------
    // NAME
    // 
    //      getMatchTimeOutStatus
    // 
    // SYNOPSIS
    //       
    //      void getMatchTimeOutStatus(CSCMatchStatus &status )
    // 
    // 
    // RETURN VALUE
    // 
    //    void
    // 
    // ARGUMENTS
    // 
    //    CSCMatchStatus &curr_status:  status bit of Seq Run.
    // 
    // 
    // DESCRIPTIONS:
    //  
    //      
    // 
    // ------------------------------------------------------------------- 
   virtual void getMatchTimeOutStatus(CSC::DMD::CSCMatchStatus &status );


    // -------------------------------------------------------------------
    // NAME
    // 
    //      getSeqRunStatus
    // 
    // SYNOPSIS
    //       
    //      getSeqPauseStatus( bool &curr_status )
    // 
    // 
    // RETURN VALUE
    // 
    //    void
    // 
    // ARGUMENTS
    // 
    //    bool &curr_status:  status bit of Seq Pause.
    // 
    // 
    // DESCRIPTIONS:
    //  
    //       
    // 
    // ------------------------------------------------------------------- 
   virtual void getSeqPauseStatus( bool &curr_status )
        ;

   // -------------------------------------------------------------------
    // NAME
    // 
    //      resume
    // 
    // SYNOPSIS
    //       
    //      resume()
    // 
    // 
    // RETURN VALUE
    // 
    //    void
    // 
    // ARGUMENTS
    // 
    //    void:  N/A
    // 
    // 
    // DESCRIPTIONS:
    //  
    //       
    // 
    // ------------------------------------------------------------------- 
   virtual void resume()
	   ;

    // getMatchModeStatus
    // 
    // This function gets the match Mode of DPIN96
    // 
    // Functional Prototype
    //
    //	void getMatchModeStatus(CSCControlFlags &status)
    //		
    // Argument
    //    CSCControlFlags status: status of match mode 
    //
    // Return Value
    //		void
    //
   virtual void getMatchModeStatus(bool &status) 
            ;


   // getSeqCurrentAddress
   // 
   // This function gets the curr
   // 
   // Functional Prototype
   //
   //	void getSeqCurrentAddress(csc::SeqMemAddr &currAddr ) 
   //		
   // Argument
   //      OUT currAddr: return back the Sequencer's Current Memory address
   //
   //
   // Return Value
   //		void
   //
   // Description
   //       This API returns the DPIN96 current 
   // sequencer memory address at 0x110;
   //
   virtual void getSeqCurrentAddress(csc::SeqMemAddr &currAddr  )
            ;



  //////////////////////////
  //  Timming Stuff
  /////////////////////////
   
   // setPeriod
   // 
   // Set timeset period value to HW.
   //
   // Functional Prototype
   //
   // void setPeriod(const csc::UINT08 tsetNum, 
   //                    const csc::PeriodValue period)
   //		
   // Argument
   //	   tsetNum   timeset number
   //      period	  timeset period value.
   //
   // Return Value
   //		true or false
   //	
   // Note: 7/18/03 KS: This API is intented to support both Omni and Gemini timing since 
   //                   Period is as global for the system and only need to pass timeset 
   //                   number. Someone (Caller???) must 
   //                   do the valid timeset number check since there are 16 timeset for Gemini 
   //                   timing and 256(?) timeset for Omni.
   virtual void setPeriod(const int tsetNum, const csc::PeriodValue period);

   // getPeriod
   // 
   // Get timeset period value from HW.
   //
   // Functional Prototype
   //
   //bool getPeriod(const csc::UINT08 tsetNum, 
   //                    csc::PeriodValue&  period)
   //		
   // Argument
   //		tsetNum   timeset number
   //      period	  returned timeset period value read from HW.
   //
   // Return Value
   //		true or false
   //	
   // Note: 7/18/03 KS: This API is intented to support both Omni and Gemini timing since 
   //                   Period is as global for the system and only need to pass timeset 
   //                   number. Someone (Caller???) must 
   //                   do the valid timeset number check since there are 16 timeset for Gemini 
   //                   timing and 256(?) timeset for Omni.
   virtual void getPeriod(const int tsetNum, csc::PeriodValue& period);
   
   
   ////////////////////////////////////////////////////////////////
   // Omni Timing
   //
   ////////////////////////////////////////////////////////////////
   
   // setTiming
   // 
   // Load a timing edge value to a offset in timing memory.
   //
   // Functional Prototype
   //
   //void setTiming(csc::SignalID sigID, int offset, 
   //               int edgeNum, const csc::TimingValue edgePlacement);
   //		
   // Argument
   //	sigID	        signal ID
   //      offset          offset in timing memory
   //      edgeNum         edge 0..3
   //      edgePlacement   timing value for edge
   //
   // Return Value
   //	   none
   //
   virtual void setTiming(csc::SignalID sigID, 
                          int offset, 
                          int edgeNum,
                          const csc::UINT32 edgePlacement);
   virtual void setTiming_waveform(csc::SignalID sigID, 
                          int offset, 
                          int edgeNum,
                          const csc::UINT32 edgePlacement);
  
  // getTiming
  // 
  // get a timing edge value from an offset in timing memory.
  //
  // Functional Prototype
  //
  // void getTiming(csc::SignalID sigID, int offset, 
  //                int edgeNum, csc::TimingValue &edgePlacement);
  //		
  // Argument
  //	  sigID	        signal ID
  //      offset          offset in timing memory
  //      edgeNum         edge 0..3
  //      edgePlacement   timing value for edge
  //
  // Return Value
  //	  none
  //
  virtual void getTiming(csc::SignalID sigID, 
                         int offset, 
                         int edgeNum,
                         csc::UINT32 &edgePlacement);
  
  // setFormat
  // 
  // set the UINT32 format value as the combination of formats for all edges
  // to an offset in channel format memory.
  //
  // Functional Prototype
  //
  // void setFormat(csc::SignalID sigID, int offset, csc::UINT32 format);
  //		
  // Argument
  //	sigID	        signal ID
  //    offset          offset in channel format memory
  //    format          combination format values for all 4 edges
  //
  // Return Value
  //	  none
  //
   virtual void setFormat(csc::SignalID sigID, 
                          int offset,  
                          csc::UINT32 format);

  // getFormat
  // 
  // get the UINT32 format value as the combination of formats for all edges
  // from an offset in channel format memory.
  //
  // Functional Prototype
  //
  // void getFormat(csc::SignalID sigID, int offset, csc::UINT32& format);
  //		
  // Argument
  //	sigID	        signal ID
  //    offset          offset in channel format memory
  //    format          combination format values for all 4 edges
  //
  // Return Value
  //	  none
  //
   virtual void getFormat(csc::SignalID sigID, 
                         int offset,  
                         csc::UINT32& format);
  
  
  virtual void setFormatLogic(csc::SignalID sigID, int offset,
				    fmtLgcMem& ram0, fmtLgcMem& ram1);
  // loadEdgePlacement
  // 
  // load timing edge value(s) to an offset in timing memory.
  //
  // Functional Prototype
  //
  // void loadEdgePlacement(csc::SignalID sigID, vector<UINT32>& EPList);
  //		
  // Argument
  //	sigID	        signal ID
  //      edgePlacement   vector of timing edge values starting at offset zero
  //
  // Return Value
  //	  none
  //
  virtual void loadEdgePlacement(csc::SignalID sigID, 
                                 csc::UINT32 edge,
                                 std::vector<csc::UINT32> &EPList);
  
  
  // loadFormat
  // 
  // load format(s) to format memory
  //
  // Functional Prototype
  //
  // void loadFormat(csc::SignalID sigID, vector<UINT32>& FormatList);
  //		
  // Argument
  //      sigID	        signal ID
  //      FormatList      vector of 32-bit values each composed of four formats
  //
  // Return Value
  //	 none
  //
  virtual void loadFormat(csc::SignalID sigID, 
                          std::vector<csc::UINT32> &FormatList);
  
  
  // loadPeriod
  // 
  // load period(s) to period memory
  //
  // Functional Prototype
  //
  // void loadPeriod(std::vector<csc::UINT32>& PeriodList);
  //		
  // Argument
  //      PeriodList - vector of 32-bit values each composed of one period
  //
  // Return Value
  //	none
  //
  //
  virtual void loadPeriod(std::vector<csc::UINT32>& PeriodList);
  
  // 
  // setPeriod
  // 
  // Set timeset period value to HW.
  //
  // Functional Prototype
  //
  // void setPeriod(const csc::UINT08 tsetNum, 
  //                const csc::UINT32 period)
  //		
  // Argument
  //	  tsetNum   timeset number
  //      period    timeset period value.
  //
  // Return Value
  //	 none
  //	
  virtual void setPeriod(const int tsetNum, const csc::UINT32 period);

  // 
  // getPeriod
  // 
  // Get timeset period value from HW.
  //
  // Functional Prototype
  //
  // void getPeriod(const csc::UINT08 tsetNum, 
  //                    csc::UINT32&  period)
  //		
  // Argument
  //	  tsetNum   timeset number
  //      period	  returned timeset period value read from HW.
  //
  // Return Value
  //	  none
  //	
  virtual void getPeriod(const int tsetNum, csc::UINT32& period);

  // -------------------------------------------------------------------
  // NAME
  //
  //      setPinFailMode
  //
  // SYNOPSIS
  //       
  //      void setPinFailMode()
  // 
  // RETURN VALUE
  //
  //    void
  //
  // ARGUMENTS
  //
  //    32 bit word - one byte for each TG
  // 
  // DESCRIPTIONS:
  //    
  //       This method set Timing Generator Fail Mode, one per channel
  //
  // -------------------------------------------------------------------
  virtual void setPinFailMode(csc::SignalID sigID,  
			     csc::UINT32 mode);

  // -------------------------------------------------------------------
  // NAME
  //
  //      setActivePeriodRatio
  //
  // SYNOPSIS
  //       
  //      void setActivePeriodRatio(const long double ratio)
  // 
  // RETURN VALUE
  //
  //    void
  //
  // ARGUMENTS
  //
  //     active period ratio
  // 
  // DESCRIPTIONS:
  //    
  //       This method set active period ratio for variable master clock
  //
  // -------------------------------------------------------------------
  virtual void setActivePeriodRatio(const long double ratio);

  // -------------------------------------------------------------------
  // NAME
  //
  //      getActivePeriodRatio
  //
  // SYNOPSIS
  //       
  //      void getActivePeriodRatio(long double &ratio)
  // 
  // RETURN VALUE
  //
  //    void
  //
  // ARGUMENTS
  //
  //    active period ratio
  // 
  // DESCRIPTIONS:
  //    
  //       This method get active period ratio for variable master clock
  //
  // -------------------------------------------------------------------
  virtual void getActivePeriodRatio(long double &ratio);

  // -------------------------------------------------------------------
  // NAME
  //
  //      getActiveTimingPeriodLSB
  //
  // SYNOPSIS
  //       
  //      void getActiveTimingPeriodLSB(double &lsb)
  // 
  // RETURN VALUE
  //
  //    void
  //
  // ARGUMENTS
  //
  //    active period lsb
  // 
  // DESCRIPTIONS:
  //    
  //       This method get active period lsb for variable master clock
  //
  // -------------------------------------------------------------------
  virtual void getActiveTimingPeriodLSB(double &lsb);

  // -------------------------------------------------------------------
  // NAME
  //
  //      getActivePeriodExpLSB
  //
  // SYNOPSIS
  //       
  //      void getActivePeriodExpLSB(double &exp_lsb)
  // 
  // RETURN VALUE
  //
  //    void
  //
  // ARGUMENTS
  //
  //    active period lsb
  // 
  // DESCRIPTIONS:
  //    
  //       This method get active period lsb for variable master clock
  //
  // -------------------------------------------------------------------
  virtual void getActivePeriodExpLSB(double &exp_lsb);


    ////////////////////////////////////////////
    //  DC support
    ////////////////////////////////////////////
	    
  // setResistiveLoad()
  // 
  // This function sets current high limit based on resistance value passed in
  // 
  // Functional Prototype
  //
  //	setResistiveLoad( 
  //		csc::SignalID sigID, 
  //		const double rLoad)
  //		
  // Argument
  //      sigID: system siganl ID
  //	  rLoad: resistance value
  //
  // Return Value
  //	  None
  //
  virtual void setResistiveLoad(csc::SignalID sigID, const double rLoad);

	// setVIH()
	// 
    // Description:
	// To set VIH level on Planet ATEs associated w/ specified signals
	// 
	// Functional Prototype
	// 
	//  void setVIH(csc::SignalID sigID, const double range, const double vih)
	//
	// Argument
	// sigID:     specifies signal ID
	// range:     specifies voltage range 
	// vih:       voltage value    
    // 
	// Return Value
	//
	//   error :  throw exception   
    //
	//    
   void setVIH(csc::SignalID sigID, const double range, const double vih) ;

    
	// getVIH()
	// 
    // Description:
	// To retrive VIH level value from Planet ATE s associated w/ specified signals.
	// The signal here is the elemental signal. The channel on the first site is used to
	// retrieve the data from Planet ATE chip.
	// 
	// Functional Prototype
	// bool getVIH(csc::SignalID sigID, double &vih  )
	//
	// Argument
	// sigID: specified signal ID
	// vih:   returned VIH value read from Planet ATE    
    //
	// Return Value: void
	//    It will throw exception if error occured.
    //
   void getVIH (csc::SignalID sigID, double &vih) ;

    
	//## setVIL()
	//## 
    //## Description:
	//## To set VIL level on Planet ATE s associated w/ specified signals
	//## 
	//## Functional Prototype
	//## 
	//##  bool setVIL( csc::SignalID sigID,  const double range, const double vil  )
	//##
	//## Argument
	//## sigID: specifies signal ID
	//## range: specifies voltage range 
	//## vil:   voltage value    
    //## 
	//## Return Value
	//##   Throw error exception when error occured. 
    //##
   void setVIL(csc::SignalID sigID, const double range, const double vil) ;
    
	//## getVIL()
	//## 
    //## Description:
	//## To retrive VIL level value from Planet ATE s associated w/ specified signals
	//## The signal here is the elemental signal. The channel on the first site is used to
	//   retrieve the data from Planet ATE chip.
	//
	//## Functional Prototype
	//## 
	//##  bool getVIL( csc::SignalID sigID, double &vil  )
	//##
	//## Argument
	//## sigID: specifies signal ID
	//## vil:   returned voltage value read from Planet ATE    
    //## 
	//## Return Value:
	//## Throw error exception when error occured.
    //
   void getVIL (csc::SignalID sigID, double &vil) ;

  	//## setVOH()
	//## 
    //## Description:
	//## To set VOH level on Planet ATE s associated w/ specified signals
	//## 
	//## Functional Prototype
	//## 
	//##  bool setVOH(csc::SignalID sigID, const double range, const double voh  )
	//##
	//## Argument
	//## sigID:     specifies signal ID
	//## range:     specifies voltage range 
	//## vih:       voltage value    
    //## 
	//## Return Value:
	//## Throw error exception when error occured.
	//
   void setVOH(csc::SignalID sigID, const double range, const double voh) ;
   
	//## getVOH()
	//## 
    //## Description:
	//## To retrive VOH level value from Planet ATE s associated w/ specified signals
	//## The signal here is the elemental signal. The channel on the first site is used to
	//   retrieve the data from Planet ATE chip.
	//
	//## Functional Prototype
	//## 
	//##  bool getVOH( csc::SignalID sigID, double &voh  )
	//##
	//## Argument
	//## sigID:     specifies signal ID
	//## voh:       returned voltage value read from Planet ATE    
    //## 
	//## Return Value:
	//## Throw error exception when error occured.
   void getVOH (csc::SignalID sigID, double &voh) ;
	
	//## setVOL()
	//## 
    //## Description:
	//## To set VOL level on Planet ATE s associated w/ specified signals
	//## 
	//## Functional Prototype
	//## 
	//##  bool setVOL(csc::SignalID sigID,	const double range, const double vol  )
	//##
	//## Argument
	//## sigID:     specifies signal ID
	//## range:     specifies voltage range 
	//## vol:       voltage value    
    //## 
	//## Return Value
	//## Throw error exception when error occured.
	//
   void setVOL(csc::SignalID sigID, const double range, const double vol) ;
    
	//## getVOL()
	//## 
    //## Description:
	//## To retrive VOL level value from Planet ATE  associated w/ specified signals
	//## The signal here is the elemental signal. The channel on the first site is used to
	//   retrieve the data from Planet ATE chip.
	//
	//## Functional Prototype
	//## 
	//##  bool getVOL(  csc::SignalID sigID, double &vol  )
	//##
	//## Argument
	//## sigID:     specifies signal ID
	//## vih:       returned voltage value read from Planet ATE    
    //## 
	//## Return Value
	//## Throw error exception when error occured.
   void getVOL (csc::SignalID sigID, double &vol) ;

    
	//## setVForce()
	//## 
    //## Description:
	//## To set force voltage value on Planet ATE s associated w/ specified signals.
	//## 
	//## Functional Prototype
	//## 
	//##  bool setVForce( csc::SignalID sigID,	const double range, const double vForce  )
	//##
	//## Argument
	//## sigID:     specifies signal ID
	//## range:     specifies voltage range 
	//## vForce:    force voltage value    
    //## 
	//## Return Value
	//## Throw error exception when error occured.
   void setVForce(csc::SignalID sigID, const double range, const double vForce) ;
    
	//## getVForce()
	//## 
    //## Description:
	//## To retrive force voltage value from Planet ATE s associated w/ specified signals
	//## 
	//## Functional Prototype
	//## 
	//##  bool getVForce(csc::SignalID sigID, double &vForce  )
	//##
	//## Argument
	//## sigID:  specifies signal ID
	//## vForce: returned force voltage value read from Planet ATE    
    //## 
	//## Return Value
	//## Throw error exception when error occured.
   void getVForce (csc::SignalID sigID, double &vForce) ;
	    
	//## setIForce()
	//## 
    //## Description:
	//## To set force current value on Planet ATE s associated w/ specified signals
	//## 
	//## Functional Prototype
	//## 
	//##  bool setIForce(csc::SignalID sigID, const double range, const double iForce  )
	//##
	//## Argument
	//## sigID:     specifies signal ID
	//## range:     specifies current range 
	//## iForce:    force current value    
    //## 
	//## Return Value
	//## Throw error exception when error occured.
   void setIForce(csc::SignalID sigID, const double range, const double iForce) ;
    
   	//## getIForce()
	//## 
    //## Description:
	//## To retrive current force value from Planet ATE s associated w/ pecified signals
	//## 
	//## Functional Prototype
	//## 
	//##  bool getIForce( csc::SignalID sigID, double &iForce  )
	//##
	//## Argument
	//## sigID:     specifies signal ID
	//## iForce:   returned force current value read from Planet ATE    
    //## 
	//## Return Value
	//## Throw error exception when error occured.
   void getIForce (csc::SignalID sigID, double &iForce) ;
	
 
	//## setVClampHi()
	//## 
    //## Description:
	//## To set voltage clamp_hi value on Planet ATE s associated w/ specified signals
	//## 
	//## Functional Prototype
	//## 
	//##  bool setVClampHi(csc::SignalID sigID,	const double range,  const double vClampHi)
	//##
	//## Argument
	//## sigID:     specifies signal ID
	//## range:     specifies voltage range 
	//## vClampHi:  voltage clamp high value    
    //## 
	//## Return Value
	//## Throw error exception when error occured.
   void setVClampHi(csc::SignalID sigID, const double range, const double vClampHi) ;
    
	//## getVClampHi()
	//## 
    //## Description:
	//## To retrive voltage clamp_hiigh value from Planet ATE s associated w/ specified signals
	//## 
	//## Functional Prototype
	//## 
	//##  bool getVClampHi( csc::SignalID sigID, double &vClampHi  )
	//##
	//## Argument
	//## sigID:     specifies signal ID
	//## vClampHi:   returned current value read from Planet ATE    
    //## 
	//## Return Value
	//## Throw error exception when error occured.
   void getVClampHi (csc::SignalID sigID, double &vClampHi) ;
	
    
	//## setVClampLo()
	//## 
    //## Description:
	//## To set voltage clamp_low value on Planet ATE s associated w/ specified signals
	//## 
	//## Functional Prototype
	//## 
	//##  bool setVClampLo( csc::SignalID sigID, const double range, const double vClampLo  )
	//##
	//## Argument
	//## sigID:     specifies signal ID
	//## range:     specifies voltage range 
	//## vClampLo:  voltage clamp low value    
    //## 
	//## Return Value
	//## Throw error exception when error occured.
   void setVClampLo(csc::SignalID sigID, const double range, const double vClampLo) ;
    

	//## getVClampLo()
	//## 
    //## Description:
	//## To retrive voltage clamp_low value from Planet ATE s associated w/ specified signals
	//## 
	//## Functional Prototype
	//## 
	//##  bool getVClampLo(	csc::SignalID sigID, double &vClampLo  )
	//##
	//## Argument
	//## sigID:     specifies signal ID
	//## vClampLo:   returned current value read from Planet ATE    
    //
	//## Return Value
	//##  Throw exception when error occurs.
	//## 
   void getVClampLo (csc::SignalID sigID, double &vClampLo) ;


	//## driverDisable
	//## 
	//## This api disable driver channels associated w/ specified signal ID.
	//##
	//## Functional Prototype
	//##
	//## 	bool driverDisable(csc::SignalID sigID);
	//##		
	//## Argument
	//##  sigID      signal ID		
    //##
	//## Return Value
	//##   Throw error exception when error occured.
   void driverDisable(csc::SignalID sigID) ;

	//## driverEnable
	//## 
	//## This api enable driver channels associated w/ specified signal ID.
	//##
	//## Functional Prototype
	//##
	//## bool driverEnable(csc::SignalID sigID);
	//##		
	//## Argument
	//##   sigID		signal ID.
	//##
	//## Return Value
	//##  Throw error exception when error occured.
    void driverEnable(csc::SignalID sigID) ;

    // forceOverrideDriver
	//
    // Description:
	// Force driver enabled on signals associated w/ specified group ID.
	// Set CPU_En to '1' to enable driver (on CPU mode).
    // 
	// Functional Prototype
	// void forceOverrideDriver(csc::UINT32 grpNo);
	//		
	// Argument
	//   sigID:	signal ID.
	//
	// Return Value
	//  Throw error exception when error occured.
    //
   void forceOverrideDriver(csc::SignalID sigID) ;

    // getDriverStatus
    // 
    // Description:
    //    Get driver status (driver enabled or disabled) on given signal.
    //
    // Functional Prototype
    //    bool getDriverStatus (csc::SignalID sigID, CSCDriverStatus &drStatus)
    //
    // Argument
    //   Input:
    //      sigID:  signal ID.
    //   Output:
    //      drStatus: signal driver status: DRIVER_ENABLE, or DRIVER_DISABLE
    //
    // Return Value
    //    Throw error exception when error occured.
    //
   void getDriverStatus (csc::SignalID sigID, CSC::DMD::CSCDriverStatus &drStatus) ;

  
   //## setForceHi()
   //## 
   //## Description:
   //## VIH applied as static drive high during pattern execution, 
   //## overriding the pattern data. 
   //## 
   //##  bool setForceHi(csc::SignalID sigID)
   //##
   //## Argument
   //## sigID:    specifies signal ID
   //##
   //## Return Value
   //## Throw error exception when error occured.
   void setForceHi (csc::SignalID sigID) ;
   
   
   //## setForceLo()
   //## 
   //## Description:
   //## VIL applied as static drive low during pattern execution, 
   //## overriding the pattern data. 
   //## 
   //##  bool setForceHi(  csc::SignalID sigID)
   //##
   //## Argument
   //## sigID:     specifies signal ID
   //## 
   //## Return Value
   //## Throw error exception when error occured.
   void setForceLo (csc::SignalID sigID) ;


   //## setForceOff()
   //## 
   //## Description:
   //## This API to complement setForceLo/Hi/Pattern.  When in drive mode VIHH (VTT), 
   //## this is the only way to statically force VIHH. 
   //## 
   //## void setForceOff(  csc::SignalID sigID)
   //##
   //## Argument
   //## sigID:     specifies signal ID
   //## 
   //## Return Value
   //## Throw error exception when error occured.
   void setForceOff (csc::SignalID sigID) ;

   
   //## setForcePattern()
   //## 
   //## Description:
   //## No static drive voltage is overridden during pattern execution. 
   //## 
   //##  bool setForceHi( csc::SignalID sigID)
   //##
   //## Argument
   //## sigID:     specifies signal ID
   //## 
   //## Return Value
   //## Throw error exception when error occured.
   void setForcePattern (csc::SignalID sigID) ;
    

    //## setForceHold()
    //## 
    //## Description:
    //## Takes value from vector memory but keeps the state of driver unchanged 
    //## at the time of call of this function
    //## 
    //##  bool setForceHold( 
    //##  csc::SignalID sigID)
    //##
    //## Argument
    //## 
    //## sigID:     specifies signal ID
    //##
    virtual void setForceHold (csc::SignalID sigID) ;
 
    //## getForce()
    //## 
    //## Description:
    //## Get force state. One of ForceHi, ForceLo, or ForcePattern 
    //##
    //## Functional Prototype
    //## 
    //##  bool getForce(csc::SignalID sigID, enum CSCVForceMode &state )
    //##
    //## Argument
    //## 
    //## sigID:   specifies signal ID
    //## state:   return force state: FORCE_HI, FORCE_LOW, FORCE_PATTERN or UNKNOWN_VFORCEMODE   
    //## 
    //## Return Value
    //## Throw error exception when error occured.
    void getForce (csc::SignalID sigID, CSC::DMD::CSCVForceMode &state) ;
     

    // enableVClamp
    // 
    // Description:
    //      Enable voltage clamp on Planet ATE.
    // 
    // Functional Prototype
    //          bool enableVClamp (csc::SignalID sigID)
    //
    // Argument
    //   Input:
    //      sigID: signal ID
    //
    // Return Value
    // Throw error exception when error occured.
    void enableVClamp (csc::SignalID sigID) ;

    // disableVClamp
    // 
    // Description:
    //      Disable voltage clamp on Planet ATE.
    // 
    // Functional Prototype
    //          bool disableVClamp (csc::SignalID sigID)
    //
    // Argument
    //   Input:
    //      sigID: signal ID
    //
    // Return Value
    // Throw error exception when error occured.
    void disableVClamp (csc::SignalID sigID) ;

    // getVClampStatus
    // 
    // Description:
    //    Get voltage clamp setup status (enabled or disabled) on given signal.
    //
    // Functional Prototype
    //    void getVClampStatus (csc::SignalID sigID, CSCVClampStatus &vcStatus)
    //
    // Argument
    //   Input:
    //      sigID:  signal ID.
    //   Output:
    //      vcStatus: signal voltage clamp status: VCLAMP_ENABLE, or VCLAMP_DISABLE
    //
    // Return Value
    //    Throw error exception when error occured.
    //
   void getVClampStatus (csc::SignalID sigID, CSC::DMD::CSCVClampStatus &vcStatus) ;



    // enableComparator
    // 
    // Description:
    //      enable comparator on DPIN96.
    // 
    // Functional Prototype
    //          bool enableComparator (csc::SignalID sigID)
    //
    // Argument
    //   Input:
    //      sigID: signal ID
    //
    // Return Value
    // Throw error exception when error occured.
   void enableComparator (csc::SignalID sigID) ;

    // disableComparator
    // 
    // Description:
    //      Disable comparator on DPIN96.
    // 
    // Functional Prototype
    //          bool disableComparator (csc::SignalID sigID)
    //
    // Argument
    //   Input:
    //      sigID: signal ID
    //
    // Return Value
    // Throw error exception when error occured.
   void disableComparator (csc::SignalID sigID) ;

    // disableEdges
    // 
    // Description:
    //      Disable edges on DPIN96.
    // 
    // Functional Prototype
    //          bool disableEdges (csc::SignalID sigID)
    //
    // Argument
    //   Input:
    //      sigID: signal ID
    //
    // Return Value
    // Throw error exception when error occured.
   void disableEdges (csc::SignalID sigID) ;

    // enableEdges
    // 
    // Description:
    //      Enable edges on DPIN96.
    // 
    // Functional Prototype
    //          bool enableEdges (csc::SignalID sigID)
    //
    // Argument
    //   Input:
    //      sigID: signal ID
    //
    // Return Value
    // Throw error exception when error occured.
   void enableEdges (csc::SignalID sigID) ;

    // getComparatorStatus
    // 
    // Description:
    //      .
    // 
    // Functional Prototype
    //          CSCCmpStatus getComparatorStatus (csc::SignalID sigID)
    //
    // Argument
    //   Input:
    //      sigID: signal ID
    //
    // Return Value
    //
    //		CMP_ENABLE if the comparator is enabled
    //          CMP_DISABLE if the comparator is disabled 
    //
   virtual CSC::DMD::CSCCmpStatus getComparatorStatus(csc::SignalID sigID);

    // getDriveVRange
    // 
    // Purpose: Get drive voltage range setting from planet ATE HW
    //	 
    // Prototype:
    // bool getDriveVRange (csc::SignalID sigID, double &range)
    //
    // Argument
    //   Input:
    //      sigID: system signal ID 
    //   Output:
    //      range: return to caller drive voltage range value.
    //
    // Return Value
    //  Throw error exception when error occured.
    //
   void getDriveVRange (csc::SignalID sigID, double &range) ;

    // getCompareVRange
    // 
    // Purpose: Get comparator voltage range setting from planet ATE HW
    //	 
    // Prototype:
    // bool getCompareVRange (csc::SignalID sigID, double &range)
    //
    // Argument
    //   Input:
    //      sigID: system signal ID 
    //   Output:
    //      range: return to caller comparator voltage range value.
    //
    // Return Value
    //  Throw error exception when error occured.
    //
   void getCompareVRange (csc::SignalID sigID, double &range) ;

    // getForceClampVRange
    // 
    // Purpose: Get force voltage / voltage clamp voltage range setting from planet ATE. 
    //          FV and Vclamp share the same voltage range bit field on HW.
    //	 
    // Prototype:
    // bool getForceClampVRange (csc::SignalID sigID, double &range)
    //
    // Argument
    //   Input:
    //      sigID: system signal ID 
    //   Output:
    //      range: return to caller force voltage / voltage clamp range value.
    //
    // Return Value
    //  Throw error exception when error occured.
    //
   void getForceClampVRange (csc::SignalID sigID, double &range) ;

    // setVIHH()
	// 
    // Description:
	// Load high vih value to PlanetATEs associated w/ given signal ID. 
    //
	// Functional Prototype
	//  void setVIHH( csc::UINT32 sigID, double range, double vihh)
	//
	// Argument
	// sigID: specifies signal ID
    // vihh:  voltage value to load to HW.
    // range: range to set to HW.
    // 
	// Return Value
	// true:  pass
	// false: error 
	//
   void setVIHH(csc::SignalID sigID, const double range, const double vihh) ;;

    // getVIHH()
	// 
    // Description:
	// Read high vih value from PlanetATE associated w/ given signal ID. 
	// The signal here is an elemental signal. The channel on the first site
	// is used for reading back data.
    //
	// Functional Prototype
	//  void getVIHH(csc::UINT32 sigID, double &vihh)
	//
	// Argument
	// sigID: specifies signal ID
    // vihh:   returned high vih value read from HW.
    // 
	// Return Value
	// true:  pass
	// false: error 
	//
   void getVIHH(csc::SignalID sigID, double &vihh) ;;

    // setDriveModeVIHH
	// 
    // Description:
	// Set to "Three Level" (high vih where the driver can be selected to high vih
    // level with the driver enable bit) mode on Planet ATE associated to given signal
    // number. 
	//
	// Functional Prototype:
	// void setDriveModeVIHH( csc::UINT32 sigID);
	//		
	// Argument
	// sigID: signal ID.
	//
	// Return Value
	//  true:  pass
    //  false: error
    //
   void setDriveModeVIHH(csc::UINT32 sigID) ;;

    // getPathResistance
    //
    // Description:
    // Get the path resistance between PPMU and DUT of the specified signal pin.
    //
    // Functional Prototype:
    // void getPathResistance (csc::SignalID sigID, double &resistance,
    //                         bool &bPathResistance);
    //
    // Argument
    // sigID: signal ID
    // resistance: return path resistance
    //
    // Return Value
    // void
    //
    void getPathResistance (csc::SignalID sigID, double &resistance, 
                            bool &bPahtResistance);;

    // getPathResistance
    //
    // Description:
    // Get the path resistance between PPMU and DUT of the specified signal pin.
    //
    // Functional Prototype:
    // void getPathResistance (csc::SignalID sigID, double &resistance, 
    //                         bool &bPahtResistance, csc::UINT32 siteNum);
    //
    // Argument
    // sigID: signal ID
    // resistance: return path resistance
    // siteNum: site number
    //
    // Return Value
    // void
    //
    void getPathResistance (csc::SignalID sigID, double &resistance,
                            bool &bPathResistance,
                            csc::UINT32 siteNum);;

    void getPathResisMask  (csc::SignalID sigID, bool &bApply );

    void getPathResisMask  (csc::SignalID sigID, bool &bApply, csc::UINT32 siteNum );

    void setPathResisMask  (csc::SignalID sigID, bool bApply  );

    void setPathResisMask  (csc::SignalID sigID, bool bApply,  csc::UINT32 siteNum );

    // setDriveModeHiZ
	// 
    // Description:
	// Set to normal HiZ drive mode where "driver enable" turn on/off driver
    // on Planet ATE associated to given signal ID. 
	//
	// Functional Prototype:
	// void setDriveModeHiZ( csc::UINT32 sigID);
	//		
	// Argument
	// sigID: signal ID.
	//
	// Return Value
	//  true:  pass
    //  false: error
    //
   void setDriveModeHiZ(csc::UINT32 sigID) ;;

    // getDriveMode
	// 
    // Description:
	// Read back Drive Mode setup from Planet ATE associated to specified signal.
	// The signal here is an elemental signal. The channel on the first site
	// is used for reading back data.
	//
	// Functional Prototype:
	// void getDriveMode( csc::UINT32 sigID, CSCDriveMode &drMode);
	//		
	// Argument
	// sigID: signal ID.
    // drMode: return current drive mode setup {VIHH, HIZ}
	//
	// Return Value
	//  true:  pass
    //  false: error
    //
   void getDriveMode(csc::UINT32 sigID, CSC::DMD::CSCDriveMode &drMode) ;;

    
    /////////////////////////////////////////////////////////////////
	//Pin PMU 
	//
	/////////////////////////////////////////////////////////////////
                     
   void setApplyCalWithPpmuRangeChange( bool state, bool setToMidrange = true );

    // getPPmuLimitVRange
    // 
    // Purpose: Get PPmu voltage limit range setting from planet ATE HW
    //	 
    // Prototype:
    // bool getPPmuLimitVRange (csc::SignalID sigID, double &range)
    //
    // Argument
    //   Input:
    //      sigID: system signal ID 
    //   Output:
    //      range: return to caller ppmu voltage limit range value.
    //
    // Return Value
    //  Throw error exception when error occured.
    //
   void getPPmuLimitVRange (csc::SignalID sigID, double &range) ;


    // getIRange
    // 
    // Purpose: Get current range setting from planet ATE HW
    //		
    // Argument
    //   Input:
    //      sigID: system signal ID 
    //   Output:
    //      range: return to caller current range value.
    //
    // Return Value
    // Throw error exception when error occured.
   void getIRange (csc::SignalID sigID, double &range) ;

    // setPPmuForceMode()
    // 
    // Sets "Force Voltage, Measure Current" or "Force Current, Measure Voltage" mode
    //
    // Functional Prototype
    //
    //	setPPmuForceMode( csc::SignalID sigID, const CSCForceMode fMode);
    //		
    // Argument
    //      sigID:  system signal ID
    //		fMode:  pin pmu force mode type: IFVM or VFIM
    //
    // Return Value
    //	Throw error exception when error occured.
   void setPPmuForceMode (csc::SignalID sigID, const CSC::DMD::CSCForceMode fMode) ;

    // setPPmuForceMode()
    // 
    // Sets "Force Voltage, Measure Current" or "Force Current, Measure Voltage" mode
    //
    // Functional Prototype
    //
    //	setPPmuForceMode( csc::SignalID sigID, const CSCForceMode fMode);
    //		
    // Argument
    //      VPMaddress:  address in VPM memory to find the pin group to be written
    //		fMode:  pin pmu force mode type: IFVM or VFIM
    //
    // Return Value
    //  Throw error exception when error occured.
   void setPPmuForceModeMultiChannel (int brdIndex, int VPMaddress, const CSC::DMD::CSCForceMode fMode) ;

    // getPPmuForceMode()
    // 
    // This function returns current Force mode setting to user. It would be one of 
    // "Force Voltage, Measure Current", "Force Current, Measure Voltage" or "Mixed"
    // where "Mixed" means channels associated w/ given signal ID have different 
    // force mode setup. 
    //
    // Functional Prototype
    //
    // getPPmuForceMode(csc::SignalID sigID,  CSCForceMode &Fmode);
    //		
    // Argument
	//      brdIndex:   the board we are writing to.  we can more quickly go by board.
    //      sigID:  system signal ID
    //		Fmode:  returned pin pmu force mode setup: IFVM, VFIM or Mixed
    //
    // Return Value
    //		Throw error exception when error occured.
   void getPPmuForceMode (csc::SignalID sigID, CSC::DMD::CSCForceMode& Fmode) ;

    // setPPmuVHighLimit()
    // 
    // This function sets voltage high limit
    // 
    // Functional Prototype
    //
    //	setPPmuVHighLimit(csc::SignalID sigID, const double range, const double level); 
    //		
    // Argument
    //      sigID: system siganl ID
    //		range: voltage range.
    //      level: high limit value
    //
    // Return Value
    //		Throw error exception when error occured.
    //
    void setPPmuVHighLimit(csc::SignalID sigID, const double range, const double level) ;

   
    // same function as setPPmuVHighLimit, but It write to hardware by individual channel without
    // broadcast write
    void setPPmuVHighLimit(csc::SignalID sigID, const double range, const double level,
                           csc::UINT32 siteNum) ;

    // getPPmuVHighLimit()
    // 
    // This function reads voltage high limit from HW.  
    // 
    // Functional Prototype
    //
    //	getPPmuVHighLimit(csc::SignalID sigID,  double &limit)
    //		
    // Argument
    //      sigID: system signal ID
    //		limit: returned voltage high limit value read from HW. The range to be used is read
    //             from HW. 
    //
    // Return Value
    //		Throw error exception when error occured.
    //
   void getPPmuVHighLimit (csc::SignalID sigID, double &limit) ;

   void getPPmuVHighLimit (csc::SignalID sigID, double &limit, csc::UINT32 siteNum) ;
    // setPPmuVLowLimit()
    // 
    // This function sets voltage low limit
    // 
    // Functional Prototype
    //
    //	setPPmuVLowLimit(csc::SignalID sigID, const double range, const double level)
    //		
    // Argument
    //      sigID: system siganl ID
    //		range: voltage range.
    //      level: low limit value
    //
    // Return Value
    //		Throw error exception when error occured.
    //
    void setPPmuVLowLimit (csc::SignalID sigID, const double range, const double level) ;

    void setPPmuVLowLimit (csc::SignalID sigID, const double range, const double level,
                           csc::UINT32 siteNum ) ;

    // getPPmuVLowLimit()
    // 
    // This function reads voltage low limit from HW.  
    // 
    // Functional Prototype
    //
    //	getPPmuVLowLimit(csc::SignalID sigID, double &limit)
    //		
    // Argument
    //      sigID: system signal ID
    //		limit: returned voltage low limit value read from HW. The range to be used is read
    //             from HW. 
    //
    // Return Value
    //		Throw error exception when error occured.
    //
   void getPPmuVLowLimit (csc::SignalID sigID, double &limit) ;

   void getPPmuVLowLimit (csc::SignalID sigID, double &limit, csc::UINT32 siteNum) ;

   
    // setPPmuIHighLimit()
    // 
    // This function sets current high limit
    // 
    // Functional Prototype
    //
    //	setPPmuIHighLimit(csc::SignalID sigID, const double range, const double limit)
    //		
    // Argument
    //      sigID: system siganl ID
    //		range: current range.
    //      limit: current high limit value
    //
    // Return Value
    //		Throw error exception when error occured.
    //
   void setPPmuIHighLimit (csc::SignalID sigID, const double range, const double limit) ;

    // getPPmuIHighLimit()
    // 
    // This function reads current high limit from HW.  
    // 
    // Functional Prototype
    //
    //	getPPmuIHighLimit(csc::SignalID sigID, double &limit)
    //		
    // Argument
    //      sigID: system signal ID
    //		limit: returned current high limit value read from HW. The range to be used is read
    //             from HW. 
    //
    // Return Value
    //		Throw error exception when error occured.
    //
   void getPPmuIHighLimit (csc::SignalID sigID, double &limit) ;
    
    // setPPmuILowLimit()
    // 
    // This function sets current low limit
    // 
    // Functional Prototype
    //
    //	setPPmuILowLimit(csc::SignalID sigID, const double range, const double limit)
    //		
    // Argument
    //      sigID: system siganl ID
    //		range: current range.
    //      limit: current low limit value
    //
    // Return Value
    //		Throw error exception when error occured.
    //
   void setPPmuILowLimit (csc::SignalID sigID, const double range, const double limit) ;

    // getPPmuILowLimit()
    // 
    // This function reads current low limit from HW.  
    // 
    // Functional Prototype
    //
    //	getPPmuILowLimit(csc::SignalID sigID, double &limit)
    //		
    // Argument
    //      sigID: system signal ID
    //		limit: returned current low limit value read from HW. The range to be used is read
    //             from HW. 
    //
    // Return Value
    //		Throw error exception when error occured.
    //
   void getPPmuILowLimit (csc::SignalID sigID, double &limit) ;


    // connectPPmu
    // 
    // Description:
    //      Do all necessary setup for a Pin PMU test..
    // 
    // Functional Prototype
    //      void connectPPmu (csc::SignalID sigID)
    //
    // Argument
    //   Input:
    //      sigID: signal ID
    //
    // Return Value
    //      Throws error exception when error is occured.
    //
    void connectPPmu (csc::SignalID sigID) ;  

    // disconnectPPmu
    // 
    // Description:
    //      disconnect Pin PMU after the test
    // 
    // Functional Prototype
    //      void disconnectPPmu (csc::SignalID sigID)
    //
    // Argument
    //   Input:
    //      sigID: signal ID
    //
    // Return Value
    //      Throws error exception when error is occured.
    //
    void disconnectPPmu (csc::SignalID sigID) ;

    // connectPPmuByPattern
    // 
    // Description:
    //      Establishes necessary  vector controlled connection to Pin PMU circuitry and DUT.
    // 
    // Functional Prototype
    //      void connectPPmuByPattern (csc::SignalID sigID)
    //
    // Argument
    //   Input:
    //      sigID: signal ID
    //
    // Return Value
    //      Throws error exception when error is occured.
    //
    void connectPPmuByPattern (csc::SignalID sigID) ;  

    // getPPmuConnectStatus
    // 
    // Description:
    //    Get Pin PMU connect status on given signal.
    //
    // Functional Prototype
    //    void getPPmuConnectStatus (csc::SignalID sigID, CSCConnectStatus &conStatus)
    //
    // Argument
    //   Input:
    //      sigID:  signal ID.
    //   Output:
    //      conStatus: signal ppmu connection status: DISCONNECT, CONNECT or PATTERN
    //
    // Return Value
    //      Throws error exception when error is occured.
    //
    void getPPmuConnectStatus (csc::SignalID sigID, CSC::DMD::CSCConnectStatus &conStatus) ;

// connectPPmuCalBus
    // 
    // Description:
    //      Connect the PPMU to the Cal Bus FH.
    // 
    // Functional Prototype
    //      void connectPPmuCalBus (csc::SignalID sigID)
    //
    // Argument
    //   Input:
    //      sigID: signal ID
    //
    // Return Value
    //      Throws error exception when error is occured.
    //
    void connectPPmuCalBus (csc::SignalID sigID) ;  

    // disconnectPPmuCalBus
    // 
    // Description:
    //      disconnect Pin PMU from CalBus FH.
    // 
    // Functional Prototype
    //      void disconnectPPmuCalBus (csc::SignalID sigID)
    //
    // Argument
    //   Input:
    //      sigID: signal ID
    //
    // Return Value
    //      Throws error exception when error is occured.
    //
    void disconnectPPmuCalBus (csc::SignalID sigID) ;

    // turnonPPmu
    // 
    // Description:
    //      enable Pin PMU for the test
    // 
    // Functional Prototype
    //          bool turnonPPmu (csc::SignalID sigID, bool clearTightLoop)
    //
    // Argument
    //   Input:
    //      sigID: signal ID
    //
    //      clearTightLoop: Determines whether the PPMU is being turned ON with TightLoop OFF (true) or unchanged (false).
    //                      The PPMU should be turned on with tight Loop OFF (true) for for ForceV and ForceI modes and
    //                      tightLoop unchanged (false) for ForceR modes. Defaulted to false for legacy mode.
    //
    // Return Value
    //		Throw error exception when error occured.
    //
    void turnOnPPmu (csc::SignalID sigID, bool clearTightLoop = false) ;

    // turnOffPPmu
    // 
    // Description:
    //      disable Pin PMU
    // 
    // Functional Prototype
    //          bool turnOffPPmu (csc::SignalID sigID, bool setTightLoop)
    //
    // Argument
    //   Input:
    //      sigID: signal ID
    //
    //      setTightLoop: Determines whether the PPMU is being turned off with TightLoop On (true) or unmodified (false).
    //                    Defaulted to false for legacy mode.
    //
    // Return Value
    //		Throw error exception when error occured.
    void turnOffPPmu (csc::SignalID sigID, bool setTightLoop = false) ;

    // getPPmuStatus
    // 
    // Description:
    //    Get Pin PMU On/Off status on given signal.
    //
    // Functional Prototype
    //    void getPPmuStatus (csc::SignalID sigID, CSCPinPMUStatus &ppmuStatus)
    //
    // Argument
    //   Input:
    //      sigID:  signal ID.
    //   Output:
    //      ppmuStatus: signal ppmu on/off status: PPMU_ON, or PPMU_OFF
    //
    // Return Value
    //    Throw error exception when error occured.
    //
   void getPPmuStatus (csc::SignalID sigID, CSC::DMD::CSCPinPMUStatus& ppmuStatus) ;


    // getPPmuFailStatus
    // 
    // Description:
    //      Get fail status of Pin PMU go - no_go test. Read status of high/low limit 
	//      comparato on given group. Returns "FAIL" if status bit of high or low comparator
	//      is set. Otherwise, returns "PASS". 
    // 
    // Functional Prototype
    //          void getPPmuFailStatus (csc::UINT32 grpNo, CSCControlFlags &failstatus)
    //
    // Argument
    //   Input:
    //      grpNo: group number 
    //      failstatus: returned value indicates pin pmu test pass or fail status.
    //
    // Return Value
    //      true:  pass
    //		false: error
    //
   void getPPmuFailStatus (csc::SignalID sigID, CSC::DMD::CSCControlFlags& failstatus) ;

    
    // getPPmuFailSignals
    // 
    // Description:
    // Get collection of all fail singals on given signal Returned signal ID
    // is elemental signal ID.
    // 
    // Functional Prototype
    // void getPPmuFailSignals (csc::SignalID sigID, 
    //                          std::vector<csc::SignalID>& failSignalList)
    //
    // Argument
    // sigID: given signal ID
    // failSignalList: returned list of fail signals.
    //
    // Return Value
    //		Throw error exception when error occured.
	// 
   void getPPmuFailSignals (csc::SignalID sigID, std::vector<csc::SignalID>& failSignalList ) ;

    // getPPmuFailSites
    // 
    // Description:
    // Get collection of all fail sites on given signal. 
    // 
    // Functional Prototype
    // void getPPmuFailSites (csc::SignalID sigID, std::vector<csc::Site>& failSiteList)
    //
    // Argument
    // sigID: given signal ID
    // failSiteList: returned list of fail site.
    //
    // Return Value
    //		Throw error exception when error occured.
	// 
   void getPPmuFailSites (csc::SignalID sigID, std::vector<csc::Site>& failSiteList ) ;


    // getPPmuFailStatusBySite
    // 
    // Description:
    // Check status of all the channels of given signal on given site. 
    // 
    // Functional Prototype
    // void getPPmuFailStatusBySite (csc::SignalID sigID, 
	//                               csc::Site siteNum, CSCControlFlags &failStatus)
    //
    // Argument
    // sigID: given signal ID
	// siteNum: site number
    // failStatus: returned site fail status.
    //
    // Return Value
    //		Throw error exception when error occured.
	// 
   void getPPmuFailStatusBySite (csc::SignalID sigID, csc::Site siteNum, CSC::DMD::CSCControlFlags& failStatus ) ;

    // getPPmuFailSignalsBySite
    // 
    // Description:
    // Get collection of all fail singals on given signal and given site. 
    // Returned signal ID is elemental signal ID.
    // 
    // Functional Prototype
    // void getPPmuFailSignalsBySite (csc::SignalID sigID, csc::Site siteNum, sigID, 
    //                          std::vector<csc::SignalID>& failSignalList)
    //
    // Argument
    // sigID: given signal ID
    // siteNum: site number
    // failSignalList: returned list of fail signals.
    //
    // Return Value
    //		Throw error exception when error occured.
	// 
   void getPPmuFailSignalsBySite (csc::SignalID sigID, csc::Site siteNum, std::vector<csc::SignalID>& failSignalList ) ;
    
    // convertRawVMeasToPPmuVMeas
    // 
    // Description: 
    // Converts voltage value read from ADC to Pin PMU voltage measurement calibrated result. Returned  
    //  value is the data applied Pin PMU voltage measurement calibration factor.
    //     result = (rawData - Vmid) * ppmuGain + Vmid + ppmuOffset  
    // (# Vcal = (Vreadback -Vmid)* gain_cor + Vmid + offset_cor ) 
    //  where ppmuGain and ppmuOffset are per pin cal factor and stored on Instrument layer software.  
    //
    // Functional Prototype
    // bool convertRawVMeasToPPmuVMeas(csc::SignalID sigID, double rawValue, double range, double &result);
    //
    // Argument
    // sigID:   signal ID
    // brdIndex: Board index
    // chanNum: channel number on the board
    // rawValue: result from ADC measurement.
    // range:    voltage range
    // result: return calibrated pin pmu voltage measured result.
    //
    // Return Value
    //		Throw error exception when error occured.
	// 
   void convertRawVMeasToPPmuVMeas(csc::SignalID sigID, const double rawVMeas, const double range, double& result) ;
    

   void convertRawVMeasToPPmuVMeas(csc::SignalID sigID, const double rawVMeas, const double range, csc::UINT32 siteNum, double& result) ;

   void convertRawVMeasToPPmuVMeas( int brdIndex, csc::Channel chanNum, const double rawVMeas, const double range, double& result) ;
    // convertRawIMeasToPPmuIMeas
    // 
    // Description: 
    // Converts voltage value read from ADC to Pin PMU current measurement result. 
    //
    // Functional Prototype
    // bool convertRawIMeasToPPmuIMeas(csc::SignalID sigID, double rawValue, double range, double &result);
    //
    // Argument
    // sigID:   signal ID
    // brdIndex: Board index
    // chanNum: channel number on the board
    // rawValue: result from ADC measurement.
    // range:    current range
    // result: return pin pmu current measured result.
    //
    // Return Value
    //		Throw error exception when error occured.
	// 
    // Note: for now, no cal factor applied on returned result.
    //
   void convertRawIMeasToPPmuIMeas(csc::SignalID sigID, const double rawVMeas, const double range, const double forceVoltage, double& result) ;

   void convertRawIMeasToPPmuIMeas(int brdIndex, csc::Channel chanNum, const double rawVMeas, const double range, const double forceVoltage, double& result) ;

    /////////////////////////////////////////////////////////////////
    //   ADC Measuremnt APIs
    //
    /////////////////////////////////////////////////////////////////
    
    // setupADC
    //
    // Description:
    //    Setup ADCs behavior parameters for DPIN96
    //
    // Functional Prototype
    //    void setupADC (csc::SignalID sigID, csc::UINT32 nSamples, double fDelay, 
    //						bool bAverage, double fConversionTime = 0x7f);
    //
    // Argument
    //    Input:
    //      sigID	        signal ID
    //      nSamples:	measurement samples count ( min val - 1, max val - 1024 for average measurements
    //							and 256 for samples measurements )
    //      fDelay:		time delay between samples ( seconds )
    //      bAverage:	true if average measurement will be performed
    //      fConversionTime:	conversion wait time ( seconds, min val - 1.28e-6 s, max val - 655.36e-6 s )
    //
    // Return Type
    //    none
    //
    void setupADC (csc::SignalID sigID, csc::UINT32 nSamples, double fDelay, 
    					bool bAverage, double fConversionTime = 1.28e-6);
   
    // setupADC
    //
    // Description:
    //    Setup ADCs behavior parameters for DPIN96
    //
    // Functional Prototype
    //    void setupADC ( int brdIndex, csc::UINT32 nSamples, double fDelay, 
    //						bool bAverage, double fConversionTime = 0x7f);
    //
    // Argument
    //    Input:
    //      brdIndex	        board index
    //      nSiteCount		parameter for setQualifySite() method
    //      setSiteBit		parameter for setQualifySite() method
    //      nSamples:	measurement samples count ( min val - 1, max val - 1024 for average measurements
    //							and 256 for samples measurements )
    //      fDelay:		time delay between samples ( seconds )
    //      bAverage:	true if average measurement will be performed
    //      fConversionTime:	conversion wait time ( seconds, min val - 1.28e-6 s, max val - 655.36e-6 s )
    //
    // Return Type
    //    none
    //
    void setupADC ( int brdIndex, int nSiteCount, csc::UINT32 *setSiteBit, csc::UINT32 nSamples, double fDelay, 
    					bool bAverage, double fConversionTime = 1.28e-6);
   
    // setupADCMultiChannel
    //
    // Description:
    //    Setup ADCs behavior parameters for DPIN96 prior to triggering the Firmware to cycle through all the pins
	//     note: there is a separate method for writing to the VP_MAP_RAMx to select which channels to measure
    //
    // Functional Prototype
    //    void setupADC ( int brdIndex, csc::UINT32 nSamples, double fDelay, 
    //						bool bAverage, double fConversionTime = 0x7f);
    //
    // Argument
    //    Input:
    //      brdIndex	        board index
    //      nSiteCount		parameter for setQualifySite() method
    //      setSiteBit		parameter for setQualifySite() method
    //      nSamples:	measurement samples count ( min val - 1, max val - 1024 for average measurements
    //							and 256 for samples measurements )
    //      fDelay:		time delay between samples ( seconds )
    //      bAverage:	true if average measurement will be performed
    //      fConversionTime:	conversion wait time ( seconds, min val - 1.28e-6 s, max val - 655.36e-6 s )
    //
    // Return Type
    //    none
    //
    void setupADCMultiChannel ( int brdIndex, csc::UINT32 nSamples, double fDelay, bool bAverage, double fConversionTime = 1.28e-6);
   
    // getFIFOCount
    //
    // Description:
    //    Get count of samples stored in the FIFO. 
    //
    // Functional Prototype
    //    csc::UINT32 getFIFOCount (csc::SignalID sigID );
    //
    // Argument
    //    Input:
    //      sigID	signal ID. Only first channel will be affected.
    //
    // Return Type
    //    Stored samples count
    //
    csc::UINT32 getFIFOCount (csc::SignalID sigID );
   
    // clearMeasurements
    //
    // Description:
    //    Reset ADC and clear FIFO 
    //
    // Functional Prototype
    //    void clearMeasurements (csc::SignalID sigID );
    //
    // Argument
    //    Input:
    //      sigID	signal ID.
    //
    // Return Type
    //    none
    //
    void clearMeasurements (csc::SignalID sigID );
   
    // connectADC
    // 
    // Description: 
    //    Close corresponding relays for ADC measurement  on given signal ID. 
    //    It will add necessary delay (software delay) after closing the relays. This API is to support user API connect(). 
    //    It will return error status if given signal group are crossed multiple boards. 
    //
    //  
    // Functional Prototype
    //    void connectADC (csc::UINT32 sigID);
    //
    // Argument
    //    Input:
    //        sigID:  signal ID number 
    //
    // Return Type
    //    Throw error exception when error occured.
    // 
    // Note: 
    // 1) Information from Ted, after connecting to ADC, must wait 10 us before starting
    //    do ADC conversion.
    //
    // 2) Sequence to close relays:
    //    a) DPIN96 board, Close ADC_RELAY, bit 4, Monitor_to_ADCin
    //    b) DPIN96 board, Close PMU_RELAY, corresponding bits upon channel numbers associated 
    //       with given signal ID. Here, set one bit is to close all 16 channels. 
    //    c) On Planet ATE, Central Registers -- Moniter(Addr 0x70), set bit 2(Sel_Mon) upon the channel number.
    //                                           (chan0 or chan1); 
    //    d) On Planet ATE, Central Registers -- Monitor (addr 0x70), bit 0(Mon_OE) = 1
    //                            
    //    e) wait 10 uS
    //
   void connectADC (csc::UINT32 sigID) ;
   void connectMultipleADC (csc::UINT32 sigID) ;

    // connectMultipleADC
    //
    // Description:
    //    Performs the same as connectMultipleADC, but with delay after all connections.
    //    Call disconnectMultipleADC (std::map<int, csc::Channel> &disconnectFromAdcMap) for dissconnect ADCs properly
    //
    // Functional Prototype
    //    void connectMultipleADC (std::map<int, csc::Channel> &connectToAdcMap);
    //
    // Argument
    //    Input:
    //      connectToAdcMap        BoardIndex - channel  pairs, which should be connected
    //
    // Return Type
    //    void
    //
    // Note:
    //    This method realized for parallel measurements on two and more DPIN96 boards
    //
    void connectMultipleADC (std::map<int, csc::Channel> &connectToAdcMap) ;
	
    // connectADCMultiChannel
    //
    // Description:
    //    Writes the correct bit field to A_IC_VP_MAP_RAM, A_IC_VP_MAP_RAM1, A_IC_VP_MAP_RAM2, A_IC_VP_MAP_RAM3
	//     which matches the channels to be included in the next measurement cycle.
    //
    // Functional Prototype
    //    void connectADCMultiChannel (std::map<int, csc::Channel> &connectToAdcMap);
    //
    // Argument
    //    Input:
    //      connectToAdcMap        BoardIndex - channel  pairs, which should be connected
    //
    // Return Type
    //    void
    //
    // Note:
    //    This method realized for parallel measurements on two and more DPIN96 boards
    //
    void connectADCMultiChannel ( int nBoard, int VPMaddress ) ;
	void connectADCMultiChannel ( int nBoard, std::map<int, double*> &instanceValue, std::map<int, int> &instanceNchannel);
	
    // disconnectADC
    // 
    // Description: 
    //    Open corresponding relays after an ADC measurement is complete on given signal ID. 
    //    This API is to support user API disconnect(). 
    //
    //
    // Functional Prototype
    //    void disconnectADC (csc::UINT32 sigID);
    //
    // Argument
    //    Input:
    //        sigID:  signal ID number 
    //
    // Return Type
    //    Throw error exception when error occured.
    // 
    // Note: 
    // Sequence to open relays:
    // 1) On Planet ATE, Central Registers -- Monitor (addr 0x70), bit 0(Mon_OE) = 0
    // 2) DPIN96 board, set ADC_RELAY, bit 4, Monitor_to_ADCin, to zero
    // 3) DPIN96 board, set PMU_RELAY, corresponding bits to zero upon channel numbers associated 
    //       with given signal ID. Here, set one bit to zero is to open all 16 channels.
    //
   void disconnectADC (csc::UINT32 sigID) ;
   void disconnectMultipleADC (csc::UINT32 sigID) ;

    // connectMultipleADC
    //
    // Description:
    //    Call after connectMultipleADC (std::map<int, csc::Channel> &connectToAdcMap) for dissconnect ADCs properly
    //
    // Functional Prototype
    //    void disconnectMultipleADC (std::map<int, csc::Channel> &disconnectFromAdcMap) ;
    //
    // Argument
    //    Input:
    //      disconnectFromAdcMap        BoardIndex - channel  pairs, which should be disconnected
    //
    // Return Type
    //    void
    //
    // Note:
    //    This method realized for parallel measurements on two and more DPIN96 boards
    //
    void disconnectMultipleADC (std::map<int, csc::Channel> &disconnectFromAdcMap) ;
	
    // startADCConversion
    //
    // Description: 
    //    Start the ADC conversion. It will return error status if channels mapped to given signal ID are crossed 
    //    multiple boards. i.e. all the channels associated with given signal ID must be on one board.
    //    Sequence to trigger ADC conversion:
    //    1) Write '1' to ADC register, bit 0
    //    2) wait until PE_CTRL, bit 0 (Busy) clear.
    //
    // Functional Prototype
    //    void startADCConversion();
    //
    // Argument
    //
    // Return Type
    //    Throw error exception when error occured.
    //
    // Dummy signal ID passing here since this function on
    // CInstrumentType class requires parameter "signal ID" to handle
    // DPIN96. It is not used on this function.            
   void startADCConversion(csc::UINT32 sigID) ;
   void startADCConversion() ;

    // startMultipleADCConversion
    //
    // Description:
    //    Call after connectMultipleADC (std::map<int, csc::Channel> &connectToAdcMap) for starting conversion on multiple ADCs
    //
    // Functional Prototype
    //    void startMultipleADCConversion (std::map<int, csc::Channel> &startAdcMap) ;
    //
    // Argument
    //    Input:
    //      startAdcMap        BoardIndex - channel  pairs, for which conversion would be started
    //
    // Return Type
    //    void
    //
    // Note:
    //    This method realized for parallel measurements on two and more DPIN96 boards
    //
    void startMultipleADCConversion (std::map<int, csc::Channel> &startAdcMap) ;
    
    // startADCMultiChannel
    //
    // Description:
    //    Call after connectADCMultiChannel (std::map<int, csc::Channel> &connectToAdcMap) for starting conversion on multiple ADCs
    //
    // Functional Prototype
    //    void startMultipleADCConversion (std::map<int, csc::Channel> &startAdcMap) ;
    //
    // Argument
    //    Input:
    //      startAdcMap        BoardIndex - channel  pairs, for which conversion would be started
    //
    // Return Type
    //    void
    //
    // Note:
    //    This method realized for parallel measurements on two and more DPIN96 boards
    //
	void startADCMultiChannel (int nBoard, int method) ;
    
    // getADCMeasResult
    //
    // Description: 
    //   Read back ADC measurement calibrated result.  Returned  
    //  value is the data read from ADC data register applied calibration factor.
    //     result = (Vadc_readback  - Vmid)* adcGain + Vmid + adcOffset  
    // (# Vcal = (Vreadback -Vmid)* gain_cor + Vmid + offset_cor ) 
    //  where adcGain and adcOffset are stored on Instrument layer software.
    //  It is caller's responsibility to convert this data to corresponding measured voltage or current value upon the 
    //  range setup.
    //
    // Functional Prototype
    //    void getADCMeasResult(double &result);
    //
    // Argument
    //    Output:
    //        result: return calibrated ADC data.
    //
    // Return Type
    //    Throw error exception when error occured.
    //	
    // Dummy signal ID passing here since this function on
    // CInstrumentType class requires parameter "signal ID" to handle
    // DPIN96. It is not used on this function.            
   void getADCMeasResult(csc::UINT32 sigID, double &result) ;
   void getADCMeasResult(double &result) ;
   void getADCMeasResult(csc::UINT32 sigID, std::vector< double > &result) ;
   void getADCMeasResult( std::vector< double > &result) ;
   
    // getMultipleADCMeasResult
    //
    // Description: 
    //   Read back ADC measurement calibrated result from different boards in parallel mode.
    //
    // Functional Prototype
    //    void getMultipleADCMeasResult( std::map<int, double * > &aBoardVal );
    //
    // Argument
    //    aBoardVal	map of board indices and returned values
    //
    // Return Type
    //    void
    //	
   void getMultipleADCMeasResult( std::map<int, double * > &aBoardVal );
    
    // getMultipleADCMeasResult
    //
    // Description: 
    //   Read back ADC measurement calibrated results from different boards in parallel mode.
    //
    // Functional Prototype
    //    void getMultipleADCMeasResult( std::map<int, std::vector< double > * > &aBoardVal );
    //
    // Argument
    //    aBoardVal	map of board indices and returned values
    //
    // Return Type
    //    void
    //	
   void getMultipleADCMeasResult( std::map<int, std::vector< double > * > &aBoardVal );
    
    // getADCConnectStatus
    // 
    // Description: 
    // Read back connection status of given pin to dpin brd ADC.
    //  
    // Functional Prototype
    // void getADCConnectStatus(csc::SignalID sigID, CSCConnectStatus &conStatus);
    //
    // Argument
    // sigID:  signal ID number 
    // conStatus: connection status. Either CONNECT or DISCONNECT
    //
    // Return Type
    //    Throw error exception when error occured.
    //

   void getADCMeasMultiChannel( int board, std::map< int, double* > &instanceValue );
   
   void getADCConnectStatus (csc::SignalID sigID, CSC::DMD::CSCConnectStatus &conStatus) ;


    // setADCDelay
    // 
    // Description: 
    // To set delay time before trigger ADC to start the conversion. 
    // Note: this delay is stored in software. The default value is zero. 
    //  
    // Functional Prototype
    // void setADCDelay (const double delay) ;
    //
    // Argument
    // delay: delay time to set 
    //
    // Return Type
    //    Throw error exception when error occured.
    //     
   void setADCDelay (const double delay);

    // getADCDelay
    // 
    // Description: 
    // To read back ADC delay time that set via setADCDelay(). 
    // Note: this is the software delay. 
    //  
    // Functional Prototype
    // void getADCDelay (double& delay) ;
    //
    // Argument
    // delay: return ADC delay time. 
    //
    // Return Type
    //    Throw error exception when error occured.
    //     
   void getADCDelay (double& delay);

   //   temporary function to pass sequencer instruction buffer
   //   into services and then each instrument will deal with these 
   //   instructions with its specific methods
   //virtual void addSeqBuffer(const csc::ResID resID, const csc::VecMemAddr startAddr, char* pBuffer, csc::UINT32 uiBufSize);

   //   temporary function to retrieve sequencer instruction buffers
   //   WARNING! do not change the returned list
   //virtual void getSeqBuffers(const csc::ResID resID, std::map<csc::VecMemAddr, BufSizePair*>& mapBuffers);

   //   temporary function to modify sequencer instruction buffers
   //virtual void modifySeqBuffer(const csc::ResID resID, const csc::VecMemAddr startAddr, char* pBuffer, csc::UINT32 uiBufSize);

   //   temporary function to remove all sequencer instruction buffers
   //virtual void clearSeqBuffers();

   // -------------------------------------------------------------------
   // NAME
   //
   //      setCaptureMode
   //
   // SYNOPSIS
   //       
   //      bool setCaptureMode(const CSCCaptureMode)
   // 
   // RETURN VALUE
   //
   //     bool
   //
   // ARGUMENTS
   //
   //    an enumerated capture condition
   // 
   // DESCRIPTIONS:
   //    
   //       This method sets the capture mode
   //
   // -------------------------------------------------------------------
   virtual bool setCaptureMode(const CSC::DMD::CSCCaptureMode mode);

   // -------------------------------------------------------------------
   // NAME
   //
   //     getCaptureMode
   //
   // SYNOPSIS
   //       
   //     bool getCaptureMode(CSCCaptureMode &mode)
   // 
   // RETURN VALUE
   //
   //     bool
   //
   // ARGUMENTS
   //
   //     an capture mode reference 
   // 
   // DESCRIPTIONS:
   //    
   //     This method gets the capture mode
   //
   // -------------------------------------------------------------------
   virtual bool getCaptureMode(CSC::DMD::CSCCaptureMode &mode);


   void getTsetFset(csc::VecMemAddr starrAddr, csc::VecMemAddr endAddr,
                    std::set<std::pair<csc::UINT32, csc::UINT32> >& setTsetFset);

   void readVectorDataBySite( const csc::UINT32 siteNum, const csc::UINT32 startAddr, 
                              const csc::UINT32 size, CSCCP_DrvDataCol *pDrvData,
                              csc::SignalID sigID );

   void getWaveSchemeBySite(  const csc::UINT32 siteNum, 
			      const csc::CycleCount startCyc, 
			      const csc::CycleCount cycCnt, 
			      const csc::VecMemAddr startVecAddr,
			      const csc::VecMemAddr vecCnt,
			      std::vector<csc::SignalID> &vecSigID,
			      CSCWaveSchemePerSite *&pSchemePerSite );
   
   void enableCaptureSegments(const std::vector<csc::VecMemAddr> &startAddrList, 
                              const std::vector<csc::VecMemAddr> &endAddrList,
                              csc::SignalID &signalID, CSC::DMD::CSCDCMMode &dcmScrmableMode );

   void enableCaptureSegments(const std::vector<csc::VecMemAddr> &startAddrList, 
                              const std::vector<csc::VecMemAddr> &endAddrList,
                              csc::SignalID &signalID,
                              const std::vector<CSC::DMD::CSCCaptureMode> &captureModeList,
                              const std::vector<CSC::DMD::CSCMatchCaptureMode> &captureMatchCycleList);

   void enableCaptureSegments(const std::vector<csc::VecMemAddr> &startAddrList, 
                              const std::vector<csc::VecMemAddr> &endAddrList,
                              const std::vector<csc::ResID>      &resIDList,
                              const std::vector<CSC::DMD::CSCCaptureMode> &captureModeList,
                              const std::vector<CSC::DMD::CSCMatchCaptureMode> &captureMatchCycleList );

   void enableCaptureSegments(const std::vector<csc::VecMemAddr> &startAddrList, 
                              const std::vector<csc::VecMemAddr> &endAddrList,
                              const std::vector<CSC::DMD::CSCCaptureMode> &captureModeList,
                              const std::vector<CSC::DMD::CSCMatchCaptureMode> &captureMatchCycleList);

   void enableCaptureSegments(const std::vector<csc::VecMemAddr> &startAddrList, 
                              const std::vector<csc::VecMemAddr> &endAddrList);

   void enableCaptureSegments(const std::vector<csc::VecMemAddr> &addrList);


   void disableCaptureSegments(const std::vector<csc::VecMemAddr> &startAddrList, 
                               const std::vector<csc::VecMemAddr> &endAddrList,
                               csc::SignalID &signalID,
                               const std::vector<CSC::DMD::CSCCaptureMode> &captureModeList,
                               const std::vector<CSC::DMD::CSCMatchCaptureMode> &captureMatchCycleList);

   void disableCaptureSegments(const std::vector<csc::VecMemAddr> &startAddrList, 
                               const std::vector<csc::VecMemAddr> &endAddrList,
                               const std::vector<csc::ResID>      &resIDList,
                               const std::vector<CSC::DMD::CSCCaptureMode> &captureModeList,
                               const std::vector<CSC::DMD::CSCMatchCaptureMode> &captureMatchCycleList );


   void disableCaptureSegments(const std::vector<csc::VecMemAddr> &startAddrList, 
                               const std::vector<csc::VecMemAddr> &endAddrList,
                               const std::vector<CSC::DMD::CSCCaptureMode> &captureModeList,
                               const std::vector<CSC::DMD::CSCMatchCaptureMode> &captureMatchCycleList);

   void disableCaptureSegments(const std::vector<csc::VecMemAddr> &startAddrList, 
                               const std::vector<csc::VecMemAddr> &endAddrList);

   void disableCaptureSegments(const std::vector<csc::VecMemAddr> &addrList);


   void setCaptureStorePtr(csc::VecMemAddr vecAddr );
   csc::VecMemAddr getCaptureStorePtr();

   csc::UINT32 getCaptureCycleCount();
   csc::UINT32 getCaptureCycleCount(csc::SignalID sigID);

   csc::UINT32 getFailedCycleCount(csc::SignalID sigID);
   csc::UINT32 getCapturedCycleCount_DC(csc::SignalID sigID);
   csc::UINT32 getCapturedCycleCount_TOTAL(csc::SignalID sigID);
   csc::UINT32 getCapturedCycleCount_TOTAL_BySite(const csc::UINT32 siteNum, csc::SignalID sigID);


   void getCaptureDataBySite( const csc::UINT32 siteNum,
			      const csc::UINT32 startAddr, 
                              const csc::UINT32 size,
			      csc::UINT32 *pData,
			      const csc::SignalID sigID,
			      const CSC::DMD::CSCDCMMode dcmMode,
			      const CSC::Services::DCMFilterMode filterMode,
			      const CSC::Services::DCMRecordSize recSize,
			      const csc::UINT32 scrambleBitCount_Row,
			      const csc::UINT32 scrambleBitCount_Column,
			      const csc::UINT32 scrambleBitCount_IO
			      );

	void getDESCaptureDataBySite( const csc::UINT32 siteNum,
			      const csc::UINT32 startAddr, 
                  const csc::UINT32 size,
			      csc::UINT32 *pData,
			      const csc::SignalID sigID,
			      const CSC::DMD::CSCDCMMode dcmMode,
			      const CSC::Services::DCMFilterMode filterMode,
			      const CSC::Services::DCMRecordSize recSize,
				  const csc::ResID resID, 
				  std::vector<csc::Channel> &vecChannel, 
				  std::vector<csc::UINT32> &vecDESNum 
			      );

   void getFCMDataBySite( const csc::UINT32 siteNum,
			  std::vector<csc::SignalID> &vecElemSigID,
			  CSCDF_FailDataCol *&pFailDataCol );


   void getCaptureData_96bit_BySite(  const csc::UINT32 siteNum ,
				      const csc::UINT32 startAddr,
				      const csc::UINT32 vecCount,
				      csc::SignalID signalID, 
				      csc::UINT32 *pData );
   
   void getActualWaveSchemeBySite( const csc::UINT32 siteNum,
				   csc::VecMemAddr startAddr, 
				   csc::VecMemAddr vecCount, 
				   std::vector<csc::SignalID> &vecElementalSigID,      
				   std::vector<double> &vecLevels,
				   double deltaTime,
				   csc::UINT32 nSample,
				   csc::CycleCount startCyc,
				   csc::CycleCount cycSize,
				   CSCWaveSchemePerSite *&pSchemePerSite );

   // getPeriodByVecMem()
   // [in]  cycOffset
   // [in]  vecCycMemAddr
   // [out] pSchemePerSite
   //
   void getPeriodByVecMem( csc::CycleCount cycOffset, 
			   std::vector<csc::VecMemAddr> &vecCycMemAddr,
			   CSCWaveSchemePerSite *&pSchemePerSite );

     
   
   
public:

   static const csc::UINT32 m_iMaxTotalSlot = csc::KMAX_CHASSIS * csc::KMAX_SLOT;

   static const csc::UINT32 m_historyRAMDepth = 64;

   // TMS support
   virtual void tmsSignalClear(csc::SignalID sigID);
   virtual void tmsSetStartSignal(csc::SignalID sigID, csc::SignalID startSigID);
   virtual csc::SignalID tmsGetStartSignal(csc::SignalID sigID);
   virtual void tmsSetStopSignal(csc::SignalID sigID, csc::SignalID startSigID);
   virtual csc::SignalID tmsGetStopSignal(csc::SignalID sigID);
   virtual void tmsFcTrigger(csc::SignalID sigID);
   virtual csc::UINT32 tmsFcGetStatus(csc::SignalID sigID);
   virtual double tmsFcGetMeasData(csc::SignalID sigID);
   virtual double tmsFcGetMeasPeriod(csc::SignalID sigID);
   virtual void tmsFcSetMeasPeriod(csc::SignalID sigID, const double period);
   virtual void tmsIcTrigger(csc::SignalID sigID);
   virtual csc::UINT32 tmsIcGetStatus(csc::SignalID sigID);
   virtual double tmsIcGetMeasData(csc::SignalID sigID);
   virtual void tmsIcSetStartSlope(csc::SignalID sigID, CSC::DMD::CSCPolarity polarity);
   virtual void tmsIcSetStopSlope(csc::SignalID sigID, CSC::DMD::CSCPolarity ploarity);
   virtual CSC::DMD::CSCPolarity tmsIcGetStartSlope(csc::SignalID sigID);
   virtual CSC::DMD::CSCPolarity tmsIcGetStopSlope(csc::SignalID sigID);

   virtual void setJTC( std::vector<csc::UINT32>& vecJTC, std::vector<csc::VecMemAddr> &vecAddr );
   // APG
   virtual void loadAPGCounterGroups( CSCAPGCounterGroupBlockBase &apgCounterGrpBlk );
   virtual void loadAPGMiscCounters( CSCAPGMiscCountersGroupBase &miscCounter );
   virtual void loadAPGAddrOutputTGInputMux( csc::SignalID sigID, csc::UINT32 mux,
                                             csc::UINT32 regValue );
   virtual void loadAPGTopoOutputTGInputMux( csc::SignalID sigID, csc::UINT32 mux,
                                             csc::UINT32 regValue );

   virtual void loadAPGDataGenInMuxes( CSCAPGDataGenInMuxGroupBase &apgInMuxGroupBase );

   virtual void loadAPGDataSetRAM( CSCAPGDataGenRamBlockBase &apgGenRamBlockBase );

   virtual void loadAPGScramTopoInMuxes(CSCAPGScramTopoInMuxGroupBase& scramTopoMuxes);

   virtual void loadAPGScrambleRam(CSCAPGScrambleRamGroupBase& scramRam);

   virtual void loadAPGTopoRAM(CSCAPGTopoRamGroupBase& topoRam);


   virtual void loadHistControl(CSC::DMD::CSCCaptureMode mode,csc::UINT32 stopCounter,
                        std::vector< CSC::DMD::CSCHistArm>&arm_en,std::vector<unsigned long long>&arm_val,
                        std::vector< CSC::DMD::CSCHistTrig>&trig_en,std::vector<unsigned long long>&trig_val);


  
  //PG Communication RAM access methods
  virtual void clearCommRAM(csc::SignalID sigID);

  virtual unsigned long long getCommRAMEntry(csc::SignalID sigID,
                                             const csc::UINT32 address);

  virtual void clearCommRAM(csc::SignalID sigID,
                            const csc::UINT32 address);

  virtual void readTGHistRAM(const csc::SignalID sigID, const std::string& sigName,
                             std::vector<std::string>& sigList, std::vector<csc::UINT32>& fCntAList,
                             std::vector<csc::UINT32>& fCntBList, std::vector<csc::UINT32>& tgData);

  virtual void readTGHistRamBySite(csc::UINT32 siteNumber,const csc::SignalID sigID, const std::string& sigName,
                                  std::vector<std::string>& sigNameList, std::vector<csc::UINT32>& fCntAList,
                                  std::vector<csc::UINT32>& fCntBList, std::vector<csc::UINT32>& tgData);

   //-------------------------------------------------------------------
   //
   // routeEvents routes event lines to event resources on a particular board.
   //
   // [in]  csc::Slot       slot - Instrument slot
   // [in]  const set<const CSCEvent, csc::RouteID, CSCEvent>&  mapEvents - map events to their route IDs
   // [in]  const set<UINT32>&  setEventLines - set of available event lines
   //
   // [out] multimap<UINT32, const CSCEvent*>&   mapConnections - map event lines to events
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

  virtual void loadIdleBuf(char* pIdleBuf);

  virtual csc::VecMemAddr getValidScanAddress(csc::VecMemAddr uiAddr);
  
   //-------------------------------------------------------------------
   //
   // 
   //
   // [in]  
   // [in]  
   //
   // return void  
   //-------------------------------------------------------------------
   //
  void getAllAcTgEdgeTypes ( const csc::SignalID sigID,
			     std::vector<int>&   allTgEdgeTypes );

   //-------------------------------------------------------------------
   //
   // 
   //
   // [in]  
   // [in]  
   //
   // return void  
   //-------------------------------------------------------------------
   //
  void setAcCalibratedState ( const csc::SignalID sigID,
			      bool                calibratedState );

   //-------------------------------------------------------------------
   //
   // 
   //
   // [in]  
   // [in]  
   //
   // return void  
   //-------------------------------------------------------------------
   //
  void setAcCalRevLevel ( const csc::SignalID sigID,
			  unsigned int        majorRev,
			  unsigned int        minorRev);


   //-------------------------------------------------------------------
   //
   // 
   //
   // [in]  
   // [in]  
   //
   // return void  
   //-------------------------------------------------------------------
   //
  void getAcCalRevLevel ( const csc::SignalID sigID,
			  unsigned int&       majorRev,
			  unsigned int&       minorRev);

   //-------------------------------------------------------------------
   //
   // 
   //
   // [in]  
   // [in]  
   //
   // return void  
   //-------------------------------------------------------------------
   //
  void getAcCalibratedState ( const csc::SignalID sigID,
			      bool&               calibratedState );
    
   //-------------------------------------------------------------------
   //
   // 
   //
   // [in]  
   // [in]  
   //
   // return void  
   //-------------------------------------------------------------------
   //
  void setAcCalibrationDate ( const csc::SignalID sigID,
			      const time_t&       date );

   //-------------------------------------------------------------------
   //
   // 
   //
   // [in]  
   // [in]  
   //
   // return void  
   //-------------------------------------------------------------------
   //
  void getAcCalibrationDate ( const csc::SignalID sigID,
			      time_t&             date );
    
  //-------------------------------------------------------------------
  //
  void setAcCalVenusType ( const csc::SignalID sigID,
			   unsigned int venusType );

  //-------------------------------------------------------------------
  //
  void getAcCalVenusType ( const csc::SignalID sigID,
			   unsigned int& venusType );


  //-------------------------------------------------------------------
  //
  void setAcCalTimeScale ( const csc::SignalID sigID,
			   double timeScale );

  //-------------------------------------------------------------------
  //
  void getAcCalTimeScale ( const csc::SignalID sigID,
			   double& timeScale );


   //-------------------------------------------------------------------
   //
   // 
   //
   // [in]  
   // [in]  
   //
   // return void  
   //-------------------------------------------------------------------
   //
  void setAcCalibrationData ( const csc::SignalID                             sigID,
			      const std::string&                              edgeType,
			      const std::vector< std::vector<unsigned int> >& calValues);

   //-------------------------------------------------------------------
   //
   // 
   //
   // [in]  
   // [in]  
   //
   // return void  
   //-------------------------------------------------------------------
   //
  void getAcCalibrationData ( const csc::SignalID                       sigID,
			      const std::string&                        edgeType,
			      std::vector< std::vector<unsigned int> >& calValues);

   //-------------------------------------------------------------------
   //
   // 
   //
   //
   // return void  
   //-------------------------------------------------------------------
   //
  void saveAcCalibrationData ( const csc::SignalID sigID );
  
  CSCDPIN96CardImp* getDpin96CardImp(csc::SignalID sigID ) ;

  CSCDPIN96CardImp* getDpin96CardImpBySlot(csc::UINT32 slot );

    CSCDPIN96CardImp* getDPIN96CardImpByRes(csc::ResID uiResID)
   {
        return m_pDPIN96CardImpArrayPtr[getSlot(uiResID)];
   }
  void setAcCalTypeLegacyCommonNode  ( const csc::SignalID sigID );

  const std::string& getAcCalSerialNum ( const csc::SignalID sigID );


  void setVmcLoadAddress( csc::SignalID sigID, 
			  unsigned int  vmcStartAddress );


  CSCDPIN96CardImp* getFirstMasterDpinCard ( ) {
      return m_arrDPIN96MasterCard.size ( ) != 0 ? m_arrDPIN96MasterCard[ 0 ] : 0;
  }

  csc::UINT32 getOmniCycleCount();
  csc::UINT32 getTotalCycleCount();
  csc::UINT32 getInhibitCycleCount();
  void validateFPGAVersions();
  virtual bool isResourceInActiveSegment( const csc::ResID resId );
  virtual bool hasScanOnThisSegmentChanged( const int ScanSetup, std::set<int> & lastLoaded  );
  virtual void setLastLoadedScanSetup( int lastLoaded );
  

  void initBurstResultReaderMT(const csc::SignalID sigID, ThreadTable&); // Thread Reader which supports Burst Result methods.
  void getBurstResultMT(const csc::SignalID sigID, LTXC::Cosmos::BitMask & failSites); //  get Burst Result for all Active Sites (used by MT)

  // NOT used by MT
  void getBurstResult(const csc::SignalID sigID, LTXC::Cosmos::BitMask & failSites); 

  void setUseLegacyScanDspBits(bool flag)	{ m_useLegacyScanDspBits = flag; }

  void dumpVMC_CGEN();
  friend class CSCInstrumentManager;
private:   // 
    // Get instrument board index by given resource id.    
   bool getBrdIndexByResID(csc::ResID resID, int &brdIndex);

    // Get instrument resource id by given board index.    
   csc::ResID getResIDByBrdIndex(int brdIndex, csc::InstrumentVersion version);

    // validateIRange
    // 
    // Purpose: Check valid current range 
    //          Valid current range must be one of 2uA, 8uA, 32uA, 128uA,
    //          512uA, 2mA, 8mA, and 32mA.		
    //
    // Function Prototype:
    // bool validateIRange(double rangeval);
    //
    // Argument
    //		rangeval:   range value
    //   
    // Return Value
    //		true:  pass
    //      false: error
    // 
   bool validateIRange(double rangeval);

    // validateVRange
    // 
    // Purpose: Check valid voltage range.  
    //          Valid current range must be 8v or 16 v. 		
    //
    // Function Prototype:
    // bool validateVRange(double rangeval);
    //
    // Argument
    //		rangeval:   range value
    //   
    // Return Value
    //		true:  pass
    //      false: error
    // 
   bool validateVRange(double rangeval, pate::VRangeSelect &rngEnum);

    // validateVoltValue
    // 
    // Purpose: Check valid voltage value upon given range.  
    //
    // Function Prototype:
    // bool validateVoltValue(double voltage, pate::VRangeSelect rngEnum,
    //                        double &minValue, double &maxValue);
    //
    // Argument
    // voltage: voltage value
    // rngEnum: voltage range in enum definition
    // minValue: return minimum value of given range.
    // maxValue: return maximum value of given range.
    //   
    // Return Value
    //		true:  pass
    //      false: error
    // 
   bool validateVoltValue(double voltage, 
                           pate::VRangeSelect rngEnum,
                           double &minValue,
                           double &maxValue);

   bool validate_PE_VenusVersion();

   // Reads Timing attributes of the vector at given VMem address.
   // If parameter is NULL, it is not read.
   // For DPIN96 these values are read from DRAM.
   virtual void readVectorTimingAttr(const csc::VecMemAddr addr, csc::UINT32& ulFSet, csc::UINT32& ulTSet);

   // Writes Timing attributes of the vector at given VMem address 
   // If parameter is NULL, it is not changed.
   // For DPIN96 these values are written into DRAM.
   virtual void writeVectorTimingAttr(const csc::VecMemAddr addr, csc::UINT32* pFSet, csc::UINT32* pTSet);

   // Reads vector data from given VMem address
   virtual void readVectorData(const csc::VecMemAddr addr, 
    const std::vector<csc::SignalID>& arrSigID,
    std::vector<csc::UINT32>& bits);

   virtual void readScanVectorData(const csc::VecMemAddr addr,
    csc::UINT32 offset, csc::UINT32 length, csc::SignalID sigID,
    std::vector<csc::UINT32>& bits);

   virtual void writeScanVectorData(const csc::VecMemAddr addr,
	csc::UINT32 offset, csc::SignalID sigID, const std::vector<csc::UINT32>&
	bits, bool bQualifiedSitesOnly);

   virtual void dumpScanVectorData(const csc::VecMemAddr startAddr, 
     csc::UINT32 numAddresses, csc::SignalID sigID);

  virtual void readDSMVectorData(const csc::ResID resID, const csc::Channel channel, const csc::VecMemAddr addr, 
       const csc::UINT32 scanBus, const csc::UINT32 offset, const csc::UINT32 scanMode,
       const csc::CycleCount size, std::vector<csc::UINT32>& bits);

  virtual void writeDSMVectorData(const csc::ResID resID, const csc::Channel channel, const csc::VecMemAddr addr, 
       const csc::UINT32 scanBus, const csc::UINT32 offset, const csc::UINT32 scanMode, 
       const std::vector<csc::UINT32>& bits, bool writeScanID = false);

  virtual void initScanBusID(csc::SignalID sigID, const csc::VecMemAddr startAddr,csc::UINT32 numAddr, csc::UINT32 scanBusID); 

   virtual void getDPIN96VMCInstruction(const csc::VecMemAddr addr,
     enum CSC::DMD::DPIN96VMCOpCode& opCode, csc::UINT32& operand);
   virtual void setDPIN96VMCInstruction(const csc::VecMemAddr addr,
					enum CSC::DMD::DPIN96VMCOpCode opCode, 
					csc::UINT32 operand, 
					enum CSC::DMD::DPIN96VMCCond cond);

   // Writes vector data into given VMem address
   virtual void writeVectorData(const csc::VecMemAddr addr,
    const std::vector<csc::SignalID>& arrSigID,
       const std::vector<csc::UINT32>& bits, bool bQualifiedSitesOnly);

   // Reads loop count field value at the given VMem address
   virtual void readLoopCount(const csc::VecMemAddr addr, csc::UINT32& uiLoopCount);

   // Modifies loop count field value at the given VMem address
   virtual void writeLoopCount(const csc::VecMemAddr addr, csc::UINT32 uiLoopCount);

   virtual bool isLoopStart(const csc::VecMemAddr addr);
   virtual bool isLoopEnd(const csc::VecMemAddr addr);
   virtual bool isScan(const csc::VecMemAddr addr);
   virtual bool isIdle(const csc::VecMemAddr addr);

   // Returns ICS bit values
   void getICSBits(const csc::VecMemAddr addr, csc::UINT32& uiICS);

   // Modifies ICS bit values
   void setICSBits(const csc::VecMemAddr addr, bool* pIBit, bool* pCBit, bool* pSBit);

   void initFormatLogicRam();

   void getConnectedADCSignals(std::set<csc::SignalID> &sigIDList);

   bool isDMACapable(const std::vector<csc::ResID>& vecResID);

   virtual void setDCMCaptureStartAddress(unsigned long long address);

   virtual void unsetDCMCaptureStartAddress();

   // for DCM additions
   void setStopCounter(const csc::UINT32 stopCounter);

   csc::UINT32 getStopCounter();

   void enableStopCounter();

   void disableStopCounter();

   CSC::DMD::CSCEnableStatus getStopCounterStatus();

   void selectCaptureAttribute(const CSC::DMD::CSCDCMAttr attribute);

   void selectCaptureAttribute(const CSC::DMD::CSCDCMAttr attribute, int mc_num);

   CSC::DMD::CSCDCMAttr getCaptureAttribute();

   void setArmControl(const CSC::DMD::CSCDCMArm);

   CSC::DMD::CSCDCMArm getArmControl();

   void setArmAddr(const unsigned long long vMemAddr);

   void getArmAddr(unsigned long long &vMemAddr);

   void setTrigCycle(const csc::UINT32 cycle);

   csc::UINT32 getTrigCycle();

   void setTrigControl(const CSC::DMD::CSCDCMTrig trig);  

   CSC::DMD::CSCDCMTrig getTrigControl();

   void resetArmTrig();

   void setDCMQualifyMode(const csc::UINT32 mode);

   // end of DCM additions

   void setDCMCaptureMatchAddress(unsigned long long address);

   void unsetDCMCaptureMatchAddress(unsigned long long address);

   // Returns concurrent cycle counter value
   virtual csc::UINT32 getConcurrentCycleCount(csc::SignalID sigID);

   // Returns OMNI cycle counter value
   virtual csc::UINT32 getOMNITagCounter(csc::SignalID sigID);

   // Returns concurrent cycle counter value of the first mismatch between tag counters.
   virtual csc::UINT32 getDiscrepantConcurrentCycle(csc::SignalID sigID);

   // Returns VMC cycle counter value
   virtual csc::UINT32 getVMCTagCounter();

   // Returns OMNI cycle counter value
   virtual csc::UINT32 getOMNITagCounter();

      // Returns concurrent cycle counter value
   virtual csc::UINT32 getConcurrentCycleCount();

   // Returns concurrent cycle counter value of the first mismatch between tag counters.
   virtual csc::UINT32 getDiscrepantConcurrentCycle();

   // Enables tagged cycle couting
   virtual void enableTagCounters(bool enableOmni, bool enableVmc, bool enableConcurrent);

   virtual void loadAPGCaptureConfig(std::vector<CSC::DMD::CSCAPGResourceID>& rows, 
                             std::vector<CSC::DMD::CSCAPGResourceID>& columns);

   virtual bool getCalDescription(csc::UINT32 slot, std::string& desc);

   void enableDeserializers(unsigned int wordSize, bool endianMode, csc::SignalID frameSignalID, 
							std::map<csc::ResID , unsigned int*> &mapDESSignal,
							std::map<csc::ResID , unsigned int*> &mapDESFrameSignal);

   void disableDeserializers();

   csc::UINT32 getCaptureDESRecordCount(csc::ResID resID, csc::Channel channel, unsigned int DESNum, csc::UINT32& residualCount);

   void setOutputFilter_for_deserializers(csc::ResID resID, csc::Channel channel, csc::SignalID signalID, unsigned int DESNum);

   bool isMixedAcCalTimingTypes(const csc::SignalID sigID);

   void enableDeserializerMode();

	// DPIN96 pin states
	virtual void setDriveState(csc::SignalID sigID, CSC::DMD::CSCPinDriveState state); 
	virtual void getDriveState(csc::SignalID sigID, CSC::DMD::CSCPinDriveState& state, bool isDrvOnMode = false); 
	virtual	void getCompareState(csc::SignalID sigID, CSC::DMD::CSCPinCompareState &state);

    // DPIN96 additions for Unison on Diamond
    void setIgnoreFailCount(csc::UINT32 ignoreCount);
    csc::UINT32 getIgnoreFailCount();
    void setIgnoreFailCountEnable(bool flag);
    bool getIgnoreFailCountEnable();
    void setTriggerOnCount(csc::UINT32 trigCount);
    csc::UINT32 getTriggerOnCount();
    void setTriggerOnCountEnable(bool flag);
    bool getTriggerOnCountEnable();
    void setMaxFailModeEnable(bool flag);
    bool getMaxFailModeEnable();
    bool isFirmwareValidForMaxFailModeEnable();    
    void connectPatternTrigger(csc::UINT32 brdIdx, csc::UINT32 vmcNum, csc::UINT32 eventLine, bool isPGMaster);
    void disconnectPatternTrigger(csc::UINT32 brdIdx, csc::UINT32 vmcNum, csc::UINT32 eventLine);
    void setStopOnFailEnable(bool flag);
    bool getStopOnFailEnable();
    void setFccRegisterEnable(bool flag);
    bool getFccRegisterEnable();
    void setIgnoreFailToggleEnable(bool flag);
    bool getIgnoreFailToggleEnable();
    void setMatchCycleCountDisable(bool flag);
    bool getMatchCycleCountDisable();
    csc::UINT32 getSeqCurrIptr();
    csc::UINT32 getPinFailCounter(csc::Site site, csc::SignalID sigID);
    void enableIgnoreFailRegion(csc::VecMemAddr startAddr, csc::VecMemAddr stopAddr);
    void disableIgnoreFailRegion(csc::VecMemAddr startAddr, csc::VecMemAddr stopAddr);

    void setTimingStoredStateTsetBitmap(const std::vector<csc::UINT32> & timesets);
    bool getTimingStoredStateTsetBitmap(std::vector<csc::UINT32> & timesets);
    void setTimingStoredStateFsetBitmap(const std::vector<csc::UINT32> & formatSets);
    bool getTimingStoredStateFsetBitmap(std::vector<csc::UINT32> & formatSets);
    void saveTimingStoredState(csc::VecMemAddr captStartAddr, csc::UINT32 vmcNum);
    void restoreTimingStoredState(csc::VecMemAddr captStartAddr, csc::UINT32 vmcNum);
    bool getNumTimingStoredStateRecordsTransferred(int & records, int & headers);

    bool getSequencerFlagBySite(csc::Site site, unsigned int flagNum);
    void setSequencerFlag(unsigned int flagNum, bool value);
    void setSequencerFlagBySite(csc::Site site, unsigned int flagNum, bool value);
    bool getFailStatusBySite(csc::SignalID sigID, csc::Site site);
    bool getMatchTimeOutStatusBySite(csc::Site site);
    void getPinFailCntBySite(csc::SignalID sigID, csc::Site site, std::vector<csc::UINT32> & failCounts);
    bool getFuncFailStatus();

    void clearPinFailCountFilter();
    void addToPinFailCountFilter(csc::SignalID sigID);

	void initUODVecLoader(CSCInstrumentType::ThreadTable&);
    void loadUODVectors(csc::UINT32* pvsBuf, csc::UINT32 startAddr, csc::UINT32 pvsSize);
    void loadUODScanVectors(csc::UINT32* svsBuf, csc::UINT32 startAddr, csc::UINT32 svsSize);
    void connectSyncEvent(csc::SignalID sigId, csc::Site site, CSC::DMD::CSCEventType eventType, int syncLine);
    void disconnectSyncEvent(csc::SignalID sigId, csc::Site site, CSC::DMD::CSCEventType eventType, int syncLine);
    void disconnectAllSyncEvents();
    void configDigitalSetup(int digiSetupId, csc::UINT32 vSegId, csc::UINT32 site, csc::SignalID sigID);
    void setDigitalSetup(int section, int digiSetupId, csc::UINT32 vSegId, csc::UINT32 site);
    void enableDigitalSetup(int section, int digiSetupId, csc::UINT32 vSegId, csc::UINT32 site);
    void releaseDigitalSetup(int section, int digiSetupId, csc::UINT32 vSegId, csc::UINT32 site);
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
						     int digiSetupId_2, 
						     csc::SignalID sigID_2,
						     std::vector<int> & vec_intersect);


    void setActiveSection(int section); // push to the stack
    int getActiveSection(); // get from top of the stack
    bool releaseActiveSection(int section); // pop the element on the stack that matches the section number, LIFO


    ///////////////////////////////////////////////////////////////
    // DPIN96 Slot2Slot Cal specific for Unison
    ///////////////////////////////////////////////////////////////
    void diagS2SInit(csc::SignalID sigID);
  void diagS2SSetupForTest(csc::SignalID sigID, bool isCalMode); // per cage

    //return false if the cal is invalid. 
    bool diagS2SCheckCal(csc::SignalID sigID);
    void diagS2SSetupAndGetStartStopPt_Ref(csc::SignalID sigID, double& startPt, double& stopPt,  int& width,  double& bestFind); // per slot
    void diagS2SSetupAndGetStartStopPt(csc::SignalID sigID, double& startPt, double& stopPt,  int& width,  double& bestFind); // per slot
    void diagS2SSetupFinal_ref(csc::SignalID sigID);
    void diagS2SSetEdgeStartTime(csc::SignalID sigID, unsigned int offset, unsigned int width);
    void diagS2SSetupForPatternStart(csc::SignalID sigID, unsigned int startAddress); // per cage
    void diagS2SPostPatternStart(); // per cage
    void diagS2SSetupForPatternStop(); // per cage
    void diagS2SPostPatternStop(); // per cage
    void diagS2SSaveCal(csc::SignalID sigID, float val, float calTemperatures[]);// per slot
    void diagS2SCleanUp(csc::SignalID sigID);

private:
    // Saving the sigID per cage to be used later on in calls where we want to control all the dpins
    csc::SignalID m_perCageSigID; 
    void diagS2SSetupPhxEventRouting();
    void diagS2SSetOMNIforParallelStarts(CSCDPIN96CardImp &utImp, csc::SignalID sigID, csc::UINT32 period);


    void diagS2SSetFset(csc::SignalID sigID, unsigned int offset,unsigned int fset0,unsigned int fset1,unsigned int fset2, unsigned int fset3);
    void diagS2SSetTset(csc::SignalID sigID, unsigned int offset,unsigned int tset0,unsigned int tset1,unsigned int tset2, unsigned int tset3);
    void diagS2SSetFsetByGrpID(csc::UINT32 grpID, CSCDPIN96CardImp &utImp, unsigned int offset,unsigned int fset0,unsigned int fset1,unsigned int fset2, unsigned int fset3);
    void diagS2SSetTsetByGrpID(csc::UINT32 grpID, CSCDPIN96CardImp &utImp, unsigned int offset,unsigned int tset0,unsigned int tset1,unsigned int tset2, unsigned int tset3);
    void diagS2SSetOmniPatternStartCmdStack ( );
    void diagS2SSetOmniPatternStopCmdStack ( );
    void diagS2SConnectToTrigger(csc::UINT32 uiTrigNo);
    void diagS2SDisconnectFromTrigger();

    // get a board that's used by active digital setup, active virtual segment in that digital setup and a qualified(active) site.
    bool getBrdIndexFromQualifiedSites(int & brdIndex);

  ///////////////////////////////////////////////////////////////
  ///////////////////////////////////////////////////////////////

private:   // Data members


    bool isBoardIndexActive(int brdIndex) const; // returns true if board exists AND is currently used; return false otherwise


      
    csc::UINT08 m_iNumRes;

    // To use the one on CInstrumentType class.
    //CSCRM_ResMapInterface *m_pRsMap;
     
    CSCDPIN96CardImp * m_pDPIN96CardImpArrayPtr[m_iMaxTotalSlot];

    std::vector<CSCDPIN96CardImp*> m_arrDPIN96MasterCard;

    std::vector<int> m_vecAllCardIndex;

    class VecUsedCardIndexMapKey {
    public:
	VecUsedCardIndexMapKey(int digiSetupId, csc::UINT32 vSegId, csc::UINT32 siteNum)
	{m_key = 0; m_keyFields.DigiSetupID = digiSetupId; m_keyFields.VSegID = vSegId; m_keyFields.SiteNum = siteNum; }
	bool operator< ( const VecUsedCardIndexMapKey &right) const { return m_key < right.m_key; }
	bool operator!= ( const VecUsedCardIndexMapKey &right) const { return m_key != right.m_key; }
        void setSite(csc::UINT32 site) { m_keyFields.SiteNum = site; }
	friend std::ostream &operator<< (std::ostream &stream, VecUsedCardIndexMapKey ob) {
	    stream << "(" << ob.m_keyFields.DigiSetupID << ", " 
		   << ob.m_keyFields.VSegID << ", " 
		   << ob.m_keyFields.SiteNum << ")";
	    return stream; 
	}
    private:
	    union {
		struct {
		    csc::UINT32 DigiSetupID : 10;
		    csc::UINT32 VSegID : 6;
		    csc::UINT32 SiteNum : 9;
		    csc::UINT32 Unused : 7;
		} m_keyFields;
		csc::UINT32 m_key;
	    }; 
    };

    const std::vector<int> *m_pVecUsedCardIndex; 

    typedef std::map<VecUsedCardIndexMapKey, std::vector<int> >  VecUsedCardIndexMap;
    VecUsedCardIndexMap m_VecUsedCardIndexMap;

    // Signal map section depth. 
   csc::UINT32 m_uiSigMapSectionDepth;

    // Site map section depth. 
   csc::UINT32 m_uiSiteMapSectionDepth;

   // Flag indicating whether we need to prime the SRAM or not
   //bool m_bPrime;

   // Flag indicating whether we run in online mode
   bool m_bOnline;

   // Flag indicating whether we use trigger for PG reset
   bool m_bTriggerSetupPatch;
   bool m_bTriggerSetupOnly;

   // Flag indicating whether priming occured before sequencer start
   //bool m_bPrimed;

   // Flag indicates whether doing gonogo signal group pass/fail test or per pin pass/fail test 
   bool m_bGonogoTestSlow;

   // Array of flags indicating whether particular site register was set
   char* m_siteRegSet;

  std::vector< CSC::DMD::CSCHistArm> m_armControl;
  std::vector<unsigned long long> m_armValue;
  std::vector< CSC::DMD::CSCHistTrig> m_trigControl;
  std::vector<unsigned long long> m_trigValue;


  // name of the cap area folder used for triggering in Phoenix
  const char *m_trigCapFolderName;

  bool m_useLegacyScanDspBits;
 
  // each section of concurrent test is going to have an object of this class, DPIN96ConcurrentCache 
  class DPIN96ConcurrentCache
  {
  public:
      DPIN96ConcurrentCache();
      ~DPIN96ConcurrentCache();


      // Hold channel number being connected to ADC.
      csc::UINT32 m_chanNumConnectToADC;

      // If set to true, indicates that a channel is conected to ADC.
      int m_brdIndexOnADCTest;

      // Flag indicates a channel is connected to brd ADC. 
      bool m_isConnectedToADC;

      // Last starting address
      csc::VecMemAddr m_startAddr;

      double m_dADCDelay;

      std::vector<csc::UINT32> m_vecJTCNum;
      std::vector<csc::VecMemAddr> m_vecJTCAddr;

      //arm and trigger for History Ram control
      CSC::DMD::CSCCaptureMode m_storageMode;

      csc::UINT32 m_stopCounter;

      // multiple ADC connection map
      std::map<int, csc::Channel> m_connectToAdcMap; 

      typedef std::stack<VecUsedCardIndexMapKey> StackOfUsedCardIndexMapKey;
      StackOfUsedCardIndexMapKey m_stackOfUsedCardIndexMapKey;
  };

  // data members for CSCDPIN96Type class that need to have per section value for concurrent test
  std::vector<DPIN96ConcurrentCache *> m_perSectionCache;

  DPIN96ConcurrentCache * perSectionCache( void );

  std::list<int> m_activeSectionStack;
};

#define DRAM_REC_SIZE 7
#define DRAM_REC_MAX_SIZE (2*DRAM_REC_SIZE) //14 UINT32 words: 7 for VMC1, 7 for VMC2

enum DRAM_WORD_INDICES
{
    DRAM_WORD_INDEX_0,
    DRAM_WORD_INDEX_1,
    DRAM_WORD_INDEX_2,
    DRAM_WORD_INDEX_3,
    DRAM_WORD_INDEX_4,
    DRAM_WORD_INDEX_5,
    DRAM_WORD_INDEX_6,
};


class MaskedVectorData
{
public:
	MaskedVectorData();

	csc::UINT32 DRAMRec[DRAM_REC_MAX_SIZE];
    csc::UINT32 DRAMRecMaskValues[DRAM_REC_MAX_SIZE];//4 baytes are extra, but reserved for code consistency
};

class DPIN96TypeVectorDataInfo
{
public:
	DPIN96TypeVectorDataInfo(
        CSCDPIN96Type* pType,
        const csc::UINT32 addr,
        const std::vector<csc::SignalID>& arrSigID, 
        const std::vector<csc::UINT32>& bits);

	~DPIN96TypeVectorDataInfo();


	//accumulate all bit changes(data and masks). Multiple execution will store info of each iteration.
	void update( const csc::Site& site );

	//writes all accumulated bit changes to hardware
	void write2HW();
	
private:
    CSCDPIN96Type* m_pType;
	csc::UINT32 m_vmemAddr;
	const std::vector<csc::SignalID>& m_arrSigID;
	const std::vector<csc::UINT32>& m_bits;
	std::map<CSCDPIN96CardImp*, MaskedVectorData > m_DPIN96CardDataMap;
};




#endif // __DPIN96TYPE_H__


