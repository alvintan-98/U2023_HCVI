/*
 * MIR STDF test
 */

#include "Test.h"

BOOST_AUTO_TEST_SUITE(MIR)

BOOST_AUTO_TEST_CASE(MIR_Basic)
{
    WriterReader wr(TEST_DEBUG_STDF ? "MIR_Basic.std" : "");

    MIR_struct wRec;

    _u4 SETUP_T = 10;
    _u4 START_T = 1549291;
    _u1 STAT_NUM = 5;
    _c1 MODE_COD = 2;
    _c1 RTST_COD = 3;
    _c1 PROT_COD = 4;
    _u2 BURN_TIM = 12345;
    _c1 CMOD_COD = 3;
    _cn LOT_ID = "Lot id";
    _cn PART_TYP = "Part type";
    _cn NODE_NAM = "Node name";
    _cn TSTR_TYP = "Tester type";
    _cn JOB_NAM = "Job name";
    _cn JOB_REV = "Job revision";
    _cn SBLOT_ID = "Sublot id";
    _cn OPER_NAM = "Operator name";
    _cn EXEC_TYP = "Exec type";
    _cn EXEC_VER = "Exec version";
    _cn TEST_COD = "Test code";
    _cn TST_TEMP = "Test temp";
    _cn USER_TXT = "User text";
    _cn AUX_FILE = "Aux file";
    _cn PKG_TYP = "Package type";
    _cn FAMLY_ID = "Family id";
    _cn DATE_COD = "Date code";
    _cn FACIL_ID = "Facility id";
    _cn FLOOR_ID = "Floor id";
    _cn PROC_ID = "Proc id";
    _cn OPER_FRQ = "Oper frequency";
    _cn SPEC_NAM = "Spec name";
    _cn SPEC_VER = "Spec version";
    _cn FLOW_ID = "Flow id";
    _cn SETUP_ID = "Setup id";
    _cn DSGN_REV = "Design revision";
    _cn ENG_ID = "Engineer id";
    _cn ROM_COD = "Rom code";
    _cn SERL_NUM = "Serial number";
    _cn SUPR_NAM = "Supr name";

    wRec.SETUP_T = SETUP_T;
    wRec.START_T = START_T;
    wRec.STAT_NUM = STAT_NUM;
    wRec.MODE_COD = MODE_COD;
    wRec.RTST_COD = RTST_COD;
    wRec.PROT_COD = PROT_COD;
    wRec.BURN_TIM = BURN_TIM;
    wRec.CMOD_COD = CMOD_COD;
    wRec.LOT_ID = LOT_ID;
    wRec.PART_TYP = PART_TYP;
    wRec.NODE_NAM = NODE_NAM;
    wRec.TSTR_TYP = TSTR_TYP;
    wRec.JOB_NAM = JOB_NAM;
    wRec.JOB_REV = JOB_REV;
    wRec.SBLOT_ID = SBLOT_ID;
    wRec.OPER_NAM = OPER_NAM;
    wRec.EXEC_TYP = EXEC_TYP;
    wRec.EXEC_VER = EXEC_VER;
    wRec.TEST_COD = TEST_COD;
    wRec.TST_TEMP = TST_TEMP;
    wRec.USER_TXT = USER_TXT;
    wRec.AUX_FILE = AUX_FILE;
    wRec.PKG_TYP = PKG_TYP;
    wRec.FAMLY_ID = FAMLY_ID;
    wRec.DATE_COD = DATE_COD;
    wRec.FACIL_ID = FACIL_ID;
    wRec.FLOOR_ID = FLOOR_ID;
    wRec.PROC_ID = PROC_ID;
    wRec.OPER_FRQ = OPER_FRQ;
    wRec.SPEC_NAM = SPEC_NAM;
    wRec.SPEC_VER = SPEC_VER;
    wRec.FLOW_ID = FLOW_ID;
    wRec.SETUP_ID = SETUP_ID;
    wRec.DSGN_REV = DSGN_REV;
    wRec.ENG_ID = ENG_ID;
    wRec.ROM_COD = ROM_COD;
    wRec.SERL_NUM = SERL_NUM;
    wRec.SUPR_NAM = SUPR_NAM;

    wr.Write(wRec);
    wr.Flush();

    BOOST_REQUIRE(!wr.eof());
    record_ptr_type rec_ptr = wr.NextRecord();
    BOOST_REQUIRE(wr.eof());

    MIR_struct & rRec = rec_ptr->Get<MIR_struct>();

    BOOST_REQUIRE(SETUP_T == rRec.SETUP_T);
    BOOST_REQUIRE(START_T == rRec.START_T);
    BOOST_REQUIRE(STAT_NUM == rRec.STAT_NUM);
    BOOST_REQUIRE(MODE_COD == rRec.MODE_COD);
    BOOST_REQUIRE(RTST_COD == rRec.RTST_COD);
    BOOST_REQUIRE(PROT_COD == rRec.PROT_COD);
    BOOST_REQUIRE(BURN_TIM == rRec.BURN_TIM);
    BOOST_REQUIRE(CMOD_COD == rRec.CMOD_COD);
    BOOST_REQUIRE(LOT_ID == rRec.LOT_ID);
    BOOST_REQUIRE(PART_TYP == rRec.PART_TYP);
    BOOST_REQUIRE(NODE_NAM == rRec.NODE_NAM);
    BOOST_REQUIRE(TSTR_TYP == rRec.TSTR_TYP);
    BOOST_REQUIRE(JOB_NAM == rRec.JOB_NAM);
    BOOST_REQUIRE(JOB_REV == rRec.JOB_REV);
    BOOST_REQUIRE(SBLOT_ID == rRec.SBLOT_ID);
    BOOST_REQUIRE(OPER_NAM == rRec.OPER_NAM);
    BOOST_REQUIRE(EXEC_TYP == rRec.EXEC_TYP);
    BOOST_REQUIRE(EXEC_VER == rRec.EXEC_VER);
    BOOST_REQUIRE(TEST_COD == rRec.TEST_COD);
    BOOST_REQUIRE(TST_TEMP == rRec.TST_TEMP);
    BOOST_REQUIRE(USER_TXT == rRec.USER_TXT);
    BOOST_REQUIRE(AUX_FILE == rRec.AUX_FILE);
    BOOST_REQUIRE(PKG_TYP == rRec.PKG_TYP);
    BOOST_REQUIRE(FAMLY_ID == rRec.FAMLY_ID);
    BOOST_REQUIRE(DATE_COD == rRec.DATE_COD);
    BOOST_REQUIRE(FACIL_ID == rRec.FACIL_ID);
    BOOST_REQUIRE(FLOOR_ID == rRec.FLOOR_ID);
    BOOST_REQUIRE(PROC_ID == rRec.PROC_ID);
    BOOST_REQUIRE(OPER_FRQ == rRec.OPER_FRQ);
    BOOST_REQUIRE(SPEC_NAM == rRec.SPEC_NAM);
    BOOST_REQUIRE(SPEC_VER == rRec.SPEC_VER);
    BOOST_REQUIRE(FLOW_ID == rRec.FLOW_ID);
    BOOST_REQUIRE(SETUP_ID == rRec.SETUP_ID);
    BOOST_REQUIRE(DSGN_REV == rRec.DSGN_REV);
    BOOST_REQUIRE(ENG_ID == rRec.ENG_ID);
    BOOST_REQUIRE(ROM_COD == rRec.ROM_COD);
    BOOST_REQUIRE(SERL_NUM == rRec.SERL_NUM);
    BOOST_REQUIRE(SUPR_NAM == rRec.SUPR_NAM);

}

BOOST_AUTO_TEST_SUITE_END()
