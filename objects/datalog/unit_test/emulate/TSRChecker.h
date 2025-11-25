#include <vector>
#include <map>
#include <iomanip>
#include "STDFv4Reader.h"
#include "unit_test_plus_plus/TestContext.h"
#include "unit_test_plus_plus/CheckMacros.h"

// This code regenerates TSRs from PTRs and MPRs
// then compares them to the TSRs in the STDF file.
// It ignores FTRs and STRs as those types have more interesting/complex
// behavior.
namespace TSRChecker
{
    namespace stdf = LTXC::STDFv4;

    // test_num, head_num, test_text, site_num, test_typ 
    typedef std::tuple<stdf::_u4, stdf::_u1, stdf::_cn, stdf::_u1, stdf::_c1> tsr_key_type;
    typedef std::shared_ptr<stdf::TSR_struct> tsr_ptr_type;
    typedef std::map<tsr_key_type, tsr_ptr_type> tsr_map_type;
    typedef std::vector<tsr_ptr_type> tsr_vec_type;

    struct TSRData
    {
        void insertOrig(tsr_ptr_type const & ptr) { origVec.push_back(ptr); }
        void process(stdf::PTR_struct const & rec);
        void process(stdf::MPR_struct const & rec);
        void finish(); // Call when done processing all records - generates the all-sites records

        // imports the UT context so does not need to return anything
        // Does the final compare against the regenerated TSRs and the STDF file TSRs
        void compare() const;
    private:
        tsr_vec_type vec; // Regenerated TSRs
        tsr_vec_type origVec; // Regenerated TSRs
        tsr_map_type map; // Lookup from tsr_key_type to the TSR

        std::shared_ptr<stdf::TSR_struct> GetTSR(tsr_key_type const & key);
        static bool TestFailed(stdf::_cbitset const & OPT_FLAG)
        {
            return !OPT_FLAG.test(6) && OPT_FLAG.test(7);
        }

        static void sort(tsr_vec_type & vec);
    };


    inline std::shared_ptr<stdf::TSR_struct> TSRData::GetTSR(tsr_key_type const & key)
    {
        auto it = map.lower_bound(key);
        if (it != map.end() && !(map.key_comp()(key, it->first)))
            return it->second;
        else
        {
            std::shared_ptr<stdf::TSR_struct> ptr = std::make_shared<stdf::TSR_struct>();
            stdf::TSR_struct & rec = *ptr;
            rec.TEST_NUM = std::get<0>(key);
            rec.HEAD_NUM = std::get<1>(key);
            rec.TEST_NAM = std::get<2>(key);
            rec.SITE_NUM = std::get<3>(key);
            rec.TEST_TYP = std::get<4>(key);
            rec.ALRM_CNT = 0xffffffff;
            rec.OPT_FLAG.set(2);
            vec.push_back(ptr);
            map.insert(it, std::make_pair(key, ptr));
            return ptr;
        }
    }

    inline void TSRData::process(stdf::PTR_struct const & rec)
    {
        auto tsrPtr = GetTSR(tsr_key_type(rec.TEST_NUM, rec.HEAD_NUM, rec.TEST_TXT, rec.SITE_NUM, 'P'));
        auto & tsr = *tsrPtr;

        auto result = rec.RESULT;
        // For the first PTR we see, copy the min/max from it
        if (tsr.EXEC_CNT == 0)
        {
            tsr.TEST_MIN = result;
            tsr.TEST_MAX = result;
        }
        else
        {
            if (result > tsr.TEST_MAX)
                tsr.TEST_MAX = result;
            if (result < tsr.TEST_MIN)
                tsr.TEST_MIN = result;
        }
        tsr.EXEC_CNT++;
        if (TestFailed(rec.TEST_FLG))
            tsr.FAIL_CNT++;
        tsr.TST_SUMS += result;
        tsr.TST_SQRS += result * result;
    }

    inline void TSRData::process(stdf::MPR_struct const & rec)
    {
        auto tsrPtr = GetTSR(tsr_key_type(rec.TEST_NUM, rec.HEAD_NUM, rec.TEST_TXT, rec.SITE_NUM, 'M'));
        auto & tsr = *tsrPtr;

        auto & results = rec.RTN_RSLT;
        auto & stats = rec.RTN_STAT;

        for (size_t ii = 0; ii < rec.RSLT_CNT; ++ii)
        {
            /* process min, max values */
            auto val = results[ii];
            // For the first MPR we see, copy the min/max from it
            if (tsr.EXEC_CNT == 0)
            {
                tsr.TEST_MIN = val;
                tsr.TEST_MAX = val;
            }
            else
            {
                if (val > tsr.TEST_MAX)
                    tsr.TEST_MAX = val;
                if (val < tsr.TEST_MIN)
                    tsr.TEST_MIN = val;
            }
            auto & statNibble = stats[ii >> 1];
            // If ii is odd, use .second, otherwise .first
            auto stat_val = (ii & 1) ? statNibble.second : statNibble.first;
            tsr.EXEC_CNT++;
            if ((stat_val >= 5) && (stat_val <= 10))
                tsr.FAIL_CNT++;
            tsr.TST_SUMS += val;
            tsr.TST_SQRS += (val * val);
        }
    }

    inline void TSRData::finish()
    {
        tsr_vec_type copy = vec;

        for(auto & rec : copy)
        {
            auto & tsr = *rec;

            auto tsrPtr = GetTSR(tsr_key_type(tsr.TEST_NUM, 255, tsr.TEST_NAM, 255, tsr.TEST_TYP));
            auto & allSiteTsr = *tsrPtr;
            // For the first TSR we see, copy the min/max from it
            if (allSiteTsr.EXEC_CNT == 0)
            {
                allSiteTsr.TEST_MAX = tsr.TEST_MAX;
                allSiteTsr.TEST_MIN = tsr.TEST_MIN;
            }
            else
            {
                if (tsr.TEST_MAX > allSiteTsr.TEST_MAX)
                    allSiteTsr.TEST_MAX = tsr.TEST_MAX;
                if (tsr.TEST_MIN < allSiteTsr.TEST_MIN)
                    allSiteTsr.TEST_MIN = tsr.TEST_MIN;
            }
            allSiteTsr.EXEC_CNT += tsr.EXEC_CNT;
            allSiteTsr.FAIL_CNT += tsr.FAIL_CNT;
            allSiteTsr.TST_SUMS += tsr.TST_SUMS;
            allSiteTsr.TST_SQRS += tsr.TST_SQRS;
        }
        sort(vec);
        sort(origVec);
    }

    inline void TSRData::sort(tsr_vec_type & vec)
    {
        auto sortPredicate = [](tsr_ptr_type const & lh, tsr_ptr_type const & rh) {
            auto & lhRec = lh->Get<stdf::TSR_struct>();
            auto & rhRec = rh->Get<stdf::TSR_struct>();

            auto lhData = std::tie(lhRec.SITE_NUM, lhRec.HEAD_NUM, lhRec.TEST_NUM);
            auto rhData = std::tie(rhRec.SITE_NUM, rhRec.HEAD_NUM, rhRec.TEST_NUM);
            return lhData < rhData;
        };

        std::sort(vec.begin(), vec.end(), sortPredicate);
    }

    inline void TSRData::compare() const
    {
        IMPORT_UT_CONTEXT();

        auto it = origVec.begin(), end = origVec.end();

        for(auto && ptr : vec)
        {
            CHECK(it != end);
            if (it == end)
                break;

            auto & rRec = *ptr;
            auto & oRec = *(*it);

            CHECK_EQUAL(rRec.TEST_NUM, oRec.TEST_NUM);
            CHECK_EQUAL(rRec.HEAD_NUM, oRec.HEAD_NUM);
            CHECK_EQUAL(rRec.SITE_NUM, oRec.SITE_NUM);
            CHECK_EQUAL(rRec.TEST_TYP, oRec.TEST_TYP);
            CHECK_EQUAL(rRec.EXEC_CNT, oRec.EXEC_CNT);
            CHECK_EQUAL(rRec.FAIL_CNT, oRec.FAIL_CNT);
            CHECK_EQUAL(rRec.ALRM_CNT, oRec.ALRM_CNT);
            if (!rRec.TEST_NAM.empty())
                CHECK_EQUAL(rRec.TEST_NAM, oRec.TEST_NAM);

            CHECK_CLOSE(rRec.TEST_MIN, oRec.TEST_MIN, 0.1);
            CHECK_CLOSE(rRec.TEST_MAX, oRec.TEST_MAX, 0.1);
            CHECK_CLOSE(rRec.TST_SUMS, oRec.TST_SUMS, 0.1);
            CHECK_CLOSE(rRec.TST_SQRS, oRec.TST_SQRS, rRec.TST_SQRS*0.001);


            ++it;
        }
    }
}
