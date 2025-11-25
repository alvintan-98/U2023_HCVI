//
//******************************************************************************
//
//    CSCDtsMeasureC2CSkew.h
// 	Dts Code to measure ch to ch skew
//
//------------------------------------------------------------------------------
//
//    Copyright(c) Credence Systems Inc., 2007
//
//------------------------------------------------------------------------------


#if !defined( __CSC_C2C_SKEW_H__ )
#define __CSC_C2C_SKEW_H__



#include "CSCDynamicFormatLogic.h"
#include "CSCDts.h"

#define U32 csc::UINT32
#define U64 csc::UINT64
#define CHAN_PER_LINE 8


#define REF_CHAN cd_vplist.get()[1]
#define DTS_DSK_PTOP 2.0
#define FAIL_VAL 999.0e-6

namespace CSC {
	namespace Diag {
const double Period = 800e-9 ;
const double REF_SHIFT = 10e-9 ;
		class CSCDtsMeasureC2CSkew  : public CSCDynamicFormatLogic{
			public:
				CSCDtsMeasureC2CSkew();
				~CSCDtsMeasureC2CSkew();
				teDiagResult Test();
			private:
				bool getCalValuesFromRecentCompPulsACCal ;
				FILE* fp ;
				char* DeskewData;
				RtTgFmt Fmt;
				RtTgEdge Edge ;
				int Chan ;
				CSCDts* pDts ;
				int runTask();
				void registerTask();
				void Diag_cleanup();

				void getParams();
				bool dts_measure_deskews();
				void setup_uram();
				void dts_levels(U32 chan, RtTgFmt f);
				void timingAndFormats(U32 chan, RtTgEdge edge, RtTgFmt fmt);
				bool initFile();
				DTS_STATUS dtsInitDsk(int measurements, double threshold );
				int tst_measure_deskew(int chan);
				DTS_STATUS setDtsMeasure(RtTgFmt fmt);
				// int setDtsMode(DtsMode mode);
				void connect(int chan);
				void dualOut(FILE* fp, char* buf);
		};
	} // name space Diag
} // namespace CSC

#endif // __CSC_C2C_SKEW_H__

