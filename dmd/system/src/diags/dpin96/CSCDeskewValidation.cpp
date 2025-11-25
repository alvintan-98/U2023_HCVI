//
// CSCDeskewValidation.cpp
// October 3, 2008
// Kurt Bunce
//
// Verification test for timing accuracy with data Logging
//
#include "CSCDeskewValidation.h"
#define SPE_CONTROLLER_REV2
#include "cd_pg.h"
#include "CSCAbortTestException.h"
#include "CSCDpin96Exceptions.h"
#include "CSCDPIN96LoggingTdrEngine.h"
#include <math.h>
#include <numeric>

//<SPR_128261>
// added this undef for resolving redifinition conflict error: "H" redefined
// /vobs/source/include/user/UnitModifier.h:76:1:
// /vobs/dmd/system/include/services/CSCRT_DPIN96TimingGeneratorRT.h:62:1
#ifdef H
  #undef H
#endif

#include "TestIDRegistry_ver.h"


using namespace CSC::Diag;
using namespace Dpin96;
using LTXC::Cosmos::MicroSecDelay;

//
// spreads are twice the specified value for EPA
//
// #define MAX_EDGE_SPREAD            240e-12
// #define MAX_FORMAT_SPREAD          320e-12
// #define MAX_WIDTH_SPREAD           420e-12
#define MAX_DRIVE_SPREAD           500e-12  //310e-12
#define MAX_32M_COMPARE_SPREAD     500e-12  //360e-12
#define MAX_16M_NARROW_COMP_SPREAD 1.1e-9
#define MAX_16M_WIDE_COMP_SPREAD   430e-12
#define MAX_OVERALL_SPREAD         1000e-12  //500e-12

#define MAX_NARROW_PULSE 65e-9
// #define MIN_EPA_CP       1.2


//Uncomment the following line id DTS is present
#define DTS_IS_PRESENT

//These are average measured one-way lengths of the relay board + finger board
//NOTE: Does NOT contain the pogo block.
static double RBFB[96] = {
  917e-12, 1087e-12, 1020e-12, 1013e-12, 1143e-12, 1076e-12,  981e-12,  999e-12,
 1009e-12, 1031e-12, 1057e-12, 1097e-12,  987e-12, 1022e-12, 1018e-12, 1045e-12,
 1031e-12, 1007e-12, 1015e-12, 1045e-12, 1030e-12, 1053e-12, 1020e-12, 1008e-12,
 1001e-12, 1009e-12, 1061e-12, 1067e-12, 1043e-12, 1014e-12, 1017e-12, 1026e-12,
 1002e-12,  991e-12,  958e-12,  942e-12,  957e-12,  976e-12, 1014e-12, 1005e-12,
  968e-12,  949e-12,  963e-12,  987e-12, 1005e-12,  994e-12,  968e-12,  964e-12,
  218e-12,  220e-12,  221e-12,  236e-12,  224e-12,  233e-12,  390e-12,  406e-12,
  382e-12,  382e-12,  416e-12,  403e-12,  373e-12,  394e-12,  395e-12,  400e-12,
  322e-12,  329e-12,  319e-12,  323e-12,  348e-12,  349e-12,  331e-12,  356e-12,
  309e-12,  356e-12,  346e-12,  345e-12,  311e-12,  328e-12,  366e-12,  381e-12,
  358e-12,  357e-12,  370e-12,  378e-12,  371e-12,  372e-12,  379e-12,  387e-12,
  371e-12,  380e-12,  396e-12,  407e-12,  383e-12,  397e-12,  395e-12,  402e-12
};

static U32 vp_compEPA[1 + NUM_CH_D96] = {0};
static U32 vp_compOTA[1 + NUM_CH_D96] = {0};

static bool l_MeasCompWithUtil;  //__FIX_ME__
static int fingerCardRev = 0;

CSCDeskewValidation::CSCDeskewValidation(int active):
   m_logJitter(this, 0, 200e-12, "pSec"), // RMS Jitter value reported by SIA
   m_logEPAch(this, -500e-12, 500e-12, "pSec"), // Sanity Check only
   m_logNarEPA(this, -500e-12, 500e-12, "pSec"),  //DMD only
   m_logUtilChan(this, 0e-9, 35e-9, "nSec"), // Sanity check of the offset measurement
   m_logOTAch(this, -500e-12, 500e-12, "pSec"),
   m_logNarOTA(this, -500e-12, 500e-12, "pSec"), // OTA for narrow falling edges
   m_logRawComp(this, 0e-9, 40e-9, "nSec") // raw compare datalogger - used for king-pin
{
    m_singleActive = 1 == active;
    m_Use_DriveTDR_Values = 0;
    m_Meas_Drive_Skew = 1;
    m_Meas_Comp_Skew = 1;
    l_MeasCompWithUtil = false;

}
CSCDeskewValidation::~CSCDeskewValidation(void)
{
}
int CSCDeskewValidation::runTask()
{
   vp_compEPA[0] = 0;
   vp_compOTA[0] = 0;
   m_RF_offset = 0.0;

   unsigned int resultPass = 0;
   unsigned int resultFail = 0;
   ::teDiagResult result = keCalDiagAborted;
   // Get Slot of the board being tested
   std::vector<int> vSlot;

   DiagSupportLib::GetTargetLocation(vSlot);

   if(vSlot.size() < 1)
   {
       // React on missing slot information (theoretically, this cannot happen)
       m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
       m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
       return keTR_ABORTED;
   }

   m_dlog->useRegistry(localRegistry);
   const char* taskName = "Deskew Validation";
   m_dlog->DLogTestTitle(taskName);

   for (int i = 0; i < vSlot.size();++ i) {
	   iSlot = vSlot[i];
	   DiagSupportLib::SetSlotNumber(iSlot);

   setDCInterface(this) ;
   try {
      Dpin96_init(iSlot, 0);   // gets a board handle for slot:mod and hooks
      UpdateCharParams();
      result = Test();

		  if (result == keCalDiagPass)
			  ++resultPass;
		  if (result == keCalDiagFail)
			++resultFail;
      Diag_cleanup();
   }
   catch (CSCErrorException  &e)  { // THROW_FORMAT
      pRT->w_rt_pg_stop();
    cerr << e.getMessage().c_str();
     cerr << e.getInternalMessage().c_str();
     return keTR_ABORTED;
   }
   catch (exception  &e)  { // run-time library
     cerr << e.what() << endl;
     return keTR_ABORTED;
   }
   catch (teTaskResult tr) // User aborts
   {
      pRT->w_rt_pg_stop();
       cleanup();
       return tr;
   }
   }
     if ((resultFail + resultPass) != vSlot.size())
	  return keTR_ABORTED;
  if (resultFail)
	  return keTR_FAILED;
  else
	  return keTR_PASSED;

}

void CSCDeskewValidation::registerTask()
{
    // if (m_singleActive)
        // Register("Deskew Validation",
              // keTSKTYPE_VERIFICATION,
              // ((std::string(__FILE__) + std::string(__func__)).c_str()),
              // "REV000",
              // // description:
              // "Verify Deskew Calibration");
    // else
        // Register("Deskew Validation Dual Active",
              // keTSKTYPE_DIAGNOSTICS,
              // ((std::string(__FILE__) + std::string(__func__)).c_str()),
              // "REV000",
              // // description:
              // "Verify Deskew Calibration with two active comparators");
    // DeclareTargetType(csc::keInstrumentType_DPin96);
}

teDiagResult CSCDeskewValidation::Test ()
{
	teDiagResult Dres(keCalDiagPass), Cres(keCalDiagPass), Tres(keCalDiagPass);
    try {
	    initForAlltestRuns(false);
        pDPIN96->loadAcCal();
	    getParams(); // neeeded? called from initForAlltestRuns

        bool useTDR_Delays = true;
        if (!PhxUtils::isPhoenixSystem())
           useTDR_Delays = false;  //Use pre-defined relay board prop delays

        CSCRelayBoard Rbd(getDibuCbits(), pDPIN96, useTDR_Delays);

        if (keDC_CANCEL==Rbd.promptPresent(this, keDlgType_OKCANCEL))
            return keCalDiagAborted;

        if(PhxUtils::isPhoenixSystem())
           fingerCardRev = DiagSupportLib::getFingerDashNum();  //Get current finger rev.

        //Get utility channel number
        m_uchan = pDPIN96->connectUtilityChnlToTestPoint(CSCDPIN96CardImp::Util_Ch0, CSCDPIN96CardImp::TestPt0);

        //Init utility channel calibration values
        wr2calram(m_uchan, edge2addr(T1), RT_FMT_DH, NOM_DRV_CAL);
        wr2calram(m_uchan, edge2addr(T1), RT_FMT_DL, NOM_DRV_CAL);
        wr2calram(m_uchan, edge2addr(T2), RT_FMT_DH, NOM_DRV_CAL);
        wr2calram(m_uchan, edge2addr(T2), RT_FMT_DL, NOM_DRV_CAL);
        wr2calram(m_uchan, edge2addr(T3), RT_FMT_DH, NOM_DRV_CAL);
        wr2calram(m_uchan, edge2addr(T3), RT_FMT_DL, NOM_DRV_CAL);
        wr2calram(m_uchan, edge2addr(T4), RT_FMT_DH, NOM_DRV_CAL);
        wr2calram(m_uchan, edge2addr(T4), RT_FMT_DL, NOM_DRV_CAL);

        U32 m_uchan2 = pDPIN96->connectUtilityChnlToTestPoint(CSCDPIN96CardImp::Util_Ch1, CSCDPIN96CardImp::TestPt1);

        //Init utility channel2 calibration values
        //NOTE: These value come from channel 0 on one DPIN96 card.
        //The DH/DL offset is around 200pS
        wr2calram(m_uchan2, edge2addr(T1), RT_FMT_DH, NOM_DRV_CAL);  //0x528);
        wr2calram(m_uchan2, edge2addr(T1), RT_FMT_DL, NOM_DRV_CAL);  //0x51A);
        wr2calram(m_uchan2, edge2addr(T2), RT_FMT_DH, NOM_DRV_CAL);  //0x528);
        wr2calram(m_uchan2, edge2addr(T2), RT_FMT_DL, NOM_DRV_CAL);  //0x51A);
        wr2calram(m_uchan2, edge2addr(T3), RT_FMT_DH, NOM_DRV_CAL);  //0x528);
        wr2calram(m_uchan2, edge2addr(T3), RT_FMT_DL, NOM_DRV_CAL);  //0x51A);
        wr2calram(m_uchan2, edge2addr(T4), RT_FMT_DH, NOM_DRV_CAL);  //0x528);
        wr2calram(m_uchan2, edge2addr(T4), RT_FMT_DL, NOM_DRV_CAL);  //0x51A);

        std::vector<compareMeasList> vecEPA;
        std::vector<compareMeasList> vecOTA;
        //Create instances of compareMeasList for our two compare pulse widths
        vecEPA.push_back(compareMeasList(100e-9));
        vecEPA.push_back(compareMeasList( 20e-9));

        vecOTA.push_back(compareMeasList(100e-9));

        if(PhxUtils::isPhoenixSystem())
        {
           double rbfbVals[NUM_CH_D96];
           unsigned int chanNum;
           PerInstrumentFixtureCalMap map;

           CSCDPIN96LoggingTdrEngine tdr(pDPIN96, this, 5e-9, 20e-9, const_cast<char *> ("Fixture Cal "), 4000);
           DrvTimes Tdh, Tdl;
           RelativeLimiter driveLim;

           const int size = NUM_CH_D96 / RELAY_BOARD_NR_GROUPS;
           U32 vpl[1 + size];
           double buf[size];

           if (m_Use_DriveTDR_Values)
           {
              //TDR the relay paddle board open paths for drive measurements
              m_dlog->DLogTestMessage(1, "Performing open TDR measurements on all channel paths" );

              //This loop does TDR on 1 pin at a time and sends the results
              //to the fixture cal loader.
              for(U32 j = 0; j < RELAY_BOARD_NR_GROUPS; ++j)
              {
                 Rbd.groupVpl(vpl, j, smc_vplist);

                 if(! *vpl)
                    continue;

                 double x;
                 double temp[NUM_CH_D96];

                 for (int k = 1; k <= *vpl; ++k)
                 {
                    U32 vpone[] = {1, vpl[k]};
                    U32 modChan = vpone[1] % NUM_CH_D96;

                    printf("Connecting TDR to channel %u\n", vpone[1]);  
                    Rbd.connectTDR(vpone[1], false);  //Connect TDR to end of line
                    MicroSecDelay::wait(10000);

                    tdr.measure_both
                       (vpone, &x, CSCDPIN96TdrEngine::TdrReflectedEdge, V_SWING);

                    temp[modChan] = x * 0.5;

                    map.insert(PerInstrumentFixtureCalMap::value_type(modChan, &temp[modChan]));

                 }  //inner loop
              }  //group loop

              pDPIN96->loadFixtureCal(map);
           }  //if m_Use_DriveTDR_Values

           //Make drive measurements, storing the values in Tdh and Tdl
           //for use during compare measure
           if (m_Meas_Drive_Skew)
              Dres = Drive(Tdh, Tdl, driveLim, Rbd);

           if (m_Use_DriveTDR_Values)
           {
              //We need to zero out the fixture cal lengths now
              map.clear();
              for (chanNum = 0 ; chanNum < NUM_CH_D96; chanNum++)
              {
                 rbfbVals[chanNum] = 0.0;
                 map.insert(PerInstrumentFixtureCalMap::value_type(chanNum, &rbfbVals[chanNum]));
              }

              //Send zero lengths to fixture cal loader.
              pDPIN96->loadFixtureCal(map);
           }

           else
          {
             if (fingerCardRev == 0)
             {
                std::stringstream os;
                os << "Move trigger signal cable from DTS to MuxOut on relay card\n Yes -CONTINUE No-ABORT";
                switch (GetAnswer (os.str().c_str(), keDlgType_YESNOCANCEL, keDC_CANCEL))
                {
                   case keDC_YES :
                      break;  //make measurements
                   default :
                      return(keCalDiagPass);
                }
             }
           }

           //Run compare verify with king-pin for EPA measurements
           if(PhxUtils::isPhoenixSystem())
              l_MeasCompWithUtil = true;
           Cres = Compare(Tdh, Tdl, Rbd, vecEPA, l_MeasCompWithUtil);

           //TDR the relay paddle board loop back paths for compare measurements
           m_dlog->DLogTestMessage(1, "Performing loop-back TDR measurements on all channel paths" );

           //This loop does TDR on 6 pins at a time and sends the results
           //to the fixture cal loader.  The intent of doing groups of 6
           //is to minimize the relay switching.
           for(U32 j = 0; j < RELAY_BOARD_NR_GROUPS; ++j)
           {
              Rbd.groupVpl(vpl, j, smc_vplist);

              if(! *vpl)
                 continue;

              Rbd.connectTDR(vpl[1]);

#if 0
              //Measure TDR one pin at a time
              for (int k = 1; k <= *vpl; ++k)
              {
                 U32 vpone[] = {1, vpl[k]};
                 double x;

                 tdr.measure_both
                    (vpone, &x, CSCDPIN96TdrEngine::TdrReflectedEdge, V_SWING);
                 buf[k-1] = x;
              }
#endif

              Rbd.connectTDR(j);
              tdr.measure_both
                 (vpl, buf, CSCDPIN96TdrEngine::TdrReflectedEdge, V_SWING);

              std::transform
                 (buf, &buf[*vpl], buf,
                  std::bind2nd(std::multiplies<double>(), 0.5));

              PerInstrumentFixtureCalMap map;
              for (unsigned int j = 0 ; j < *vpl; ++j)
                 map.insert(PerInstrumentFixtureCalMap::value_type(vpl[1+j] % NUM_CH_D96, &buf[j]));

              pDPIN96->loadFixtureCal(map);
           }  //Group loop

           //Run compare verify with loop-back for OTA measurements
           l_MeasCompWithUtil = false;
           Cres = Compare(Tdh, Tdl, Rbd, vecOTA, l_MeasCompWithUtil);

           Tres = TimeSequence ();

           if (m_Meas_Drive_Skew)
              LogDriveEPA(Tdh, Tdl, driveLim);

           LogCompareEPA(vecEPA);

           LogOTA(vecOTA);

           if (fingerCardRev == 0)
           {
              std::stringstream os;
              os << "Move trigger signal cable from MuxOut on relay card back to DTS\n Yes -CONTINUE No-ABORT";
              switch (GetAnswer (os.str().c_str(), keDlgType_YESNOCANCEL, keDC_CANCEL))
              {
                 case keDC_YES :
                    break;  //make measurements
                 default :
                    return(keCalDiagAborted);
              }
           }
        }
        else  //Olde ITE test sequence
        {
#if 0
           if (m_tdrRelays)
           {
              m_dlog->DLogTestMessage(1, "Performing TDR measurements on all channel paths" );
              CSCDPIN96LoggingTdrEngine tdr(pDPIN96, this, 5e-9, 20e-9, const_cast<char *> ("Fixture Cal "), 4000);
              const int size = NUM_CH_D96 / RELAY_BOARD_NR_GROUPS;
              U32 vpl[1 + size];
              double buf[size];
              static bool specialTDR = false;  //Special sequential TDR measurements

              for(U32 j = 0; j < RELAY_BOARD_NR_GROUPS; ++j)
              {
                 Rbd.groupVpl(vpl, j, smc_vplist);
                 if(! *vpl)
                    continue;
                 if (specialTDR)
                    for (int k = 1; k <= *vpl; ++k)
                    {
                       U32 vpone[] = {1, vpl[k]};
                       double x;

                       Rbd.connectDriveDeskew(vpl[k]);
                       tdr.measure_both
                          (vpone, &x, CSCDPIN96TdrEngine::TdrReflectedEdge, V_SWING);
                       buf[k-1] = x;
                    }
                 else
                 {
                    Rbd.connectTDR(j);
                    tdr.measure_both
                       (vpl, buf, CSCDPIN96TdrEngine::TdrReflectedEdge, V_SWING);
                 }
                 std::transform
                    (buf, &buf[*vpl], buf,
                     std::bind2nd(std::multiplies<double>(), 0.5));

                 PerInstrumentFixtureCalMap map;
                 for (unsigned int j = 0 ; j < *vpl; ++j)
                    map.insert(PerInstrumentFixtureCalMap::value_type(vpl[1+j] % NUM_CH_D96, &buf[j]));
                 pDPIN96->loadFixtureCal(map);

              }

              if(specialTDR)
                 return keCalDiagPass;
           }
#endif

           DrvTimes Tdh, Tdl;
           RelativeLimiter lim;

           Dres = Drive(Tdh, Tdl, lim, Rbd);
           Cres = Compare(Tdh, Tdl, Rbd, vecEPA, false);
           Tres = TimeSequence ();
        }  //!Phoenix system

        if ( datalogFileP )
        {
           fclose(datalogFileP);
           datalogFileP = NULL ;
        }

        releaseDibuCbits();
    }
    catch ( Diag::MaxFailAbortTestException e ) {
	;
    }
    catch ( Diag::AbortTestException e ) {
	cleanup ( );
	return keCalDiagAborted;
    }
    cleanup ( );
    m_displayUtil->logOutPut ( m_strStrm );
    if (keCalDiagPass != Tres)
        return Tres;
    if (keCalDiagPass == Dres)
        return Cres;
    else
        return Dres;
}

const double CSCDeskewValidation::m_period = 800.025e-9;

teDiagResult CSCDeskewValidation::Drive
    (DrvTimes &Tdh, DrvTimes &Tdl, RelativeLimiter &lim, CSCRelayBoard &Rbd)
{
    double vih = V_SWING;
    double vil = 0.0;
    stringstream  sout;
    U32 ch;
    CSCDts dts;
    CSCPromptingThrower exc (this);
    bool first = true;

    //Create temporary logger with different limits for utility channel rise/fall.
    CSCLimitCheckingLogger l_logUtilChanRiseFall(this, -1e-9, 3e-9, const_cast<char *> ("nSec"));

    dts.dtsInit("DEV0");
    dts.dtsSetTimeFilter(-50e-9, 100e-9);

    DTS_STATUS stat;
#ifdef DTS_IS_PRESENT
    while (DTS_OK != (stat = dts.dts_setup(TPDPP, 512, vih/4, vih/4)))
        exc.prompt(dts.errorText(stat));

    ConstantDriveHardware();
#endif //DTS_IS_PRESENT

    m_logJitter.reset();
    m_logEPAch.reset();
    m_logUtilChan.reset();

    int
        id_inc = 10,
        fmt_inc = 500;

    for ( U32 j = 0; j < *cd_vplist; ++j)
    {
        ch = cd_vplist.get()[j+1];

        // U32 ix = ch % NUM_CH_D96;
    	DriveLevels ( ch, vih );
        Rbd.connectDriveDeskew(ch);
    	MicroSecDelay::wait(10000);

        try
        {
            setup_tset (cd_vplist.get(), 0, m_period, m_period/2, 0, 0.75*m_period, 0.75*m_period );
            setup_fset (cd_vplist.get(), 0, RT_FMT_DH, RT_FMT_DL, RT_FMT_DH, RT_FMT_DH );
            if (first)
            {
                struct dtsMeasurements dtsMD ;
                DTS_STATUS status;

                first = false;
#ifdef DTS_IS_PRESENT
                while (DTS_OK != (status = dts.dts_setMode
                                  (TPDPP, dts.UtilThreshold(), DTS_DESKEW_THRESHOLD)))
                    exc.prompt(dts.errorText(status));
#endif //DTS_IS_PRESENT

                pRT->w_rt_pg_start(OMNI, 0, RT_RST_PG | RT_RST_FP, PG_BURST_NO_WAIT);
                usleep (10000);  //(3500);
#ifdef DTS_IS_PRESENT
                while (DTS_OK != (status = dts.dtsMeasureTPDPP(dtsMD)))
                    exc.prompt(dts.errorText(status));
                dts.dtsActivatePulseFinder(TPDPP);
#endif //DTS_IS_PRESENT
                pRT->w_rt_pg_stop();

                m_slot_offset = dtsMD.average;  // - Rbd.delay(ch);

                U32 modChan = ch % NUM_CH_D96;
                if(PhxUtils::isPhoenixSystem())
                {
                   if(!m_Use_DriveTDR_Values)
                   {
//                      printf(">>>DEBUG utility CH%d - raw = %fpS, tweak = %fpS to value\n", ch, m_slot_offset * 1e12, RBFB[modChan] * 1e12);
//                      m_slot_offset -= RBFB[modChan];
                   }
                }
                else
                   m_slot_offset -= Rbd.delay(ch);

                m_logUtilChan.log_chan(0, "Util Chan Offset\t\t\t\t\t", 0, m_slot_offset);

                //If we're using the king-pin to measure compare values we need
                //to measure the difference between the rising and falling edge
                //of the utility channel
                while (DTS_OK != (status = dts.dts_setMode
                                  (TPDMP, dts.UtilThreshold(), DTS_DESKEW_THRESHOLD)))
                   exc.prompt(dts.errorText(status));

                setupUtilityChannel(RT_FMT_DL, m_period / 2 - DTS_REF_CHAN_OFFSET,
                                    RT_FMT_DH, 0.0,
                                    RT_FMT_DL, 0.75 * m_period,
                                    RT_FMT_DL, 0.75 * m_period,
                                    RT_FMT_DL);
                pRT->w_rt_pg_start(OMNI, 0, RT_RST_PG | RT_RST_FP, PG_BURST_NO_WAIT);
                usleep (10000);  //(3500);

                while (DTS_OK != (status = dts.dtsMeasureTPDMP(dtsMD)))
                   exc.prompt(dts.errorText(status));

                pRT->w_rt_pg_stop();

                m_RF_offset = m_slot_offset - dtsMD.average;

                if(!PhxUtils::isPhoenixSystem())
                   m_RF_offset += Rbd.delay(ch);

                l_logUtilChanRiseFall.reset();
                U32 utilRF_inc = 20000;

                l_logUtilChanRiseFall.log_chan(utilRF_inc, "Util Chan Rise/Fall Offset\t\t\t\t\t", 0, m_RF_offset);

                //Put back rising edge of utility
                setupUtilityChannel(RT_FMT_DH, m_period / 2 - DTS_REF_CHAN_OFFSET,
                                    RT_FMT_DL, 0.0,
                                    RT_FMT_DH, 0.75 * m_period,
                                    RT_FMT_DH, 0.75 * m_period,
                                    RT_FMT_DH);

                while (DTS_OK != (status = dts.dts_setMode
                                  (TPDPP, dts.UtilThreshold(), DTS_DESKEW_THRESHOLD)))
                   exc.prompt(dts.errorText(status));
            } //if first

            int tid = 0;

            Tdh[T1][j] = measureDrive(tid += id_inc, ch, TPDPP,  "Drive Skew\t\t\tDH\t\tT1", dts, Rbd);

            setup_fset (cd_vplist.get(), 0, RT_FMT_DL, RT_FMT_DH, RT_FMT_DL, RT_FMT_DL );
            Tdl[T1][j] = measureDrive(tid + fmt_inc, ch, TPDPM, "Drive Skew\t\t\tDL\t\tT1", dts, Rbd);

            setup_tset (cd_vplist.get(), 0, m_period, 0, m_period/2, 0.75*m_period, 0.75*m_period );
            setup_fset (cd_vplist.get(), 0, RT_FMT_DL, RT_FMT_DH, RT_FMT_DH, RT_FMT_DH );
            Tdh[T2][j] = measureDrive(tid += id_inc, ch, TPDPP, "Drive Skew\t\t\tDH\t\tT2", dts, Rbd);

            setup_fset (cd_vplist.get(), 0, RT_FMT_DH, RT_FMT_DL, RT_FMT_DL, RT_FMT_DL );
            Tdl[T2][j] = measureDrive(tid + fmt_inc, ch, TPDPM, "Drive Skew\t\t\tDL\t\tT2", dts, Rbd);

            setup_tset (cd_vplist.get(), 0, m_period, 0.75*m_period, 0.75*m_period, m_period/2, 0 );
            setup_fset (cd_vplist.get(), 0, RT_FMT_DH,  RT_FMT_DH, RT_FMT_DH, RT_FMT_DL );
            Tdh[T3][j] = measureDrive(tid += id_inc, ch, TPDPP, "Drive Skew\t\t\tDH\t\tT3", dts, Rbd);

            setup_fset (cd_vplist.get(), 0, RT_FMT_DL,  RT_FMT_DL, RT_FMT_DL, RT_FMT_DH );
            Tdl[T3][j] = measureDrive(tid + fmt_inc, ch, TPDPM, "Drive Skew\t\t\tDL\t\tT3", dts, Rbd);

            setup_tset (cd_vplist.get(), 0, m_period, 0.75*m_period, 0.75*m_period, 0, m_period/2 );
            setup_fset (cd_vplist.get(), 0, RT_FMT_DH,  RT_FMT_DH, RT_FMT_DL, RT_FMT_DH );
            Tdh[T4][j] = measureDrive(tid += id_inc, ch, TPDPP, "Drive Skew\t\t\tDH\t\tT4", dts, Rbd);

            setup_fset (cd_vplist.get(), 0, RT_FMT_DL,  RT_FMT_DL, RT_FMT_DH, RT_FMT_DL );
            Tdl[T4][j] = measureDrive(tid + fmt_inc, ch, TPDPM, "Drive Skew\t\t\tDL\t\tT4", dts, Rbd);
        } catch (CSCBadChannelException &e)
        {
            for (int k = T1; k <= T4; ++k)
                Tdl[k][j] = Tdh[k][j] = 120e-9;

            getDCInterface()->m_dlog->DLogFailMessage
                (DiagSupportLib::GetSlotNumber(), TR_NO_INT, getDCInterface()->m_dlog->getTestID(),
                 DiagSupportLib::GetExternalName(), "*** TMI Error ***");
            m_logEPAch.log_chan(0, e.getMessage().c_str(), ch, 999e-9);
            cerr << e.getMessage().c_str();
            cerr << e.getInternalMessage().c_str();
        }
        DriveLevels ( ch, vil);
    }  //Pin loop

    //Update limiter with drive data
    for (int j = 0; j < 4; ++j)
    {
        lim.add(*cd_vplist.get(), Tdl[j]);
        lim.add(*cd_vplist.get(), Tdh[j]);
    }
    // teDiagResult res =
    return m_logEPAch.result(m_logJitter.result(m_logUtilChan.result(l_logUtilChanRiseFall.result())));
}

void CSCDeskewValidation::ConstantDriveHardware (void)
{
    pRT->w_rt_asm_init(TRUE);
    //Build pattern string
    pRT->w_rt_asm_uram("    eset=0");
    pRT->w_rt_asm_uram("L1: eset=0");
    pRT->w_rt_asm_uram("    eset=0 goto L1");
    pRT->w_rt_asm_uram("    eset=0 stop");

    //Load pattern into URAM
    if (pRT->w_rt_asm_load(OMNI, 0)==-1)
    {
       GetAnswer("Uram assembler error",keDlgType_OK, keDC_OK) ;
       throw keTR_ABORTED;
    }

    setupUtilityChannel(RT_FMT_DH, m_period / 2 - DTS_REF_CHAN_OFFSET,
                        RT_FMT_DL, 0.0,
                        RT_FMT_DH, 0.75 * m_period,
                        RT_FMT_DH, 0.75 * m_period,
                        RT_FMT_DH);

    csc::UINT32 signalId = pDPIN96->getVPM()->getBoardAll();
    double range = PE_LEVEL_RANGE, vi = 0;

    pDPIN96->setVIL( signalId, range, vi );
    pDPIN96->setVIH( signalId, range, vi );
    pDPIN96->setVIHH( signalId, range, vi );
}
void CSCDeskewValidation::DriveLevels( U32 chan, double vih)
{
    double range = PE_LEVEL_RANGE;

    pDPIN96->setVIH ( chan, range, vih );
    pDPIN96->setVIHH( chan, range, vih );
}

double CSCDeskewValidation::measureDrive
    (int tid, U32 ch, DtsMode mode, const char *desc, CSCDts &dts, CSCRelayBoard &Rbd)
{
    struct dtsMeasurements dtsMD ;
    CSCPromptingThrower exc (this);

    DTS_STATUS status;

    // while (DTS_OK != (status= dts.dtsSetTriggerLevels( 0.5, 0.5 )))
    //     exc.promptChannel(dts.errorText(status));
#ifdef DTS_IS_PRESENT
    while (DTS_OK != (status = dts.dts_setMode
                      (mode, dts.UtilThreshold(), DTS_DESKEW_THRESHOLD)))
        exc.promptChannel(dts.errorText(status));
#endif //DTS_IS_PRESENT
    pRT->w_rt_pg_start(OMNI, 0, RT_RST_PG | RT_RST_FP, PG_BURST_NO_WAIT);
    usleep (10000);  //(3500);

    switch ( mode )
    {
    default :
    case TPDPP :
#ifdef DTS_IS_PRESENT
        while (DTS_OK != (status = dts.dtsMeasureTPDPP(dtsMD)))
            exc.promptChannel(dts.errorText(status));
#endif //DTS_IS_PRESENT
        break;
    case TPDPM :
#ifdef DTS_IS_PRESENT
        while (DTS_OK != (status = dts.dtsMeasureTPDPM(dtsMD)))
            exc.promptChannel(dts.errorText(status));
#endif //DTS_IS_PRESENT
        break;
	}
    pRT->w_rt_pg_stop();

    U32 modChan = ch % NUM_CH_D96;
    //SPR 141004 - modify measured value by combined relay board + finger board length
    double err = dtsMD.average - m_slot_offset;
    if(PhxUtils::isPhoenixSystem())
    {
       if(!m_Use_DriveTDR_Values)
       {
//          printf(">>>DEBUG CH%d - raw = %fpS, RBFB = %fpS to value\n", ch, err * 1e12, RBFB[modChan] * 1e12);
//          err -= RBFB[modChan];
          err -= (RBFB[modChan] - RBFB[0]);
       }
    }
    else
       err -= Rbd.delay(ch);

    int jit_inc = 100;

    m_logEPAch.log_chan (tid, desc, ch, err);
    m_logJitter.log_chan(tid + jit_inc, "Drive Jitter\t\t\t\t\t", ch, dtsMD.jitter);
    return err;
}

static const RtTgFmt dis = static_cast<RtTgFmt> (RT_FMT_DIS_EDGE);
static const double tedge = 400e-9;

//CSCDeskewValidation::Compare
//The current setup is a period of 800nS+1 LSB with a transition at 400nS (tedge).
//There is also a DH/DL @80nS but this only really matters for the first pulse
//as the pin will exit the test vector in the HI/LO state and be the same state
//into the next test vector.
//There is another transition at either 300nS or 380nS depending on
//which width (100nS or 20nS) we're testing.  These width values are stored
//in the vector 'vec'.  This vector is iterated over and is passed to the
//setup functions.
//
// The 100nS pulse for EH validation
//            +         +         +
//  --------/---------------------\         /----------------------------------------
//          |                     |         |
//          |                     |         |
//  --------/                     \---------/
//  0nS                                    400nS                                   Per
//
// The 100nS pulse for EL validation
//            +         +         +
//  --------\                     /---------\                                .
//          |                     |         |
//          |                     |         |
//  --------\---------------------/         \----------------------------------------
//  0nS                                    400nS                                   Per
teDiagResult CSCDeskewValidation::Compare
(const DrvTimes &Tdh, const DrvTimes &Tdl, CSCRelayBoard &Rbd,
 std::vector<compareMeasList> &vec, bool measCompWithUtil)
{
    ConstantCompareHardware(measCompWithUtil);
    m_logEPAch.reset();
    m_logOTAch.reset();
    m_logNarEPA.reset();
    m_logNarOTA.reset();
    m_logRawComp.reset();
//    std::vector<compareMeasList> vec;
    std::vector<compareMeasList>::iterator it;
    compareMeasList kpAdj(100e-9);  //Adjusted king-pin values
    int tid,
       id_incEPA = 1000,
       id_incOTA = 11000;

    m_firstCompPin = true;
    m_firstCompMeas = true;
    if (measCompWithUtil)
       vp_compEPA[0] = 0;
    else
       vp_compOTA[0] = 0;

    //Create instances of compareMeasList for our two compare pulse widths
//    vec.push_back(compareMeasList(100e-9));
//    vec.push_back(compareMeasList( 20e-9));

    if (!measCompWithUtil)
    {
       //Loop through all 6-pin groups
       for(U32 j = 0; j < RELAY_BOARD_NR_GROUPS; ++j)
       {
          U32 vpl[1 + NUM_CH_D96 / RELAY_BOARD_NR_GROUPS];

          tid = 0;
          Rbd.groupVpl(vpl, j, smc_vplist);  //Create list of 6 pin pairs
          copy (&vpl[1], &vpl[1 + *vpl], &vp_compOTA[1 + *vp_compOTA]);  //Copy things into new array
          *vp_compOTA += *vpl;

          //Do group of 6 pins
          if (*vpl)
          {
             Rbd.connectChanToChan(j);
             MicroSecDelay::wait (20000);

             //Loop through compare data vector
             for (it = vec.begin(); it != vec.end(); ++it)
                measureCompare(tid += id_incOTA, vpl, Tdh, Tdl, *it, Rbd, measCompWithUtil);
          }
          pRT->w_rt_ld_fset(vpl, 0, dis, dis, dis, dis);
          pRT->w_rt_ld_fset(vpl, 1, dis, dis, dis, dis);
       }
    }
    else
    {

       //Loop through all pins one at a time
       for(U32 j = 0; j < NUM_CH_D96; ++j)
       {
          U32 vpl[2] = {1, smc_vplist[j+1]};
//printf(">>>DEBUG - running compare verify on pin %d (raw pin %d)\n", vpl[1] % NUM_CH_D96, vpl[1]);
          tid = 0;

          vp_compEPA[0]++;  //increment pin counter
          vp_compEPA[j+1] = vpl[1];  //Copy current pin number into vp_comp

          if (*vpl)
          {
             if (DiagSupportLib::getFingerDashNum() == 0)
                Rbd.connectDriveDeskew(j);
             else
                Rbd.connectCompareDeskew(j);
             MicroSecDelay::wait (20000);

             it = vec.begin();  //Only do 100nS period
             measureCompare(tid += id_incEPA, vpl, Tdh, Tdl, *it, Rbd, measCompWithUtil);
          }

          pRT->w_rt_ld_fset(vpl, 0, dis, dis, dis, dis);
          pRT->w_rt_ld_fset(vpl, 1, dis, dis, dis, dis);
       }  //pin loop
    }

   return keCalDiagNone; // No longer looked at
}  //CSCDeskewValidation::Compare

teDiagResult CSCDeskewValidation::LogDriveEPA
    (const DrvTimes &Tdh, const DrvTimes &Tdl, RelativeLimiter &d_lim)
{

   double twk;

   //Find (max_val - min_val) / 2 of all drive edges
   twk = d_lim.tweak(MAX_DRIVE_SPREAD);

   int tid = 3000;

   //Log all drive edges after correcting them by the value 'twk'
   logAllDrive("Drive EPA\t\t\tDH\t\tT%d", tid,      smc_vplist, Tdh, twk, MAX_DRIVE_SPREAD);
   logAllDrive("Drive EPA\t\t\tDL\t\tT%d", tid + 10, smc_vplist, Tdl, twk, MAX_DRIVE_SPREAD);

   return keCalDiagNone; // No longer looked at
}

teDiagResult CSCDeskewValidation::LogCompareEPA(std::vector<compareMeasList> &vec)
{
   std::vector<compareMeasList>::iterator it = vec.begin();
   int tid = 3000;
   double
      twk_el, twk_eh,
      sp_wide = MAX_16M_WIDE_COMP_SPREAD,
      sp_narrow = MAX_16M_NARROW_COMP_SPREAD;

   if (m_32Meg)
      sp_wide = sp_narrow = MAX_32M_COMPARE_SPREAD;

//This iterator was used if we had more than one data
//set; we used to do both 100nS and 20nS pulse widths
//but I couldn't get the 20nS to work on DMDx.
//   for (it = vec.begin(); it != vec.end(); ++it)
   {
      it = vec.begin();
//       if (it != vec.begin())  //skip 20nS for now
//         continue;

      bool wide = it->m_wid > MAX_NARROW_PULSE;
      double spread = wide  ? sp_wide : sp_narrow;
      int
         htid = 20,
         ltid = 60,
         ov_inc = 100;

      if (wide || m_32Meg)
      {
         ltid = 40;
         twk_el = twk_eh = it->tweak_both(sp_narrow);
      }
      else
      {
         twk_eh = it->ml_eh.tweak(sp_narrow);
         twk_el = it->ml_el.tweak(spread);
      }

      tid += ov_inc;

      logAllCompareWidth
         ("Comparator EPA\t %.0f\t nSec Wide\t EH\t T%%d\tT%%d", it->m_wid,
          tid + htid, vp_compEPA, it->mv_eh, twk_eh, sp_narrow);
      logAllCompareWidth
         ("Comparator EPA\t %.0f\t nSec Wide\t EL \tT%%d \t T%%d", it->m_wid,
          tid + ltid, vp_compEPA, it->mv_el, twk_el, spread);
   }  //vector loop

   return keCalDiagNone; // No longer looked at
}  //LogCompareEPA

teDiagResult CSCDeskewValidation::LogOTA(std::vector<compareMeasList> &vec)
{
   std::vector<compareMeasList>::iterator it = vec.begin();
   RelativeLimiter l_lim;

   //Fill in data
   l_lim.eat(it->ml_eh);
   l_lim.eat(it->ml_el);

   int tid = 3200;
   int ov_inc = 100;

   tid += ov_inc;

   double twk = l_lim.tweak(MAX_OVERALL_SPREAD);
   it = vec.begin();  //Point iterator to first data set

   logAllCompare
      ("OTA\t\t\t EH\t T%d \tT%d",
       tid + 20, vp_compOTA, it->mv_eh, twk, MAX_OVERALL_SPREAD);
   logAllCompare
      ("OTA\t\t\t EL\t T%d \tT%d",
       tid + 40, vp_compOTA, it->mv_el, twk, MAX_OVERALL_SPREAD);

    return keCalDiagNone; // No longer looked at
}  //LogOTA

void CSCDeskewValidation::logAllDrive
    (const char *fmt, int tid, U32 *vpl, const DrvTimes &time, double tweak, double spread)
{
    double buf[NUM_CH_D96];
    char txt[100];

    for (int j = 0; j < 4; ++j)
    {
        sprintf (txt, fmt, j+1);
        copy (time[j], &time[j][*vpl], buf);
        logRelative(txt, tid++, vpl, buf, tweak, spread);
    }
}

void CSCDeskewValidation::logAllCompare
    (const char *fmt, int tid, U32 *vpl, CmpTimes &time, double tweak, double spread)
{
    double buf[NUM_CH_D96];
    char txt[100];

    for (int d = 0; d < 4; ++d)
        for (int e = 0; e <4; ++e)
            if (d != e)
            {
                sprintf (txt, fmt, d+1, e+1);
                copy(time[d][e].begin(), time[d][e].end(), buf);
                logRelative (txt, tid++, vpl, buf, tweak, spread);
            }
}
void CSCDeskewValidation::logAllCompareWidth
    (const char *fmt, double wid, int tid, U32 *vpl, CmpTimes &time, double tweak, double spread)
{
    char txt[100];

    sprintf (txt, fmt, wid * 1e9);
    logAllCompare(txt, tid, vpl, time, tweak, spread);
}
void CSCDeskewValidation::logRelative
    (const char *name, int tid, U32 *vpl, double *buf, double tweak, double spread)
{
    CSCLimitCheckingLogger log(this, -spread/2, spread/2, const_cast<char *> ("GSec"));

    transform (buf, &buf[*vpl], buf, bind1st(plus<double>(), -tweak));
    log.log(tid, name, vpl, buf);
}

//==================================================================
//Define search class to be used for compare searches

class DskValSearch : public CSCRT_SearchBase
{
    RtTgEdge m_cmp;
    virtual void Callback (csc::UINT32 *fails);
public:
    DskValSearch (CSCKalosRT *pRT, U32 *vpl, RtTgEdge cmp);
    virtual ~DskValSearch (void);
};
DskValSearch::DskValSearch (CSCKalosRT *pRT, U32 *vpl, RtTgEdge cmp)
: CSCRT_SearchBase(pRT, false, RT_BINARY, vpl)
{
    rule = SRCH_RULE;
    lo_limit =  -5e-9;
    hi_limit =  35e-9;
    lsb = 10e-9/512;
    fail_val = 500e-6;
    m_cmp = cmp;
}
DskValSearch::~DskValSearch(void)
{
}

//Callback function used by lower-level search
//NOTE: vplist is local to the search class
void DskValSearch::Callback (csc::UINT32 *fails)
{
    REAL *time = search_val;  //This var is in the base class SEARCH
    int eset = 1;
    for (U32 j = 1; j <= *vplist; ++j, ++time, eset = 1 - eset)
        if (*time != fail_val)
        {
           if (l_MeasCompWithUtil)
              eset = 0;

            U32
                vpl[] = {1, vplist[j]},
                //SEC is a macro to convert the tedge time to pS + 0.5LSB
                //and cast it to int
                //define SEC(x)       ((TVAL)((x)*1e12+.5))
                val = SEC(*time + tedge);
            switch ( m_cmp )
            {
            case T1:
                m_pRT->w_rt_tg_set_t1(vpl, eset, &val);
                break;
            case T2:
                m_pRT->w_rt_tg_set_t2(vpl, eset, &val);
                break;
            case T3:
                m_pRT->w_rt_tg_set_t3(vpl, eset, &val);
                break;
            case T4:
                m_pRT->w_rt_tg_set_t4(vpl, eset, &val);
                break;
            }
        }

        //run pattern and get number of fails for all pins
    m_pRT->w_rt_pg_start(OMNI, 0, RT_RST_PG | RT_RST_FP, 0);
    m_pRT->w_rt_tg_get_a_fcnt(vplist, fails);
}

//==================================================================

//CSCDeskewValidation::measureCompare
//For this function:
// vpl contains the list of pins to search, vpl[0] is the number of pins
// Tdh and Tdl contain the drive skew measurements
// meas is the container for compare skew results
// Rrb is the relay board object
void CSCDeskewValidation::measureCompare
    (int tid, U32 *vpl, const DrvTimes &Tdh, const DrvTimes &Tdl,
     compareMeasList &meas, CSCRelayBoard &Rbd, bool measCompWithUtil)
{
   const RtTgEdge ed[] = {T1, T2, T3, T4};
   const int vp_sz = 1 + NUM_CH_D96 / (2 * RELAY_BOARD_NR_GROUPS);  //4
   const int bf_sz = NUM_CH_D96 / RELAY_BOARD_NR_GROUPS;            //6

   U32 lo_vp[vp_sz], hi_vp[vp_sz];  //lo, hi pins to measure
   REAL buf[bf_sz];  //measurement store

   for ( int i = 0; i < bf_sz; i++ )
	   buf[i] = 0.0;

   if (measCompWithUtil)
   {
      *lo_vp = -1;  //Special to tell compareCycle to not load drive
      *hi_vp = 1;
      lo_vp[1] = -1;
      hi_vp[1] = vpl[1];
   }
   else
   {
      //As there is 3 pins each in the lo and hi pin groups
      //set first value of lo/hi pin list to number of pins/2
      *lo_vp = *hi_vp = *vpl/2;

      //Fill in lo/hi pin lists - these are passed onto the
      //setup function compareCycle
      for (int j = 1; j < vp_sz; ++j)
      {
         lo_vp[j] = vpl[2*j -1];  //i.e. vpl[1,3,5]
         hi_vp[j] = vpl[2*j];     //i.e. vpl[2,4,6]
      }
   }

   //test ID increments
   int id_inc1 = 100;
   int id_inc2 = 10;

    //Loop over all drive and expect markers
    for (int d = 0; d < 4; ++d)
        for (int e = 0; e <4; ++e)
            if (d != e)
            {
                DskValSearch srch(pRT, vpl, ed[e]);  //Create search object
                int
                    lid = tid + d * 10 + e + 11,
                    id_inc = 200;

                if (!measCompWithUtil)
                {
                   //This section will measure pins with each other, i.e. 0 drives 16
                   //then 16 drives 0, 1 drives 17, etc.

                   //Set up edge set 0 for low pins driving high pins
                   compareCycle
                      (lo_vp,      //drive pins
                       hi_vp,      //expect pins
                       0,          //eset
                       m_period,   //Period
                       ed[d],      //drive marker
                       ed[e],      //expect marker
                       RT_FMT_EH,    //expect format
                       RT_FMT_DL,    //drive format 1
                       RT_FMT_DH,    //drive format 2
                       meas.m_wid,   //pulse width
                       false);

                   //Set up edge set 1 for high pins driving low pins
                   compareCycle
                      (hi_vp, lo_vp, 1, m_period,    ed[d], ed[e],
                       RT_FMT_EH, RT_FMT_DL, RT_FMT_DH, meas.m_wid, false);

                   //                 vol         voh
                   CompareLevels(vpl, VOL_OUTWAY, V_SWING/2);

                   srch.Go(buf);  //Execute search - buf contains the results

                   logCompare
                      (lid, vpl, buf, Tdh[d], meas.ml_eh, meas.mv_eh[d][e],// meas.meh_ota, meas.meh_epa[e],
                       "EH", d, e, meas.m_wid, false, Rbd, measCompWithUtil);

                   compareCycle
                      (lo_vp, hi_vp, 0, m_period, ed[d], ed[e],
                       RT_FMT_EL, RT_FMT_DH, RT_FMT_DL, meas.m_wid, false);
                   compareCycle
                      (hi_vp, lo_vp, 1, m_period,    ed[d], ed[e],
                       RT_FMT_EL, RT_FMT_DH, RT_FMT_DL, meas.m_wid, false);
                   CompareLevels(vpl, V_SWING/2, VOH_OUTWAY);

                   srch.Go(buf);  //Execute search

                   logCompare
                      (lid + id_inc, vpl, buf, Tdl[d], meas.ml_el, meas.mv_el[d][e],// meas.mel_ota, meas.mel_epa[e],
                       "EL", d, e, meas.m_wid, meas.m_wid < MAX_NARROW_PULSE, Rbd, measCompWithUtil);
                }  //if !measCompWithUtil
                else
                {
                   //Measure compare skew using 'king-pin' driver from relay board

                   //Set up utility channel to drive high pulse and set up
                   //pin channel to measure with high compare
                   compareCycle
                      (lo_vp,      //drive pins
                       hi_vp,      //expect pins
                       0,          //eset
                       m_period,   //Period
                       ed[d],      //drive marker
                       ed[e],      //expect marker
                       RT_FMT_EH,    //expect format
                       RT_FMT_DL,    //drive format 1
                       RT_FMT_DH,    //drive format 2
                       meas.m_wid,   //pulse width
                       true);

                   //Search for pulse high and low levels
                   double vLow(0.0), vHigh(0.0), vMid(0.0);

                   if ((d == 0) && (e == 1))
                   {
                      vLow = 0.0;
                      vHigh = 0.0;
                      vMid = 0.0;
                      double cVal = 0.0;
                      double incVal = 0.1;
                      UINT fails, *fptr = &fails;
                      bool searchDone = false;
                      bool transFound = false;

                      //Set EXPECT timing to mid-pulse HIGH
                      cd_tset_pick (hi_vp, 0, m_period, ed[d], ed[e], 0,     600e-9,   0,    0);

                      while (!searchDone)
                      {
                         for (int cnt = 0; cnt < 32; cnt++)
                         {
                            CompareLevels(hi_vp, VOL_OUTWAY,  cVal);

                            pRT->w_rt_pg_start(OMNI, 0, RT_RST_PG | RT_RST_FP, 0);
                            pRT->w_rt_tg_get_a_fcnt(hi_vp, fptr);
//                            printf("Fails = %d\n\n", fails);
                            if (fails > 128)
                            {
                               cVal -= incVal;
                               incVal /= 2;
                               cnt = 32;  //break out of loop
                               transFound = true;
                            }
                            else
                               cVal += incVal;
                         }

                         if ((incVal < 0.002) || !transFound)
                         {
                            if (transFound)
                            {
                               vHigh = cVal - incVal;   //back up one tick
//                               printf("Channel %d found high level at %fV, incVal = %f\n", hi_vp[1], vHigh, incVal);
                            }
                            else
                            {
                               signed int locChan = hi_vp[1] % NUM_CH_D96;
                               m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), locChan, 0, DiagSupportLib::GetExternalName(), "NO TRANSITION FOUND FOR VOH");
                            }

                            searchDone = true;
                         }
                      }

                      //Search for low level
                      cVal = 0.6;
                      incVal = 0.1;
                      searchDone = false;
                      transFound = false;

                      //Set up utility channel to drive low pulse and set up
                      //pin channel to measure with low compare
                      compareCycle
                         (lo_vp, hi_vp, 0, m_period, ed[d], ed[e],
                          RT_FMT_EL, RT_FMT_DH, RT_FMT_DL, meas.m_wid, true);

                      //Set EXPECT timing to mid-pulse LOW
                      cd_tset_pick (hi_vp, 0, m_period, ed[d], ed[e], 0,     600e-9,   0,    0);

                      //Search for pulse low level
                      while (!searchDone)
                      {
//                         printf("incVal = %f\n", incVal);

                         for (int cnt = 0; cnt < 32; cnt++)
                         {
                            CompareLevels(hi_vp, cVal, VOH_OUTWAY);
//                            printf("Checking pin at %fV\n", cVal);

                            pRT->w_rt_pg_start(OMNI, 0, RT_RST_PG | RT_RST_FP, 0);
                            pRT->w_rt_tg_get_a_fcnt(hi_vp, fptr);
//                            printf("Fails = %d\n\n", fails);
                            if (fails > 128)
                            {
                               cVal += incVal;
                               incVal /= 2;
                               cnt = 32;  //break out of loop
                               transFound = true;
                            }
                            else
                               cVal -= incVal;
                         }

                         if ((incVal < 0.002) || !transFound)
                         {
                            if (transFound)
                            {
                               vLow = cVal + incVal;  //back up one tick
//                               printf("Channel %d found low level at %fV, incVal = %fV\n", hi_vp[1], vLow, incVal);
                            }
                            else
                            {
                               signed int locChan = hi_vp[1] % NUM_CH_D96;
                               m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), locChan, 0, DiagSupportLib::GetExternalName(), "NO TRANSITION FOUND FOR VOL");
                            }

                            searchDone = true;
                         }
                      }


                      //Return timing to previous EH
                      compareCycle(lo_vp, hi_vp,
                                   0, m_period,
                                   ed[d], ed[e],
                                   RT_FMT_EH, RT_FMT_DL, RT_FMT_DH,
                                   meas.m_wid,

                                   true);

                      vMid = (vHigh + vLow) / 2;  //Calculate true mid-point

                      //SPR 145150
                      //It was found that we need an extra offset on the compare level
                      //to account for differences between what the SIA sees and what
                      //the actual pin comparator sees.  This helps align EH and EL.
                      vMid += 50e-3;

//                      printf("Channel %d adjusted VMID= %fV\n", hi_vp[1], vMid);
                   }

                   //Our utility channel is approx. 1.2V -> 2.0V swing into DPIN96 pin terminated @ 1.5V
                   //or 0.4V->1.2V for terminated @ 0V.  The above levels searches
                   //attempt to center the compare value.
                   //
                   //                 vol         voh
                   CompareLevels(vpl, VOL_OUTWAY,  vMid);

                   srch.Go(buf);  //Execute search - buf contains the results

                   U32 brdChan = vpl[1] % NUM_CH_D96;
                   buf[0] -= (RBFB[brdChan] - RBFB[0]);  //Subtract difference between base length and current channel length

                   logCompare
                      (lid, vpl, buf, Tdh[d], meas.ml_eh, meas.mv_eh[d][e],
                       "EH", d, e, meas.m_wid, false, Rbd, measCompWithUtil);

                   //Set up utility channel to drive low pulse and set up
                   //pin channel to measure with low compare
                   compareCycle
                      (lo_vp, hi_vp, 0, m_period, ed[d], ed[e],
                       RT_FMT_EL, RT_FMT_DH, RT_FMT_DL, meas.m_wid, true);


                   //Our utility channel is approx. 1.2V -> 2.0V swing into DPIN96 pin terminated @ 1.5V
                   //or 0.4V->1.2V for terminated @ 0V.  The above levels searches
                   //attempt to center the compare value.
                   //
                   //                 vol         voh
                   CompareLevels(vpl, vMid, VOH_OUTWAY);

                   srch.Go(buf);  //Execute search

                   buf[0] -= (RBFB[brdChan] - RBFB[0]);  //Subtract difference between base length and current channel length
                   buf[0] -= m_RF_offset;  //subtract out R/F offset of utility channel as measured by the SIA

                   logCompare
                      (lid + id_inc, vpl, buf, Tdl[d], meas.ml_el, meas.mv_el[d][e],// meas.mel_ota, meas.mel_epa[e],
                       "EL", d, e, meas.m_wid, meas.m_wid < MAX_NARROW_PULSE, Rbd, measCompWithUtil);
                }  //Use king-pin approach for compare verify
            }  //if d != e
}

void CSCDeskewValidation::compareCycle
    (U32 *drv_vp, U32 *exp_vp, int eset, double per, RtTgEdge Td, RtTgEdge Te,
     RtTgFmt exp, RtTgFmt psv, RtTgFmt drv, double wid, bool measCompWithUtil)
{
   //Load drive markers if we're not using measCompWithUtil, i.e. king-pin
   if (!measCompWithUtil)
   {
      //Set up drive pins
                  //        edge  per  Dr  Ex  Mkr
                  //pins    set        mkr mkr time
      cd_tset_pick (drv_vp, eset, per, Td, Te, tedge,   0, tedge - wid,  80e-9);

                  //        edge       Dr  Ex  Mkr
                  //pins    set        Fmt Fmt Fmt
      cd_fset_pick (drv_vp, eset,      Td, Te, drv,   dis, psv,          drv);
   }

   //Set up expect pins
   cd_tset_pick (exp_vp, eset, per, Td, Te, 0,     0,   0,    0);
   cd_fset_pick (exp_vp, eset,      Td, Te, dis,   exp, dis,  RT_FMT_DZ);  //Drive to VTT??

   //If king-pin, set up the utility channel
   if (measCompWithUtil)
   {
      if (exp == RT_FMT_EH)
         setupUtilityChannel(RT_FMT_DH, tedge,
                             dis, 0,
                             RT_FMT_DL, 0.0,  //tedge - wid,
//                             RT_FMT_DH, 80e-9,
                             dis, 0,
                             RT_FMT_DH);
      else
         setupUtilityChannel(RT_FMT_DL, tedge,
                             dis, 0,
                             RT_FMT_DH, 0.0,
//                             RT_FMT_DL, 80e-9,  //tedge - wid,
                             dis, 0,
                             RT_FMT_DL);
    }  //if measCompWithUtil
}
void CSCDeskewValidation::ConstantCompareHardware (bool measCompWithUtil)
{
   pRT->w_rt_asm_init(TRUE);  //Init URAM

   //Create and load pattern for compare deskew validation
   if (measCompWithUtil)
   {
      //__FIX_ME__  need to make this a one vector pattern
      pRT->w_rt_asm_uram ("loop: eset=0 fca_en");
      pRT->w_rt_asm_uram (" eset=0 goto loop if [!LC0]");  //no fca_en - causes issues with search
   }
   else
   {
      pRT->w_rt_asm_uram ("loop: eset=0 fca_en");
      pRT->w_rt_asm_uram (" eset=1 fca_en goto loop if [!LC0]");

   }
   pRT->w_rt_asm_uram (" stop");
   pRT->w_rt_asm_load(OMNI, 0);

   //Load pattern length
   pRT->w_rt_pg_set_loop_ctr(OMNI, RT_LC0, SRCH_RULE * 2);

   U32 allPins = pDPIN96->getVPM()->getBoardAll();

   pRT->w_rt_ld_fset(cd_vplist.get(), 0, dis, dis, dis, dis);  //Disable all markers
   pRT->w_rt_ld_fset(cd_vplist.get(), 1, dis, dis, dis, dis);

   if (measCompWithUtil)
   {
      //If we're using a 'king-pin' (in this case it is really the
      //first utility channel on the OMNI) to drive each pin for
      //compare verify we need to terminate the signal on the
      //the pin being measured to the proper level.
      //
      //There was an issue with the -00 finger card that required
      //the routing of the reference MUX output of the MainStreet
      //board to be connected back into the signal MUX of the relay
      //paddle card.  The output driver on MainStreet is designed,
      //according to a schematic comment, to 'drive 50 ohms to ground'
      //i.e. a scope input.  Therefore we terminate the signal on
      //the pins being tested to 0V using the pin drivers.
      //
      //The -01 finger card restored the normal path of the utility
      //channel so we can now route the utility channel through a relay
      //on the relay paddle board directly back into the signal MUX.
      //For this path we are driving pins directly with the utility
      //channel buffer output which requires a different termination
      //voltage.
      if (fingerCardRev == 0)
         //Terminate king-pin to 0V if using -00 finger card
         pDPIN96->setVIHH(allPins, PE_LEVEL_RANGE, 0);
      else
         //Terminate king-pin to 1.5V if using -01 finger card
         pDPIN96->setVIHH(allPins, PE_LEVEL_RANGE, 1.5);
   }
   else
      pDPIN96->setVIHH(allPins, PE_LEVEL_RANGE, V_SWING / 2);
   pDPIN96->setVOH (allPins, PE_LEVEL_RANGE, V_SWING / 2);
   pDPIN96->setVOL (allPins, PE_LEVEL_RANGE, V_SWING / 2);
   pDPIN96->setVIH (allPins, PE_LEVEL_RANGE, V_SWING);
   pDPIN96->setVIL (allPins, PE_LEVEL_RANGE, 0);
   pDPIN96->setDriveModeVIHH(allPins);
}
void CSCDeskewValidation::CompareLevels (U32 *vpl, double vol, double voh)
{
    if (m_singleActive)
        for (U32 j = 1; j <= *vpl; ++j)
        {
            pDPIN96->setVOH (vpl[j], PE_LEVEL_RANGE, voh);
            pDPIN96->setVOL (vpl[j], PE_LEVEL_RANGE, vol);
        }
    usleep (5000);  //5mS delay
}
void CSCDeskewValidation::logCompare
    (int tid, U32 *vpl,
     double *buf,            //Measured values
     const double *d_times,  //Measured drive offsets
     RelativeLimiter &lim,   //
     vector<float> &vec,     //
     const char *desc,  //What we are measuring
     int drv,     //Drive mkr
     int cmp,     //Expect mkr
     double wid,  //Pulse width
     bool narrow, //Narrow pulse
     CSCRelayBoard &Rbd,  //Relay board object - for trace delays
     bool measCompWithUtil)
{
    double *ptr = buf;
    std::stringstream os;
    char text[100];
    U32 j;

    if (narrow)
        tid += 200;

    sprintf(text, "\t%.1f\tnSec Wide\t%s\tT%d\tT%d", wid * 1e9, desc, drv+1, cmp+1);

    //Adjust value by relay board trace delay (if enabled)
    for (j = 1; j <= *vpl; ++j)
       *ptr++ -= Rbd.C2Cdelay(vpl[j]);

    if (measCompWithUtil)
    {
       //log raw values
        os << "Compare Skew" << text;
       //If king-pin, log raw values with different limits
       m_logRawComp.log(tid, os, vpl, buf);
    }
    else
    {
       //Standard operation for DMD
       os << "Chan OTA" << text;
       if (narrow)
          m_logNarOTA.log(tid, os, vpl, buf);
       else
          m_logOTAch.log(tid, os, vpl, buf);
    }

    ptr = buf;  //set pointer to beginning of buf

    if (!measCompWithUtil)
    {
       //Compensate the compare measurement with the
       //measured drive skew of the driving pin
       for (j = 1; j <= *vpl; ++j, ++ptr)
          *ptr = d_times[CSCRelayBoard::otherEnd(vpl[j])% NUM_CH_D96] - *ptr;

       if(!PhxUtils::isPhoenixSystem())
       {
          //mimic what DMD ITE used to do
          os.str("");
          os << "EPA skew" << text;
          if (narrow)
             m_logNarEPA.log(tid, os, vpl, buf);
          else
             m_logEPAch.log(tid, os, vpl, buf);
       }

       //Copy data from buf back into vec.  At this point 'ptr' points to the last data
       //    ST   SP   destination
       copy (buf, ptr, back_inserter (vec));

       //Add in values for all pins in the group to the data set
       lim.add(*vpl, buf);
    }
    else  //Using king-pin
    {
       ptr++;  //increment ptr to end of buffer

       //Copy data from buf back into vec
       //    ST   SP   destination
       copy (buf, ptr, back_inserter (vec));

       //Add in values for the pin group to the data set
       lim.add(buf[0]);
    }
}

CSCDeskewValidation::compareMeasList::compareMeasList (double wid)
{
    m_wid = wid;
}
CSCDeskewValidation::compareMeasList::~compareMeasList (void)
{
}
double CSCDeskewValidation::compareMeasList::tweak_both(double spread)
{
    RelativeLimiter lim;

    //combine EH and EL measurements
    lim.eat(ml_el);
    lim.eat(ml_eh);

    //Find (max_val - min_val) / 2 of all compare edges
    return lim.tweak (spread);
}
void CSCDeskewValidation::UpdateCharParams()
{
    CSCDynamicFormatLogic::UpdateCharParams();

    int n;
    if (DiagSupportLib::GetCharParameter("LogAllSpreads", n ))
        m_logAll = n == 1;
    else
        m_logAll = false;

    if (DiagSupportLib::GetCharParameter("TDR_Relays", n ))
        m_tdrRelays = n == 1;
    else
        m_tdrRelays = false;

    if (DiagSupportLib::GetCharParameter("Use_DriveTDR_Values", n ))
        m_Use_DriveTDR_Values = n == 1;
    else
       m_Use_DriveTDR_Values = false;

    if (DiagSupportLib::GetCharParameter("Meas_Drive_Skew", n ))
       m_Meas_Drive_Skew = n == 1;
    else
       m_Meas_Drive_Skew = false;

    if (DiagSupportLib::GetCharParameter("Meas_Comp_Skew", n ))
        m_Meas_Comp_Skew = n == 1;
    else
       m_Meas_Comp_Skew = false;

    m_32Meg = !pDPIN96->is16MegType();
}

void CSCDeskewValidation::getParams( void)
{
    CSCDynamicFormatLogic::getParams();
}

teDiagResult CSCDeskewValidation::TimeSequence (void)
{

    teDiagResult result = keCalDiagPass;
    CSCSDPIN96Nvm *pNvm = pDPIN96->getNvm();
    stringstream os;

    //Check EEPROM expect cal data for validity
    DeskewCompareStruct cmp;
    pNvm->getDeskewExpectCalData (cmp);
    time_t tcmp = calValueOk (result, cmp.ehs, 0, "Comparator", os);
    bool ok = keCalDiagPass == result;

    //Check EEPROM vernier cal data for validity
    VernierCalStruct vern;
    pNvm->getVernPicoNanoCalData(vern);
    time_t tvern = calValueOk(result, vern, 0, "Vernier", os);

    if (ok)
    {
        ok = false;
        if (cmp.ehs.getFinal())
        {
            time_t tpre = cmp.ehs.getPrelimTime();
            if (tpre < tvern)
                os << "Comparator calibration is out of date\n";
            else if (tcmp < tpre)
                os << "Drive to compare offset calibration was before comparator calibration\n";
            else
                ok = true;
        }
        else
        {
            if (tcmp < tvern)
                os << "Comparator calibration is out of date\n";
            os << "Drive to compare offset calibration needs to be done\n";
        }
        if (! ok)
            result = keCalDiagFail;
    }

    DeskewDriveStruct drv;
    pNvm->getDeskewDriveCalData(drv);
    calValueOk (result, drv.drvhs, tvern, "Driver", os);
    if (result != keCalDiagPass)
    {
//        ReportMsrmntResult(keTR_FAILED);
        // teDcAnswer ans = GetAnswer(os.str().c_str(), keDlgType_OKCANCEL, keDC_OK);
        // if (keDC_CANCEL == ans)
        //     throw keTR_ABORTED;
        getDCInterface()->m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), 0, 0, DiagSupportLib::GetExternalName(), "*** TMI Error ***");
    }
    return result;
}

void CSCDeskewValidation::setupUtilityChannel(RtTgFmt T1Fmt, double T1Time,
                                              RtTgFmt T2Fmt, double T2Time,
                                              RtTgFmt T3Fmt, double T3Time,
                                              RtTgFmt T4Fmt, double T4Time,
                                              RtTgFmt preCond)
{

   U32 vpUtil[] = {1, m_uchan};

   setup_fset( vpUtil, 0,
               T1Fmt, T2Fmt,
               T3Fmt, T4Fmt);
   setup_tset( vpUtil, 0, m_period,
               T1Time, T2Time,
               T3Time, T4Time);

   switch(preCond)
   {
      case RT_FMT_DH:
      {
         //pre-condition utility channel HI
         RtTgFrcDD dd_list[1]={RT_TG_FRC_DD_HI};
         RtTgFrcHIZ hiz_list[1]={RT_TG_FRC_HIZ_HI};
         pRT->w_rt_tg_set_pe_driver_state(vpUtil, dd_list, hiz_list);
      }
      break;
      case RT_FMT_DL:
      {
         //pre-condition utility channel LO
         RtTgFrcDD dd_list[1]={RT_TG_FRC_DD_HI};
         RtTgFrcHIZ hiz_list[1]={RT_TG_FRC_HIZ_HI};
         pRT->w_rt_tg_set_pe_driver_state(vpUtil, dd_list, hiz_list);
      }
      break;
   }

}
