#include <boost/phoenix/function/adapt_function.hpp>
#include <internal/STDFv4RecordDeserialize.h>


namespace LTXC
{
    namespace STDFv4
    {
        static size_t count_arrays_impl(_b1 bits)
        {
            _cbitset fmuFlags { static_cast<unsigned long long>(bits) };
            return ((fmuFlags.test(0) && !fmuFlags.test(1)) ? 1 : 0) + 
                   ((fmuFlags.test(2) && !fmuFlags.test(3)) ? 1 : 0);
        }
        BOOST_PHOENIX_ADAPT_FUNCTION(size_t, count_arrays, count_arrays_impl, 1)

        const Record::TYPES TYPE = Record::STR;

        template<Reader::ENDIAN_TYPE END>
        Parser<END,TYPE>::Parser() : Parser<END,TYPE>::base_type(_parser)
        {
            _parser = (
                      byte() >> // _b1 CONT_FLG
                      dword() >> // _u4 TEST_NUM
                      qi::repeat(2)[byte()] >> // _u1 HEAD_NUM, SITE_NUM
                      word() >> // _u2 PSR_REF
                      byte() >> // _b1 TEST_FLG
                      qi::repeat(5)[stdf_str] >> // _cn LOG_TYP, TEST_TXT, ALARM_ID, PROG_TXT, RSLT_TXT
                      byte() >> // _u1 Z_VAL
                      byte()[qi::_a = count_arrays(qi::_1)] >> // _b1 FMU_FLG
                      qi::repeat(qi::_a)[stdf_dn] >> // optional _dn MASK_MAP, FAL_MAP
                      qword() >> // _u8 CYC_CNT
                      qi::repeat(2)[dword()] >> // _u4 TOTF_CNT, TOTL_CNT
                      qword() >> // _u9 CYC_BASE
                      dword() >> // _u4 BIT_BASE
                      word()[qi::_b = qi::_1] >> // _u2 COND_CNT - stored in local 'qi::_b' as it's used as the size for COND_LST
                      word()[qi::_c = qi::_1] >> // _u2 LIM_CNT - stored in local 'qi::_c' as it's used as the size for LIM_INDX, LIM_SPEC
                      qi::repeat(9)[byte()] >> // _u1 CYC_SIZE, PMR_SIZE, CHN_SIZE, PAT_SIZE, BIT_SIZE, U1_SIZE, U2_SIZE, U3_SIZE, UTX_SIZE
                      word() >> // _u2 CAP_BGN
                      qi::repeat(qi::_c)[word()] >> // _kxu2 LIM_INDX
                      qi::repeat(qi::_c)[dword()] >> // _kxu4 LIM_SPEC
                      qi::repeat(qi::_b)[stdf_str] >> // _kxcn COND_LST
                      word()[qi::_c = qi::_1] >> // _u2 CYCO_CNT - stored in local 'qi::_c' as it's used as the size for CYC_OFST
                      qi::repeat(qi::_c)[qword()] >> // _kxu8 CYC_OFST
                      word()[qi::_c = qi::_1] >> // _u2 PMR_CNT - stored in local 'qi::_c' as it's used as the size for PMR_INDX
                      qi::repeat(qi::_c)[word()] >> // _kxu2 PMR_INDX
                      word()[qi::_c = qi::_1] >> // _u2 CHN_CNT - stored in local 'qi::_c' as it's used as the size for CHN_NUM
                      qi::repeat(qi::_c)[dword()] >> // _kxu4 CHN_NUM
                      word()[qi::_c = qi::_1] >> // _u2 EXP_CNT - stored in local 'qi::_c' as it's used as the size for EXP_DATA
                      qi::repeat(qi::_c)[byte()] >> // _kxu1 EXP_DATA
                      word()[qi::_c = qi::_1] >> // _u2 CAP_CNT - stored in local 'qi::_c' as it's used as the size for CAP_DATA
                      qi::repeat(qi::_c)[byte()] >> // _kxu1 CAP_DATA
                      word()[qi::_c = qi::_1] >> // _u2 NEW_CNT - stored in local 'qi::_c' as it's used as the size for NEW_DATA
                      qi::repeat(qi::_c)[byte()] >> // _kxu1 NEW_DATA
                      word()[qi::_c = qi::_1] >> // _u2 PAT_CNT - stored in local 'qi::_c' as it's used as the size for PAT_NUM
                      qi::repeat(qi::_c)[word()] >> // _kxu2 PAT_NUM
                      word()[qi::_c = qi::_1] >> // _u2 BPOS_CNT - stored in local 'qi::_c' as it's used as the size for BIT_POS
                      qi::repeat(qi::_c)[dword()] >> // _kxu4 BIT_POS
                      word()[qi::_c = qi::_1] >> // _u2 USR1_CNT - stored in local 'qi::_c' as it's used as the size for USR1
                      qi::repeat(qi::_c)[dword()] >> // _kxu4 USR1
                      word()[qi::_c = qi::_1] >> // _u2 USR2_CNT - stored in local 'qi::_c' as it's used as the size for USR2
                      qi::repeat(qi::_c)[word()] >> // _kxu2 USR2
                      word()[qi::_c = qi::_1] >> // _u2 USR3_CNT - stored in local 'qi::_c' as it's used as the size for USR3
                      qi::repeat(qi::_c)[byte()] >> // _kxu1 USR3
                      word()[qi::_c = qi::_1] >> // _u2 TXT_CNT - stored in local 'qi::_c' as it's used as the size for USER_TXT
                      qi::repeat(qi::_c)[stdf_str] // _kxcn USER_TXT
                )[ParserCallback<Parser>()]; 
        }

        template<Reader::ENDIAN_TYPE END>
        void Parser<END,TYPE>::loadBrokenParser()
        {
            _parser = (
                      byte() >> // _b1 CONT_FLG
                      dword() >> // _u4 TEST_NUM
                      qi::repeat(2)[byte()] >> // _u1 HEAD_NUM, SITE_NUM
                      word() >> // _u2 PSR_REF
                      byte() >> // _b1 TEST_FLG
                      qi::repeat(5)[stdf_str] >> // _cn LOG_TYP, TEST_TXT, ALARM_ID, PROG_TXT, RSLT_TXT
                      byte() >> // _u1 Z_VAL
                      byte() >> // _b1 FMU_FLG
                      qi::repeat(2)[stdf_dn] >> // optional _dn MASK_MAP, FAL_MAP
                      qword() >> // _u8 CYC_CNT
                      qi::repeat(2)[dword()] >> // _u4 TOTF_CNT, TOTL_CNT
                      qword() >> // _u9 CYC_BASE
                      dword() >> // _u4 BIT_BASE
                      word()[qi::_b = qi::_1] >> // _u2 COND_CNT - stored in local 'qi::_b' as it's used as the size for COND_LST
                      word()[qi::_c = qi::_1] >> // _u2 LIM_CNT - stored in local 'qi::_c' as it's used as the size for LIM_INDX, LIM_SPEC
                      qi::repeat(9)[byte()] >> // _u1 CYC_SIZE, PMR_SIZE, CHN_SIZE, PAT_SIZE, BIT_SIZE, U1_SIZE, U2_SIZE, U3_SIZE, UTX_SIZE
                      word() >> // _u2 CAP_BGN
                      qi::repeat(qi::_c)[word()] >> // _kxu2 LIM_INDX
                      qi::repeat(qi::_c)[dword()] >> // _kxu4 LIM_SPEC
                      qi::repeat(qi::_b)[stdf_str] >> // _kxcn COND_LST
                      word()[qi::_c = qi::_1] >> // _u2 CYCO_CNT - stored in local 'qi::_c' as it's used as the size for CYC_OFST
                      qi::repeat(qi::_c)[qword()] >> // _kxu8 CYC_OFST
                      word()[qi::_c = qi::_1] >> // _u2 PMR_CNT - stored in local 'qi::_c' as it's used as the size for PMR_INDX
                      qi::repeat(qi::_c)[word()] >> // _kxu2 PMR_INDX
                      word()[qi::_c = qi::_1] >> // _u2 CHN_CNT - stored in local 'qi::_c' as it's used as the size for CHN_NUM
                      qi::repeat(qi::_c)[dword()] >> // _kxu4 CHN_NUM
                      word()[qi::_c = qi::_1] >> // _u2 EXP_CNT - stored in local 'qi::_c' as it's used as the size for EXP_DATA
                      qi::repeat(qi::_c)[byte()] >> // _kxu1 EXP_DATA
                      word()[qi::_c = qi::_1] >> // _u2 CAP_CNT - stored in local 'qi::_c' as it's used as the size for CAP_DATA
                      qi::repeat(qi::_c)[byte()] >> // _kxu1 CAP_DATA
                      word()[qi::_c = qi::_1] >> // _u2 NEW_CNT - stored in local 'qi::_c' as it's used as the size for NEW_DATA
                      qi::repeat(qi::_c)[byte()] >> // _kxu1 NEW_DATA
                      word()[qi::_c = qi::_1] >> // _u2 PAT_CNT - stored in local 'qi::_c' as it's used as the size for PAT_NUM
                      qi::repeat(qi::_c)[word()] >> // _kxu2 PAT_NUM
                      word()[qi::_c = qi::_1] >> // _u2 BPOS_CNT - stored in local 'qi::_c' as it's used as the size for BIT_POS
                      qi::repeat(qi::_c)[dword()] >> // _kxu4 BIT_POS
                      word()[qi::_c = qi::_1] >> // _u2 USR1_CNT - stored in local 'qi::_c' as it's used as the size for USR1
                      qi::repeat(qi::_c)[dword()] >> // _kxu4 USR1
                      word()[qi::_c = qi::_1] >> // _u2 USR2_CNT - stored in local 'qi::_c' as it's used as the size for USR2
                      qi::repeat(qi::_c)[word()] >> // _kxu2 USR2
                      word()[qi::_c = qi::_1] >> // _u2 USR3_CNT - stored in local 'qi::_c' as it's used as the size for USR3
                      qi::repeat(qi::_c)[byte()] >> // _kxu1 USR3
                      word()[qi::_c = qi::_1] >> // _u2 TXT_CNT - stored in local 'qi::_c' as it's used as the size for USER_TXT
                      qi::repeat(qi::_c)[stdf_str] // _kxcn USER_TXT
                )[ParserCallback<Parser>()];
        }

        template<Reader::ENDIAN_TYPE END>
        template<class A, class B, class C>
        void Parser<END,TYPE>::callback(A & a, B & b, C &) const
        {
            std::shared_ptr<STR_struct> _val = std::make_shared<STR_struct>();
            std::shared_ptr<Record> & _rec = boost::fusion::at_c<0>(b.attributes);

            STR_struct & val = *_val;
            // above parser is turned into a compile-time data structure indexed using at_c:

            val.CONT_FLG = boost::fusion::at_c<0>(a);
            val.TEST_NUM = boost::fusion::at_c<1>(a);
            val.HEAD_NUM = boost::fusion::at_c<2>(a)[0];
            val.SITE_NUM = boost::fusion::at_c<2>(a)[1];
            val.PSR_REF = boost::fusion::at_c<3>(a); 
            val.TEST_FLG = boost::fusion::at_c<4>(a); 
            val.LOG_TYP = boost::fusion::at_c<5>(a)[0];
            val.TEST_TXT = boost::fusion::at_c<5>(a)[1];
            val.ALARM_ID = boost::fusion::at_c<5>(a)[2];
            val.PROG_TXT = boost::fusion::at_c<5>(a)[3];
            val.RSLT_TXT = boost::fusion::at_c<5>(a)[4];
            val.Z_VAL = boost::fusion::at_c<6>(a); 
            val.FMU_FLG = boost::fusion::at_c<7>(a);
            _cbitset fmuFlags { static_cast<unsigned long long>(boost::fusion::at_c<7>(a)) };
            int it = 0;

            // Old behavior for broken parser:
            if (boost::fusion::at_c<8>(a).size() == 2)
            {
                val.MASK_MAP = boost::fusion::at_c<8>(a)[0];
                val.FAL_MAP = boost::fusion::at_c<8>(a)[1];
            }
            else
            {
                if (fmuFlags.test(0) && !fmuFlags.test(1))
                    val.MASK_MAP = boost::fusion::at_c<8>(a)[it++];
                if (fmuFlags.test(2) && !fmuFlags.test(3))
                    val.FAL_MAP = boost::fusion::at_c<8>(a)[it];
                it = 0;
            }

            val.CYC_CNT = boost::fusion::at_c<9>(a);
            val.TOTF_CNT = boost::fusion::at_c<10>(a)[0];
            val.TOTL_CNT = boost::fusion::at_c<10>(a)[1];
            val.CYC_BASE = boost::fusion::at_c<11>(a);
            val.BIT_BASE = boost::fusion::at_c<12>(a);
            int len_a = (unsigned)boost::fusion::at_c<13>(a);
            val.COND_CNT = len_a;
            int len_b = (unsigned)boost::fusion::at_c<14>(a);
            val.LIM_CNT = len_b;
            val.CYC_SIZE = boost::fusion::at_c<15>(a)[0];
            val.PMR_SIZE = boost::fusion::at_c<15>(a)[1];
            val.CHN_SIZE = boost::fusion::at_c<15>(a)[2];
            val.PAT_SIZE = boost::fusion::at_c<15>(a)[3];
            val.BIT_SIZE = boost::fusion::at_c<15>(a)[4];
            val.U1_SIZE = boost::fusion::at_c<15>(a)[5];
            val.U2_SIZE = boost::fusion::at_c<15>(a)[6];
            val.U3_SIZE = boost::fusion::at_c<15>(a)[7];
            val.UTX_SIZE = boost::fusion::at_c<15>(a)[8];
            val.CAP_BGN = boost::fusion::at_c<16>(a);
            val.LIM_INDX.resize(len_b);
            for ( it = 0; it < len_b; ++it )
                val.LIM_INDX[it] = boost::fusion::at_c<17>(a)[it];
            val.LIM_SPEC.resize(len_b);
            for ( it = 0; it < len_b; ++it )
                val.LIM_SPEC[it] = boost::fusion::at_c<18>(a)[it];
            val.COND_LST.resize(len_a);
            for ( it = 0; it < len_a; ++it )
                val.COND_LST[it] = boost::fusion::at_c<19>(a)[it];
            int len_c = (unsigned)boost::fusion::at_c<20>(a);
            val.CYCO_CNT = len_c;
            val.CYC_OFST.resize(len_c);
            for ( it = 0; it < len_c; ++it )
                val.CYC_OFST[it] = boost::fusion::at_c<21>(a)[it];
            len_c = (unsigned)boost::fusion::at_c<22>(a);
            val.PMR_CNT = len_c;
            val.PMR_INDX.resize(len_c);
            for ( it = 0; it < len_c; ++it )
                val.PMR_INDX[it] = boost::fusion::at_c<23>(a)[it];
            len_c = (unsigned)boost::fusion::at_c<24>(a);
            val.CHN_CNT = len_c;
            val.CHN_NUM.resize(len_c);
            for ( it = 0; it < len_c; ++it )
                val.CHN_NUM[it] = boost::fusion::at_c<25>(a)[it];
            len_c = (unsigned)boost::fusion::at_c<26>(a);
            val.EXP_CNT = len_c;
            val.EXP_DATA.resize(len_c);
            for ( it = 0; it < len_c; ++it )
                val.EXP_DATA[it] = boost::fusion::at_c<27>(a)[it];
            len_c = (unsigned)boost::fusion::at_c<28>(a);
            val.CAP_CNT = len_c;
            val.CAP_DATA.resize(len_c);
            for ( it = 0; it < len_c; ++it )
                val.CAP_DATA[it] = boost::fusion::at_c<29>(a)[it];
            len_c = (unsigned)boost::fusion::at_c<30>(a);
            val.NEW_CNT = len_c;
            val.NEW_DATA.resize(len_c);
            for ( it = 0; it < len_c; ++it )
                val.NEW_DATA[it] = boost::fusion::at_c<31>(a)[it];
            len_c = (unsigned)boost::fusion::at_c<32>(a);
            val.PAT_CNT = len_c;
            val.PAT_NUM.resize(len_c);
            for ( it = 0; it < len_c; ++it )
                val.PAT_NUM[it] = boost::fusion::at_c<33>(a)[it];
            len_c = (unsigned)boost::fusion::at_c<34>(a);
            val.BPOS_CNT = len_c;
            val.BIT_POS.resize(len_c);
            for ( it = 0; it < len_c; ++it )
                val.BIT_POS[it] = boost::fusion::at_c<35>(a)[it];
            len_c = (unsigned)boost::fusion::at_c<36>(a);
            val.USR1_CNT = len_c;
            val.USR1.resize(len_c);
            for ( it = 0; it < len_c; ++it )
                val.USR1[it] = boost::fusion::at_c<37>(a)[it];
            len_c = (unsigned)boost::fusion::at_c<38>(a);
            val.USR2_CNT = len_c;
            val.USR2.resize(len_c);
            for ( it = 0; it < len_c; ++it )
                val.USR2[it] = boost::fusion::at_c<39>(a)[it];
            len_c = (unsigned)boost::fusion::at_c<40>(a);
            val.USR3_CNT = len_c;
            val.USR3.resize(len_c);
            for ( it = 0; it < len_c; ++it )
                val.USR3[it] = boost::fusion::at_c<41>(a)[it];
            len_c = (unsigned)boost::fusion::at_c<42>(a);
            val.TXT_CNT = len_c;
            val.USER_TXT.resize(len_c);
            for ( it = 0; it < len_c; ++it )
                val.USER_TXT[it] = boost::fusion::at_c<43>(a)[it];

            _rec = _val;
        }

        template<Reader::ENDIAN_TYPE END>
        template<class A, class B, class C>
        void Parser<END,TYPE>::debug(A &, B & b, C &) const
        {
            ParseContext & _ctx = boost::fusion::at_c<1>(b.attributes);
            ParseContext::DebugContext & _dbc = _ctx.dbc;
            std::ostream & strm = _dbc.ostrm;

            strm << TYPE << std::endl;
        }

        template<Reader::ENDIAN_TYPE END>
        Parser<END,TYPE> & Parser<END,TYPE>::instance()
        {
            static Parser<END,TYPE> _instance;
            return _instance;
        }

        template struct Parser<Reader::LITTLE,TYPE>;
        template struct Parser<Reader::BIG,TYPE>;
    }
}

