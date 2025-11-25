#pragma once
//******************************************************************************
//
//    CSCADCControllerDiag.h
//
//------------------------------------------------------------------------------
//
//    Copyright(c) Credence Systems Inc., 2007
//
//------------------------------------------------------------------------------


#if !defined( __CSC_ADC_CONTROLLER_DIAG_H__ )
#define __CSC_ADC_CONTROLLER_DIAG_H__



#include "CSCDynamicFormatLogic.h"
#include "CSCDts.h"

#define U32 csc::UINT32
#define U64 csc::UINT64
#define CHAN_PER_LINE 8
#define CVRN_STEPS S_TG_A_DRV_VRN_CAL_RAM

#define DTS_PER 80.0e-9
// #define DTS_DELAYS_PER_VER	37
// #define DTS_THRESHOLD (DTS_VIH+DTS_VIL)/4.0
#define DIS_EDGE ((RtTgFmt)0x40)
#define DTSAVR	0
#define DTSMIN	1
#define DTSRNG	2
#define DTSJIT	3

//busleaktest
      static const unsigned int CAL_RES_1M_TO_SH   = 0x1;



//busleaktest

class CSCDPIN96CardImp;
class CSCTHConfigMap;
class CSCMessageDriverInterface;
class CSCDPIN96DCMScramble;


namespace CSC {
	namespace Diag {
		class CSCADCControllerDiag  : public CSCDynamicFormatLogic {
			public:
				CSCADCControllerDiag();
				~CSCADCControllerDiag();
				teDiagResult Test();
                void UpdateCharParams();

			private:
				string m_DtsDev;
				CSCDts* pDts ;
				bool bSkipDrvSide ;
				bool bSkipExpSide ;
				bool bSkipT1 ;
				bool bSkipT2 ;
				bool bSkipT3 ;
				bool bSkipT4 ;
				bool bUseList ;
 				int iThisChanOnly ;
				bool RunOldMethod ;
				bool relayLBpresent ;
//				bool DtsVernierCalVerifyOld();
			//	int runTask();
		//		void registerTask();
				void Diag_cleanup();
				string dumpfile_path;
				bool bUseDumpfile;
                                bool ADCEnhancementPresent;


struct adcMeasurements {
        double average;
        double jitter;
        double minimum;
        double maximum;
};



//busleaktest

       CSCTHConfigMap *            p_THConfig;
       CSCMessageDriverInterface * p_MsgIf ;

       csc::UINT32                 p_slot;

       csc::UINT32                 m_boardOffset;

       csc::teOnlineMode m_testerMode;
       CSCDPIN96DCMScramble *m_pDCMScramble;

       csc::UINT32                 p_currentSlot;
       csc::UINT32                 p_currentBoard;

       CSCDPIN96CardImp *          p_srv;


       std::stringstream           sout;
       csc::UINT32                 m_swRESstate;

      void init(unsigned int slot);
      void localInit(void);
      void registerTask();
      int  runTask();
      bool setCalResRelays(const bool state,
                                csc::UINT32 whichResistors);



     bool registerTests();
     bool dataProcessingTests();
     bool FIFOTests();
                            U32 reg_test(U32 address1, U32 mask1, U32 mask2, U32 data1,
                                             U32 data2);


                            void reg_write(U32 address, U32 data);
                            void reg_multi_write(U32 address, U32 data, int repeat);
                             U32 reg_read(U32 address);
                            U32 adder_test(U32 operand1, U32 operand2, U32 expectedResult);



                                void adcMeasureAvgInit();
				void getParams();
//				void dtsCvrnData_t1();
//				void dtsCvrnData(RtTgEdge edge, CdCalDir dir);
				int getNumOfChans(char* fl, U32* vp);
				void applyBestfit(U32* vp, int edgeIdx);
                                bool getAvgData(double * base);



		};
	} // name space Diag
} // namespace CSC

#endif // __CSC_ADC_CONTROLLER_DIAG_H__

