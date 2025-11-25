#include <internal/STDFv4RecordSerialize.h>
#include <internal/STDFv4FirstRecordContext.h>

#include <stdexcept>
#include <limits>
#include <algorithm>

namespace LTXC
{
    namespace STDFv4
    {
        // FTR serialize is complex - it has optional values and OPT_FLAG, like MPR and PTR
        std::ostream & FTR_struct::serialize(std::ostream & strm, Writer & writer) const
        {
            _dn _FAIL_PIN,_SPIN_MAP;
            _cn _VECT_NAM,_TIME_SET,_OP_CODE,_TEST_TXT,_ALARM_ID,_PROG_TXT,_RSLT_TXT;

            _cbitset optFlag;
            std::bitset<24> outputFields;

            
            // Everything is output unless OPT_FLAG specifies otherwise or the fields are missing/invalid.
            outputFields.set();
            outputFields.reset(0);

            optFlag = OPT_FLAG;
            optFlag.set(6); // Must be set according to the spec
            optFlag.set(7); // Must be set according to the spec

            if (optFlag.test(0)) outputFields.reset(1);
            if (optFlag.test(1)) outputFields.reset(2);
            if (optFlag.test(2)) outputFields.reset(3);
            if (optFlag.test(3)) outputFields.reset(4);

            if (optFlag.test(4))
            {
                outputFields.reset(5);
                outputFields.reset(6);
            }

            if (optFlag.test(0)) outputFields.reset(7);

            if (RTN_ICNT == 0)
            {
                outputFields.reset(8);
                outputFields.reset(10);
                outputFields.reset(11);
            }

            if (PGM_ICNT == 0)
            {
                outputFields.reset(9);
                outputFields.reset(12);
                outputFields.reset(13);
            }

            if (FAIL_PIN.empty()) outputFields.reset(14);
            if (VECT_NAM.empty()) outputFields.reset(15);
            if (TIME_SET.empty()) outputFields.reset(16);
            if (OP_CODE.empty())  outputFields.reset(17);
            if (TEST_TXT.empty()) outputFields.reset(18);
            if (ALARM_ID.empty()) outputFields.reset(19);
            if (PROG_TXT.empty()) outputFields.reset(20);
            if (RSLT_TXT.empty()) outputFields.reset(21);
            if (PATG_NUM == 255)  outputFields.reset(22);
            if (SPIN_MAP.empty()) outputFields.reset(23);

            if (outputFields.any())
                outputFields.set(0);


            // If any fields are being output, find the last field being output and set all fields up to that point as
            // also being output.
            if (outputFields.any())
            {
                int it;
                for(it = outputFields.size()-1; it >= 0; --it)
                {
                    if (outputFields.test(it))
                        break;
                }
                outputFields = (1<<(it+1))-1;
            }

            int field = 0;

            // Calculate the length of all the records, using the outputFields bitfield to not count omitted data
            // Note that RTN_STAT and PGM_STAT are vectors of nibbles, one nibble per entry, so half as many bytes as RTN/PGM_ICNT specifies
            int length = 0;
            length += DataTypes::SizeOf<DataTypes::_u4>(TEST_NUM);
            length += DataTypes::SizeOf<DataTypes::_u1>(HEAD_NUM);
            length += DataTypes::SizeOf<DataTypes::_u1>(SITE_NUM);
            length += DataTypes::SizeOf<DataTypes::_b1>(TEST_FLG);
            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_cbitset>(optFlag);
            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_u4>(CYCL_CNT);
            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_u4>(REL_VADR);
            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_u4>(REPT_CNT);
            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_u4>(NUM_FAIL);
            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_i4>(XFAIL_AD);
            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_i4>(YFAIL_AD);
            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_i2>(VECT_OFF);
            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_u2>(RTN_ICNT);
            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_u2>(PGM_ICNT);
            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_kxu2>(RTN_INDX, RTN_ICNT, "RTN_INDX");
            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_kxn1>(RTN_STAT, (RTN_ICNT + 1) / 2, "RTN_STAT");
            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_kxu2>(PGM_INDX, PGM_ICNT, "PGM_INDX");
            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_kxn1>(PGM_STAT, (PGM_ICNT + 1) / 2, "PGM_STAT");
            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_dn>(FAIL_PIN);
            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_cn>(VECT_NAM);
            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_cn>(TIME_SET);
            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_cn>(OP_CODE); 
            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_cn>(TEST_TXT);
            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_cn>(ALARM_ID);
            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_cn>(PROG_TXT);
            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_cn>(RSLT_TXT);
            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_u1>(PATG_NUM);   
            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_dn>(SPIN_MAP);

            // Serialize the header for the record
            writer._pos += length;
            SerializeHeader<Record::FTR>(strm,length);

            field = 0;

            // Serialize the data for the record, again using outputFields to omit anything unneeded.
            DataTypes::Serialize<DataTypes::_u4>(strm, TEST_NUM);
            DataTypes::Serialize<DataTypes::_u1>(strm, HEAD_NUM);
            DataTypes::Serialize<DataTypes::_u1>(strm, SITE_NUM);
            DataTypes::Serialize<DataTypes::_b1>(strm, TEST_FLG);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_cbitset>(strm, optFlag);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_u4>(strm, CYCL_CNT);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_u4>(strm, REL_VADR);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_u4>(strm, REPT_CNT);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_u4>(strm, NUM_FAIL);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_i4>(strm, XFAIL_AD);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_i4>(strm, YFAIL_AD);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_i2>(strm, VECT_OFF);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_u2>(strm, RTN_ICNT);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_u2>(strm, PGM_ICNT);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_kxu2>(strm, RTN_INDX, RTN_ICNT);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_kxn1>(strm, RTN_STAT, (RTN_ICNT + 1) / 2);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_kxu2>(strm, PGM_INDX, PGM_ICNT);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_kxn1>(strm, PGM_STAT, (PGM_ICNT + 1) / 2);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_dn>(strm, FAIL_PIN);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_cn>(strm, VECT_NAM);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_cn>(strm, TIME_SET);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_cn>(strm, OP_CODE);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_cn>(strm, TEST_TXT);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_cn>(strm, ALARM_ID);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_cn>(strm, PROG_TXT);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_cn>(strm, RSLT_TXT);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_u1>(strm, PATG_NUM);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_dn>(strm, SPIN_MAP);

            return strm;
        }
    }
}

