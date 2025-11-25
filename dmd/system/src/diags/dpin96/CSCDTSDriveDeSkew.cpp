// 
// CSCDTSDriveDeskew.cpp
// Kurt R. Bunce
// April ?? 2008
// 
// Code Using the Wavecrest DTS to calibrate the driver timing of the Dpin96
// 
#include <math.h>
#include "CSCDTSDriveDeSkew.h"
#include "CSCAbortTestException.h"
#define SPE_CONTROLLER_REV2
#include "cd_pg.h"
#include "CSCDpin96Exceptions.h"
//Unomment the following line id DTS is present
#define DTS_IS_PRESENT

//<SPR_128261>
// added this undef for resolving redifinition conflict error: "H" redefined 
// /vobs/source/include/user/UnitModifier.h:76:1:
// /vobs/dmd/system/include/services/CSCRT_DPIN96TimingGeneratorRT.h:62:1
#ifdef H
  #undef H
#endif

#include "TestIDRegistry_chk.h"

#define DTS_DSK_PTOP 2.0
//------------------------------------------------------------------------------
//
using namespace CSC::Diag;
using namespace Dpin96 ;
using LTXC::Cosmos::MicroSecDelay;

static double Period = 800.025e-9;

//------------------------------------------------------------------------------
//
CSCDTSDriveDeSkew::CSCDTSDriveDeSkew  ( )
: m_logJitter(this, 0, 200e-12, const_cast<char *> ("pSec"))
{

    m_pDts = new CSCDts();

}

CSCDTSDriveDeSkew::~CSCDTSDriveDeSkew ( )
{
    delete m_pDts;
}

void CSCDTSDriveDeSkew::UpdateCharParameter()
{
	CSCDynamicFormatLogic::UpdateCharParams();
    if (!DiagSupportLib::GetCharParameter("period", m_Period)){
		m_Period = 0;
	}
}
int
CSCDTSDriveDeSkew::setUpUram(void)
{
    pRT->w_rt_asm_init(TRUE);
    pRT->w_rt_asm_uram("    eset=0");
    pRT->w_rt_asm_uram("L1: eset=0");
    pRT->w_rt_asm_uram("    eset=0 goto L1");
    pRT->w_rt_asm_uram("    eset=0 stop");
   if (pRT->w_rt_asm_load(OMNI, 0)==-1)  // -1 ERROR
   {
       my_printf ("Uram assembler error");
       return -1; //ERROR
   }
   return OK; 
}


#define DIS_EDGE ((RtTgFmt)0x40)

bool
CSCDTSDriveDeSkew::deskew_drive()
{

    // unsigned  int signalNumber = 0;
    double vih = V_SWING;
    double vil = 0.0;
    stringstream  sout;
    // bool fail = false;
    CSCRelayBoard Rbd(getDibuCbits(), pDPIN96);
    U32 ch;

    if (keDC_CANCEL==Rbd.promptPresent(this, keDlgType_OKCANCEL))
        return false;
    DTS_STATUS stat;
#ifdef DTS_IS_PRESENT	
	while (DTS_OK != (stat = dtsInitWideDsk(512, 0.25*DTS_DSK_PTOP )))
    {
        CSCPromptingThrower exc (this);
        exc.prompt(CSCDts::errorText(stat));
    }
#endif //DTS_IS_PRESENT
    //GetAnswer("Make sure DTS is powered on, P0_SCOPETP1 is connected to DTS CH1 and, MUX OUT of Relay LOAD BOARD is connected to DTS CH2",keDlgType_OK, keDC_OK) ;
    // if ( dtsInitWideDsk(512, 0.25*DTS_DSK_PTOP ) ){ //512 measurements, trigger at .5V
	//     sprintf(msg, "DTS Failed to initialize" );
	//     GetAnswer(msg,keDlgType_OK, keDC_OK) ;
    // }
    // selectUtilityChnlToTestPoint ( Util_Ch0, 0 );
    // selectUtilityChnlToTestPoint ( Util_Ch0, 1 );
    setUpUram(  );	  
    utilSetTandF();
    levelsInit (vil );
    m_logJitter.reset();

    DeskewDriveStruct cal;
    CSCSDPIN96Nvm *pNvm = pDPIN96->getNvm();
    CSCLimitCheckingLogger 
        logCVal (this, -18e-9, 38e-9, const_cast<char *> ("nSec")), 
        logChZero(this, -300e-12, 300e-12, const_cast<char *> ("pSec"));
    pNvm->getDeskewDriveCalData(cal);
    OneTimingEdgeTypeAcCalValuesWithName
        &drvh = cal.drvhs.getDrvH(),
        &drvl = cal.drvls.getDrvL(),
        &drvz = cal.drvzs.getDrvZ();

    double 
        sum = 0, base;
    teDiagResult result = keCalDiagPass;

    for ( U32 j = 1; j <= *cd_vplist; ++j)
        {
        ch = cd_vplist.get()[j];

        U32 ix = ch % NUM_CH_D96;
        // double prop_del = Rbd.delay(ch);

    	// pDPIN96->loadPateDataByPin(signalNumber, A_PE_DRV_CNTL, PATE_DR_MODE_1_1);
    	setLevels ( ch, vih, vil );
        Rbd.connectDriveDeskew(ch);
    	MicroSecDelay::wait(10000);

        try
        {
            setup_tset (cd_vplist.get(), 0, Period, Period/2, 0, 0.75*Period, 0.75*Period );
            setup_fset (cd_vplist.get(), 0, RT_FMT_DH, RT_FMT_DL, RT_FMT_DH, RT_FMT_DH );
			getDCInterface()->m_dlog->setTestID(0);
            base = measure(ch, T1, RT_FMT_DH, TPDPP, "Drive\t\t\tDH\tT1", logCVal, Rbd);
            cal.drvhs.getDrvH().calValues[ix][0] = static_cast<unsigned int> (base * 1e12);
			getDCInterface()->m_dlog->setTestID(2);
            sum += measure(ch, T1, RT_FMT_DH, TPDPP, "Offset\t\t\tDH\tT1", logChZero, Rbd, base) - base;
            setup_fset (cd_vplist.get(), 0, RT_FMT_DL, RT_FMT_DH, RT_FMT_DL, RT_FMT_DL );
			getDCInterface()->m_dlog->setTestID(4);
            cal.drvls.getDrvL().calValues[ix][0] = static_cast<unsigned int>
                (measure(ch, T1, RT_FMT_DL, TPDPM, "Drive\t\t\tDL\tT1", logCVal, Rbd) * 1e12);
            setup_fset (cd_vplist.get(), 0, RT_FMT_DZ, RT_FMT_DL, RT_FMT_DZ, RT_FMT_DZ );
			getDCInterface()->m_dlog->setTestID(6);
            cal.drvzs.getDrvZ().calValues[ix][0] = static_cast<unsigned int>
                (measure_DZ(ch, T1, "Drive\t\t\tDZ\tT1", logCVal, Rbd) * 1e12);

            setup_tset (cd_vplist.get(), 0, Period, 0, Period/2, 0.75*Period, 0.75*Period );
            setup_fset (cd_vplist.get(), 0, RT_FMT_DL, RT_FMT_DH, RT_FMT_DH, RT_FMT_DH );
			getDCInterface()->m_dlog->setTestID(8);
            cal.drvhs.getDrvH().calValues[ix][1] = static_cast<unsigned int>
                (measure(ch, T2, RT_FMT_DH, TPDPP, "Drive\t\t\tDH\tT2", logCVal, Rbd) * 1e12);
            setup_fset (cd_vplist.get(), 0, RT_FMT_DH, RT_FMT_DL, RT_FMT_DL, RT_FMT_DL );
			getDCInterface()->m_dlog->setTestID(10);
            cal.drvls.getDrvL().calValues[ix][1] = static_cast<unsigned int>
                (measure(ch, T2, RT_FMT_DL, TPDPM, "Drive\t\t\tDL\tT2", logCVal, Rbd) * 1e12);
            setup_fset (cd_vplist.get(), 0, RT_FMT_DL, RT_FMT_DZ, RT_FMT_DZ, RT_FMT_DZ );
			getDCInterface()->m_dlog->setTestID(12);
            cal.drvzs.getDrvZ().calValues[ix][1] = static_cast<unsigned int>
                (measure_DZ(ch, T2, "Drive\t\t\tDZ\tT2", logCVal, Rbd) * 1e12);

            setup_tset (cd_vplist.get(), 0, Period, 0.75*Period, 0.75*Period, Period/2, 0 );
            setup_fset (cd_vplist.get(), 0, RT_FMT_DH,  RT_FMT_DH, RT_FMT_DH, RT_FMT_DL );
			getDCInterface()->m_dlog->setTestID(14);
            cal.drvhs.getDrvH().calValues[ix][2] = static_cast<unsigned int>
                (measure(ch, T3, RT_FMT_DH, TPDPP, "Drive\t\t\tDH\tT3", logCVal, Rbd) * 1e12);
            setup_fset (cd_vplist.get(), 0, RT_FMT_DL,  RT_FMT_DL, RT_FMT_DL, RT_FMT_DH );
			getDCInterface()->m_dlog->setTestID(16);
            cal.drvls.getDrvL().calValues[ix][2] = static_cast<unsigned int>
                (measure(ch, T3, RT_FMT_DL, TPDPM, "Drive\t\t\tDL\tT3", logCVal, Rbd) * 1e12);
            setup_fset (cd_vplist.get(), 0, RT_FMT_DZ,  RT_FMT_DZ, RT_FMT_DZ, RT_FMT_DL );
			getDCInterface()->m_dlog->setTestID(18);
            cal.drvzs.getDrvZ().calValues[ix][2] = static_cast<unsigned int>
                (measure_DZ(ch, T3, "Drive\t\t\tDZ\tT3", logCVal, Rbd) * 1e12);

            setup_tset (cd_vplist.get(), 0, Period, 0.75*Period, 0.75*Period, 0, Period/2 );
            setup_fset (cd_vplist.get(), 0, RT_FMT_DH,  RT_FMT_DH, RT_FMT_DL, RT_FMT_DH );
			getDCInterface()->m_dlog->setTestID(20);
            cal.drvhs.getDrvH().calValues[ix][3] = static_cast<unsigned int>
                (measure(ch, T4, RT_FMT_DH, TPDPP, "Drive\t\t\tDH\tT4", logCVal, Rbd) * 1e12);
            setup_fset (cd_vplist.get(), 0, RT_FMT_DL,  RT_FMT_DL, RT_FMT_DH, RT_FMT_DL );
			getDCInterface()->m_dlog->setTestID(22);
            cal.drvls.getDrvL().calValues[ix][3] = static_cast<unsigned int>
                (measure(ch, T4, RT_FMT_DL, TPDPM, "Drive\t\t\tDL\tT4", logCVal, Rbd) * 1e12);
            setup_fset (cd_vplist.get(), 0, RT_FMT_DZ,  RT_FMT_DZ, RT_FMT_DL, RT_FMT_DZ );
			getDCInterface()->m_dlog->setTestID(24);
            cal.drvzs.getDrvZ().calValues[ix][3] = static_cast<unsigned int>
                (measure_DZ(ch, T4, "Drive\t\t\tDZ\tT4", logCVal, Rbd) * 1e12);
        } catch (CSCBadChannelException &e)
        {
            for (int k = 0; k < 4; ++k)
            {
                drvh.calValues[ix][k] = 
                drvl.calValues[ix][k] = 
                drvz.calValues[ix][k] = 120000;
            }
            result = keCalDiagFail;
            m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), 0, 0, DiagSupportLib::GetExternalName(),  e.getMessage().c_str());
            m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), 0, 0, DiagSupportLib::GetExternalName(),  "*** TMI Error ***");
            //SetChannelResult(keTR_FAILED, ch);
            ReportMsrmntResult(keTR_FAILED);
            cerr << e.getMessage().c_str();
            cerr << e.getInternalMessage().c_str();
        }
    
        setLevels ( ch, vil, vil );
        }
    ch = cd_vplist.get()[1] / NUM_CH_D96;
    ch *= NUM_CH_D96;
    setLevels ( ch, vih, vil );
    Rbd.connectDriveDeskew(ch);
    MicroSecDelay::wait(10000);
    setup_tset (cd_vplist.get(), 0, Period, Period/2, 0, 0.75*Period, 0.75*Period );
    setup_fset (cd_vplist.get(), 0, RT_FMT_DH, RT_FMT_DL, RT_FMT_DH, RT_FMT_DH );

    sum *= -16.0 / *cd_vplist;
    base = 1e-12 * cal.drvhs.getDrvH().calValues[0][0];
    for (int j = 0; j < 16; ++j)
		getDCInterface()->m_dlog->setTestID(26);
        sum += measure(ch, T1, RT_FMT_DH, TPDPP, "Ch0 Delta\t\t\tDH\tT1", logChZero, Rbd, base) - base;
    setLevels ( ch, vil, vil );
    cal.drvhs.m_ch0_delta = sum / 16;

    pNvm->setDeskewDriveCalData(cal);
    zeroSlotCal (pNvm);
    pNvm->saveAcCalibrationData();
//    stopOmniPatternRun ( );

    // save_deskew(RT_FMT_DZ);
    // save_deskew(RT_FMT_DH);
    // save_deskew(RT_FMT_DL);
    // // See if this works
	// CSC::DMD::VenusDieId dieID = pDPIN96->getVenusType ( 0 );
	// pDPIN96->setAcCalVenusType ( dieID. getDieId ( ) );
	// pDPIN96->setAcCalibratedState ( true );
	// pDPIN96->saveAcCalibrationData();
	// writeCalDataToDisk();
    releaseDibuCbits();
    return keCalDiagPass == logCVal.result(logChZero.result(m_logJitter.result(result)));
}
double CSCDTSDriveDeSkew::measure_DZ 
    (U32 ch, RtTgEdge edge, const char *desc, CSCLimitCheckingLogger &log, CSCRelayBoard &Rbd)
{
    pDPIN96->setDriveModeVIHH(ch);

    double ret = measure(ch, edge, RT_FMT_DZ, TPDPP, desc, log, Rbd);
    pDPIN96->setDriveModeHiZ(ch);
    return ret;
}
double CSCDTSDriveDeSkew::measure
    (U32 ch, RtTgEdge edge, RtTgFmt fmt, DtsMode mode, const char *desc, 
        CSCLimitCheckingLogger &log, CSCRelayBoard &Rbd, double cval)
{
    struct dtsMeasurements dtsMD ;
    RtAddress addr = edge2addr(edge);

    DTS_STATUS stat;
    CSCPromptingThrower exc (this);

    // if (CheckState() == keCMD_STOP)
    //     throw keTR_ABORTED;
    // if ( setupDtsMeas(fmt) )
    // {
    //     log.log_chan("Bad TMI Setup",ch, 0.99e-6);
    //     return 120e-9;
    // }
#ifdef DTS_IS_PRESENT
    while (DTS_OK != (stat = setupDtsMeas(fmt)))
        exc.promptChannel(CSCDts::errorText(stat));
#endif //DTS_IS_PRESENT
    wr2calram(ch, addr, fmt, static_cast<int> (cval * 51.2e9));
    pRT->w_rt_pg_start(OMNI, 0, RT_RST_PG | RT_RST_FP, PG_BURST_NO_WAIT);
#ifdef DTS_IS_PRESENT
    while (DTS_OK != (stat = dts_patstart_meas_patstop( mode, dtsMD )))
        exc.promptChannel(CSCDts::errorText(stat));
#endif //DTS_IS_PRESENT
    pRT->w_rt_pg_stop();
	
    // dtsMD.average -= prop_del;
    double err = dtsMD.average - Rbd.delay(ch) - DTS_REF_CHAN_OFFSET;
    log.log_chan(getDCInterface()->m_dlog->getTestID(),desc, ch, err);
    m_logJitter.log_chan(getDCInterface()->m_dlog->getTestID(),"Jitter\t\t\t\t", ch, dtsMD.jitter);
    // sprintf(buf, "Chan: %d %s \t%20.10g\n", (int)ch, desc,  err * 1.0e+12 );
    // sout << buf;
    // if ( fabs(err) > 5e-9 )
    //     LogMessage(sout.str().c_str(), keDCLOG_FAIL);
    // else
    //     LogMessage(sout.str().c_str(), keDCLOG_PASS );
    // wr2calram(ch, addr, fmt, NOM_DRV_CAL - (int)(err * 51.2e9));
    return cval - err;
}


void
CSCDTSDriveDeSkew::utilSetTandF(void)
{
    U32 uch = pDPIN96->connectUtilityChnlToTestPoint
        (CSCDPIN96CardImp::Util_Ch0, CSCDPIN96CardImp::TestPt0);
        // UtilChnlVpin (Util_Ch0) ;
    U32 vpUtil[] = {1, uch};
    wr2calram(uch, edge2addr(T1), RT_FMT_DH, NOM_DRV_CAL);
    wr2calram(uch, edge2addr(T2), RT_FMT_DL, NOM_DRV_CAL);

    setup_fset( vpUtil,       0, RT_FMT_DH, RT_FMT_DL, RT_FMT_DH,  RT_FMT_DH);
    setup_tset( vpUtil,       0, Period, 
        Period / 2 - DTS_REF_CHAN_OFFSET, 0, 0.75 * Period, 0.75 * Period );
}

void
CSCDTSDriveDeSkew::setLevels( csc::UINT32 signalId, double vih, double vil )
{
    double range = PE_LEVEL_RANGE;

    pDPIN96->setVIH( signalId, range, vih );
    pDPIN96->setVIHH( signalId, range, vih );
    //    pDPIN96->setVOL( signalId, range, vol );
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCDTSDriveDeSkew::levelsInit(double vi )
{
    csc::UINT32 signalId = pDPIN96->getVPM()->getBoardAll();
    double range = PE_LEVEL_RANGE;

    pDPIN96->setVIL( signalId, range, vi );
    pDPIN96->setVIH( signalId, range, vi );
    pDPIN96->setVIHH( signalId, range, vi );
}

// DTS_STATUS
// CSCDTSDriveDeSkew::setupDtsMode( DtsMode mode )
// {
//     DTS_STATUS status = DTS_OK ;
//     switch ( mode ) {
//         default :
//             return 1 ;
//             break;
//         case PWP :
//             status = m_pDts->dtsTalk(":SYST:MAC/PW+/1/AUT/STAR/50 50");
//             status|= m_pDts->dtsTalk(":SYST:ARM///ARM1/ARM2///POS/POS/1/2");
//             break;
//         case PWN :
//             status = m_pDts->dtsTalk(":SYST:MAC/PW-/1/AUT/STAR/50 50");
//             status|= m_pDts->dtsTalk(":SYST:ARM///ARM1/ARM2///POS/POS/1/2");
//             break;
//         case TPDPP :
//             status = m_pDts->dtsTalk(":SYST:MAC/TPD++/BOTH/AUT/STOP/50 50");
//             status|= m_pDts->dtsTalk(":SYST:ARM/AUTO/STOP/ARM1/ARM2///POS/POS/1/1");
//             break;
//         case TPDPM :
//             status = m_pDts->dtsTalk(":SYST:MAC/TPD+-/BOTH/AUT/STOP/50 50");
//             status|= m_pDts->dtsTalk(":SYST:ARM/AUTO/STOP/ARM1/ARM2///POS/NEG/1/1");
//             break;
//     }
// 
//     status |= m_pDts->dtsTalk ( ":CHANSTAR:LEV+0.5");
//     status |= m_pDts->dtsTalk ( ":CHANSTOP:LEV+0.5");
//     if ( status ) return 1 ;
//     return 0 ;
// }

DTS_STATUS
CSCDTSDriveDeSkew::setupDtsMeas(  unsigned int fmt ){
    char s[256] ;
    DTS_STATUS status ;
    if ( ( status = m_pDts->dtsSetTriggerLevels( 0.25*DTS_DSK_PTOP,0.25*DTS_DSK_PTOP ) ) ){
	sprintf(s, "dtsSetTriggerLevel failed err code %d", status);
	return status ;
    }
    switch ( fmt ) {
    default:
    case RT_FMT_DH :
	if ( m_pDts->dts_setMode(TPDPP, m_pDts->UtilThreshold(), DTS_DESKEW_THRESHOLD) ) {
	    sprintf( s, "dtsSetModeTPDPP failed" );
	    return 1 ;
	}
	break;
    case RT_FMT_DZ :
	if ( m_pDts->dts_setMode(TPDPP, m_pDts->UtilThreshold(), DTS_DESKEW_THRESHOLD) ) {
	    sprintf( s, "dtsSetModeTPDPP failed" );
	    return 1 ;
	}
	break;
    case RT_FMT_DL :
	if ( m_pDts->dts_setMode(TPDPM, m_pDts->UtilThreshold(), DTS_DESKEW_THRESHOLD) ) {
	    sprintf( s, "dtsSetModeTPDPM failed" );
	    return 1 ;
	}
	break;
    }
    return 0;
}

// void
// CSCDTSDriveDeSkew::dts_grab_pulse( unsigned int uramStrartaddr ){
// 
//     pRT->w_rt_pg_start(OMNI, 0, RT_RST_PG | RT_RST_FP, PG_BURST_NO_WAIT);
//     sleep(1);
//     m_pDts->dtsTalk(":ACQ:LEV" );
//     pRT->w_rt_pg_stop();
// }

DTS_STATUS
CSCDTSDriveDeSkew::dts_patstart_meas_patstop( DtsMode mode, struct dtsMeasurements& Mes )
{
	DTS_STATUS dtsStatus = DTS_OK ;
	Mes.average = 999.99 ;
	switch ( mode ) {
	default :
	case TPDPP :
	    dtsStatus = m_pDts->dtsMeasureTPDPP(Mes);
	    break;
	case TPDPM :
	    dtsStatus = m_pDts->dtsMeasureTPDPM(Mes);
	    break;
	}
	return  dtsStatus;
}

DTS_STATUS 
CSCDTSDriveDeSkew::dtsInitWideDsk(int measurements, double threshold )
{
	DTS_STATUS status ;
	m_pDts->dtsInit("DEV0");
	status =  m_pDts->dts_setup(TPDPP, measurements, threshold, threshold) ;
	return status ;
}

teDiagResult 
CSCDTSDriveDeSkew::Test ()
{
	bool testPassed = true;
    try {
    	pDPIN96->setAcCalibratedState ( true );
    	initForAlltestRuns(); 
	    getParams();
        // promptRelayBoard();
        pDPIN96->suspendVernierTemperatureCompensation();
	    testPassed = deskew_drive();
        pDPIN96->reinstateVernierTemperatureCompensation();
        // delete pDibu;
        // pDibu = NULL;
        // powerDownRelayBoard();
	    if ( datalogFileP ) 
            { fclose(datalogFileP); datalogFileP = NULL ; }
    } catch ( Diag::MaxFailAbortTestException e ) {
	;
    } catch ( Diag::AbortTestException e ) {
	cleanup ( );
	return keCalDiagAborted;
    } 
    cleanup ( );
   /* m_strStrm << endl << " CSCDTSDriveDeSkew " 
	      << ( testPassed ? " Passed " : " Failed " )
	      << endl;
    m_displayUtil->logOutPut ( m_strStrm );*/
    return testPassed ? keCalDiagPass : keCalDiagFail;
}

int CSCDTSDriveDeSkew::runTask()
{
   ::teDiagResult result(keCalDiagPass);
 
   std::vector<int> vSlot;

   // GetSlot of the board being tested
   DiagSupportLib::GetTargetLocation(vSlot);
   UpdateCharParameter();
   if(vSlot.size() < 1)
   {
       // React on missing slot information (theoretically, this cannot happen)
       m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
       m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
       return keTR_ABORTED;
   }

   m_dlog->useRegistry(localRegistry);
   const char* taskName = "Driver";
   m_dlog->DLogTestTitle(taskName);

   // TODO: this onliy visits the first slot. Need to iterate over all
   // user-selected slots. 
   iSlot = vSlot[0];
   DiagSupportLib::SetSlotNumber(iSlot);
   
   
   setDCInterface(this) ;
   try {
      Dpin96_init(iSlot, 0);   // gets a board handle for slot:mod and hooks
      result = Test();
      Diag_cleanup();
   } 
   catch (CSCErrorException  &e)  { // THROW_FORMAT
     cerr << e.getMessage().c_str();
     cerr << e.getInternalMessage().c_str();
   }
   catch (exception  &e)  { // STL stuff
     cerr << e.what() << endl;
   }
   catch (teTaskResult tr) // User aborts
   {
       cleanup();
       return tr;
   }
   switch (result)
   {
   case keCalDiagPass: return keTR_PASSED;
   default:    
   case keCalDiagFail: return keTR_FAILED;   
   case keCalDiagAborted: return keTR_ABORTED;
   }
}

void CSCDTSDriveDeSkew::registerTask()
{
} 

