
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shu-Fang Huoh
// Module:      FX1TestLib.cpp
// Created:     April 29, 2008
//
// Description:
//
////////////////////////////////////////////////////////////////////////////////
#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include <TestProg.hxx>
#include <hwp.h>
#include <PatSetup.hxx>
                                                                                                   
#include <evIterator.hxx>
#include <FX1_stage_dependencies.h>
#include <register_names.h>
#include <reg_arrays.h>
#include <Unison.h>                // This has to be below PatSetup.hxx and evision's header file
#include <dev/UTLDigitalSupport.h>

#include <unit_test/LtxUtso.h>

////////////////////////////////////////////////////////////////////////////////
//
// Note that there are control sections can be turned on by uncomment the
// define EXTREMTEST  or Test4Error and remake
// #define EXTREMTEST   1
//   for test/check variation with independent site 
// #define Test4Error            
//   do Error handling test, various error messages will be displayed in ErrorTool
//
//
////////////////////////////////////////////////////////////////////////////////

#define EVe_WFCHandleMask    0x3FFFFFFF       // TBD, copy from etic/EVe_PWTSupport.hxx

// ***************************************************************************** 

bool NearEQ(double v1, double v2, double GB = 62.5 psec)
{
    return ((v1 >= (v2 - GB)) && (v1 <= (v2 + GB))) ? true : false;
}

int CountNumEqual(const PinML &pins, const FloatM1D &vals, const FloatM1D &valT, double GB = 62.5 psec)
{
    int NEq = 0;
    int npins = pins.GetNumPins();
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); si1++) {
    for (int ii = 0; ii < npins; ii++)
        if (NearEQ(vals[*si1][ii], valT[*si1][ii], GB))
        NEq++;
    }
    return NEq;
}

int CountNumEqual(const PinML &pins, const FloatM1D &vals, double val, double GB = 62.5 psec)
{
    int NEq = 0;
    int npins = pins.GetNumPins();
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); si1++) {
    for (int ii = 0; ii < npins; ii++)
        if (NearEQ(vals[*si1][ii], val, GB))
        NEq++;
    }
    return NEq;
}

template <class EN>
int CountNumEqual(const PinML &pins, const EnumM1D<EN> &vals, EN val)
{
    int NEq = 0;
    int npins = pins.GetNumPins();
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); si1++) {
    for (int ii = 0; ii < npins; ii++)
        if (vals[*si1][ii] == val)
        NEq++;
    }
    return NEq;
}

// Uncomment next line to perform extrem test which will base on site # and Pin's index
// to do timing edge assignment which can be checked with value assignment
// Note that some of tests may trigger error which is due to certain TimeSet has no
// proper edge assignment or/and invalid value
// #define EXTREMTEST   1
// #ifdef EXTREMTEST
bool CheckMarkerEqual(const DigitalMarkerInfoStruct &data, const DigitalMarkerInfoStruct &target)
{
    bool isMatch = true;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); si1++)
    {
        int nevents = data.Events[*si1].GetSize();
        int nmarkers = data.Times[*si1].GetSize();
        if ((nevents != target.Events[*si1].GetSize()) 
         || (nmarkers != target.Times[*si1].GetSize() ))
            isMatch = false;
    
        if ((nevents == 0) || (nmarkers == 0) ||
            (target.Events[*si1].GetSize() == 0) || (target.Times[*si1].GetSize() == 0))
            isMatch = false;
    
#define MyDebug
#ifdef MyDebug
         if (isMatch == false)
         {
                cout << "Time marker not equal: Site = " << *si1 
                     << ", expected nevents " << nevents << " got " << target.Events[*si1].GetSize()
                     << ", expected nmarkers " << nmarkers << " got " << target.Times[*si1].GetSize()
                     << endl;
         }
#endif // ifdef MyDebug
        int len = DIGITAL_CMP_T4 + 1;
        if (nevents < len) len = nevents;
        if (nmarkers < len) len = nmarkers;
        if ( len > (DIGITAL_CMP_T4 +1))
        { 
            cout << "Time marker not equal: Site = " << *si1 
                 << " len = " << len << endl;
            return false; 
        }
        for (int mk = 0; mk < len; mk++)
        {
            DIGITAL_EDGE_EVENT d_event = DIGITAL_EDGE_EVENT(data.Events[*si1][mk]);
            DIGITAL_EDGE_EVENT t_event = DIGITAL_EDGE_EVENT(target.Events[*si1][mk]);     
            if (d_event != t_event)
                isMatch = false;
            double d_time = (data.Times[*si1][mk]);
            double t_time = (target.Times[*si1][mk]);     
            if (!NearEQ(d_time, t_time, 0.02e-9))
            {
                isMatch = false;
#define MyDebug
#ifdef MyDebug
                cout << "Time marker not equal: Site = " << *si1 
                     << ", expected time " << d_time << " got " << t_time << endl;
#endif // ifdef MyDebug
#undef MyDebug
            }
        }
    }
    return isMatch;
}
// #endif // ifdef EXTREMTEST
// #undef EXTREMTEST


// Uncomment next line to perform extrem test which will base on site # and Pin's index
// to do timing edge assignment which can be checked with value assignment
// Note that some of tests may trigger error which is due to certain TimeSet has no
// proper edge assignment or/and invalid value
// #define EXTREMTEST   1
// #ifdef EXTREMTEST
void AssignMarkerInfo(DigitalMarkerInfoStruct &data, int pin = 0);
void AssignMarkerInfo(DigitalMarkerInfoStruct &data, int pin)
{
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); si1++)
    {
        int nevents = data.Events[*si1].GetSize();
        int nmarkers = data.Times[*si1].GetSize();
        int len = DIGITAL_CMP_T4 + 1;
        if (nevents < len) len = nevents;
        if (nmarkers < len) len = nmarkers;
       
        for (int mk = 0; mk < len; mk++)
        {
            DIGITAL_EDGE_EVENT d_event = DIGITAL_EDGE_EVENT(data.Events[*si1][mk]);
            if (d_event == DIGITAL_EDGE_NO_ACTION)
                continue;
            data.Times[*si1][mk] =  data.Times[*si1][mk] + 1.0 nsec * pin + 10.0 nsec * ((int) *si1);
        }
    }
    return;
}
// #endif // ifdef EXTREMTEST
// #undef EXTREMTEST

int NumValsExpected(const PinML &pins)
{
    int nsites = 0;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); si1++)
    nsites++;
    return nsites * pins.GetNumPins();
}

// Unit Tests for Markers interfaces
// Test Program: XSTest_WPatSetup.una
// Overlay utso: XSTestMarkers.utso
// Pattern files: SampleCPM.evo  SampleDPM.evo  SampleMix.evo
//                SimpleScan.evo
//
// Until HUT can support PreSetup(to compile pattern files with test program)
// use command "epc -v -f -t FX1 -c XSTest_WPatSetup.una"
// Also it is optional to use shmem to verify cache data setting
// shmem +C3x object SamplePatSeq -v
// shmem +C3x ltsa
//   Note that in the PatSetupCache dump section Site = 4 is 0x4(binary 100, bit3) Site3
//

// VLSI mode PatSeq and TimeSet info used for tests:
// SamplePatSeq: Fill up more info
//           

//*******************************************************************************************************

// MSDI data, setup by Test FX1PreSetup
EVO_PatSetup *PatSetupPtr;
EVO_PatSetup *E_O_PatSetupPtr;
PinML AD_bus;
PinML AD_odd;
PinML AD_even;
PinML AD0;
PinML AD1;
PinML All_bids;                        
PinML Async;
int N_AD_bus;
int N_AD_odd;
int N_AD_even;
int N_AD0;
int N_AD1;
StringS testname("TSet1");
StringS testname_Mix("TSet_Mix");
StringS testname_SBC("TSet_SBC");
StringS testname_O_E("TSet_O_E");

// VLSI data, 
EVO_PSeq *PSeqPtr;
EVO_PSeq *PSeqPtr_1;
PinML All_Pins;
int N_All_Pins;

TEST(XSPreSetup)
{
    // *******************************************************
    // Set up PatSetup, TimeSet and Pins for testing
    // To make unit test into Run time stage
    PatSetupPtr = (EVO_PatSetup *) TR_FindSymbol("MSDI_1", EV_PAT_SETUP);
    if ( PatSetupPtr == NULL )
    {
        CHECK(false);          // failed no more testing
        return;
    }

    E_O_PatSetupPtr = (EVO_PatSetup *) TR_FindSymbol("MSDI_OddEven", EV_PAT_SETUP);
    if ( E_O_PatSetupPtr == NULL )
    {
        CHECK(false);          // failed no more testing
        return;
    }

    AD_bus = "AD_bus";
    AD_bus = "AD_bus";
    CHECK(AD_bus.Valid());
    N_AD_bus = NumValsExpected(AD_bus);
    CHECK(N_AD_bus = 48);

    All_Pins = "All_Pins";
    CHECK(All_Pins.Valid());
    N_All_Pins = NumValsExpected(All_Pins);
    CHECK(N_All_Pins = 48);

    AD_even = "AD_even";
    CHECK(AD_even.Valid());
    N_AD_even= NumValsExpected(AD_even);
    CHECK(N_AD_even = 24);
    AD_odd = "AD_odd";
    CHECK(AD_odd.Valid());
    N_AD_odd= NumValsExpected(AD_odd);
    CHECK(N_AD_odd = 24);
    All_bids  = "All_bids";                        
    CHECK(All_bids.Valid());
    Async = "Async";
    CHECK(Async.Valid());

    // single pin
    AD0 = "AD0";
    CHECK(AD0.Valid());
    N_AD0= NumValsExpected(AD0);
    AD1 = "AD1";
    CHECK(AD1.Valid());
    N_AD1= NumValsExpected(AD1);

}
    

// ***************************************************************************** *************************
// #define Test4Error            // uncomment this to do Error handling test
#ifndef Test4Error

char srchAlias[] = { '0', '1', 'b', 'B', 'v', 'h', 'L', 'H', 'U', 'A', 
 'x' }; /*, 'X'* FIX ME}; */
const char *wftRefName[] =  {
          "t0.SampleGrp",  // '0'
          "t0.SampleGrp",  // '1'
          "t0.SampleGrp",  // 'b'
          "t0.SampleGrp",  // 'B'
          "t1.SampleGrp_M",    // 'v'
          "t1.SampleGrp_M",    // 'h'
          "t0.SampleGrp",  // 'L'
          "t0.SampleGrp",  // 'H'
          "t0.SampleGrp",  // 'U'
          "t0.SampleGrp",  // 'A'
          "t0.SampleGrp"   // 'x'        // FIX ME
//          "t0.SampleGrp"   // 'X'
      };
           

#else        // will generate error

char srchAlias[] = { '0', '1', 'v', 'h', 'L', 'H', 'U', 'A', 'B',
 'v', 'h', 'b', 'B', 'b', 'B',       // error
 'x', 'X'};
const char *wftRefName[] =  {
          "t0.SampleGrp",  // '0'
          "t0.SampleGrp",  // '1'
          "t1.SampleGrp_M",    // 'v'
          "t1.SampleGrp_M",    // 'h'
          "t0.SampleGrp",  // 'L'
          "t0.SampleGrp",  // 'H'
          "t0.SampleGrp",  // 'U'
          "t0.SampleGrp",  // 'A'
          "t1.SampleGrp_Odd_Even", // 'B'
          // for error message validation
          "t1.SampleGrp_Odd_Even", // 'v'
          "t1.SampleGrp",      // 'h'
          "t0",                    // 'b'
          "t0",                    // 'B'
          "t1.SampleGrp_Odd_Even", // 'b'
          "t1.SampleGrp_Odd_Even", // 'B'
          "t0.SampleGrp",  // 'x'
          "t0.SampleGrp"   // 'X'
      };
#endif //  Test4Error
#undef Test4Error
           
int nsrchAlias = sizeof(srchAlias);
           
char wftAlias_even =  'v';     // used for DIGITAL.Waveset(pins, TimesetName, alias)
char wftAlias_odd =  'A';      // used for DIGITAL.Waveset(pins, TimesetName, alias)
char wftAlias =  'v';          // used for DIGITAL.Waveset(pins, TimesetName, alias)

TEST(XSTestGetWaveset)
{
    // *******************************************************
    // Set up PatSetup, TimeSet and Pins for testing
    // To make unit test into Run time stage
    if ( PSeqPtr == NULL )
    {
        CHECK(false);          // failed no more testing
        return;
    }

// #define Test4Error 1      // uncommented this for error handling checking
#ifdef Test4Error
    IntM1D nowavesetID = DIGITAL.GetWaveset(AD0, "t1", wftAlias_even);
    // No active pattern setup yet, should have error
#endif //  Test4Error
#undef Test4Error

  cout << endl;
  cout << "- BEGIN OF XSTestGetWaveset " << endl;
  UnitTestSetupObjects setupObjects("F1Start_0_0_0", "ACMask", "DCMask", "diag_levels", "SamplePatSeq");
  CHECK(setupObjects.Valid());
  if(setupObjects.Valid())
  {
    CHECK(PSeqPtr != NULL);
    if (PSeqPtr != NULL) {
        EV_Pgid PgidAll(UTL_GetPgidFromPinML(All_Pins)); 
        EV_Pgid PgidEven(UTL_GetPgidFromPinML(AD_even)); 
        EV_Pgid Pgid(UTL_GetPgidFromPinML(AD_even)); 
        EV_Pgid PgidAD0(UTL_GetPgidFromPinML(AD0)); 
        int npins = Pgid.NumPins ();
        
        int tsIndex = 0;
        PinML ChkPins;
        for (tsIndex = 0; tsIndex < nsrchAlias; tsIndex++) 
        {
            // GetWaveset
            boolean aliasFound = false;
            unsigned32 returnWavesetID = INVALID_WAVESETID;
            int failCount = 1;  
#ifndef Test4Error
            // need to have table with pin to determine which pin has valid
            // alias and pattern group
            // Here not every pin has alias char U and A, if Test4Error defined
            // error message will come up in Error Tool
            // AD14 and AD12 has no alias char H nor L
            if ((srchAlias[tsIndex] == 'H') || (srchAlias[tsIndex] =='L') ||
                (srchAlias[tsIndex] == 'b') || (srchAlias[tsIndex] =='B') ||
                (srchAlias[tsIndex] =='U') || (srchAlias[tsIndex] =='A'))
                continue;
#endif //  Test4Error
            IntM1D wavesetID_even = DIGITAL.GetWaveset(AD_even, wftRefName[tsIndex], srchAlias[tsIndex]);
            CHECK (wavesetID_even[SITE_1][0] != INVALID_WAVESETID);   	

#define MyDebug
#ifdef MyDebug
            if (wavesetID_even[SITE_1][0] == INVALID_WAVESETID)
            {   	
                cout << "Test:  wftRefName[" << tsIndex << "] = " << wftRefName[tsIndex]
                     << ", srchAlias " << srchAlias[tsIndex] << endl
                     << "wavesetID_even.GetSize() = " << wavesetID_even.GetSize() 
                     << ", wavesetID_even[SITE_1][0] = " << wavesetID_even[SITE_1][0] << endl;
            }
#endif // ifdef MyDebug

            for (int pin = 0; pin < npins; pin++) 
            {
                const PinML aPin(AD_even[pin]);
                IntM1D wavesetID = DIGITAL.GetWaveset(aPin, wftRefName[tsIndex], srchAlias[tsIndex]);
                IntM wavesetID_M = DIGITAL.GetWaveset(AD_even[pin], wftRefName[tsIndex], srchAlias[tsIndex]);
                int  waveset_1 = wavesetID_M[SITE_1];
                CHECK(wavesetID[*ActiveSites.Begin()][0] == waveset_1);
                CHECK(wavesetID.GetSize() == 1);
                CHECK(wavesetID[*ActiveSites.Begin()][0] == wavesetID_even[SITE_1][pin]);

#ifdef MyDebug
                if ((wavesetID[*ActiveSites.Begin()][0] != wavesetID_even[SITE_1][pin])
                  ||(wavesetID.GetSize() != 1))
                {
                    cout << "!!! FAILED wavesetID.GetSize() = " << wavesetID.GetSize() << endl;
                    cout << "Test wavesetID[*ActiveSites.Begin()][0] " << wavesetID[*ActiveSites.Begin()][0]
                         << ", wavesetID_even[SITE_1][pin] = " << wavesetID_even[SITE_1][pin] << endl;
                }
#endif // ifdef MyDebug

            }
        }
    }
  }
  cout << "- END OF XSTestGetWaveset " << endl;
}


// ***************************************************************************** *************************
TEST(XSTestGetActiveWaveSetsMarker)
{
#undef MyDebug    // comment this to show debug statment

    // *******************************************************
    // Set up PatSetup, TimeSet and Pins for testing
    // To make unit test into Run time stage
    if ( PSeqPtr == NULL )
    {
        CHECK(false);          // failed no more testing
        return;
    }

// #define Test4Error            // uncomment this to do Error handling test
#ifdef Test4Error
    IntM1D nowavesetIDs = DIGITAL.GetActiveWavesets(AD0[0]);    // ?????

    // No active pattern setup yet, should have error
#endif //  Test4Error
#undef Test4Error
    cout << "- BEGIN OF XSTestGetActiveWaveSetsMarker " << endl;
    UnitTestSetupObjects setupObjects("F1Start_0_0_0", "ACMask", "DCMask", "diag_levels");
    CHECK(setupObjects.Valid());
    if(setupObjects.Valid())
    {
        char usage[TOTAL_WAVEFORM_SETS];
        unsigned32 cellids[TOTAL_WAVEFORM_SETS];
        unsigned32 gcellids[TOTAL_WAVEFORM_SETS];
        EVe_EdgeId edgeids[TOTAL_TIMING_SETS * EVc_MAX_TG_MARKERS];   // ???
        EV_Pgid PgidAll(UTL_GetPgidFromPinML(All_Pins)); 
        EV_Pgid PgidEven(UTL_GetPgidFromPinML(AD_even)); 
        EV_Pgid Pgid(UTL_GetPgidFromPinML(AD_even)); 
        EV_Pgid PgidAD0(UTL_GetPgidFromPinML(AD0)); 
        int npins = Pgid.NumPins ();
    
        
        for (int pin = 0; pin < npins; pin++) 
        {
            IntM1D wavesetIDs = DIGITAL.GetActiveWavesets(AD_even[pin]);
            memset (usage, char (FALSE), TOTAL_WAVEFORM_SETS);    // without it got garbage after at usage[84]
            int nused = PSeqPtr -> GetTimingUsage (Pgid.GetPin (pin), usage, cellids, 
                                                   TOTAL_TIMING_SETS,
                                                   edgeids, EVc_MAX_TG_MARKERS);
            int edgecnt = 0;
            int nwavesetIDs = wavesetIDs.GetSize();
            CHECK(nused== nwavesetIDs);   
            if (nused != nwavesetIDs)
                cout << "FAILED Expected nused = " << nused << " get nwavesetIDs " << nwavesetIDs << endl;
            CHECK(nused != 0);   
            for (int ts = 0, icount = 0; ts < TOTAL_WAVEFORM_SETS; ts++) 
            {
                if ((usage[ts] == char(true)) && (nwavesetIDs != 0))
                {
                    unsigned32 wavesetID = ts;  
                    for (SiteIter si1 = LoadedSites.Begin(); !si1.End(); si1++)
                    {   
                        unsigned32 wsidSt = INVALID_WAVESETID;
                        if (icount < nwavesetIDs)
                            wsidSt = wavesetIDs[*si1][icount];
                        CHECK(wavesetID == wsidSt);

// #define MyDebug     // uncomment this to see debug info
#ifdef MyDebug
                        if (wavesetID != wsidSt)
                           cout << "FAILED:";
                        else
                           cout << "PASSED:";
                        cout << "[SamplePatSeq] Pin: " << pin << " waveset " << icount << ":" << nwavesetIDs 
                             << " got " << wsidSt << " Expected: " << wavesetID << endl;
#endif // ifdef MyDebug
#undef MyDebug

                    }
                    icount++;   
                }
                if (icount > nwavesetIDs)
                {
                    CHECK(false);
                } 
            }
 
        }
    }
    cout << "- END OF XSTestGetActiveWaveSetsMarker " << endl;
}

// ***************************************************************************** *************************
TEST(XSTestGetMarkerInfo)
{
    // *******************************************************
    // Set up PatSetup, TimeSet and Pins for testing
    // To make unit test into Run time stage
    if ( PSeqPtr == NULL )
    {
        CHECK(false);          // failed no more testing
        return;
    }

// #define Test4Error            // uncomment this to do Error handling test
#ifdef Test4Error
    IntM1D nowavesetID = DIGITAL.GetActiveWavesets(AD0);

    // No active pattern setup yet, should have error
#endif //  Test4Error
#undef Test4Error

    cout << "- BEGIN OF XSTestGetMarkerInfo " << endl;
    UnitTestSetupObjects setupObjects("F1Start_0_0_0", "ACMask", "DCMask", "diag_levels", "SamplePatSeq");
    CHECK(setupObjects.Valid());
    if(setupObjects.Valid())
    {
        CHECK(PSeqPtr != NULL);
        EV_Pgid PgidAll(UTL_GetPgidFromPinML(All_Pins)); 
        EV_Pgid PgidEven(UTL_GetPgidFromPinML(AD_even)); 
        EV_Pgid Pgid(UTL_GetPgidFromPinML(AD_even)); 
        EV_Pgid PgidAD0(UTL_GetPgidFromPinML(AD0)); 
        int npins = Pgid.NumPins ();
        int pin = 0;
        for (int pin = 0; pin < npins; pin++) 
        {
            int edgecnt = 0;
            for (int tsSrch = 0; (tsSrch < nsrchAlias); tsSrch++) 
            {
                const PinML aPin(AD_even[pin]);
                // for even pins, U/A can not be found

#ifndef Test4Error
                // need to have table with pin to determine which pin has valid
                // alias and pattern group

                // Here not every pin has alias char U and A, if Test4Error defined
                // error message will come up in Error Tool
                // AD14 and AD12 has no alias char H nor L
                if ( ((pin == 0) || ( pin == 1)) &&
                     ((srchAlias[tsSrch] == 'H') || (srchAlias[tsSrch] =='L')))  
                    continue;
                if ( (pin == 0) &&
                     ((srchAlias[tsSrch] == 'b') || (srchAlias[tsSrch] =='B')))
                    continue; 
                if ((srchAlias[tsSrch] =='U') || (srchAlias[tsSrch] =='A'))
                    continue;
#endif //  Test4Error

                IntM1D wavesetID = DIGITAL.GetWaveset(aPin, wftRefName[tsSrch], srchAlias[tsSrch]);

                // get TimingMarker info
                CHECK(wavesetID[SITE_1][0] != INVALID_WAVESETID);

#define MyDebug
#ifdef MyDebug
                if (wavesetID[SITE_1][0] == INVALID_WAVESETID)
                {
                    cout << "Test DIGITAL.GetWaveset( aPin = " << pin 
                         <<  ", wftRefName[tsSrch] = " <<  wftRefName[tsSrch]
                         << ", srchAlias[tsSrch] " << srchAlias[tsSrch] << endl;
                }
#endif // ifdef MyDebug
#undef MyDebug
                if (wavesetID[SITE_1][0] == INVALID_WAVESETID) 
                    continue;               // skip the reset of test
                DigitalMarkerInfoStruct oneMarker = DIGITAL.GetMarkerInfo(AD_even[pin], wftRefName[tsSrch], srchAlias[tsSrch]);

                DigitalMarkerInfoStruct twoMarker = DIGITAL.GetMarkerInfo(AD_even[pin], IntM(wavesetID[SITE_1][0]));
                CHECK(CheckMarkerEqual(oneMarker, twoMarker));

                DigitalMarkerInfoStruct oldMarker = oneMarker;
                AssignMarkerInfo(oneMarker, pin);

                DIGITAL.SetMarkerInfo(AD_even[pin], wftRefName[tsSrch], srchAlias[tsSrch], oneMarker);
                twoMarker = DIGITAL.GetMarkerInfo(AD_even[pin], IntM(wavesetID[SITE_1][0]));
                CHECK(CheckMarkerEqual(oneMarker, twoMarker));
#define MyDebug
#ifdef MyDebug
                if (CheckMarkerEqual(oneMarker, twoMarker) == false)
                {
                    cout << "CheckMarkerEqual failed, pin " << pin
                         << " with time set ref " << (char *) wftRefName[tsSrch]
                         << " alias " << (char) (srchAlias[tsSrch]) << " tsSrch = " << tsSrch << endl;

                }
#endif // ifdef MyDebug
#undef MyDebug

                AssignMarkerInfo(oneMarker, pin);
                DIGITAL.SetMarkerInfo(AD_even[pin], IntM(wavesetID[SITE_1][0]), oneMarker);
                twoMarker = DIGITAL.GetMarkerInfo(AD_even[pin], wftRefName[tsSrch], srchAlias[tsSrch]);
                CHECK(CheckMarkerEqual(oneMarker, twoMarker));

                // reset back to original
                DIGITAL.SetMarkerInfo(AD_even[pin], IntM(wavesetID[SITE_1][0]), oldMarker);
                oneMarker = DIGITAL.GetMarkerInfo(AD_even[pin], wftRefName[tsSrch], srchAlias[tsSrch]);
                CHECK(CheckMarkerEqual(oneMarker, oldMarker));
            }
        }
// #define Test4Error            // uncomment this to do Error handling test
#ifdef Test4Error
        // test for invalide waveset id
        DigitalMarkerInfoStruct noneMarker = DIGITAL.GetMarkerInfo(AD_even[0], 129);
        DIGITAL.SetMarkerInfo(AD_even[0], 0, noneMarker);    // ?? no error
        DigitalMarkerInfoStruct badMarker;
	SiteIter si1 = ActiveSites.Begin();
        if (badMarker.Events[*si1].GetSize() != (DIGITAL_CMP_T4 + 1))
        {
            badMarker.Events.Resize(DIGITAL_CMP_T4 + 1, DIGITAL_EDGE_NO_ACTION);
            badMarker.Times.Resize(DIGITAL_CMP_T4 + 1, TR_NO_FLOAT);
        }

        // Event is too small
        badMarker.Events[*si1][DIGITAL_CMP_T4] = enum DIGITAL_EDGE_EVENT(-1);
        DIGITAL.SetMarkerInfo(AD_even[0], 0, badMarker);
        // Event is out of range
        badMarker.Events[*si1][DIGITAL_CMP_T4-1] = enum DIGITAL_EDGE_EVENT(DIGITAL_EDGE_WIN_CLOSE +1);
        DIGITAL.SetMarkerInfo(AD_even[0], 0, badMarker);
        // Event is out of range
        badMarker.Events[*si1][DIGITAL_CMP_T4] = DIGITAL_EDGE_WIN_CLOSE;
        badMarker.Events[*si1][DIGITAL_CMP_T4-1] = DIGITAL_EDGE_WIN_CLOSE;
        badMarker.Events[*si1][DIGITAL_CMP_T4-1] = DIGITAL_EDGE_WIN_CLOSE;
        badMarker.Times[*si1][DIGITAL_CMP_T4] = 1.0 sec;
        DIGITAL.SetMarkerInfo(AD_even[0], 0, badMarker);
        badMarker.Times[*si1][DIGITAL_CMP_T4-1] = -1.0 sec;
        DIGITAL.SetMarkerInfo(AD_even[0], 0, badMarker);

#endif //  Test4Error
#undef Test4Error

    }
    cout << "- END OF XSTestGetMarkerInfo " << endl;

}

// ***************************************************************************** *************************

// ***************************************************************************** *************************

