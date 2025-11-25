#include <internal/STDFv4RecordDeserialize.h>


namespace LTXC
{
    namespace STDFv4
    {
        const Record::TYPES TYPE = Record::MPR;

        template<Reader::ENDIAN_TYPE END>
        Parser<END,TYPE>::Parser() : Parser<END,TYPE>::base_type(_parser)
        {
            // Like PTR/FTR, this record has optional fields
            // '-' denotes an optional parse.
            // repeat(0,#) implies optional records of the same type (will match from 0 to #)
            _parser = (
                      dword() >> // _u4 TEST_NUM
                      qi::repeat(4)[byte()] >> // _u1 HEAD_NUM, SITE_NUM; _b1 TEST_FLG, PARM_FLG
                      -(word()[qi::_a = qi::_1] >> // _u2 RTN_ICNT stored into local qi::_a
                        -(word()[qi::_b = qi::_1] >> // _u2 RSLT_CNT stored into local qi::_b
                          qi::repeat((qi::_a + 1) / 2)[byte()] >> // _jxn1 RTN_STAT, list of nibbles (half-bytes), read (a+1)/2 bytes in case 'a' is odd
                          qi::repeat(qi::_b)[dword()] >> // _kxr4 RTN_RSLT, list of floats of size 'b'
                          // Fields below are optional  if 'a' is 0 and their missing/invalid flag is set - see spec for details
                          qi::repeat(0,2)[stdf_str] >> // _cn TEST_TXT, ALARM_ID
                          qi::repeat(0,4)[byte()] >> // _b1 OPT_FLAG; _i1 RES_SCAL, LLM_SCAL, HLM_SCAL
                          qi::repeat(0,4)[dword()] >> // _r4 LO_LIMIT, HI_LIMIT, START_IN, INCR_IN
                          -(qi::repeat(qi::_a)[word()] >> // _jxu2 RTN_INDX, list of _u2 of size 'a'
                            qi::repeat(0,5)[stdf_str] >> // _cn UNITS, UNITS_IN, C_RESFMT, C_LLMFMT, C_HLMFMT
                            qi::repeat(0,2)[dword()] ))) // _r4 LO_SPEC, HI_SPEC

                      )[ParserCallback<Parser>()];
        }

        template<Reader::ENDIAN_TYPE END>
        template<class A, class B, class C>
        void Parser<END,TYPE>::callback(A & a, B & b, C &) const
        {
            std::shared_ptr<MPR_struct> _val = std::make_shared<MPR_struct>();
            std::shared_ptr<Record> & _rec = boost::fusion::at_c<0>(b.attributes);

            MPR_struct & val = *_val;

            FirstRecordContext & _ctxtmp = boost::fusion::at_c<1>(b.attributes).frc;
            FirstRecordContext_impl<MPR_struct> & _ctx = _ctxtmp.get<MPR_struct>();

            // Spirit separates the values from the parse into a boost::fusion structure
            // This structure is essentially a compile-time multi-dimensional type
            // It is indexed using the at_c template method for the vector types.
            // Optional types (the '-' blocks in the parser) follow the boost::optional API
            unsigned test_num = (unsigned)boost::fusion::at_c<0>(a);
            val.TEST_NUM = test_num;
            val.HEAD_NUM = (unsigned)boost::fusion::at_c<1>(a)[0];
            val.SITE_NUM = (unsigned)boost::fusion::at_c<1>(a)[1];
            val.TEST_FLG = (unsigned)boost::fusion::at_c<1>(a)[2];
            val.PARM_FLG = (unsigned)boost::fusion::at_c<1>(a)[3];
            
            boost::optional<MPR_struct*> _first = _ctx.first(test_num);
            MPR_struct * _ptr = _first ? *_first : NULL;

            std::bitset<16> copyFields;
            copyFields.set();

            // Run this at the end of this scope to fill anything out from the first record, or to set the first record
            // See the first record context or the PTR/FTR records for more details.
            BOOST_SCOPE_EXIT_TPL( (&_rec)(&_val)(&_ptr)(&copyFields)(&_ctx) )
            {
                MPR_struct & val = *_val;

                if ( _ptr )
                {
                    if ( copyFields.test(0) )  val.OPT_FLAG = _ptr->OPT_FLAG;
                    if ( copyFields.test(1) )  val.RES_SCAL = _ptr->RES_SCAL;
                    if ( copyFields.test(2) )  val.LLM_SCAL = _ptr->LLM_SCAL;
                    if ( copyFields.test(3) )  val.HLM_SCAL = _ptr->HLM_SCAL;
                    if ( copyFields.test(4) )  val.LO_LIMIT = _ptr->LO_LIMIT;
                    if ( copyFields.test(5) )  val.HI_LIMIT = _ptr->HI_LIMIT;
                    if ( copyFields.test(6) )  val.START_IN = _ptr->START_IN;
                    if ( copyFields.test(7) )  val.INCR_IN  = _ptr->INCR_IN;
                    if ( copyFields.test(8) )  val.RTN_INDX = _ptr->RTN_INDX;
                    if ( copyFields.test(9) )  val.UNITS    = _ptr->UNITS;
                    if ( copyFields.test(10) ) val.UNITS_IN = _ptr->UNITS_IN;
                    if ( copyFields.test(11) ) val.C_RESFMT = _ptr->C_RESFMT;
                    if ( copyFields.test(12) ) val.C_LLMFMT = _ptr->C_LLMFMT;
                    if ( copyFields.test(13) ) val.C_HLMFMT = _ptr->C_HLMFMT;
                    if ( copyFields.test(14) ) val.LO_SPEC  = _ptr->LO_SPEC;
                    if ( copyFields.test(15) ) val.HI_SPEC  = _ptr->HI_SPEC;
                }
                else
                    _ctx.first(val);

                _rec = _val;
            } BOOST_SCOPE_EXIT_END;

            _cbitset opt;

            // Optional tree 1: RTN_ICNT *
            // return type is of base type boost::optional<...> where <...> is the remaining boost::fusion structure
            // from the parse for this tree
            // This type is complex, so let the compiler figure out the type for us at compile time:
            BOOST_AUTO_TPL(& oval2,boost::fusion::at_c<2>(a));

            // boost::optional::operator bool() if there is a value or not
            if ( !oval2 ) return;
            
            BOOST_AUTO_TPL(& val2, *oval2); // Get the <...> out of the boost::optional

            unsigned rtn_icnt = val.RTN_ICNT = (unsigned)boost::fusion::at_c<0>(val2);
            
            // Optional tree 2: RSLT_CNT *
            BOOST_AUTO_TPL(& oval2_1,boost::fusion::at_c<1>(val2)); // entry 1 in the above optional value is also an optional record

            if ( !oval2_1 ) return;
            
            BOOST_AUTO_TPL(& val2_1, *oval2_1);

            unsigned rslt_cnt = val.RSLT_CNT = (unsigned)boost::fusion::at_c<0>(val2_1);
            
            // If we have RTN_ICNT, fill in RTN_STAT
            if ( rtn_icnt )
            {
                {
                    typedef BOOST_TYPEOF(boost::fusion::at_c<1>(val2_1).begin()) iterator_type;
                    iterator_type it = boost::fusion::at_c<1>(val2_1).begin(), end = boost::fusion::at_c<1>(val2_1).end();

                    unsigned rtn_icnt_stat = (rtn_icnt+1)/2;

                    // RTN_STAT is an array of nibbles, but we read it in character by character
                    val.RTN_STAT.resize(rtn_icnt_stat);
                    for ( unsigned vit = 0; vit < rtn_icnt_stat && it != end; ++vit, ++it )
                        val.RTN_STAT[vit]._byte = (char)(*it);
                }
            }

            // If we have RSLT_CNT, fill in RTN_RSLT
            if ( rslt_cnt )
            {
                {
                    typedef BOOST_TYPEOF(boost::fusion::at_c<2>(val2_1).begin()) iterator_type;
                    iterator_type it = boost::fusion::at_c<2>(val2_1).begin(), end = boost::fusion::at_c<2>(val2_1).end();

                    val.RTN_RSLT.resize(rslt_cnt);
                    for ( unsigned vit = 0; vit < rslt_cnt && it != end; ++vit, ++it )
                        val.RTN_RSLT[vit] = union_cast<float>(*it); // union_cast does a non-warning cast from the data block returned from the parse into a float or double without any conversion
                }
            }
            
            {
                // TEST_TXT / ALARM_ID
                typedef BOOST_TYPEOF(boost::fusion::at_c<3>(val2_1).begin()) iterator_type;
                iterator_type it = boost::fusion::at_c<3>(val2_1).begin(), end = boost::fusion::at_c<3>(val2_1).end();

                if ( it == end ) return;
                if ( (*it).size() )
                {
                    val.TEST_TXT = *it;
                }
                ++it;

                if ( it == end ) return;
                if ( (*it).size() )
                {
                    val.ALARM_ID = *it;
                }
            }
            
            {
                // OPT_FLAG -> HLM_SCAL
                typedef BOOST_TYPEOF(boost::fusion::at_c<4>(val2_1).begin()) iterator_type;
                iterator_type it = boost::fusion::at_c<4>(val2_1).begin(), end = boost::fusion::at_c<4>(val2_1).end();

                if ( it == end ) return;

                copyFields.reset(0);
                // std::bitset constructor expects unsigned long long
                opt = val.OPT_FLAG = _cbitset(static_cast<unsigned long long>(*it));

                ++it;

                if ( it == end ) return;
                val.RES_SCAL = (int)(*it);
                if ( !opt.test(0) )
                    copyFields.reset(1);
                ++it;

                if ( it == end ) return;
                val.LLM_SCAL = (int)(*it);
                if ( !opt.test(4) && !opt.test(6) )
                    copyFields.reset(2);
                ++it;

                if ( it == end ) return;
                val.HLM_SCAL = (int)(*it);
                if ( !opt.test(5) && !opt.test(7) )
                    copyFields.reset(3);
            }
            
            {
                // LO_LIMIT -> INCR_IN
                typedef BOOST_TYPEOF(boost::fusion::at_c<5>(val2_1).begin()) iterator_type;
                iterator_type it = boost::fusion::at_c<5>(val2_1).begin(), end = boost::fusion::at_c<5>(val2_1).end();
                
                if ( it == end ) return;
                val.LO_LIMIT = union_cast<float>(*it);
                if ( !opt.test(4) && !opt.test(6) )
                    copyFields.reset(4);
                ++it;

                if ( it == end ) return;
                val.HI_LIMIT = union_cast<float>(*it);
                if ( !opt.test(5) && !opt.test(7) )
                    copyFields.reset(5);
                ++it;

                if ( it == end ) return;
                val.START_IN = union_cast<float>(*it);
                if ( !opt.test(1) )
                    copyFields.reset(6);
                ++it;

                if ( it == end ) return;
                val.INCR_IN = union_cast<float>(*it);
                if ( !opt.test(1) )
                    copyFields.reset(7);
            }

            // Optional tree 2: RSLT_CNT *
            BOOST_AUTO_TPL(& oval2_1_1,boost::fusion::at_c<6>(val2_1));

            if ( !oval2_1_1 ) return;
            
            BOOST_AUTO_TPL(& val2_1_1, *oval2_1_1);

            if (rtn_icnt)
            {
                copyFields.reset(8);
                {
                    typedef BOOST_TYPEOF(boost::fusion::at_c<0>(val2_1_1).begin()) iterator_type;
                    iterator_type it = boost::fusion::at_c<0>(val2_1_1).begin(), end = boost::fusion::at_c<0>(val2_1_1).end();

                    val.RTN_INDX.resize(rtn_icnt);
                    for ( unsigned vit = 0; vit < rtn_icnt && it != end; ++vit, ++it )
                        val.RTN_INDX[vit] = (unsigned)(*it);
                }
            }
            
            {
                // UNITS -> C_HLMFMT
                typedef BOOST_TYPEOF(boost::fusion::at_c<1>(val2_1_1).begin()) iterator_type;
                iterator_type it = boost::fusion::at_c<1>(val2_1_1).begin(), end = boost::fusion::at_c<1>(val2_1_1).end();
                
                if ( it == end ) return;
                if ( (*it).size() )
                {
                    copyFields.reset(9);
                    val.UNITS = *it;
                }
                ++it;

                if ( it == end ) return;
                if ( (*it).size() )
                {
                    copyFields.reset(10);
                    val.UNITS_IN = *it;
                }
                ++it;

                if ( it == end ) return;
                if ( (*it).size() )
                {
                    copyFields.reset(11);
                    val.C_RESFMT = *it;
                }
                ++it;

                if ( it == end ) return;
                if ( (*it).size() )
                {
                    copyFields.reset(12);
                    val.C_LLMFMT = *it;
                }
                ++it;

                if ( it == end ) return;
                if ( (*it).size() )
                {
                    copyFields.reset(13);
                    val.C_HLMFMT = *it;
                }
            }
            
            {
                // LO_SPEC / HI_SPEC
                typedef BOOST_TYPEOF(boost::fusion::at_c<2>(val2_1_1).begin()) iterator_type;
                iterator_type it = boost::fusion::at_c<2>(val2_1_1).begin(), end = boost::fusion::at_c<2>(val2_1_1).end();
                
                if ( it == end ) return;
                val.LO_SPEC = union_cast<float>(*it);
                if ( !opt.test(4) && !opt.test(6) )
                    copyFields.reset(14);
                ++it;

                if ( it == end ) return;
                val.HI_SPEC = union_cast<float>(*it);
                if ( !opt.test(1) )
                    copyFields.reset(15);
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
            //callback(a,b,c);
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

