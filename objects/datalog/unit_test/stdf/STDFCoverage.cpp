#define BOOST_TEST_MODULE DatalogEmulateTest
#undef TC
#undef V3

#include "unit_test/BoostTestSut.h"
#include <boost/foreach.hpp>
#include <STDFv4Reader.h>

#include "TestProg.hxx"
#include "mtplib/evx_arch_name.hxx"
#include "dlfcn.h"
#include "UTL_MidData.h"
#include "UtlDatalogMethod.h"
#include "Unison.h"
#include "BaseObjSupport.h"

#include <dev/UTL_ModelSupport.h>
#include <dev/UTLDriverManager.h>
#include <UTL_ModelInterface.h>

#include <sstream>

namespace stdf = LTXC::STDFv4;

BOOST_AUTO_TEST_SUITE(Coverage)

BOOST_AUTO_TEST_CASE(Records)
{
    using namespace stdf;
    std::stringstream strm;

    // enable datalog
    EV_CURTP -> SetDlogFilter(EV_FILTER_ON);

    UTLDatalogMethod::SetOutputStream(0, strm);
    UTLDatalogMethod::EnableDatalogMethod(0, true, false);

    UTLDatalogMethod::DoStartOfTest();
    stdf::Reader reader(strm);

    stdf::Reader::record_ptr_type cur;

    // Read and ignore all starting records
    while (!reader.eof() && (cur = reader.NextRecord())) ;

    reader.strm().clear();

    std::map<stdf::Record::TYPES,std::function<void(stdf::Record const & base)>> recordTests;

    // ATR
    {
        recordTests[stdf::Record::TYPES::ATR] = [](stdf::Record const & base) {
            auto & rec = base.Get<stdf::ATR_struct>();
            ATR_struct cRec;
            cRec.MOD_TIM = 5;
            cRec.CMD_LINE = "Hello, world";
            BOOST_CHECK(rec.Diff(cRec, std::cerr));
        };

        STDFV4_ATR rec;
        rec.SetInfo("Hello, world", 5);
        STDFV4Interface::Write(rec);
    }

    // VUR
    {
        recordTests[stdf::Record::TYPES::VUR] = [](stdf::Record const & base) {
            auto & rec = base.Get<stdf::VUR_struct>();
            VUR_struct cRec;
            cRec.UPD_CNT = 2;
            cRec.UPD_NAM = std::vector<std::string> { "Scan:2007.1", "Memory:2010.1" };
            BOOST_CHECK(rec.Diff(cRec, std::cerr));
        };

        STDFV4_VUR rec { STDFV4_VUR::V4_SCAN_MEM };
        STDFV4Interface::Write(rec);
    }

    // MIR
    {
        recordTests[stdf::Record::TYPES::MIR] = [](stdf::Record const & base) {
            auto & rec = base.Get<stdf::MIR_struct>();
            MIR_struct cRec;
            cRec.SETUP_T  = 1;
            cRec.START_T  = 2;
            cRec.STAT_NUM = 3;
            cRec.MODE_COD = 'a';
            cRec.RTST_COD = 'b';
            cRec.PROT_COD = 'c';
            cRec.BURN_TIM = 4;
            cRec.CMOD_COD = 'd';
            cRec.LOT_ID   = "LOT_ID";
            cRec.PART_TYP = "PART_TYPE";
            cRec.NODE_NAM = "NODE_NAME";
            cRec.TSTR_TYP = "TESTER_TYPE";
            cRec.JOB_NAM  = "JOB_NAME";
            cRec.JOB_REV  = "JOB_REVISION";
            cRec.SBLOT_ID = "SUBLOT_ID";
            cRec.OPER_NAM = "OPERATOR_NAME";
            cRec.EXEC_TYP = "EXEC_TYPE";
            cRec.EXEC_VER = "EXEC_VERSION";
            cRec.TEST_COD = "TEST_CODE";
            cRec.TST_TEMP = "TEST_TEMP";
            cRec.USER_TXT = "USER_TEXT";
            cRec.AUX_FILE = "AUX_FILE";
            cRec.PKG_TYP  = "PACKAGE_TYPE";
            cRec.FAMLY_ID = "FAMILY_ID";
            cRec.DATE_COD = "DATE_CODE";
            cRec.FACIL_ID = "FACILITY_ID";
            cRec.FLOOR_ID = "FLOOR_ID";
            cRec.PROC_ID  = "PROCESS_ID";
            cRec.OPER_FRQ = "OPERATION_FREQ";
            cRec.SPEC_NAM = "SPEC_NAME";
            cRec.SPEC_VER = "SPEC_VERSION";
            cRec.FLOW_ID  = "FLOW_ID";
            cRec.SETUP_ID = "SETUP_ID";
            cRec.DSGN_REV = "DESIGN_REV";
            cRec.ENG_ID   = "ENG_LOT_ID";
            cRec.ROM_COD  = "ROM_CODE";
            cRec.SERL_NUM = "TESTER_SN";
            cRec.SUPR_NAM = "SUPERVISOR";

            BOOST_CHECK(rec.Diff(cRec, std::cerr));
        };

        STDFV4_MIR rec;
        rec.SetInfo(1,2,3);
        rec.SetCodes('a','b','c','d');
        rec.SetBurnInTime(4);

        rec.SetField(STDFV4_MIR::LOT_ID, "LOT_ID");
        rec.SetField(STDFV4_MIR::PART_TYPE, "PART_TYPE");
        rec.SetField(STDFV4_MIR::NODE_NAME, "NODE_NAME");
        rec.SetField(STDFV4_MIR::TESTER_TYPE, "TESTER_TYPE");
        rec.SetField(STDFV4_MIR::JOB_NAME, "JOB_NAME");
        rec.SetField(STDFV4_MIR::JOB_REVISION, "JOB_REVISION");
        rec.SetField(STDFV4_MIR::SUBLOT_ID, "SUBLOT_ID");
        rec.SetField(STDFV4_MIR::OPERATOR_NAME, "OPERATOR_NAME");
        rec.SetField(STDFV4_MIR::EXEC_TYPE, "EXEC_TYPE");
        rec.SetField(STDFV4_MIR::EXEC_VERSION, "EXEC_VERSION");
        rec.SetField(STDFV4_MIR::TEST_CODE, "TEST_CODE");
        rec.SetField(STDFV4_MIR::TEST_TEMP, "TEST_TEMP");
        rec.SetField(STDFV4_MIR::USER_TEXT, "USER_TEXT");
        rec.SetField(STDFV4_MIR::AUX_FILE, "AUX_FILE");
        rec.SetField(STDFV4_MIR::PACKAGE_TYPE, "PACKAGE_TYPE");
        rec.SetField(STDFV4_MIR::FAMILY_ID, "FAMILY_ID");
        rec.SetField(STDFV4_MIR::DATE_CODE, "DATE_CODE");
        rec.SetField(STDFV4_MIR::FACILITY_ID, "FACILITY_ID");
        rec.SetField(STDFV4_MIR::FLOOR_ID, "FLOOR_ID");
        rec.SetField(STDFV4_MIR::PROCESS_ID, "PROCESS_ID");
        rec.SetField(STDFV4_MIR::OPERATION_FREQ, "OPERATION_FREQ");
        rec.SetField(STDFV4_MIR::SPEC_NAME, "SPEC_NAME");
        rec.SetField(STDFV4_MIR::SPEC_VERSION, "SPEC_VERSION");
        rec.SetField(STDFV4_MIR::FLOW_ID, "FLOW_ID");
        rec.SetField(STDFV4_MIR::SETUP_ID, "SETUP_ID");
        rec.SetField(STDFV4_MIR::DESIGN_REV, "DESIGN_REV");
        rec.SetField(STDFV4_MIR::ENG_LOT_ID, "ENG_LOT_ID");
        rec.SetField(STDFV4_MIR::ROM_CODE, "ROM_CODE");
        rec.SetField(STDFV4_MIR::TESTER_SN, "TESTER_SN");
        rec.SetField(STDFV4_MIR::SUPERVISOR, "SUPERVISOR");
        STDFV4Interface::Write(rec);
    }

    // RDR
    {
        recordTests[stdf::Record::TYPES::RDR] = [](stdf::Record const & base) {
            auto & rec = base.Get<stdf::RDR_struct>();
            RDR_struct cRec;
            cRec.NUM_BINS = 2;
            cRec.RTST_BIN = _kxu2 { 1, 2 };
            BOOST_CHECK(rec.Diff(cRec, std::cerr));
        };

        STDFV4_RDR rec;
        rec.SetHWBins(IntS1D(3,4));
        ObjectS1D bins(2);
        bins[0] = "Pass_10MHz";
        bins[1] = "Pass_1MHz";
        rec.SetBins(bins);
        STDFV4Interface::Write(rec);
    }

    // SDR
    {
        recordTests[stdf::Record::TYPES::SDR] = [](stdf::Record const & base) {
            auto & rec = base.Get<stdf::SDR_struct>();
            SDR_struct cRec;
            cRec.HEAD_NUM = 42;
            cRec.SITE_GRP = 2;
            cRec.SITE_CNT = 2;
            cRec.SITE_NUM = {1, 2};
            cRec.HAND_TYP = "HANDLER_typ";
            cRec.HAND_ID  = "HANDLER_id";
            cRec.CARD_TYP = "PROBE_CARD_typ";
            cRec.CARD_ID  = "PROBE_CARD_id";
            cRec.LOAD_TYP = "LOAD_BOARD_typ";
            cRec.LOAD_ID  = "LOAD_BOARD_id";
            cRec.DIB_TYP  = "DIB_BOARD_typ";
            cRec.DIB_ID   = "DIB_BOARD_id";
            cRec.CABL_TYP = "CABLE_typ";
            cRec.CABL_ID  = "CABLE_id";
            cRec.CONT_TYP = "CONTACTOR_typ";
            cRec.CONT_ID  = "CONTACTOR_id";
            cRec.LASR_TYP = "LASER_typ";
            cRec.LASR_ID  = "LASER_id";
            cRec.EXTR_TYP = "EXTRA_EQUIP_typ";
            cRec.EXTR_ID  = "EXTRA_EQUIP_id";
            BOOST_CHECK(rec.Diff(cRec, std::cerr));
        };

        STDFV4_SDR rec;
        rec.SetHeadNumber(42);
        rec.SetSiteInfo(2, ActiveSites);
        rec.SetField(STDFV4_SDR::HANDLER,       "HANDLER_typ",      "HANDLER_id");
        rec.SetField(STDFV4_SDR::PROBE_CARD,    "PROBE_CARD_typ",   "PROBE_CARD_id");
        rec.SetField(STDFV4_SDR::LOAD_BOARD,    "LOAD_BOARD_typ",   "LOAD_BOARD_id");
        rec.SetField(STDFV4_SDR::DIB_BOARD,     "DIB_BOARD_typ",    "DIB_BOARD_id");
        rec.SetField(STDFV4_SDR::CABLE,         "CABLE_typ",        "CABLE_id");
        rec.SetField(STDFV4_SDR::CONTACTOR,     "CONTACTOR_typ",    "CONTACTOR_id");
        rec.SetField(STDFV4_SDR::LASER,         "LASER_typ",        "LASER_id");
        rec.SetField(STDFV4_SDR::EXTRA_EQUIP,   "EXTRA_EQUIP_typ",  "EXTRA_EQUIP_id");
        STDFV4Interface::Write(rec);
    }

    // PMR
    {
        recordTests[stdf::Record::TYPES::PMR] = [](stdf::Record const & base) {
            auto & rec = base.Get<stdf::PMR_struct>();
            PMR_struct cRec;
            cRec.PMR_INDX = 1;
            cRec.CHAN_TYP = 2;
            cRec.CHAN_NAM = "chan_nam";
            cRec.PHY_NAM  = "phs_nam";
            cRec.LOG_NAM  = "log_nam";
            cRec.HEAD_NUM = 4;
            cRec.SITE_NUM = 2;
            BOOST_CHECK(rec.Diff(cRec, std::cerr));
        };

        STDFV4_PMR rec;
        rec.SetInfo(1, 2, "chan_nam", "phs_nam", "log_nam", SITE_2, 4);
        STDFV4Interface::Write(rec);
    }

    // PGR
    {
        recordTests[stdf::Record::TYPES::PGR] = [](stdf::Record const & base) {
            auto & rec = base.Get<stdf::PGR_struct>();
            if (rec.GRP_INDX == 1)
            {
                PGR_struct cRec;
                cRec.GRP_INDX = 1;
                cRec.GRP_NAM  = "grp_nam";
                cRec.INDX_CNT = 4;
                cRec.PMR_INDX = {1, 2, 3, 4};
                BOOST_CHECK(rec.Diff(cRec, std::cerr));
            }
            else
            {
                PGR_struct cRec;
                cRec.GRP_INDX = 32801;
                cRec.GRP_NAM  = "FourPins";
                cRec.INDX_CNT = 4;
                cRec.PMR_INDX = {1, 2, 3, 4};
                BOOST_CHECK(rec.Diff(cRec, std::cerr));
            }
        };

        STDFV4_PGR rec;
        rec.SetInfo(1, "grp_nam", PinML("FourPins"));
        STDFV4Interface::Write(rec);
        rec.SetInfo(PinML("FourPins"));
        STDFV4Interface::Write(rec);
    }

    // PLR
    {
        recordTests[stdf::Record::TYPES::PLR] = [](stdf::Record const & base) {
            auto & rec = base.Get<stdf::PLR_struct>();
            PLR_struct cRec;
            BOOST_CHECK(rec.Diff(cRec, std::cerr));
        };

        STDFV4_PLR rec;
        STDFV4Interface::Write(rec);
    }

    // WCR
    {
        recordTests[stdf::Record::TYPES::WCR] = [](stdf::Record const & base) {
            auto & rec = base.Get<stdf::WCR_struct>();
            WCR_struct cRec;
            cRec.WAFR_SIZ = 2;
            cRec.DIE_HT   = 3;
            cRec.DIE_WID  = 4;
            cRec.WF_UNITS = 1;
            cRec.WF_FLAT  = 'D';
            cRec.CENTER_X = 5;
            cRec.CENTER_Y = 6;
            cRec.POS_X    = 'L';
            cRec.POS_Y    = 'U';
            BOOST_CHECK(rec.Diff(cRec, std::cerr));
        };

        STDFV4_WCR rec;
        rec.SetInfo(1,2,3,4,'D','L','U', 5, 6);
        STDFV4Interface::Write(rec);
    }

    // WIR
    {
        recordTests[stdf::Record::TYPES::WIR] = [](stdf::Record const & base) {
            auto & rec = base.Get<stdf::WIR_struct>();
            WIR_struct cRec;
            cRec.HEAD_NUM = 2;
            cRec.SITE_GRP = 3;
            cRec.START_T  = 1;
            cRec.WAFER_ID = "wafer_id";
            BOOST_CHECK(rec.Diff(cRec, std::cerr));
        };

        STDFV4_WIR rec;
        rec.SetInfo(1,"wafer_id",2,3);
        STDFV4Interface::Write(rec);
    }

    // WRR
    {
        recordTests[stdf::Record::TYPES::WRR] = [](stdf::Record const & base) {
            auto & rec = base.Get<stdf::WRR_struct>();
            WRR_struct cRec;
            cRec.HEAD_NUM = 7;
            cRec.SITE_GRP = 8;
            cRec.FINISH_T = 6;
            cRec.PART_CNT = 1;
            cRec.RTST_CNT = 4;
            cRec.ABRT_CNT = 5;
            cRec.GOOD_CNT = 2;
            cRec.FUNC_CNT = 3;
            cRec.WAFER_ID = "wafer_id";
            cRec.FABWF_ID = "fab_id";
            cRec.FRAME_ID = "frame_id";
            cRec.MASK_ID  = "mask_id";
            cRec.USR_DESC = "user_desc";
            cRec.EXC_DESC = "exec_desc";
            BOOST_CHECK(rec.Diff(cRec, std::cerr));
        };

        STDFV4_WRR rec;
        rec.SetCounts(1,2,3,4,5);
        rec.SetIDs("wafer_id", "fab_id", "frame_id", "mask_id");
        rec.SetInfo(6, "user_desc", "exec_desc", 7, 8);
        STDFV4Interface::Write(rec);
    }

    // PRR
    {
        recordTests[stdf::Record::TYPES::PRR] = [](stdf::Record const & base) {
            auto & rec = base.Get<stdf::PRR_struct>();
            PRR_struct cRec;
            cRec.HEAD_NUM = 4;
            cRec.SITE_NUM = 2;
            cRec.PART_FLG = 2;
            cRec.NUM_TEST = 2;
            cRec.HARD_BIN = 3;
            cRec.SOFT_BIN = 4;
            cRec.X_COORD  = 5;
            cRec.Y_COORD  = 6;
            cRec.TEST_T   = 1000;
            cRec.PART_ID  = "part_id";
            cRec.PART_TXT = "part_text";
            cRec.PART_FIX = {7, 0, 0, 0};
            BOOST_CHECK(rec.Diff(cRec, std::cerr));
        };

        STDFV4_PRR rec;
        rec.SetResult(true, true, STDFV4_PRR::REPACE_ON_WAFER,SITE_2, 4);
        rec.SetInfo(1,2,3,4,"part_id", "part_text", 5, 6);
        rec.SetPartFix(IntS(7));
        STDFV4Interface::Write(rec);
    }

    // PIR
    {
        recordTests[stdf::Record::TYPES::PIR] = [](stdf::Record const & base) {
            auto & rec = base.Get<stdf::PIR_struct>();
            PIR_struct cRec;
            cRec.HEAD_NUM = 4;
            cRec.SITE_NUM = 2;
            BOOST_CHECK(rec.Diff(cRec, std::cerr));
        };

        STDFV4_PIR rec;
        rec.SetInfo(SITE_2, 4);
        STDFV4Interface::Write(rec);
    }

    // BPS
    {
        recordTests[stdf::Record::TYPES::BPS] = [](stdf::Record const & base) {
            auto & rec = base.Get<stdf::BPS_struct>();
            BPS_struct cRec;
            cRec.SEQ_NAME = "seq_name";
            BOOST_CHECK(rec.Diff(cRec, std::cerr));
        };

        STDFV4_BPS rec;
        rec.SetInfo("seq_name");
        STDFV4Interface::Write(rec);
    }

    // EPS
    {
        recordTests[stdf::Record::TYPES::EPS] = [](stdf::Record const & base) {
            auto & rec = base.Get<stdf::EPS_struct>();
            EPS_struct cRec;
            BOOST_CHECK(rec.Diff(cRec, std::cerr));
        };

        STDFV4_EPS rec;
        STDFV4Interface::Write(rec);
    }

    // PSR
    {
        recordTests[stdf::Record::TYPES::PSR] = [](stdf::Record const & base) {
            auto & rec = base.Get<stdf::PSR_struct>();
            PSR_struct cRec;
            cRec.PSR_NAME = "test_seq";
            cRec.OPT_FLG  = 95;
            cRec.TOTP_CNT = 2;
            cRec.LOCP_CNT = 2;
            cRec.PAT_BGN  = {1, 3};
            cRec.PAT_END  = {2, 5};
            cRec.PAT_FILE = {"pat1", "pat2"};
            BOOST_CHECK(rec.Diff(cRec, std::cerr));
        };

        STDFV4_PSR rec;
        rec.SetTestSequence("test_seq");
        StringS1D patterns(2);
        patterns[0] = "pat1";
        patterns[1] = "pat2";
        UnsignedS1D counts(2);
        counts[0] = 2;
        counts[1] = 3;
        rec.SetPatternInfo(patterns, counts);
        STDFV4Interface::Write(rec);
    }

    // PTR
    {
        recordTests[stdf::Record::TYPES::PTR] = [](stdf::Record const & base) {
            auto & rec = base.Get<stdf::PTR_struct>();

            PTR_struct cRec;
            cRec.TEST_NUM = 1;
            cRec.HEAD_NUM = 4;
            cRec.SITE_NUM = 2;
            cRec.TEST_FLG = 0b11111111;
            cRec.PARM_FLG = 0b11111111;
            cRec.RESULT   = 5;
            cRec.TEST_TXT = "test_text";
            cRec.ALARM_ID = "alarm";
            cRec.OPT_FLAG = 0b11110011;
            cRec.LO_LIMIT = 3;
            cRec.HI_LIMIT = 7;
            cRec.UNITS    = "V";
            cRec.C_RESFMT = "%f";
            cRec.C_LLMFMT = "%f";
            cRec.C_HLMFMT = "%f";
            cRec.LO_SPEC = 2;
            cRec.HI_SPEC = 6;
            BOOST_CHECK(rec.Diff(cRec, std::cerr));
        };

        STDFV4_PTR rec;

        rec.SetInfo(1,"test_text","alarm");

        rec.SetContext(SITE_2,4);

        rec.SetResult(TM_PASS, FloatS(5), FloatS(1), "%f");

        rec.SetLimit(STDFV4_PTR::PTR_LO_LIMIT, FloatS(3), FloatS(1), "%f");
        rec.SetLimit(STDFV4_PTR::PTR_HI_LIMIT, FloatS(7), FloatS(1), "%f");

        rec.SetUnits("V");
        rec.SetSpecs(FloatS(2), FloatS(6));

        rec.SetTestFlag(STDFV4_PTR::ALARM_DETECTED, true);
        rec.SetTestFlag(STDFV4_PTR::PTR_TF_BIT1, true);
        rec.SetTestFlag(STDFV4_PTR::RESULT_UNRELIABLE, true);
        rec.SetTestFlag(STDFV4_PTR::TIMEOUT_OCCURRED, true);
        rec.SetTestFlag(STDFV4_PTR::TEST_NOT_EXECUTED, true);
        rec.SetTestFlag(STDFV4_PTR::TEST_ABORTED, true);
        rec.SetTestFlag(STDFV4_PTR::NO_PASS_FAIL, true);
        rec.SetTestFlag(STDFV4_PTR::TEST_FAILED, true);

        rec.SetParmFlag(STDFV4_PTR::SCALE_ERROR, true);
        rec.SetParmFlag(STDFV4_PTR::DRIFT_ERROR, true);
        rec.SetParmFlag(STDFV4_PTR::OSC_DETECT, true);
        rec.SetParmFlag(STDFV4_PTR::MEAS_GT_HI_LIMIT, true);
        rec.SetParmFlag(STDFV4_PTR::MEAS_LT_LO_LIMIT, true);
        rec.SetParmFlag(STDFV4_PTR::PASS_ALT_LIMITS, true);
        rec.SetParmFlag(STDFV4_PTR::MEAS_EQ_LO_LIMIT, true);
        rec.SetParmFlag(STDFV4_PTR::MEAS_EQ_HI_LIMIT, true);

        rec.SetOptFlag(STDFV4_PTR::RES_SCAL_INVALID, true);
        rec.SetOptFlag(STDFV4_PTR::PTR_OF_BIT1, true);
        rec.SetOptFlag(STDFV4_PTR::LO_LIMIT_INVALID, true);
        rec.SetOptFlag(STDFV4_PTR::HI_LIMIT_INVALID, true);
        rec.SetOptFlag(STDFV4_PTR::NO_LO_LIMIT, true);
        rec.SetOptFlag(STDFV4_PTR::NO_HI_LIMIT, true);

        STDFV4Interface::Write(rec);
    }

    // MPR
    {
        recordTests[stdf::Record::TYPES::MPR] = [](stdf::Record const & base) {
            auto & rec = base.Get<stdf::MPR_struct>();
            MPR_struct cRec;
            cRec.TEST_NUM = 1;
            cRec.HEAD_NUM = 4;
            cRec.SITE_NUM = 2;
            cRec.TEST_FLG = 0b11111111;
            cRec.PARM_FLG = 0b11111111;
            cRec.RSLT_CNT = 2;
            cRec.RTN_RSLT = {5, 5};
            cRec.TEST_TXT = "test_text";
            cRec.ALARM_ID = "alarm";
            cRec.OPT_FLAG = 0b00000010;
            cRec.LO_LIMIT = 7;
            cRec.HI_LIMIT = 8;
            cRec.START_IN = 1;
            cRec.INCR_IN  = 2;
            cRec.UNITS    = "S";
            cRec.UNITS_IN = "mS";
            cRec.C_RESFMT = "%f";
            cRec.C_LLMFMT = "%f";
            cRec.C_HLMFMT = "%f";
            cRec.LO_SPEC = 6;
            cRec.HI_SPEC = 9;

            BOOST_CHECK(rec.Diff(cRec, std::cerr));
        };

        STDFV4_MPR rec;
        rec.SetInfo(1, "test_text", "alarm");
        rec.SetContext(SITE_2,4);

        rec.SetResult(PinML("FourPins"), TMResultS1D(2, TM_FAIL), UnsignedS1D(2,5), false, FloatS(1), "%f");

        rec.SetLimit(STDFV4_MPR::MPR_LO_LIMIT, UnsignedS1D(2,7), FloatS(1), "%f");
        rec.SetLimit(STDFV4_MPR::MPR_HI_LIMIT, UnsignedS1D(2,8), FloatS(1), "%f");

        rec.SetUnits("S");

        rec.SetInput(1, 2, "mS");

        rec.SetSpecs(FloatS(6), FloatS(9));

        rec.SetTestFlag(STDFV4_MPR::ALARM_DETECTED, true);
        rec.SetTestFlag(STDFV4_MPR::MPR_TF_BIT1, true);
        rec.SetTestFlag(STDFV4_MPR::RESULT_UNRELIABLE, true);
        rec.SetTestFlag(STDFV4_MPR::TIMEOUT_OCCURRED, true);
        rec.SetTestFlag(STDFV4_MPR::TEST_NOT_EXECUTED, true);
        rec.SetTestFlag(STDFV4_MPR::TEST_ABORTED, true);
        rec.SetTestFlag(STDFV4_MPR::NO_PASS_FAIL, true);
        rec.SetTestFlag(STDFV4_MPR::TEST_FAILED, true);

        rec.SetParmFlag(STDFV4_MPR::SCALE_ERROR, true);
        rec.SetParmFlag(STDFV4_MPR::DRIFT_ERROR, true);
        rec.SetParmFlag(STDFV4_MPR::OSC_DETECT, true);
        rec.SetParmFlag(STDFV4_MPR::MEAS_GT_HI_LIMIT, true);
        rec.SetParmFlag(STDFV4_MPR::MEAS_LT_LO_LIMIT, true);
        rec.SetParmFlag(STDFV4_MPR::PASS_ALT_LIMITS, true);
        rec.SetParmFlag(STDFV4_MPR::MEAS_EQ_LO_LIMIT, true);
        rec.SetParmFlag(STDFV4_MPR::MEAS_EQ_HI_LIMIT, true);

        STDFV4Interface::Write(rec);
    }

    // FTR
    {
        recordTests[stdf::Record::TYPES::FTR] = [](stdf::Record const & base) {
            auto & rec = base.Get<stdf::FTR_struct>();
            FTR_struct cRec;
            cRec.TEST_NUM = 1;
            cRec.HEAD_NUM = 4;
            cRec.SITE_NUM = 2;
            cRec.TEST_FLG = 1;
            cRec.CYCL_CNT = 4;
            cRec.REL_VADR = 5;
            cRec.REPT_CNT = 6;
            cRec.XFAIL_AD = 9;
            cRec.YFAIL_AD = 10;
            cRec.VECT_OFF = 7;
            cRec.PGM_ICNT = 8;
            cRec.PGM_INDX = {1, 2, 3, 4, 0, 0, 0, 0};
            _n1 n1v;
            n1v.first = 6;
            n1v.second = 6;
            cRec.PGM_STAT = {n1v, n1v, n1v, n1v};
            cRec.VECT_NAM = "pat";
            cRec.TIME_SET = "time_set";
            cRec.OP_CODE  = "op_code";
            cRec.TEST_TXT = "test_text";
            cRec.ALARM_ID = "alarm";
            cRec.PROG_TXT = "text";
            cRec.RSLT_TXT = "text";
            cRec.PATG_NUM = 4;
            cRec.OPT_FLAG = 0b11000000;
            BOOST_CHECK(rec.Diff(cRec, std::cerr));
        };

        STDFV4_FTR rec;
        rec.SetInfo(1, "test_text", "alarm");
        rec.SetContext(SITE_2, 4);

        rec.SetVector(4, 5, 6, 7);

        rec.SetFailInfo(TM_PASS, 0, 9, 10);

        rec.SetReturn(PinML("FourPins"), std::vector<STDFV4_FTR::FTR_RetState>{STDFV4_FTR::RET_LO, STDFV4_FTR::RET_HI, STDFV4_FTR::RET_MB, STDFV4_FTR::RET_GL}, "text", false, false);
        rec.SetReturn(PinML("FourPins"), "pin_info", std::vector<STDFV4_FTR::FTR_RetState>{STDFV4_FTR::RET_LO, STDFV4_FTR::RET_HI, STDFV4_FTR::RET_MB, STDFV4_FTR::RET_GL}, "text", false, false);
        
        rec.SetStates(PinML("FourPins"), std::vector<STDFV4_FTR::FTR_ProgState>{STDFV4_FTR::DR_LO, STDFV4_FTR::DR_HI, STDFV4_FTR::EX_LO, STDFV4_FTR::EX_HI}, "text");
        rec.SetStates(PinML("FourPins"), "pin_info", std::vector<STDFV4_FTR::FTR_ProgState>{STDFV4_FTR::DR_LO, STDFV4_FTR::DR_HI, STDFV4_FTR::EX_LO, STDFV4_FTR::EX_HI}, "text");

        rec.SetPatInfo("pat", "time_set", "op_code", 4);

        // rec.SetFTRInfo not tested, should be but requires extra pattern stuff
        STDFV4Interface::Write(rec);
    }

    // STR
    {
        recordTests[stdf::Record::TYPES::STR] = [](stdf::Record const & base) {
            auto & rec = base.Get<stdf::STR_struct>();
            STR_struct cRec;
            cRec.TEST_NUM = 1;
            cRec.HEAD_NUM = 4;
            cRec.SITE_NUM = 2;
            cRec.TEST_TXT = "test_text";
            BOOST_CHECK(rec.Diff(cRec, std::cerr));
        };

        STDFV4_STR rec;
        rec.SetContext(1, SITE_2, "test_text", 4);
        //rec.SetSTRInfo(int psr_ref, const DigitalScanInfoStruct &info, ScanTestMode mode = CycleMode);
        STDFV4Interface::Write(rec);
    }

    // DTR
    {
        recordTests[stdf::Record::TYPES::DTR] = [](stdf::Record const & base) {
            auto & rec = base.Get<stdf::DTR_struct>();
            DTR_struct cRec;
            cRec.TEXT_DAT = "text";
            BOOST_CHECK(rec.Diff(cRec, std::cerr));
        };

        STDFV4_DTR rec;
        rec.SetText("text");
        STDFV4Interface::Write(rec);
    }

    // GDR
    {
        recordTests[stdf::Record::TYPES::GDR] = [](stdf::Record const & base) {
            auto & rec = base.Get<stdf::GDR_struct>();
            static size_t which = 0;
            GDR_struct cRec;
            switch(which)
            {
                case 0:
                    // GDR's flatten, so for 1D/2D/3D/L's we also need to flatten:
                    // bool
                    for(size_t it = 0; it < 15; ++it)
                        cRec.GEN_DATA.push_back(_u1{false});
                    // int
                    for(size_t it = 0; it < 17; ++it)
                        cRec.GEN_DATA.push_back(_i4{1});
                    // unsigned
                    for(size_t it = 0; it < 17; ++it)
                        cRec.GEN_DATA.push_back(_u4{1});
                    // double
                    for(size_t it = 0; it < 17; ++it)
                        cRec.GEN_DATA.push_back(_r8{1});
                    // enum
                    for(size_t it = 0; it < 17; ++it)
                        cRec.GEN_DATA.push_back(static_cast<_i4>(TM_PASS));

                    cRec.GEN_DATA.push_back(_cn{"StringS"});
                    for(size_t it = 0; it < 2; ++it)
                        cRec.GEN_DATA.push_back(_cn{"StringS1D"});
                    for(size_t it = 0; it < 4; ++it)
                        cRec.GEN_DATA.push_back(_cn{"StringS2D"});
                    for(size_t it = 0; it < 8; ++it)
                        cRec.GEN_DATA.push_back(_cn{"StringS3D"});
                    for(size_t it = 0; it < 2; ++it)
                        cRec.GEN_DATA.push_back(_cn{"StringSL"});

                    for(size_t it = 0; it < 17; ++it)
                        cRec.GEN_DATA.push_back(_cn{"Pass_1MHz"});

                    cRec.GEN_DATA.push_back(_cn{"P00"});
                    cRec.GEN_DATA.push_back(_cn{"FourPins: PinML[4] = P00,P01,P02,P03"});
                    cRec.GEN_DATA.push_back(_cn{"UTL_VOID"});
                    break;
                case 1:
                case 2:
                    for(size_t it = 0; it < 15; ++it)
                        cRec.GEN_DATA.push_back(_u1{true});
                    for(size_t it = 0; it < 17; ++it)
                        cRec.GEN_DATA.push_back(_i4{2});
                    for(size_t it = 0; it < 17; ++it)
                        cRec.GEN_DATA.push_back(_u4{2});
                    for(size_t it = 0; it < 17; ++it)
                        cRec.GEN_DATA.push_back(_r8{2});
                    for(size_t it = 0; it < 17; ++it)
                        cRec.GEN_DATA.push_back(static_cast<_i4>(TM_FAIL));

                    cRec.GEN_DATA.push_back(_cn{"StringM"});
                    for(size_t it = 0; it < 2; ++it)
                        cRec.GEN_DATA.push_back(_cn{"StringM1D"});
                    for(size_t it = 0; it < 4; ++it)
                        cRec.GEN_DATA.push_back(_cn{"StringM2D"});
                    for(size_t it = 0; it < 8; ++it)
                        cRec.GEN_DATA.push_back(_cn{"StringM3D"});
                    for(size_t it = 0; it < 2; ++it)
                        cRec.GEN_DATA.push_back(_cn{"StringML"});

                    for(size_t it = 0; it < 17; ++it)
                        cRec.GEN_DATA.push_back(_cn{"Pass_10MHz"});

                    cRec.GEN_DATA.push_back(_cn{"P00"});
                    cRec.GEN_DATA.push_back(_cn{"FourPins: PinML[4] = P00,P01,P02,P03"});
                    cRec.GEN_DATA.push_back(_cn{"UTL_VOID"});
                    break;
                default:
                    BOOST_TEST(which < 3);
                    break;
            }
            cRec.FLD_CNT = cRec.GEN_DATA.size();
            ++which;
            BOOST_CHECK(rec.Diff(cRec, std::cerr));
        };

        STDFV4_GDR rec;
        ArrayOfBasicVar v(37);
        ArrayOfBasicVar subV(1);
        subV[0] = UTL_VOID;
        size_t it = 0;
        // Singlesite
        v[it++] = BoolS(false);
        v[it++] = BoolS1D(2,false);
        v[it++] = BoolS2D(2,2,false);
        v[it++] = BoolS3D(2,2,2,false);

        v[it++] = IntS(1);
        v[it++] = IntS1D(2,1);
        v[it++] = IntS2D(2,2,1);
        v[it++] = IntS3D(2,2,2,1);
        v[it++] = IntSL(2,1);

        v[it++] = UnsignedS(1);
        v[it++] = UnsignedS1D(2,1);
        v[it++] = UnsignedS2D(2,2,1);
        v[it++] = UnsignedS3D(2,2,2,1);
        v[it++] = UnsignedSL(2,1);

        v[it++] = FloatS(1);
        v[it++] = FloatS1D(2,1);
        v[it++] = FloatS2D(2,2,1);
        v[it++] = FloatS3D(2,2,2,1);
        v[it++] = FloatSL(2,1);

        v[it++] = EnumS<TM_RESULT>(TM_PASS);
        v[it++] = EnumS1D<TM_RESULT>(2,TM_PASS);
        v[it++] = EnumS2D<TM_RESULT>(2,2,TM_PASS);
        v[it++] = EnumS3D<TM_RESULT>(2,2,2,TM_PASS);
        v[it++] = EnumSL<TM_RESULT>(2,TM_PASS);

        v[it++] = StringS("StringS");
        v[it++] = StringS1D(2,"StringS1D");
        v[it++] = StringS2D(2,2,"StringS2D");
        v[it++] = StringS3D(2,2,2,"StringS3D");
        v[it++] = StringSL(2,"StringSL");

        v[it++] = ObjectS("Pass_1MHz");
        v[it++] = ObjectS1D(2,"Pass_1MHz");
        v[it++] = ObjectS2D(2,2,"Pass_1MHz");
        v[it++] = ObjectS3D(2,2,2,"Pass_1MHz");
        v[it++] = ObjectSL(2,"Pass_1MHz");

        v[it++] = PinM("P00");
        v[it++] = PinML("FourPins");

        v[it++] = subV;

        BOOST_CHECK(rec.SetGenericData(v) == true);
        STDFV4Interface::Write(rec);

        // Multisite
        it = 0;
        v[it++] = BoolM(true);
        v[it++] = BoolM1D(2,true);
        v[it++] = BoolM2D(2,2,true);
        v[it++] = BoolM3D(2,2,2,true);

        v[it++] = IntM(2);
        v[it++] = IntM1D(2,2);
        v[it++] = IntM2D(2,2,2);
        v[it++] = IntM3D(2,2,2,2);
        v[it++] = IntML(2,2);

        v[it++] = UnsignedM(2);
        v[it++] = UnsignedM1D(2,2);
        v[it++] = UnsignedM2D(2,2,2);
        v[it++] = UnsignedM3D(2,2,2,2);
        v[it++] = UnsignedML(2,2);

        v[it++] = FloatM(2);
        v[it++] = FloatM1D(2,2);
        v[it++] = FloatM2D(2,2,2);
        v[it++] = FloatM3D(2,2,2,2);
        v[it++] = FloatML(2,2);

        v[it++] = EnumM<TM_RESULT>(TM_FAIL);
        v[it++] = EnumM1D<TM_RESULT>(2,TM_FAIL);
        v[it++] = EnumM2D<TM_RESULT>(2,2,TM_FAIL);
        v[it++] = EnumM3D<TM_RESULT>(2,2,2,TM_FAIL);
        v[it++] = EnumML<TM_RESULT>(2,TM_FAIL);

        v[it++] = StringM("StringM");
        v[it++] = StringM1D(2,"StringM1D");
        v[it++] = StringM2D(2,2,"StringM2D");
        v[it++] = StringM3D(2,2,2,"StringM3D");
        v[it++] = StringML(2,"StringML");

        v[it++] = ObjectM("Pass_10MHz");
        v[it++] = ObjectM1D(2,"Pass_10MHz");
        v[it++] = ObjectM2D(2,2,"Pass_10MHz");
        v[it++] = ObjectM3D(2,2,2,"Pass_10MHz");
        v[it++] = ObjectML(2,"Pass_10MHz");

        v[it++] = PinM("P00");
        v[it++] = PinML("FourPins");

        v[it++] = subV;
        BOOST_CHECK(rec.SetGenericData(v) == true);
        STDFV4Interface::Write(rec);
    }

    // TSR
    {
        recordTests[stdf::Record::TYPES::TSR] = [](stdf::Record const & base) {
            auto & rec = base.Get<stdf::TSR_struct>();
            TSR_struct cRec;
            cRec.HEAD_NUM = 4;
            cRec.SITE_NUM = 2;
            cRec.TEST_TYP = 'M';
            cRec.TEST_NUM = 5;
            cRec.EXEC_CNT = 6;
            cRec.FAIL_CNT = 7;
            cRec.ALRM_CNT = 8;
            cRec.TEST_NAM = "test_name";
            cRec.SEQ_NAME = "seq_name";
            cRec.TEST_LBL = "test_text";
            cRec.OPT_FLAG = 0b11001000;
            cRec.TEST_TIM = 9;
            cRec.TEST_MIN = 10;
            cRec.TEST_MAX = 11;
            cRec.TST_SUMS = 12;
            cRec.TST_SQRS = 13;
            BOOST_CHECK(rec.Diff(cRec, std::cerr));
        };

        STDFV4_TSR rec;
        rec.SetContext(4, SITE_2);

        rec.SetInfo(5, 'M', "test_text", "test_name", "seq_name");

        rec.SetCounts(6,7,8);

        rec.SetTestTime(FloatS(9));

        rec.SetStats(10,11,12,13);

        STDFV4Interface::Write(rec);
    }

    // HBR
    {
        recordTests[stdf::Record::TYPES::HBR] = [](stdf::Record const & base) {
            auto & rec = base.Get<stdf::HBR_struct>();
            HBR_struct cRec;
            cRec.HEAD_NUM = 6;
            cRec.SITE_NUM = 2;
            cRec.HBIN_NUM = 4;
            cRec.HBIN_CNT = 5;
            cRec.HBIN_PF  = 'P';
            cRec.HBIN_NAM = "bin_name";
            BOOST_CHECK(rec.Diff(cRec, std::cerr));
        };

        STDFV4_HBR rec;
        rec.SetInfo(Bin("Pass_1MHz"), SITE_2);

        rec.SetInfo(4, 5, 'P', "bin_name", 6, SITE_2);
        STDFV4Interface::Write(rec);
    }

    // SBR
    {
        recordTests[stdf::Record::TYPES::SBR] = [](stdf::Record const & base) {
            auto & rec = base.Get<stdf::SBR_struct>();
            SBR_struct cRec;
            cRec.HEAD_NUM = 6;
            cRec.SITE_NUM = 2;
            cRec.SBIN_NUM = 4;
            cRec.SBIN_CNT = 5;
            cRec.SBIN_PF  = 'F';
            cRec.SBIN_NAM = "bin_name";
            BOOST_CHECK(rec.Diff(cRec, std::cerr));
        };

        STDFV4_SBR rec;
        rec.SetInfo(Bin("Pass_1MHz"), SITE_2);
        rec.SetInfo(4, 5, 'F', "bin_name", 6, SITE_2);
        STDFV4Interface::Write(rec);
    }

    // PCR
    {
        recordTests[stdf::Record::TYPES::PCR] = [](stdf::Record const & base) {
            auto & rec = base.Get<stdf::PCR_struct>();
            PCR_struct cRec;
            cRec.HEAD_NUM = 6;
            cRec.SITE_NUM = 2;
            cRec.PART_CNT = 1;
            cRec.RTST_CNT = 4;
            cRec.ABRT_CNT = 5;
            cRec.GOOD_CNT = 2;
            cRec.FUNC_CNT = 3;
            BOOST_CHECK(rec.Diff(cRec, std::cerr));
        };

        STDFV4_PCR rec;
        rec.SetInfo(1, 2, 3, 4, 5, 6, SITE_2);
        STDFV4Interface::Write(rec);
    }

    // MRR
    {
        recordTests[stdf::Record::TYPES::MRR] = [](stdf::Record const & base) {
            auto & rec = base.Get<stdf::MRR_struct>();
            MRR_struct cRec;
            cRec.FINISH_T = 1;
            cRec.DISP_COD = '2';
            cRec.USR_DESC = "user_desc";
            cRec.EXC_DESC = "exec_desc";
            BOOST_CHECK(rec.Diff(cRec, std::cerr));
        };

        STDFV4_MRR rec;
        rec.SetInfo(1, '2', "user_desc", "exec_desc");
        STDFV4Interface::Write(rec);
    }
    
    size_t count = 0;
    while (!reader.eof() && (cur = reader.NextRecord()))
    {
        ++count;
        auto & rec = *cur;
        std::cout << rec.Type() << "\n";
        auto it = recordTests.find(rec.Type());
        if (it == recordTests.end())
            continue;
        (it->second)(rec);
    }

    BOOST_TEST(count == 30);

    UTLDatalogMethod::DoSummary(false);

    UTLDatalogMethod::ClearOutputStream(0);
}

template<class lims>
void add_data_record(bool units_first, const PinML &pins, const FloatS1D &val, const lims &min, const lims &max, const FloatS &scale, const StringS &units, const StringS &var_units = StringS(UTL_VOID))
{
    STDFV4_MPR rec;
    static int test_id = 150;
    if (var_units.Valid()) {
        if (val.Valid())
            ((FloatS1D &)val).SetUnits(var_units);
        if (min.Valid())
            ((lims &)min).SetUnits(var_units);
        if (max.Valid())
            ((lims &)max).SetUnits(var_units);
    }
    rec.SetInfo(test_id++, units_first ? "units_first" : "units_last");
    rec.SetContext(SITE_1);
    rec.SetResult(pins, TMResultS1D(pins.GetNumPins(), TM_PASS), val, false, scale);
    if (units_first)
        rec.SetUnits(units);
    rec.SetLimit(STDFV4_MPR::MPR_LO_LIMIT, min, scale);
    rec.SetLimit(STDFV4_MPR::MPR_HI_LIMIT, max, scale);
    if (units_first == false)
        rec.SetUnits(units);
    STDFV4Interface::Write(rec);
}

void add_data_record(bool units_first, const FloatS &val, const FloatS &min, const FloatS &max, const FloatS &scale, const StringS &units)
{
    STDFV4_PTR rec;
    static int test_id = 50;
    rec.SetInfo(test_id++, units_first ? "units_first" : "units_last");
    rec.SetContext(SITE_1);
    rec.SetResult(TM_PASS, val, scale);
    if (units_first)
        rec.SetUnits(units);
    rec.SetLimit(STDFV4_PTR::PTR_LO_LIMIT, min, scale);
    rec.SetLimit(STDFV4_PTR::PTR_HI_LIMIT, max, scale);
    if (units_first == false)
        rec.SetUnits(units);
    STDFV4Interface::Write(rec);
}

BOOST_AUTO_TEST_CASE(ERT168131)
{
    using namespace stdf;
    std::stringstream strm;

    int current_limit_scale = EV_CURTP -> get_limit_scale_level();
    EV_CURTP -> set_limit_scale_level(1);   // Improved Unit Scaling
    // enable datalog
    EV_CURTP -> SetDlogFilter(EV_FILTER_ON);

    UTLDatalogMethod::SetOutputStream(0, strm);
    UTLDatalogMethod::EnableDatalogMethod(0, true, false);

    UTLDatalogMethod::DoStartOfTest();
    stdf::Reader reader(strm);

    stdf::Reader::record_ptr_type cur;

    // Read and ignore all starting records
    while (!reader.eof() && (cur = reader.NextRecord())) ;

    reader.strm().clear();

    // As part of the SPR the functionality was updated to insure any unit that starts with the percent sign
    // will pick the scale of 2 (represents 1e-2) for PTR and MPR. This section validates that behavior.
    // Baseline units
    add_data_record(false, FloatS(2), FloatS(1), FloatS(3), FloatS(UTL_VOID), StringS("V"));
    if (!reader.eof() && (cur = reader.NextRecord())) {
        BOOST_TEST(cur -> Type() == Record::PTR);
        if (cur -> Type() == Record::PTR) {
            PTR_struct &ptr = static_cast<PTR_struct &>(*cur);
            BOOST_TEST(ptr.RES_SCAL == _i1(0));
            BOOST_TEST(ptr.LLM_SCAL == _i1(0));
            BOOST_TEST(ptr.HLM_SCAL == _i1(0));
        }
    }

    add_data_record(true, FloatS(2), FloatS(1), FloatS(3), FloatS(UTL_VOID), StringS("V"));
    if (!reader.eof() && (cur = reader.NextRecord())) {
        BOOST_TEST(cur -> Type() == Record::PTR);
        if (cur -> Type() == Record::PTR) {
            PTR_struct &ptr = static_cast<PTR_struct &>(*cur);
            BOOST_TEST(ptr.RES_SCAL == _i1(0));
            BOOST_TEST(ptr.LLM_SCAL == _i1(0));
            BOOST_TEST(ptr.HLM_SCAL == _i1(0));
        }
    }

    // Baseline scale
    add_data_record(false, FloatS(2), FloatS(1), FloatS(3), FloatS(.1), StringS(UTL_VOID));
    if (!reader.eof() && (cur = reader.NextRecord())) {
        BOOST_TEST(cur -> Type() == Record::PTR);
        if (cur -> Type() == Record::PTR) {
            PTR_struct &ptr = static_cast<PTR_struct &>(*cur);
            BOOST_TEST(ptr.RES_SCAL == _i1(3));
            BOOST_TEST(ptr.LLM_SCAL == _i1(3));
            BOOST_TEST(ptr.HLM_SCAL == _i1(3));
        }
    }

    // Baseline variable units
    add_data_record(false, FloatS("2V"), FloatS("1V"), FloatS("3V"), FloatS(UTL_VOID), StringS(UTL_VOID));
    if (!reader.eof() && (cur = reader.NextRecord())) {
        BOOST_TEST(cur -> Type() == Record::PTR);
        if (cur -> Type() == Record::PTR) {
            PTR_struct &ptr = static_cast<PTR_struct &>(*cur);
            BOOST_TEST(ptr.RES_SCAL == _i1(0));
            BOOST_TEST(ptr.LLM_SCAL == _i1(0));
            BOOST_TEST(ptr.HLM_SCAL == _i1(0));
        }
    }

    // Percent units
    add_data_record(false, FloatS(2), FloatS(1), FloatS(3), FloatS(UTL_VOID), StringS("%FS"));
    if (!reader.eof() && (cur = reader.NextRecord())) {
        BOOST_TEST(cur -> Type() == Record::PTR);
        if (cur -> Type() == Record::PTR) {
            PTR_struct &ptr = static_cast<PTR_struct &>(*cur);
            BOOST_TEST(ptr.RES_SCAL == _i1(2));
            BOOST_TEST(ptr.LLM_SCAL == _i1(2));
            BOOST_TEST(ptr.HLM_SCAL == _i1(2));
        }
    }

    add_data_record(true, FloatS(2), FloatS(1), FloatS(3), FloatS(UTL_VOID), StringS("%FS"));
    if (!reader.eof() && (cur = reader.NextRecord())) {
        BOOST_TEST(cur -> Type() == Record::PTR);
        if (cur -> Type() == Record::PTR) {
            PTR_struct &ptr = static_cast<PTR_struct &>(*cur);
            BOOST_TEST(ptr.RES_SCAL == _i1(2));
            BOOST_TEST(ptr.LLM_SCAL == _i1(2));
            BOOST_TEST(ptr.HLM_SCAL == _i1(2));
        }
    }

    // Percent variable units
    add_data_record(false, FloatS("2%FS"), FloatS("1%FS"), FloatS("3%FS"), FloatS(UTL_VOID), StringS(UTL_VOID));
    if (!reader.eof() && (cur = reader.NextRecord())) {
        BOOST_TEST(cur -> Type() == Record::PTR);
        if (cur -> Type() == Record::PTR) {
            PTR_struct &ptr = static_cast<PTR_struct &>(*cur);
            BOOST_TEST(ptr.RES_SCAL == _i1(2));
            BOOST_TEST(ptr.LLM_SCAL == _i1(2));
            BOOST_TEST(ptr.HLM_SCAL == _i1(2));
        }
    }

    // MPR Baseline units
    PinML pins("ChanB2Pin");   // Two pins
    int npins = pins.GetNumPins();
    add_data_record(false, pins, FloatS1D(npins, 2), FloatS1D(npins, 1), FloatS1D(npins, 3), FloatS(UTL_VOID), StringS("V"));
    if (!reader.eof() && (cur = reader.NextRecord())) {
        BOOST_TEST(cur -> Type() == Record::MPR);
        if (cur -> Type() == Record::MPR) {
            MPR_struct &mpr = static_cast<MPR_struct &>(*cur);
            BOOST_TEST(mpr.RES_SCAL == _i1(0));
            BOOST_TEST(mpr.LLM_SCAL == _i1(0));
            BOOST_TEST(mpr.HLM_SCAL == _i1(0));
        }
    }

    add_data_record(true, pins, FloatS1D(npins, 2), FloatS1D(npins, 1), FloatS1D(npins, 3), FloatS(UTL_VOID), StringS("V"));
    if (!reader.eof() && (cur = reader.NextRecord())) {
        BOOST_TEST(cur -> Type() == Record::MPR);
        if (cur -> Type() == Record::MPR) {
            MPR_struct &mpr = static_cast<MPR_struct &>(*cur);
            BOOST_TEST(mpr.RES_SCAL == _i1(0));
            BOOST_TEST(mpr.LLM_SCAL == _i1(0));
            BOOST_TEST(mpr.HLM_SCAL == _i1(0));
        }
    }

    // Baseline scale
    add_data_record(false, pins, FloatS1D(npins, 2), FloatS1D(npins, 1), FloatS1D(npins, 3), FloatS(.1), StringS(UTL_VOID));
    if (!reader.eof() && (cur = reader.NextRecord())) {
        BOOST_TEST(cur -> Type() == Record::MPR);
        if (cur -> Type() == Record::MPR) {
            MPR_struct &mpr = static_cast<MPR_struct &>(*cur);
            BOOST_TEST(mpr.RES_SCAL == _i1(3));
            BOOST_TEST(mpr.LLM_SCAL == _i1(3));
            BOOST_TEST(mpr.HLM_SCAL == _i1(3));
        }
    }

    // Baseline variable units
    add_data_record(false, pins, FloatS1D(npins, 2), FloatS(1), FloatS(3), FloatS(UTL_VOID), StringS(UTL_VOID), StringS("V"));
    if (!reader.eof() && (cur = reader.NextRecord())) {
        BOOST_TEST(cur -> Type() == Record::MPR);
        if (cur -> Type() == Record::MPR) {
            MPR_struct &mpr = static_cast<MPR_struct &>(*cur);
            BOOST_TEST(mpr.RES_SCAL == _i1(0));
            BOOST_TEST(mpr.LLM_SCAL == _i1(0));
            BOOST_TEST(mpr.HLM_SCAL == _i1(0));
        }
    }

    add_data_record(false, pins, FloatS1D(npins, 2), FloatS1D(npins, 1), FloatS1D(npins, 3), FloatS(UTL_VOID), StringS(UTL_VOID), StringS("V"));
    if (!reader.eof() && (cur = reader.NextRecord())) {
        BOOST_TEST(cur -> Type() == Record::MPR);
        if (cur -> Type() == Record::MPR) {
            MPR_struct &mpr = static_cast<MPR_struct &>(*cur);
            BOOST_TEST(mpr.RES_SCAL == _i1(0));
            BOOST_TEST(mpr.LLM_SCAL == _i1(0));
            BOOST_TEST(mpr.HLM_SCAL == _i1(0));
        }
    }

    // Percent units
    add_data_record(false, pins, FloatS1D(npins, 2), FloatS1D(npins, 1), FloatS1D(npins, 3), FloatS(UTL_VOID), StringS("%FS"));
    if (!reader.eof() && (cur = reader.NextRecord())) {
        BOOST_TEST(cur -> Type() == Record::MPR);
        if (cur -> Type() == Record::MPR) {
            MPR_struct &mpr = static_cast<MPR_struct &>(*cur);
            BOOST_TEST(mpr.RES_SCAL == _i1(2));
            BOOST_TEST(mpr.LLM_SCAL == _i1(2));
            BOOST_TEST(mpr.HLM_SCAL == _i1(2));
        }
    }

    add_data_record(true, pins, FloatS1D(npins, 2), FloatS1D(npins, 1), FloatS1D(npins, 3), FloatS(UTL_VOID), StringS("%FS"));
    if (!reader.eof() && (cur = reader.NextRecord())) {
        BOOST_TEST(cur -> Type() == Record::MPR);
        if (cur -> Type() == Record::MPR) {
            MPR_struct &mpr = static_cast<MPR_struct &>(*cur);
            BOOST_TEST(mpr.RES_SCAL == _i1(2));
            BOOST_TEST(mpr.LLM_SCAL == _i1(2));
            BOOST_TEST(mpr.HLM_SCAL == _i1(2));
        }
    }

    // Percent variable units
    add_data_record(false, pins, FloatS1D(npins, 2), FloatS(1), FloatS(3), FloatS(UTL_VOID), StringS(UTL_VOID), StringS("%FS"));
    if (!reader.eof() && (cur = reader.NextRecord())) {
        BOOST_TEST(cur -> Type() == Record::MPR);
        if (cur -> Type() == Record::MPR) {
            MPR_struct &mpr = static_cast<MPR_struct &>(*cur);
            BOOST_TEST(mpr.RES_SCAL == _i1(2));
            BOOST_TEST(mpr.LLM_SCAL == _i1(2));
            BOOST_TEST(mpr.HLM_SCAL == _i1(2));
        }
    }

    add_data_record(false, pins, FloatS1D(npins, 2), FloatS1D(npins, 1), FloatS1D(npins, 3), FloatS(UTL_VOID), StringS(UTL_VOID), StringS("%FS"));
    if (!reader.eof() && (cur = reader.NextRecord())) {
        BOOST_TEST(cur -> Type() == Record::MPR);
        if (cur -> Type() == Record::MPR) {
            MPR_struct &mpr = static_cast<MPR_struct &>(*cur);
            BOOST_TEST(mpr.RES_SCAL == _i1(2));
            BOOST_TEST(mpr.LLM_SCAL == _i1(2));
            BOOST_TEST(mpr.HLM_SCAL == _i1(2));
        }
    }

    EV_CURTP -> set_limit_scale_level(0);   // Legacy Unit Scale

    add_data_record(false, FloatS(2), FloatS(1), FloatS(3), FloatS(UTL_VOID), StringS("V"));
    if (!reader.eof() && (cur = reader.NextRecord())) {
        BOOST_TEST(cur -> Type() == Record::PTR);
        if (cur -> Type() == Record::PTR) {
            PTR_struct &ptr = static_cast<PTR_struct &>(*cur);
            BOOST_TEST(ptr.RES_SCAL == _i1(0));
            BOOST_TEST(ptr.LLM_SCAL == _i1(0));
            BOOST_TEST(ptr.HLM_SCAL == _i1(0));
        }
    }

    add_data_record(true, FloatS(2), FloatS(1), FloatS(3), FloatS(UTL_VOID), StringS("V"));
    if (!reader.eof() && (cur = reader.NextRecord())) {
        BOOST_TEST(cur -> Type() == Record::PTR);
        if (cur -> Type() == Record::PTR) {
            PTR_struct &ptr = static_cast<PTR_struct &>(*cur);
            BOOST_TEST(ptr.RES_SCAL == _i1(0));
            BOOST_TEST(ptr.LLM_SCAL == _i1(0));
            BOOST_TEST(ptr.HLM_SCAL == _i1(0));
        }
    }

    // Baseline scale
    add_data_record(false, FloatS(2), FloatS(1), FloatS(3), FloatS(.1), StringS(UTL_VOID));
    if (!reader.eof() && (cur = reader.NextRecord())) {
        BOOST_TEST(cur -> Type() == Record::PTR);
        if (cur -> Type() == Record::PTR) {
            PTR_struct &ptr = static_cast<PTR_struct &>(*cur);
            BOOST_TEST(ptr.RES_SCAL == _i1(3));
            BOOST_TEST(ptr.LLM_SCAL == _i1(3));
            BOOST_TEST(ptr.HLM_SCAL == _i1(3));
        }
    }

    // Baseline variable units
    add_data_record(false, FloatS("2V"), FloatS("1V"), FloatS("3V"), FloatS(UTL_VOID), StringS(UTL_VOID));
    if (!reader.eof() && (cur = reader.NextRecord())) {
        BOOST_TEST(cur -> Type() == Record::PTR);
        if (cur -> Type() == Record::PTR) {
            PTR_struct &ptr = static_cast<PTR_struct &>(*cur);
            BOOST_TEST(ptr.RES_SCAL == _i1(0));
            BOOST_TEST(ptr.LLM_SCAL == _i1(0));
            BOOST_TEST(ptr.HLM_SCAL == _i1(0));
        }
    }

    // Percent units
    add_data_record(false, FloatS(2), FloatS(1), FloatS(3), FloatS(UTL_VOID), StringS("%FS"));
    if (!reader.eof() && (cur = reader.NextRecord())) {
        BOOST_TEST(cur -> Type() == Record::PTR);
        if (cur -> Type() == Record::PTR) {
            PTR_struct &ptr = static_cast<PTR_struct &>(*cur);
            BOOST_TEST(ptr.RES_SCAL == _i1(0));
            BOOST_TEST(ptr.LLM_SCAL == _i1(0));
            BOOST_TEST(ptr.HLM_SCAL == _i1(0));
        }
    }

    add_data_record(true, FloatS(2), FloatS(1), FloatS(3), FloatS(UTL_VOID), StringS("%FS"));
    if (!reader.eof() && (cur = reader.NextRecord())) {
        BOOST_TEST(cur -> Type() == Record::PTR);
        if (cur -> Type() == Record::PTR) {
            PTR_struct &ptr = static_cast<PTR_struct &>(*cur);
            BOOST_TEST(ptr.RES_SCAL == _i1(0));
            BOOST_TEST(ptr.LLM_SCAL == _i1(0));
            BOOST_TEST(ptr.HLM_SCAL == _i1(0));
        }
    }

    // Percent variable units
    add_data_record(false, FloatS("2%FS"), FloatS("1%FS"), FloatS("3%FS"), FloatS(UTL_VOID), StringS(UTL_VOID));
    if (!reader.eof() && (cur = reader.NextRecord())) {
        BOOST_TEST(cur -> Type() == Record::PTR);
        if (cur -> Type() == Record::PTR) {
            PTR_struct &ptr = static_cast<PTR_struct &>(*cur);
            BOOST_TEST(ptr.RES_SCAL == _i1(0));
            BOOST_TEST(ptr.LLM_SCAL == _i1(0));
            BOOST_TEST(ptr.HLM_SCAL == _i1(0));
        }
    }

    // MPR Baseline units
    npins = pins.GetNumPins();
    add_data_record(false, pins, FloatS1D(npins, 2), FloatS1D(npins, 1), FloatS1D(npins, 3), FloatS(UTL_VOID), StringS("V"));
    if (!reader.eof() && (cur = reader.NextRecord())) {
        BOOST_TEST(cur -> Type() == Record::MPR);
        if (cur -> Type() == Record::MPR) {
            MPR_struct &mpr = static_cast<MPR_struct &>(*cur);
            BOOST_TEST(mpr.RES_SCAL == _i1(0));
            BOOST_TEST(mpr.LLM_SCAL == _i1(0));
            BOOST_TEST(mpr.HLM_SCAL == _i1(0));
        }
    }

    add_data_record(true, pins, FloatS1D(npins, 2), FloatS1D(npins, 1), FloatS1D(npins, 3), FloatS(UTL_VOID), StringS("V"));
    if (!reader.eof() && (cur = reader.NextRecord())) {
        BOOST_TEST(cur -> Type() == Record::MPR);
        if (cur -> Type() == Record::MPR) {
            MPR_struct &mpr = static_cast<MPR_struct &>(*cur);
            BOOST_TEST(mpr.RES_SCAL == _i1(0));
            BOOST_TEST(mpr.LLM_SCAL == _i1(0));
            BOOST_TEST(mpr.HLM_SCAL == _i1(0));
        }
    }

    // Baseline scale
    add_data_record(false, pins, FloatS1D(npins, 2), FloatS1D(npins, 1), FloatS1D(npins, 3), FloatS(.1), StringS(UTL_VOID));
    if (!reader.eof() && (cur = reader.NextRecord())) {
        BOOST_TEST(cur -> Type() == Record::MPR);
        if (cur -> Type() == Record::MPR) {
            MPR_struct &mpr = static_cast<MPR_struct &>(*cur);
            BOOST_TEST(mpr.RES_SCAL == _i1(3));
            BOOST_TEST(mpr.LLM_SCAL == _i1(3));
            BOOST_TEST(mpr.HLM_SCAL == _i1(3));
        }
    }

    // Baseline variable units
    add_data_record(false, pins, FloatS1D(npins, 2), FloatS(1), FloatS(3), FloatS(UTL_VOID), StringS(UTL_VOID), StringS("V"));
    if (!reader.eof() && (cur = reader.NextRecord())) {
        BOOST_TEST(cur -> Type() == Record::MPR);
        if (cur -> Type() == Record::MPR) {
            MPR_struct &mpr = static_cast<MPR_struct &>(*cur);
            BOOST_TEST(mpr.RES_SCAL == _i1(0));
            BOOST_TEST(mpr.LLM_SCAL == _i1(0));
            BOOST_TEST(mpr.HLM_SCAL == _i1(0));
        }
    }

    add_data_record(false, pins, FloatS1D(npins, 2), FloatS1D(npins, 1), FloatS1D(npins, 3), FloatS(UTL_VOID), StringS(UTL_VOID), StringS("V"));
    if (!reader.eof() && (cur = reader.NextRecord())) {
        BOOST_TEST(cur -> Type() == Record::MPR);
        if (cur -> Type() == Record::MPR) {
            MPR_struct &mpr = static_cast<MPR_struct &>(*cur);
            BOOST_TEST(mpr.RES_SCAL == _i1(0));
            BOOST_TEST(mpr.LLM_SCAL == _i1(0));
            BOOST_TEST(mpr.HLM_SCAL == _i1(0));
        }
    }

    // Percent units
    add_data_record(false, pins, FloatS1D(npins, 2), FloatS1D(npins, 1), FloatS1D(npins, 3), FloatS(UTL_VOID), StringS("%FS"));
    if (!reader.eof() && (cur = reader.NextRecord())) {
        BOOST_TEST(cur -> Type() == Record::MPR);
        if (cur -> Type() == Record::MPR) {
            MPR_struct &mpr = static_cast<MPR_struct &>(*cur);
            BOOST_TEST(mpr.RES_SCAL == _i1(0));
            BOOST_TEST(mpr.LLM_SCAL == _i1(0));
            BOOST_TEST(mpr.HLM_SCAL == _i1(0));
        }
    }

    add_data_record(true, pins, FloatS1D(npins, 2), FloatS1D(npins, 1), FloatS1D(npins, 3), FloatS(UTL_VOID), StringS("%FS"));
    if (!reader.eof() && (cur = reader.NextRecord())) {
        BOOST_TEST(cur -> Type() == Record::MPR);
        if (cur -> Type() == Record::MPR) {
            MPR_struct &mpr = static_cast<MPR_struct &>(*cur);
            BOOST_TEST(mpr.RES_SCAL == _i1(0));
            BOOST_TEST(mpr.LLM_SCAL == _i1(0));
            BOOST_TEST(mpr.HLM_SCAL == _i1(0));
        }
    }

    // Percent variable units
    add_data_record(false, pins, FloatS1D(npins, 2), FloatS(1), FloatS(3), FloatS(UTL_VOID), StringS(UTL_VOID), StringS("%FS"));
    if (!reader.eof() && (cur = reader.NextRecord())) {
        BOOST_TEST(cur -> Type() == Record::MPR);
        if (cur -> Type() == Record::MPR) {
            MPR_struct &mpr = static_cast<MPR_struct &>(*cur);
            BOOST_TEST(mpr.RES_SCAL == _i1(0));
            BOOST_TEST(mpr.LLM_SCAL == _i1(0));
            BOOST_TEST(mpr.HLM_SCAL == _i1(0));
        }
    }

    add_data_record(false, pins, FloatS1D(npins, 2), FloatS1D(npins, 1), FloatS1D(npins, 3), FloatS(UTL_VOID), StringS(UTL_VOID), StringS("%FS"));
    if (!reader.eof() && (cur = reader.NextRecord())) {
        BOOST_TEST(cur -> Type() == Record::MPR);
        if (cur -> Type() == Record::MPR) {
            MPR_struct &mpr = static_cast<MPR_struct &>(*cur);
            BOOST_TEST(mpr.RES_SCAL == _i1(0));
            BOOST_TEST(mpr.LLM_SCAL == _i1(0));
            BOOST_TEST(mpr.HLM_SCAL == _i1(0));
        }
    }
    EV_CURTP -> set_limit_scale_level(current_limit_scale);
}

BOOST_AUTO_TEST_SUITE_END()

//-----------------------------------------------------------------------------
bool init ()
{
    CompilePatterns("DLOGTestSUT.una", "D96");

    return true;
}

//-----------------------------------------------------------------------------
bool setupDlog ()
{
    // setup UnisonDatalog:ASCII datalog
    BaseSymbol * mid = TR_FindSymbol("UnisonDatalog", EV_MID_DATALOG_METHOD);
    if (!mid)
    {
        std::cout << "Cannot find 'UnisonDatalog'" << std::endl;
        return false;
    }
    EV_CURTP -> GetUTLDlogImmediate()[0] = *(UTL_DatalogMethod *)mid;
    EV_CURTP -> GetUTLDlogFormatNames()[0].strcpy("STDFV4", BASE_SHMINFO);

    // sync datalog records setup above
    extern void utl_install_dlmid();
    utl_install_dlmid();

    return true;
}

//-----------------------------------------------------------------------------
RUN_TESTS_UNO_WITH_SETUP("DLOGTestSUT.una", init, setupDlog);


