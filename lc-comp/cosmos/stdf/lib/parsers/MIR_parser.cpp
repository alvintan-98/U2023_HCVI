#include <internal/STDFv4RecordDeserialize.h>


namespace LTXC
{
    namespace STDFv4
    {
        const Record::TYPES TYPE = Record::MIR;

        template<Reader::ENDIAN_TYPE END>
        Parser<END,TYPE>::Parser() : Parser<END,TYPE>::base_type(_parser)
        {
            _parser = (
                      dword() >> // _u4 SETUP_T
                      dword() >> // _u4 START_T
                      byte() >> // _u1 STAT_NUM
                      byte() >> // _c1 MODE_COD
                      byte() >> // _c1 RTST_COD
                      byte() >> // _c1 PROT_COD
                      word() >> // _u2 BURN_TIM
                      byte() >> // _c1 CMOD_COD
                      qi::repeat(30)[stdf_str])[ParserCallback<Parser>()]; // _cn LOT_ID ... SUPR_NAM (see below for full list)
        }

        template<Reader::ENDIAN_TYPE END>
        template<class A, class B, class C>
        void Parser<END,TYPE>::callback(A & a, B & b, C &) const
        {
            std::shared_ptr<MIR_struct> _val = std::make_shared<MIR_struct>();
            std::shared_ptr<Record> & _rec = boost::fusion::at_c<0>(b.attributes);

            MIR_struct & val = *_val;

            val.SETUP_T  = (unsigned)boost::fusion::at_c<0>(a);
            val.START_T  = (unsigned)boost::fusion::at_c<1>(a);
            val.STAT_NUM = (unsigned)boost::fusion::at_c<2>(a);
            val.MODE_COD = boost::fusion::at_c<3>(a);
            val.RTST_COD = boost::fusion::at_c<4>(a);
            val.PROT_COD = boost::fusion::at_c<5>(a);
            val.BURN_TIM = (unsigned)boost::fusion::at_c<6>(a);
            val.CMOD_COD = boost::fusion::at_c<7>(a);
            val.LOT_ID   = boost::fusion::at_c<8>(a)[0];
            val.PART_TYP = boost::fusion::at_c<8>(a)[1];
            val.NODE_NAM = boost::fusion::at_c<8>(a)[2];
            val.TSTR_TYP = boost::fusion::at_c<8>(a)[3];
            val.JOB_NAM  = boost::fusion::at_c<8>(a)[4];
            val.JOB_REV  = boost::fusion::at_c<8>(a)[5];
            val.SBLOT_ID = boost::fusion::at_c<8>(a)[6];
            val.OPER_NAM = boost::fusion::at_c<8>(a)[7];
            val.EXEC_TYP = boost::fusion::at_c<8>(a)[8];
            val.EXEC_VER = boost::fusion::at_c<8>(a)[9];
            val.TEST_COD = boost::fusion::at_c<8>(a)[10];
            val.TST_TEMP = boost::fusion::at_c<8>(a)[11];
            val.USER_TXT = boost::fusion::at_c<8>(a)[12];
            val.AUX_FILE = boost::fusion::at_c<8>(a)[13];
            val.PKG_TYP  = boost::fusion::at_c<8>(a)[14];
            val.FAMLY_ID = boost::fusion::at_c<8>(a)[15];
            val.DATE_COD = boost::fusion::at_c<8>(a)[16];
            val.FACIL_ID = boost::fusion::at_c<8>(a)[17];
            val.FLOOR_ID = boost::fusion::at_c<8>(a)[18];
            val.PROC_ID  = boost::fusion::at_c<8>(a)[19];
            val.OPER_FRQ = boost::fusion::at_c<8>(a)[20];
            val.SPEC_NAM = boost::fusion::at_c<8>(a)[21];
            val.SPEC_VER = boost::fusion::at_c<8>(a)[22];
            val.FLOW_ID  = boost::fusion::at_c<8>(a)[23];
            val.SETUP_ID = boost::fusion::at_c<8>(a)[24];
            val.DSGN_REV = boost::fusion::at_c<8>(a)[25];
            val.ENG_ID   = boost::fusion::at_c<8>(a)[26];
            val.ROM_COD  = boost::fusion::at_c<8>(a)[27];
            val.SERL_NUM = boost::fusion::at_c<8>(a)[28];
            val.SUPR_NAM = boost::fusion::at_c<8>(a)[29];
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

