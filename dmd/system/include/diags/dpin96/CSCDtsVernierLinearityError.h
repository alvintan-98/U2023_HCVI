//******************************************************************************
//
//    CSCDtsVernierLinearityError.h
//
//------------------------------------------------------------------------------
//
//    Copyright(c) Credence Systems Inc., 2007
//
//------------------------------------------------------------------------------


#if !defined( __CSC_DTS_VERNIER_LIN_ERROR_H__ )
#define __CSC_DTS_VERNIER_LIN_ERROR_H__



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

namespace CSC {
	namespace Diag { 
		
		class CSCDtsVernierLinearityError  : public CSCDynamicFormatLogic{
			public:
				CSCDtsVernierLinearityError();
				~CSCDtsVernierLinearityError();
				teDiagResult Test();
				void dts_restart();
			private:
				int m_SkipAfterSoManyChans;

				CSCDts* pDts ;
				bool bSkipDrvSide ;
				bool bSkipExpSide ;
				int iThisChanOnly ;
				bool DtsVernierLinErrs();
				int runTask();
				void registerTask();
				void Diag_cleanup();

				void getParams();
				void UpdateCharParams();
				void dtsCvrnData_t1();
				bool dtsCvrnData();
				DTS_STATUS common_init();
				void dts_pattern();
				void clr_cal_ram();
				void clr_cal_reg();
				void dts_vernier_in_use(U32 vp, CdCalDir dir);
				DTS_STATUS dtsInitPW(int samples, double threshold);
				void dts_pw_fmt(RtTgEdge edge, U32 chan);
				void dts_pw_tim();
				void dts_levels(U32 chan);
				void Dibu12Vps(int on ); // 0 shuts off, otherwise on
				bool process_dts_data(const char* tmp_buf, int chan, RtTgEdge edge, CdCalDir dir);
		};
	} // name space Diag
} // namespace CSC

#endif // __CSC_DTS_VERNIER_CAL_VERIFY_H
