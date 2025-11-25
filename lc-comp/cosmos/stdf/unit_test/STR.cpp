/*
 * STR STDF test
 */

#include "Test.h"
using namespace LTXC::STDFv4;


static char rand_char()
{
    static const char *letters = "ABCDEFGHIJKLMNOPQRSTUVWYXZabcdefghijklmnopqrstuvwxyz0123456789aB";
    return letters[rand() & 0x3F];
}

static const char *rand_str(int len)
{
    static char buff[512];
    int ii = 0;
    for (; ii < len; ii++)
        buff[ii] = rand_char();
    buff[ii] = '\0';
    return buff;
}

static void StuffSTR(STR_struct &rec, int disable = 0)
{
    unsigned int ii;
    rec.CONT_FLG = 0;
    rec.TEST_NUM = rand();
    rec.HEAD_NUM = 1;
    rec.SITE_NUM = rand() & 0x3F;
    rec.PSR_REF = rand() & 0xFFF;
    rec.TEST_FLG = 0x80;
    rec.LOG_TYP = rand_str(rand() & 0xF);
    rec.TEST_TXT = rand_str(rand() & 0xF);
    rec.ALARM_ID = rand_str(rand() & 0xF);
    rec.PROG_TXT = rand_str(rand() & 0xF);
    rec.RSLT_TXT = rand_str(rand() & 0xF);
    rec.Z_VAL = 3;
    int bit = 0, flag = 0;
    flag = (disable & (1 << bit++)) ? 2 : 1;
    flag |= (disable & (1 << bit++)) ? 8 : 4;
    rec.FMU_FLG = flag;
    if ((rec.FMU_FLG & 3) == 1) {
        rec.MASK_MAP.resize(32);
        int set1 = rand();
        for (ii = 0; ii < 32; ii++)
            if (set1 & (1 << ii))
                rec.MASK_MAP.set(ii, true);
    }
    if ((rec.FMU_FLG & 0xC) == 4) {
        rec.FAL_MAP.resize(32);
        int set1 = rand();
        for (ii = 0; ii < 32; ii++)
            if (set1 & (1 << ii))
                rec.FAL_MAP.set(ii, true);
    }
    rec.CYC_CNT = rand();
    rec.TOTF_CNT = rand();
    rec.TOTL_CNT = rec.TOTF_CNT;
    rec.CYC_BASE = rand();
    rec.BIT_BASE = rand();
    rec.COND_CNT = (disable & (1 << bit++)) ? 0 : rand() & 0xF;
    rec.LIM_CNT = (disable & (1 << bit++)) ? 0 : rand() & 0xF;
    rec.CYC_SIZE = 4;
    rec.PMR_SIZE = 2;
    rec.CHN_SIZE = 4;
    rec.PAT_SIZE = 2;
    rec.BIT_SIZE = 4;
    rec.U1_SIZE = 4;
    rec.U2_SIZE = 2;
    rec.U3_SIZE = 1;
    rec.UTX_SIZE = 10;
    rec.CAP_BGN = rand() & 0xFFF;
    rec.LIM_INDX.resize(rec.LIM_CNT);
    for (ii = 0; ii < rec.LIM_CNT; ii++)
        rec.LIM_INDX[ii] = rand() & 0xFFFF;

    rec.LIM_SPEC.resize(rec.LIM_CNT);
    for (ii = 0; ii < rec.LIM_CNT; ii++)
        rec.LIM_SPEC[ii] = rand();

    rec.COND_LST.resize(rec.COND_CNT);
    for (ii = 0; ii < rec.COND_CNT; ii++)
        rec.COND_LST[ii] = rand_str(rand() & 0xF);

    rec.CYCO_CNT = (disable & (1 << bit++)) ? 0 : rand() & 0x1FFFF;
    rec.CYC_OFST.resize(rec.CYCO_CNT);
    for (ii = 0; ii < rec.CYCO_CNT; ii++)
        rec.CYC_OFST[ii] = rand();

    rec.PMR_CNT = (disable & (1 << bit++)) ? 0 : rand() & 0x1FFFF;
    rec.PMR_INDX.resize(rec.PMR_CNT);
    for (ii = 0; ii < rec.PMR_CNT; ii++)
        rec.PMR_INDX[ii] = rand() & 0xFFFF;

    rec.CHN_CNT = (disable & (1 << bit++)) ? 0 : rand() & 0x1FFF;
    rec.CHN_NUM.resize(rec.CHN_CNT);
    for (ii = 0; ii < rec.CHN_CNT; ii++)
        rec.CHN_NUM[ii] = rand();

    rec.EXP_CNT = (disable & (1 << bit++)) ? 0 : rand() & 0x1FFFF;
    rec.EXP_DATA.resize(rec.EXP_CNT);
    for (ii = 0; ii < rec.EXP_CNT; ii++)
        rec.EXP_DATA[ii] = rand_char();

    rec.CAP_CNT = (disable & (1 << bit++)) ? 0 : rand() & 0x1FFF;
    rec.CAP_DATA.resize(rec.CAP_CNT);
    for (ii = 0; ii < rec.CAP_CNT; ii++)
        rec.CAP_DATA[ii] = rand_char();

    rec.NEW_CNT = (disable & (1 << bit++)) ? 0 : rand() & 0x1FFF;
    rec.NEW_DATA.resize(rec.NEW_CNT);
    for (ii = 0; ii < rec.NEW_CNT; ii++)
        rec.NEW_DATA[ii] = rand_char();

    rec.PAT_CNT = (disable & (1 << bit++)) ? 0 : rand() & 0x1FFF;
    rec.PAT_NUM.resize(rec.PAT_CNT);
    for (ii = 0; ii < rec.PAT_CNT; ii++)
        rec.PAT_NUM[ii] = rand() & 0xF;

    rec.BPOS_CNT = (disable & (1 << bit++)) ? 0 : rand() & 0x1FFF;
    rec.BIT_POS.resize(rec.BPOS_CNT);
    for (ii = 0; ii < rec.BPOS_CNT; ii++)
        rec.BIT_POS[ii] = rand();

    rec.USR1_CNT = (disable & (1 << bit++)) ? 0 : rand() & 0x1FFF;
    rec.USR1.resize(rec.USR1_CNT);
    for (ii = 0; ii < rec.USR1_CNT; ii++)
        rec.USR1[ii] = rand();

    rec.USR2_CNT = (disable & (1 << bit++)) ? 0 : rand() & 0x1FFF;
    rec.USR2.resize(rec.USR2_CNT);
    for (ii = 0; ii < rec.USR2_CNT; ii++)
        rec.USR2[ii] = rand() & 0xFFFF;

    rec.USR3_CNT = (disable & (1 << bit++)) ? 0 : rand() & 0x1FFF;
    rec.USR3.resize(rec.USR3_CNT);
    for (ii = 0; ii < rec.USR3_CNT; ii++)
        rec.USR3[ii] = rand() & 0xFF;

    rec.TXT_CNT = (disable & (1 << bit++)) ? 0 : rand() & 0x1FFF;
    rec.USER_TXT.resize(rec.TXT_CNT);
    for (ii = 0; ii < rec.TXT_CNT; ii++)
        rec.USER_TXT[ii] = rand_str(rec.UTX_SIZE);
}

BOOST_AUTO_TEST_SUITE(STR)

BOOST_AUTO_TEST_CASE(STR_Basic)
{

    unsigned int disables[] = { 0, 0xAAAAAAAA, 0x5555555, 0xFFFFFFFF };
    for (unsigned int tn = 0; tn < sizeof(disables)/sizeof(disables[0]); tn++) {
        WriterReader wr(TEST_DEBUG_STDF ? "STR_Basic.std" : "");
        STR_struct wRec;
        StuffSTR(wRec, disables[tn]);

        wr.Write(wRec);
        wr.Flush();

        BOOST_REQUIRE(!wr.eof());
        record_ptr_type rec_ptr = wr.NextRecord();
        BOOST_REQUIRE(wr.eof());

        STR_struct & rRec = rec_ptr->Get<STR_struct>();

        BOOST_REQUIRE(wRec.CONT_FLG == rRec.CONT_FLG);
        BOOST_REQUIRE(wRec.TEST_NUM == rRec.TEST_NUM);
        BOOST_REQUIRE(wRec.HEAD_NUM == rRec.HEAD_NUM);
        BOOST_REQUIRE(wRec.SITE_NUM == rRec.SITE_NUM);
        BOOST_REQUIRE(wRec.PSR_REF == rRec.PSR_REF);
        BOOST_REQUIRE(wRec.TEST_FLG == rRec.TEST_FLG);
        BOOST_REQUIRE(wRec.LOG_TYP == rRec.LOG_TYP);
        BOOST_REQUIRE(wRec.TEST_TXT == rRec.TEST_TXT);
        BOOST_REQUIRE(wRec.ALARM_ID == rRec.ALARM_ID);
        BOOST_REQUIRE(wRec.PROG_TXT == rRec.PROG_TXT);
        BOOST_REQUIRE(wRec.RSLT_TXT == rRec.RSLT_TXT);
        BOOST_REQUIRE(wRec.Z_VAL == rRec.Z_VAL);
        BOOST_REQUIRE(wRec.FMU_FLG == rRec.FMU_FLG);
        BOOST_REQUIRE(wRec.MASK_MAP == rRec.MASK_MAP);
        BOOST_REQUIRE(wRec.FAL_MAP == rRec.FAL_MAP);
        BOOST_REQUIRE(wRec.CYC_CNT == rRec.CYC_CNT);
        BOOST_REQUIRE(wRec.TOTF_CNT == rRec.TOTF_CNT);
        BOOST_REQUIRE(wRec.TOTL_CNT == rRec.TOTL_CNT);
        BOOST_REQUIRE(wRec.CYC_BASE == rRec.CYC_BASE);
        BOOST_REQUIRE(wRec.BIT_BASE == rRec.BIT_BASE);
        BOOST_REQUIRE(wRec.COND_CNT == rRec.COND_CNT);
        BOOST_REQUIRE(wRec.LIM_CNT == rRec.LIM_CNT);
        BOOST_REQUIRE(wRec.CYC_SIZE == rRec.CYC_SIZE);
        BOOST_REQUIRE(wRec.PMR_SIZE == rRec.PMR_SIZE);
        BOOST_REQUIRE(wRec.CHN_SIZE == rRec.CHN_SIZE);
        BOOST_REQUIRE(wRec.PAT_SIZE == rRec.PAT_SIZE);
        BOOST_REQUIRE(wRec.BIT_SIZE == rRec.BIT_SIZE);
        BOOST_REQUIRE(wRec.U1_SIZE == rRec.U1_SIZE);
        BOOST_REQUIRE(wRec.U2_SIZE == rRec.U2_SIZE);
        BOOST_REQUIRE(wRec.U3_SIZE == rRec.U3_SIZE);
        BOOST_REQUIRE(wRec.UTX_SIZE == rRec.UTX_SIZE);
        BOOST_REQUIRE(wRec.CAP_BGN == rRec.CAP_BGN);
        BOOST_REQUIRE(wRec.LIM_CNT == rRec.LIM_INDX.size());
        BOOST_REQUIRE(wRec.LIM_INDX == rRec.LIM_INDX);
        BOOST_REQUIRE(wRec.LIM_CNT == rRec.LIM_SPEC.size());
        BOOST_REQUIRE(wRec.LIM_SPEC == rRec.LIM_SPEC);
        BOOST_REQUIRE(wRec.COND_CNT == rRec.COND_LST.size());
        BOOST_REQUIRE(wRec.COND_LST == rRec.COND_LST);
        BOOST_REQUIRE(wRec.CYCO_CNT == rRec.CYCO_CNT);
        BOOST_REQUIRE(wRec.CYCO_CNT == rRec.CYC_OFST.size());
        BOOST_REQUIRE(wRec.CYC_OFST == rRec.CYC_OFST);
        BOOST_REQUIRE(wRec.PMR_CNT == rRec.PMR_CNT);
        BOOST_REQUIRE(wRec.PMR_CNT == rRec.PMR_INDX.size());
        BOOST_REQUIRE(wRec.PMR_INDX == rRec.PMR_INDX);
        BOOST_REQUIRE(wRec.CHN_CNT == rRec.CHN_CNT);
        BOOST_REQUIRE(wRec.CHN_CNT == rRec.CHN_NUM.size());
        BOOST_REQUIRE(wRec.CHN_NUM == rRec.CHN_NUM);
        BOOST_REQUIRE(wRec.EXP_CNT == rRec.EXP_CNT);
        BOOST_REQUIRE(wRec.EXP_CNT == rRec.EXP_DATA.size());
        BOOST_REQUIRE(wRec.EXP_DATA == rRec.EXP_DATA);
        BOOST_REQUIRE(wRec.CAP_CNT == rRec.CAP_CNT);
        BOOST_REQUIRE(wRec.CAP_CNT == rRec.CAP_DATA.size());
        BOOST_REQUIRE(wRec.CAP_DATA == rRec.CAP_DATA);
        BOOST_REQUIRE(wRec.NEW_CNT == rRec.NEW_CNT);
        BOOST_REQUIRE(wRec.NEW_CNT == rRec.NEW_DATA.size());
        BOOST_REQUIRE(wRec.NEW_DATA == rRec.NEW_DATA);
        BOOST_REQUIRE(wRec.PAT_CNT == rRec.PAT_CNT);
        BOOST_REQUIRE(wRec.PAT_CNT == rRec.PAT_NUM.size());
        BOOST_REQUIRE(wRec.PAT_NUM == rRec.PAT_NUM);
        BOOST_REQUIRE(wRec.BPOS_CNT == rRec.BPOS_CNT);
        BOOST_REQUIRE(wRec.BPOS_CNT == rRec.BIT_POS.size());
        BOOST_REQUIRE(wRec.BIT_POS == rRec.BIT_POS);
        BOOST_REQUIRE(wRec.USR1_CNT == rRec.USR1_CNT);
        BOOST_REQUIRE(wRec.USR1_CNT == rRec.USR1.size());
        BOOST_REQUIRE(wRec.USR1 == rRec.USR1);
        BOOST_REQUIRE(wRec.USR2_CNT == rRec.USR2_CNT);
        BOOST_REQUIRE(wRec.USR2_CNT == rRec.USR2.size());
        BOOST_REQUIRE(wRec.USR2 == rRec.USR2);
        BOOST_REQUIRE(wRec.USR3_CNT == rRec.USR3_CNT);
        BOOST_REQUIRE(wRec.USR3_CNT == rRec.USR3.size());
        BOOST_REQUIRE(wRec.USR3 == rRec.USR3);
        BOOST_REQUIRE(wRec.TXT_CNT == rRec.TXT_CNT);
        BOOST_REQUIRE(wRec.TXT_CNT == rRec.USER_TXT.size());
        BOOST_REQUIRE(wRec.USER_TXT == rRec.USER_TXT);
    }
}

BOOST_AUTO_TEST_SUITE_END()
