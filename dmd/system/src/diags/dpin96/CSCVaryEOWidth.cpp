/**********************************************************************
 * Module:	CSCVaryEOWidth.cpp
 *
 * Author:	Kurt Bunce
 *		Copyright 2007, Credence Systems Corporation
 *
 * Purpose:
 * The OMNI input cell has a known problem with delay variation with the trailing
 * edge of a narrow pulse.  This function will check how well the dpin deals with
 * it
 *
 * Notes:
 *
 **********************************************************************/
#include <math.h>

#include "CSCVaryEOWidth.h"
#define SPE_CONTROLLER_REV2
#include "cd_pg.h"
#include "CSCCompareLevel.h"
#include "CSCDts.h"
#include "climits"
#include <stdarg.h>
#include <string>
#include <sstream>
#include <iostream>
#include <stdio.h>
#include "LoadBoardAccalEeprom.h"
///<SPR_128061>	- redefinition problem
#ifdef H
#undef H
#endif
///</SPR_128061>

#include "TestIDRegistry_chk.h"


using namespace csc;
using namespace std;
using namespace CSC::Diag;
using namespace dpin96 ;
using namespace csc_rt ;

CSCVaryEOWidth::CSCVaryEOWidth(int active, bool vary_wid):
    widthSteps(NumWidthRanges, 100.0e-9),
    edgeLimits(NumWidthRanges, 50.0e-12),
    currentWidthRange(0),
    limitFactor(1.0),
    simulation(false)
{
    m_active = active;
    m_vary_wid = vary_wid;
}

CSCVaryEOWidth::~CSCVaryEOWidth()
{
}

void CSCVaryEOWidth::registerTask()
{
    // const char *name;

    // // We will need different limits for the unterminated Comparator measurements.
    // // The variable limitFactor is used to scale the limit for the terminated one.
    // // Initially it is set to 1 for we have not known what that factor should be.
    // if (m_vary_wid){
        // name = (2 == m_active ? "Even/Odd Width": "Even/Odd Width for Shmoo");
        // limitFactor = 1.0;
    // }
    // else{
        // name = "Even/Odd Termination Voltage";
        // limitFactor = 1.0;
    // }

    // Register(name, keTSKTYPE_DIAGNOSTICS,
             // ((std::string(__FILE__) + std::string(__func__)).c_str()),
             // "REV000",
             // // description:
             // "Measure timing with the Even/Odd Board over a range of pulse widths");
    // DeclareTargetType(keInstrumentType_DPin96);
}

int CSCVaryEOWidth::runTask()
{
    limitFactor = 1;

    ::teDiagResult result(keCalDiagPass);
	
	 // Get Slot of the board being tested
   std::vector<int> vSlot;
   int iSlot;
   DiagSupportLib::GetTargetLocation(vSlot);

   if(vSlot.size() < 1)
   {
       // React on missing slot information (theoretically, this cannot happen)
       m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
       m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
       return keTR_ABORTED;
   }

   m_dlog->useRegistry(localRegistry);
   const char* taskName = m_vary_wid ? (m_active == 2 ? "Even-Odd Width" : "Even-Odd With for Shoo") : "Even-Odd Termination Voltage";
   m_dlog->DLogTestTitle(taskName);

   // TODO: this onliy visits the first slot. Need to iterate over all
   // user-selected slots. 
   iSlot = vSlot[0];
   DiagSupportLib::SetSlotNumber(iSlot);
	
	
    

    // Find out tester mode
    int testerMode = CSCTesterMode::getInstance()->getTesterMode();
    if (testerMode == csc::keOffline || testerMode == csc::keSimulation){
        m_dlog->DLogTestMessage(1, "Tester is in simulation mode.\n");
        simulation = true;
    }

    setDCInterface(this) ;
    try {
        Dpin96_init(iSlot, 0);   // gets a board handle for slot:mod and hooks up thr RT library
        initForAlltestRuns();
        getParams();
        CSCCompareLevel::getParams
            (this, const_cast<char *> ("AC_VERIFY/Deskew_Cal/EvenOddNrActiveComparators"), m_active);
        checkDatalogFile("EOWidth"); // Opens the output file
        result = Test();
        Diag_cleanup(); // closes it
    }
    catch (CSCErrorException  &e)  {
        cerr << e.getMessage().c_str();
        cerr << e.getInternalMessage().c_str();
    }
    catch (exception  &e)  {
        cerr << e.what() << endl;
    }
    if ((result == keCalDiagPass))  {
        return(keTR_PASSED);
    }
    else {
        return(keTR_FAILED);
    }
}

teDiagResult CSCVaryEOWidth::Test()
{
    bool ok = true;
    double width;

    spRT = pRT;
    srch.setup_run = callback;
    srch.search_type =  RT_BINARY;
    srch.vplist =  cd_vplist.get();
    srch.lsb =  15e-12;
    srch.low_pass =  false;
    srch.rule =  SRCH_RULE;

    // Promp for the correct fixture installed.
    if (promptForDIB() != keDC_OK){
		m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), 0, 0, DiagSupportLib::GetExternalName(), "Incorrect DIB installed. Calibration aborted");
        return keCalDiagFail;
    }
//     GetAnswer("Install Even/Odd Load Board", keDlgType_OK, keDC_OK);
    chans_out();
    pDPIN96->loadAcCal();
    pRT->w_rt_set_err_loop_same(RT_VP_ALL_CH,  (RtTgErrLoop)0);
//	if ( getCalValuesFromRecentCompPulsACCal == true )
//    {
//		readCalDataFromDisk(); //if the file is there, it will be read
//		writeCalRam(); //recent comp pulse cal data to be used.
//	}


    // Parse the width steps and the width specs
    parseTestParameters();

    allPins = pDPIN96->getVPM()->getBoardAll();
    pDPIN96->setVIH(allPins, PE_LEVEL_RANGE, V_SWING);
    pDPIN96->setVIL(allPins, PE_LEVEL_RANGE, 0);
    pDPIN96->setVOH(allPins, PE_LEVEL_RANGE, V_SWING / 2);
    pDPIN96->setVOL(allPins, PE_LEVEL_RANGE, V_SWING / 2);
    const char *head = "\tEcomb\tDrvEd\tCmpEd\tChan\tZrise\tZfall\tTrise\tTfall\tActive\tStatus\n";
    if (m_vary_wid){
       // my_printf("Width%s", head);
		int id_inc;
		int currentID = 0;
        pDPIN96->setVIHH(allPins, PE_LEVEL_RANGE, V_SWING / 2);
        currentWidthRange = 0;
        for (id_inc = 0,width = 120e-9; width > 22e-9; ++id_inc,width -= widthSteps[0])
            ok = test_wid (id_inc * 1000,width, V_SWING / 2) && ok;
        currentWidthRange = 1;
		currentID += id_inc * 1000;
        for (id_inc = 0,width = 25e-9; width > 12e-9; ++id_inc,width -= widthSteps[1])
            ok = test_wid (id_inc * 1000 + currentID,width, V_SWING / 2) && ok;
        currentWidthRange = 2;
		currentID += id_inc * 1000;
        for (id_inc = 0; width > 6.5e-9; ++id_inc,width -= widthSteps[2])
            ok = test_wid (id_inc * 1000 + currentID,width, V_SWING / 2) && ok;
        currentWidthRange = 3;
		currentID += id_inc * 1000;
        for (id_inc = 0; width > 2.2e-9; ++id_inc,width -= widthSteps[3])
            ok = test_wid (id_inc * 1000+ currentID,width, V_SWING / 2) && ok;

    }
    else{
        my_printf("Vterm%s", head);
		int id_inc = 0;
        for (double vterm = -0.5; vterm < 4.8;++id_inc, vterm += 0.5)
            {
                pDPIN96->setVIHH(allPins, PE_LEVEL_RANGE, vterm);
                ok = test_wid (id_inc * 1000,100e-9, vterm) && ok;
            }
    }

    return ok ? keCalDiagPass : keCalDiagFail;
}

bool CSCVaryEOWidth::test_wid (const int id_inc,double width, double vterm)
{
    bool ok = true;
    const int
        low = (RtTgEdge) T1,
        hi = (RtTgEdge) T4;
    int ec = 0;

    for (int d = low; d <= hi; ++d){
        for (int e = low; e <= hi; ++e){
            if (d != e){
                ok = test_ecomb(id_inc,width, vterm, ec++, (RtTgEdge) d, (RtTgEdge) e) && ok;

                // Check and handle the user flow control command.
                if (CheckState() == keCMD_STOP){
        			string str ( DiagSupportLib::GetExternalName() );
                    str += " Interrupted by User\n";
                    m_dlog->DLogTestMessage(1,  str.c_str());
                    return false;
                }
            }
        }
    }

    return ok;
}

bool CSCVaryEOWidth::test_ecomb (const int id_inc,double width, double vterm, int ec, RtTgEdge drv, RtTgEdge cmp)
{
	const int id_gap = 10;

    double zrise[MAX_CH_QTY], zfall[MAX_CH_QTY], trise[MAX_CH_QTY], tfall[MAX_CH_QTY];
    double *sval[] = {zrise, zfall, trise, tfall};
    double time = compound_pulse_expect_time();

    srch.lo_limit =  time - width / 2;
    srch.hi_limit =  time + 100e-9;
    srch.fail_val =  time + 150e-9;
    srch_edge = cmp;

    TermMidVoltage = false;
    pDPIN96->setDriveModeHiZ(allPins);
    compound_pulse_pattern(ODD_EVEN_QUIET, RT_FMT_DH, drv, RT_FMT_EH, cmp, -width);
    test_fmt (RT_FMT_DH, vterm, zrise);
    compound_pulse_pattern(ODD_EVEN_QUIET, RT_FMT_DL, drv, RT_FMT_EL, cmp, -width);
    test_fmt (RT_FMT_DL, vterm, zfall);

    TermMidVoltage = true;
    pDPIN96->setDriveModeVIHH(allPins);
    compound_pulse_pattern(ODD_EVEN_QUIET, RT_FMT_DH, drv, RT_FMT_EH, cmp, -width);
    test_fmt (RT_FMT_DH, vterm, trise);
    compound_pulse_pattern(ODD_EVEN_QUIET, RT_FMT_DL, drv, RT_FMT_EL, cmp, -width);
    test_fmt (RT_FMT_DL, vterm, tfall);

	
    bool ecombOK = true;
    for (csc::UINT j = 0; j < *cd_vplist; ++j){
        //char *ed[] = {"T1", "T2", "T3", "T4"};
        //double x = m_vary_wid ? width*1e9 : vterm;
        //my_printf("%.3f\t%d\t%s\t%s\t%d", x, ec, ed[drv], ed[cmp], cd_vplist[j+1]);

        bool ok = true;
        for (int k = 0; k < 4; ++k){
			stringstream drvCmpEds; 
			//sprintf(drvCmpEds, "T%dT%s", drv+1, cmp+1);
			drvCmpEds<< "T" << drv+1 << " T" << cmp+1 << "  width ="  << width << " k = " << k;
            double edgeError =  sval[k][j] - time;
            //my_printf ("\t%.3f", edgeError *1e9);
	        if (! m_dlog->DLog(id_inc + ec * id_gap + k, drvCmpEds.str().c_str(), edgeError*1e9 , -limitFactor*edgeLimits[currentWidthRange],  limitFactor*edgeLimits[currentWidthRange], U_s, 0, DiagSupportLib::GetSlotNumber(), j)) 
			{
                ecombOK = ok = false;
            }
			drvCmpEds.str("");
        }

       // my_printf ("\t%d\t%s\n", m_active, (ok? "PASSED":"***FAILED***"));
//        ReportMsrmntResult(ok? keTR_PASSED:keTR_FAILED);
    }
	
    return ecombOK;
}


void CSCVaryEOWidth::test_fmt (RtTgFmt df, double vterm, double *buf)
{
    CSCCompareLevel_single Clvl(pDPIN96, (vterm + V_SWING / 2) / 2);
    Clvl.format_levels(allPins, df);
    srch.search_val = buf;

    pRT->w_rt_search(&srch);
}
SEARCH CSCVaryEOWidth::srch;
CSCKalosRT *CSCVaryEOWidth::spRT;
RtTgEdge CSCVaryEOWidth::srch_edge;

void CSCVaryEOWidth::callback(csc_rt::UINT *fails)
{

    double *data_ptr = srch.search_val;
    U32  kalos_vals[N_BOARD_CHNL];
    U32 *vp = srch.vplist;


    for( U32 i = 0; i < *vp; i++, data_ptr++ )
        kalos_vals[i] = SEC(*data_ptr);
    switch ( srch_edge )
        {
	case T1:
            spRT->w_rt_tg_set_t1(vp, 0, kalos_vals);
            break;
	case T2:
            spRT->w_rt_tg_set_t2(vp, 0, kalos_vals);
            break;
	case T3:
            spRT->w_rt_tg_set_t3(vp, 0, kalos_vals);
            break;
	case T4:
            spRT->w_rt_tg_set_t4(vp, 0, kalos_vals);
            break;
	}
    spRT->w_rt_pg_set_loop_ctr(OMNI, RT_LC0, PAT_LOOPS);

    spRT->w_rt_pg_start(OMNI, 0, RT_RST_PG | RT_RST_FP, 0);
    spRT->w_rt_tg_get_a_fcnt(vp, fails);
}

void CSCVaryEOWidth::UpdateCharParams()
{
	parseTestParameters();
}
//
// parseTestParameters - parse the test parameters including the
//                       width step sizes and specs for all width ranges.
//
void CSCVaryEOWidth::parseTestParameters()
{
    // Initialize the test width ranges and specs with the default values.
    static const double DefaultWidthSteps[NumWidthRanges] =
        {10.0e-9, 5.0e-9, 2.0e-9, 0.5e-9};
    static const double DefaultWidthSpecs[NumWidthRanges] =
        {500.0e-12, 500.0e-12, 500.0e-12, 500.0e-12};
    for (int i=0; i<NumWidthRanges; ++i){
        widthSteps[i] = DefaultWidthSteps[i];
        edgeLimits[i] = DefaultWidthSpecs[i];
    }

    if (getenv("DMD_EOWIDTH_USE_MODIFIED_SPECS") == NULL)
        return;

    std::stringstream msg;

	double tempFloat;
    // Parse the width steps
    if (DiagSupportLib::GetCharParameter("AcCalVerify/VaryEvenOddWidth/WidthStep_120_30ns",
                          tempFloat )){
        widthSteps[0] = tempFloat;
		msg << "WidthStep_120_30ns = " << widthSteps[0] << std::endl;
        LogMessage(1,msg);
    }
    if (DiagSupportLib::GetCharParameter("AcCalVerify/VaryEvenOddWidth/WidthStep_25_15ns",
                               tempFloat )){
        widthSteps[1] = tempFloat;
        msg << "WidthStep_25_15ns = " << widthSteps[1] << std::endl;
        LogMessage(1,msg);
    }
    if (DiagSupportLib::GetCharParameter("AcCalVerify/VaryEvenOddWidth/WidthStep_10_8ns",
                               tempFloat )){
        widthSteps[2] = tempFloat;
        msg << "WidthStep_10_8ns = " << widthSteps[2] << std::endl;
        LogMessage(1,msg);
    }
    if (DiagSupportLib::GetCharParameter("AcCalVerify/VaryEvenOddWidth/WidthStep_6_2.5ns",
                               tempFloat )){
        widthSteps[3] = tempFloat;
        msg << "WidthStep_6_2.5ns = " << widthSteps[3] << std::endl;
        LogMessage(1,msg);
    }

    // Parse the width specs
    if (DiagSupportLib::GetCharParameter("AcCalVerify/VaryEvenOddWidth/EdgeLimit_120_30ns",
                               tempFloat )){
        edgeLimits[0] = tempFloat;
        msg << "EdgeLimit_120_30ns = " << edgeLimits[0] << std::endl;
        LogMessage(1,msg);
    }
    if (DiagSupportLib::GetCharParameter("AcCalVerify/VaryEvenOddWidth/EdgeLimit_25_15ns",
                               tempFloat )){
        edgeLimits[1] = tempFloat;
        msg << "EdgeLimit_25_15ns = " << edgeLimits[1] << std::endl;
        LogMessage(1,msg);
    }
    if (DiagSupportLib::GetCharParameter("AcCalVerify/VaryEvenOddWidth/EdgeLimit_10_8ns",
                               tempFloat )){
        edgeLimits[2] = tempFloat;
        msg << "EdgeLimit_10_8ns = " << edgeLimits[2] << std::endl;
        LogMessage(1,msg);
    }
    if (DiagSupportLib::GetCharParameter("AcCalVerify/VaryEvenOddWidth/EdgeLimit_6_2.5ns",
                               tempFloat )){
        edgeLimits[3] = tempFloat;
        msg << "EdgeLimit_6_2.5ns = " << edgeLimits[3] << std::endl;
        LogMessage(1,msg);
    }
}

//
// promptForDIB: Prompt user to install the EvenOdd loadboard
//               in case the loadboard has not been installed
//
teDcAnswer CSCVaryEOWidth::promptForDIB()
{
    static const unsigned long EvenOddLoadboardPN = 671772000;
    bool calDibExistence = false;
    teDcAnswer answer = keDC_OK;

    if (!simulation){
        LdbdEeprom eeprom;
        LoadBoardAccalEeprom accalEeprom;
        accalEeprom.read_Accal_Eeprom(LoadBoardAccalEeprom::PnSn, eeprom);

//         std::cout << "FixturePN = " << eeprom.partNumber << std::endl;

        if (eeprom.partNumber >= EvenOddLoadboardPN
            && eeprom.partNumber < EvenOddLoadboardPN + 100){
            calDibExistence = true;
        }
    }

    if (calDibExistence == false){
        answer = GetAnswer("Install Even/Odd Load Board",keDlgType_OKCANCEL, keDC_OK);
    }

    return answer;
}
