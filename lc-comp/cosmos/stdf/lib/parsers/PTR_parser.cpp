#include <internal/STDFv4RecordDeserialize.h>
#include <boost/typeof/typeof.hpp>

namespace LTXC
{
    namespace STDFv4
    {
        const Record::TYPES TYPE = Record::PTR;

        template<Reader::ENDIAN_TYPE END>
        Parser<END,TYPE>::Parser() : Parser<END,TYPE>::base_type(_parser)
        {
            _parser = (
                      dword() >> // _u4 TEST_NUM
                      qi::repeat(4)[byte()] >> // _u1 HEAD_NUM, SITE_NUM; _b1 TEST_FLG, PARM_FLAG
                      dword() >> // _r4 RESULT
                      qi::repeat(2)[stdf_str] >> // _cn TEST_TXT, ALARM_ID
                      // Since these will always match, matching 0 or more in a row,
                      // instead of making them recursively optional, works
                      qi::repeat(0,4)[byte()] >> // _b1 OPT_FLAG; _i1 RES_SCAL, LLM_SCAL, HLM_SCAL
                      qi::repeat(0,2)[dword()] >> // _r4 LO_LIMIT, HI_LIMIT
                      qi::repeat(0,4)[stdf_str] >> // _cn UNITS, C_RESFMT, C_LLMFMT, C_HLMFMT
                      qi::repeat(0,2)[dword()] // _r4 LO_SPEC, HI_SPEC

                      )[ParserCallback<Parser>()];
        }

        template<Reader::ENDIAN_TYPE END>
        template<class A, class B, class C>
        void Parser<END,TYPE>::callback(A & a, B & b, C &) const
        {
            std::shared_ptr<PTR_struct> _val = std::make_shared<PTR_struct>();
            std::shared_ptr<Record> & _rec = boost::fusion::at_c<0>(b.attributes);

            PTR_struct & val = *_val;
            // above parser is turned into a compile-time data structure indexed using at_c
            // The qi::repeat is turned into a std::vector for that entry in 'a':

            // PTR, like FTR and MPR, have a default first record that can store data that might be used for omitted fields.
            // See the spec for more details.
            FirstRecordContext & _ctxtmp = boost::fusion::at_c<1>(b.attributes).frc;
            FirstRecordContext_impl<PTR_struct> & _ctx = _ctxtmp.get<PTR_struct>();

            unsigned test_num = (unsigned)boost::fusion::at_c<0>(a);
            val.TEST_NUM = test_num;
            val.HEAD_NUM = (unsigned)boost::fusion::at_c<1>(a)[0];
            val.SITE_NUM = (unsigned)boost::fusion::at_c<1>(a)[1];
            val.TEST_FLG = (char)boost::fusion::at_c<1>(a)[2];
            val.PARM_FLG = (char)boost::fusion::at_c<1>(a)[3];
            val.RESULT = union_cast<float>(boost::fusion::at_c<2>(a));
            val.TEST_TXT = boost::fusion::at_c<3>(a)[0];
            val.ALARM_ID = boost::fusion::at_c<3>(a)[1];
            
            boost::optional<PTR_struct*> _first = _ctx.first(test_num);
            PTR_struct * _ptr = _first ? *_first : NULL;

            std::bitset<12> copyFields;
            copyFields.set();

            // This scope runs at the end of the current scope
            // If we had a first record, it'll copy in any fields that aren't set up below
            // Otherwise, it'll set the first record to the record created here
            BOOST_SCOPE_EXIT_TPL( (&_rec)(&_val)(&_ptr)(&copyFields)(&_ctx) )
            {
                PTR_struct & val = *_val;

                if ( _ptr )
                {
                    if ( copyFields.test(0) )  val.OPT_FLAG = _ptr->OPT_FLAG;
                    if ( copyFields.test(1) )  val.RES_SCAL = _ptr->RES_SCAL;
                    if ( copyFields.test(2) )  val.LLM_SCAL = _ptr->LLM_SCAL;
                    if ( copyFields.test(3) )  val.HLM_SCAL = _ptr->HLM_SCAL;
                    if ( copyFields.test(4) )  val.LO_LIMIT = _ptr->LO_LIMIT;
                    if ( copyFields.test(5) )  val.HI_LIMIT = _ptr->HI_LIMIT;
                    if ( copyFields.test(6) )  val.UNITS    = _ptr->UNITS;
                    if ( copyFields.test(7) ) val.C_RESFMT = _ptr->C_RESFMT;
                    if ( copyFields.test(8) ) val.C_LLMFMT = _ptr->C_LLMFMT;
                    if ( copyFields.test(9) ) val.C_HLMFMT = _ptr->C_HLMFMT;
                    if ( copyFields.test(10) ) val.LO_SPEC  = _ptr->LO_SPEC;
                    if ( copyFields.test(11) ) val.HI_SPEC  = _ptr->HI_SPEC;
                }
                else
                    _ctx.first(val);

                _rec = _val;
            } BOOST_SCOPE_EXIT_END;

            _cbitset opt;
            
            {
                // OPT_FLAG -> HLM_SCAL

                // BOOST_TYPEOF is like the BOOST_AUTO* templates: It figures out the compiletime type of the argument
                // This is in general useful for boost::spirit as the fusion type structure is itself complex, type wise.
                typedef BOOST_TYPEOF(boost::fusion::at_c<4>(a).begin()) iterator_type;
                iterator_type it = boost::fusion::at_c<4>(a).begin(), end = boost::fusion::at_c<4>(a).end();

                // If we've hit the end, we have no more data to parse, so the above run at scope exit will run.
                // This same concept is used in the below blocks as well
                if ( it == end ) return;

                // copyFields is reset because we saw OPT_FLAG and don't need to copy it from the first record
                // This same concept is used in the below blocks as well
                copyFields.reset(0);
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
                typedef BOOST_TYPEOF(boost::fusion::at_c<5>(a).begin()) iterator_type;
                iterator_type it = boost::fusion::at_c<5>(a).begin(), end = boost::fusion::at_c<5>(a).end();
                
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
            }
            
            {
                // UNITS -> C_HLMFMT
                typedef BOOST_TYPEOF(boost::fusion::at_c<6>(a).begin()) iterator_type;
                iterator_type it = boost::fusion::at_c<6>(a).begin(), end = boost::fusion::at_c<6>(a).end();
                
                if ( it == end ) return;
                if ( (*it).size() )
                {
                    copyFields.reset(6);
                    val.UNITS = *it;
                }
                ++it;

                if ( it == end ) return;
                if ( (*it).size() )
                {
                    copyFields.reset(7);
                    val.C_RESFMT = *it;
                }
                ++it;

                if ( it == end ) return;
                if ( (*it).size() )
                {
                    copyFields.reset(8);
                    val.C_LLMFMT = *it;
                }
                ++it;

                if ( it == end ) return;
                if ( (*it).size() )
                {
                    copyFields.reset(9);
                    val.C_HLMFMT = *it;
                }
            }
            
            {
                // LO_SPEC / HI_SPEC
                typedef BOOST_TYPEOF(boost::fusion::at_c<7>(a).begin()) iterator_type;
                iterator_type it = boost::fusion::at_c<7>(a).begin(), end = boost::fusion::at_c<7>(a).end();
                
                if ( it == end ) return;
                val.LO_SPEC = union_cast<float>(*it);
                if ( !opt.test(4) && !opt.test(6) )
                    copyFields.reset(10);
                ++it;

                if ( it == end ) return;
                val.HI_SPEC = union_cast<float>(*it);
                if ( !opt.test(1) )
                    copyFields.reset(11);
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

