#pragma once
//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CardImpBase.h $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2004 Credence Systems Corporation
//
// Version: 1.0
// 
// Date:	$06/29/04
// Author:  $cko
//
// Description:  This is the common base class of Instrument CardImp.
//               
//
//##ModelId=40FD916A030D
#ifndef CSC_CARDIMP_BASE_H
#define CSC_CARDIMP_BASE_H
#include "CscDmdApi.h"
#include "CSCBasicTypes.h"
#include "CSCInstrumentTypes.h"
#include "testerbus/instrument/InstrumentInfo.h"
#include "testerbus/hwaccess/RegisterBus.h"


/*
//  structure representing data buffer and its size pair
struct BufSizePair
{
    //  data buffer
   char* m_pBuffer;

    //  data buffer size
   csc::UINT32 m_uiBufSize;
};
*/
class CSCCardImpBase
{

public:
    enum
    {
        VM_64M=64*1024*1024,
        VM_32M=32*1024*1024,
        VM_16M=16*1024*1024,
        VM_64M_VER=6,
        VM_32M_VER=5,
        VM_16M_VER=4
    };

   //##ModelId=40FD916B003C
    CSCCardImpBase();

   //##ModelId=40FD916B003D
    CSCCardImpBase(
        LTXC::Core::InstrumentInfo const * instInfo,
        csc::UINT32 slot,
        csc::teInstrumentType insTrumentType,
        std::string &resName);

   //##ModelId=40FD916B004E
    CSCCardImpBase( CSCCardImpBase &cardImp );


   //##ModelId=40FD916B005B
    virtual ~CSCCardImpBase();

    virtual csc::VecMemAddr getVMemDepth();

   //##ModelId=40FD916B005C
    virtual void enableTrigIn();

   //##ModelId=40FD916B005E
    virtual void enableTrigOut();

   //##ModelId=40FD916B0060
    virtual void disableTrigOut();
	    
   //##ModelId=40FD916B006B
    virtual bool startSequencer();

   //##ModelId=411BF255019F
   virtual void setStopOnFail(bool bStop) ;

   //##ModelId=411BF25501DB
   virtual bool isStopOnFail() ;

   //##ModelId=40FD916B006E
    csc::UINT32 getSlot();


   //##ModelId=40FD916B007B
    std::string getResourceName();

    // eos (end of site) routine
    virtual void eos() {};

    // load job wide signal map
    virtual bool loadJobWideSignalMap(char *&arrJobSigMap, csc::UINT32 uiWidth, csc::UINT32 uiDepth);

    virtual csc::UINT32 getCaptureCycleCount();

    virtual csc::UINT32 getCycleCounter() { return 0; }
    virtual void getPGHistRAM(std::ostream& os,
                              const std::vector<CSC::DMD::CSCHistRAMWriteOption>& eOptions,
                              std::vector<std::string>& sigNameList,
                              std::vector<unsigned int>& fCntAList,
                              std::vector<unsigned int>& fCntBList,
                              std::vector<unsigned int>& tgData)
    { return; }

   virtual void getTGHistRam(unsigned int *vplist, unsigned int startaddr, unsigned int endaddr, unsigned int *datalist) { return; }
   // 32_to_64_porting
   virtual void getTGFcntA(csc::UINT32 *vplist, csc::UINT32 *failCountList) { return; }
   virtual void getTGFcntB(unsigned int *vplist, unsigned int *failCountList) { return; }
 
   virtual void readPGHistRamLoopCount(unsigned int& loopCount0,unsigned int& loopCount1,
                               unsigned int& loopCount2,unsigned int& loopCount3) { return; }
   
   virtual void readPGHistRamStopCond(unsigned int& stopCond) { return; }
   virtual void readPGHistRamCycleCount(unsigned int& cycleCount){ return; }

   virtual void readPGHistRamCounterGroupA( unsigned int &z, unsigned int &y, unsigned int &x){ return; }
   virtual void readPGHistRamCounterGroupB( unsigned int &z, unsigned int &y, unsigned int &x){ return; }
   virtual void readPGHistRamCounterGroupC( unsigned int &z, unsigned int &y, unsigned int &x){ return; }
   virtual void readPGHistRamCounterGroupD( unsigned int &z, unsigned int &y, unsigned int &x){ return; }
   virtual void readPGHistRamCounterGroupE( unsigned int &z, unsigned int &y, unsigned int &x){ return; }
   virtual void readPGHistRamCounterGroupF( unsigned int &z, unsigned int &y, unsigned int &x){ return; }

   virtual void readPGHistRamPGData(unsigned int *pgData) { return; }


    virtual bool getSeqRunStatus(bool &status); 

    const LTXC::Core::InstrumentInfo &getInstrInfo() const { return m_instInfo; }
    LTXC::Core::RegisterBus &getDmdRegBus() const { return m_dmdBus; }

protected:
   //##ModelId=40FD916A03C9
    csc::UINT32  m_uiSlot;
   //##ModelId=41263826003F
    csc::teInstrumentType  m_uiInstrumentType;
   //##ModelId=40FD916A03E8
    std::string  m_strResourceName;
		// InstrInfo and dmdBus are not optional and are locked together 
		//  at instantiation time.  Assure structure (reference) matches.
	const LTXC::Core::InstrumentInfo &m_instInfo;
    LTXC::Core::RegisterBus &m_dmdBus;
};
#endif
