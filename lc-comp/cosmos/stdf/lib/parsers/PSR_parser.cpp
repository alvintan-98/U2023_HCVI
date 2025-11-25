#include <internal/STDFv4RecordDeserialize.h>


namespace LTXC
{
    namespace STDFv4
    {
        const Record::TYPES TYPE = Record::PSR;

        template<Reader::ENDIAN_TYPE END>
        Parser<END,TYPE>::Parser() : Parser<END,TYPE>::base_type(_parser)
        {
            _parser = (
                      byte() >> // _b1 CONT_FLG
                      word() >> // _u2 PSR_INDX
                      stdf_str >> // _cn PSR_NAME
                      byte() >> // _b1 OPT_FLG
                      word() >> // _u2 TOTP_CNT
                      word()[qi::_a = qi::_1] >> // _u2 LOCP_CNT - stored in local 'qi::_a' as it's used as the size for the below arrays:
                      qi::repeat(qi::_a)[qword()] >> // _kxu8 PAT_BGN
                      qi::repeat(qi::_a)[qword()] >> // _kxu8 PAT_END
                      qi::repeat(qi::_a)[stdf_str] >> // _kxcn PAT_FILE
                      qi::repeat(0,4)[qi::repeat(qi::_a)[stdf_str] ] // _kxcn PAT_LBL, _kxcn FILE_UID, _kxcn ATPG_DSC, _kxcn SRC_ID
                      ) [ParserCallback<Parser>()];
        }

        template<Reader::ENDIAN_TYPE END>
        template<class A, class B, class C>
        void Parser<END,TYPE>::callback(A & a, B & b, C &) const
        {
            std::shared_ptr<PSR_struct> _val = std::make_shared<PSR_struct>();
            std::shared_ptr<Record> & _rec = boost::fusion::at_c<0>(b.attributes);

            PSR_struct & val = *_val;
            // above parser is turned into a compile-time data structure indexed using at_c:

            val.CONT_FLG = boost::fusion::at_c<0>(a);
            val.PSR_INDX = boost::fusion::at_c<1>(a);
            val.PSR_NAME = boost::fusion::at_c<2>(a);
            val.OPT_FLG = boost::fusion::at_c<3>(a);
            val.TOTP_CNT = boost::fusion::at_c<4>(a);
            int len = (unsigned)boost::fusion::at_c<5>(a);
            val.LOCP_CNT  = len;

            // resize all the arrays from the supplied length
            // All the parsed vectors are parsed as std::vector's into the fusion structure for each index from at_c:
            int it;
            _cbitset optFlag = val.OPT_FLG;

            val.PAT_BGN.resize(len);
            for ( it = 0; it < len; ++it )
                val.PAT_BGN[it] = boost::fusion::at_c<6>(a)[it];

            val.PAT_END.resize(len);
            for ( it = 0; it < len; ++it )
                val.PAT_END[it] = boost::fusion::at_c<7>(a)[it];

            val.PAT_FILE.resize(len);
            for ( it = 0; it < len; ++it )
                val.PAT_FILE[it] = boost::fusion::at_c<8>(a)[it];

            // We have 0 to 4 arrays that are each len long. In the variable they will be:
            //     std::vector<std::vector<_cn> >
            // Based on the OPT_FLG field bits 0 - 3 we grab the data, first come, first serve.
            int narrs = boost::fusion::at_c<9>(a).size();
            int arr_cnt = 0;
            if ((optFlag.test(0) == false) && (arr_cnt < narrs)) {
                val.PAT_LBL.resize(len);
                for ( it = 0; it < len; ++it )
                    val.PAT_LBL[it] = boost::fusion::at_c<9>(a)[arr_cnt][it];
                arr_cnt++;
            }

            if ((optFlag.test(1) == false) && (arr_cnt < narrs)) {
                val.FILE_UID.resize(len);
                for ( it = 0; it < len; ++it )
                    val.FILE_UID[it] = boost::fusion::at_c<9>(a)[arr_cnt][it];
                arr_cnt++;
            }

            if ((optFlag.test(2) == false) && (arr_cnt < narrs)) {
                val.ATPG_DSC.resize(len);
                for ( it = 0; it < len; ++it )
                    val.ATPG_DSC[it] = boost::fusion::at_c<9>(a)[arr_cnt][it];
                arr_cnt++;
            }

            if ((optFlag.test(3) == false) && (arr_cnt < narrs)) {
                val.SRC_ID.resize(len);
                for ( it = 0; it < len; ++it )
                    val.SRC_ID[it] = boost::fusion::at_c<9>(a)[arr_cnt][it];
                arr_cnt++;
            }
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

