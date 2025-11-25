//-----------------------------------------------------------------------------
// XSScanSetupTestLIB.cpp
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------

#include <RunTimeData.hxx>
#include <rtts_stubs.h>
#include <TIPattern.hxx>

// Unison includes
#include <UnisonDriver.h>
#include <dev/UTLDigitalSupport.h>

// xseries includes
#include "vector"
#include "map"
#include "set"
#include "XS_Pattern.h"

#define  UNIT_TEST 

#include <unit_test/LtxUtso.h>

#include "tester_struct.h"
#include "XS_ScanShiftData.h"

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

  // <add local helpers here>
}


static int GetNumScanPins(const char *pat_name, const char *pat_base)
{
    if ((pat_name != NULL) && (pat_base != NULL)) {
        const char *ptr = pat_name + strlen(pat_base);
        int npins = 0;
        for (int ii = 0; ii < 4; ii++) {
            int num = *ptr - '0';
            if ((num >= 0) && (num <= 9))
                npins += num;
            ptr++;
        }
        return npins;
    }
    return 0;
}

static int shift_orders[][16] = { 
    { 0, 1, 2, 3, 4, 5, 6, 7, 12, 13, 14, 15, 8, 9, 10, 11 }, 
    { 1, 2, 3, 4, 5, 6, 7, 12, 13, 14, 15, 8, 9, 10, 11, 0 }, 
    { 2, 3, 4, 5, 6, 7, 12, 13, 14, 15, 8, 9, 10, 11, 0, 1 }, 
    { 3, 4, 5, 6, 7, 12, 13, 14, 15, 8, 9, 10, 11, 0, 1, 2 }, 
    { 4, 5, 6, 7, 12, 13, 14, 15, 8, 9, 10, 11, 0, 1, 2, 3 }, 
    { 5, 6, 7, 12, 13, 14, 15, 8, 9, 10, 11, 0, 1, 2, 3, 4 }, 
    { 6, 7, 12, 13, 14, 15, 8, 9, 10, 11, 0, 1, 2, 3, 4, 5 }, 
    { 7, 12, 13, 14, 15, 8, 9, 10, 11, 0, 1, 2, 3, 4, 5, 6 }, 
    { 8, 9, 10, 11, 0, 1, 2, 3, 4, 5, 6, 7, 12, 13, 14, 15 }, 
    { 9, 10, 11, 0, 1, 2, 3, 4, 5, 6, 7, 12, 13, 14, 15, 8 }, 
    { 10, 11, 0, 1, 2, 3, 4, 5, 6, 7, 12, 13, 14, 15, 8, 9 }, 
    { 11, 0, 1, 2, 3, 4, 5, 6, 7, 12, 13, 14, 15, 8, 9, 10 }, 
    { 12, 13, 14, 15, 8, 9, 10, 11, 0, 1, 2, 3, 4, 5, 6, 7 },
    { 13, 14, 15, 8, 9, 10, 11, 0, 1, 2, 3, 4, 5, 6, 7, 12 },
    { 14, 15, 8, 9, 10, 11, 0, 1, 2, 3, 4, 5, 6, 7, 12, 13 },
    { 15, 8, 9, 10, 11, 0, 1, 2, 3, 4, 5, 6, 7, 12, 13, 14 } };

static int CalcFX1Separation(const std::set<int> &pins)
{
    int nshift = 16;
    std::set<int> chans;
    for (auto it1 = pins.begin(); it1 != pins.end(); ++it1)
        chans.insert(*it1 & 0xF);
    for (auto it2 = chans.begin(); it2 != chans.end(); ++it2) {
        int tpin = *it2;
        for (int ii = 1; ii < 16; ii++) {
           if (chans.find(shift_orders[tpin][ii]) != chans.end()) {
               if (ii < nshift)
                   nshift = ii;
           }
        }
    }
    return nshift;
}

static int CalcFX2Separation(int npins, int conf)
{
    if ((conf >= 0) && (conf < (sizeof(ScanShiftOrderArray)/sizeof(ScanShiftOrderArray[0])))) {
        int nshift = ScanShiftOrderArray[conf].num_pins_in_shift;
        if (nshift < 1)
            nshift = (npins == 1) ? 16 : 1;
        return nshift;
    }
    return 16;
}

static int GetRealScanShift(int tpin, int which)
{
    return shift_orders[tpin & 0xF][which];
}

static int CalcExpansion(int dest, int *scan_vecs, int *scan_chain_size, int size, int pin_shift)
{
    for (int ii = 0; ii < size; ii++) {
        if (scan_vecs[ii] == dest) {
            int shift = pin_shift * 3;							// 3 bit cells per pin vector
            int ret = ((scan_chain_size[ii] + (shift - 1)) / shift) + 1;		// extra one for background vector
            return ret;
        }
    }
    return 1;
}

static int CalcPSCANDMask(int pscand)
{
    int mask = 0;
    if (pscand & 0x10)
        mask |= 0xF;
    if (pscand & 0x1000)
        mask |= 0xF00;
    if (pscand & 0x100000)
        mask |= 0xF0000;
    if (pscand & 0x10000000)
        mask |= 0xF000000;
    return mask;
}

TEST(ScanHomogeneousFX2)
{
    static const char *scan_pats[] = {        "PatScan0000", "PatScan0001", "PatScan0002", "PatScan0003", "PatScan0004", "PatScan0011", 
        "PatScan0012", "PatScan0013", "PatScan0014", "PatScan0022", "PatScan0023", "PatScan0024", "PatScan0033", "PatScan0034", 
        "PatScan0044", "PatScan0111", "PatScan0112", "PatScan0113", "PatScan0114", "PatScan0122", "PatScan0123", "PatScan0124", 
        "PatScan0133", "PatScan0134", "PatScan0144", "PatScan0222", "PatScan0223", "PatScan0224", "PatScan0233", "PatScan0234", 
        "PatScan0244", "PatScan0333", "PatScan0334", "PatScan0344", "PatScan0444", "PatScan1111", "PatScan1112", "PatScan1113", 
        "PatScan1114", "PatScan1122", "PatScan1123", "PatScan1124", "PatScan1133", "PatScan1134", "PatScan1144", "PatScan1222", 
        "PatScan1223", "PatScan1224", "PatScan1233", "PatScan1234", "PatScan1244", "PatScan1333", "PatScan1334", "PatScan1344", 
        "PatScan1444", "PatScan2222", "PatScan2223", "PatScan2224", "PatScan2233", "PatScan2234", "PatScan2244", "PatScan2333", 
        "PatScan2334", "PatScan2344", "PatScan2444", "PatScan3333", "PatScan3334", "PatScan3344", "PatScan3444", "PatScan4444" };
    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("FX");
    UTLPatternType scan_pat_type(XS_DPM_PAT, digital_typeid, 1);               // Scan patterns can only be DataRatio 1
    UnitTestSetupObjects utso("ScanPatSetup1");

    for (int pat = 0; pat < sizeof(scan_pats)/sizeof(scan_pats[0]); pat++) {
        const char *ScanPat = scan_pats[pat];
        EVO_TIPattern *tipat = (EVO_TIPattern *)TR_FindSymbol(ScanPat, EV_TI_PATTERN);
        CHECK_ABORT_FAIL(tipat);
        UTL::Pattern upat(ScanPat);
        CHECK(upat.Valid());
        CHECK_EQUAL(upat.GetPatternType(), UTL::PATTERN_SCAN);
        UTLPatternSupport patlv(tipat -> GetTIPatternID());
        CHECK(patlv.Valid());
        CHECK_EQUAL(patlv.GetNumDigitalSlices(), 1);
        UTLDigitalSliceIter dsIter = patlv.GetDigitalSliceIter();
        dsIter.Begin();
        UTLDigitalSlice slice(*dsIter);
        UTLSrcPatVarSupport src_patlv = patlv.GetSourcePatternVar(slice);
        CHECK(src_patlv.Valid());
        int cnt = 0, ii;
        UTLInstrPatVarSupport scanpat_translv = patlv.GetTranslatedPatternVar(slice, scan_pat_type);
        XS_PatternLV *scanpatlv = XS_PatternLVManager::Instance()->GetPatternLV(scanpat_translv.GetID());
        CHECK(scanpatlv != NULL);
        if (scanpatlv != NULL) {
            DIGITAL.ExecutePattern(ScanPat);
		// Check the XRef
            static int scan_vecs[] = { 7, 15, 23 };
            static int scan_chain_size[] = { 100, 64, 128 };
            static int src_vecs[] = { 0, 1, 2, 2, 3, 3, 3, 3, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24 };
            int global_pin_shift = scanpatlv -> GetGlobalScanPinShift();
            int ndest_vecs = scanpatlv -> GetPatternFileSize();
            int nreal_vecs = scanpatlv -> GetPatternSize();
            for (ii = 0; ii < ndest_vecs; ii++) {
                int start, end;
                scanpatlv -> GetDestLoadAddress(ii, start, end);
                int sstart, send;
                scanpatlv -> GetGenericOrigAddress(start, sstart, send);
                CHECK(sstart == src_vecs[ii]);
                if (sstart != src_vecs[ii])
                    fprintf(stdout, "Pattern %s, Dest vec %2d, src vec = %2d, expect %d\n", ScanPat, ii, sstart, src_vecs[ii]);
                int nload = end - start + 1;
                int expect = (pat > 0) ? CalcExpansion(sstart, scan_vecs, scan_chain_size, sizeof(scan_vecs)/sizeof(scan_vecs[0]), global_pin_shift) : 1;
                CHECK(nload == expect);
                if (nload != expect)
                    fprintf(stdout, "Pattern %s, Dest vec %2d, num scan = %2d, expect %d\n", ScanPat, ii, nload, expect);
            }
            int expect_npins = GetNumScanPins(ScanPat, "PatScan") * 2 /* 3 */;		// FX2-16, FX2-32, FXHS
            std::vector<int> scan_pins = src_patlv.GetScanPinList();
            CHECK(scan_pins.size() == expect_npins);
            if (scan_pins.size() != expect_npins)
                fprintf(stdout, "Pattern %s, num scan pins = %zd, expect %d\n", ScanPat, scan_pins.size(), expect_npins);
            std::map<int, std::set<int> > pins_per_bd;
            for (ii = 0; ii < scan_pins.size(); ii++) {
                PinML pinml(UTL_GetPinMLFromPgid(scan_pins[ii]));
                utl_IPinML ipins = UTL_GetInternalPinML(pinml);
                for (utl_IPinMLIter ip1 = ipins.Begin(); !ip1.End(); ++ip1) {
                    int t_pin = (*ip1).GetInstance();
                    int bd = (t_pin / 16) & 0x1F;
                    pins_per_bd[bd].insert(t_pin);
                }
            }
		// validate register setup
            std::map<int, int> board_conf;
            const std::map<int, ScanShiftData> &scan_data = scanpatlv -> GetScanConfiguration();
                for (auto it2 = scan_data.begin(); it2 != scan_data.end(); ++it2) {
                    const ScanShiftData &shift_data = it2 -> second;
			// If this channel is not on a PECHS or PECHD board, skip it.
                    if ((ev_ts -> UserConfig.FX_BoardChan_Map[shift_data.testerChannel] == EVb_PECFX2) || (ev_ts -> UserConfig.FX_BoardChan_Map[shift_data.testerChannel] == EVb_PECHS)) {
                        board_conf[(shift_data.testerChannel / 16) & 0x1F] = shift_data.scanPatgenUsage;
                    for (int patgen = 0; patgen < 4; patgen++) {
                        int t_pin = shift_data.testerChannel + (patgen * 4);
                        int err;
                        int pscan0c = tr_read_int(TPA_0, PSCAN0C, ~t_pin, &err);
                        int expect = shift_data.pscan0c[patgen] & ~0x90101010;
                        CHECK(pscan0c == expect);
                        if (pscan0c != expect)
                            fprintf(stdout, "Pattern %s, t_pin %4d, PSCAN0C = 0x%08X, expect 0x%08X\n", ScanPat, t_pin, pscan0c, expect);
                        int pscan2c = tr_read_int(TPA_0, PSCAN2C, ~t_pin, &err);
                        expect = shift_data.pscan2c[patgen] & ~0x10101010;
                        CHECK(pscan2c == expect);
                        if (pscan2c != expect)
                            fprintf(stdout, "Pattern %s, t_pin %4d, PSCAN2C = 0x%08X, expect 0x%08X\n", ScanPat, t_pin, pscan2c, expect);
                        int pscandl = tr_read_int(TPA_0, PSCAND, ~t_pin, &err) & CalcPSCANDMask(shift_data.pscandLower[patgen]);
                        expect = shift_data.pscandLower[patgen] & ~0x10101010;
                        CHECK(pscandl == expect);
                        if (pscandl != expect)
                            fprintf(stdout, "Pattern %s, t_pin %4d, PSCAND = 0x%08X, expect 0x%08X\n", ScanPat, t_pin, pscandl, expect);
                        if (ev_ts -> UserConfig.FXSlot32ModeChanMap[(t_pin / 16) & 0x1F]) {		// FX2-32 mode
                            int pscandu = tr_read_int(TPA_0, PSCAND, ~t_pin + 512, &err) & CalcPSCANDMask(shift_data.pscandUpper[patgen]);
                            expect = shift_data.pscandUpper[patgen] & ~0x10101010;
                            CHECK(pscandu == expect);
                            if (pscandu != expect)
                                fprintf(stdout, "Pattern %s, t_pin %4d, PSCAND = 0x%08X, expect 0x%08X\n", ScanPat, t_pin + 512, pscandu, expect);
                        }
                    }
                }
            }
            int nshift_per_bd = 16;
		// calculate pin shift
            for (auto it1 = pins_per_bd.begin(); it1 != pins_per_bd.end(); ++it1) {
                int tpin = it1 -> first * 16;
                int nshift = ((ev_ts -> UserConfig.FX_BoardChan_Map[tpin] == EVb_PECFX2) || (ev_ts -> UserConfig.FX_BoardChan_Map[tpin] == EVb_PECHS)) ? CalcFX2Separation(it1 -> second.size(), board_conf[(tpin / 16) & 0x1F]) : CalcFX1Separation(it1 -> second);
                if (nshift < nshift_per_bd)
                    nshift_per_bd = nshift;
            }
		// validate shift order
            for (ii = 0; ii < scan_pins.size(); ii++) {
                PinML pinml(UTL_GetPinMLFromPgid(scan_pins[ii]));
                utl_IPinML ipins = UTL_GetInternalPinML(pinml);
                for (utl_IPinMLIter ip1 = ipins.Begin(); !ip1.End(); ++ip1) {
                    std::vector<int> scan_shift_order = scanpatlv -> GetScanShiftOrder(UTL_GetPinMFromPgid(scan_pins[ii]), (*ip1).GetSite());
                    int t_pin = (*ip1).GetInstance();
                    int bd = (t_pin / 16) & 0x1F;
                    CHECK(scan_shift_order.size() >= nshift_per_bd);
                    if (scan_shift_order.size() < nshift_per_bd)
                        fprintf(stdout, "Pattern %s, tpin %3d, scan_shift_order.size() == %zd, expect %d or greater\n", ScanPat, t_pin, scan_shift_order.size(), nshift_per_bd);
                    if ((ev_ts -> UserConfig.FX_BoardChan_Map[t_pin] == EVb_PECFX2) || (ev_ts -> UserConfig.FX_BoardChan_Map[t_pin] == EVb_PECHS)) {
                        CHECK(board_conf.find(bd) != board_conf.end());
                        if (board_conf.find(bd) != board_conf.end()) {
                            const ScanShiftOrderDataRec &shift_rec = ScanShiftOrderArray[board_conf[bd]];
                            if (shift_rec.num_pins_in_shift > 0) {
                                int shift_chan = 0;
                                int offs = 0;
                                int chan = scan_shift_order[0] & 0xF;
                                for (int zz = 0; zz < shift_rec.num_scan_pins; zz++) {
                                    for (int yy = 0; yy < shift_rec.num_pins_in_shift; yy++) {
                                        if (shift_rec.scan_pins_array[zz][yy] == chan) {
                                            shift_chan = zz;
                                            offs = yy;
                                            break;
                                        }
                                    }
                                }
                                for (int chan = 0; chan < scan_shift_order.size(); chan++) {
                                    int expect = (bd * 16) + shift_rec.scan_pins_array[shift_chan][(chan + offs) % shift_rec.num_pins_in_shift];
                                    CHECK(scan_shift_order[chan] == expect);
                                    if (scan_shift_order[chan] != expect)
                                        fprintf(stdout, "Pattern %s, tpin %3d, scan_shift_order[%d] = %3d, expect %d\n", ScanPat, t_pin, chan, scan_shift_order[chan], expect);
                                }
                            }
                            else {
                                for (int chan = 0; chan < nshift_per_bd; chan++) {
                                    int expect = (bd * 16) + GetRealScanShift(t_pin, chan);
                                    CHECK(scan_shift_order[chan] == expect);
                                    if (scan_shift_order[chan] != expect)
                                        fprintf(stdout, "Pattern %s, tpin %3d, scan_shift_order[%d] = %3d, expect %d\n", ScanPat, t_pin, chan, scan_shift_order[chan], expect);
                                }
                            }
                        }
                    }
                    else { 
                        for (int chan = 0; chan < nshift_per_bd; chan++) {
                            int expect = (bd * 16) + GetRealScanShift(t_pin, chan);
                            CHECK(scan_shift_order[chan] == expect);
                            if (scan_shift_order[chan] != expect)
                                fprintf(stdout, "Pattern %s, tpin %3d, scan_shift_order[%d] = %3d, expect %d\n", ScanPat, t_pin, chan, scan_shift_order[chan], expect);
                        }
                    }
                }
            }
        }
    }
}

TEST(ScanHomogeneous)
{
    static const char *scan_pats[] = { "PatScanHM0001", "PatScanHM0004",  "PatScanHM0011",  "PatScanHM0044",  "PatScanHM0111",  "PatScanHM0444",  "PatScanHM1111",  "PatScanHM4444" };

    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("FX");
    UTLPatternType scan_pat_type(XS_DPM_PAT, digital_typeid, 1);               // Scan patterns can only be DataRatio 1
    UnitTestSetupObjects utso("ScanPatSetup1");

    for (int pat = 0; pat < sizeof(scan_pats)/sizeof(scan_pats[0]); pat++) {
        const char *ScanPat = scan_pats[pat];
        EVO_TIPattern *tipat = (EVO_TIPattern *)TR_FindSymbol(ScanPat, EV_TI_PATTERN);
        CHECK_ABORT_FAIL(tipat);
        UTL::Pattern upat(ScanPat);
        CHECK(upat.Valid());
        CHECK_EQUAL(upat.GetPatternType(), UTL::PATTERN_SCAN);
        UTLPatternSupport patlv(tipat -> GetTIPatternID());
        CHECK(patlv.Valid());
        CHECK_EQUAL(patlv.GetNumDigitalSlices(), 1);
        UTLDigitalSliceIter dsIter = patlv.GetDigitalSliceIter();
        dsIter.Begin();
        UTLDigitalSlice slice(*dsIter);
        UTLSrcPatVarSupport src_patlv = patlv.GetSourcePatternVar(slice);
        CHECK(src_patlv.Valid());
        int cnt = 0, ii;
        UTLInstrPatVarSupport scanpat_translv = patlv.GetTranslatedPatternVar(slice, scan_pat_type);
        XS_PatternLV *scanpatlv = XS_PatternLVManager::Instance()->GetPatternLV(scanpat_translv.GetID());
        CHECK(scanpatlv != NULL);
        if (scanpatlv != NULL) {
            DIGITAL.ExecutePattern(ScanPat);
		// Check the XRef
            static int scan_vecs[] = { 7, 15, 23 };
            static int scan_chain_size[] = { 100, 64, 128 };
            static int src_vecs[] = { 0, 1, 2, 2, 3, 3, 3, 3, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24 };
            int global_pin_shift = scanpatlv -> GetGlobalScanPinShift();
            int ndest_vecs = scanpatlv -> GetPatternFileSize();
            int nreal_vecs = scanpatlv -> GetPatternSize();
            for (ii = 0; ii < ndest_vecs; ii++) {
                int start, end;
                scanpatlv -> GetDestLoadAddress(ii, start, end);
                int sstart, send;
                scanpatlv -> GetGenericOrigAddress(start, sstart, send);
                CHECK(sstart == src_vecs[ii]);
                if (sstart != src_vecs[ii])
                    fprintf(stdout, "Pattern %s, Dest vec %2d, src vec = %2d, expect %d\n", ScanPat, ii, sstart, src_vecs[ii]);
                int nload = end - start + 1;
                int expect = CalcExpansion(sstart, scan_vecs, scan_chain_size, sizeof(scan_vecs)/sizeof(scan_vecs[0]), global_pin_shift);
                CHECK(nload == expect);
                if (nload != expect)
                    fprintf(stdout, "Pattern %s, Dest vec %2d, num scan = %2d, expect %d\n", ScanPat, ii, nload, expect);
            }
            int expect_npins = GetNumScanPins(ScanPat, "PatScanHM") * 4 /* 5 */;		// FX1, FX2-16, FX2-32, FXHS, FXHV
            std::vector<int> scan_pins = src_patlv.GetScanPinList();
            CHECK(scan_pins.size() == expect_npins);
            if (scan_pins.size() != expect_npins)
                fprintf(stdout, "Pattern %s, num scan pins = %zd, expect %d\n", ScanPat, scan_pins.size(), expect_npins);
            std::map<int, std::set<int> > pins_per_bd;
            for (ii = 0; ii < scan_pins.size(); ii++) {
                PinML pinml(UTL_GetPinMLFromPgid(scan_pins[ii]));
                utl_IPinML ipins = UTL_GetInternalPinML(pinml);
                for (utl_IPinMLIter ip1 = ipins.Begin(); !ip1.End(); ++ip1) {
                    int t_pin = (*ip1).GetInstance();
                    int bd = (t_pin / 16) & 0x1F;
                    pins_per_bd[bd].insert(t_pin);
                }
            }
            std::map<int, int> board_conf;
            const std::map<int, ScanShiftData> &scan_data = scanpatlv -> GetScanConfiguration();
            for (auto it3 = scan_data.begin(); it3 != scan_data.end(); ++it3) {
                 const ScanShiftData &shift_data = it3 -> second;
                 if ((ev_ts -> UserConfig.FX_BoardChan_Map[shift_data.testerChannel] == EVb_PECFX2) || (ev_ts -> UserConfig.FX_BoardChan_Map[shift_data.testerChannel] == EVb_PECHS)) {
			// If this channel is not on a PECHS or PECHD board, skip it.
                     board_conf[(shift_data.testerChannel / 16) & 0x1F] = shift_data.scanPatgenUsage;
                 }
            }
            int nshift_per_bd = 16;
		// calculate pin shift
            for (auto it1 = pins_per_bd.begin(); it1 != pins_per_bd.end(); ++it1) {
                int tpin = it1 -> first * 16;
                int nshift = ((ev_ts -> UserConfig.FX_BoardChan_Map[tpin] == EVb_PECFX2) || (ev_ts -> UserConfig.FX_BoardChan_Map[tpin] == EVb_PECHS)) ? CalcFX2Separation(it1 -> second.size(), board_conf[(tpin / 16) & 0x1F]) : CalcFX1Separation(it1 -> second);
                if (nshift < nshift_per_bd)
                    nshift_per_bd = nshift;
            }
		// validate register setup
            for (auto it2 = scan_data.begin(); it2 != scan_data.end(); ++it2) {
                const ScanShiftData &shift_data = it2 -> second;
			// If this channel is not on a PECHS or PECHD board, skip it.
                if ((ev_ts -> UserConfig.FX_BoardChan_Map[shift_data.testerChannel] == EVb_PECFX2) || (ev_ts -> UserConfig.FX_BoardChan_Map[shift_data.testerChannel] == EVb_PECHS)) {
                    for (int patgen = 0; patgen < 4; patgen++) {
                        int t_pin = shift_data.testerChannel + (patgen * 4);
                        int err;
                        int pscan0c = tr_read_int(TPA_0, PSCAN0C, ~t_pin, &err);
                        int expect = shift_data.pscan0c[patgen] & ~0x90101010;
                        CHECK(pscan0c == expect);
                        if (pscan0c != expect)
                            fprintf(stdout, "Pattern %s, t_pin %4d, PSCAN0C = 0x%08X, expect 0x%08X\n", ScanPat, t_pin, pscan0c, expect);
                        int pscan2c = tr_read_int(TPA_0, PSCAN2C, ~t_pin, &err);
                        expect = shift_data.pscan2c[patgen] & ~0x10101010;
                        CHECK(pscan2c == expect);
                        if (pscan2c != expect)
                            fprintf(stdout, "Pattern %s, t_pin %4d, PSCAN2C = 0x%08X, expect 0x%08X\n", ScanPat, t_pin, pscan2c, expect);
                        int pscandl = tr_read_int(TPA_0, PSCAND, ~t_pin, &err) & CalcPSCANDMask(shift_data.pscandLower[patgen]);
                        expect = shift_data.pscandLower[patgen] & ~0x10101010;
                        CHECK(pscandl == expect);
                        if (pscandl != expect)
                            fprintf(stdout, "Pattern %s, t_pin %4d, PSCAND = 0x%08X, expect 0x%08X\n", ScanPat, t_pin, pscandl, expect);
                        if (ev_ts -> UserConfig.FXSlot32ModeChanMap[(t_pin / 16) & 0x1F]) {		// FX2-32 mode
                            int pscandu = tr_read_int(TPA_0, PSCAND, ~t_pin + 512, &err) & CalcPSCANDMask(shift_data.pscandUpper[patgen]);
                            expect = shift_data.pscandUpper[patgen] & ~0x10101010;
                            CHECK(pscandu == expect);
                            if (pscandu != expect)
                                fprintf(stdout, "Pattern %s, t_pin %4d, PSCAND = 0x%08X, expect 0x%08X\n", ScanPat, t_pin + 512, pscandu, expect);
                        }
                    }
                }
            }
		// validate shift order
            for (ii = 0; ii < scan_pins.size(); ii++) {
                PinML pinml(UTL_GetPinMLFromPgid(scan_pins[ii]));
                utl_IPinML ipins = UTL_GetInternalPinML(pinml);
                for (utl_IPinMLIter ip1 = ipins.Begin(); !ip1.End(); ++ip1) {
                    std::vector<int> scan_shift_order = scanpatlv -> GetScanShiftOrder(UTL_GetPinMFromPgid(scan_pins[ii]), (*ip1).GetSite());
                    int t_pin = (*ip1).GetInstance();
                    int bd = (t_pin / 16) & 0x1F;
                    CHECK(scan_shift_order.size() >= nshift_per_bd);
                    if (scan_shift_order.size() < nshift_per_bd)
                        fprintf(stdout, "Pattern %s, tpin %3d, scan_shift_order.size() == %zd, expect %d or greater\n", ScanPat, t_pin, scan_shift_order.size(), nshift_per_bd);
                    if ((ev_ts -> UserConfig.FX_BoardChan_Map[t_pin] == EVb_PECFX2) || (ev_ts -> UserConfig.FX_BoardChan_Map[t_pin] == EVb_PECHS)) {
                        CHECK(board_conf.find(bd) != board_conf.end());
                        if (board_conf.find(bd) != board_conf.end()) {
                            const ScanShiftOrderDataRec &shift_rec = ScanShiftOrderArray[board_conf[bd]];
                            if (shift_rec.num_pins_in_shift > 0) {
                                int shift_chan = 0;
                                int offs = 0;
                                int chan = scan_shift_order[0] & 0xF;
                                for (int zz = 0; zz < shift_rec.num_scan_pins; zz++) {
                                    for (int yy = 0; yy < shift_rec.num_pins_in_shift; yy++) {
                                        if (shift_rec.scan_pins_array[zz][yy] == chan) {
                                            shift_chan = zz;
                                            offs = yy;
                                            break;
                                        }
                                    }
                                }
                                for (int chan = 0; chan < scan_shift_order.size(); chan++) {
                                    int expect = (bd * 16) + shift_rec.scan_pins_array[shift_chan][(chan + offs) % shift_rec.num_pins_in_shift];
                                    CHECK(scan_shift_order[chan] == expect);
                                    if (scan_shift_order[chan] != expect)
                                        fprintf(stdout, "Pattern %s, tpin %3d, scan_shift_order[%d] = %3d, expect %d\n", ScanPat, t_pin, chan, scan_shift_order[chan], expect);
                                }
                            }
                            else {
                                for (int chan = 0; chan < nshift_per_bd; chan++) {
                                    int expect = (bd * 16) + GetRealScanShift(t_pin, chan);
                                    CHECK(scan_shift_order[chan] == expect);
                                    if (scan_shift_order[chan] != expect)
                                        fprintf(stdout, "Pattern %s, tpin %3d, scan_shift_order[%d] = %3d, expect %d\n", ScanPat, t_pin, chan, scan_shift_order[chan], expect);
                                }
                            }
                        }
                    }
                    else { 
                        for (int chan = 0; chan < nshift_per_bd; chan++) {
                            int expect = (bd * 16) + GetRealScanShift(t_pin, chan);
                            CHECK(scan_shift_order[chan] == expect);
                            if (scan_shift_order[chan] != expect)
                                fprintf(stdout, "Pattern %s, tpin %3d, scan_shift_order[%d] = %3d, expect %d\n", ScanPat, t_pin, chan, scan_shift_order[chan], expect);
                        }
                    }
                }
            }
        }
    }
}

TEST(ScanMixed)
{
    static const char *scan_pats[] = { "PatScanMix3", "PatScanMix6",  "PatScanMix13",  "PatScanMix26" };

    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("FX");
    UTLPatternType scan_pat_type(XS_DPM_PAT, digital_typeid, 1);               // Scan patterns can only be DataRatio 1
    UnitTestSetupObjects utso("ScanPatSetup1");

    for (int pat = 0; pat < sizeof(scan_pats)/sizeof(scan_pats[0]); pat++) {
        const char *ScanPat = scan_pats[pat];
        EVO_TIPattern *tipat = (EVO_TIPattern *)TR_FindSymbol(ScanPat, EV_TI_PATTERN);
        CHECK_ABORT_FAIL(tipat);
        UTL::Pattern upat(ScanPat);
        CHECK(upat.Valid());
        CHECK_EQUAL(upat.GetPatternType(), UTL::PATTERN_SCAN);
        UTLPatternSupport patlv(tipat -> GetTIPatternID());
        CHECK(patlv.Valid());
        CHECK_EQUAL(patlv.GetNumDigitalSlices(), 1);
        UTLDigitalSliceIter dsIter = patlv.GetDigitalSliceIter();
        dsIter.Begin();
        UTLDigitalSlice slice(*dsIter);
        UTLSrcPatVarSupport src_patlv = patlv.GetSourcePatternVar(slice);
        CHECK(src_patlv.Valid());
        int cnt = 0, ii;
        UTLInstrPatVarSupport scanpat_translv = patlv.GetTranslatedPatternVar(slice, scan_pat_type);
        XS_PatternLV *scanpatlv = XS_PatternLVManager::Instance()->GetPatternLV(scanpat_translv.GetID());
        CHECK(scanpatlv != NULL);
        if (scanpatlv != NULL) {
            DIGITAL.ExecutePattern(ScanPat);
		// Check the XRef
            static int scan_vecs[] = { 7, 15, 23 };
            static int scan_chain_size[] = { 100, 64, 128 };
            static int src_vecs[] = { 0, 1, 2, 2, 3, 3, 3, 3, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24 };
            int global_pin_shift = scanpatlv -> GetGlobalScanPinShift();
            int ndest_vecs = scanpatlv -> GetPatternFileSize();
            int nreal_vecs = scanpatlv -> GetPatternSize();
            for (ii = 0; ii < ndest_vecs; ii++) {
                int start, end;
                scanpatlv -> GetDestLoadAddress(ii, start, end);
                int sstart, send;
                scanpatlv -> GetGenericOrigAddress(start, sstart, send);
                CHECK(sstart == src_vecs[ii]);
                if (sstart != src_vecs[ii])
                    fprintf(stdout, "Pattern %s, Dest vec %2d, src vec = %2d, expect %d\n", ScanPat, ii, sstart, src_vecs[ii]);
                int nload = end - start + 1;
                int expect = CalcExpansion(sstart, scan_vecs, scan_chain_size, sizeof(scan_vecs)/sizeof(scan_vecs[0]), global_pin_shift);
                CHECK(nload == expect);
                if (nload != expect)
                    fprintf(stdout, "Pattern %s, Dest vec %2d, num scan = %2d, expect %d\n", ScanPat, ii, nload, expect);
            }
            static int num_scans[] = { 1, 2, 5, 11 };	/* 3, 6, 13, 26 */
            int expect_npins = num_scans[pat];
            std::vector<int> scan_pins = src_patlv.GetScanPinList();
            CHECK(scan_pins.size() == expect_npins);
            if (scan_pins.size() != expect_npins)
                fprintf(stdout, "Pattern %s, num scan pins = %zd, expect %d\n", ScanPat, scan_pins.size(), expect_npins);
            std::map<int, std::set<int> > pins_per_bd;
            for (ii = 0; ii < scan_pins.size(); ii++) {
                PinML pinml(UTL_GetPinMLFromPgid(scan_pins[ii]));
                utl_IPinML ipins = UTL_GetInternalPinML(pinml);
                for (utl_IPinMLIter ip1 = ipins.Begin(); !ip1.End(); ++ip1) {
                    int t_pin = (*ip1).GetInstance();
                    int bd = (t_pin / 16) & 0x1F;
                    pins_per_bd[bd].insert(t_pin);
                }
            }
            std::map<int, int> board_conf;
            const std::map<int, ScanShiftData> &scan_data = scanpatlv -> GetScanConfiguration();
            for (auto it3 = scan_data.begin(); it3 != scan_data.end(); ++it3) {
                 const ScanShiftData &shift_data = it3 -> second;
                 if ((ev_ts -> UserConfig.FX_BoardChan_Map[shift_data.testerChannel] == EVb_PECFX2) || (ev_ts -> UserConfig.FX_BoardChan_Map[shift_data.testerChannel] == EVb_PECHS)) {
			// If this channel is not on a PECHS or PECHD board, skip it.
                     board_conf[(shift_data.testerChannel / 16) & 0x1F] = shift_data.scanPatgenUsage;
                 }
            }
            int nshift_per_bd = 16;
		// calculate pin shift
            for (auto it1 = pins_per_bd.begin(); it1 != pins_per_bd.end(); ++it1) {
                int tpin = it1 -> first * 16;
                int nshift = ((ev_ts -> UserConfig.FX_BoardChan_Map[tpin] == EVb_PECFX2) || (ev_ts -> UserConfig.FX_BoardChan_Map[tpin] == EVb_PECHS)) ? CalcFX2Separation(it1 -> second.size(), board_conf[(tpin / 16) & 0x1F]) : CalcFX1Separation(it1 -> second);
                if (nshift < nshift_per_bd)
                    nshift_per_bd = nshift;
            }
		// validate register setup
            for (auto it2 = scan_data.begin(); it2 != scan_data.end(); ++it2) {
                const ScanShiftData &shift_data = it2 -> second;
			// If this channel is not on a PECHS or PECHD board, skip it.
                if ((ev_ts -> UserConfig.FX_BoardChan_Map[shift_data.testerChannel] == EVb_PECFX2) || (ev_ts -> UserConfig.FX_BoardChan_Map[shift_data.testerChannel] == EVb_PECHS)) {
                        board_conf[(shift_data.testerChannel / 16) & 0x1F] = shift_data.scanPatgenUsage;
                    for (int patgen = 0; patgen < 4; patgen++) {
                        int t_pin = shift_data.testerChannel + (patgen * 4);
                        int err;
                        int pscan0c = tr_read_int(TPA_0, PSCAN0C, ~t_pin, &err);
                        int expect = shift_data.pscan0c[patgen] & ~0x90101010;
                        CHECK(pscan0c == expect);
                        if (pscan0c != expect)
                            fprintf(stdout, "Pattern %s, t_pin %4d, PSCAN0C = 0x%08X, expect 0x%08X\n", ScanPat, t_pin, pscan0c, expect);
                        int pscan2c = tr_read_int(TPA_0, PSCAN2C, ~t_pin, &err);
                        expect = shift_data.pscan2c[patgen] & ~0x10101010;
                        CHECK(pscan2c == expect);
                        if (pscan2c != expect)
                            fprintf(stdout, "Pattern %s, t_pin %4d, PSCAN2C = 0x%08X, expect 0x%08X\n", ScanPat, t_pin, pscan2c, expect);
                        int pscandl = tr_read_int(TPA_0, PSCAND, ~t_pin, &err) & CalcPSCANDMask(shift_data.pscandLower[patgen]);
                        expect = shift_data.pscandLower[patgen] & ~0x10101010;
                        CHECK(pscandl == expect);
                        if (pscandl != expect)
                            fprintf(stdout, "Pattern %s, t_pin %4d, PSCAND = 0x%08X, expect 0x%08X\n", ScanPat, t_pin, pscandl, expect);
                        if (ev_ts -> UserConfig.FXSlot32ModeChanMap[(t_pin / 16) & 0x1F]) {		// FX2-32 mode
                            int pscandu = tr_read_int(TPA_0, PSCAND, ~t_pin + 512, &err) & CalcPSCANDMask(shift_data.pscandUpper[patgen]);
                            expect = shift_data.pscandUpper[patgen] & ~0x10101010;
                            CHECK(pscandu == expect);
                            if (pscandu != expect)
                                fprintf(stdout, "Pattern %s, t_pin %4d, PSCAND = 0x%08X, expect 0x%08X\n", ScanPat, t_pin + 512, pscandu, expect);
                        }
                    }
                }
            }
		// validate shift order
            for (ii = 0; ii < scan_pins.size(); ii++) {
                PinML pinml(UTL_GetPinMLFromPgid(scan_pins[ii]));
                utl_IPinML ipins = UTL_GetInternalPinML(pinml);
                for (utl_IPinMLIter ip1 = ipins.Begin(); !ip1.End(); ++ip1) {
                    std::vector<int> scan_shift_order = scanpatlv -> GetScanShiftOrder(UTL_GetPinMFromPgid(scan_pins[ii]), (*ip1).GetSite());
                    int t_pin = (*ip1).GetInstance();
                    int bd = (t_pin / 16) & 0x1F;
                    CHECK(scan_shift_order.size() >= nshift_per_bd);
                    if (scan_shift_order.size() < nshift_per_bd)
                        fprintf(stdout, "Pattern %s, tpin %3d, scan_shift_order.size() == %zd, expect %d or greater\n", ScanPat, t_pin, scan_shift_order.size(), nshift_per_bd);
                    if ((ev_ts -> UserConfig.FX_BoardChan_Map[t_pin] == EVb_PECFX2) || (ev_ts -> UserConfig.FX_BoardChan_Map[t_pin] == EVb_PECHS)) {
                        CHECK(board_conf.find(bd) != board_conf.end());
                        if (board_conf.find(bd) != board_conf.end()) {
                            const ScanShiftOrderDataRec &shift_rec = ScanShiftOrderArray[board_conf[bd]];
                            if (shift_rec.num_pins_in_shift > 0) {
                                int shift_chan = 0;
                                int offs = 0;
                                int chan = scan_shift_order[0] & 0xF;
                                for (int zz = 0; zz < shift_rec.num_scan_pins; zz++) {
                                    for (int yy = 0; yy < shift_rec.num_pins_in_shift; yy++) {
                                        if (shift_rec.scan_pins_array[zz][yy] == chan) {
                                            shift_chan = zz;
                                            offs = yy;
                                            break;
                                        }
                                    }
                                }
                                for (int chan = 0; chan < scan_shift_order.size(); chan++) {
                                    int expect = (bd * 16) + shift_rec.scan_pins_array[shift_chan][(chan + offs) % shift_rec.num_pins_in_shift];
                                    CHECK(scan_shift_order[chan] == expect);
                                    if (scan_shift_order[chan] != expect)
                                        fprintf(stdout, "Pattern %s, tpin %3d, scan_shift_order[%d] = %3d, expect %d\n", ScanPat, t_pin, chan, scan_shift_order[chan], expect);
                                }
                            }
                            else {
                                for (int chan = 0; chan < nshift_per_bd; chan++) {
                                    int expect = (bd * 16) + GetRealScanShift(t_pin, chan);
                                    CHECK(scan_shift_order[chan] == expect);
                                    if (scan_shift_order[chan] != expect)
                                        fprintf(stdout, "Pattern %s, tpin %3d, scan_shift_order[%d] = %3d, expect %d\n", ScanPat, t_pin, chan, scan_shift_order[chan], expect);
                                }
                            }
                        }
                    }
                    else { 
                        for (int chan = 0; chan < nshift_per_bd; chan++) {
                            int expect = (bd * 16) + GetRealScanShift(t_pin, chan);
                            CHECK(scan_shift_order[chan] == expect);
                            if (scan_shift_order[chan] != expect)
                                fprintf(stdout, "Pattern %s, tpin %3d, scan_shift_order[%d] = %3d, expect %d\n", ScanPat, t_pin, chan, scan_shift_order[chan], expect);
                        }
                    }
                }
            }
        }
    }
}


