
                                                                               //
//          Confidential and Proprietary.  Copyright 2009 by LTX-Credence,        //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX-Credence reserves all rights, title and interest with respect to        //
//    copying, modification or the distribution of such software programs and     //
//    associated documentation.                                                   //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Module: patLoadTestCases.cxx
//
// Purpose: contains modules used to test the DCV pattern loader
//
// History:
//          modeled after 2009/09/16 Adel Sawaya.
//
////////////////////////////////////////////////////////////////////////////////////

#include "patLoadTestCases.hxx"
#include "include/etic/EVe_TestPins.hxx"
#include "include/etic/EVe_VoltagePs.hxx"
#include "include/etic/EVe_WriteFloat.hxx"
#include "include/gpib.hxx"
#include "include/etic/EVe_VXControl.hxx"
#include "include/hp34401a.hxx"
#include "include/etic/EVe_WriteInt.hxx"
#include "include/etic/EVe_VoltageAdc.hxx"
#include "include/etic/EVe_VoltageCalibrator.hxx"
#include "include/etic/EVe_VoltagePmu.hxx"
#include "include/hp3458a.hxx"
#include "include/etic/BaseEtic.hxx"
#include "include/etic/EVe_TestPinType.hxx"
#include "HsioLapisFreq.hxx"

#include "LbSupport.h"          // For LbLogHeader()
#include <sstream>
#include "HsioDcvPattern.hxx"
#include "etic/EVe_SerdesConnect.hxx"

static char message[1024] ;
static char serialNum[256] ;
static const int baseAllPins = UTL_GetFirstHsioResource();
static const char offline[] = "OFFLINE" ;
enum  eyemaskpts{ EYE_MASK_2PT=2, EYE_MASK_4PT, EYE_MASK_6PT } eyeMaskPoints ;//also number of strobes

typedef struct {
	bool present ;
	double freq;
	bool laneStatusT0min ;
	bool laneStatusT0max ;
	bool laneStatusT1min ;
	bool laneStatusT1max ;
	bool laneStatusT2min ;
	bool laneStatusT2max ;
	bool laneStatusT3min ;
	bool laneStatusT3max ;
	int fcountT0min ;
	int fcountT0max ;
	int fcountT1min ;
	int fcountT1max ;
	int fcountT2min ;
	int fcountT2max ;
	int fcountT3min ;
	int fcountT3max ;
	int step1stFailT0min ;
	int step1stFailT0max ;
	int step1stFailT1min ;
	int step1stFailT1max ;
	int step1stFailT2min ;
	int step1stFailT2max ;
	int step1stFailT3min ;
	int step1stFailT3max ;
}laneStats;

static const char*
getSerialNum(int tcn)
{
    UTL_RESOURCE_MANAGER* utl = UTL_RESOURCE_MANAGER::instance();
    StiFlashHeader eeprom;
    int slot, datalogPin;

    if (tcn < HSIOTX1P)
        tcn += HSIOTX1P;
    utl->GetSlotAndChannel(tcn, slot, datalogPin);
    if (EVt_CONNECTED_TO_TESTER && (StiHsio::ReadEEPromHeader(slot, eeprom) != STISTATUS_ERROR)){
        strcpy(serialNum, eeprom.GetSerialNumber()) ;
		return serialNum ;
	}
    return offline ;
}
static void outFreq(double txFreq, double rxFreq)
{
	sprintf(message, "TX frequency %gMHz RX frequency %gMHz\n", txFreq/1e6, rxFreq/1e6 );
	tester->DLogTestMessage(1, message);
}

static bool
prbsBitStream(int prbstype, unsigned int seed, bool invert, unsigned int symbols, unsigned int* buf)
{
	unsigned int seedMask, maskOutLsb, feedBackBit1, feedBackBit2, shiftFB1, shiftFB2, i, a, b, c, numOfBits ;
	numOfBits = 10 * symbols ;
	switch ( prbstype ) {
		case 7 :
			seedMask     = 0x7f ;
			maskOutLsb   = 0x7e ;
			shiftFB1 = 6 ;
			shiftFB2 = 5 ;
			break;
		case 15 :
			seedMask     = 0x7fff ;
			maskOutLsb   = 0x7ffe ;
			shiftFB1 = 14 ;
			shiftFB2 = 13 ;
			break;
		case 23 :
			seedMask     = 0x7fffff ;
			maskOutLsb   = 0x7ffffe ;
			shiftFB1 = 22 ;
			shiftFB2 = 17 ;
			break;
		case 31 :
			seedMask     = 0x7fffffff ;
			maskOutLsb   = 0x7ffffffe ;
			shiftFB1 = 30 ;
			shiftFB2 = 27 ;
			break;
		default:
			sprintf(message, "prbs %d not supported\n", prbstype ) ;
			tester->DLogTestMessage(1, message);
			return false ;
	}
	feedBackBit1 = 0x1 << shiftFB1 ;
	feedBackBit2 = 0x1 << shiftFB2 ;
	seed &= seedMask ;
	sprintf(message, "in prbsBitStream %s pattern\n",(invert)?"inverted":"non-inverted");
	// tester->DLogTestMessage(1, message);
	for ( i = 0 ; i <  numOfBits ; i++ ){
		int bit = ( seed&feedBackBit1 ) >> shiftFB1 ;
		if ( invert ) if ( bit == 0 ) bit = 1 ; else bit = 0 ;
		sprintf(message, "%1d", bit );
		// tester->DLogTestMessage(1, message);
		if ( bit == 1 )
			buf[i/10] |= ( 0x1 << (i%10) );
		else
			buf[i/10] &= (~( 0x1 << (i%10))) ;
		// printf("%1d", bit ) ;
		a = ( seed & feedBackBit1  ) >> shiftFB1  ;
		b = ( seed & feedBackBit2 ) >>  shiftFB2 ;
		c = a ^ b ;
		seed <<= 1 ;
		seed &= maskOutLsb ;
		seed |= c ;
	}
	// tester->DLogTestMessage(1, "\n" );
	return true ;
}

static void
setBram(uInt sa, uInt depth, uInt val, bool rxOnly)
{
	if (EVt_CONNECTED_TO_TESTER == FALSE) return ;
	EV_Pgid AllPins(dcvGetPinList());

	HsioPinGroupFilter LanesFMT004(AllPins, 2); //8 per board
	if ( !rxOnly ) tr_write_int(STXBRIX, LanesFMT004.DlogGroup(), sa, 0 ) ;
	tr_write_int(SRXBRIX, LanesFMT004.DlogGroup(), sa, 0 ) ;
	for ( int i = 0 ; i < depth ; i++ ){
		if ( !rxOnly ) tr_write_int(STXBRD, LanesFMT004.DlogGroup(), val, 0 ) ;
		tr_write_int(SRXBRD, LanesFMT004.DlogGroup(), val, 0 ) ;
	}

}

static int
getBaseHsioSlot(evPinIterator iter)
{
	iter.Start();
	EV_Pgid pg = iter.Next();
	return getDigitalSlotNum(pg.GetTCResource());
}
static int
getBaseHsioPin(evPinIterator iter)
{
	iter.Start();
	EV_Pgid pg = iter.Next();
	return getPinNumberOnCard(pg.GetTCResource()) ;
}

static void
setSdram (uInt sa, uInt depth, uInt val)
{
	EV_Pgid AllPins(dcvGetPinList());

	HsioPinGroupFilter LanesFMT004(AllPins, 2); //8 per board
	evPinIterator sdramLanes(LanesFMT004.DlogGroup());
	sdramLanes.Start();
	for ( EV_Pgid lane = sdramLanes.Next(); !sdramLanes.Done(); lane = sdramLanes.Next() ) {
		tr_write_int(SSDRIX, lane, sa, 0 ) ;
		for ( int i = 0 ; i < depth ; i++ )
			tr_write_int(SSDRDA, lane, val, 0 ) ;
	}
}
static bool
dataLog(HsioDcvPattern& pat, const char* s, bool bstat)
{
	//bstat fail indication could be all-slots.
	//it could be associated with lane indicators that pass.
	//in this case, the diag is forced to fail the first lane
	//first slot.
	//the previous version would result in a summary fail that is global to
	//the diag run, but no hsio specific datalog fail...
	bool status = true ;
	evPinIterator rxIter = pat.getRxLaneIter();
	rxIter.Start();
	int slot, ch, j = 0 ;
	for ( EV_Pgid curLane = rxIter.Next(); !rxIter.Done() ; curLane = rxIter.Next() ){
		slot = getDigitalSlotNum(curLane.GetTCResource()) ;
		ch = getPinNumberOnCard(curLane.GetTCResource()) ;
		if ( bstat == false && j == 0 ) { //just blame the first slot/
			tester->DLog(-1, s, bstat, true, true, U_INT, "Global Fail", slot, 0);
		}
		bool stat = pat.getLaneStatus(j);
		if ( stat == false ) status = false ;
		tester->DLog(-1, s, stat, true, true, U_INT, "", slot, ch);
		j++ ; //debugger easy counter
	}
	return status ;
}


void patLoadTestCases::setup()
{
}

void patLoadTestCases::cleanup()
{
}
static void
_levels(EV_Pgid pg)
{
	EV_Pgid AllPins(dcvGetPinList());

	double value = 0 ;
	dcv_load_hsio_cal(false);
	// tr_write_int(BPEST, AllPins, 0x3000, 0 ) ;
	serdes_voltage_ppmu(	AllPins,	// const EV_Pgid &pin_def,
							value,		// const ev_multi_float &value,
							0,			//tr_float_t v_range,
							0,			//tr_float_t i_range,
							TR_NO_FLOAT,  // clamp lo
							TR_NO_FLOAT,  // clamp hi
							REMOVE,       // disconnect ppmu
							0.1         // delay .1 S
                    );
	serdes_levels(			AllPins,	// const EV_Pgid &pin_def,
							0.0,		// tr_float_t vil,
							1.5,		// tr_float_t vih,
							TR_NO_FLOAT,// tr_float_t vob	,
							TR_NO_FLOAT,// tr_float_t vcom,
							1.0,			// tr_float_t emphasis,
							0.0,		// tr_float_t vod,
							.75,		// tr_float_t vref,
							1.0			// tr_float_t equalization,
                 );
	serdes_connect_pins( 	AllPins,	// const EV_Pgid &pin_def,
                     		EV_SERDES_DCL,   // dc couple
                     		0.001);
}

DcvStatus
patLoadTestCases::basicPatLoad()
{

	EV_Pgid pg = _pinId ;
	bool debugOutput = _dataLogRaw ;
	DcvStatus status = DcvPass;
	HsioDcvPattern pat;
	double txFreq, rxFreq ;
	bool bstat = true ;

	sprintf(message, "P31Match.pat" );
	bstat = pat.dcvPatLoad(message) ;
	tester->DLogTestMessage(1, message);

	int slot = getBaseHsioSlot(pat.getRxLaneIter());
	int ch = getBaseHsioPin(pat.getRxLaneIter() );

	dataLog(pat, "Loading P31Match.pat", bstat ) ;
	if ( bstat == false ) return DcvFail ;

	pat.getTxRxFreq(txFreq, rxFreq);
	_levels(pg) ;
	bstat = pat.dcvPatLaunch(false /* bool block */, 0 /* uInt timeoutMsi */, debugOutput ) ;
	if ( bstat == false  ) status =  DcvFail ;

	dataLog(pat, "Launching P31Match.pat", bstat ) ;

	outFreq( txFreq, rxFreq);
	return status ;
}
DcvStatus
patLoadTestCases::builtInPatterns()
{
	EV_Pgid pg = _pinId ;
	bool debugOutput = _dataLogRaw ;
	basicPatParams& params = basicParams ;
	DcvStatus status = DcvPass;
	HsioDcvPattern pat;
	HsioLapisFreq freq ;
	double txFreq, rxFreq ;
	bool bstat = true ;

	sprintf(message, "builtInPatterns.pat");
	bstat = pat.dcvPatLoad(message) ;
	tester->DLogTestMessage(1, message);

	int slot = getBaseHsioSlot(pat.getRxLaneIter());
	int ch = getBaseHsioPin(pat.getRxLaneIter() );

	dataLog(pat, "Loading builtInPatterns.pat", bstat ) ;
	if ( bstat == false ) return DcvFail ;
	pat.getTxRxFreq(txFreq, rxFreq);
	if ( params.overrideBuitInPatsFreq == true ){
		bstat = freq.setFreq(pg, params.StartScanFreq );
		dataLog(pat, "builtInPatterns override frequency", bstat ) ;
		if ( bstat == false ) status = DcvFail ;

		txFreq = params.StartScanFreq ;
		rxFreq = params.StartScanFreq ;
	}
	_levels(pg) ;
	bstat = pat.dcvPatLaunch(false /* bool block */, 0 /* uInt timeoutMsi */, debugOutput ) ;
	if ( bstat == false  ) status =  DcvFail ;

	dataLog(pat, "Launching builtInPatterns.pat", bstat ) ;

	outFreq( txFreq, rxFreq);
	return status ;
}

static void
reloadMemDepth(EV_Pgid pg, unsigned int memDepth)
{
	HsioPinGroupFilter lanes(pg, 2);
	evPinIterator laneIter(lanes.DlogGroup() ) ;
	laneIter.Start();
	for ( EV_Pgid curLane = laneIter.Next(); !laneIter.Done(); curLane = laneIter.Next() ) {
		tr_write_int(STXSLIX,   curLane, 13, 0); //knowledge of related pattern file, hardcoded seg. length address
		tr_write_int(SRXSLIX,   curLane, 13, 0); //knowledge of related pattern file, hardcoded seg. length address
		// tr_write_int(SRXTRSLDA, curLane, memDepth, 0);
		tr_write_int(STXSLDA,   curLane, memDepth, 0);
		tr_write_int(SRXSLDA,   curLane, memDepth, 0);
		tr_write_int(SACQSZE,   curLane, memDepth, 0);
	}
}
typedef enum { First64Fails=0x8, Last64Fails, Trigger64Fails, StoreFirst256Syms, StoreLast256Syms, StoreTrigger256Syms } DlogStoreMode ;
static void
setDlogEngine(evPinIterator rxIter, unsigned int startSymCount, DlogStoreMode mode )
{
	rxIter.Start();
	for ( EV_Pgid lane = rxIter.Next(); !rxIter.Done() ; lane = rxIter.Next() ) {
		tr_write_int(SDLOGCTL, lane, 0x80000000 | startSymCount, 0 ) ;
		tr_write_int(SDLOGCTL, lane, mode , 0 ) ;
	}
}
const static double MIN_LAPIS_FREQ	= 3.2e9 ;
#define F1	3.19e9
#define F2	3.21e9
#define F3	3.3e9
#define F4	4.5e9
static double freqs[] = { F1, F2, F3, F4 } ;
#define NUM_OF_FREQS (sizeof(freqs)/sizeof(double))
unsigned int
calcSubRate(double freq) //returns 1,2,4,16 or 32
{
	unsigned int lapisSubRate = 1 ; //power of 2 of divisor to be programmed into registers
	if ( freq < 200e6 || freq > 6.4e9 ){
		sprintf(message, "Error: Bad freq %gGHz\n", freq/1e9 );
		tester->DLogTestMessage(1, message);
		freq = freqs[NUM_OF_FREQS-1] ;
	}
	while ( freq < MIN_LAPIS_FREQ ) {
		freq *= 2 ;
		lapisSubRate *= 2 ;
	}
	return lapisSubRate ;
}

DcvStatus
patLoadTestCases::sdramLBScan()
{
	EV_Pgid pg = _pinId ;
	bool debugOutput = _dataLogRaw ;
	basicPatParams& params = basicParams ;
	DcvStatus status = DcvPass;
	HsioDcvPattern pat;
	int j ;
	HsioLapisFreq freqObj ;
	double txFreq, rxFreq ;
	double value = 0 ;

	_levels(pg) ;

#if 0
	sprintf(message, "SdramCheckSeed.pat");
	tester->DLogTestMessage(1, message);
	bool bstat = pat.dcvPatLoad(message) ;
	int slot = getBaseHsioSlot(pat.getRxLaneIter());
	int ch = getBaseHsioPin(pat.getRxLaneIter() );
	dataLog(pat, "Loading SdramCheckSeed.pat", bstat ) ;
	//check to see if sdram already has the pattern
	if ( bstat == false )  return DcvFail ;
	pat.getTxRxFreq(txFreq, rxFreq);
	bstat = pat.dcvPatLaunch(false /*bool block*/, 0 /*uInt timeoutMsi*/, debugOutput ) ;
#endif
	bool bstat = false ;
	if(bstat == false) {
		// sprintf(message, "Previous fail ONLY means pattern is not already in memory, not a real functional failure");
		// tester->DLogTestMessage(1, message);
		// sprintf(message, "Need to re-seed sdram data");
		// tester->DLogTestMessage(1, message);
		// outFreq(txFreq, rxFreq);
		//seed sdram with PRBS31
		sprintf(message, "SdramP31SeedAll.pat");
		tester->DLogTestMessage(1, message);
		bstat = pat.dcvPatLoad(message) ;
		dataLog(pat, "Loading SdramP31SeedAll.pat", bstat ) ;
		if ( bstat == false) return DcvFail ;
		pat.getTxRxFreq(txFreq, rxFreq);
		if ( params.overrideMemDepth == true ) reloadMemDepth(pg, params.memDepth);
		bstat = pat.dcvPatLaunch(false, 0, debugOutput ) ;
		dataLog(pat, "Launching SdramP31SeedAll.pat", bstat ) ;
		outFreq(txFreq, rxFreq);
		if ( bstat == false ) return DcvFail ;
	}
	else{
		sprintf(message,"Looks like pattern is there already");
		tester->DLogTestMessage(1, message);
		outFreq(txFreq, rxFreq);
	}
	// return DcvPass ;
	j = 0 ;
	setDlogEngine(pat.getRxLaneIter(), 0, First64Fails );
	for (double freq=params.StartScanFreq;freq<params.EndScanFreq;freq+=params.ScanStepFreq){
		sprintf(message,"SdramScanCompareSD0_SD1.pat" );
		tester->DLogTestMessage(1, message);
		bstat =  pat.dcvPatLoad(message) ;
		dataLog(pat, "Loading SdramScanCompareSD0_SD1.pat", bstat ) ;
		if ( bstat == false ) return DcvFail ;
		bstat = freqObj.setFreq(pg, freq) ;
		sprintf(message,"SD0 to SD1 setting frequency %gMHz iteration %d\n", freq/1e6, j );
		dataLog(pat, message, bstat ) ;
		if ( bstat == false ) status = DcvFail ;
		txFreq = freq ;
		rxFreq = freq ;
		if ( params.overrideMemDepth == true ) reloadMemDepth(pg, params.memDepth);
		bstat = pat.dcvPatLaunch(false, 0, debugOutput ) ;
		sprintf(message,"Launching SD0 to SD1 at frequency %gMHz iteration %d\n", freq/1e6, j );
		dataLog(pat, message, bstat ) ;
		if ( bstat == false ) status = DcvFail ;
		outFreq(txFreq, rxFreq);

		////////////////////////
		if( ( bstat == false ) /* && getenv("DCV_BREAK_ON_SD0_SD1") */ ){
			// if (pat.getDlogEn() == true )
				// outputDlog(pat.getRxLaneIter(), rxFreq ); //this was moved to HsioDcvPattern.cxx
			if ( getenv("DCV_BREAK_ON_SD0_SD1") )
				EV_BreakPoint("After SD0_SD1");
		}
		//////////////////////// continue ;


		sprintf(message,"SdramScanCompareSD1_SD0.pat" );
		tester->DLogTestMessage(1, message);
		bstat =  pat.dcvPatLoad(message) ;
		dataLog(pat, "Loading SdramScanCompareSD1_SD0.pat", bstat ) ;
		if ( bstat == false ) return DcvFail ;
		bstat = freqObj.setFreq(pg, freq) ;
		sprintf(message,"SD1 to SD0 setting frequency %gMHz iteration %d\n", freq/1e6, j );
		dataLog(pat, message, bstat ) ;
		if ( bstat == false ) status = DcvFail ;
		if ( params.overrideMemDepth == true ) reloadMemDepth(pg, params.memDepth);
		bstat = pat.dcvPatLaunch(false,0, debugOutput) ;
		sprintf(message,"Launching SD1 to SD0 at frequency %gMHz iteration %d\n", freq/1e6, j );
		dataLog(pat, message, bstat ) ;
		if ( bstat == false ) status = DcvFail ;
		if( ( bstat == false ) /* && getenv("DCV_BREAK_ON_SD0_SD1") */ ){
			// if (pat.getDlogEn() == true )
				// outputDlog(pat.getRxLaneIter(), rxFreq );
			if ( getenv("DCV_BREAK_ON_SD0_SD1") )
				EV_BreakPoint("After SD0_SD1");
		}
		outFreq(txFreq, rxFreq);
		j++ ;
		if ( j == atoi(getenv("DCV_SCAN_FREQ_ITER" ) ) ) break ;
	}
	return status ;
}

void setMaintainSyncOffset(EV_Pgid pg, int reuse )
{
	EV_Pgid AllPins(dcvGetPinList());

	HsioPinGroupFilter lanes(AllPins, 2);
	evPinIterator laneIter(lanes.DlogGroup());
	laneIter.Start();
	for ( EV_Pgid curLane = laneIter.Next() ; !laneIter.Done() ; curLane = laneIter.Next() ){
		tr_write_int(SSYNCCTL, curLane, reuse, 0 ) ;
	}
}
DcvStatus
patLoadTestCases::noClockRestart()
{
	EV_Pgid pg = _pinId ;
	bool debugOutput = _dataLogRaw ;
	basicPatParams& params = basicParams ;
	DcvStatus status = DcvPass ;
	HsioDcvPattern patSeed ;
	HsioDcvPattern pat(false) ; //do not automatically set frequecy in dcvPatStop().
	HsioLapisFreq freqObj ;
	double txFreq, rxFreq ;
	_levels(pg) ;
	setMaintainSyncOffset(pg, 0);
	sprintf(message, "intoUKA.pat");
	tester->DLogTestMessage(1, message);
	bool bstat = patSeed.dcvPatLoad(message) ;
	int slot = getBaseHsioSlot(patSeed.getRxLaneIter());
	int ch = getBaseHsioPin(patSeed.getRxLaneIter() );
	dataLog(patSeed, "Loading intoUKA.pat", bstat ) ;
	if ( bstat == false ) return DcvFail ;
	patSeed.getTxRxFreq(txFreq, rxFreq);
	if ( params.overrideNoClockFreq == true ){
		bstat = freqObj.setFreq(pg, params.StartScanFreq ) ;
		if ( bstat == false ) status = DcvFail ;
		else {
			txFreq = params.StartScanFreq ;
			rxFreq = params.StartScanFreq ;
		}
	}
	sprintf(message, "override frequency in No Clock Restart frequency %gMHz", params.StartScanFreq/1e6 );
	dataLog(patSeed, message, bstat ) ;
	bstat = patSeed.dcvPatLaunch(false /*bool block*/, 0 /*uInt timeoutMsi*/, debugOutput );
	dataLog(patSeed, "Launching intoUKA.pat", bstat);
	if ( bstat == false ) return DcvFail ;
	outFreq(txFreq, rxFreq);
	setMaintainSyncOffset(pg, 1);

	//without restartting the clock, try to jump into match word and 'payload' that's P31
	sprintf(message, "NoClockRestart.pat" );
	tester->DLogTestMessage(1, message);
	bstat = pat.dcvPatLoad(message) ;
	dataLog(pat, "Loading NoClockRestart.pat", bstat ) ;
	if ( bstat == false ) {
		setMaintainSyncOffset(pg, 0);
		return DcvFail ;
	}
	bstat = pat.dcvPatLaunch(false, 0, debugOutput ) ;
	dataLog(pat, "Launching NoClockRestart.pat", bstat ) ;
	outFreq(txFreq, rxFreq);
	if(bstat == false ) status =  DcvFail ;
	setMaintainSyncOffset(pg, 0);
	return status ;
}
void setPerLaneSeeds( EV_Pgid pg, int lane2laneIncr)
{
	//ignore pg
	EV_Pgid AllPins(dcvGetPinList());

	HsioPinGroupFilter lanes(AllPins, 2);
	evPinIterator laneIter(lanes.DlogGroup());
	laneIter.Start();
	int seedOfSeeds = 3 ;
	for ( EV_Pgid curLane = laneIter.Next() ; !laneIter.Done() ; curLane = laneIter.Next() ){
		tr_write_int(STXPRBSSD,curLane, seedOfSeeds, 0 ) ;
		seedOfSeeds += lane2laneIncr ;
	}
}
#define PRBSSYMBOLS 13
DcvStatus
patLoadTestCases::prbsPerLane()
{
	EV_Pgid pg= _pinId ; bool debugOutput= _dataLogRaw ; basicPatParams& params= basicParams ;
	DcvStatus status = DcvPass ;
	HsioDcvPattern pat ;
	HsioLapisFreq freqObj ;
	double txFreq, rxFreq ;
	unsigned int buf[PRBSSYMBOLS] ;
	_levels(pg) ;
	memset(buf, '\0', sizeof(buf));
	if ( prbsBitStream(7, 3, true, PRBSSYMBOLS, buf) ) {
		/*
		for ( int i = 0 ; i < PRBSSYMBOLS ; i++ )
			printf("0x%x  ", buf[i]);
		printf("\n");
		*/
	}
	else {
		sprintf(message, "Failed to generate simulated prbs bit stream" );
		tester->DLogTestMessage(1, message);
	}
	sprintf(message, "prbsPerLane.pat" );
	tester->DLogTestMessage(1, message);
	bool bstat = pat.dcvPatLoad(message);
	int slot = getBaseHsioSlot(pat.getRxLaneIter());
	int ch = getBaseHsioPin(pat.getRxLaneIter() );
	dataLog(pat, "Loading prbsPerLane.pat", bstat ) ;
	if ( bstat == false ) return DcvFail ;
	pat.getTxRxFreq(txFreq, rxFreq);
	if ( params.overridePrbsPLFreq == true ){
		bstat = freqObj.setFreq(pg, params.StartScanFreq );
		if ( bstat == false ) status = DcvFail ;
		else {
			txFreq = params.StartScanFreq ;
			rxFreq = params.StartScanFreq ;
		}
	}
	sprintf(message, "override frequency in per lane prbs seed frequency %gMHz\n", params.StartScanFreq/1e6 );
	dataLog(pat, message, bstat ) ;
	setPerLaneSeeds(pg, params.lane2laneSeedIncr);
	bstat = pat.dcvPatLaunch(false /*bool block*/, 0 /*uInt timeoutMsi*/, debugOutput );
	dataLog(pat, "lauching prbsPerLane.pat", bstat ) ;
	if ( bstat == false ) status = DcvFail ;
	outFreq(txFreq, rxFreq);
	return status ;
}
static bool
compareBramSdram(HsioDcvPattern& pat, EV_Pgid pg, basicPatParams& params, bool sdram )
{
	bool status = true ;
	if (EVt_CONNECTED_TO_TESTER == FALSE) return status ;
	int bramBuf[8] ; //64 lanes by 8 memory locations, or 16 symbols
	// if ( params.SdramBramComDepth != 10000 ) return true ;
	evPinIterator iter = pat.getTxLaneIter() ;
	iter.Start();
	int laneCount = 0 ;
	for (EV_Pgid curLane = iter.Next() ; !iter.Done(); curLane = iter.Next() ) {
		tr_write_int(STXBRIX, curLane, 1000, 0 ) ; //see SdramBusChar.pat
		for ( int i = 0 ; i < 8 ; i++ ){
			bramBuf[i]=tr_read_int(TPA_0, STXBRD, curLane, 0 ) ;
		}
		int lane = ( curLane.GetTCResource() - baseAllPins ) / 4 ;
		int sdramLane = ( ( ( lane % 8 ) > 3 ) ? lane - 4 : lane + 4 ) * 4 ;
		evPinIterator iter1 = pat.getTxLaneIter() ;
		EV_Pgid srchLane ;
		for (srchLane = iter1.Next() ; !iter1.Done(); srchLane = iter1.Next() )
				if ( srchLane.GetTCResource() == sdramLane + baseAllPins ) break ;
		if ( sdram ) tr_write_int(SSDRIX, srchLane, 0, 0 ) ;
		else tr_write_int(SRXBRIX, srchLane, 0, 0 ) ;
		for ( int j = 0 ; j < params.SdramBramComDepth ; j++ ) {
			int val = (sdram)?tr_read_int(TPA_0, SSDRDA, srchLane, 0 ) :  tr_read_int(TPA_0, SRXBRD, srchLane, 0 ) ;
			if ( val != bramBuf[j%8] ) {
				sprintf(message, "Sdram Lane %d memory offset %d has mismatch exp 0x%x rd 0x%x\n",
							sdramLane/4+1, j, bramBuf[j%8], val );
				tester->DLogTestMessage(1, message);
				status = false ;
			}
		}
		laneCount++ ;
		if ( laneCount > MAX_HSIO_SYS_LANE_QTY ) {
			tester->DLogTestMessage(1, "...Error");
			status = false ;
			break ;
		}
	}
	return status ;
}
#if 0
syncFnd[j%64]=tr_read_int(TPA_0, SSYNCFND, lane, 0 ) ;
		tr_write_int(SMCHFNDCTL, lane, 0x20, 0) ; //only report match status of first match segment.
		mchFnd[j%64]= 0x1 & tr_read_int(TPA_0, SMCHFNDD1, lane, 0 ) ;
		failFnd[j%64]=tr_read_int(TPA_0, SFLCOUNT, lane, 0 ) ;
		sErrorSt[j%64]=tr_read_int(TPA_0, SERRORST, lane, 0 ) ;
#endif

static void	dlg(evPinIterator iter)
{
	iter.Start();
	for ( EV_Pgid curLane = iter.Next() ; !iter.Done() ; curLane = iter.Next() ){
		int slot = getDigitalSlotNum(curLane.GetTCResource()) ;
		int ch = getPinNumberOnCard(curLane.GetTCResource() );

		int sync = 0x1 & tr_read_int(TPA_0, SSYNCFND, curLane, 0 ) ;
		tester->DLog(-1, "Sync Found", sync, 1, 1, U_INT, "", slot, ch);
		tr_write_int(SMCHFNDCTL, curLane, 0x20, 0) ; //only report match status of first match segment.
		int match = 0x1 & tr_read_int(TPA_0, SMCHFNDD1, curLane, 0 ) ;
		tester->DLog(-1, "match Found", match, 1, 1, U_INT, "", slot, ch);
		int fails = tr_read_int(TPA_0, SFLCOUNT, curLane, 0 ) ;
		tester->DLog(-1, "Fail count", fails, 0, 0, U_INT, "", slot, ch);
	}
}

DcvStatus
patLoadTestCases::sdramBusChar()
{
	EV_Pgid AllPins(dcvGetPinList());

	HsioPinGroupFilter lanes(AllPins, 2);
	EV_Pgid pg = _pinId ;  bool debugOutput = _dataLogRaw;
	DcvStatus status = DcvPass ;
	HsioDcvPattern pat ;
	HsioDcvPattern patComp ;
	HsioLapisFreq freqObj ;
	double txFreq, rxFreq ;
	char message [256] ;
	_levels(pg) ;
	sprintf(message,"SdramBusChar.pat" );
	tester->DLogTestMessage(1, message);
	bool bstat = pat.dcvPatLoad(message);
	int slot = getBaseHsioSlot(pat.getRxLaneIter());
	int ch = getBaseHsioPin(pat.getRxLaneIter() );
	dataLog(pat, "Loading SdramBusChar.pat", bstat ) ;
	if (  bstat == false )  return DcvFail ;
	pat.getTxRxFreq(txFreq, rxFreq);
	bstat = true ;
	if ( basicParams.overrideSdramBusFreq == true ){
		bstat = freqObj.setFreq(lanes.DlogGroup(), basicParams.SdramBusSeedFreq );
		if ( bstat == false ) status = DcvFail ;
		else {
			txFreq = basicParams.SdramBusSeedFreq ;
			rxFreq = basicParams.SdramBusSeedFreq ;
		}
	}
	sprintf(message, "override frequency in sdram bus char frequency %gMHz\n", basicParams.SdramBusSeedFreq/1e6 );
	dataLog(pat, message, bstat ) ;
	bstat = pat.dcvPatLaunch(false /*bool block*/, 0 /*uInt timeoutMsi*/, debugOutput );
	dataLog(pat, "Launching SdramBusChar.pat", bstat ) ;
	if( bstat == false ) status = DcvFail ;
	dlg(pat.getRxLaneIter());
	outFreq(txFreq, rxFreq);
	// if ( status == DcvFail ) return status ;
	//cpu check to match bram to sdram
	bstat = compareBramSdram(pat, pg, basicParams, basicParams.SdramBusIntoSdram ) ;
	if ( bstat == false ) status = DcvFail ;
	dataLog(pat, "Bram to Sdram Compare", bstat ) ;

	sprintf(message, "SdramBusCompare.pat");
	tester->DLogTestMessage(1, message);
	bstat = patComp.dcvPatLoad(message);
	dataLog(patComp, "Loading SdramBusCompare.pat", bstat ) ;
	if ( bstat == false ) return DcvFail ;
	slot = getBaseHsioSlot(patComp.getRxLaneIter()); //should be the same, except if experimenting with pat files
	ch = getBaseHsioPin(patComp.getRxLaneIter() );
	patComp.getTxRxFreq(txFreq, rxFreq);
	bstat = true ;
	if ( basicParams.overrideSdramBusFreq == true ){
		bstat = freqObj.setFreq(lanes.DlogGroup(), basicParams.SdramBusCompFreq );
		if ( bstat == false ) status = DcvFail ;
		else {
			txFreq = basicParams.SdramBusCompFreq ;
			rxFreq = basicParams.SdramBusCompFreq ;
		}
	}
	sprintf(message, "override frequency in sdram bus compare frequency %gMHz\n", basicParams.SdramBusSeedFreq/1e6 );
	dataLog(patComp, message, bstat ) ;
	bstat = patComp.dcvPatLaunch(false /*bool block*/, 0 /*uInt timeoutMsi*/, debugOutput );
	dataLog(patComp, "Launching SdramBusCompare.pat", bstat ) ;
	if(bstat==false) status = DcvFail ;
	dlg(patComp.getRxLaneIter());
	outFreq(txFreq, rxFreq);
	return status ;
}

void setPerLaneMatchWords(uInt flipLsbBit)
{
	EV_Pgid AllPins(dcvGetPinList());

	uInt MatchWords[8][2] = {
	{ ( 0x05c << 10 ) | 0x171, ( 0x1c5 << 10 ) | 0x317 },	//lane 0 word 0A, lane 0 word 0B
	{ ( 0x317 << 10 ) | 0x05c, ( 0x171 << 10 ) | 0x1c5 },	//lane 1 word 0A, lane 1 word 0B
	{ ( 0x1c5 << 10 ) | 0x317, ( 0x05c << 10 ) | 0x171 },	//lane 2 word 0A, lane 2 word 0B
	{ ( 0x171 << 10 ) | 0x1c5, ( 0x317 << 10 ) | 0x05c },	//lane 3 word 0A, lane 3 word 0B
	{ ( 0x171 << 10 ) | 0x1c5, ( 0x317 << 10 ) | 0x05c },	//lane 4 word 0A, lane 4 word 0B
	{ ( 0x1c5 << 10 ) | 0x317, ( 0x05c << 10 ) | 0x171 },	//lane 5 word 0A, lane 5 word 0B
	{ ( 0x317 << 10 ) | 0x05c, ( 0x171 << 10 ) | 0x1c5 },	//lane 6 word 0A, lane 6 word 0B
	{ ( 0x05c << 10 ) | 0x171, ( 0x1c5 << 10 ) | 0x317 } 	//lane 7 word 0A, lane 7 word 0B
	};

	HsioPinGroupFilter lanes(AllPins, 2);
	evPinIterator laneIter(lanes.DlogGroup());
	laneIter.Start();
	uInt lane = 0 ;
	for ( EV_Pgid curLane = laneIter.Next() ; !laneIter.Done() ; curLane = laneIter.Next() ){
		int ln=(lane%8);
		ln^=flipLsbBit; // if flipLsbBit=1 it will swap the even to odd or odd to even.
		tr_write_int(SMCHKEY0A,curLane, MatchWords[ln][0] , 0 ) ;
		tr_write_int(SMCHKEY0B,curLane, MatchWords[ln][1] , 0 ) ;
		lane++ ;
	}
}

DcvStatus
patLoadTestCases::experimental()
{
	EV_Pgid pg= _pinId;
	bool debugOutput= _dataLogRaw;
	basicPatParams& params= basicParams;
	HsioDcvPattern pat;
	DcvStatus status = DcvPass ;
	HsioLapisFreq freqObj ;
	double txFreq, rxFreq ;
	_levels(pg) ;
	// setBram(0, 128, 0x33333333, true) ;
	sprintf(message, "HsioPattern.pat");
	tester->DLogTestMessage(1, message);
	bool bstat =  pat.dcvPatLoad(message);
	int slot = getBaseHsioSlot(pat.getRxLaneIter());
	int ch = getBaseHsioPin(pat.getRxLaneIter() );
	dataLog(pat, "Loading HsioPattern.pat", bstat ) ;
	if ( bstat == false )  return DcvPass ;
	pat.getTxRxFreq(txFreq, rxFreq);

	bstat = true ;
	if ( params.HsioExperimentalFreqOvrd == true ){
		bstat = freqObj.setFreq(pg, params.HsioExperimentalFreq );
		if ( bstat == false ) status = DcvFail ;
		else{
			txFreq = params.HsioExperimentalFreq ;
			rxFreq = params.HsioExperimentalFreq ;
		}
	}
	sprintf(message, "override frequency in experimental HsioPattern.pat frequency %gMHz\n", params.HsioExperimentalFreq/1e6 );
	dataLog(pat, message, bstat ) ;
	bstat = pat.dcvPatLaunch(false /*bool block*/, 0 /*uInt timeoutMsi*/, debugOutput );
	dataLog(pat, "Launching HsioPattern.pat", bstat ) ;
	if ( bstat == false ) status = DcvFail ;
	outFreq(txFreq, rxFreq);
	// if ( false == compareBram(pat, false) ) status = DcvFail ;
	return status ;
}
static void
eyeMaskMode(evPinIterator iter, bool turnOn, int edges )
{
	int onOff, code ;
	switch ( edges ) {
		default :
		case EYE_MASK_2PT:
			code = 0 ;
			break;
		case EYE_MASK_4PT:
			code = 1 ;
			break;
		case EYE_MASK_6PT:
			code = 2 ;
			break;
	}
	onOff = (turnOn)?( 0x10 | 0x3 | ( code << 2 )):0x12 ;
	iter.Start();
	for ( EV_Pgid sd = iter.Next(); !iter.Done() ; sd = iter.Next() )
		tr_write_int(SEMCTL, sd, onOff, 0 );
}
static void
setEyeMaskStrobes(evPinIterator iter, unsigned int subRate, int edge, int ticks, int dir)
{
	unsigned int stb0, stb1 ;
	int val = 16*subRate ;
	int mid = val ;
	val = (dir==0)?(val+ticks):(val-ticks) ;
	val &= 0x3ff ; val |= 0x400 ;
	mid &= 0x3ff ; mid |= 0x400 ;
	iter.Start();
	for ( EV_Pgid lane = iter.Next(); !iter.Done() ; lane = iter.Next() ){
		switch(edge){
			default: case 0 : case 1 :
				stb0 = (edge==0)?((mid<<11)|val):((val<<11)|mid) ;
				stb1 = (mid << 11 ) | mid ;
				break;
			case 2 : case 3 :
				stb0 = (mid << 11 ) | mid ;
				stb1 = (edge==2)?((mid<<11)|val):((val<<11)|mid) ;
				break;
		}
		tr_write_int(SEMSTB0, lane, stb0 , 0 ) ;
		tr_write_int(SEMSTB1, lane, stb1 , 0 ) ;
	}
}


static void
processSpecialBreakPoints(basicPatParams& params, int freq, int step, int lane )
{
	char s[256] ;
	if (	( params.jitterBreakOnStep == true )	&&
			( params.jitterFreqStep == freq )		&&
			( params.jitterStep == step )			&&
			( params.jitterLaneIndex == lane ) 		){
		sprintf(s, "Lane %d Freq %gGHz EyeMaskStep %d", lane, freqs[freq]/1e9, step);
		EV_BreakPoint(s);
	}

}
static bool
aborted(EV_Pgid lane)
{
		int status = tr_read_int(TPA_0, SEMCTL, lane, 0 ) ;
		status >>= 10 ;
		status = status & 0x1 ;
		return (status )?true:false ;
}
static bool
edgeDone(int edge, int dir, laneStats& buf)
{
	switch ( edge ) {
		default:
		case 0 :
			if ( buf.laneStatusT0max == false && dir == 0 ) return true ;
			if ( buf.laneStatusT0min == false && dir == 1 ) return true ;
			break;
		case 1 :
			if ( buf.laneStatusT1max == false && dir == 0 ) return true ;
			if ( buf.laneStatusT1min == false && dir == 1 ) return true ;
			break;
		case 2 :
			if ( buf.laneStatusT2max == false && dir == 0 ) return true ;
			if ( buf.laneStatusT2min == false && dir == 1 ) return true ;
			break;
		case 3 :
			if ( buf.laneStatusT3max == false && dir == 0 ) return true ;
			if ( buf.laneStatusT3min == false && dir == 1 ) return true ;
			break;
	}
	return false ;
}
static void
markLaneAborted( laneStats& buf)
{
	buf.laneStatusT0max =
		buf.laneStatusT0min =
		buf.laneStatusT1max =
		buf.laneStatusT1min =
		buf.laneStatusT2max =
		buf.laneStatusT2min =
		buf.laneStatusT3max =
		buf.laneStatusT3min = false ;
	buf.step1stFailT0min =
		buf.step1stFailT0max =
		buf.step1stFailT1min =
		buf.step1stFailT1max =
		buf.step1stFailT2min =
		buf.step1stFailT2max =
		buf.step1stFailT3min =
		buf.step1stFailT3max = 1 ;
}
static void
recordFailsStatus(EV_Pgid lane, laneStats& buf, int edge, int dir , int mode, int currentStep )
{
	int tmp0,tmp1,tmp2,tmp3,tmp4,tmp5 ;
	switch ( mode ) {
		default:
		case EYE_MASK_2PT :
			tr_write_int(SEMFLCIX, lane, 0, 0 );
			tmp0 = tr_read_int(TPA_0, SEMFLCDA, lane, 0 ) ;
			tmp1 = tr_read_int(TPA_0, SEMFLCDA, lane, 0 ) ;
			switch ( edge ) {
				case 0 :
					if ( dir == 0 ) {
						buf.laneStatusT0max = false ;
						buf.step1stFailT0max = currentStep - 1 ;
						buf.fcountT0max = tmp0 ;
					}
					else{
						buf.laneStatusT0min = false ;
						buf.step1stFailT0min = currentStep - 1 ;
						buf.fcountT0min = tmp0 ;
					}
				break ;
				case 1 :
					if ( dir == 0 ) {
						buf.laneStatusT1max = false ;
						buf.step1stFailT1max = currentStep - 1 ;
						buf.fcountT1max = tmp1 ;
					}
					else{
						buf.laneStatusT1min = false ;
						buf.step1stFailT1min = currentStep - 1 ;
						buf.fcountT1min = tmp1 ;
					}
				break;
			}
			break;
		case EYE_MASK_4PT :
			tr_write_int(SEMFLCIX, lane, 2, 0 );
			tmp0 = tr_read_int(TPA_0, SEMFLCDA, lane, 0 ) ;
			tmp1 = tr_read_int(TPA_0, SEMFLCDA, lane, 0 ) ;
			tmp2 = tr_read_int(TPA_0, SEMFLCDA, lane, 0 ) ;
			tmp3 = tr_read_int(TPA_0, SEMFLCDA, lane, 0 ) ;
			switch(edge){
				case 0:
					if ( dir == 0 ) {
						buf.laneStatusT0max = false ;
						buf.step1stFailT0max = currentStep - 1 ;
						buf.fcountT0max = tmp0 ;
					}
					else{
						buf.laneStatusT0min = false ;
						buf.step1stFailT0min = currentStep - 1 ;
						buf.fcountT0min = tmp0 ;
					}
					break;
				case 1:
					if ( dir == 0 ) {
						buf.laneStatusT1max = false ;
						buf.step1stFailT1max = currentStep - 1 ;
						buf.fcountT1max = tmp1 ;
					}
					else{
						buf.laneStatusT1min = false ;
						buf.step1stFailT1min = currentStep - 1 ;
						buf.fcountT1min = tmp1 ;
					}
					break;
				case 2:
					if ( dir == 0 ) {
						buf.laneStatusT2max = false ;
						buf.step1stFailT2max = currentStep - 1 ;
						buf.fcountT2max = (tmp2>tmp3)?tmp2:tmp3 ;
					}
					else{
						buf.laneStatusT2min = false ;
						buf.step1stFailT2min = currentStep - 1 ;
						buf.fcountT2min = (tmp2>tmp3)?tmp2:tmp3 ;
					}
					break;
			}
		break;
		case EYE_MASK_6PT :
			tr_write_int(SEMFLCIX, lane, 6, 0 );
			tmp0 = tr_read_int(TPA_0, SEMFLCDA, lane, 0 ) ;
			tmp1 = tr_read_int(TPA_0, SEMFLCDA, lane, 0 ) ;
			tmp2 = tr_read_int(TPA_0, SEMFLCDA, lane, 0 ) ;
			tmp3 = tr_read_int(TPA_0, SEMFLCDA, lane, 0 ) ;
			tmp4 = tr_read_int(TPA_0, SEMFLCDA, lane, 0 ) ;
			tmp5 = tr_read_int(TPA_0, SEMFLCDA, lane, 0 ) ;
			switch(edge){
				case 0:
					if ( dir == 0 ) {
						buf.laneStatusT0max = false ;
						buf.step1stFailT0max = currentStep - 1 ;
						buf.fcountT0max = tmp0 ;
					}
					else{
						buf.laneStatusT0min = false ;
						buf.step1stFailT0min = currentStep - 1 ;
						buf.fcountT0min = tmp0 ;
					}
					break;
				case 1:
					if ( dir == 0 ) {
						buf.laneStatusT1max = false ;
						buf.step1stFailT1max = currentStep - 1 ;
						buf.fcountT1max = tmp1 ;
					}
					else{
						buf.laneStatusT1min = false ;
						buf.step1stFailT1min = currentStep - 1 ;
						buf.fcountT1min = tmp1 ;
					}
					break;
				case 2:
					if ( dir == 0 ) {
						buf.laneStatusT2max = false ;
						buf.step1stFailT2max = currentStep - 1 ;
						buf.fcountT2max = (tmp2>tmp3)?tmp2:tmp3 ;
					}
					else{
						buf.laneStatusT2min = false ;
						buf.step1stFailT2min = currentStep - 1 ;
						buf.fcountT2min = (tmp2>tmp3)?tmp2:tmp3 ;
					}
					break;
				case 3:
					if ( dir == 0 ) {
						buf.laneStatusT3max = false ;
						buf.step1stFailT3max = currentStep - 1 ;
						buf.fcountT3max = (tmp4>tmp5)?tmp4:tmp5 ;
					}
					else{
						buf.laneStatusT3min = false ;
						buf.step1stFailT3min = currentStep - 1 ;
						buf.fcountT3max = (tmp4>tmp5)?tmp4:tmp5 ;
					}
					break;
			}
			break;
	}
}
static bool
processFails(evPinIterator iter, laneStats* buf , int currentFreq, int edge , int mode, int currentStep, int dir, double freq , basicPatParams& params, HsioDcvPattern& pat)
{
	iter.Start();
	bool lanesToProcess = false ;
	unsigned int fail ;
	for ( EV_Pgid lane = iter.Next(); !iter.Done() ; lane = iter.Next() ){
		int laneIndex = (lane.GetTCResource()-baseAllPins )/4 ;
		buf[laneIndex%MAX_HSIO_SYS_LANE_QTY].present = true ;
		processSpecialBreakPoints(params, currentFreq, currentStep, laneIndex );
		if ( edgeDone(edge, dir, buf[laneIndex%MAX_HSIO_SYS_LANE_QTY] ) ) continue ;
		if ( aborted(lane) ){
			//the eye mask segment is run first with strobe at middle for verification.
			//If this fails, eye mask does not commence
			//since the control register is a fmt16, a whole sd worth of lanes would
			//be forced to fail...
			if ( params.jitterEnableVerbose ) {
				sprintf(message,"ABORTED: lane %d freq %gGHz edge T%d tick %d dir %s",
					laneIndex,freq/1e9,edge,currentStep,(dir==0)?"UP":"DOWN");
				tester->DLogTestMessage(1, message);
			}
			markLaneAborted(buf[laneIndex%MAX_HSIO_SYS_LANE_QTY]) ;
			pat.displayData(true);
			if ( params.jitterBreakOnAbort == true ) {
				sprintf(message, "EYE MASK ABORTED ON LANE %d",laneIndex);
				EV_BreakPoint(message);
			}
		}
		lanesToProcess = true ;
		//only thing that can fail is the current shifted strobe
		fail = tr_read_int(TPA_0, SEMFLST, lane, 0 ) ;
		if ( fail )
			recordFailsStatus(lane, buf[laneIndex%MAX_HSIO_SYS_LANE_QTY], edge, dir , mode, currentStep);
	}
	return lanesToProcess ;
}

//this will use the eye mask engine for a 2-point masurement to search and measure the
//width of the eye.
static void
initBuf(laneStats* buf)
{
	for ( int freqIdx = 0 ; freqIdx < NUM_OF_FREQS ; freqIdx++ ) {
		for ( int laneIdx = 0 ; laneIdx < MAX_HSIO_SYS_LANE_QTY ; laneIdx++ ) {
			buf[freqIdx*MAX_HSIO_SYS_LANE_QTY+laneIdx].laneStatusT0min =
				buf[freqIdx*MAX_HSIO_SYS_LANE_QTY+laneIdx].laneStatusT0max =
				buf[freqIdx*MAX_HSIO_SYS_LANE_QTY+laneIdx].laneStatusT1min =
				buf[freqIdx*MAX_HSIO_SYS_LANE_QTY+laneIdx].laneStatusT1max =
				buf[freqIdx*MAX_HSIO_SYS_LANE_QTY+laneIdx].laneStatusT2min =
				buf[freqIdx*MAX_HSIO_SYS_LANE_QTY+laneIdx].laneStatusT2max =
				buf[freqIdx*MAX_HSIO_SYS_LANE_QTY+laneIdx].laneStatusT3min =
				buf[freqIdx*MAX_HSIO_SYS_LANE_QTY+laneIdx].laneStatusT3max = true ;
			buf[freqIdx*MAX_HSIO_SYS_LANE_QTY+laneIdx].fcountT0min =
				buf[freqIdx*MAX_HSIO_SYS_LANE_QTY+laneIdx].fcountT0max =
				buf[freqIdx*MAX_HSIO_SYS_LANE_QTY+laneIdx].fcountT1min =
				buf[freqIdx*MAX_HSIO_SYS_LANE_QTY+laneIdx].fcountT1max =
				buf[freqIdx*MAX_HSIO_SYS_LANE_QTY+laneIdx].fcountT2min =
				buf[freqIdx*MAX_HSIO_SYS_LANE_QTY+laneIdx].fcountT2max =
				buf[freqIdx*MAX_HSIO_SYS_LANE_QTY+laneIdx].fcountT3min =
				buf[freqIdx*MAX_HSIO_SYS_LANE_QTY+laneIdx].fcountT3max = -1 ;
			buf[freqIdx*MAX_HSIO_SYS_LANE_QTY+laneIdx].step1stFailT0min =
				buf[freqIdx*MAX_HSIO_SYS_LANE_QTY+laneIdx].step1stFailT0max =
				buf[freqIdx*MAX_HSIO_SYS_LANE_QTY+laneIdx].step1stFailT1min =
				buf[freqIdx*MAX_HSIO_SYS_LANE_QTY+laneIdx].step1stFailT1max =
				buf[freqIdx*MAX_HSIO_SYS_LANE_QTY+laneIdx].step1stFailT2min =
				buf[freqIdx*MAX_HSIO_SYS_LANE_QTY+laneIdx].step1stFailT2max =
				buf[freqIdx*MAX_HSIO_SYS_LANE_QTY+laneIdx].step1stFailT3min =
				buf[freqIdx*MAX_HSIO_SYS_LANE_QTY+laneIdx].step1stFailT3max = 0 ;
			buf[freqIdx*MAX_HSIO_SYS_LANE_QTY+laneIdx].present = false ;
			buf[freqIdx*MAX_HSIO_SYS_LANE_QTY+laneIdx].freq = freqs[freqIdx];
		}
	}
}
static char defaultSN[]="11111111";
static const char* sn ;
static DcvStatus
dataLogJitter( evPinIterator iter, laneStats* buf, basicPatParams& params )
{
	int sum, widthInTicks, laneIndex, freqStep  ;
	int TestID ;
	double freq ;
	sn = defaultSN ;
	DcvStatus status = DcvPass ;
	sprintf(message, "lane\tSerial Number\tfGHz\tfl0min\tstp0min\tfl0max\tstp0max\tfl1min\tstp1min\tfl1max\tstp1max\tfl2min\tstp2min\tfl2max\tstp2max\tfl3min\tstp3min\tfl3max\tstp3max\tticWid\tMinOpen");
	if ( params.jitterEnableVerbose ) tester->DLogTestMessage(1, message);
	iter.Start();
	for ( EV_Pgid lane = iter.Next(); !iter.Done() ; lane = iter.Next() ){
		laneIndex = (lane.GetTCResource()-baseAllPins )/4 ;
		sn = getSerialNum(lane.GetTCResource()) ;
		for ( freqStep = 0 ; freqStep < NUM_OF_FREQS ; freqStep++ ) {
			if ( buf[freqStep*MAX_HSIO_SYS_LANE_QTY+laneIndex].present == false ) continue ;
			freq = buf[freqStep*MAX_HSIO_SYS_LANE_QTY+laneIndex].freq ;
			sum = buf[freqStep*MAX_HSIO_SYS_LANE_QTY+laneIndex].step1stFailT0min+
				buf[freqStep*MAX_HSIO_SYS_LANE_QTY+laneIndex].step1stFailT0max ;
			int tmpSum = buf[freqStep*MAX_HSIO_SYS_LANE_QTY+laneIndex].step1stFailT1min+
				buf[freqStep*MAX_HSIO_SYS_LANE_QTY+laneIndex].step1stFailT1max ;
			if ( tmpSum < sum ) sum = tmpSum ;
			tmpSum = buf[freqStep*MAX_HSIO_SYS_LANE_QTY+laneIndex].step1stFailT2min+
				buf[freqStep*MAX_HSIO_SYS_LANE_QTY+laneIndex].step1stFailT2max ;
			if ( tmpSum < sum ) sum = tmpSum ;
			tmpSum = buf[freqStep*MAX_HSIO_SYS_LANE_QTY+laneIndex].step1stFailT3min+
				buf[freqStep*MAX_HSIO_SYS_LANE_QTY+laneIndex].step1stFailT3max ;
			if ( tmpSum < sum ) sum = tmpSum ;
			widthInTicks = 32*calcSubRate(freq) ;
			if ( params.jitterEnableVerbose ) {
				sprintf(message, "%02d\t%s\t%g\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d",
					laneIndex,
					sn,
					freq/1e9,
					buf[freqStep*MAX_HSIO_SYS_LANE_QTY+laneIndex].fcountT0min,
					buf[freqStep*MAX_HSIO_SYS_LANE_QTY+laneIndex].step1stFailT0min,
					buf[freqStep*MAX_HSIO_SYS_LANE_QTY+laneIndex].fcountT0max,
					buf[freqStep*MAX_HSIO_SYS_LANE_QTY+laneIndex].step1stFailT0max,

					buf[freqStep*MAX_HSIO_SYS_LANE_QTY+laneIndex].fcountT1min,
					buf[freqStep*MAX_HSIO_SYS_LANE_QTY+laneIndex].step1stFailT1min,
					buf[freqStep*MAX_HSIO_SYS_LANE_QTY+laneIndex].fcountT1max,
					buf[freqStep*MAX_HSIO_SYS_LANE_QTY+laneIndex].step1stFailT1max,

					buf[freqStep*MAX_HSIO_SYS_LANE_QTY+laneIndex].fcountT2min,
					buf[freqStep*MAX_HSIO_SYS_LANE_QTY+laneIndex].step1stFailT2min,
					buf[freqStep*MAX_HSIO_SYS_LANE_QTY+laneIndex].fcountT2max,
					buf[freqStep*MAX_HSIO_SYS_LANE_QTY+laneIndex].step1stFailT2max,

					buf[freqStep*MAX_HSIO_SYS_LANE_QTY+laneIndex].fcountT3min,
					buf[freqStep*MAX_HSIO_SYS_LANE_QTY+laneIndex].step1stFailT3min,
					buf[freqStep*MAX_HSIO_SYS_LANE_QTY+laneIndex].fcountT3max,
					buf[freqStep*MAX_HSIO_SYS_LANE_QTY+laneIndex].step1stFailT3max,
					widthInTicks,
					sum
					);
					tester->DLogTestMessage(1, message);
			}
			TestID =  widthInTicks ;
			TestID += (freqStep+1) * laneIndex * 256 ;
			double p2pJitter = 1.0- 1.0*sum/widthInTicks;
			double period = 1/freq ;
			p2pJitter *= period ;
			p2pJitter /= 2.0 ; //Tx and Rx have approx equal contribution... Howard/Warren N agree OC 2/14/11
			sprintf(message,"\t\tsn %s\tfreq %gGHz\teye %d\tperWidth %d", sn, freq/1e9, sum, widthInTicks  );
			if ( ! tester->DLog ( TestID,				//int testINumber,
				 "Jitter Measure",						//const char * testName,
				 p2pJitter,								//double value,
				 -30.0e-12,   							//double minVal, average is around 20ps...
				 60.0e-12,    							//double maxVal,
				 U_s,          							//STI_UNITS units,
				 message, 								//const char * comment,
				 getDigitalSlotNum(lane.GetTCResource()),	//int slot,
				 laneIndex) ) status = DcvFail ;		//int pin,
		}
	}
	return status ;
}
static void
scanForNoFails(evPinIterator iter, laneStats* buf, int subRate )
{
	int laneIndex ;
	iter.Start();
	for ( EV_Pgid lane = iter.Next(); !iter.Done() ; lane = iter.Next() ){
		laneIndex = (lane.GetTCResource()-baseAllPins )/4 ;
		if ( buf[laneIndex].present == false ) continue ;
		//the case of no fail found, have to replace stepOfFirstFail with 16*subRate
		if ( ( buf[laneIndex].fcountT0max == -1 ) && ( buf[laneIndex].step1stFailT0max == 0 ) )
			buf[laneIndex].step1stFailT0max = 16*subRate ;
		if ( ( buf[laneIndex].fcountT0min == -1 ) && ( buf[laneIndex].step1stFailT0min == 0 ) )
			buf[laneIndex].step1stFailT0min = 16*subRate ;

		if ( ( buf[laneIndex].fcountT1max == -1 ) && ( buf[laneIndex].step1stFailT1max == 0 ) )
			buf[laneIndex].step1stFailT1max = 16*subRate ;
		if ( ( buf[laneIndex].fcountT1min == -1 ) && ( buf[laneIndex].step1stFailT1min == 0 ) )
			buf[laneIndex].step1stFailT1min = 16*subRate ;

		if ( ( buf[laneIndex].fcountT2max == -1 ) && ( buf[laneIndex].step1stFailT2max == 0 ) )
			buf[laneIndex].step1stFailT2max = 16*subRate ;
		if ( ( buf[laneIndex].fcountT2min == -1 ) && ( buf[laneIndex].step1stFailT2min == 0 ) )
			buf[laneIndex].step1stFailT2min = 16*subRate ;

		if ( ( buf[laneIndex].fcountT3max == -1 ) && ( buf[laneIndex].step1stFailT3max == 0 ) )
			buf[laneIndex].step1stFailT3max = 16*subRate ;
		if ( ( buf[laneIndex].fcountT3min == -1 ) && ( buf[laneIndex].step1stFailT3min == 0 ) )
			buf[laneIndex].step1stFailT3min = 16*subRate ;
	}
}
static void
initCmpLevels(evPinIterator iter, double upCmp, double dnCmp )
{
	iter.Start();
	for ( EV_Pgid lane = iter.Next(); !iter.Done() ; lane = iter.Next() ){
		// tr_write_float(BDCRHREF, lane, upCmp, 0 );
		tr_write_float(BDCRHREFU, lane, upCmp, 0 );
		tr_write_float(BDCRHREFD, lane, dnCmp, 0 );
	}
}


static bool
checkSdRevLevel(evPinIterator iter )
{
	unsigned int fwVersion ;
	iter.Start();
	for ( EV_Pgid lane = iter.Next(); !iter.Done() ; lane = iter.Next() ){
		fwVersion = 0xff & tr_read_int(TPA_0, SFPGAREV, lane, 0);
		if ( fwVersion < 4 ) {
			cout << "detected SD FW version which will hang in eye mask state machine, skipping..." << endl ;
			return false ;
		}
	}
	return true ;
}
DcvStatus
patLoadTestCases::jitterMeasure()
{
	int aborted = 0 ;
	DcvStatus status = DcvPass ;
	HsioDcvPattern pat;

	laneStats laneStat[NUM_OF_FREQS][MAX_HSIO_SYS_LANE_QTY] ;
	EV_Pgid pg = _pinId ;
	HsioPinGroupFilter SDs(_pinId, 4);
	evPinIterator sdIter(SDs.DlogGroup());
	bool debugOutput = _dataLogRaw ;
	bool firstPat = true ;
	bool bstat ;
	basicPatParams& params = basicParams ;
	HsioDcvPattern patFreeze(false); //no frequency reset, preserve sync and hopefully freeze track
	HsioLapisFreq Freq ;

	if ( false == ( bstat =  pat.dcvPatLoad("HsioJitMeasUsingEyeMask.pat") ) ) return DcvFail ;
	//do not execute on older SD FW versions
	if ( false == checkSdRevLevel(pat.getRxLaneIter()) ) return DcvNotDone ;

	_levels(pg) ;

	if ( ( params.jitterOverrideFreq1 >= 200e6 ) && ( params.jitterOverrideFreq1 <= 6.4e9 ) )
		freqs[0] =  params.jitterOverrideFreq1 ;
	if ( ( params.jitterOverrideFreq2 >= 200e6 ) && ( params.jitterOverrideFreq2 <= 6.4e9 ) )
		freqs[1] =  params.jitterOverrideFreq2 ;
	if ( ( params.jitterOverrideFreq3 >= 200e6 ) && ( params.jitterOverrideFreq3 <= 6.4e9 ) )
		freqs[2] =  params.jitterOverrideFreq3 ;
	if ( ( params.jitterOverrideFreq4 >= 200e6 ) && ( params.jitterOverrideFreq4 <= 6.4e9 ) )
		freqs[3] =  params.jitterOverrideFreq4 ;
	if ( params.jitterFrequncyDefault == true ) {
		freqs[0]=F1 ; freqs[1] = F2 ; freqs[2]= F3 ; freqs[3]= F4 ;
	}
	initBuf(&laneStat[0][0]);

	int edges = EYE_MASK_2PT ;
	if ( params.jitterEMmode >= EYE_MASK_2PT && params.jitterEMmode <= EYE_MASK_6PT )
		edges = params.jitterEMmode ;
	eyeMaskMode(sdIter, true, edges );
	initCmpLevels(pat.getRxLaneIter(),params.jitterCmpHUP, params.jitterCmpHDN );
	for (int freq = 0 ; freq < NUM_OF_FREQS ; freq++ ){
		if ( false == ( bstat =  pat.dcvPatLoad("HsioJitMeasUsingEyeMask.pat") ) ) return DcvFail ;
		double f1 = freqs[freq] ;
		sprintf(message,"Setting Frequency %gGHz",f1/1e9);
		tester->DLogTestMessage(1, message);
		if ( false == ( bstat = Freq.setFreq(SDs.DlogGroup(), f1) ) ) return  DcvFail ;
		unsigned int subRate = calcSubRate(f1) ;
		firstPat = true ;
		for ( int edge = 0 ; edge < edges ; edge++ ) {
			for ( int dir = 0 ; dir < 2 ; dir++ ) {
				for ( int tick = 1 ; tick <= 16*subRate; tick++ ) {
					setEyeMaskStrobes(pat.getRxLaneIter(), subRate, edge, tick, dir );
					if ( firstPat == true ) {
						if ( false == ( bstat = pat.dcvPatLaunch(false, 0, false) ) ) return DcvFail ; //no debug output
						firstPat = false ;
						if ( false == processFails( pat.getRxLaneIter(),
													&laneStat[freq][0], freq, edge, edges,
													tick, dir, f1, basicParams, pat )
							) break;
						if ( false == ( bstat =  patFreeze.dcvPatLoad("HsioJitStayInFeeze.pat") ) ) return DcvFail ;
					}
					else{
						if ( false == ( bstat = patFreeze.dcvPatLaunch(false, 0, false) ) ) return DcvFail; //no dbg output
						if ( false == processFails( patFreeze.getRxLaneIter(),
													&laneStat[freq][0], freq, edge, edges,
													tick, dir, f1, basicParams, patFreeze )
							) break;
					}
				}
			}
		}
		scanForNoFails(pat.getRxLaneIter(),&laneStat[freq][0], subRate);
	}
	eyeMaskMode(sdIter, false, edges);
	//to stop on a particular step, use test tool parameters, otherwise datalog is post-mortem
	status = dataLogJitter( pat.getRxLaneIter(), &laneStat[0][0], basicParams ) ;
	return status ;
}
DcvStatus
patLoadTestCases::perLaneMatch()
{
	EV_Pgid pg = _pinId ;
	bool debugOutput = _dataLogRaw ;
	bool bstat  ;
	basicPatParams& params = basicParams ;
	HsioDcvPattern pat;
	DcvStatus status = DcvPass ;
	HsioLapisFreq freqObj ;
	double txFreq, rxFreq ;
	_levels(pg) ;
	sprintf(message,"perLaneMatch.pat" );
	tester->DLogTestMessage(1, message);

	if (params.isSpecialFingerBoard){
		cout<<" WARNING you have selected to run this diag with the special loopBack Finger Card"<<endl; 
		cout<<" The loopBack connection configurations are:  Lane0 <=>Lane5,   Lane1 <=>Lane4,  Lane2 <=>Lane7, Lane3 <=>Lane6 "<<endl; 
		cout<<" If the fail moves to a different lane(from the time it was run with the original Finger Card), It means the transmit is bad,"<<endl;
		cout<<" Otherwise it is the receive that is bad \n"<<endl; 
	}

	bstat =  pat.dcvPatLoad(message) ;
	int slot = getBaseHsioSlot(pat.getRxLaneIter());
	int ch = getBaseHsioPin(pat.getRxLaneIter() );

	HsioPinGroupFilter lanes(pg, 2);
	evPinIterator laneIter(lanes.DlogGroup() ) ;

	dataLog(pat, "Loading perLaneMatch.pat", bstat ) ;
	if ( bstat == false ) return DcvFail ;
	pat.getTxRxFreq(txFreq, rxFreq);

	// The special loopback finger card will be used to determine if a failure is a Transmit or a receive problem.
	// the special finger board has the lanes looped-back differently from the regular loopback.
	// the regular loopBack finger card has the following connections:
	// Lane0 <=>Lane4,   Lane1 <=>Lane5,  Lane2 <=>Lane6, Lane3 <=>Lane7, 
	// The speacial loopBack has the odd and even lanes connection swapped from above. ie:
	// Lane0 <=>Lane5,   Lane1 <=>Lane4,  Lane2 <=>Lane7, Lane3 <=>Lane6, 
	// toggeling the lsb bit will enable us to load the even lane MatchWord to the odd lane (and vise versa).
	//
	int flipLsbBit = (params.isSpecialFingerBoard)? 1: 0;
	setPerLaneMatchWords( flipLsbBit);

	if ( params.perLaneOverride == true ){
		bstat = freqObj.setFreq(pg, params.perLaneFrequency ) ;
		dataLog(pat, "overriding frequency in perLaneMatch.pat", bstat ) ;
		if ( bstat == false ) return DcvFail ;
	}
	bstat = pat.dcvPatLaunch(false /*bool block*/, 0 /*uInt timeoutMsi*/, debugOutput ) ;
	bstat = dataLog(pat, "Launching perLaneMatch.pat", bstat ) ;
	outFreq( txFreq, rxFreq);
	if ( bstat == false ) return DcvFail ;
	return status ;
}

extern DcvStatus LodiTemperature (EV_Pgid pinId, double max_temp_value, int tid) ;

// return one of these: DcvPass, DcvFail, DcvHalted, DcvNeedReCal, DcvNotDone
DcvStatus patLoadTestCases::Test()
{
	DcvStatus status = DcvPass ;  //pass

	if ( basicParams.bramSize)
		setBram(basicParams.bramStart, basicParams.bramSize, basicParams.bramVal, false /*do both rx and tx*/ );
	if ( basicParams.sdramSize)
		setSdram(basicParams.sdramStart, basicParams.sdramSize, basicParams.sdramVal );
	switch (_testEnabled ) {
		case _BasicPatTestCase_:
			status = basicPatLoad();
			break;
		case _SdramScanFreq_ :
			status = sdramLBScan();
			break;
		case _BuiltInPatterns_ :
			status = builtInPatterns();
			break;
		case _NoClockStart_ :
			status = noClockRestart();
			break;
		case _PrbsSeedPerLane_ :
			status = prbsPerLane();
			break;
		case _SdramBus_ :
			status = sdramBusChar();
			break;
		case _perLaneMatch_ :
			status = perLaneMatch();
			break;
		case _Experimental_ :
			status = experimental();
			break;
		case _JitterMeasure_ :
			status = jitterMeasure();
			break;
	}
	if ( getenv("DCV_EOP_REPORT_TEMPERATURE"))
		LodiTemperature (_pinId , 80.0 , 996274 ) ;
	return (status);
}
