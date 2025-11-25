//
//******************************************************************************
//
//    CSCOmniPmuVerCal.h
// 	PMU/ADC based Diamond/OMNI vernier cal
//
//------------------------------------------------------------------------------
//
//    Copyright(c) Credence Systems Inc., 2007
//
//------------------------------------------------------------------------------


#if !defined( __CSC_OMNI_PMU_VER_CAL_H__ )
#define __CSC_OMNI_PMU_VER_CAL_H__



#include "CSCDynamicFormatLogic.h"

#define U32 csc::UINT32
#define U64 csc::UINT64
#define CHAN_PER_LINE 8


namespace CSC {
	namespace Diag {

		class CSCOmniPmuVerCal  : public CSCDynamicFormatLogic{
			public:
				CSCOmniPmuVerCal();
				~CSCOmniPmuVerCal();
				teDiagResult Test();
			private:
				int TGsAttempted ;
				bool quickCalFlag ;
				int spike_cnt;
				double ERR[S_TG_ALL_VRN_CAL_RAM];
				int pico_ps[5], nano_ps[32];
				std::vector<tgCalData> CalDataBuffer ;
				tgCalData curTGcalData ;
				double cal_cvrn_range;
				double cal_cvrn_per;
				double cal_cvrn_t1;
				double cal_cvrn_t2;
				double cal_cvrn_t3;
				double cal_cvrn_vil;
				double cal_cvrn_vih;
				double cal_cvrn_vol;
				double cal_cvrn_voh;
				double t_adc;
				double periodParameter ;
				int adcSamplesParameter ;
				bool repeatTapMeasureFlag ;
				int repeatChannelParameter ;
				int repeatEdgeParameter ;
				int repeatTapParameter ;
				int repeatDriveSideVernierParameter ;
				int currentChannel ;
				RtTgEdge currentEdge ;
				int currentVernierTap ;
				TDrvExp currentVernierSide ;
				int repeatMeasureCount ;
				bool FirstOfMeasurements ;
				int iChansToRun ;

				int setup_uram();
				bool VernierCal();
				int runTask();
				void registerTask();
				void Diag_cleanup();

				bool validateCal();
				void chart(double ERR[], U32 size, double step);
				double average(double v[], U32 n);
				void write_ver_file_xml();
				void delay(U32 ticks);
				double adcMeasVolt(int samples );
				double stdev(double v[], U32 n);
				int pico_dly(int x);
				int nano_dly(int x);
				void chan_connect(int ch);
				void adc_setups();
				void LoadCalToHW(U32 ch, TDrvExp drv_exp, RtTgEdge edge, bool valid);
				void rt_BestFit3(int nano_v[], int pico_v[], U32 cvrn[]);
				void _init_cal_cvrn(U32 cur_ch, double t);
				void cfg_cal_cvrn_setup(bool normal_ch);
				double VernierCalstdev(double v[], U32 n);
				double cd_meas_ex(U32 samples);
				double ex_meas_pg_burst_delay(U32 start_addr, U32 samples);
				double measure_cvrn(int edge, int step);
				double _measure_cvrn(int edge, int step);
				void init_cal_cvrn(U32 cur_ch, double t);
				void ld_residue_val(U32 chan, TDrvExp drv_exp, RtTgEdge edge,int val);
				bool get_ref_measurements(U32 ch, TDrvExp drv_exp, RtTgEdge edge, double *Vref_1p25ns, double *Vref_0ns);
				bool do_cal_vernier(U32 * cal_vplist, TDrvExp drv_exp, RtTgEdge edge);
				void init_deskew_rams(U32 * vplist, U32 val);
				bool cal_cvrn(U32 *vplist, TDrvExp drv_exp, RtTgEdge edge);
				bool cal_drv_cvrn_t1();
				bool cal_drv_cvrn_t2();
				bool cal_drv_cvrn_t3();
				bool cal_drv_cvrn_t4();
				bool cal_exp_cvrn_t1();
				bool cal_exp_cvrn_t2();
				bool cal_exp_cvrn_t3();
				bool cal_exp_cvrn_t4();
				void getParameters();
				bool repeatConditions();
                                void writeToEeprom();
		};
	} // name space Diag
} // namespace CSC

#endif // __CSC_OMNI_PMU_VER_CAL_H__

