
//******************************************************************************
//
//  Module : dctm_ck_loopback.cxx
//  Purpose: Source file for actm_ck_loopback tests
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "dctm_ck.h"  
//    #include "Chicklet.cpp"
//    #include "Pca9501.cpp"
//    #include "DCTM_ds1621.cpp"


// #include "dctm_ck_tests.mid"



#include "actm_ck_loopback.h"

#include "dctm_dcv_connections.h"


/* #include "GnuPlot.hxx" 
GnuPlot* pPlot;  // TODO: fix mid file link problem
 */

#define MAX_BREAK_STRING_LEN 1024

// WILL WE NEED AN ACTM Loopback Path Test Relay Group ? Won't DCTM cover it?

// Local file variables

static const int METER_BOX_GPIB_ADDR = 24;
static int valMR = 0;

//TODO dynamically allocate this memory -- WHY? What does it do?
/* 
static double MaybeUnneeded_dataArray[65536][2][4][4];   //65536 Meter,Range,Channel
static double MaybeUnneeded_dataArrayLowFreq[256][2][4][4];
static double MaybeUnneeded_dataArrayLowFreqSrc[256][4][4];
static double MaybeUnneeded_dataArraySrc[65536][4][4];
static double MaybeUnneeded_plotArray[65536][16];
static double MaybeUnNeeded_plotArray1[65536][16];
 */   // WHY???

int MaybeUnneeded_brdSerialNum;
unsigned int MaybeUnneeded_chicklet_status;
unsigned int MaybeUnneeded_chicklet_slot;

static unsigned short hvlb_cpld_reg[24] =
{
  3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};

const int MIN = 0;
const int MAX = 1;

#define DCTM_SYNC_DRV       0x11
#define DCTM_SYNC_RCV       0x12
#define DCTM_SYNC_TEST      0x13
#define DCTM_SYNC_READ      0x14
#define DCTM_CHAN_SEL       0x40
#define DCTM_TEST_REG       0x5f
#define DCTM_CH_CSR         0x80
#define HYDRA_TP_CNTL_REG   0x45

#define ADDRESS_64MEG   0x04000000

#define CHICKLET_LED_ON 1
#define DZ_ENB          0x20
#define AC_ENB          0x40
#define DC_ENB          0x80

#define ACQUIRE_DRIVE_0 0x002a
#define ACQUIRE_DRIVE_1 0x002b
#define DELAY_DRIVE_0   0x2a00
#define DELAY_DRIVE_1   0x2b00







//------------------------------------------------------------------------------
// Method: 			AC_Src_Mtr_Loopback
// Description:		Checker for things best tested by connecting achannel's Source to the channel's Meter. 
//                      All subtests are interconnect neutral- ABus, Backplane or Speciality IO can all be used
// Preconditions:	BoardInit
// Inputs:          	Slot and channel are specified via globals.
// Return:          	true=pass, false=fail
// Notes:
//       
//------------------------------------------------------------------------------
bool dctm_ck::AC_Src_Mtr_Loopback()
{
    DiagCriteriaFlt dlogF; 
    bool rtnBool = true;                      // AND the dlgBool result with this for each parameter
    bool dlgBool = false;                     // true=pass from dlogF or dlogI between function
    bool passBool = false;                   // pass/fail test result
    int sParamRangeNum = 0;                          // 0 = no range
    int mParamRangeNum = 0;                          // 0 = no range
    int numRelaysBackplane = 0;                         // number of relays in Backplane I/O test
    int numRelaysSpecialty = 0;                         // number of relays in Specialty I/O test
    int numRelaysAnalogBus = 0;                         // number of relays in AnalogBus I/O test
    int numRelaysOnboard = 0;                           // number of relays in Onboard I/O test
    int numRelaysCalBus = 0;                            // number of relays in CalBus I/O test
    int numRelaysCrossChannel = 0;                      // number of relays in CrossChannel I/O test
    int numRelayTestGroups = 0;                         // number of relay test groups
    UINT oviChannel;                                    // Ovi Channel to use 
    unsigned long long readRelays;                      // Status of relays that are set in the hardware
    unsigned long long getRelays;                       // Status of relays that are set in the software
    unsigned long long dctmAbusRelay;     // Holds ABus relay bit value - dependent on the channel number selected
    EV_String abusRelayNameString = "";   // DCTM relay name that connects the OVI to the Abus - channel dependent

    int srcParameterRangeNum;  // the major loop we'll look at all src ranges with the high meas. range
    int mtrParameterRangeNum;  // The minor loop - we'll briefly check the high gain ranges....

    bool setRtn;

    EV_String oviNameString = "";                       // Name of the Ovi Channel to use that connects to the ABus

    double sToleranceV = 0.015;      //  no-cal tolerance on Src forced voltage. will be a fn of range and spec funnel eventually
    double mToleranceV = 0.015;      //  no-cal tolerance on Mtr measured voltage. will be a fn of range and spec funnel eventually
 
    double zeroMeasured = 0.0;	// what meter, meter + source, read when trying to make 0.0. Useful for avoiding overhead issues.


    double sRngVal[]  =  {   -1.0e36,   0.6875,   1.375,   2.75,   5.5  };
    char sRngName [][13]={"S rng err", "0.6875", "1.375", "2.75", "5.5" }; // 

    double mRngVal[]  =  {   1.0e-36,   0.116,    1.16,    11.6  };
    char mRngName [][13]={"M rng err", "0.116",  "1.16",  "11.6" };

    double sFilterVal[]  =  {  0.0e-36,       340e3,            10.0e3,           1.0e3 };
    char sFilterName [][33]={"S Filter err", "340KHz_Lowpass", "10KHz_bandpass", "1KHz_bandpass" };
    // Do we need/have this??? int HEY YOU To Do todo????  sFilterFnArg []={ 0, 340KHz_Lowpass, 10KHz_bandpass, 1KHz_bandpass }; 


    enum interCons {    NO_INTER_CON, A_BUS,  BK_PLN,  SPECIALTY, NUM_OF_INTERCONS };
    char interConNames[][13] = { "", "Abs", "Bkp", "spC"};

    int interConnect; // counter for looping through the various interconnects - abus, backplane, speciality...
    int testIdx; // counter for looping through the tests, orthagonal to the interconnects
    EV_String paramString = "";

    int cnt; // counting variable for init loops

    const int MAX_DATA_ARRAY = 2048;


	long locMeasMin;
	long locMeasMax;
	long halfWaveCnt;
	double measureMin;
	double measureMax;
	double measureAStaticAmplitude;
	double measMax_minus_Min;

    char someBigString[ 1024 ];

/*
	// Test conditions for every test
Load:                on, off/disconnected. Use OVI?
technique:           Direct, Null
Source Ranges:       // 1,2,3,4 = 0.6875, 1.375, 2.75, 5.5V
Source Values:       0.0000, +/-1 to 5%, +/-40-50% +/- 90-95%
Common Mode Values:       0.0000, +/-1 to 5%, +/-40-50% +/- 90-95%
Measure Ranges:      11.6V, 1.16V, 0.116V
Sampling Freqency:   500KHz, 1000KHz
Synthesis Frequency: min? to max?
connection path:     Differential, Psuedo Differential
Common Mode          0.0000, +/-40-50%, +/-90-95%?
Source Filter:       100KHz Low Pass, 10KHz Band Pass, 1KHz Band Pass
Meter Filter         none, 200KHz Low Pass
Measure Type:        Amplitude(s), min, max, sigma, range; straight FFT; Carl's Spectral Purity measurement family.
*/

// here's some big data structures for expect data, expected FFT, read-back data and FFT
// output. All doubles, fo course.

// Hmm, no monsters on the stack- I made these 4 2Meg each and it couldn't
// initialize them without getting lost...

    double bigExpectArray[ MAX_DATA_ARRAY ];
    double bigExpFFTArray[ MAX_DATA_ARRAY ];
    double bigRdArray[ MAX_DATA_ARRAY ];
    double bigFftArray[ MAX_DATA_ARRAY ];

// Initialize array with known data.
    for ( cnt = 0; cnt < MAX_DATA_ARRAY; cnt++ ) {
  		      bigRdArray[ cnt ] = 0.0;
		      bigFftArray[ cnt ] = 0.0;
		      bigExpectArray[ cnt ] = 0.0;
		      bigExpFFTArray[ cnt ] = 0.0;
    } // for...

// We'll see these again when they used in the thisTest array of actuals and
// the expectValArray array of expecteds.




    struct loopbackTest {
        int interCon;
	 	bool srcLoad;             // or no load
		bool nullMeas;            // or direct
		int srcRange;               // 1,2,3,4 = 0.6875, 1.375, 2.75, 5.5V   

        double srcFSRFraction;              // multiply * range value. Signed, strong, clever, be careful!
        double vCommFSRFraction;          // multiply * range value. Signed, strong, clever, be careful!
		int mtrRange;               // 1,2,3 = 0.116, 1.16, 11.6V
		double mtrFreq;
		double synthFreq;
		double srcFreq;
		int int_srcFilter;            // 1,2,3: 340KHz_Lowpass, 10KHz_bandpass, 1KHz_bandpass - or should this be an enum?\

    // testArray[testIdx].a200KHz_Meas_lowpass,  // or no meas filter <-- this needs to be a DCTM_AMSR_FILTER []
       DCTM_AMSR_FILTER a200KHz_Meas_lowpass; // enum values: DCTM_AMSR_FILTER_LOWPASS_200KHZ,
                                              // DCTM_AMSR_FILTER_BYPASS,

        double delay;
		bool useAltClock;
        long long rawBitsIfNeeded;    // relay word for everything EXCEPT loopback path.
        
		EV_String descString;                // Parameter description used in DefineParameter()
        EV_String breakString;                // Break information used in BreakWhenSelected()
//        DCTM_METER_OFFSET_MODE offsetMode;   // Now in the header below...  DCTM_METER_OFFSET_AM_AGND, ASCM or AMDZ
		double fundamentalPhase;            // and this
        DCTM_ASRC_CONFIG srcConfig;       // etc...
        int harmonicNum;  
        double* harmonicAmplitudesArray; 
        double* harmonicPhasesArray; 

	}; // end of struct loopbackTest

// for readability, these can be used in the array-of-structs // definition/declaration below
    const DCTM_ASRC_CONFIG  DIFF_CONFIG = DCTM_ASRC_CONFIG_DIFF;
    const DCTM_AMSR_FILTER LOW_PASS = DCTM_AMSR_FILTER_LOWPASS_200KHZ;
    const DCTM_AMSR_FILTER BY_PASS = DCTM_AMSR_FILTER_LOWPASS_200KHZ;

// interconnect relay bits: Thees are zero, and I hope they'll stay 0 and we
// can get rid of them, BUT, if we need to add some bit bashing along with the
// interconnect call, here is the data field for it.
    long long rawBS2G = 0x0; //  sel. agnd at mux, mux out to mtr h & l.  whatever we have to add to get meter hi and low both grounded
    long long rawB_S1B = 0x0;  //  Normal Src connect to Mtr on ABus, ABus12 CONNECTED: - shorts inputs together - OK for driver hw?
    long long rawB1BR = 0x0;  //  Normal Src connect to Mtr on ABus, ABus12 OPEN: Diff. of SRC applied to Diff inputs of Mtr


    unsigned short * unneeded_usNul = (unsigned short *)0;  // have to cast this, right?
    double * dNul = (double *)0;                   // have to cast this, right?

// These p#D variables are equal to pointers with longer names- strictly to
// keep this readbable:
    unsigned short elevenUShorts[ 11 ] = { 0, 0, 0, 0,   0, 0, 0, 0,   0, 0, 0 };
    unsigned short * p11US = (unsigned short*) &elevenUShorts;

    double elevenDoubles[ 11 ] = { 0.0, 0.0, 0.0, 0.0,   0.0, 0.0, 0.0, 0.0,    0.0, 0.0, 0.0 };
    double * p11D = (double *)&elevenDoubles;

    double aHundredAndOneDoubles[ 101 ];
    double * p101D = (double *)&aHundredAndOneDoubles;
    for ( cnt = 0; cnt < 101; cnt++ ) { p101D[ cnt ] = 0.0; }

    double tenTwentyFiveDoubles[ 1025 ];
    double * p1025D = (double *)&tenTwentyFiveDoubles;
    for ( cnt = 0; cnt < 1025; cnt++ ) { p1025D[ cnt ] = 0.0; }


loopbackTest testArray[] = {

/*                                                                                                                  
 Int                       src    vComm                                                  use                                             harmon harmon harmon
 con-   src     null  src  FSR    FSR    mtr  mtr   synth  src   src   200K   de-  Alk   other   desc    break offset fund  src    Num    Amp    Phas
 ect    load    meas  Rng  Fract  Fract  Rng  Freq  Freq  Freq   Fltr   Low   lay  Clk   relays  str     str   Mode   Phas  Config        Rray   Rray
------------------------------------------------------------------------------------------------------------------------------------------------------------------------
aBus                   1    1.0    0.0   1   1.00   0-192  0-96  1     off  0.001 True  0x(0l)  "fstat  "stop  none   -Pi   only          &y     &z
bkPln     on    nul    2   -0.45  -0.45  2   MHz     KHz    KHz  2     on         False 0xFFFF   test"   in"   loTerm  ...  diff          (dbl) (dbl)
specialty off   dir    3    etc          3                       3                                             cmvTerm Pi   allowed int 
                       4 
------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */
// we really want to start with both inputs to the meter grounded and ignore the source:
{A_BUS, FALSE,  FALSE, 1, 0.000,  0.000,  3, 5.0e5, 1.92e5, 1.0e4, 1, BY_PASS, 0.001, FALSE, rawBS2G, " Gnd", "",  0.0, DIFF_CONFIG, 1, p11D, p11D },
{A_BUS, FALSE,  FALSE, 1, 0.000,  0.000,  2, 5.0e5, 1.92e5, 1.0e4, 1, BY_PASS, 0.001, FALSE, rawBS2G, " Gnd", "",  0.0, DIFF_CONFIG, 1, p11D, p11D },
{A_BUS, FALSE,  FALSE, 1, 0.000,  0.000,  1, 5.0e5, 1.92e5, 1.0e4, 1, BY_PASS, 0.001, FALSE, rawBS2G, " Gnd", "",  0.0, DIFF_CONFIG, 1, p11D, p11D },

{A_BUS, FALSE,  FALSE, 1, 0.000,  0.000,  3, 5.0e5, 1.92e5, 1.0e4, 1, BY_PASS, 0.001, FALSE, rawB1BR, " 0.0", "",  0.0, DIFF_CONFIG, 1, p11D, p11D },
{A_BUS, FALSE,  FALSE, 2, 0.000,  0.000,  3, 5.0e5, 1.92e5, 1.0e4, 1, BY_PASS, 0.001, FALSE, rawB1BR, " 0.0", "",  0.0, DIFF_CONFIG, 1, p11D, p11D },
{A_BUS, FALSE,  FALSE, 3, 0.000,  0.000,  3, 5.0e5, 1.92e5, 1.0e4, 1, BY_PASS, 0.001, FALSE, rawB1BR, " 0.0", "",  0.0, DIFF_CONFIG, 1, p11D, p11D },
{A_BUS, FALSE,  FALSE, 4, 0.000,  0.000,  3, 5.0e5, 1.92e5, 1.0e4, 1, BY_PASS, 0.001, FALSE, rawB1BR, " 0.0", "",  0.0, DIFF_CONFIG, 1, p11D, p11D },

{A_BUS, FALSE,  FALSE, 2, 0.000,  0.000,  2, 5.0e5, 1.92e5, 1.0e4, 1, BY_PASS, 0.001, FALSE, rawB1BR, " 0.0", "",  0.0, DIFF_CONFIG, 1, p11D, p11D },
{A_BUS, FALSE,  FALSE, 2, 0.000,  0.000,  1, 5.0e5, 1.92e5, 1.0e4, 1, BY_PASS, 0.001, FALSE, rawB1BR, " 0.0", "",  0.0, DIFF_CONFIG, 1, p11D, p11D },

{A_BUS, FALSE,  FALSE, 4, 0.100,  0.000,  3, 5.0e5, 1.92e5, 1.0e4, 1, BY_PASS, 0.001, FALSE, rawB1BR, " 10%", "",  0.0, DIFF_CONFIG, 1, p11D, p11D },
{A_BUS, FALSE,  FALSE, 4,-0.100,  0.000,  3, 5.0e5, 1.92e5, 1.0e4, 1, BY_PASS, 0.001, FALSE, rawB1BR, "-10%", "",  0.0, DIFF_CONFIG, 1, p11D, p11D },
{A_BUS, FALSE,  FALSE, 4, 0.400,  0.000,  3, 5.0e5, 1.92e5, 1.0e4, 1, BY_PASS, 0.001, FALSE, rawB1BR, " 40%", "",  0.0, DIFF_CONFIG, 1, p11D, p11D },
{A_BUS, FALSE,  FALSE, 4,-0.400,  0.000,  3, 5.0e5, 1.92e5, 1.0e4, 1, BY_PASS, 0.001, FALSE, rawB1BR, "-40%", "",  0.0, DIFF_CONFIG, 1, p11D, p11D },
{A_BUS, FALSE,  FALSE, 4, 0.400,  0.400,  3, 5.0e5, 1.92e5, 1.0e4, 1, BY_PASS, 0.001, FALSE, rawB1BR, " 80%", "",  0.0, DIFF_CONFIG, 1, p11D, p11D },
{A_BUS, FALSE,  FALSE, 4,-0.400, -0.400,  3, 5.0e5, 1.92e5, 1.0e4, 1, BY_PASS, 0.001, FALSE, rawB1BR, "-80%", "",  0.0, DIFF_CONFIG, 1, p11D, p11D },
{A_BUS, FALSE,  FALSE, 4, 0.950,  0.000,  3, 5.0e5, 1.92e5, 1.0e4, 1, BY_PASS, 0.001, FALSE, rawB1BR, " 95%", "",  0.0, DIFF_CONFIG, 1, p11D, p11D },
{A_BUS, FALSE,  FALSE, 4,-0.950,  0.000,  3, 5.0e5, 1.92e5, 1.0e4, 1, BY_PASS, 0.001, FALSE, rawB1BR, "-95%", "",  0.0, DIFF_CONFIG, 1, p11D, p11D },

{A_BUS, FALSE,  FALSE, 3, 0.100,  0.000,  3, 5.0e5, 1.92e5, 1.0e4, 1, BY_PASS, 0.001, FALSE, rawB1BR, "Src  10%", "",  0.0, DIFF_CONFIG, 1, p11D, p11D },
{A_BUS, FALSE,  FALSE, 3,-0.100,  0.000,  3, 5.0e5, 1.92e5, 1.0e4, 1, BY_PASS, 0.001, FALSE, rawB1BR, "Src -10%", "",  0.0, DIFF_CONFIG, 1, p11D, p11D },
{A_BUS, FALSE,  FALSE, 3, 0.400,  0.000,  3, 5.0e5, 1.92e5, 1.0e4, 1, BY_PASS, 0.001, FALSE, rawB1BR, "Src  40%", "",  0.0, DIFF_CONFIG, 1, p11D, p11D },
{A_BUS, FALSE,  FALSE, 3,-0.400,  0.000,  3, 5.0e5, 1.92e5, 1.0e4, 1, BY_PASS, 0.001, FALSE, rawB1BR, "Src -40%", "",  0.0, DIFF_CONFIG, 1, p11D, p11D },
{A_BUS, FALSE,  FALSE, 3, 0.400,  0.400,  3, 5.0e5, 1.92e5, 1.0e4, 1, BY_PASS, 0.001, FALSE, rawB1BR, "Src  80%", "",  0.0, DIFF_CONFIG, 1, p11D, p11D },
{A_BUS, FALSE,  FALSE, 3,-0.400, -0.400,  3, 5.0e5, 1.92e5, 1.0e4, 1, BY_PASS, 0.001, FALSE, rawB1BR, "Src -80%", "",  0.0, DIFF_CONFIG, 1, p11D, p11D },
{A_BUS, FALSE,  FALSE, 3, 0.950,  0.000,  3, 5.0e5, 1.92e5, 1.0e4, 1, BY_PASS, 0.001, FALSE, rawB1BR, "Src  95%", "",  0.0, DIFF_CONFIG, 1, p11D, p11D },
{A_BUS, FALSE,  FALSE, 3,-0.950,  0.000,  3, 5.0e5, 1.92e5, 1.0e4, 1, BY_PASS, 0.001, FALSE, rawB1BR, "Src -95%", "",  0.0, DIFF_CONFIG, 1, p11D, p11D },

{A_BUS, FALSE,  FALSE, 2, 0.100,  0.000,  3, 5.0e5, 1.92e5, 1.0e4, 1, BY_PASS, 0.001, FALSE, rawB1BR, "Src  10%", "",  0.0, DIFF_CONFIG, 1, p11D, p11D },
{A_BUS, FALSE,  FALSE, 2,-0.100,  0.000,  3, 5.0e5, 1.92e5, 1.0e4, 1, BY_PASS, 0.001, FALSE, rawB1BR, "Src -10%", "",  0.0, DIFF_CONFIG, 1, p11D, p11D },
{A_BUS, FALSE,  FALSE, 2, 0.400,  0.000,  3, 5.0e5, 1.92e5, 1.0e4, 1, BY_PASS, 0.001, FALSE, rawB1BR, "Src  40%", "",  0.0, DIFF_CONFIG, 1, p11D, p11D },
{A_BUS, FALSE,  FALSE, 2,-0.400,  0.000,  3, 5.0e5, 1.92e5, 1.0e4, 1, BY_PASS, 0.001, FALSE, rawB1BR, "Src -40%", "",  0.0, DIFF_CONFIG, 1, p11D, p11D },
{A_BUS, FALSE,  FALSE, 2, 0.400,  0.400,  3, 5.0e5, 1.92e5, 1.0e4, 1, BY_PASS, 0.001, FALSE, rawB1BR, "Src  80%", "",  0.0, DIFF_CONFIG, 1, p11D, p11D },
{A_BUS, FALSE,  FALSE, 2,-0.400, -0.400,  3, 5.0e5, 1.92e5, 1.0e4, 1, BY_PASS, 0.001, FALSE, rawB1BR, "Src -80%", "",  0.0, DIFF_CONFIG, 1, p11D, p11D },
{A_BUS, FALSE,  FALSE, 2, 0.950,  0.000,  3, 5.0e5, 1.92e5, 1.0e4, 1, BY_PASS, 0.001, FALSE, rawB1BR, "Src  95%", "",  0.0, DIFF_CONFIG, 1, p11D, p11D },
{A_BUS, FALSE,  FALSE, 2,-0.950,  0.000,  3, 5.0e5, 1.92e5, 1.0e4, 1, BY_PASS, 0.001, FALSE, rawB1BR, "Src -95%", "",  0.0, DIFF_CONFIG, 1, p11D, p11D },

{A_BUS, FALSE,  FALSE, 1, 0.100,  0.000,  3, 5.0e5, 1.92e5, 1.0e4, 1, BY_PASS, 0.001, FALSE, rawB1BR, "Src  10%", "",  0.0, DIFF_CONFIG, 1, p11D, p11D },
{A_BUS, FALSE,  FALSE, 1,-0.100,  0.000,  3, 5.0e5, 1.92e5, 1.0e4, 1, BY_PASS, 0.001, FALSE, rawB1BR, "Src -10%", "",  0.0, DIFF_CONFIG, 1, p11D, p11D },
{A_BUS, FALSE,  FALSE, 1, 0.400,  0.000,  3, 5.0e5, 1.92e5, 1.0e4, 1, BY_PASS, 0.001, FALSE, rawB1BR, "Src  40%", "",  0.0, DIFF_CONFIG, 1, p11D, p11D },
{A_BUS, FALSE,  FALSE, 1,-0.400,  0.000,  3, 5.0e5, 1.92e5, 1.0e4, 1, BY_PASS, 0.001, FALSE, rawB1BR, "Src -40%", "",  0.0, DIFF_CONFIG, 1, p11D, p11D },
{A_BUS, FALSE,  FALSE, 1, 0.400,  0.400,  3, 5.0e5, 1.92e5, 1.0e4, 1, BY_PASS, 0.001, FALSE, rawB1BR, "Src  80%", "",  0.0, DIFF_CONFIG, 1, p11D, p11D },
{A_BUS, FALSE,  FALSE, 1,-0.400, -0.400,  3, 5.0e5, 1.92e5, 1.0e4, 1, BY_PASS, 0.001, FALSE, rawB1BR, "Src -80%", "",  0.0, DIFF_CONFIG, 1, p11D, p11D },
{A_BUS, FALSE,  FALSE, 1, 0.950,  0.000,  3, 5.0e5, 1.92e5, 1.0e4, 1, BY_PASS, 0.001, FALSE, rawB1BR, "Src  95%", "",  0.0, DIFF_CONFIG, 1, p11D, p11D },
{A_BUS, FALSE,  FALSE, 1,-0.950,  0.000,  3, 5.0e5, 1.92e5, 1.0e4, 1, BY_PASS, 0.001, FALSE, rawB1BR, "Src -95%", "",  0.0, DIFF_CONFIG, 1, p11D, p11D }

};



unsigned long long int InputsShorted = DCTM_AC_CONN_MUX_GND | DCTM_AC_CONN_MH_DIRECT | DCTM_AC_CONN_ML_DIRECT | DCTM_AC_CONN_MH_MUX | DCTM_AC_CONN_ML_MUX;

unsigned long long int InputsShorted_WOD = DCTM_AC_CONN_MUX_GND | DCTM_AC_CONN_MH_MUX | DCTM_AC_CONN_ML_MUX;

unsigned long long int InputsShortedB = DCTM_AC_CONN_MUX_GND | DCTM_AC_CONN_MH_MUX | DCTM_AC_CONN_ML_MUX |\
             DCTM_AC_CONN_BRD_AB12 | DCTM_AC_CONN_MH_DUT | DCTM_AC_CONN_ML_DUT;

unsigned long long int RangesTest = DCTM_AC_CONN_FH_DUT | DCTM_AC_CONN_FL_DUT | DCTM_AC_CONN_FH_AB13 | DCTM_AC_CONN_FL_AB24 |\
             DCTM_AC_CONN_MH_AB24 | DCTM_AC_CONN_ML_AB13 | DCTM_AC_CONN_MH_DUT | DCTM_AC_CONN_MH_DUT |\
             DCTM_AC_CONN_MH_DIRECT | DCTM_AC_CONN_ML_DIRECT;

unsigned long long int RangesTest_WOD = DCTM_AC_CONN_FH_DUT | DCTM_AC_CONN_FL_DUT | DCTM_AC_CONN_FH_AB13 | DCTM_AC_CONN_FL_AB24 |\
             DCTM_AC_CONN_MH_AB24 | DCTM_AC_CONN_ML_AB13 | DCTM_AC_CONN_MH_DUT | DCTM_AC_CONN_MH_DUT;

unsigned long long int RangesTestB = DCTM_AC_CONN_FH_DUT | DCTM_AC_CONN_FL_DUT | DCTM_AC_CONN_FH_AB13 | DCTM_AC_CONN_FL_AB24 |\
             DCTM_AC_CONN_MH_AB24 | DCTM_AC_CONN_ML_AB13 | DCTM_AC_CONN_MH_DUT | DCTM_AC_CONN_MH_DUT |\
             DCTM_AC_CONN_MH_DIRECT | DCTM_AC_CONN_ML_DIRECT;

unsigned long long int RangesTestC = DCTM_AC_CONN_FH_DUT | DCTM_AC_CONN_FL_DUT | DCTM_AC_CONN_FH_AB13 | DCTM_AC_CONN_FL_AB24 |\
             DCTM_AC_CONN_MH_AB24 | DCTM_AC_CONN_ML_AB13 | DCTM_AC_CONN_MH_DUT | DCTM_AC_CONN_MH_DUT |\
             DCTM_AC_CONN_MH_DIRECT | DCTM_AC_CONN_ML_DIRECT;

unsigned long long int RangesTestD = DCTM_AC_CONN_FH_DUT | DCTM_AC_CONN_FL_DUT | DCTM_AC_CONN_FH_AB13 | DCTM_AC_CONN_FL_AB24 |\
             DCTM_AC_CONN_MH_AB24 | DCTM_AC_CONN_ML_AB13 | DCTM_AC_CONN_MH_DUT | DCTM_AC_CONN_MH_DUT |\
             DCTM_AC_CONN_MH_DIRECT | DCTM_AC_CONN_ML_DIRECT;


    struct testConnections {
	unsigned long long int acConn; // use DCTM_CONNECTION_D_UNKNOWN as a no-connect indicator.
};

// 3 4 2  8 8 8 8 
    testConnections connectArray[] = {
	{InputsShorted}, {InputsShorted_WOD}, {InputsShortedB}, 

    {RangesTest}, {RangesTest_WOD},  {RangesTestB}, {RangesTest},
    {RangesTest_WOD}, {RangesTestB},

    {RangesTest}, {RangesTest_WOD}, {RangesTestB}, {RangesTest}, {RangesTest_WOD}, {RangesTestB}, {RangesTest}, {RangesTest_WOD},
    {RangesTestB}, {RangesTest}, {RangesTest_WOD}, {RangesTestB}, {RangesTest}, {RangesTest_WOD}, {RangesTestB}, {RangesTest},
    {RangesTest_WOD}, {RangesTestB}, {RangesTest}, {RangesTest_WOD}, {RangesTestB}, {RangesTest}, {RangesTest_WOD}, {RangesTestB}, 
	{RangesTest}, {RangesTest_WOD}, {RangesTestB}, {RangesTest}, {RangesTest_WOD}, {RangesTestB}, {RangesTest}, {RangesTest_WOD}
    };  // end of connectArray



    int numTestsInArray = (sizeof( testArray )/sizeof( loopbackTest )); // Nice and elegant- how many elements are in the array?




	// target value to check against. This could be a union but I'd go ahead and just waste memory.... 
    // Except for the big arrays. Better keep them outside, use a pointer here. These elements should be cheap. 
    // TOLERANCES are a function of range, possibly technique, etc. Orthagonal, to this data.
	struct possibleMeasurements {
	double amplitude;
	double * waveFmRa; // this is a pointer to double- as it happens, an ARRAY of doubles.
	double maxMinSwing;
	double sigma;
	double spare;
	double * fFTRa; // another pointer, which is actually going to be the first element of an array...
    }; // end of struct targetForLog
//	SpecPur SpecPur; // what data is this??



	struct possibleMeasurements expectValArray[] = {
/* This is struct of test targets, which will need to be elaborated for funneling, board test, system test and customer use.
More than one of these may have a value for any given test.

 straight            double*               max                   double*   // and if we ever figure out what it is... Spect
 amplit-             wavefm                Min                   fftData   // Pur-  
 ude                 []                    Swing  sigma  spare     []        // ity*
--------------------------------------------------------------------------------------------------
{ 0.0,              (double*(*))0x0,       0.0,   0.0,   0.0,  (double*(*)[])0x0 }, //NO! cannot convert `double* (*)[]' to `doubligDatae (*)[MAX_DATA_ARRAY]' in initialization
{ 0.0,              (double(*)[])0x0,      0.0,   0.0,   0.0,  (double(*)[])0x0  } // NO! cannot convert `double (*)[]' to `double (*)[MAX_DATA_ARRAY] ' in initialization
*/

{ 0.0,             (double*)&bigExpectArray,  0.0,  0.0,  0.0,   0x0 },  // note that we can supply an actual 
{ 0.0,             (double*)&bigExpectArray,  0.0,  0.0,  0.0,   0x0 },  // pointer to double OR a value which is plausable
{ 0.0,             (double*)&bigExpectArray,  0.0,  0.0,  0.0,   0x0 },  // as a pointer to a double...

{ 0.0,             (double*)&bigExpectArray,  0.0,  0.0,  0.0,   0x0 },
{ 0.0,             (double*)&bigExpectArray,  0.0,  0.0,  0.0,   0x0 }, 
{ 0.0,             (double*)&bigExpectArray,  0.0,  0.0,  0.0,   0x0 },
{ 0.0,             (double*)&bigExpectArray,  0.0,  0.0,  0.0,   0x0 }, 

{ 0.0,             (double*)&bigExpectArray,  0.0,  0.0,  0.0,   0x0 },
{ 0.0,             (double*)&bigExpectArray,  0.0,  0.0,  0.0,   0x0 }, 

{ 0.1 * sRngVal[4], (double*)&bigExpectArray,  0.0,  0.0,  0.0,   0x0 },
{-0.1 * sRngVal[4], (double*)&bigExpectArray,  0.0,  0.0,  0.0,   0x0 },
{ 0.4 * sRngVal[4], (double*)&bigExpectArray,  0.0,  0.0,  0.0,   0x0 },
{-0.4 * sRngVal[4], (double*)&bigExpectArray,  0.0,  0.0,  0.0,   0x0 },
{ 0.8 * sRngVal[4], (double*)&bigExpectArray,  0.0,  0.0,  0.0,   0x0 },
{-0.8 * sRngVal[4], (double*)&bigExpectArray,  0.0,  0.0,  0.0,   0x0 },
{ 0.95 * sRngVal[4],(double*)&bigExpectArray,  0.0,  0.0,  0.0,   0x0 },
{-0.95 * sRngVal[4],(double*)&bigExpectArray,  0.0,  0.0,  0.0,   0x0 },

{ 0.1 * sRngVal[3], (double*)&bigExpectArray,  0.0,  0.0,  0.0,   0x0 },
{-0.1 * sRngVal[3], (double*)&bigExpectArray,  0.0,  0.0,  0.0,   0x0 },
{ 0.4 * sRngVal[3], (double*)&bigExpectArray,  0.0,  0.0,  0.0,   0x0 },
{-0.4 * sRngVal[3], (double*)&bigExpectArray,  0.0,  0.0,  0.0,   0x0 },
{ 0.8 * sRngVal[3], (double*)&bigExpectArray,  0.0,  0.0,  0.0,   0x0 },
{-0.8 * sRngVal[3], (double*)&bigExpectArray,  0.0,  0.0,  0.0,   0x0 },
{ 0.95 * sRngVal[3],(double*)&bigExpectArray,  0.0,  0.0,  0.0,   0x0 },
{-0.95 * sRngVal[3],(double*)&bigExpectArray,  0.0,  0.0,  0.0,   0x0 },

{ 0.1 * sRngVal[2], (double*)&bigExpectArray,  0.0,  0.0,  0.0,   0x0 },
{-0.1 * sRngVal[2], (double*)&bigExpectArray,  0.0,  0.0,  0.0,   0x0 },
{ 0.4 * sRngVal[2], (double*)&bigExpectArray,  0.0,  0.0,  0.0,   0x0 },
{-0.4 * sRngVal[2], (double*)&bigExpectArray,  0.0,  0.0,  0.0,   0x0 },
{ 0.8 * sRngVal[2], (double*)&bigExpectArray,  0.0,  0.0,  0.0,   0x0 },
{-0.8 * sRngVal[2], (double*)&bigExpectArray,  0.0,  0.0,  0.0,   0x0 },
{ 0.95 * sRngVal[2],(double*)&bigExpectArray,  0.0,  0.0,  0.0,   0x0 },
{-0.95 * sRngVal[2],(double*)&bigExpectArray,  0.0,  0.0,  0.0,   0x0 },

{ 0.1 * sRngVal[1], (double*)&bigExpectArray,  0.0,  0.0,  0.0,   0x0 },
{-0.1 * sRngVal[1], (double*)&bigExpectArray,  0.0,  0.0,  0.0,   0x0 },
{ 0.4 * sRngVal[1], (double*)&bigExpectArray,  0.0,  0.0,  0.0,   0x0 },
{-0.4 * sRngVal[1], (double*)&bigExpectArray,  0.0,  0.0,  0.0,   0x0 },
{ 0.8 * sRngVal[1], (double*)&bigExpectArray,  0.0,  0.0,  0.0,   0x0 },
{-0.8 * sRngVal[1], (double*)&bigExpectArray,  0.0,  0.0,  0.0,   0x0 },
{ 0.95 * sRngVal[1],(double*)&bigExpectArray,  0.0,  0.0,  0.0,   0x0 },
{-0.95 * sRngVal[1],(double*)&bigExpectArray,  0.0,  0.0,  0.0,   0x0 },


{ 0.0,             (double*)&bigExpectArray,  0.0,  0.0,  0.0,  (double*)&bigExpFFTArray }

};



 
	struct possibleMeasurements thisTest;    // this is where the actual measurement(s) go 
    thisTest.waveFmRa = (double*)bigRdArray; // when we're doing a test.
    thisTest.fFTRa = (double*)bigFftArray;   // have to remember to re-init
                                             // the big arrays when we use
											 // them!

   
    struct whatToLog {
  	// test measurements to log for each set of conditions. More than one can be true.
    // For each measurement to log, a target value must be supplied in the array above.
	bool staticAmplitude;
	bool waveFmTable;
    unsigned long dataArrayNumSamples;
	bool max_min_Swing;
	bool sigma;
	bool spare;
	bool fFT;
	bool spectPur;
        }; // end of struct whatToLog.


	struct whatToLog logCtrlArray[] = {
/*  This is a struct of switches and one scalar parameter, controllling what to give to the datalogger.
More than one of these may be true for any given test.

static  wave   data  
Amplit  Form   Array  
ude     Table  Size   max_min_Swing  sigma  spare   fFT   specPur 
*/
{ TRUE, FALSE, 1024,     FALSE,   FALSE, FALSE, FALSE, FALSE },  
{ TRUE, FALSE, 1024,     FALSE,   FALSE, FALSE, FALSE, FALSE },  
{ TRUE, FALSE, 1024,     FALSE,   FALSE, FALSE, FALSE, FALSE },  

{ TRUE, FALSE, 1024,     FALSE,   FALSE, FALSE, FALSE, FALSE },
{ TRUE, FALSE, 1024,     FALSE,   FALSE, FALSE, FALSE, FALSE },  
{ TRUE, FALSE, 1024,     FALSE,   FALSE, FALSE, FALSE, FALSE },  
{ TRUE, FALSE, 1024,     FALSE,   FALSE, FALSE, FALSE, FALSE },  

{ TRUE, FALSE, 1024,     FALSE,   FALSE, FALSE, FALSE, FALSE },
{ TRUE, FALSE, 1024,     FALSE,   FALSE, FALSE, FALSE, FALSE },

{ TRUE, FALSE, 1024,     FALSE,   FALSE, FALSE, FALSE, FALSE },  
{ TRUE, FALSE, 1024,     FALSE,   FALSE, FALSE, FALSE, FALSE },  
{ TRUE, FALSE, 1024,     FALSE,   FALSE, FALSE, FALSE, FALSE },  
{ TRUE, FALSE, 1024,     FALSE,   FALSE, FALSE, FALSE, FALSE },
{ TRUE, FALSE, 1024,     FALSE,   FALSE, FALSE, FALSE, FALSE },  
{ TRUE, FALSE, 1024,     FALSE,   FALSE, FALSE, FALSE, FALSE },  
{ TRUE, FALSE, 1024,     FALSE,   FALSE, FALSE, FALSE, FALSE },  
{ TRUE, FALSE, 1024,     FALSE,   FALSE, FALSE, FALSE, FALSE },

{ TRUE, FALSE, 1024,     FALSE,   FALSE, FALSE, FALSE, FALSE },  
{ TRUE, FALSE, 1024,     FALSE,   FALSE, FALSE, FALSE, FALSE },  
{ TRUE, FALSE, 1024,     FALSE,   FALSE, FALSE, FALSE, FALSE },  
{ TRUE, FALSE, 1024,     FALSE,   FALSE, FALSE, FALSE, FALSE },
{ TRUE, FALSE, 1024,     FALSE,   FALSE, FALSE, FALSE, FALSE },  
{ TRUE, FALSE, 1024,     FALSE,   FALSE, FALSE, FALSE, FALSE },  
{ TRUE, FALSE, 1024,     FALSE,   FALSE, FALSE, FALSE, FALSE },  
{ TRUE, FALSE, 1024,     FALSE,   FALSE, FALSE, FALSE, FALSE },

{ TRUE, FALSE, 1024,     FALSE,   FALSE, FALSE, FALSE, FALSE },  
{ TRUE, FALSE, 1024,     FALSE,   FALSE, FALSE, FALSE, FALSE },  
{ TRUE, FALSE, 1024,     FALSE,   FALSE, FALSE, FALSE, FALSE },  
{ TRUE, FALSE, 1024,     FALSE,   FALSE, FALSE, FALSE, FALSE },
{ TRUE, FALSE, 1024,     FALSE,   FALSE, FALSE, FALSE, FALSE },  
{ TRUE, FALSE, 1024,     FALSE,   FALSE, FALSE, FALSE, FALSE },  
{ TRUE, FALSE, 1024,     FALSE,   FALSE, FALSE, FALSE, FALSE },  
{ TRUE, FALSE, 1024,     FALSE,   FALSE, FALSE, FALSE, FALSE },

{ TRUE, FALSE, 1024,     FALSE,   FALSE, FALSE, FALSE, FALSE },  
{ TRUE, FALSE, 1024,     FALSE,   FALSE, FALSE, FALSE, FALSE },  
{ TRUE, FALSE, 1024,     FALSE,   FALSE, FALSE, FALSE, FALSE },  
{ TRUE, FALSE, 1024,     FALSE,   FALSE, FALSE, FALSE, FALSE },
{ TRUE, FALSE, 1024,     FALSE,   FALSE, FALSE, FALSE, FALSE },  
{ TRUE, FALSE, 1024,     FALSE,   FALSE, FALSE, FALSE, FALSE },  
{ TRUE, FALSE, 1024,     FALSE,   FALSE, FALSE, FALSE, FALSE },  
{ TRUE, FALSE, 1024,     FALSE,   FALSE, FALSE, FALSE, FALSE },

{ TRUE, FALSE, 1024,     FALSE,   FALSE, FALSE, FALSE, FALSE }

};

char acConnStr[ 1024 ];

//      DSP I n p u t s   a n d   O u t p u t s - loose like this?  I guess we need one set out where we can use them.
//                                                Will we be making pass fail decisions on all 12 elements? probably.
        // DSP inputs:
        // MsrArray (sampleSize)
        // Samplerate
        // Noise Bandwidth
        // Programmed Source Value
        // Programmed Frequency

        // DSP outputs
	// FFT_array(sampleSize)
        // spursAmplitude(1..10)
        // spursFrequency(1..10)
        // FundamentalAmp
	// FundamentalFreq
	// FundamentalPhase
	// HarmonicAmp( 1..10 )
	// HarmonicFreq( 1..10 )
	// HarmonicPhase( 1..10 )
	// Noise( RMS + PkPk )
	// THD + Noise
	// SNR


	// this shouldn't get called with channel = 0, should he 1-4. So if its 0,
	// lets just skip it. 
	// The "1 or IsUserSlectedTest()" line causes it to run every time for my
	// debugging convenience.

	   int localSlot;
	   int localChan;

    if ((Test_ChanNum != 0) and (( 1 ) or (IsUserSelectedTest() )))
    {

        // If we have a reset of our own, it would go here. Do we need one?

		// Get overall checker name into play
        pDlog->DefineTest( (char*)"AC Loopback", (char*) "912-1123-00F00", Test_SlotNum, Test_ChanNum, (char*) "_CHX", (char*) "_CH" ); 

	    localSlot = Test_SlotNum;
	    localChan = Test_ChanNum;


        for (interConnect = A_BUS; interConnect < NUM_OF_INTERCONS ; interConnect=(interCons)interConnect+1 ) {

            // Make sure interconnection will work with tester as it is now:
            if ((BK_PLN == interConnect ) and ( 1 /* HEY YOU TO DO <Our Diag Loadboard/Chicklet/etc is NOT installed> */ )) { 
                continue;   // if loadboard not mounted then skip it
            }
            if ((SPECIALTY == interConnect ) and ( 1 /* HEY YOU TO DO <Our Specialty interconnect fixture, etc is NOT installed> */ )) { 
                continue;   // if specialty then skip it
            }

// The testname changes slowly-  probably this should be picked from the entry
// point and related to a range of points in the test arrays, instead of being
// a part of one of the arrays. It just shouldn't change that fast. Even if we
// add the particular range to it (and that doesn't appear to be necessary,
// yet...) SO, look for this to get more elaborate, later.

            pDlog->DefineTest( (char*) "ACLoopBack_Ranges", (char*) "912-1123-00F00", 
			                          Test_SlotNum, Test_ChanNum, (char*) "_CHX", (char*) "_CH" );  
	        pDlog->DataLogTestTitle();

/*         cout << "DefineTEST >" <<  testArray[testIdx].descString.getSafeString() << "<  Test_SlotNum: " 
 *              << Test_SlotNum << "    "  << "Test_ChanNum: " << Test_ChanNum << endl;
 */

            mtrParameterRangeNum = 3; // that's the 11.6V range. just to start with... 
 
            for ( srcParameterRangeNum=3; srcParameterRangeNum>=1; srcParameterRangeNum--)  // start on large value range, step down... 
            {   
                for (testIdx = 0; testIdx < numTestsInArray ; testIdx++ )
                {
                // just do those tests which use the source range selected:
                    if ( srcParameterRangeNum != testArray[testIdx].srcRange )  // 1,2,3,4 = 0.6875, 1.375 etc
                    { 
					    continue; // skip this testIdx value...
                    } 

                    // This is where we put any per-channel test dependance- if 1 drives 2 and 3 drives 4, 
					// or odd drives even, or whatever, and this is the 'wrong' channel, just skip it.

                    if ((0) and (testIdx == 0))   // (0) == wired-off, unless a real condition we want to cover
                    { 
					    continue; // skip this testIdx value...
                    } 

                   // Setup datalogging strings, test numbers and all the rest
                   // combine interConnect and description to get the right test number. Interconnect has to count...

                   sprintf( someBigString, "");
					sprintf(acConnStr, "");
					if ((connectArray[testIdx].acConn ) == InputsShorted)
					      { sprintf( acConnStr, "Shrt"); }
					else if ((connectArray[testIdx].acConn ) == InputsShorted_WOD)
					      { sprintf(acConnStr, "SWOD"); } 
					else if ((connectArray[testIdx].acConn ) == InputsShortedB )
					      { sprintf(acConnStr, "ShrB"); }
					else if ((connectArray[testIdx].acConn ) == RangesTest )
					      { sprintf(acConnStr, "RngT"); }
					else if ((connectArray[testIdx].acConn ) == RangesTest_WOD )
					      { sprintf(acConnStr, "RWOD"); }
					else if ((connectArray[testIdx].acConn ) == RangesTestB )
					      { sprintf( acConnStr, "RnTB"); }
					else { sprintf( acConnStr , "!ErR!"); }



                    sprintf( someBigString, "%s %s ", testArray[testIdx].descString.getSafeString(), interConNames[interConnect]);
                    sprintf( someBigString, "%s %s ", someBigString, acConnStr );
                    sprintf( someBigString, "%sm%d s%d", someBigString, mtrParameterRangeNum, srcParameterRangeNum /*, expectValArray[testIdx].amplitude */ );
                  //  paramString = someBigString;  - I *think* the logger
				  //  will give me the expected value...

// cout << someBigString << endl; // have a look at it...



		            if ( true == logCtrlArray[testIdx].staticAmplitude )  // a stat amp. test? setup logging:
					{
                        pDlog->DefineParameter( someBigString, 
                                 srcParameterRangeNum, 
                                 expectValArray[testIdx].amplitude, 
                                 "V", 
                                 between, 
                                 expectValArray[testIdx].amplitude - mToleranceV, 
                                 expectValArray[testIdx].amplitude + mToleranceV, 
                                 sRngName[ srcParameterRangeNum ],
							     mRngName[ mtrParameterRangeNum ]);
                    }
                    // Setup other kinds of logging here as/if needed...


//   Here's where the hardware is setup
//   and therefore, this is where the interconnect I need to figure out has to live.


// Denny Lia says that using the Connections object is fun and interesting but
// straight relay bit operations are more typical. The above would be where to put
// them.

                    if (( 3 == mtrParameterRangeNum) && ( 3 == srcParameterRangeNum ) && ( 0 == testIdx )) { // first time only... 
                        pDctmDriver->SetDebug( DCTM_DEBUG_REGISTERS);
				    }

/* other rules?  */ if ( 0 != connectArray[testIdx].acConn ) {
//                 	    setRtn = pConnections->ConnectDC( localSlot, localChan, connectArray[testIdx].dcConn ); // OK, which is it?
                        setRtn = pDctmDriver->ConnectAC( localSlot, localChan, connectArray[testIdx].acConn );
					}
//                     pDctmDriver->SetDebug( DCTM_DEBUG_OFF);



/* we use the same channel for Forcing and Measuring, ie DUT and Tester.., so
 * just SetDUTSource, no SetTestSource.
 */

                    // This sets the MEASURING hardware for real tests- and
					// for loopback can set both the FORCING and MEASURING
					// halves of the channel.

                    setRtn = pACInstrument->SetDUTSource(
                           Test_SlotNum,
                           Test_ChanNum,
                           testArray[testIdx].mtrRange,
                           testArray[testIdx].srcFreq,
                           (double)testArray[testIdx].srcFSRFraction * sRngVal[ testArray[testIdx].srcRange ],

                           testArray[testIdx].fundamentalPhase,    // needed in checker?
                           testArray[testIdx].harmonicNum,  // used in checker?
                           testArray[testIdx].harmonicAmplitudesArray,    // used in checker? 
                           testArray[testIdx].harmonicPhasesArray,        // used in checker? 

                           testArray[testIdx].vCommFSRFraction * sRngVal[ testArray[testIdx].srcRange ],
                           testArray[testIdx].srcConfig, // for example DCTM_ASRC_CONFIG_DIFF
						    // This makes no difference now, but it may some day.
                           (1 == testArray[testIdx].int_srcFilter)? DCTM_ASRC_FILTER_LOWPASS_340KHZ: DCTM_ASRC_FILTER_LOWPASS_340KHZ,
                           SYNCBUS_LINE_1  ); // need a class variable for sync line to use... or accept default



					// Initialize readback array with known data before we use it. Or even if we don't use it this time!
                    for ( cnt = 0; cnt < logCtrlArray[testIdx].dataArrayNumSamples; cnt++ ) {
				       thisTest.waveFmRa[ cnt ] = 0.0;
                    }

                   //setup Mtr. More may be needed here.
                   // DCTM_METER_CONNECTION_MODE connection, combines what I called intercon interConnect; and bool nullMeas;
                    pACInstrument->GetTestMeasureArray(
                           Test_SlotNum,
                           Test_ChanNum,
                           testArray[testIdx].mtrRange,
                           (TRUE==testArray[testIdx].nullMeas)? DCTM_AMSR_CONFIG_DIFF_NULL: DCTM_AMSR_CONFIG_DIFF,
						   testArray[testIdx].a200KHz_Meas_lowpass,  // or no meas filter <-- this needs to be a DCTM_AMSR_FILTER []
						   logCtrlArray[testIdx].dataArrayNumSamples,               //   unsigned long numPointsInArray <
                           (double*) thisTest.waveFmRa,             // *dataArray, // double *dataArray,
						   testArray[testIdx].useAltClock,     // bool
                           testArray[testIdx].mtrFreq,  // double sampleRate = AM_MAX_SAMPLE_RATE,);
                           testArray[testIdx].delay,    // double delay=0.0,
                           SYNCBUS_LINE_1 );       // SYNCBUS_LINE_1  ); // need a class variable for sync line to use... or accept default... 


                    // Have to zero and/or preload thise before every use.
                    locMeasMin = -1; // minus 1 is an invalid array index...
                    locMeasMax = -1; // minus 1 is an invalid array index...  at least logically!
                    measureAStaticAmplitude = 0.0;
                    measMax_minus_Min = 0.0;  // ie: None.
                    measureMin = 1.0e38; // so any value will be SMALLER
                    measureMax = -1.0e38;  // so any value will be LARGER


#if 0
// This needs a cleverer on-off switch...
					//FORCE fake data to BE something...
                    for ( cnt = 0; cnt < logCtrlArray[testIdx].dataArrayNumSamples; cnt++ ) {
				       thisTest.waveFmRa[ cnt ] = 0.0;
					   thisTest.waveFmRa[ cnt ] += Test_SlotNum/1.0e4 + Test_ChanNum/1.0e5;
					   thisTest.waveFmRa[ cnt ] += (sin ( ( 1/ 1024 /* cnt / logCtrlArray[testIdx].dataArrayNumSamples*/) * 2 * 3.1416 )) / 1.0e2;
#endif



// Now how do we tell the logging we want it to look at the real data, not the
// expected, when off line??


					// Now turn the returned array of data into information...
					for ( cnt = 0; cnt < logCtrlArray[testIdx].dataArrayNumSamples; cnt++ ) {
				   		measureAStaticAmplitude += thisTest.waveFmRa[ cnt ];
						if ( thisTest.waveFmRa[ cnt ] < measureMin ) 
						{ 
							measureMin = thisTest.waveFmRa[ cnt ]; 
							locMeasMin = cnt; 
						}
						if ( thisTest.waveFmRa[ cnt ] > measureMax ) 
						{ 
							measureMax = thisTest.waveFmRa[ cnt ]; 
							locMeasMax = cnt; 
						}
                   	}
					measureAStaticAmplitude /= logCtrlArray[testIdx].dataArrayNumSamples;
					measMax_minus_Min = measureMax - measureMin;
					halfWaveCnt = abs( locMeasMin - locMeasMax ); // 1/2 our sample size if we're doing it right


//  Here's the statistics...  have to put this into the logging line rather
//  than a separate line of its own..

                    cout << endl << "measStaticAmp:" << measureAStaticAmplitude << " Max-min:" 
						 << measMax_minus_Min <<  " = " << measureMax << " - " << measureMin 
						 << "  halfWav:" << halfWaveCnt << " minAt:" << locMeasMin << " MaxAt:" 
						 << locMeasMax << endl;


		            if ( true == logCtrlArray[testIdx].staticAmplitude ) {
					// now here we do the logging call... 
                    
						dlgBool = pDlog->DataLogParameterAndBreakOnFail( measureAStaticAmplitude, FloatFormat );
                  	}


                    if ( true == logCtrlArray[testIdx].waveFmTable ) {
                    }
		            if ( true == logCtrlArray[testIdx].max_min_Swing ) {
                        // HEY YOU TO DO todo wabbott  to be REALLY elegant, a loop for min, max, max-min
						// would leave just 1 logging call.... 

                        // first, log the high and low value measured by the
						// meter and discovered in the data...
                        sprintf( someBigString, "%s %s ", testArray[testIdx].descString.getSafeString(), cnt==MIN?"min":"max" );

cout << endl << someBigString << endl;

                        for (cnt = MIN; cnt <= MAX; cnt++ )
                    	{
						    // EVENTUALLY we'll want to monkey with someBigString here 
							pDlog->DefineParameter( someBigString, 
                                 srcParameterRangeNum, 
                                 0.0, // could be anything 
                                 "V", 
                                 between, 
         //        expectValArray[testIdx].maxMinSwing - mToleranceV, 
         //        expectValArray[testIdx].maxMinSwing + mToleranceV, 
                                 -(sRngVal[ srcParameterRangeNum ] + mToleranceV),
                                 mRngVal[ mtrParameterRangeNum ] + mToleranceV,
                                 sRngName[ srcParameterRangeNum ],
                                 mRngName[ mtrParameterRangeNum ]);

							dlgBool = pDlog->DataLogParameterAndBreakOnFail( cnt==MIN?measureMin:measureMax, FloatFormat );

						    if (FAIL == dlgBool) { rtnBool = FAIL; }

                          } // for cnt = min...

						// THEN log the derrived value made by subtracting one
						// from the other...
						// AND  we'll need to set someBigString here too.
                        sprintf( someBigString, "%s", testArray[testIdx].descString.getSafeString() );

cout << endl << someBigString << endl;

                            pDlog->DefineParameter( someBigString, 
                                 srcParameterRangeNum, 
                                 expectValArray[testIdx].maxMinSwing, 
                                 "V", 
                                 between, 
                                 expectValArray[testIdx].maxMinSwing - mToleranceV, 
                                 expectValArray[testIdx].maxMinSwing + mToleranceV, 
                                 sRngName[ srcParameterRangeNum ],
                                 mRngName[ mtrParameterRangeNum ]);

						dlgBool = pDlog->DataLogParameterAndBreakOnFail( measMax_minus_Min, FloatFormat );

						if (FAIL == dlgBool) { rtnBool = FAIL; }

                    }
		            if ( true == logCtrlArray[testIdx].sigma ) {
                    }
		            if ( true == logCtrlArray[testIdx].spare ) {
                    }
		            if ( true == logCtrlArray[testIdx].fFT ) {
                    }
		            if ( true == logCtrlArray[testIdx].spectPur ) {
                    }

// oops, need a better way to recognize shorted elements... 
 
                    if ( 0 == testIdx )                    // see how easy a special case is?
                    {
                        zeroMeasured = thisTest.amplitude; 
                    }                                      // remember what we measured for grounded inputs, in case



//   Here's where the setup is torn down:


/* other rules?  */ if ( 0 != connectArray[testIdx].acConn ) {
                        setRtn = pDctmDriver->DisconnectAC( localSlot, localChan, connectArray[testIdx].acConn );
						//  test and DUT slots in loopback are the same.
                   		setRtn = pACInstrument->SetDefault( localSlot, localSlot ); 

				 	} // if 0 != connect...acConn

                } // for testIdx

            } // for parameterRangeLoop... is that measure for force???
        
        } // for interconnect...

	pDlog->DataLogTestEnd();

        // Return the Board to the Init Condition it was in when this started.
        // Note: these inits are kept out of the for loop
        pDctmDriver->BoardInit( Test_SlotNum, TRMDCalServoSetPoint );
        pOviDriver->BoardInit(OviSlot);
        pSbaDriver->BoardInit(SbaSlot);
        (void) pACInstrument->SetDefault( localSlot, localSlot );
        StiIDriver::WaitmSec(25);
    } // end if( IsUserSelectedTest() )

    return( rtnBool );
} // dctm_ck::AC_Src_Mtr_Loopback()


