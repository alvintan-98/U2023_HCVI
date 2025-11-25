#pragma once
//
// Change log:
// 26-Feb-08  CSC00158236  dghahram   "duplicate CR CSC00101030" (non-DMA pattern load problem)
//

#ifndef _DPIN96VECBLKTRANSP_REV_C_H
#define _DPIN96VECBLKTRANSP_REV_C_H

#include "CSCVecBlkTrnsp.h"
#include <iostream>
#include "CSCCP_VecDataCol.h"
#include "CSCCP_VecScan.h"
#include <fstream> // For printf, scanf definitions, many files are dependent on
#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>
#include "CSCFPGAVersion.h"
#include "CscDmdApi.h"
#include "CSCInstrumentTypes.h"
#include <string>

#include "testerbus/instrument/InstrumentInfo.h"
#include "testerbus/hwaccess/RegisterBus.h"

// This is the class for the implementation of DPIN96 Rev Cvector.
class CSCDPIN96VecBlkTrnsp_RevC: public CSCVecBlkTrnsp
{

public: 

    enum KeLD_DPIN96_VectorType {
            KeLD_DPIN96_VectorType_MC0_3bits,
            KeLD_DPIN96_VectorType_MC1_3bits,
            KeLD_DPIN96_VectorType_MC0_4bits,
            KeLD_DPIN96_VectorType_MC1_4bits,
            KeLD_DPIN96_VectorType_MC0_2bits,
            KeLD_DPIN96_VectorType_MC1_2bits,
            KeLD_DPIN96_VectorType_MC0_1bits,
            KeLD_DPIN96_VectorType_MC1_1bits,
    };

    enum KeCap_DPIN96_VectorType {    
            KeCap_DPIN96_VectorType_MC0_3bits,
            KeCap_DPIN96_VectorType_MC1_3bits,
            KeCap_DPIN96_VectorType_MC0_4bits,
            KeCap_DPIN96_VectorType_MC1_4bits,
    };

    enum KeFC_DPIN96_Mode {
        KeFC_DPIN96_Mode_ONLY   = 0,
        KeFC_DPIN96_Mode_ALWAYS = 1,
        KeFC_DPIN96_Mode_USERS  = 2
    };


    enum KeMC_DPIN96_Macro_Mode {
        KeMC_DPIN96_Macro_Mode_ABC      = 0,
        KeMC_DPIN96_Macro_Mode_D        = 1,
        KeMC_DPIN96_Macro_Mode_DirectBus= 3
    };

    enum keVMC_VEC_ACCESS {
      keVMC_VEC_ACCESS_0 = 0,
      keVMC_VEC_ACCESS_1 = 1,
      keVMC_VEC_ACCESS_2 = 2,
      keVMC_VEC_ACCESS_3 = 3,
      keVMC_VEC_ACCESS_4 = 4,
      keVMC_VEC_ACCESS_5 = 5,
      keVMC_VEC_ACCESS_6 = 6
    };

    enum keVMC_CAP_ACCESS {
      keVMC_CAP_ACCESS_0 = 0,
      keVMC_CAP_ACCESS_1 = 1,
      keVMC_CAP_ACCESS_2 = 2
    };

    // constructor
    CSCDPIN96VecBlkTrnsp_RevC(LTXC::Core::InstrumentInfo const * instInfo, csc::UINT32 slot);


    //destructor
    virtual ~CSCDPIN96VecBlkTrnsp_RevC();


    // ------------------------------------------------------------------
    // NAME
    //      getVMemDepth
    //
    // SYNOPSIS
    //     virtual csc""VecMemAddr getVMemDepth();
    //
    //
    // RETURN VALUE
    //     csc::UINT32
    //
    //
    //
    //
    // DESCRIPTIONS:
    //     This method return the VM szie stored in m_VMsize
    // -------------------------------------------------------------------
    inline csc::VecMemAddr getVMemDepth(void ){return m_VMsize;};


    // ------------------------------------------------------------------
    // NAME
    //      loadVector
    // 
    // SYNOPSIS
    //     virtual void loadVector(csc::UINT32 startAddr,
    //                            std::vector<csc:UINT64>   
    //                            &dataVec, CSCPT_Vector::KeLdVectorType vecType )
    //                            throw (CSCException);
    //      
    // 
    // RETURN VALUE
    //     void
    // 
    // ARGUMENTS
    //     IN csc::UINT32 startAddr                          //starting address
    //     IN std::vector<csc::UINT64>  &dataVec   //vector input data
    //     IN int vecType   
    //          
    //              
    // 
    // DESCRIPTIONS:
    //     This method loads the 64 bits data into hardware memory by caller
    // given address and memory type
    // -------------------------------------------------------------------
    virtual void loadVector(csc::UINT32 startAddr, std::vector<csc::UINT64> &dataVec,
                            int vecType );
   // ------------------------------------------------------------------
   // NAME
   //      loadVector
   // 
   // SYNOPSIS
   //     virtual void loadVector(csc::UINT32 startAddr,
   //                             char *& pVecData,
   //                             csc::UINT32 uiWidth,
   //                             csc::UINT32 uiDepth,
   //                             int vecType )
   //                             throw (CSCException);
   //      
   // 
   // RETURN VALUE
   //     void
   // 
   // ARGUMENTS
   //
   //  csc::UINT32 startAddr   // starting address
   //  char *& vecData,        // vector data buffer pointer
   //  csc::UINT32 uiWidth     // vector width
   //  csc::UINT32 uiDepth     // vector depth
   //  int vecType           
   // 
   // DESCRIPTIONS:
   //     This method loads the data into hardware memory by caller
   // given address and vector type. The vector type is a enum number which
   // defined in KeLD_DPIN96_VectorType
   // 
   // -------------------------------------------------------------------
    virtual void loadVector(csc::UINT32 startAddr, 
			    char *& pVecData, 
			    csc::UINT32 uiWidth, 
                            csc::UINT32 uiDepth, 
			    int vecType );

   
  // ------------------------------------------------------------------
   // NAME
   //      readVector
   // 
   // SYNOPSIS
   //     virtual void readVector(csc::UINT32 , 
   //                             csc::UINT32 ,
   //                             std::vector<csc::UINT64>  &,
   //                             int )  throw (CSCException);     
   // 
   // RETURN VALUE
   //     void
   // 
   // ARGUMENTS:
   // 
   //     IN     csc::UINT32 startAddr               //start address
   //     IN     csc::UINT32 depth                   //depth of data
   //     OUT    std::vector<csc::UINT64>  &dataVec  //data vector 
   //     IN     int vecType                         //The vector type 
   // 
   // 
   // DESCRIPTIONS:
   //      This method reads vector memroy by caller given startAddr, depth and
   // memory type.
   // 
   // 
   // 
   // -------------------------------------------------------------------
    virtual void readVector(csc::UINT32 startAddr, 
			    csc::UINT32 depth,
			    std::vector<csc::UINT64> &dataVec,
			    int vecType );

   // ------------------------------------------------------------------
   // NAME
   //      readVector
   //
   // SYNOPSIS
   //
   //   void readVector(csc::UINT32 startAddr, char *& pArrVecData, 
   //                 csc::UINT32 uiWidth, csc::UINT32 uiDepth,
   //                 csc::UINT32 mc_num, int vecType) 
   //                 throw( CSCException );
   // 
   // RETURN VALUE
   //     void
   // 
   // ARGUMENTS:
   // 
   //     IN     UINT32 startAddr             // start address
   //     OUT    char   *&pArrVecData         // vector data
   //     IN     UINT32 uiWidth               // width of data
   //     IN     UINT32 uiDepth               // depth of data
   //     IN     int vecType                  // vector type
   // 
   // 
   // DESCRIPTIONS:
   //      This method reads vector memroy by caller given startAddr, depth and
   // memory type. The caller need to allocate pArrVecData and delete it after 
   // calling.
   // -------------------------------------------------------------------
   void readVector(csc::UINT32 startAddr, 
		   char *& arrVecData, 
		   csc::UINT32 uiWidth,
		   csc::UINT32 uiDepth, 
		   int vecType);


   // -------------------------------------------------------------------
   // NAME
   // 
   //      loadURam
   // 
   // SYNOPSIS
   // 
   //      void loadURam(csc::UINT32 startAddr, char *& arrVecData,
   //                           csc::UINT32 uiWidth,
   //                           csc::UINT32 uiDepth,
   //                           csc::UINT32 mc_num )
   // 
   // RETURN VALUE
   //   
   //      void
   //    
   // ARGUMENTS
   // 
   //      IN UINT32 startAddr: starting address of vector memory
   //      IN char *& arrVecData: binary image data to load
   //      IN UINT32 uiWidth: number of byte for width
   //      IN UINT32 uiDepth: number of vector will be loaded
   //      IN UINt32 uiRamNum: which uRAM RAm to be loaded
   //                         Note: OMNI has 14 uRaM
   //      
   // 
   // DESCRIPTIONS:
   // 
   //      This API loads data into uRam
   // -------------------------------------------------------------------
   //##ModelId=406B79C902C3
   void loadURam(csc::UINT32 startAddr, 
		 char *& pArrUramData, 
		 csc::UINT32 uiWidth,
		 csc::UINT32 uiDepth, 
		 csc::UINT32 uiRamNum);

   // -------------------------------------------------------------------
   // NAME
   // 
   //      loadURam
   // 
   // SYNOPSIS
   // 
   //      void loadURam(csc::UINT32 startAddr, char *& arrVecData,
   //                           csc::UINT32 uiWidth,
   //                           csc::UINT32 uiDepth,
   //                           csc::UINT32 mc_num )
   // 
   // RETURN VALUE
   //   
   //      void
   //    
   // ARGUMENTS
   // 
   //      IN UINT32 omni: omni to load to (0 or 1)
   //      IN UINT32 startAddr: starting address of vector memory
   //      IN char *& arrVecData: binary image data to load
   //      IN UINT32 uiWidth: number of byte for width
   //      IN UINT32 uiDepth: number of vector will be loaded
   //      IN UINt32 uiRamNum: which uRAM RAm to be loaded
   //                         Note: OMNI has 14 uRaM
   //      
   // 
   // DESCRIPTIONS:
   // 
   //      This API loads data into uRam on specific omni
   // -------------------------------------------------------------------
   //##ModelId=406B79C902C3
   void loadURam(csc::UINT32 omni, 
         csc::UINT32 startAddr, 
		 char *& pArrUramData, 
		 csc::UINT32 uiWidth,
		 csc::UINT32 uiDepth, 
		 csc::UINT32 uiRamNum);


    // -------------------------------------------------------------------
    // NAME
    // 
    //      setMC_MACRO_Mode
    // 
    // SYNOPSIS
    // 
    //      void setMC_MACRO_Mode(int macroMode)
    // 
    // RETURN VALUE
    //   
    //      void
    //    
    // ARGUMENTS
    //      IN  int macroMode: macroMode is defined as enum 
    //                         KeMC_DPIN96_Macro_Mode
    // 
    // DESCRIPTIONS:
    // 
    //      This api sets MC macro mode
    // -------------------------------------------------------------------
    void setMC_MACRO_Mode(int macroMode);


    void setMC_MACRO_Mode(int macroMode, csc::UINT32 mc_num );


    // -------------------------------------------------------------------
    // NAME
    // 
    //      init
    // 
    // SYNOPSIS
    // 
    //      bool init()
    // 
    // RETURN VALUE
    //   
    //      bool
    //    
    // ARGUMENTS
    // 
    //     N/A 
    // 
    // DESCRIPTIONS:
    // 
    //      This api init the two memory controllers in DPIN96
    //
    // Note:
    //     This function will reset DRAM. Use it with caution
    // -------------------------------------------------------------------
    bool init();
    
    void init64M();


   // -------------------------------------------------------------------
   // NAME
   // 
   //      loadDRAMtoMC
   // 
   // SYNOPSIS
   // 
   //      void loadDRAMtoMC(csc::UINT32 primeBlockNo)
   // 
   // RETURN VALUE
   //   
   //      void
   //    
   // ARGUMENTS
   // 
   //      IN UINT32 primeBlockNo: 2K block index to be loaded
   // 
   // DESCRIPTIONS:
   // 
   //      This API loads a 2K block of vectors into both MCs
   // -------------------------------------------------------------------
   void loadDRAMtoMC(csc::UINT32 primeBlockNo);


   // -------------------------------------------------------------------
   // NAME
   // 
   //      readControlDataFromMC()
   // 
   // SYNOPSIS
   // 
   //      void readControlDataFromMC(UINT32, UINT32*, UINT32 )
   // 
   // RETURN VALUE
   //   
   //      none
   //    
   // ARGUMENTS
   // 
   //      IN csc::UINT32 addr : address in DRAM to read data from
   //      OUT csc::UINT32* arrDRAMRec : DRAM record (6 words)
   //      IN csc::UINT32 regPage : page register
   // 
   // DESCRIPTIONS:
   // 
   //      This api reads two control words from DRAM record
   // -------------------------------------------------------------------

   void readControlDataFromMC(const csc::UINT32 addr, csc::UINT32* arrDRAMRec, csc::UINT32 regPage);

   void readControlDataFromMC_3Bits(const csc::UINT32 addr, csc::UINT32* arrDRAMRec, csc::UINT32 regPage);
    
   void readControlDataFromMC_vmc(const csc::UINT32 addr, csc::UINT32* arrDRAMRec, csc::UINT32 regPage);
   
   
   // -------------------------------------------------------------------
   // NAME
   // 
   //      writeControlData()
   // 
   // SYNOPSIS
   // 
   //      void writeControlData(UINT32, UINT32*, UINT32*, UINT32*
   //                               *UINT32, *UINT32, *UINT32, *UINT32 )
   // 
   // RETURN VALUE
   //   
   //      none
   //    
   // ARGUMENTS
   // 
   //      IN csc::UINT32 addr : address in DRAM to read data from
   //      IN csc::UINT32* pFSet, 
   //      IN csc::UINT32* pTSet,
   //      IN csc::UINT32* pRepeatCount, 
   //      IN csc::UINT32* pICS, 
   //      IN csc::UINT32* pFCEnd,
   //      IN csc::UINT32* pFCStart, 
   //      IN csc::UINT32* pXrefNo   
   //      IN csc::UINT32* pDCStart,
   //      IN csc::UINT32* pDCEnd
   // 
   // DESCRIPTIONS:
   // 
   //      This api writes control data to DRAM record
   // -------------------------------------------------------------------
    void writeControlData(const csc::UINT32 addr, csc::UINT32* pFSet, csc::UINT32* pTSet,
        csc::UINT32* pRepeatCount, csc::UINT32* pICS, csc::UINT32* pFCEnd,
        csc::UINT32* pFCStart, csc::UINT32* pXrefNo, csc::UINT32* pCycleTypeErr,
        csc::UINT32* pCycleTypeData, csc::UINT32* pAssertScanData, csc::UINT32* pDCStart, csc::UINT32* pDCEnd);

    void writeControlData(const csc::UINT32 addr, csc::UINT32* arrDRAMRec, csc::UINT32 regPage);

    void readControlData(const csc::UINT32 addr, csc::UINT32* arrDRAMRec, csc::UINT32 regPage);

   // -------------------------------------------------------------------
   // NAME
   // 
   //      getCaptureCycleCount
   // 
   // SYNOPSIS
   // 
   //      UINT32 getCaptureCycleCount()
   //                            
   // 
   // RETURN VALUE
   //   
   //      UINT32
   //    
   // ARGUMENTS
   // 
   //      N/A
   // DESCRIPTIONS:
   // 
   //      This api reads capture cycle counts
   // -------------------------------------------------------------------
    csc::UINT32 getCaptureCycleCount();


    // This api reads FC Cycle Count from hardware counter VMC_CAPTURE_COUNT_FC
    csc::UINT32 getCaptureCount_FC(csc::UINT32 mc_num);

    // This api reads DC cycle Count from hardware counter VMC_CAPTURE_COUNT_DC
    csc::UINT32 getCaptureCount_DC(csc::UINT32 mc_num);

    // This api reads TOTAL cycle Count from hardware counter VMC_CAPTURE_COUNT
    csc::UINT32 getCaptureCount_TOTAL(csc::UINT32 mc_num);

   // -------------------------------------------------------------------
   // NAME
   // 
   //      readCaptureMemVectora()
   // 
   // SYNOPSIS
   // 
   //      void readCaptureMemVector(UINT32, char *&, UINT32, UINT32
   //                            UINT32, int )
   // 
   // RETURN VALUE
   //   
   //      none
   //    
   // ARGUMENTS
   // 
   //      IN  csc::UINT32 startAddr,
   //      OUT char *&pArrVecData     pointer to return memory data 
   //      IN  csc::UINT32 uiWidth    width of vector
   //      IN  csc::UINT32 uiDepth,   depth of vector to be read from
   //      IN  int vecType            type of vector. enum is defined as 
   //                                 KeCap_DPIN96_VectorType
   // 
   // DESCRIPTIONS:
   // 
   //      This api reads data capture DRAM records
   // -------------------------------------------------------------------
   void readCaptureMemVector( csc::UINT32 startAddr, char *& pArrVecData, 
			      csc::UINT32 uiWidth, csc::UINT32 uiDepth, 
			      int vecType); 

   // -------------------------------------------------------------------
   // NAME
   // 
   //      readCapMemVector_3Bit()
   // 
   // SYNOPSIS
   // 
   //      void readCapMemVector_3Bit(UINT32, char *&, UINT32, UINT32
   //                            UINT32, int )
   // 
   // RETURN VALUE
   //   
   //      none
   //    
   // ARGUMENTS
   // 
   //      IN  csc::UINT32 startAddr,
   //      OUT char *&pArrVecData     pointer to return memory data 
   //      IN  csc::UINT32 uiWidth    width of vector
   //      IN  csc::UINT32 uiDepth,   depth of vector to be read from
   //      IN  int vecType            type of vector. Please see enum definition
   // 
   // DESCRIPTIONS:
   // 
   //      This api reads data capture DRAM in 3bit mode records
   // -------------------------------------------------------------------
   void readCapMemVector_3Bit(csc::UINT32 startAddr, char *& pArrVecData, csc::UINT32 &uiWidth, 
                              csc::UINT32 uiDepth, csc::UINT32 mc_num);

   void readCapMemVector_vmc(csc::UINT32 startAddr, char*& pArrVecData, csc::UINT32 &uiWidth,
			     csc::UINT32 uiDepth, csc::UINT32 mc_num);

   void readCapMem96Bits_vmc(
       csc::UINT32 startAddr,
       csc::UINT32 uiDepth, 
       csc::UINT32 mc_num,
       csc::UINT32 *&arrVecData);

   // -------------------------------------------------------------------
   // NAME
   // 
   //      setFailCaptureMode
   // 
   // SYNOPSIS
   // 
   //      void setFailCaptureMode(UINT32 )
   //                            
   // 
   // RETURN VALUE
   //   
   //      none
   //    
   // ARGUMENTS
   // 
   //      IN  UINT CaptureMode: The capture mode is defined as enum of 
   //          KeFC_DPIN96_Mode
   // 
   // DESCRIPTIONS:
   // 
   //      This api sets the user given capture mode
   // -------------------------------------------------------------------
   void setFailCaptureMode(csc::UINT32 CaptureMode);


   // -------------------------------------------------------------------
   // NAME
   // 
   //      getBitMode_VecSize
   // 
   // SYNOPSIS
   // 
   //      UINT32 getBitMode_VecSize()
   //                            
   // 
   // RETURN VALUE
   //   
   //      UINT32
   //    
   // ARGUMENTS
   // 
   //      UINT32 bitMode
   // DESCRIPTIONS:
   // 
   //      This api returns the vector size of bit mode.
   // The possible bit modes are: 1, 2, 3 ,4
   // The expected data from 3 bit mode is 7 words for Rev C
   // -------------------------------------------------------------------
   csc::UINT32 getBitMode_DriveSide_VecSize(int bitMode);


   csc::UINT32 getBitMode_Capture_VecSize(int bitMode);

   // -------------------------------------------------------------------
   // NAME
   // 
   //      pipeShutdown
   // 
   // SYNOPSIS
   // 
   //      void pipeShutdown()
   //                            
   // 
   // RETURN VALUE
   //   
   //      void
   //    
   // ARGUMENTS
   // 
   //      N/A
   // DESCRIPTIONS:
   // 
   //     shut down the pipe of memory controller.
   // -------------------------------------------------------------------
   void pipeShutdown();


   void forcePipeShutdown();
 
   // ------------------------------------------------------------------
   // NAME
   //     readReg
   // 
   // SYNOPSIS
   //     bool readReg( csc::UINT32 page, csc::UINT32 addr, csc::UINT32 &data);
   //      
   // 
   // RETURN VALUE
   //        bool
   // 
   // ARGUMENTS
   //     IN     csc::UINT32 page
   //     IN     csc::UINT32 addr
   //     OUT    csc::UINT32 data     
   // 
   // 
   // DESCRIPTIONS:
   //     This method reads the data by caller given address and page
   // -------------------------------------------------------------------
   bool readReg( csc::UINT32 page, csc::UINT32 addr, csc::UINT32 &data);



   bool set_Add_StartMain(csc::UINT32 value, csc::UINT32 mc_num);


   bool set_Add_Start_LD( csc::UINT32 value, csc::UINT32 mc_num );


   bool set_Add_Stop( csc::UINT32 value, csc::UINT32 mc_num );


   bool convDrvDataBuf( csc::UINT32 * pOmni0Out, 
                   csc::UINT32 * pOmni1Out, 
                   csc::UINT32 vecCount,
                   const std::vector<csc::ResID>& vecResID,
                   const std::vector<csc::Channel>& vecChannel,
                   CSCCP_VecDataCol &dest,
			csc::CycleCount startCyc,
			csc::CycleCount cycCnd);


   static bool chunkVector( std::vector<CSCCP_VecData *>& vecData,
                            std::vector<CSCCP_VecData *>::iterator &iter,
                            csc::UINT32 opCode,
                            std::vector<CSCCP_VecRec *>&vecRec );

   bool convVecDataBufScan( csc::ResID resID, 
                        csc::UINT32* pOmni0Out, csc::UINT32* pOmni1Out, 
                        csc::UINT32 vecCount,
                        const std::vector<csc::ResID>& vecResID,
                        const std::vector<csc::Channel>& vecChannel,
                        std::vector<CSCCP_VecData *> &vecCPData,
                   csc::CycleCount startCyc,
                   csc::CycleCount cycCnt);

   bool expVecOpCodeScan( std::vector<CSCCP_VecData *> &vecCPData, 
                             csc::CycleCount startCyc,
                 csc::CycleCount cycCnd,
                             CSCCP_VecDataCol &dest ); 

   bool chunkVectorScan( std::vector<CSCCP_VecData *>& vecData,
                            std::vector<CSCCP_VecData *>::iterator &iter,
                            csc::UINT32 opCode,
                            std::vector<CSCCP_VecRec *>&vecRec );


   bool loadChannelMap(char *&arrChanMap, csc::UINT32 uiWidth, csc::UINT32 uiDepth);

   
   bool loadDMADataParVector(csc::UINT32 unit,
							 csc::VecMemAddr startAddr, 
							 csc::UINT32 pvs_size,
							 unsigned char *buff);


   // ------------------------------------------------------------------
   // NAME:
   //     setEnableDataCaptureMarker 
   // 
   // SYNOPSIS:
   //     void setEnableDataCaptureMarker(const std::vector<csc::VecMemAddr>& startAddrList, const std::vector<std::VecMemAddr>& endAddrList)    
   // 
   // RETURN VALUE:
   //     void
   // 
   // ARGUMENTS:
   // 
   //     IN  const std::vector<csc::VecMemAddr>& startAddrList - a list of start vector addresses 
   //     IN  const std::vector<csc::VecMemAddr>& endAddrList   - a list of end vector addresses
   // 
   // DESCRIPTIONS:
   //     This method set enable capture markers.
   // 
   // -------------------------------------------------------------------
   void  setEnableDataCaptureMarker(const std::vector<csc::VecMemAddr>& startAddrsList, const std::vector<csc::VecMemAddr>& endAddrList,
                                    const std::vector<CSC::DMD::CSCCaptureMode> &captureModeList,
                                    const std::vector<CSC::DMD::CSCMatchCaptureMode> &matchCaptureModeList);

   void  setEnableDataCaptureMarker(const std::vector<csc::VecMemAddr>& startAddrsList, const std::vector<csc::VecMemAddr>& endAddrList);
   // ------------------------------------------------------------------
   // NAME:
   //     setDisableDataCaptureMarker 
   // 
   // SYNOPSIS:
   //     void setDisableDataCaptureMarker(const std::vector<csc::VecMemAddr>& startAddrList, const std::vector<std::VecMemAddr>& endAddrList)    
   // 
   // RETURN VALUE:
   //     void
   // 
   // ARGUMENTS:
   // 
   //     IN  const std::vector<csc::VecMemAddr>& startAddrList - a list of start vector addresses 
   //     IN  const std::vector<csc::VecMemAddr>& endAddrList   - a list of end vector addresses
   // 
   // DESCRIPTIONS:
   //     This method set disable capture markers.
   // 
   // -------------------------------------------------------------------
   void  setDisableDataCaptureMarker(const std::vector<csc::VecMemAddr>& startAddrsList, const std::vector<csc::VecMemAddr>& endAddrList,
                                     const std::vector<CSC::DMD::CSCCaptureMode> &captureModeList,
                                     const std::vector<CSC::DMD::CSCMatchCaptureMode> &matchCaptureModeList);

   void  setDisableDataCaptureMarker(const std::vector<csc::VecMemAddr>& startAddrsList, const std::vector<csc::VecMemAddr>& endAddrList);

   void setDataCaptureMarker(const std::vector<csc::VecMemAddr>& addrsList, bool enable);


     // check if loader is VMC version
     bool isVMC() { return m_bVMC; }

     // these APIs are for VMC only
     void setVectorRunPtr( csc::UINT32 vecAddr );


     void set_vmc_vgen_csr(csc::UINT32 data);
     csc::UINT32 get_vmc_vgen_csr(csc::UINT32 mc_num );

     csc::UINT32 get_vmc_vgen_omnitag_count(csc::UINT32 mc_num);
     csc::UINT32 get_vmc_vgen_vmctag_count(csc::UINT32 mc_num);
     csc::UINT32 get_vmc_vgen_concurrent_count(csc::UINT32 mc_num);
     csc::UINT32 get_vmc_vgen_firsterror_count(csc::UINT32 mc_num);     

     void setCaptureStorePtr( csc::VecMemAddr vecAddr );
     csc::VecMemAddr getCaptureStorePtr( csc::UINT32 mc_num );

     void reset_capture_store_cache();

     void flush_now_capture_store_cache();
     void des_flush_now_cache(bool bVMC0, bool bVMC1 );

     void set_DCM_range_start( csc::UINT32 vecAddr );
     void set_DCM_range_start( csc::UINT32 vecAddr, csc::UINT32 mc_num );


     void set_DCM_range_stop( csc::UINT32 vecAddr );
     void set_DCM_range_stop( csc::UINT32 vecAddr, csc::UINT32 mc_num );


     void reset_vmc_dcm_csr();

     void set_vmc_dcm_csr( csc::UINT32 uiData );

     void set_vmc_dcm_csr_mode(csc::UINT32 filterMode, csc::UINT32 filterType );

     csc::UINT32 get_vmc_dcm_csr(csc::UINT32 mc_num);

     csc::UINT32 get_vmc_dcm_hit_count( csc::UINT32 mc_num );

     void setScanRunPtr( csc::UINT32 scanPtr );


     void setScanOffset( csc::UINT32 scanOffset );
    

     void load_scan_id( csc::UINT32 *pScanID0, csc::UINT32 *pScanID1,
			csc::UINT32 scan_id_size , bool unload);

     void load_scan_cfg_bus( csc::UINT32 *pScanCfg0, csc::UINT32 *pScanCfg1,
			     csc::UINT32 scan_cfg_size);

     void reset_scan_cfg_bus_VMC_VLD_CSR();

     void setScanMode( csc::UINT32 scanMode );

     csc::UINT32 getChanScanType(csc::UINT32 mc_num,csc::UINT32 chan);

     csc::UINT32 getChanScanBusID(csc::UINT32 mc_num,csc::UINT32 chan);

     csc::UINT32 getScanBusCount(csc::UINT32 mc_num);

     void findScanChanList( 
						const std::vector<csc::Channel>& vecChannel,
                        std::vector<csc::Channel>& scanChanList,
                        std::vector<csc::UINT32> & scanChanBit,
						std::vector<csc::UINT32> & scanBusID,
                        std::vector<csc::UINT32> & scanChanType
                        );
     void readScanBusID2BusAddr(const csc::VecMemAddr addr,csc::UINT32 mc_num, 
                                std::map<csc::UINT32, csc::UINT32>&scanID2Addr);
     void scrambleScanBusAddr2ScanID( 
                        const csc::VecMemAddr scanStartAddr,
                        std::vector<csc::Channel>& scanChanList,
						std::vector<csc::UINT32> & scanBusID,
                        std::vector<csc::UINT32> & scanBusAddr
                        );


     void readScanShiftDataBlock( csc::UINT32* pOmni0Scan, csc::UINT32* pOmni1Scan, 
                             csc::UINT32 offset, csc::UINT32 length,csc::Channel scanChan, 
                             csc::UINT32 scanBusAddr,
                             std::vector<unsigned char>& bits);

     void readVecScanShiftDataBlock(CSCCP_VecScan *pVecRec);


     void reset_cgen_csr();


     void set_PVC_RUN_Base( csc::UINT32 value );


     // Sequencer status flag clear
     void seVMC_Stat_Flg_Clr( csc::UINT32 value );

     // Sequencer status flag set
     void setVMC_Stat_Flg_Set( csc::UINT32 value );

     // get VMC sequencer status register
     csc::UINT32 getVMC_Stat_Flg( csc::UINT32 mc_num );

     // set sequencer trigger flag enabl/disablee bit
     void setVMC_Trig_Flg_En( csc::UINT32 value );


     // this api supports for VMC firmware only
     // It reads, modify for both mc in same boards
     void setFC_Start( csc::VecMemAddr vecAddr, csc::UINT32 value );


     // this api supports for VMC firmware only
     // It reads, modify for both mc in same boards
     void setFC_End( csc::VecMemAddr vecAddr, csc::UINT32 value );


     // this api supports for VMC firmware only
     // It reads, modify for both mc in same boards
     void setDC_Start( csc::VecMemAddr vecAddr, csc::UINT32 value );


     // this api supports for VMC firmware only
     // It reads, modify for both mc in same boards
     void setDC_End( csc::VecMemAddr vecAddr, csc::UINT32 value );


     // this is for UOD to set start/end at same loc.
     void setDC_Start_End( csc::VecMemAddr vecAddr, csc::UINT32 startvalue, csc::UINT32 endvalue );


     csc::UINT32 getTset( csc::VecMemAddr vecAddr, csc::UINT32 mc_num );


     void getTsetFset(csc::VecMemAddr vecAddr, csc::UINT32 mc_num,  csc::UINT32& uiTsetFset);


     // VMC lockup checking 
     void VMCLockupChecking(csc::UINT32 mc_num);

     void hard_reset_cgen_csr();

     void enable_enhanced_dcm_filter();

     void set_dcm_capture_attribute(csc::UINT32 ctrlBit, int mc_num = 3);

     csc::UINT32 get_dcm_capture_attribute(int mc_num = 3);

     void set_dcm_arm_ctrl(csc::UINT32 ctrlBit);

     csc::UINT32 get_dcm_arm_ctrl();

     void set_dcm_trig_ctrl(csc::UINT32 ctrlBit);

     csc::UINT32 get_dcm_trig_ctrl();

     void reset_dcm_arm_trig();

     void set_dcm_stop_counter(csc::UINT32 stopCounter);

     csc::UINT32 get_dcm_stop_counter();

     void enable_dcm_stop_counter();

     void disable_dcm_stop_counter();

     csc::UINT32 get_dcm_stop_counter_status();

    void set_dcm_arm_addr(unsigned long long vMemAddr);

    csc::UINT32 get_dcm_arm_addr();

    void set_dcm_trig_cycle(csc::UINT32 cycle);

    csc::UINT32 get_dcm_trig_cycle();

    void set_dcm_qualify_mode(csc::UINT32 mode);


    void resetDeserializer();

    void configDeserializer( unsigned int wordSize,
                             bool endianMode,
                             unsigned int* arrDES   );


    void setupFrameSignal(unsigned int* arrDES);


    void disableDeserializers();

    void enableDeserializerMode();

    void setDESOutputFilter( csc::UINT32 mc_num, std::vector<csc::UINT32> vecDesNum );

    void setDESSeqNum( bool enableFlag, csc::UINT32 seqNum );

    csc::VecMemAddr loadUODVectors(csc::UINT32* pvsBuf,csc::UINT32 startAddr, csc::UINT32 pvs_size);
    csc::VecMemAddr loadUODScanVectors(csc::UINT32* svsBuf,csc::UINT32 startAddr, csc::UINT32 svsSize);

    void set_vmc_ignore_fail_count(csc::UINT32 ignoreCount);

    csc::UINT32 get_vmc_ignore_fail_count();

    void set_vmc_ignore_fail_count_enable(bool flag);

    bool get_vmc_ignore_fail_count_enable();

    void set_vmc_trigger_on_count(csc::UINT32 trigCount);

    csc::UINT32 get_vmc_trigger_on_count();

    void set_vmc_trigger_on_count_enable(bool flag);

    bool get_vmc_trigger_on_count_enable();

    void set_vmc_max_fail_mode_enable(bool flag);

    bool get_vmc_max_fail_mode_enable();

    void connect_pattern_trigger(csc::UINT32 vmcNum, csc::UINT32 eventLine, bool isPGMaster);

    void disconnect_pattern_trigger(csc::UINT32 vmcNum, csc::UINT32 eventLine);

    void set_vmc_stop_on_fail_enable(bool flag);

    bool get_vmc_stop_on_fail_enable();

    void set_vmc_fcc_register_enable(bool flag);

    bool get_vmc_fcc_register_enable();

    void set_vmc_ignore_fail_toggle_enable(bool flag);

    bool get_vmc_ignore_fail_toggle_enable();

    void set_vmc_match_cycle_count_disable(bool flag);

    bool get_vmc_match_cycle_count_disable();

    csc::UINT32 get_vmc_test_cycle_counter();

    csc::UINT32 get_vmc_seq_curr_iptr();

	csc::UINT32 get_vmc_inhibit_cycle_counter();

    csc::UINT32 get_vmc_pin_fail_counter(csc::UINT32 mc_num, csc::UINT32 chan); 

    void get_vmc_pin_fail_flag(std::vector<csc::UINT32> & failFlag);

    void set_timing_stored_state_tset_bitmap(const std::vector<csc::UINT32> & timesets);

    void get_timing_stored_state_tset_bitmap(std::vector<csc::UINT32> & timesets);

    void set_timing_stored_state_fset_bitmap(const std::vector<csc::UINT32> & formatSets);

    void get_timing_stored_state_fset_bitmap(std::vector<csc::UINT32> & formatSets);

    void start_save_timing_stored_state(csc::VecMemAddr captStartAddr, csc::UINT32 mc_num);
    void end_save_timing_stored_state(csc::VecMemAddr captStartAddr, csc::UINT32 mc_num);

    void start_restore_timing_stored_state(csc::VecMemAddr captStartAddr, csc::UINT32 mc_num);
    void end_restore_timing_stored_state(csc::VecMemAddr captStartAddr, csc::UINT32 mc_num);

    void get_num_timing_stored_state_records_transferred(int & records, int & headers);

    void initScanBusID(csc::UINT32 mc_num, const csc::VecMemAddr startAddr, csc::UINT32 numAddr, csc::UINT32 scanBusID );


    void dumpVMC_CGEN();

			      
    bool getFirmwareRev( csc::UINT32 mc_num, csc::UINT32 &major, csc::UINT32 &minor, csc::UINT32 &build );


 private:


   bool waitCleanBIBuffer();


   csc::UINT32 getBIInstBuffDepth();
   
   
   // -------------------------------------------------------------------
   // NAME
   // 
   //      loadVector_3Bit
   // 
   // SYNOPSIS
   // 
   //      void loadVector_3Bit(csc::UINT32 startAddr, char *& arrVecData,
   //                           csc::UINT32 uiWidth,
   //                           csc::UINT32 uiDepth,
   //                           csc::UINT32 mc_num )
   // 
   // RETURN VALUE
   //   
   //      void
   //    
   // ARGUMENTS
   //
   //      IN UINT32 startAddr: starting address of vector memory
   //      IN char *& arrVecData: binary image data to load
   //      IN UINT32 uiWidth: number of byte for width
   //      IN UINT32 uiDepth: number of vector will be loaded
   //      IN UINt32 mc_num:  which omni to be loaded
   //                         Note: DPIN96 has two MC
   //      
   // 
   // DESCRIPTIONS:
   // 
   //      This API loads 3 bit format vector to DPIN96
   // -------------------------------------------------------------------
   void loadVector_3Bit(csc::UINT32 startAddr, char *& arrVecData, csc::UINT32 uiWidth,
			csc::UINT32 uiDepth,csc::UINT32 mc_num);
   
   
   // -------------------------------------------------------------------
   // NAME
   // 
   //      loadVector_vmcstatic
   //
   // 
   // SYNOPSIS
   // 
   //      void loadVector_vmc(csc::UINT32 startAddr, char *& arrVecData,
   //                           csc::UINT32 uiWidth,
   //                           csc::UINT32 uiDepth,
   //                           csc::UINT32 mc_num )
   // 
   // RETURN VALUE
   //   
   //      void
   //    
   // ARGUMENTS
   // 
   //      IN UINT32 startAddr: starting address of vector memory
   //      IN char *& arrVecData: binary image data to load
   //      IN UINT32 uiWidth: number of byte for width
   //      IN UINT32 uiDepth: number of vector will be loaded
   //      IN UINt32 mc_num:  which omni to be loaded
   //                         Note: DPIN96 has two MC
   //      
   // 
   // DESCRIPTIONS:
   //
   //      This API loads vector data to vmc
   // -------------------------------------------------------------------
   void loadVector_vmc(csc::UINT32 startAddr, char *& arrVecData, csc::UINT32 uiWidth,
			csc::UINT32 uiDepth,csc::UINT32 mc_num);
   
   
   // -------------------------------------------------------------------
   // NAME
   // 
   //      readVector_3Bit
   // 
   // SYNOPSIS
   // 
   //      void readVector_3Bit(csc::UINT32 startAddr, char *& arrVecData,
   //                           csc::UINT32 &uiWidth,
   //                           csc::UINT32 uiDepth,
   //                           csc::UINT32 mc_num )
   // 
   // RETURN VALUE
   //   
   //      void
   //    
   // ARGUMENTS
   // 
   //      IN  UINT32 startAddr: starting address of vector memory
   //      OUT char *& arrVecData: buffer for reading vector memory
   //      OUT UINT32 uiWidth: number of byte for width
   //      IN UINT32 uiDepth: number of vector will be loaded
   //      IN UINt32 mc_num:  which omni to be loaded
   //                         Note: DPIN96 has two MC
   //      
   // 
   // DESCRIPTIONS:
   // 
   //      This API read 3 bit format vector to DPIN96
   // -------------------------------------------------------------------
   void readVector_3Bit(csc::UINT32 startAddr, char *& arrVecData, 
			csc::UINT32 &uiWidth,
			csc::UINT32 uiDepth, csc::UINT32 mc_num);


   // -------------------------------------------------------------------
   // NAME
   // 
   //      readVector_vmc
   //
   // SYNOPSIS
   // 
   //      void readVector_vmc(csc::UINT32 startAddr, char *& arrVecData,
   //                           csc::UINT32 &uiWidth,
   //                           csc::UINT32 uiDepth,
   //                           csc::UINT32 mc_num )
   // 
   // RETURN VALUE
   //   
   //      void
   //    
   // ARGUMENTS
   // 
   //      IN  UINT32 startAddr: starting address of vector memory
   //      OUT char *& arrVecData: buffer for reading vector memory
   //      OUT UINT32 uiWidth: number of byte for width
   //      IN UINT32 uiDepth: number of vector will be loaded
   //      IN UINt32 mc_num:  which omni to be loaded
   //                         Note: DPIN96 has two MC
   //      
   // 
   // DESCRIPTIONS:
   // 
   //      This API read vector to DPIN96 VMC
   // -------------------------------------------------------------------
   void readVector_vmc(csc::UINT32 startAddr, char *& arrVecData, 
		       csc::UINT32 &uiWidth,
		       csc::UINT32 uiDepth, csc::UINT32 mc_num);
   



   // ------------------------------------------------------------------
   // NAME:
   //     writeReg
   // 
   // SYNOPSIS:
   //     bool writeReg(csc::UINT32 page, csc::UINT32 addr, csc::UINT32 data )    
   // 
   // RETURN VALUE:
   //     bool
   // 
   // ARGUMENTS:
   // 
   //     IN  csc::UINT32 page          // page select
   //     IN  csc::UINT32 addr          // address
   //     IN  csc::UINT32 data          // data
   // 
   // DESCRIPTIONS:
   //     This method writes a 32 bit data into hardware by caller given
   // address and page
   // 
   // -------------------------------------------------------------------
    bool writeReg(csc::UINT32 page_sel, csc::UINT32 addr, csc::UINT32 data );


    // ------------------------------------------------------------------
    // NAME:
    //     burstWrite
    // 
    // SYNOPSIS:
    //     bool writeReg(csc::UINT32 page, csc::UINT32 addr, csc::UINT32 data )    
    // 
    // RETURN VALUE:
    //     bool
    // 
    // ARGUMENTS:
    // 
    //     IN  csc::UINT32 page          // page select
    //     IN  csc::UINT32 addr          // address
    //     IN  csc::UINT32 nElements   // number of data
    //     IN  csc::UINT32 data          // data
    // 
    // DESCRIPTIONS:
    //     This method burst writes nElements of 32 bit data into hardware by caller given
    // address and page
    // 
    // -------------------------------------------------------------------
    bool burstWrite(csc::UINT32 pageSel, csc::UINT32 addr, csc::UINT32 nElements, 
                    csc::UINT32 *Data);

    // -------------------------------------------------------------------
    // NAME
    // 
    //     busyDRAM
    // 
    // SYNOPSIS
    // 
    //     bool busyDRAM( csc::UINT32 mc_num );
    // 
    // RETURN VALUE
    //
    //      bool
    //    
    // ARGUMENTS
    // 
    //      IN csc::UINT32 mc_num: specify which Memory controller
    // 
    // DESCRIPTIONS:
    // 
    //      This api waits for DRAM busy
    // -------------------------------------------------------------------
    //##ModelId=406B79C9037F
    bool busyDRAM( csc::UINT32 mc_num );

    // -------------------------------------------------------------------
    // NAME
    // 
    //     writeControlDataToMC
    // 
    // SYNOPSIS
    // 
    //     void writeControlDataToMC(UINT32, UINT32*, UINT32)
    // 
    // RETURN VALUE
    //   
    //      none
    //    
    // ARGUMENTS
    // 
    //      IN csc::UINT32 addr : address in DRAM to write
    //      IN csc::UINT32* arrDRAMRec : DRAM record to write (6 words)
    //      IN csc::UINT32 regPage : page register
    // 
    // DESCRIPTIONS:
    // 
    //      This api waits for DRAM busy
    // -------------------------------------------------------------------
    void writeControlDataToMC(const csc::UINT32 addr, csc::UINT32* arrDRAMRec, csc::UINT32 regPage);

    void writeControlDataToMC_3Bits(const csc::UINT32 addr, csc::UINT32* arrDRAMRec, csc::UINT32 regPage);

    void writeControlDataToMC_vmc(const csc::UINT32 addr, csc::UINT32* arrDRAMRec, csc::UINT32 regPage);

    // This api supports for VMC firmare only
    // It design for a fast write of the  partial/(32bits) vector memory change
    // vecAccess is enum keVMC_VEC_ACCESS definition
    void writeVectorMem_vmc( csc::VecMemAddr vecAddr, csc::UINT32 value, csc::UINT32 enum_vecAccess, csc::UINT32 mc_num );
    
    // This api supports for VMC firmare only
    // It design for a fast read of the  partial/(32bits) vector memory
    // vecAccess is enum keVMC_VEC_ACCESS definition
    void readVectorMem_vmc( csc::VecMemAddr vecAddr, csc::UINT32 *pValue, csc::UINT32 enum_vecAccess, csc::UINT32 mc_num );


    csc::UINT32 getPageNum( csc::UINT32 mc_num );


    // check is VMC is in idle state
    bool IsVMCIdle(csc::UINT32 regPage, csc::UINT32& csr_state);


    // VMC lockup checking 
    void CheckVMCLockup(csc::UINT32 regPage, csc::UINT32& csr_state);

    void setupDCMMarkerWithMatchMode(
        CSC::DMD::CSCMatchCaptureMode matchMode,
        CSC::DMD::CSCCaptureMode captureMode,
        csc::UINT32 startAddr,
        csc::UINT32 endAddr,
        csc::UINT32 value);

    // slot
    csc::UINT32  m_uiSlot;

    csc::UINT32  m_uRamIndex;

    csc::teOnlineMode m_testerMode;
                               
    bool m_bOnlineMode;

    const csc::UINT32 DataPack_3bit;

    // keep track the MC Pipe status (Reg MC_CACHE_PIPE_CONTROL)
    // No support for VMC firmware
    bool m_bPipeStatus;

    bool m_bVMC;

    CSCFPGAVersion m_fpga0;
    
    CSCFPGAVersion m_fpga1;

    csc::VecMemAddr m_VMsize;

    csc::UINT32 m_omni0_vpRam0, m_omni0_vpRam1, m_omni1_vpRam0, m_omni1_vpRam1;
    csc::UINT32 m_vmcPage;

    LTXC::Core::InstrumentInfo const *m_pInstInfo;
    LTXC::Core::RegisterBus & m_dmdBus;

    static const unsigned int m_controlCacheSize = 20;
    typedef struct {
	std::pair<csc::UINT32, csc::UINT32*> entry[m_controlCacheSize];
        int nextStore;
        int lastAccess;
    } VMCControlCache;
    VMCControlCache m_controlCache[2]; // one for each VMC

};



#endif
