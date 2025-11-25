//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CSCDTSDrvCmpDeskew.cpp $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2003 Credence Systems Corporation
//
// Version: 1.0
//
// Date:
// Author:
//
// Description:
//
//
// 08/15/08 KB: Created.
//
#include "CSCDTSDrvCmpDeskew.h"
#include "CSCAbortTestException.h"
#include <numeric>

#define SPE_CONTROLLER_REV2
#include "cd_pg.h"
// #include "CDPIN96Nvm.h"
#include "CSCDts.h"

//<SPR_128261>
// added this undef for resolving redifinition conflict error: "H" redefined
// /vobs/source/include/user/UnitModifier.h:76:1:
// /vobs/dmd/system/include/services/CSCRT_DPIN96TimingGeneratorRT.h:62:1
#ifdef H
  #undef H
#endif

#include "TestIDRegistry_chk.h"

using namespace CSC::Diag;
using namespace Dpin96;

CSCDTSDrvCmpDeskew::CSCDTSDrvCmpDeskew (void)
    : m_log(this, 20e-9, -20e-9, const_cast<char *> ("nSec"))
{
	simulation = false;
}
CSCDTSDrvCmpDeskew::~CSCDTSDrvCmpDeskew (void)
{
}

int CSCDTSDrvCmpDeskew::runTask()
{
   ::teDiagResult result(keCalDiagPass);


   std::vector<int> vSlot;

   // Get Slot of the board being tested
   DiagSupportLib::GetTargetLocation(vSlot);
   UpdateCharParams();
   if(vSlot.size() < 1)
   {
       // React on missing slot information (theoretically, this cannot happen)
       m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
       m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
       return keTR_ABORTED;
   }

   m_dlog->useRegistry(localRegistry);
   const char* taskName = "Drive to Compare Offset";
   m_dlog->DLogTestTitle(taskName);

   // TODO: this onliy visits the first slot. Need to iterate over all
   // user-selected slots.
   iSlot = vSlot[0];
   DiagSupportLib::SetSlotNumber(iSlot);

   int testerMode = CSCTesterMode::getInstance()->getTesterMode();
    if (testerMode == csc::keOffline || testerMode == csc::keSimulation){
        m_dlog->DLogTestMessage(1, "Tester is in simulation mode");
        simulation = true;
    }

   setDCInterface(this) ;
   try {
      Dpin96_init(iSlot, 0);   // gets a board handle for slot:mod and hooks
      result = Test();
      Diag_cleanup();
   }
   catch (teTaskResult tr) // User aborts
   {
       cleanup();
       return tr;
   }
   catch (CSCErrorException  &e)  {
     cerr << e.getMessage().c_str();
     cerr << e.getInternalMessage().c_str();
   }
   if ((result == keCalDiagPass))
      return(keTR_PASSED);
   else
      return(keTR_FAILED);
}
teDiagResult CSCDTSDrvCmpDeskew::Test ()
{
	teDiagResult result = keCalDiagNone;
    try {
        getParams();
	    initForAlltestRuns(false);
        pDPIN96->suspendVernierTemperatureCompensation();
        result = TryIt();
        pDPIN96->reinstateVernierTemperatureCompensation();
	    getParams();
	    if ( datalogFileP )
            { fclose(datalogFileP); datalogFileP = NULL ; }
    }
    catch ( Diag::MaxFailAbortTestException e ) {
	;
    }
    catch ( Diag::AbortTestException e ) {
	cleanup ( );
	return keCalDiagAborted;
    }
    cleanup ( );
   /* m_strStrm << endl << " CSCDrvCcmpDeskew "
	      << ( result == keCalDiagPass ? " Passed " : " Failed " )
	      << endl;
    m_displayUtil->logOutPut ( m_strStrm );*/
    return result;
}

void CSCDTSDrvCmpDeskew::registerTask()
{
    /*Register("Drive to Compare Offset",
          keTSKTYPE_CALIBRATION,
          ((std::string(__FILE__) + std::string(__func__)).c_str()),
          "REV000",
          // description:
          "Align the Drive Edges to the Compare Edges");
    DeclareTargetType(csc::keInstrumentType_DPin96);*/
}

#define SRCH_RULE  128

void CSCDTSDrvCmpDeskew::constantHardware(void)
{
	pRT->w_rt_asm_init(TRUE);
    pRT->w_rt_asm_uram ("loop: eset=0 fca_en");
    pRT->w_rt_asm_uram (" eset=1 fca_en goto loop if [!LC0]");
	pRT->w_rt_asm_uram (" stop");
	pRT->w_rt_asm_load(OMNI, 0);

    pRT->w_rt_pg_set_loop_ctr(OMNI, RT_LC0, SRCH_RULE * 2);

    U32
        allPins = pDPIN96->getVPM()->getBoardAll(),
        vp_all[] = {1, allPins};


    clr_fset(vp_all);
    pDPIN96->setVIHH(allPins, PE_LEVEL_RANGE, V_SWING / 2);
    pDPIN96->setVIH(allPins, PE_LEVEL_RANGE, V_SWING);
    pDPIN96->setVIL(allPins, PE_LEVEL_RANGE, 0);
}
// void CSCDTSDrvCmpDeskew::relayBoardVpl (U32 *vplist, U32 grp)
// {
//     const U32
//         spacing = 2*RELAY_BOARD_NR_GROUPS,
//         pair_qty = NUM_CH_D96 / spacing;
//     bool have[pair_qty];
//     U32 k;
//
//     for (k = 0; k < pair_qty; ++k)
//         have[k] = false;
//     for (k = 1; k <= *smc_vplist; ++k)
//         if (grp == smc_vplist[k] % RELAY_BOARD_NR_GROUPS)
//             have[(smc_vplist[k] % NUM_CH_D96) / spacing] = true;
//
//     *vplist = 0;
//     U32 base = (smc_vplist[1] / NUM_CH_D96) * NUM_CH_D96 + grp;
//     for (k = 0; k < pair_qty; ++k)
//         if (have[k])
//         {
//             vplist[++*vplist] = base + k * spacing;
//             vplist[++*vplist] = base + k * spacing + RELAY_BOARD_NR_GROUPS;
//         }
// }
teDiagResult CSCDTSDrvCmpDeskew::TryIt(void)
{
    CSCRelayBoard Rbd(getDibuCbits(), pDPIN96);
    if (keDC_CANCEL==Rbd.promptPresent(this, keDlgType_OKCANCEL))
        return keCalDiagAborted;
    double
        rt1, nft1, wft1, rz1, nfz1, wfz1, rt2, nft2, wft2, rz2, nfz2, wfz2;
    U32
        qty = 0,
        vpl[1 + NUM_CH_D96 / RELAY_BOARD_NR_GROUPS],
        allPins = pDPIN96->getVPM()->getBoardAll();

    rt1 = nft1 = wft1 = rz1 = nfz1 = wfz1 = rt2 = nft2
        = wft2 = rz2 = nfz2 = wfz2 = 0;

    teDiagResult result = sequenceOk();
    constantHardware();
    pDPIN96->disableTincidentCorrection();
    m_log.reset();

    for(U32 j = 0; j < RELAY_BOARD_NR_GROUPS; ++j)
    {
        Rbd.groupVpl(vpl, j, smc_vplist);
        if (*vpl)
        {
            double x;
            qty += *vpl;
            Rbd.connectChanToChan(j);

            pDPIN96->setVOH(allPins, PE_LEVEL_RANGE, V_SWING / 2);
            pDPIN96->setVOL(allPins, PE_LEVEL_RANGE, VOL_OUTWAY);
            pDPIN96->setDriveModeVIHH(allPins);
            pDPIN96->loadAcCal( CSCDpin96CompCalTerm1 );
            rt1  += riseEdge(0,vpl,  "Single\tTerminated", Rbd);

            pDPIN96->setDriveModeHiZ(allPins);
            pDPIN96->loadAcCal( CSCDpin96CompCalHiZ1 );
            rz1  += riseEdge(1000, vpl,  "Single\tHi-Z", Rbd);

            pDPIN96->setVOL(allPins, PE_LEVEL_RANGE, V_SWING / 2);
            wfz2 += x = wideFall(2000, CSCDpin96CompCalHiZ2, vpl,  "Dual\tHi-Z", Rbd);
            rz2  += riseEdge(3000, vpl,  "Dual\tHi-Z", Rbd);
            nfz2 += narrowFall(4000, CSCDpin96CompCalNarrowHiZ2, vpl,  "Dual\tHi-Z", Rbd, x / *vpl);

            pDPIN96->setVOH(allPins, PE_LEVEL_RANGE, VOH_OUTWAY);
            wfz1 += x = wideFall (5000, CSCDpin96CompCalHiZ1, vpl,  "Single\tHi-Z", Rbd);
            nfz1 += narrowFall(6000, CSCDpin96CompCalNarrowHiZ1, vpl,  "Single\tHi-Z", Rbd, x / *vpl);

            pDPIN96->setDriveModeVIHH(allPins);
            wft1 += x = wideFall(7000, CSCDpin96CompCalTerm1, vpl,  "Single\tTerminated", Rbd);
            nft1 += narrowFall(8000, CSCDpin96CompCalNarrowTerm1, vpl,  "Single\tTerminated", Rbd, x / *vpl);

            pDPIN96->setVOH(allPins, PE_LEVEL_RANGE, V_SWING / 2);
            wft2 += x = wideFall(9000, CSCDpin96CompCalTerm2, vpl,  "Dual\tTerminated", Rbd);
            rt2  += riseEdge(10000, vpl,  "Dual\tTerminated", Rbd);
            nft2 += narrowFall(11000, CSCDpin96CompCalNarrowTerm2, vpl,  "Dual\tTerminated", Rbd, x / *vpl);
        }
    }

    DeskewCompareStruct cal;
    // DeskewDriveStruct drv;

    CSCSDPIN96Nvm *pNvm = pDPIN96->getNvm();
    // pNvm->getDeskewDriveCalData(drv);
    pNvm->getDeskewExpectCalData(cal);
    cal.ehs.setPrelimTime(cal.ehs.getTimeDate());
    cal.ehs.setFinal(true);

    bumpCalData(1,cal.ehs.cm0.getDeskewCompTimeT ().getExpH ().calValues,
        rt1 / qty,   "Single Adjust\tTerminated\tEH");
    bumpCalData(2,cal.nels.cm2.getDeskewCompTimeT ().getNExpL().calValues,
        nft1 / qty,  "Single Adjust\tTerminated\tNarrow EL");
    bumpCalData(3,cal.els.cm1.getDeskewCompTimeT ().getExpL ().calValues,
        wft1 / qty,  "Single Adjust\tTerminated\tEL");
    bumpCalData(4,cal.ehs.cm0.getDeskewCompTimeT2().getExpH ().calValues,
        rt2 / qty,   "Dual Adjust\tTerminated\tEH");
    bumpCalData(5,cal.nels.cm2.getDeskewCompTimeT2().getNExpL().calValues,
        nft2 / qty,  "Dual Adjust\tTerminated\tNarrow EL");
    bumpCalData(6,cal.els.cm1.getDeskewCompTimeT2().getExpL ().calValues,
        wft2 / qty,  "Dual Adjust\tTerminated\tEL");
    bumpCalData(7,cal.ehs.cm0.getDeskewCompTimeZ ().getExpH ().calValues,
        rz1 / qty,   "Single Adjust\tHi-Z\tEH");
    bumpCalData(8,cal.nels.cm2.getDeskewCompTimeZ ().getNExpL().calValues,
        nfz1 / qty,  "Single Adjust\tHi-Z\tNarrow EL");
    bumpCalData(9,cal.els.cm1.getDeskewCompTimeZ ().getExpL ().calValues,
        wfz1 / qty,  "Single Adjust\tHi-Z\tEL");
    bumpCalData(10,cal.ehs.cm0.getDeskewCompTimeZ2().getExpH ().calValues,
        rz2 / qty,   "Dual Adjust\tHi-Z\tEH");
    bumpCalData(11,cal.nels.cm2.getDeskewCompTimeZ2().getNExpL().calValues,
        nfz2 / qty,  "Dual Adjust\tHi-Z\tNarrow EL");
    bumpCalData(12,cal.els.cm1.getDeskewCompTimeZ2().getExpL ().calValues,
        wfz2 / qty,  "Dual Adjust\tHi-Z\tEL");

    // bumpDrvCalData(drv.drvhs.getDrvH().calValues);
    // bumpDrvCalData(drv.drvls.getDrvL().calValues);
    // bumpDrvCalData(drv.drvzs.getDrvZ().calValues);
    //
    pNvm->setDeskewExpectCalData(cal);
    // pNvm->setDeskewDriveCalData(drv);
    zeroSlotCal(pNvm);
    pNvm->saveAcCalibrationData();

    return m_log.result(result); // (result);
}
double CSCDTSDrvCmpDeskew::wideFall
    (const int id_inc, CSCDpin96CompCalMode cal, U32 *vpl, const char *desc, CSCRelayBoard &Rbd)
{
    DCDSearch srch(pRT,vpl);

    pDPIN96->loadAcCal( cal );
    return edge(id_inc, vpl, RT_FMT_EL, RT_FMT_DH, RT_FMT_DL, srch, (char *) "EL", (char *) desc, Rbd);
}
double CSCDTSDrvCmpDeskew::narrowFall
    (const int id_inc, CSCDpin96CompCalMode cal, U32 *vpl, const char *desc, CSCRelayBoard &Rbd, double center)
{
    if (center > 100e-9) // wide fall had no good values.
        return 50e-6;
    DCDSearch srch(pRT,vpl);
    srch.narrow (center);

    pDPIN96->loadAcCal( cal );
    return edge(id_inc, vpl, RT_FMT_EL, RT_FMT_DH, RT_FMT_DL, srch, (char *) "Narrow EL", (char *) desc, Rbd, 20E-9);
}
double CSCDTSDrvCmpDeskew::riseEdge (const int id_inc, U32 *vpl, const char *desc, CSCRelayBoard &Rbd)
{
    DCDSearch srch(pRT,vpl);

    return edge (id_inc, vpl, RT_FMT_EH, RT_FMT_DL, RT_FMT_DH, srch, (char *) "EH", (char *) desc, Rbd);
}
static const RtTgFmt dis = static_cast<RtTgFmt> (RT_FMT_DIS_EDGE);
static const double tedge = 400e-9;

double CSCDTSDrvCmpDeskew::edge
    (const int id_inc, U32 *vpl, RtTgFmt exp, RtTgFmt psv, RtTgFmt drv, DCDSearch &srch,
        const char *dirName, const char *desc, CSCRelayBoard &Rbd, double wid)
{
    const int
        vp_sz = 1 + NUM_CH_D96 / (2 * RELAY_BOARD_NR_GROUPS),
        bf_sz = NUM_CH_D96 / RELAY_BOARD_NR_GROUPS;
    const RtTgEdge ed[] = {T1, T2, T3, T4};
    U32 lo_vp[vp_sz], hi_vp[vp_sz];
    REAL buf[bf_sz], sum = 0;

    *lo_vp = *hi_vp = *vpl/2;
    for (int j = 1; j < vp_sz; ++j)
    {
        lo_vp[j] = vpl[2*j -1];
        hi_vp[j] = vpl[2*j];
    }
    for (int d = 0; d < 4; ++d)
        for (int e = 0; e <4; ++e)
            if (d != e)
            {
                cycle(lo_vp, hi_vp, 0, 800.02e-9, ed[d], ed[e], exp, psv, drv, wid, Rbd);
                cycle(hi_vp, lo_vp, 1, 800e-9,    ed[d], ed[e], exp, psv, drv, wid, Rbd);
                srch.GoWith(buf, ed[e]);
                sum = std::accumulate(buf, &buf[*vpl], sum);

                std::stringstream strm;
                strm  << desc << "\t" << dirName<< "\tT" << d+1 << "\tT" << e+1;
				if (simulation) {
					for (int i = 0; i < bf_sz ; ++i)
						buf[i] =  0;
				}
                m_log.log(id_inc + 100 * (d + 1) + e + 1, strm, vpl, buf);
            }
    clr_fset(vpl);
    return srch.adjust(sum);
}
void CSCDTSDrvCmpDeskew::cycle
    (U32 *drv_vp, U32 *exp_vp, int eset, double per, RtTgEdge Td, RtTgEdge Te,
        RtTgFmt exp, RtTgFmt psv, RtTgFmt drv, double wid, CSCRelayBoard &Rbd)
{
    for (U32 j = 1; j <= *drv_vp; ++j)
    {
        U32
            ch = drv_vp[j],
            vpl[] = {1, ch};
        double time = tedge - Rbd.C2Cdelay(ch);
        cd_tset_pick (vpl, eset, per, Td, Te, time, 0, time - wid, 80e-9);
    }

    cd_fset_pick (drv_vp, eset,      Td, Te, drv,   dis, psv,  drv);
    cd_tset_pick (exp_vp, eset, per, Td, Te, 0,     0,   0,    0);
    cd_fset_pick (exp_vp, eset,      Td, Te, dis,   exp, dis,  RT_FMT_DZ);
}
void CSCDTSDrvCmpDeskew::clr_fset (U32 *vpl)
{
    pRT->w_rt_ld_fset(vpl, 0, dis, dis, dis, dis);
    pRT->w_rt_ld_fset(vpl, 1, dis, dis, dis, dis);
}
CSCDTSDrvCmpDeskew::DCDSearch::DCDSearch (CSCKalosRT *pRT, U32 *vpl)
: CSCRT_SearchBase(pRT, false, RT_BINARY, vpl)
{
    rule = SRCH_RULE;
    lo_limit =  - (hi_limit =  25e-9);
    lsb = 10e-9/512;
    fail_val = 500e-6;
    m_calls = 0;
}
CSCDTSDrvCmpDeskew::DCDSearch::~DCDSearch(void)
{
}
void CSCDTSDrvCmpDeskew::DCDSearch::narrow (double center)
{
    lo_limit = center - 5e-9;
    hi_limit = center + 5e-9;
}
// If there were any search failures, we want to replace them with the average
// of the remaining readings.  While we are at it, we divide by the number of
// loops on different edge combinations.
//
double CSCDTSDrvCmpDeskew::DCDSearch::adjust (double sum)
{
    int
        bad = static_cast<int> ((sum + fail_val / 2) / fail_val),
        good = *vplist * m_calls - bad;

    if (! good)  // There were no good values in this sample.
        return fail_val;
    sum -= bad * fail_val;
    sum += (bad * sum) / good;
    return sum / m_calls;
}
void CSCDTSDrvCmpDeskew::DCDSearch::GoWith (REAL *sval, const RtTgEdge cmp)
{
    m_cmp = cmp;
    ++m_calls;
    Go(sval);
}
void CSCDTSDrvCmpDeskew::DCDSearch::Callback (csc::UINT32 *fails)
{
    REAL *time = search_val;
    int eset = 1;
    for (U32 j = 1; j <= *vplist; ++j, ++time, eset = 1 - eset)
        if (*time != fail_val)
        {
            U32
                vpl[] = {1, vplist[j]},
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
    m_pRT->w_rt_pg_start(OMNI, 0, RT_RST_PG | RT_RST_FP, 0);
    m_pRT->w_rt_tg_get_a_fcnt(vplist, fails);
}
#define INVALID_DESKEW_CAL_FACTOR 120e-9
// void CSCDTSDrvCmpDeskew::bumpDrvCalData (OneTimingEdgeTypeAcCalValues& calValues)
// {
//     for (U32 j = 1; j <= *smc_vplist; ++j)
//     {
//         U32 ch = smc_vplist[j] % NUM_CH_D96;
//         double adj = CSCRelayBoard::delay(ch);
//
//         for (int k = 0; k < 4; ++k)
//     calValues[ch][k] += static_cast<unsigned int>(adj * 1.0e12);
//     }
// }
void CSCDTSDrvCmpDeskew::bumpCalData (const int id_inc ,OneTimingEdgeTypeAcCalValues& calValues, double bump, const char *desc)
{
    std::stringstream os;
    os << desc << "\tall\tall\tall\t";
    U32 adj = static_cast<int>(bump * 1.0e12);
    if (m_log.log(id_inc,os, bump))
        for (U32 j = 1; j <= *smc_vplist; ++j)
        {
            U32 ch = smc_vplist[j] % NUM_CH_D96;
            for (int k = 0; k < 4; ++k)
        		calValues[ch][k] += adj;
        }
}
teDiagResult CSCDTSDrvCmpDeskew::sequenceOk (void)
{
    teDiagResult result = keCalDiagPass;
    CSCSDPIN96Nvm *pNvm = pDPIN96->getNvm();
    stringstream os;

    VernierCalStruct vern;
    pNvm->getVernPicoNanoCalData(vern);
    time_t tvern = calValueOk(result, vern, 0, (char *) "Vernier", os);

    DeskewDriveStruct drv;
    pNvm->getDeskewDriveCalData(drv);
    calValueOk (result, drv.drvhs, tvern, (char *) "Driver", os);

    DeskewCompareStruct cmp;
    pNvm->getDeskewExpectCalData (cmp);
    calValueOk (result, cmp.ehs, tvern, (char *) "Comparator", os);
    if ((result == keCalDiagPass) && cmp.ehs.getFinal() && (tvern > cmp.ehs.getPrelimTime()))
    {
        os << "Preliminary comparator calibration is out of date\n";
        result = keCalDiagFail;
    }
    if(keCalDiagPass != result)
    {
        const char *msg = os.str().c_str();

        m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), 0, 0, DiagSupportLib::GetExternalName(), msg);
        teDcAnswer ans = GetAnswer(msg, keDlgType_OKCANCEL, keDC_OK);
        if (keDC_CANCEL == ans)
            throw keTR_ABORTED;
    }
    return result;
}


