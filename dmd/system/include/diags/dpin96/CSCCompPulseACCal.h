//
//******************************************************************************
//
//    CSCCompPulseACCal.h
// 	Channel to Channel Deskew class
//
//------------------------------------------------------------------------------
//
//    Copyright(c) Credence Systems Inc., 2007
//
//------------------------------------------------------------------------------


#if !defined( __CSC_COMPP_CAL_H__ )
#define __CSC_COMPP_CAL_H__



#include "CSCDynamicFormatLogic.h"

#define U32 csc::UINT32 
#define U64 csc::UINT64

#define OPTOFET_DROP 0	// Kalos (.05*V_SWING)
#define PARASITIC_DROP 0.045*V_SWING	// /u/ochitaya/DiamondData/ScanWave/ScanWave00634002S.xls tab
					// 4002SCloseELEHNegPulse and 4002SCloseELEHPosPulse
					// avr of overshoot above 1V for pos pulse and undershoot
					// below 1V for negative pulse
#define HI_PORTION 0.5
#define LO_PORTION (1 - HI_PORTION)
#define V_LOW (V_SWING * .085)		// /u/ochitaya/DiamondData/ScanWave/ScanWave00634002S.xls tab
					// 'Compound Rising Step' shows post-rising step steady state @ 1.83V
					// leaving .17V to the 2V level which is .085 from 2V.
					// .64 seem to minimize DH-DL offset, in combination with
					// a parasitic drop of .2V.
#define V_RISE_STEP  ((V_SWING - V_LOW) * LO_PORTION ) //.1 here and .2 in falling step makes about 
							//250ps DH-DL skew vs. 250ps EH-EL skew
							//without these, DH-DL is about 450ps while
							//EH-EL (unterminated) is only 100ps.
							//all the above is observed through
							//averages...
#define V_POS_PULSE (( V_SWING / 2.0 + PARASITIC_DROP ) * HI_PORTION + V_LOW * LO_PORTION ) 
#define V_NEG_PULSE V_SWING - V_POS_PULSE
#define V_NEG_PULSE_DD1096_32 1.5805 //derived from scan_wave picture...
#define V_FALL_STEP  ( V_SWING - V_RISE_STEP )

namespace CSC {
	namespace Diag { 
		
		class CSCCompPulseACCal  : public CSCDynamicFormatLogic{
		public:
			CSCCompPulseACCal();
			~CSCCompPulseACCal();
			teDiagResult Test(); 
			void search_callback (U32 *fails);
			void step_lead_callback (U32 *fails);
			void pulse_lead_callback (U32 *fails);
			void UpdateCharParams();

		private:
			int m_TraceLength;
			int m_OverrideLevels;

			char dpin96PN[10] ;
			unsigned int AcCalLBpartNum ;
			bool shortCal ;
			int iteration ; 
			U32 InitDrvCalRam; 
			int allPins ;
			int runTask();
			void registerTask();
			bool AcCal();
			void OverrideLevels();
			void levels();
			void setInitDrvCalRam();
			void initForAcCalLoadBoard();
			void reportBaseLevels();
			void getParams();
			bool search_pulse (U32 drv_f, U32 cmp_f, const char *hdr3, double *widths);
			bool measure_width(RtTgEdge edge, double *widths, rt_search_callback callback, bool lo_pass);
			bool do_compound_deskew();
			void compare_levels (double vol, double voh);
			bool search_step(RtTgFmt drv_fmt, RtTgFmt cmp_fmt, const char *hdr3, double pulse, double base[4][MAX_CH_QTY], 
					 double *width, double lead_skew);
			void setup_search (RtTgEdge edge, RtTgFmt fmt, SEARCH *srch, double *base);
			
			bool datalog_tweak (double *times);
			void wrAvgs2CalRam (double *val, int qty);
		};
	} // name space Diag
} // namespace CSC

#endif // __CSC_COMPP_CAL_H__ 

