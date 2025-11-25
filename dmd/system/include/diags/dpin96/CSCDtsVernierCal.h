//******************************************************************************
//
//    CSCDtsVernierCal.h
//
//------------------------------------------------------------------------------
//
//    Copyright(c) Credence Systems Inc., 2008
//
//------------------------------------------------------------------------------


#if !defined( __CSC_DTS_VERNIER_CAL_H__ )
#define __CSC_DTS_VERNIER_CAL_H__



#include "CSCDynamicFormatLogic.h"
// <SPR_128261>
// added for resolving conflict name ERR beetwen include/diag/dpin96/ni488.h
// and /vobs/objects/include/user/Err.h files - line 348 "extern UTL_ERR ERR"
#undef ERR
#include "CSCDts.h"
#include <memory>


class CTaskBase;
class CSCDCCalUtil;
class CSCSDPIN96Nvm;

#define U32 csc::UINT32
#define U64 csc::UINT64
#define CVRN_STEPS S_TG_A_DRV_VRN_CAL_RAM
#define DTS_PER 80.0e-9
#define DTS_DELAYS_PER_VER	37
// #define DTS_THRESHOLD (DTS_VIH+DTS_VIL)/4.0
#define DIS_EDGE ((RtTgFmt)0x40)
#define	VERNIER_STEPS S_TG_ALL_VRN_CAL_RAM // 128
#define TG_ARG  (CalDataBuffer[palet_indx].edge==T1)?(Dpin96VernierCalData::TG_A) : \
                (CalDataBuffer[palet_indx].edge==T2)?(Dpin96VernierCalData::TG_B) : \
                (CalDataBuffer[palet_indx].edge==T3)?(Dpin96VernierCalData::TG_C) : \
                        Dpin96VernierCalData::TG_D
#define DE_ARG  (CalDataBuffer[palet_indx].drv_exp==DRV_SIDE)?Dpin96VernierCalData::DRIVE:Dpin96VernierCalData::EXPECT


namespace CSC {
	namespace Diag {


struct dtstgCalData {
	U32 ch;
	bool valid ;
	RtTgEdge edge ;
	TDrvExp drv_exp ;
	U32 Hw_data[S_TG_ALL_VRN_CAL_RAM];
};

		class CSCDtsVernierCal: public CSCDynamicFormatLogic{
			public:
				CSCDtsVernierCal();
				~CSCDtsVernierCal();
				teDiagResult Test();
                           	CSCSDPIN96Nvm *nvm;
				VernierCalStruct curPNcalData;
				void UpdateCharParams();
			private:
				CSCDts* pDts ;
				//CTaskBase* DCInterface ;
                                std::vector<dtstgCalData> CalDataBuffer ;
				dtstgCalData curTGcalData ;
				double Errs[N_BOARD_CHNL][S_TG_ALL_VRN_CAL_RAM];
				bool bSkipDrvSide ;
				bool bSkipExpSide ;
				bool bUseList ;
 				int iThisChanOnly ;
				bool DtsVernierCal(std::shared_ptr<U32> vplist, RtTgEdge edge, TDrvExp drv_exp, bool interactive, int warm);
				int runTask();
				void registerTask();
				void Diag_cleanup();
				string dumpfile_path;
				bool bUseDumpfile;
				void getParams();
				void common_init(TDrvExp drv_exp);
                                void initBufs();
				void dts_pattern();
				void clr_cal_ram();
				void clr_cal_reg();
				void dts_vernier_in_use(U32 vp, TDrvExp drv_exp);
				DTS_STATUS dtsInitPW(int samples, double threshold);
				void dts_pw_tim_fmt(RtTgEdge edge, U32 chan);
				void dts_loadCvrnVal(int chan, int val, RtTgEdge edge, TDrvExp drv_exp);
                                void LoadCalToHW(U32 ch, TDrvExp drv_exp, RtTgEdge edge, bool valid);
				void dts_levels(U32 chan);
				void levelsAllCh();
				void writeToEeprom();
				int pico_dly(U32 chan, int x);
				int nano_dly(U32 chan, int  x);
				int m_gpibAddr;
				int m_flag;
				bool m_gpibAddrStatus;
				bool m_dtsDev_status ;
				string m_dtsDev_buf;
		};
	} // name space Diag
} // namespace CSC

#endif // __CSC_DTS_VERNIER_CAL_VERIFY_H__

