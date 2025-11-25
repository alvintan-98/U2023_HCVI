#include "STDFv4.h"
#include "tv_data_display.h"

namespace stdf = LTXC::STDFv4;

template<class T> struct TypeString { static const char * type() { return NULL; } };
template<> struct TypeString<stdf::_u1> { static const char * type() { return "$unsigned_char"; } };
template<> struct TypeString<stdf::_u2> { static const char * type() { return "$unsigned_short"; } };
template<> struct TypeString<stdf::_u4> { static const char * type() { return "$unsigned_int"; } };
template<> struct TypeString<stdf::_i1> { static const char * type() { return "$char"; } };
template<> struct TypeString<stdf::_i2> { static const char * type() { return "$short"; } };
template<> struct TypeString<stdf::_i4> { static const char * type() { return "$int"; } };
template<> struct TypeString<stdf::_r4> { static const char * type() { return "$float"; } };
template<> struct TypeString<stdf::_r8> { static const char * type() { return "$double"; } };



template<class T>
bool DebugMember(const char * name, T & val)
{
    void * ptr = &val;
    auto * type = TypeString<T>::type();
    if (type)
    {
        TV_ttf_add_row(name, type, ptr);
        return true;
    }
    return false;
}


template<class T>
struct DebugType
{
    bool operator()(T&) const { return false; }
};

// First, define the member extraction class
// for all record types and members
#define BEGIN_RECORD(REC)                                   \
    template<>                                              \
    struct DebugType<stdf::REC ## _struct>                  \
    {                                                       \
        typedef stdf::REC ## _struct type;                  \
        bool operator()(type& rec __attribute__((unused))) const \
        {                                                   \
            bool replace = false;                           \
            TV_ttf_add_row("RecordType", "$string", #REC);
#define MEMBER(mem, type)                                   \
            replace |= DebugMember(#mem, rec.mem);
#define END_RECORD()                                        \
            return replace;                                 \
        }                                                   \
    };

BEGIN_RECORD(PCR)
    MEMBER(HEAD_NUM, _u1)
    MEMBER(SITE_NUM, _u1)
    MEMBER(PART_CNT, _u4)
    MEMBER(RTST_CNT, _u4)
    MEMBER(ABRT_CNT, _u4)
    MEMBER(GOOD_CNT, _u4)
    MEMBER(FUNC_CNT, _u4)
END_RECORD()

BEGIN_RECORD(ATR)
    MEMBER(MOD_TIM, _u4)
    MEMBER(CMD_LINE, _cn)
END_RECORD()

BEGIN_RECORD(PGR)
    MEMBER(GRP_INDX, _u2)
    MEMBER(GRP_NAM, _cn)
    MEMBER(INDX_CNT, _u2)
    MEMBER(PMR_INDX, _kxu2)
END_RECORD()

BEGIN_RECORD(PRR)
    MEMBER(HEAD_NUM, _u1)
    MEMBER(SITE_NUM, _u1)
    MEMBER(PART_FLG, _b1)
    MEMBER(NUM_TEST, _u2)
    MEMBER(HARD_BIN, _u2)
    MEMBER(SOFT_BIN, _u2)
    MEMBER(X_COORD, _i2)
    MEMBER(Y_COORD, _i2)
    MEMBER(TEST_T, _u4)
    MEMBER(PART_ID, _cn)
    MEMBER(PART_TXT, _cn)
    MEMBER(PART_FIX, _bn)
END_RECORD()

BEGIN_RECORD(PMR)
    MEMBER(PMR_INDX, _u2)
    MEMBER(CHAN_TYP, _u2)
    MEMBER(CHAN_NAM, _cn)
    MEMBER(PHY_NAM, _cn)
    MEMBER(LOG_NAM, _cn)
    MEMBER(HEAD_NUM, _u1)
    MEMBER(SITE_NUM, _u1)
END_RECORD()

BEGIN_RECORD(PIR)
    MEMBER(HEAD_NUM, _u1)
    MEMBER(SITE_NUM, _u1)
END_RECORD()

BEGIN_RECORD(TSR)
    MEMBER(HEAD_NUM, _u1)
    MEMBER(SITE_NUM, _u1)
    MEMBER(TEST_TYP, _c1)
    MEMBER(TEST_NUM, _u4)
    MEMBER(EXEC_CNT, _u4)
    MEMBER(FAIL_CNT, _u4)
    MEMBER(ALRM_CNT, _u4)
    MEMBER(TEST_NAM, _cn)
    MEMBER(SEQ_NAME, _cn)
    MEMBER(TEST_LBL, _cn)
    MEMBER(OPT_FLAG, _cbitset)
    MEMBER(TEST_TIM, _r4)
    MEMBER(TEST_MIN, _r4)
    MEMBER(TEST_MAX, _r4)
    MEMBER(TST_SUMS, _r4)
    MEMBER(TST_SQRS, _r4)
END_RECORD()

BEGIN_RECORD(WIR)
    MEMBER(HEAD_NUM, _u1)
    MEMBER(SITE_GRP, _u1)
    MEMBER(START_T, _u4)
    MEMBER(WAFER_ID, _cn)
END_RECORD()

BEGIN_RECORD(EPS)
END_RECORD()

BEGIN_RECORD(MIR)
    MEMBER(SETUP_T, _u4)
    MEMBER(START_T, _u4)
    MEMBER(STAT_NUM, _u1)
    MEMBER(MODE_COD, _c1)
    MEMBER(RTST_COD, _c1)
    MEMBER(PROT_COD, _c1)
    MEMBER(BURN_TIM, _u2)
    MEMBER(CMOD_COD, _c1)
    MEMBER(LOT_ID, _cn)
    MEMBER(PART_TYP, _cn)
    MEMBER(NODE_NAM, _cn)
    MEMBER(TSTR_TYP, _cn)
    MEMBER(JOB_NAM, _cn)
    MEMBER(JOB_REV, _cn)
    MEMBER(SBLOT_ID, _cn)
    MEMBER(OPER_NAM, _cn)
    MEMBER(EXEC_TYP, _cn)
    MEMBER(EXEC_VER, _cn)
    MEMBER(TEST_COD, _cn)
    MEMBER(TST_TEMP, _cn)
    MEMBER(USER_TXT, _cn)
    MEMBER(AUX_FILE, _cn)
    MEMBER(PKG_TYP, _cn)
    MEMBER(FAMLY_ID, _cn)
    MEMBER(DATE_COD, _cn)
    MEMBER(FACIL_ID, _cn)
    MEMBER(FLOOR_ID, _cn)
    MEMBER(PROC_ID, _cn)
    MEMBER(OPER_FRQ, _cn)
    MEMBER(SPEC_NAM, _cn)
    MEMBER(SPEC_VER, _cn)
    MEMBER(FLOW_ID, _cn)
    MEMBER(SETUP_ID, _cn)
    MEMBER(DSGN_REV, _cn)
    MEMBER(ENG_ID, _cn)
    MEMBER(ROM_COD, _cn)
    MEMBER(SERL_NUM, _cn)
    MEMBER(SUPR_NAM, _cn)
END_RECORD()

BEGIN_RECORD(SDR)
    MEMBER(HEAD_NUM, _u1)
    MEMBER(SITE_GRP, _u1)
    MEMBER(SITE_CNT, _u1)
    MEMBER(SITE_NUM, _kxu1)
    MEMBER(HAND_TYP, _cn)
    MEMBER(HAND_ID, _cn)
    MEMBER(CARD_TYP, _cn)
    MEMBER(CARD_ID, _cn)
    MEMBER(LOAD_TYP, _cn)
    MEMBER(LOAD_ID, _cn)
    MEMBER(DIB_TYP, _cn)
    MEMBER(DIB_ID, _cn)
    MEMBER(CABL_TYP, _cn)
    MEMBER(CABL_ID, _cn)
    MEMBER(CONT_TYP, _cn)
    MEMBER(CONT_ID, _cn)
    MEMBER(LASR_TYP, _cn)
    MEMBER(LASR_ID, _cn)
    MEMBER(EXTR_TYP, _cn)
    MEMBER(EXTR_ID, _cn)
END_RECORD()

BEGIN_RECORD(DTR)
    MEMBER(TEXT_DAT, _cn)
END_RECORD()

BEGIN_RECORD(MRR)
    MEMBER(FINISH_T, _u4)
    MEMBER(DISP_COD, _c1)
    MEMBER(USR_DESC, _cn)
    MEMBER(EXC_DESC, _cn)
END_RECORD()

BEGIN_RECORD(SBR)
    MEMBER(HEAD_NUM, _u1)
    MEMBER(SITE_NUM, _u1)
    MEMBER(SBIN_NUM, _u2)
    MEMBER(SBIN_CNT, _u4)
    MEMBER(SBIN_PF, _c1)
    MEMBER(SBIN_NAM, _cn)
END_RECORD()

BEGIN_RECORD(MPR)
    MEMBER(TEST_NUM, _u4)
    MEMBER(HEAD_NUM, _u1)
    MEMBER(SITE_NUM, _u1)
    MEMBER(TEST_FLG, _b1)
    MEMBER(PARM_FLG, _b1)
    MEMBER(RTN_ICNT, _u2)
    MEMBER(RSLT_CNT, _u2)
    MEMBER(RTN_STAT, _kxn1)
    MEMBER(RTN_RSLT, _kxr4)
    MEMBER(TEST_TXT, _cn)
    MEMBER(ALARM_ID, _cn)
    MEMBER(OPT_FLAG, _cbitset)
    MEMBER(RES_SCAL, _i1)
    MEMBER(LLM_SCAL, _i1)
    MEMBER(HLM_SCAL, _i1)
    MEMBER(LO_LIMIT, _r4)
    MEMBER(HI_LIMIT, _r4)
    MEMBER(START_IN, _r4)
    MEMBER(INCR_IN, _r4)
    MEMBER(RTN_INDX, _kxu2)
    MEMBER(UNITS, _cn)
    MEMBER(UNITS_IN, _cn)
    MEMBER(C_RESFMT, _cn)
    MEMBER(C_LLMFMT, _cn)
    MEMBER(C_HLMFMT, _cn)
    MEMBER(LO_SPEC, _r4)
    MEMBER(HI_SPEC, _r4)
END_RECORD()

BEGIN_RECORD(HBR)
    MEMBER(HEAD_NUM, _u1)
    MEMBER(SITE_NUM, _u1)
    MEMBER(HBIN_NUM, _u2)
    MEMBER(HBIN_CNT, _u4)
    MEMBER(HBIN_PF, _c1)
    MEMBER(HBIN_NAM, _cn)
END_RECORD()

BEGIN_RECORD(PTR)
    MEMBER(TEST_NUM, _u4)
    MEMBER(HEAD_NUM, _u1)
    MEMBER(SITE_NUM, _u1)
    MEMBER(TEST_FLG, _b1)
    MEMBER(PARM_FLG, _b1)
    MEMBER(RESULT, _r4)
    MEMBER(TEST_TXT, _cn)
    MEMBER(ALARM_ID, _cn)
    MEMBER(OPT_FLAG, _cbitset)
    MEMBER(RES_SCAL, _i1)
    MEMBER(LLM_SCAL, _i1)
    MEMBER(HLM_SCAL, _i1)
    MEMBER(LO_LIMIT, _r4)
    MEMBER(HI_LIMIT, _r4)
    MEMBER(UNITS, _cn)
    MEMBER(C_RESFMT, _cn)
    MEMBER(C_LLMFMT, _cn)
    MEMBER(C_HLMFMT, _cn)
    MEMBER(LO_SPEC, _r4)
    MEMBER(HI_SPEC, _r4)
END_RECORD()

BEGIN_RECORD(PLR)
    MEMBER(GRP_CNT, _u2)
    MEMBER(GRP_INDX, _kxu2)
    MEMBER(GRP_MODE, _kxu2)
    MEMBER(GRP_RADX, _kxu1)
    MEMBER(PGM_CHAR, _kxcn)
    MEMBER(RTN_CHAR, _kxcn)
    MEMBER(PGM_CHAL, _kxcn)
    MEMBER(RTN_CHAL, _kxcn)
END_RECORD()

BEGIN_RECORD(RDR)
    MEMBER(NUM_BINS, _u2)
    MEMBER(RTST_BIN, _kxu2)
END_RECORD()

BEGIN_RECORD(WRR)
    MEMBER(HEAD_NUM, _u1)
    MEMBER(SITE_GRP, _u1)
    MEMBER(FINISH_T, _u4)
    MEMBER(PART_CNT, _u4)
    MEMBER(RTST_CNT, _u4)
    MEMBER(ABRT_CNT, _u4)
    MEMBER(GOOD_CNT, _u4)
    MEMBER(FUNC_CNT, _u4)
    MEMBER(WAFER_ID, _cn)
    MEMBER(FABWF_ID, _cn)
    MEMBER(FRAME_ID, _cn)
    MEMBER(MASK_ID, _cn)
    MEMBER(USR_DESC, _cn)
    MEMBER(EXC_DESC, _cn)
END_RECORD()

BEGIN_RECORD(FAR)
    MEMBER(CPU_TYPE, _u1)
    MEMBER(STDF_VER, _u1)
END_RECORD()

BEGIN_RECORD(FTR)
    MEMBER(TEST_NUM, _u4)
    MEMBER(HEAD_NUM, _u1)
    MEMBER(SITE_NUM, _u1)
    MEMBER(TEST_FLG, _b1)
    MEMBER(OPT_FLAG, _cbitset)
    MEMBER(CYCL_CNT, _u4)
    MEMBER(REL_VADR, _u4)
    MEMBER(REPT_CNT, _u4)
    MEMBER(NUM_FAIL, _u4)
    MEMBER(XFAIL_AD, _i4)
    MEMBER(YFAIL_AD, _i4)
    MEMBER(VECT_OFF, _i2)
    MEMBER(RTN_ICNT, _u2)
    MEMBER(PGM_ICNT, _u2)
    MEMBER(RTN_INDX, _kxu2)
    MEMBER(RTN_STAT, _kxn1)
    MEMBER(PGM_INDX, _kxu2)
    MEMBER(PGM_STAT, _kxn1)
    MEMBER(FAIL_PIN, _dn)
    MEMBER(VECT_NAM, _cn)
    MEMBER(TIME_SET, _cn)
    MEMBER(OP_CODE, _cn)
    MEMBER(TEST_TXT, _cn)
    MEMBER(ALARM_ID, _cn)
    MEMBER(PROG_TXT, _cn)
    MEMBER(RSLT_TXT, _cn)
    MEMBER(PATG_NUM, _u1)
    MEMBER(SPIN_MAP, _dn)
END_RECORD()

BEGIN_RECORD(WCR)
    MEMBER(WAFR_SIZ, _r4)
    MEMBER(DIE_HT, _r4)
    MEMBER(DIE_WID, _r4)
    MEMBER(WF_UNITS, _u1)
    MEMBER(WF_FLAT, _c1)
    MEMBER(CENTER_X, _i2)
    MEMBER(CENTER_Y, _i2)
    MEMBER(POS_X, _c1)
    MEMBER(POS_Y, _c1)
END_RECORD()

BEGIN_RECORD(GDR)
    MEMBER(FLD_CNT, _u2)
    MEMBER(GEN_DATA, _vn_vector)
END_RECORD()

BEGIN_RECORD(BPS)
    MEMBER(SEQ_NAME, _cn)
END_RECORD()


// Second, define the switch statement to cast the type:
#undef BEGIN_RECORD
#undef MEMBER
#undef END_RECORD
#define MEMBER(m,t)
#define END_RECORD()

