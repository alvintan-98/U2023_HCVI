//******************************************************************************
//
//    CSCDtsVernierCalVerify.h
//
//------------------------------------------------------------------------------
//
//    Copyright(c) Credence Systems Inc., 2007
//
//------------------------------------------------------------------------------


#if !defined( __CSC_DTS_VERNIER_CAL_VERIFY_H__ )
#define __CSC_DTS_VERNIER_CAL_VERIFY_H__



#include "CSCDynamicFormatLogic.h"
#include "CSCDts.h"
#include "CSCRelayBoard.h"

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



namespace CSC {
	namespace Diag {

		class CSCDtsVernierCalVerify  : public CSCDynamicFormatLogic{
			public:
				CSCDtsVernierCalVerify();
				~CSCDtsVernierCalVerify();
				teDiagResult Test();
			private:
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
				bool DtsVernierCalVerify();
				int runTask();
				void registerTask();
				void Diag_cleanup();
				string dumpfile_path;
				bool bUseDumpfile;
                string m_DtsDev;
                bool m_UseDtsDev;
                int m_SmcChannelList;
                bool m_UseSmcChannelList;

				int chanIdx(int in) ;
				void UpdateCharParams();
				bool dtsCvrnData(RtTgEdge edge, CdCalDir dir, CSCRelayBoard &Rbd);
				void dts_rwCvrnPallette(int chan, RtTgEdge edge, CdCalDir dir, U32* pallette , int read );
				int getNumOfChans(char* fl, U32* vp);
				void getOfflinePallette(RtTgEdge edge, CdCalDir dir, std::shared_ptr<U32> users_vp);
				void loadDelays(int files, U32* lvp, char* fl, int dly_tap);
				void fillInDelays(U32* vp, std::shared_ptr<U32> users_vp, CdCalDir dir);
				int chanInVp(U32 chan, U32* vp);
				void bestFit(int nano_v[], int pico_v[], U32 cvrn[], int chn);
				void applyBestfit(std::shared_ptr<U32> vp, int edgeIdx);
				void common_init(CdCalDir dir);
				void dts_pattern();
				void clr_cal_ram();
				void clr_cal_reg();
				void dts_vernier_in_use(U32 vp, CdCalDir dir);
				DTS_STATUS dtsInitPW(int samples, double threshold);
				void dts_pw_tim_fmt(RtTgEdge edge, U32 chan);
				void dts_loadCvrnVal(int chan, int val, RtTgEdge edge, CdCalDir dir);
				void getOfflineDelay ( struct dtsMeasurements* dtsMeasureData , U32 val, int chan, CdCalDir dir );
				void writeFile(RtTgEdge edge, CdCalDir dir, int chans, U32* vplist);
				void outJit(U32* vp, RtTgEdge edge, CdCalDir dir, const U32 chans);
				void levelsAllCh();

		};
	} // name space Diag
} // namespace CSC

#endif // __CSC_DTS_VERNIER_CAL_VERIFY_H__

