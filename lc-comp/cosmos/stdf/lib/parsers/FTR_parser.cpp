#include <internal/STDFv4RecordDeserialize.h>
#include <boost/typeof/typeof.hpp>

namespace LTXC
{
    namespace STDFv4
    {
        const Record::TYPES TYPE = Record::FTR;

        // The FTR record is complex: There are a lot of optionals as well as arrays.
        // There are two local variables to the parser below: qi::_a and qi::_b
        // In general, each line refers to one or more fields in the spec
        // For FTR, some fields are optional.
        template<Reader::ENDIAN_TYPE END>
        Parser<END,TYPE>::Parser() : Parser<END,TYPE>::base_type(_parser)
        {
            _parser = (
                      dword() >> // TEST_NUM
                      qi::repeat(3,4)[byte()] >> // HEAD_NUM, SITE_NUM, TEST_FLG, and optionally: OPT_FLAG
                      // The rest of the fields are optional - thus repeat 0 to 6 times, and the use of '-' which is a spirit syntax to denote optional
                      qi::repeat(0,6)[dword()] >> // CYCL_CNT, REL_VADR, REPT_CNT, NUM_FAIL, XFAIL_AD, YFAIL_AD
                      -word() >> // VECT_OFF
                      -(word()[qi::_a = qi::_1] >> // RTN_ICNT - used for size of RTN_INDX and RTN_STAT
                        -(word()[qi::_b = qi::_1] >> // PGM_ICNT - used for size of PGM_INDX and PGM_STAT
                          qi::repeat(qi::_a)[word()] >> // RTN_INDX
                          qi::repeat((qi::_a+1)/2)[byte()] >> // RTN_STAT
                          qi::repeat(qi::_b)[word()] >> // PGM_INDX
                          qi::repeat((qi::_b+1)/2)[byte()] >> // PGM_STAT
                          //D*n
                          -stdf_dn >> // FAIL_PIN
                          qi::repeat(0,7)[stdf_str] >> // VECT_NAM, TIME_SET, OP_CODE, TEST_TXT, ALARM_ID, PROG_TXT, RSLT_TXT
                          -byte() >> // PATG_NUM
                          -stdf_dn)) // SPIN_MAP

                      )[ParserCallback<Parser>()];
        }

        template<Reader::ENDIAN_TYPE END>
        template<class A, class B, class C>
        void Parser<END,TYPE>::callback(A & a, B & b, C &) const
        {
            // Preamble to set up return types and record context
            std::shared_ptr<FTR_struct> _val = std::make_shared<FTR_struct>();
            std::shared_ptr<Record> & _rec = boost::fusion::at_c<0>(b.attributes);

            FTR_struct & val = *_val;

            FirstRecordContext & _ctxtmp = boost::fusion::at_c<1>(b.attributes).frc;
            FirstRecordContext_impl<FTR_struct> & _ctx = _ctxtmp.get<FTR_struct>();

            // Special case for PATG_NUM:
            // If PATG_NUM was 255 when output as the first record, it will have no value when read back in because it was omitted, thus it should
            // default to 255. Non-first records in this case will copy their value from the first record in the scope exit block below.
            val.PATG_NUM = 255;

            // First value from the attr found in 'a' at '0' is the test_num
            unsigned test_num = (unsigned)boost::fusion::at_c<0>(a);
            val.TEST_NUM = test_num;
            val.HEAD_NUM = (unsigned)boost::fusion::at_c<1>(a)[0]; // Then the array of bytes from 3 to 4 - OPT_FLAG is handled below
            val.SITE_NUM = (unsigned)boost::fusion::at_c<1>(a)[1];
            val.TEST_FLG = (char)boost::fusion::at_c<1>(a)[2];

            boost::optional<FTR_struct*> _first = _ctx.first(test_num);
            FTR_struct * _ptr = _first ? *_first : NULL;
            // Keep track of whether to use FRO for FTR for old data - see note below referencing SPR147976
            bool DoFRO = true;
            bool AlwaysUseFRO = _ctx.useFRO();

            // Bitset - true = field should be copied from the first record
            std::bitset<24> copyFields;
            copyFields.set(); // By default, everything will be copied until set otherwise

            // This utility will run the below code block with the specified variables in its scope before the method returns
            BOOST_SCOPE_EXIT_TPL( (&_rec)(&_val)(&_ptr)(&DoFRO)(&AlwaysUseFRO)(&copyFields)(&_ctx) )
            {
                FTR_struct & val = *_val;

                val.OPT_FLAG.set(6); // Must be set according to the spec
                val.OPT_FLAG.set(7); // Must be set according to the spec

                if ( _ptr )
                {
                    // SPECIAL BEHAVIOR FOR FIRST RECORD OPTIMIZATION IN FTR - See SPR147967
                    // If we do not see an OPT_FLAG, assume that the data was written using FRO and needs to be read with FRO
                    // Alternatively, if we see an OPT_FLAG but some of the fields it says should be there are not there, assume the same
                    // 
                    // This will be implemented with the DoFRO boolean
                    // ie: If we see OPT_FLAG AND we saw all fields OPT_FLAG said we would see
                    const _cbitset & opt = val.OPT_FLAG;

                    // copyFields.test(#) will return 0 if the field WAS seen
                    // opt.test(#) will return 0 if the field is EXPECTED to be seen

                    // Thus, if !copyFields.test(#) (field was seen) OR opt.test(#) (field can be missing) for all fields,
                    // do not use FRO for this field
                    if ( !AlwaysUseFRO && DoFRO && (
                                    (!copyFields.test(1) || opt.test(0)) && // CYCL_CNT
                                    (!copyFields.test(2) || opt.test(1)) && // REL_VADR
                                    (!copyFields.test(3) || opt.test(2)) && // REPT_CNT
                                    (!copyFields.test(4) || opt.test(3)) && // NUM_FAIL
                                    (!copyFields.test(5) || opt.test(4)) && // XFAIL_AD
                                    (!copyFields.test(6) || opt.test(4)) && // YFAIL_AD
                                    (!copyFields.test(7) || opt.test(5))    // VECT_OFF
                                   ))
                    {
                        _ctx.setUseFRO(); // Short-circuit later record checks
                        DoFRO = false;
                    }

                    if ( DoFRO )
                    {
                        if ( copyFields.test(0) )  val.OPT_FLAG = _ptr->OPT_FLAG;
                        if ( copyFields.test(1) )  val.CYCL_CNT = _ptr->CYCL_CNT;
                        if ( copyFields.test(2) )  val.REL_VADR = _ptr->REL_VADR;
                        if ( copyFields.test(3) )  val.REPT_CNT = _ptr->REPT_CNT;
                        if ( copyFields.test(4) )  val.NUM_FAIL = _ptr->NUM_FAIL;
                        if ( copyFields.test(5) )  val.XFAIL_AD = _ptr->XFAIL_AD;
                        if ( copyFields.test(6) )  val.YFAIL_AD = _ptr->YFAIL_AD;
                        if ( copyFields.test(7) )  val.VECT_OFF = _ptr->VECT_OFF;
                        if ( copyFields.test(8) )  val.RTN_ICNT = _ptr->RTN_ICNT;
                        if ( copyFields.test(9) )  val.PGM_ICNT = _ptr->PGM_ICNT;
                        if ( copyFields.test(10) ) val.RTN_INDX = _ptr->RTN_INDX;
                        if ( copyFields.test(11) ) val.RTN_STAT = _ptr->RTN_STAT;
                        if ( copyFields.test(12) ) val.PGM_INDX = _ptr->PGM_INDX;
                        if ( copyFields.test(13) ) val.PGM_STAT = _ptr->PGM_STAT;
                        if ( copyFields.test(14) ) val.FAIL_PIN = _ptr->FAIL_PIN;
                        if ( copyFields.test(15) ) val.VECT_NAM = _ptr->VECT_NAM;
                        if ( copyFields.test(16) ) val.TIME_SET = _ptr->TIME_SET;
                        if ( copyFields.test(17) ) val.OP_CODE  = _ptr->OP_CODE;
                        if ( copyFields.test(18) ) val.TEST_TXT = _ptr->TEST_TXT;
                        if ( copyFields.test(19) ) val.ALARM_ID = _ptr->ALARM_ID;
                        if ( copyFields.test(20) ) val.PROG_TXT = _ptr->PROG_TXT;
                        if ( copyFields.test(21) ) val.RSLT_TXT = _ptr->RSLT_TXT;
                        if ( copyFields.test(22) ) val.PATG_NUM = _ptr->PATG_NUM;
                        if ( copyFields.test(23) ) val.SPIN_MAP = _ptr->SPIN_MAP;
                    }
                }
                else // No first record yet, so set this one
                    _ctx.first(val);

                _rec = _val; // Set the return record to the one created
            } BOOST_SCOPE_EXIT_END;

            // No more records, executes the above block before returning, takes all default values from first record
            // NOTE: As of SPR147967, this should only ever happen for old FTR records that were incorrectly optimized with FRO
            // The way Unison datalogging works, OPT_FLAG should always be output.
            if ( boost::fusion::at_c<1>(a).size() != 4 ) return;

            _cbitset opt = val.OPT_FLAG = _cbitset(static_cast<unsigned long long>(boost::fusion::at_c<1>(a)[3]));
            copyFields.reset(0); // OPT_FLAG was seen

            {
                // scope refers to this parse: qi::repeat(0,6)[dword()]
                // Which is a vector.
                typedef BOOST_TYPEOF(boost::fusion::at_c<2>(a).begin()) iterator_type;
                iterator_type it = boost::fusion::at_c<2>(a).begin(), end = boost::fusion::at_c<2>(a).end();

                // If the iterator is ever at the end, we have no more data


                if ( it == end ) return;
                val.CYCL_CNT = (unsigned)(*it);
                if ( !opt.test(0) )
                    copyFields.reset(1); // CYCL_CNT was seen
                ++it;

                if ( it == end ) return;
                val.REL_VADR = (unsigned)(*it);
                if ( !opt.test(1) )
                    copyFields.reset(2); // And so on
                ++it;

                if ( it == end ) return;
                val.REPT_CNT = (unsigned)(*it);
                if ( !opt.test(2) )
                    copyFields.reset(3);
                ++it;

                if ( it == end ) return;
                val.NUM_FAIL = (unsigned)(*it);
                if ( !opt.test(3) )
                    copyFields.reset(4);
                ++it;

                if ( it == end ) return;
                val.XFAIL_AD = (int)(*it);
                if ( !opt.test(4) )
                    copyFields.reset(5);
                ++it;

                if ( it == end ) return;
                val.YFAIL_AD = (int)(*it);
                if ( !opt.test(4) )
                    copyFields.reset(6);
            }

            // Like above, calls the operator bool() on the boost::optional returned by at_c<3>(a)
            if ( !boost::fusion::at_c<3>(a) ) return;

            val.VECT_OFF = (int)*boost::fusion::at_c<3>(a);
            if ( !opt.test(5) )
                copyFields.reset(7);

            // If we've gotten this far, we've seen all the fields OPT_FLAG provides flags for
            // and are pretty sure this field was not optimized with FRO:
            DoFRO = false;


            // Use BOOST_AUTO_TPL for the next set as it's a tree of boost::optionals.
            // BOOST_AUTO_TPL will automatically determine the type that &oval4 should be.
            // Very similar to the C++11 'auto' keyword and can be replaced by that when
            // we compile with a C++11 compliant compiler
            BOOST_AUTO_TPL(& oval4,boost::fusion::at_c<4>(a));

            if ( !oval4 ) return;

            BOOST_AUTO_TPL(& val4, *oval4);

            unsigned rtn_icnt = (unsigned)boost::fusion::at_c<0>(val4);
            val.RTN_ICNT = rtn_icnt;
            if ( rtn_icnt != 0 )
                copyFields.reset(8);

            BOOST_AUTO_TPL(& oval4_1, boost::fusion::at_c<1>(val4));

            if ( !oval4_1 ) return;

            BOOST_AUTO_TPL(& val4_1, *oval4_1);

            unsigned pgm_icnt = (unsigned)boost::fusion::at_c<0>(val4_1);
            val.PGM_ICNT = pgm_icnt;
            if ( pgm_icnt != 0 )
                copyFields.reset(9);

            // If we saw a rtn_icnt, we must have data to parse
            // RTN_INDX/RTN_STAT (and likewise for PGM_*) are only missing if their icnt fields are 0
            if ( rtn_icnt )
            {
                copyFields.reset(10);
                copyFields.reset(11);
                {
                    typedef BOOST_TYPEOF(boost::fusion::at_c<1>(val4_1).begin()) iterator_type;
                    iterator_type it = boost::fusion::at_c<1>(val4_1).begin(), end = boost::fusion::at_c<1>(val4_1).end();
                    // 1 - RTN_INDX
                    val.RTN_INDX.resize(rtn_icnt);
                    for ( unsigned vit = 0; vit < rtn_icnt && it != end; ++vit, ++it )
                        val.RTN_INDX[vit] = (unsigned)(*it);
                }
                {
                    typedef BOOST_TYPEOF(boost::fusion::at_c<2>(val4_1).begin()) iterator_type;
                    iterator_type it = boost::fusion::at_c<2>(val4_1).begin(), end = boost::fusion::at_c<2>(val4_1).end();
                    // 1 - RTN_STAT
                    unsigned rtn_icnt_stat = (rtn_icnt+1)/2;
                    val.RTN_STAT.resize(rtn_icnt_stat);
                    for ( unsigned vit = 0; vit < rtn_icnt_stat && it != end; ++vit, ++it )
                        val.RTN_STAT[vit]._byte = (char)(*it);
                }
            }

            if ( pgm_icnt )
            {
                copyFields.reset(12);
                copyFields.reset(13);
                {
                    typedef BOOST_TYPEOF(boost::fusion::at_c<3>(val4_1).begin()) iterator_type;
                    iterator_type it = boost::fusion::at_c<3>(val4_1).begin(), end = boost::fusion::at_c<3>(val4_1).end();
                    // 3 - PGM_INDX
                    val.PGM_INDX.resize(pgm_icnt);
                    for ( unsigned vit = 0; vit < pgm_icnt && it != end; ++vit, ++it )
                        val.PGM_INDX[vit] = (unsigned)(*it);
                }
                {
                    typedef BOOST_TYPEOF(boost::fusion::at_c<4>(val4_1).begin()) iterator_type;
                    iterator_type it = boost::fusion::at_c<4>(val4_1).begin(), end = boost::fusion::at_c<4>(val4_1).end();
                    // 4 - PGM_STAT
                    unsigned pgm_icnt_stat = (pgm_icnt+1)/2;
                    val.PGM_STAT.resize(pgm_icnt_stat);
                    for ( unsigned vit = 0; vit < pgm_icnt_stat && it != end; ++vit, ++it )
                        val.PGM_STAT[vit]._byte = (char)(*it);
                }
            }


            BOOST_AUTO_TPL(& oval4_1_5, boost::fusion::at_c<5>(val4_1));

            if ( !oval4_1_5 ) return; // Do we have FAIL_PIN data next?

            copyFields.reset(14);
            (*oval4_1_5).swap(val.FAIL_PIN);

            {
                // VECT_NAM up to RSLT_TXT, all strings
                // Similar to the above iteration method for CYCL_CNT and related
                typedef BOOST_TYPEOF(boost::fusion::at_c<6>(val4_1).begin()) iterator_type;
                iterator_type it = boost::fusion::at_c<6>(val4_1).begin(), end = boost::fusion::at_c<6>(val4_1).end();

                if ( it == end ) return;
                if ( (*it).size() )
                {
                    copyFields.reset(15);
                    val.VECT_NAM = *it;
                }
                ++it;

                if ( it == end ) return;
                if ( (*it).size() )
                {
                    copyFields.reset(16);
                    val.TIME_SET = *it;
                }
                ++it;

                if ( it == end ) return;
                if ( (*it).size() )
                {
                    copyFields.reset(17);
                    val.OP_CODE = *it;
                }
                ++it;

                if ( it == end ) return;
                if ( (*it).size() )
                {
                    copyFields.reset(18);
                    val.TEST_TXT = *it;
                }
                ++it;

                if ( it == end ) return;
                if ( (*it).size() )
                {
                    copyFields.reset(19);
                    val.ALARM_ID = *it;
                }
                ++it;

                if ( it == end ) return;
                if ( (*it).size() )
                {
                    copyFields.reset(20);
                    val.PROG_TXT = *it;
                }
                ++it;

                if ( it == end ) return;
                if ( (*it).size() )
                {
                    copyFields.reset(21);
                    val.RSLT_TXT = *it;
                }
            }

            BOOST_AUTO_TPL(& oval4_1_7, boost::fusion::at_c<7>(val4_1));

            if ( !oval4_1_7 ) return;

            // PATG_NUM
            val.PATG_NUM = *oval4_1_7;

            BOOST_AUTO_TPL(& oval4_1_8, boost::fusion::at_c<8>(val4_1));

            if ( !oval4_1_8 ) return;

            copyFields.reset(23);
            (*oval4_1_8).swap(val.SPIN_MAP);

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

