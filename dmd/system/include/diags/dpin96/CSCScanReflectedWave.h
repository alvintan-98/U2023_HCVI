//
//******************************************************************************
//
//    CSCScanReflectedWave.h
// 	Diag class that contains routine to help characterize wave forms
// 	seen by OMNIs compare inputs. Typically this would be run with
// 	AC Cal load board mounted on the DUT connector
// 	
//
//------------------------------------------------------------------------------
//
//    Copyright(c) Credence Systems Inc., 2007
//
//------------------------------------------------------------------------------


#if !defined( __CSC_ScanReflectedWave_H__ )
#define __CSC_ScanReflectedWave_H__



#include "CSCDynamicFormatLogic.h"

#define U32 csc::UINT32 
#define U64 csc::UINT64
#define CHAN_PER_LINE 8

namespace CSC {
	namespace Diag { 
		class CSCScanReflectedWave  : public CSCDynamicFormatLogic{
			public:
				CSCScanReflectedWave();
				~CSCScanReflectedWave();
				teDiagResult Test();
				void scan_callback_eh (csc::UINT32 *fails);
				void scan_callback_el (csc::UINT32 *fails);

			private:
				double vih, vil, plolim, philim, ptimeStep;
				int allPins, getCalValuesFromRecentCompPulsACCal ;
				RtTgEdge pos_pulse_drv, pos_pulse_exp ;
				U32 scan_loops ;
                                double scan_levels [MAX_CH_QTY];
                                RtTgEdge drv_edge, cmp_edge;
				int ScanLoops;
				double lowLimitOffset, PulseWidthInNs ;
				U32 utilFset;

				// int setup_uram();
				// void timingAndFormats();
				// bool TsetOmniOnly();
				int runTask();
				void registerTask();
				void Diag_cleanup();

				bool scanWave();
				bool scan_waveform (CdCpPattern pat, RtTgFmt drv_fmt, RtTgFmt cmp_fmt, const char *heading);
				void getParams();
				void UpdateCharParams();
				void validate_edges();
				void setup_pe(pe_levels& levels);
				void storeData(U32 sample);
				void write_file(U32 samples, double start, double step, char* hdr);
		};
	} // name space Diag
} // namespace CSC

#endif // __CSC_ScanReflectedWave_H__ 

