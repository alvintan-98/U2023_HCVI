#include <internal/STDFv4RecordSerialize.h>
#include <internal/STDFv4FirstRecordContext.h>

#include <stdexcept>
#include <limits>

namespace LTXC
{
    namespace STDFv4
    {
        std::ostream & PTR_struct::serialize(std::ostream & strm, Writer & writer) const
        {
            // This record, like FTR and MPR, is more complex.

            // First, find the first PTR record output for this records fields.
            // See the FirstRecordContext for more details.

            boost::optional<PTR_struct*> first = writer.context().get<PTR_struct>().first(*this);

            _cn _UNITS,_C_RESFMT,_C_LLMFMT,_C_HLMFMT;

            _cbitset optFlag;

            // This bitset is used to find out if and what we need to output vs what can be omitted.
            std::bitset<12> outputFields;

            // If there was a first record, we can omit some fields (based on spec) if they are equal to the first record
            // Or when OPT_FLAG has certain bits set.
            if (first)
            {
                outputFields.set();
                outputFields.reset(0);
                PTR_struct & rec = *(*first);

                optFlag.set(1); // Must be set according to the spec

                if (OPT_FLAG.test(0) || RES_SCAL == rec.RES_SCAL)
                {
                    optFlag.set(0);
                    outputFields.reset(1);
                }

                // If bit 6 is set, the LLM_SCAL/LO_LIMIT are invalid and have no value
                if (OPT_FLAG.test(6))
                {
                    optFlag.set(6);

                    outputFields.reset(2);
                    outputFields.reset(4);
                }
                // Otherwise, if bit 4 is set or the record values match the default, 
                // LLM_SCAL/LO_LIMIT are invalid and should be used from the default record
                else if (OPT_FLAG.test(4) ||
                    (LLM_SCAL == rec.LLM_SCAL && LO_LIMIT == rec.LO_LIMIT))
                {
                    optFlag.set(4);

                    outputFields.reset(2);
                    outputFields.reset(4);
                }

                // If bit 7 is set, the HLM_SCAL/HI_LIMIT are invalid and have no value
                if (OPT_FLAG.test(7))
                {
                    optFlag.set(7);

                    outputFields.reset(3);
                    outputFields.reset(5);
                }
                // Otherwise, if bit 4 is set or the record values match the default, 
                // HLM_SCAL/HI_LIMIT are invalid and should be used from the default record
                else if (OPT_FLAG.test(5) ||
                    (HLM_SCAL == rec.HLM_SCAL && HI_LIMIT == rec.HI_LIMIT))
                {
                    optFlag.set(5);

                    outputFields.reset(3);
                    outputFields.reset(5);
                }

                if (!UNITS.empty() && UNITS.compare(rec.UNITS) != 0)
                    _UNITS = UNITS;
                else
                    outputFields.reset(6);

                if (!C_RESFMT.empty() && C_RESFMT.compare(rec.C_RESFMT) != 0)
                    _C_RESFMT = C_RESFMT;
                else
                    outputFields.reset(7);

                if (!C_LLMFMT.empty() && C_LLMFMT.compare(rec.C_LLMFMT) != 0)
                    _C_LLMFMT = C_LLMFMT;
                else
                    outputFields.reset(8);

                if (!C_HLMFMT.empty() && C_HLMFMT.compare(rec.C_HLMFMT) != 0)
                    _C_HLMFMT = C_HLMFMT;
                else
                    outputFields.reset(9);

                if (OPT_FLAG.test(2) || LO_SPEC  == rec.LO_SPEC)
                {
                    optFlag.set(2);
                    outputFields.reset(10);
                }

                if (OPT_FLAG.test(3) || HI_SPEC  == rec.HI_SPEC)
                {
                    optFlag.set(3);
                    outputFields.reset(11);
                }

                if (outputFields.any())
                    outputFields.set(0);
            }
            else
            {
                optFlag = OPT_FLAG;
                optFlag.set(1); // Must be set according to the spec
                _UNITS = UNITS;
                _C_RESFMT = C_RESFMT;
                _C_LLMFMT = C_LLMFMT;
                _C_HLMFMT = C_HLMFMT;

                outputFields.set();
                outputFields.reset(0);

                if (optFlag.test(0)) outputFields.reset(1);
                if (optFlag.test(4) || optFlag.test(6))
                {
                    outputFields.reset(2);
                    outputFields.reset(4);
                }
                if (optFlag.test(5) || optFlag.test(7))
                {
                    outputFields.reset(3);
                    outputFields.reset(5);
                }

                if (_UNITS.empty()) outputFields.reset(6);
                if (_C_RESFMT.empty()) outputFields.reset(7);
                if (_C_LLMFMT.empty()) outputFields.reset(8);
                if (_C_HLMFMT.empty()) outputFields.reset(9);

                if (optFlag.test(2)) outputFields.reset(10);
                if (optFlag.test(3)) outputFields.reset(11);

                if (outputFields.any())
                    outputFields.set(0);
            }

            // This code will take a bitfield and ensure all bits are set up until the last bit that was set
            // ie: 00010000 becomes 11110000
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

            int length = 0;
            length += DataTypes::SizeOf<DataTypes::_u4>(TEST_NUM);
            length += DataTypes::SizeOf<DataTypes::_u1>(HEAD_NUM);
            length += DataTypes::SizeOf<DataTypes::_u1>(SITE_NUM);
            length += DataTypes::SizeOf<DataTypes::_b1>(TEST_FLG);
            length += DataTypes::SizeOf<DataTypes::_b1>(PARM_FLG);
            length += DataTypes::SizeOf<DataTypes::_r4>(RESULT);
            length += DataTypes::SizeOf<DataTypes::_cn>(TEST_TXT);
            length += DataTypes::SizeOf<DataTypes::_cn>(ALARM_ID);

            // Only output fields whose bit was set in outputFields

            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_cbitset>(optFlag);
            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_i1>(RES_SCAL);
            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_i1>(LLM_SCAL);
            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_i1>(HLM_SCAL);
            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_r4>(LO_LIMIT);
            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_r4>(HI_LIMIT);
            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_cn>(_UNITS);
            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_cn>(_C_RESFMT);
            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_cn>(_C_LLMFMT);
            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_cn>(_C_HLMFMT);
            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_r4>(LO_SPEC);
            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_r4>(HI_SPEC);

            writer._pos += length;
            SerializeHeader<Record::PTR>(strm,length);

            field = 0;

            DataTypes::Serialize<DataTypes::_u4>(strm, TEST_NUM);
            DataTypes::Serialize<DataTypes::_u1>(strm, HEAD_NUM);
            DataTypes::Serialize<DataTypes::_u1>(strm, SITE_NUM);
            DataTypes::Serialize<DataTypes::_b1>(strm, TEST_FLG);
            DataTypes::Serialize<DataTypes::_b1>(strm, PARM_FLG);
            DataTypes::Serialize<DataTypes::_r4>(strm, RESULT);
            DataTypes::Serialize<DataTypes::_cn>(strm, TEST_TXT);
            DataTypes::Serialize<DataTypes::_cn>(strm, ALARM_ID);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_cbitset>(strm, optFlag);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_i1>(strm, RES_SCAL);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_i1>(strm, LLM_SCAL);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_i1>(strm, HLM_SCAL);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_r4>(strm, LO_LIMIT);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_r4>(strm, HI_LIMIT);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_cn>(strm, _UNITS);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_cn>(strm, _C_RESFMT);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_cn>(strm, _C_LLMFMT);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_cn>(strm, _C_HLMFMT);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_r4>(strm, LO_SPEC);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_r4>(strm, HI_SPEC);

            return strm;
        }
    }
}

