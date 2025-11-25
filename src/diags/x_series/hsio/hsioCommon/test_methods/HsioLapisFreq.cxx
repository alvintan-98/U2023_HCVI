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
// Module:  HsioLapisFreq.cxx
//
// Purpose: Base class for handling timing setups for DCV HSIO
//
// History:
//          20100225 -ovi c.	- preliminary., based on John Rask's START_CLOCKS
//									test bench task.
//
////////////////////////////////////////////////////////////////////////////////////
#include "HsioLapisFreq.hxx"
#include "BaseEtic.hxx"
#include "HsioDcvLibrary.hxx"
#include "tr_hsio_typedefs.h"
#include "PinSupport.h"

// comments from Sapphire code:

//Now ratioMap contains lists of the PossibleLapisSettings that
//go with each DDS ratio.  Now let's turn the map into a sorted
//list.  The sorting should push the best possible choice up to
//the top of the list.
//
//Here are the sort parameters:
//1. Longer lists are better, since they are closer to convering
//   all the time domains.
//2. Fewer jittery entries are obviously better.
//3. Smaller DDS ratio numerators are better because they minimize
//   the moon.
//4. Larger DDS ratio denominators are better because they minimize
//   the moon.


const static double MAX_LAPIS_FREQ	= 6.4e9 ;
const static double MIN_LAPIS_FREQ	= 3.2e9 ;
const static double MAX_HSIO_FREQ	= MAX_LAPIS_FREQ ;
const static double MIN_HSIO_FREQ	= 100.0e6 ;
const static double MAX_DDS_FREQ	= 500.0e6 ;
const static double MIN_DDS_FREQ	= 250.0e6 ;
const static double HiLoRangeCutOff	= 4.65e9 ;
const static double MIN_PFD	= 100.0e6 ; //see Potomac pdf for Phase Freq. Detector
const static double MAX_PFD	= 275.0e6 ; //see Potomac pdf for Phase Freq. Detector
const static double FREQ_RESOLUTION = 1.0/pow(2.0,16.0); //1/2^16 from DDS doc, spec table at the end

const static int MAX_M = 29 ;
const static int MIN_M = 6 ;
const static int MAX_N = 5 ;
const static int MIN_N = 2 ;

static const uInt writeDdsInst	= 0x900 ;
static const uInt readDdsInst	= 0x100 ;
static const uInt DEBUG_INFO = 0 ;
static const uInt TESTING_OOB_BIG_DELAY = 0 ;
static const uInt TIMEOUT_NS = 0 ;
static const uInt DEBUG_INFO1 = 1 ;
static const uInt REFCLK_RST_OFF = 0x3 << 0 ;
static const uInt REFCLK_RST_ON  = 0x2 << 0 ;
static const uInt QCLK_RST_OFF  = 0x3 << 2 ;
static const uInt QCLK_RST_ON  = 0x2 << 2 ;
static const uInt SOFTRST_OFF = 0x3 << 4 ;
static const uInt SOFTRST_ON = 0x2 << 4 ;
static const uInt noOp	= 0xffff ;
static const uInt ddsDataInit[][3] = {
	0x900,		0x0,		0x4010,			//Ctrl1, inst 0
	0x901,		0x0,		0x0790017,		//ctrl2, inst 1
	0x906,		0x0989,		0x68000000,		//10MHz*2^20 ????? inst 6
	0xb10,		0x0,		0x09020099,		//Serial config inst 0x10, inst 0x10
	0xb11,		0x0,		0x090,			//Power/reset, inst 0x011
	0xb14,		0x01DCD,	0x6500000,		//500MHz refclk, inst 0x14
	noOp,		0x0,		0x0
};


HsioLapisFreq::HsioLapisFreq()
{
	oneSlot = ev_PG_Allocate(BASE_SHMINFO);
	pg = ev_PG_Allocate(BASE_SHMINFO);
	pgSlots = ev_PG_Allocate(BASE_SHMINFO) ;
	m_CalledFromPatternLoader = true ;
}
HsioLapisFreq::~HsioLapisFreq()
{
	ev_PG_Deallocate((int) oneSlot);
	ev_PG_Deallocate((int) pg);
	ev_PG_Deallocate((int) pgSlots);
}


bool
HsioLapisFreq::validFreq(double refclk, double lapisFreq, int lapisSubRate, int m, int n )
{
	if ( (refclk/n < MIN_PFD) || (refclk/n > MAX_PFD) ) return false ; // 275MHz < PFD < 100MHz
	if ( refclk < MIN_DDS_FREQ || refclk > MAX_DDS_FREQ ) return false ;
	if ( lapisFreq > MAX_LAPIS_FREQ || lapisFreq < MIN_LAPIS_FREQ ) return false ;
	if ( lapisSubRate < 0 || lapisSubRate > 5 ) return false ;
	if ( m > 29 || m < 6 ) return false ;
	if ( n > 5 || n < 2 ) return false ;
	return true ;
}
//finds first valid combo and returns, does not program the hw
bool
HsioLapisFreq::calcParams(double Freq, uInt* m_count, uInt* n_count,
							double* refClk, bool* hiRange, uInt* lapisSubRate )
{
	int n, m;
	char* backwards ;
	bool found = false ;
	double freq  = Freq ;
	double refclk ;
	*lapisSubRate = 0 ; //power of 2 of divisor to be programmed into registers
	while ( freq < MIN_LAPIS_FREQ ) {
		freq *= 2 ;
		*lapisSubRate += 1 ;
		/* printf("for dut Freq %g subrate is %d and refclk is %g\n", Freq,  lapisSubRate, freq); */
	}
	if ( freq > HiLoRangeCutOff ) *hiRange = true ;
	else *hiRange = false ;

	backwards = getenv("BackwardsMN");
	if ( backwards == NULL ) {
		for ( m = MIN_M ; (m <= MAX_M ) && !found ; m++ ) {
			for ( n = MIN_N ; (n <= MAX_N ) && !found ; n++ ) {
				refclk = ( freq * n ) / ( 2 * m )  ;
				if ( validFreq(refclk, freq, *lapisSubRate, m, n ) ){
					found = true ;
					break;
				}
			}
			if ( found == true ) break ;
		}
	}
	else{
		for ( m = MAX_M ; (m >= MIN_M ) && !found ; m--) {
			for ( n = MAX_N ; (n >= MIN_N ) && !found ; n-- ) {
				refclk = ( freq * n ) / ( 2 * m )  ;
				if ( validFreq(refclk, freq, *lapisSubRate, m, n ) ){
					found = true ;
					break;
				}
			}
			if ( found == true ) break ;
		}
	}

	if ( found ) {
		*n_count = n ; *m_count = m ; *refClk = refclk ;
		return true ;
	}
	else return false ;
}
bool
HsioLapisFreq::calc2ndParams(double Freq, double refClk,
	uInt* m_count, uInt* n_count, bool* hiRange, uInt* lapisSubRate )
{
	int n, m;
	bool found = false ;
	double freq  = Freq ;
	*lapisSubRate = 0 ; //power of 2 of divisor to be programmed into registers
	while ( freq < MIN_LAPIS_FREQ ) {
		freq *= 2 ;
		*lapisSubRate += 1 ;
		/* printf("for dut Freq %g subrate is %d and refclk is %g\n", Freq,  lapisSubRate, freq); */
	}
	if ( freq > HiLoRangeCutOff ) *hiRange = true ;
	else *hiRange = false ;

	for ( m = MIN_M ; (m <= MAX_M ) && !found ; m++ ) {
		for ( n = MIN_N ; (n <= MAX_N ) && !found ; n++ ) {
			if ( fabs(refClk - freq * n / ( 2 * m ) ) > FREQ_RESOLUTION ) continue ;
			if ( validFreq(refClk, freq, *lapisSubRate, m, n ) ){
				found = true ;
				break;
			}
		}
		if ( found == true ) break ;
	}
	if ( found ) {
		*n_count = n ; *m_count = m ;
		return true ;
	}
	else return false ;
}
bool
HsioLapisFreq::_setFreq(EV_Pgid pins, double Freq, bool bistStart)
{
	return setDualFreq(pins, Freq, pins, Freq, bistStart) ;
}

inline bool
HsioLapisFreq::freqLimitsOK(double Freq)
{
	if ( ( Freq < MIN_HSIO_FREQ ) || ( Freq > MAX_HSIO_FREQ ) ) return false ;
	return true ;
}
bool
HsioLapisFreq::setFreq(EV_Pgid pins, double Freq, bool bistStart)
{
	m_CalledFromPatternLoader = true ;
	if ( freqLimitsOK(Freq) == false ) return false ;
	return _setFreq(pins, Freq, bistStart) ;
}
bool
HsioLapisFreq::setFreq(int Slot, EV_Pgid pins, double Freq, bool bistStart)
{
	m_CalledFromPatternLoader = false ;
	evPinIterator inputPins(pins);
	if ( freqLimitsOK(Freq) == false ) return false ;
	ev_PG_Clear (oneSlot);
	inputPins.Start();
	int pinCount = 0 ;
	for ( EV_Pgid pin = inputPins.Next(); !inputPins.Done(); pin = inputPins.Next() ) {
		if ( getHsioCardNum(pin.GetTCResource()) != Slot ) continue ;
		oneSlot += pin ;
		pinCount++ ;
	}
	return _setFreq(oneSlot, Freq, bistStart) ;
}

void HsioLapisFreq::setPgs(EV_Pgid pgIn, EV_Pgid pgOut )
{
	EV_Pgid pin ;
	//this figures out what slot(s) are involved and expands pgid to include all
	//pins assicated with that slot
	std::vector <int> slots ;
	slots.clear();
	evPinIterator iLane(pgIn);
	iLane.Start();
	int slot = -1 ;
	for ( pin = iLane.Next() ; !iLane.Done() ; pin = iLane.Next() ){
		if ( slot == getHsioCardNum(pin.GetTCResource() ) ) continue  ;
		slots.push_back( slot = getHsioCardNum(pin.GetTCResource() ) ) ;
	}
	ev_PG_Clear (pgOut);
	EV_Pgid AllPins(EV_Pgid::NameToPin("ALL_serdes")) ;
	evPinIterator allPins(AllPins);
	int pinCount = 0  ;
	for ( int idx = 0 ; idx<slots.size() ; idx++ ) {
		allPins.Start();
		for ( pin = allPins.Next() ; !allPins.Done() ; pin = allPins.Next() ){
			slot = slots[idx] ;
			if ( slot ==  getHsioCardNum(pin.GetTCResource() ) ) {
				pgOut += pin ;
				pinCount++;
			}
		}
	}
	XS_N_EVe_VerifyPinGroup(pgOut); //loads pingroup to hardware

}
//limitation in use :
//The 2 pin lists have to be on seperate Lapis - thing will get mixed up if not
bool
HsioLapisFreq::setDualFreq(EV_Pgid pins1, double Freq1, EV_Pgid pins2, double Freq2, bool bistStart)
{
	uInt m1, n1, m2, n2;
	double refClk;
	bool useDriver, hiRange1, hiRange2 ;
	uInt lapisSubrate1, lapisSubrate2 ;
	bool status ;
	EV_Pgid AllPins(EV_Pgid::NameToPin("ALL_serdes")) ;
	XS_N_EVe_VerifyPinGroup(AllPins);


	//get SD to stop sending valids to Lapis while Lapis is being reprogrammed by the period driver
	if ( m_CalledFromPatternLoader ){
		tr_write_int(SRESET, AllPins, 0x1, 0 ) ;
	}
	else{
		pg = pins1 ;
		pg += pins2 ;
		XS_N_EVe_VerifyPinGroup(pg);
		setPgs(pg, pgSlots );
		tr_write_int(SRESET, pgSlots, 0x1, 0 ) ;
	}

	if ( ( Freq1 < MIN_HSIO_FREQ ) || ( Freq1 > MAX_HSIO_FREQ ) ) return false ;
	if ( ( Freq2 < MIN_HSIO_FREQ ) || ( Freq2 > MAX_HSIO_FREQ ) ) return false ;

	status = calcParams(Freq1, &m1, &n1, & refClk, &hiRange1, &lapisSubrate1);
	if ( status == false ) { if ( DEBUG_INFO1 ) printf("exit in setDualFreq after calcParams\n"); return false ; }
	status = calc2ndParams(Freq2, refClk, &m2, &n2, &hiRange2, &lapisSubrate2 );
	if ( status == false ) {
		status = calcParams(Freq2, &m2, &n2, &refClk, &hiRange2, &lapisSubrate2);
		if ( status == false ) { if ( DEBUG_INFO1 )
			printf("exit in setDualFreq after calcParams for Freq2 (reversed)\n"); return false ; }
		status = calc2ndParams(Freq1, refClk, &m1, &n1, &hiRange1, &lapisSubrate1 );
		if ( status == false ) { if ( DEBUG_INFO1 )
			printf("exit in setDualFreq after calc2ndParams for Freq1 (reversed)\n"); return false ; }
	}
	if ( status == false ) { if ( DEBUG_INFO1 ) printf("exit in setDualFreq after calc2ndParams\n"); return false ; }
	useDriver = (getenv("EV_SKIP_SET_PERIOD_DRIVER")== NULL ) ? true : false ;
	HsioPeriodSettings lPerSetStruct ;
	if ( m_CalledFromPatternLoader )
		lPerSetStruct.pins = AllPins;
	else
		lPerSetStruct.pins = pgSlots ;
	lPerSetStruct.ddsPeriod = 1.0/refClk ;
	lPerSetStruct.bistStart = bistStart ;
	lPerSetStruct.lapA.userPeriod = 1.0/Freq1 ; lPerSetStruct.lapB.userPeriod = 1.0/Freq2 ;
	lPerSetStruct.lapA.N_Count = n1 ; 			lPerSetStruct.lapB.N_Count = n2 ;
	lPerSetStruct.lapA.M_Count = m1 ; 			lPerSetStruct.lapB.M_Count = m2 ;
	lPerSetStruct.lapA.subDiv = lapisSubrate1 ;	lPerSetStruct.lapB.subDiv = lapisSubrate2 ;
	//the lapis period driver will assume packet 0 is for SD0/Lapis0 and packet 1 is for SD1/Lapis 1
	//and will iterate on Pgids, executing only on the first of each Lapis...
	//caller code does not need to break the pin lists into two independent ones.
	// tr_write_int(BLAPVBG, lPerSetStruct.pins, 0xccc, 0 );
	// tr_write_int(SLAPVBGCR, lPerSetStruct.pins, 0xcccc, 0 );
	// tr_write_int(DIAGLO, lPerSetStruct.pins, 0x26, 0 );
	int setPeriodReturnCode =
		ev_dcv_hsio_set_lapis_clocks(0, 0, (void*)&lPerSetStruct, sizeof(lPerSetStruct)) ;
	status = ( setPeriodReturnCode == 0 ) ? true : false ;
	if ( setPeriodReturnCode )
		printf("\n ev_dcv_hsio_set_lapis_clocks returns %d error code\n", setPeriodReturnCode ) ;
	return status ;
}


//these were not defined locally in John's code but they are assigned before used,
//so I need to check on types only in case where those are not obvious. I am concerned that
//they might be inputs to other processes...
#define UNDEFINED_IN_ORIG_CODE
#ifdef UNDEFINED_IN_ORIG_CODE
	// static uInt utils ;
	static uInt REFCLK_PERIOD ;
	// static uInt tx_data_skew[3] ;
	// extern uInt lcm(double, double ); // increase by factor of 80, a multiple of 40, 20 and 16
#endif

#if 0
//code from John Rask
    //------------------------------------------------------
    function [31:0] lcm;
    //------------------------------------------------------
    // least common multiplier function call gcd
        input [31:0] a,b;
        reg [31:0]   temp;
        reg [63:0]   prod; //prod needs to be big or it will overflow
        begin
            prod = a * b;
            temp = prod/gcd(a,b);
            lcm = temp;
        end
    endfunction

    //------------------------------------------------------
    function [31:0] gcd;
    //------------------------------------------------------
    // greatest common divisor fuction using Euclids algorithm
        input [31:0] a,b;
        reg [31:0]   ta,tb,tmod;
        begin
            ta = a;
            tb = b;
            while (tb != 0) begin
                tmod = ta % tb;
                ta = tb;
                tb = tmod;
            end
            gcd = ta;
        end
    endfunction
#endif

