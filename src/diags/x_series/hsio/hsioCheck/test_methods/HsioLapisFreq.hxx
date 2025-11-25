///////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2009 by LTX-Credence,        //
//                         Milpitas, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX-Credence reserves all rights, title and interest with respect to        //
//    copying, modification or the distribution of such software programs and     //
//    associated documentation.                                                   //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Module:  HsioLapisFreq.hxx
//
// Purpose: Set timing in Lapis
//
// History:
//			20100225 -ovi c.	- initial version
//
////////////////////////////////////////////////////////////////////////////////////

#ifndef HSIO_LAPIS_FREQ_HXX
#define HSIO_LAPIS_FREQ_HXX

#include "Pgid.hxx"					// EV_Pgid

/*
typedef enum {
	ctrlFunction1,
	ctrlFunction2,
	RisingDeltaFreq,
	FallingDeltaFreq,
	RisingSweepRampRate,
	FallingSweepRampRate,
	ProfileCtrl0,
	ProfileCtrl1,
	ProfileCtrl2,
	ProfileCtrl3,
	ProfileCtrl4,
	ProfileCtrl5,
	ProfileCtrl6,
	ProfileCtrl7,
	SerialPortConfig = 0x010,
	PowerDownAndReset,
	SystemClkCtrl,
	CmosOutDivider,
	FreqTuningWord,
	doublerDrivers,
	DacCal,
	SpurACtrl,
	noOp	= 0xffff
} ddsInstructions ;
*/

typedef unsigned int uInt ;


class HsioLapisFreq {
	public:
	HsioLapisFreq();
	~HsioLapisFreq();
	private:
		//these are being calculated by calcMoons()
		uInt txfifo_wrcnt;
		uInt txfifo_rdcnt ;
		uInt sysclk_div ;
		uInt MOONREF_period ;
		uInt MOON40_period ;
		uInt MOON40_sync_period ;
		uInt MOON16_period ;
		uInt MOON20_period ;
		uInt MOON16_tx_phase ;
		uInt MOON40_txp_phase ;
		uInt MOON16_tx_offset ;
		uInt MOON16_rx_phase ;
		uInt MOON16_rx_offset ;
		uInt MOON20_rx_phase ;
		uInt MOON20_rx_offset ;
		uInt MOON40_rx_offset ;
		uInt MOON40_rx_latency ;
		uInt MOON40_sync_offset ;
		uInt MOON40_sync_onphase ;
		uInt MOON40_sync_phaseoff ;
		uInt MOONREF_offset ;
		uInt tx_latency_ps ;
		uInt MOON40_tx_latency ;
		uInt TIMEOUT_NS ;
		EV_Pgid oneSlot, pg, pgSlots ;
		bool m_CalledFromPatternLoader ; //false if setFreq is called directly

		void setPgs(EV_Pgid pg, EV_Pgid pgSlots );
		bool validFreq(double ref, double lapisFreq, int lapisSubRate, int m, int n );
		bool calcParams(double Freq, uInt* m_count, uInt* n_count,
							double* refClk, bool* hiRange, uInt* lapisSubRate );
		bool calc2ndParams(double Freq, double refClk,
							uInt* m_count, uInt* n_count,
							bool* hiRange, uInt* lapisSubrate );
		bool _setFreq(EV_Pgid pins, double Freq, bool bistStart=false);
		bool setPotomac(EV_Pgid pins, double refClk, uInt m_count, uInt n_count);
		inline bool freqLimitsOK(double Freq);

	public:
		bool setFreq(int Slot, EV_Pgid pins, double Freq, bool bistStart=false);
		bool setFreq(EV_Pgid pins, double Freq, bool bistStart=false);
		bool setDualFreq(EV_Pgid pins1, double Freq1, EV_Pgid pins2, double Freq2, bool bistStart=false); //use this to share refClk in case
																//of dual timing domain, Lapis' running
																//at different speed
};

#endif
