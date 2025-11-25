////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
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
// Module: charUtils.hxx
//
// Purpose: Contains HSIO Char HW setup.
//
// History:
//
////////////////////////////////////////////////////////////////////////////////////

#ifndef  DCV_CHAR_UTILS_HXX
#define DCV_CHAR_UTILS_HXX

#if !defined(DcvTask_Hxx)
#endif

#include "tm_globals.hxx"
//**** For temp test
#include "Source/IDrivers/InitTester.h"//GetIDriverPointer(TH_SLOT_HSIO)
#include "LbSupport.h"          // For LbLogHeader()
#include "HsioDcvLibrary.hxx"
#include <sstream>
// *******************





enum PatternType {
	EPRBS7,   // 0. PRBS7Tx/Rx.pat
        EPRBS15,
	EPRBS23,
	EPRBS31,
	ETOGGLE01,
	ETOGGLE10,
	EALLONE,
	EALLZERO,    // ~ embedded
        NORMALP,
        TOGGLE01,
        TOGGLE10,
        ALLONE,
        ALLZERO,
        K285SUB1ONEK,
	K285SUB1HKA,  // 14
        K285SUB1,     // Normal Pattern
        K285SUB2,
        K285SUB4,
        K285SUB8,
        K285SUB16,
        K285SUB32,    // Sub rate
        NNORMALP,
        NTOGGLE01,
        NTOGGLE10,
        NALLONE,
        NALLZERO,
        NK285SUB1,
        NK285SEGL,
        NK285SEGLNOTRAN0,
        NK285SEGLNOTRAN1,   // 29. Negative
        ALLZEROOOB,
        ALLONEOOB,          // 31. OOB
        DYNAMICDIFFVIL,
        DYNAMICDIFFVIH,
        TNOMSDBR,
        TNOMBRSD,
        TNOMSDSDBRBR,
        TNOMBRSDUKA,
        TNOMSDBRUKA,
        TNOMSDSDBRBRUKA,
};

enum IODirection {
	ZEROTOFOUR,
	FOURTOZERO,
};


struct CharOptions_struct {
    EV_Pgid	testPins;
    EV_Pgid	testTxPins;
    EV_Pgid	testRxPins;
    EV_Pgid	testDigitalPins;
    EV_String   patternName;
    EV_String   patternTxName;
    EV_String   patternRxName;
    EV_String   patternDigitalName;
    int         compmodeCompareOrAcquisition;
    int         embeddedPatternIndex;
    int         hsioSpecialBreakPoint;
    int         eyeMaskPoint;
    int         mtdDivisor;
    EV_String   userSelected_IPaddress;
    float       startVswing;              // input swing
    float       endVswing;
    float       resolVswing;
    float       startVod;              // input swing
    float       endVod;
    float       resolVod;
    float       fvTempTest;
    float       startPEFloat;              // input swing
    float       endPEFloat;
    float       resolPEFloat;
    int         startPreEmp;         // pre emp bit
    int         endPreEmp;
    int         resolPreEmp;
    float       startUI;             // UI
    float       endUI;
    float       resolUI;
    float       resolutionBandwidthSA;   // Resolution bandwidth for HP8561E
    float       startFrequency;             // Gbps
    float       endFrequency;
    float       resolFrequency;
    int         startPhaseOffset;         // pre emp bit
    int         endPhaseOffset;
    int         resolPhaseOffset;
    bool        enableDCCouple;
    bool        enablePreEmpChar;
    bool        enableUISweep;
    bool        enableEyeMaskSweep;
    bool        enableTemperatureTest;
    int         enableMTDTiming;
};

class charUtils{
    EV_Pgid m_pgtx;
    EV_Pgid m_pgrx;
public:
    charUtils (EV_Pgid pgtx, EV_Pgid pgrx);
    virtual ~charUtils(void);

    double ADCIntToVolts(int32 temperature_int32);
    bool testTemperature(EV_Pgid pinId);


/*
    void lvdsBistClr_o(void);
	void lvdsBistCheck_o( int chData[]);
    int linkStatus_o(EV_Pgid pg );
    void lvdsBist_o(void);
    boolean checkHka_o(void);
	boolean lvds90PhaseSetByRsrc_o( EV_Pgid pg, int phase);

    void clearBist_i(void);
	void softReset_i(void);
	void dfLvdsBist_i(void);
	boolean lvds90PhaseSetByRsrc_i( EV_Pgid pg, int phase);
*/
};

#endif // DCV_CHAR_UTILS_HXX
