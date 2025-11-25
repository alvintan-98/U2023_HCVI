//
//******************************************************************************
//
//    CSCDrvCmpThruEvenOddLB.h
//
//------------------------------------------------------------------------------
//
//    Copyright(c) Credence Systems Inc., 2007
//
//------------------------------------------------------------------------------


#if !defined( __CSC_DRV_CMP_EVEN_ODD_H__ )
#define __CSC_DRV_CMP_EVEN_ODD_H__



#include "CSCDynamicFormatLogic.h"

#define U32 csc::UINT32
#define U64 csc::UINT64
#define CHAN_PER_LINE 8
#define LOOPVAL	256


namespace CSC {
	namespace Diag {

		class CSCDrvCmpThruEvenOddLB  : public CSCDynamicFormatLogic{
			public:
				CSCDrvCmpThruEvenOddLB();
				~CSCDrvCmpThruEvenOddLB();
				teDiagResult Test();
				void searchAction(U32 *fail_count);
			private:
				double minEL, minELu, maxEL, maxELu;
				double minEH, minEHu, maxEH, maxEHu;
				int allPins ;
				int compStep ;
				bool getCalValuesFromRecentCompPulsACCal ;
                                SEARCH _SearchPk;
                                RtTgEdge srch_Edge ;
                                double Reference[N_BOARD_CHNL] ;
                                U32 Even_chans[N_BOARD_CHNL/2+1], Odd_chans[N_BOARD_CHNL/2+1];
                                double Mfeot[N_TIMING_EDGES][N_CHNL], Mfeou[N_TIMING_EDGES][N_CHNL] ;
				double Mreot[N_TIMING_EDGES][N_CHNL], Mreou[N_TIMING_EDGES][N_CHNL] ;

				int runTask();
				void registerTask();
				bool MeasureEvenOdd();
				void eo_pattern();
				void vp_sort(U32* even_chans, U32* odd_chans);
				void init_search(double* reference, U32* vp);
				void eo_levels(RtTgFmt fmt, int term);
				void eo_tim(int even_drv, RtTgEdge t, RtTgFmt fmt , int term );
				void e_eo_tim(U32* vp, RtTgEdge t, RtTgFmt fmt, int term);
				void d_eo_tim(U32* vp, RtTgEdge t, RtTgFmt fmt);
				void load_data(RtTgEdge t, int term, int fmt, U32* vp, double* buf,const char* comment);
				void getParams();
				void UpdateCharParams();
				void initData();
		};
	} // name space Diag
} // namespace CSC

#endif // __DRV_CMP_EVEN_ODD_H__

