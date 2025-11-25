#include <internal/STDFv4RecordSerialize.h>
#include <internal/STDFv4FirstRecordContext.h>

#include <stdexcept>
#include <limits>

namespace LTXC
{
    namespace STDFv4
    {
        std::ostream & MPR_struct::serialize(std::ostream & strm, Writer & writer) const
        {
            // This is like FTR and PTR, see those for more details.
            // Basic idea is that there is a first record for sets of MPR records output to the file which is used for
            // the default values of some fields when read back in, so they can be omitted when writing them.

            // See the spec itself for which fields are defaulted or use OPT_FLAG.

            boost::optional<MPR_struct*> first = writer.context().get<MPR_struct>().first(*this);

            _cn _TEST_TXT,_ALARM_ID,_UNITS,_UNITS_IN,_C_RESFMT,_C_LLMFMT,_C_HLMFMT;

            _cbitset optFlag;
            std::bitset<22> outputFields;

            if (first)
            {
                outputFields.set();
                // OPT_FLAG doesn't need to be output unless other fields after it need to be:
                outputFields.reset(6);
                MPR_struct & rec = *(*first);

                if (RTN_ICNT == 0)
                {
                    outputFields.reset(0);
                    outputFields.reset(2);
                    outputFields.reset(14);
                }

                if (RSLT_CNT == 0)
                {
                    outputFields.reset(1);
                    outputFields.reset(3);
                }

                if (RTN_INDX == rec.RTN_INDX) outputFields.reset(14);

                if (!TEST_TXT.empty())
                    _TEST_TXT = TEST_TXT;
                else
                    outputFields.reset(4);

                if (!ALARM_ID.empty())
                    _ALARM_ID = ALARM_ID;
                else
                    outputFields.reset(5);

                if (OPT_FLAG.test(0) || RES_SCAL == rec.RES_SCAL)
                {
                    optFlag.set(0);
                    outputFields.reset(7);
                }

                if (OPT_FLAG.test(4) || OPT_FLAG.test(6) || 
                    (LLM_SCAL == rec.LLM_SCAL && LO_LIMIT == rec.LO_LIMIT))
                {
                    optFlag.set(4);
                    optFlag.set(6);

                    outputFields.reset(8);
                    outputFields.reset(10);
                }

                if (OPT_FLAG.test(5) || OPT_FLAG.test(7) || 
                    (HLM_SCAL == rec.HLM_SCAL && HI_LIMIT == rec.HI_LIMIT))
                {
                    optFlag.set(5);
                    optFlag.set(7);

                    outputFields.reset(9);
                    outputFields.reset(11);
                }

                if (OPT_FLAG.test(1) ||
                    (START_IN == rec.START_IN && INCR_IN == rec.INCR_IN))
                {
                    optFlag.set(1);

                    outputFields.reset(12);
                    outputFields.reset(13);
                }

                if (!UNITS.empty() && UNITS.compare(rec.UNITS) != 0)
                    _UNITS = UNITS;
                else
                    outputFields.reset(15);

                if (!UNITS_IN.empty() && UNITS_IN.compare(rec.UNITS_IN) != 0)
                    _UNITS_IN = UNITS_IN;
                else
                    outputFields.reset(16);

                if (!C_RESFMT.empty() && C_RESFMT.compare(rec.C_RESFMT) != 0)
                    _C_RESFMT = C_RESFMT;
                else
                    outputFields.reset(17);

                if (!C_LLMFMT.empty() && C_LLMFMT.compare(rec.C_LLMFMT) != 0)
                    _C_LLMFMT = C_LLMFMT;
                else
                    outputFields.reset(18);

                if (!C_HLMFMT.empty() && C_HLMFMT.compare(rec.C_HLMFMT) != 0)
                    _C_HLMFMT = C_HLMFMT;
                else
                    outputFields.reset(19);

                if (OPT_FLAG.test(2) || LO_SPEC  == rec.LO_SPEC)
                {
                    optFlag.set(2);
                    outputFields.reset(20);
                }

                if (OPT_FLAG.test(3) || HI_SPEC  == rec.HI_SPEC)
                {
                    optFlag.set(3);
                    outputFields.reset(21);
                }

                if ((~optFlag).any())
                    outputFields.set(6);
            }
            else
            {
                optFlag = OPT_FLAG;
                _TEST_TXT = TEST_TXT;
                _ALARM_ID = ALARM_ID;
                _UNITS = UNITS;
                _UNITS_IN = UNITS_IN;
                _C_RESFMT = C_RESFMT;
                _C_LLMFMT = C_LLMFMT;
                _C_HLMFMT = C_HLMFMT;

                outputFields.set();
                outputFields.reset(6);

                if (RTN_ICNT == 0)
                {
                    outputFields.reset(0);
                    outputFields.reset(2);
                    outputFields.reset(14);
                }
                if (RSLT_CNT == 0)
                {
                    outputFields.reset(1);
                    outputFields.reset(3);
                }

                if (_TEST_TXT.empty())  outputFields.reset(4);
                if (_ALARM_ID.empty())  outputFields.reset(5);
                if (optFlag.test(0))    outputFields.reset(7);

                if (optFlag.test(4) || optFlag.test(6))
                {
                    outputFields.reset(8);
                    outputFields.reset(10);
                }

                if (optFlag.test(5) || optFlag.test(7))
                {
                    outputFields.reset(9);
                    outputFields.reset(11);
                }

                if (_UNITS.empty())     outputFields.reset(15);
                if (_UNITS_IN.empty())  outputFields.reset(16);
                if (_C_RESFMT.empty())  outputFields.reset(17);
                if (_C_LLMFMT.empty())  outputFields.reset(18);
                if (_C_HLMFMT.empty())  outputFields.reset(19);
                if (optFlag.test(2))    outputFields.reset(20);
                if (optFlag.test(3))    outputFields.reset(21);

                if ((~optFlag).any())
                    outputFields.set(6);
            }

            // Takes a bitfield like 00100 and turns it into 11100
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

            // If the bit is set, output the field

            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_u2>(RTN_ICNT);
            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_u2>(RSLT_CNT);
            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_kxn1>(RTN_STAT, (RTN_ICNT + 1) / 2, "RTN_STAT");
            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_kxr4>(RTN_RSLT, RSLT_CNT, "RTN_RSLT");
            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_cn>(_TEST_TXT);
            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_cn>(_ALARM_ID);
            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_cbitset>(optFlag);
            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_i1>(RES_SCAL);
            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_i1>(LLM_SCAL);
            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_i1>(HLM_SCAL);
            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_r4>(LO_LIMIT);
            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_r4>(HI_LIMIT);
            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_r4>(START_IN);
            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_r4>(INCR_IN);
            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_kxu2>(RTN_INDX, RTN_ICNT, "RTN_INDX");
            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_cn>(_UNITS);
            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_cn>(_UNITS_IN);
            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_cn>(_C_RESFMT);
            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_cn>(_C_LLMFMT);
            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_cn>(_C_HLMFMT);
            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_r4>(LO_SPEC);
            if (outputFields.test(field++)) length += DataTypes::SizeOf<DataTypes::_r4>(HI_SPEC);

            writer._pos += length;
            SerializeHeader<Record::MPR>(strm,length);

            field = 0;

            DataTypes::Serialize<DataTypes::_u4>(strm, TEST_NUM);
            DataTypes::Serialize<DataTypes::_u1>(strm, HEAD_NUM);
            DataTypes::Serialize<DataTypes::_u1>(strm, SITE_NUM);
            DataTypes::Serialize<DataTypes::_b1>(strm, TEST_FLG);
            DataTypes::Serialize<DataTypes::_b1>(strm, PARM_FLG);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_u2>(strm, RTN_ICNT);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_u2>(strm, RSLT_CNT);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_kxn1>(strm, RTN_STAT, (RTN_ICNT + 1) / 2);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_kxr4>(strm, RTN_RSLT, RSLT_CNT);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_cn>(strm, _TEST_TXT);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_cn>(strm, _ALARM_ID);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_cbitset>(strm, optFlag);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_i1>(strm, RES_SCAL);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_i1>(strm, LLM_SCAL);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_i1>(strm, HLM_SCAL);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_r4>(strm, LO_LIMIT);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_r4>(strm, HI_LIMIT);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_r4>(strm, START_IN);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_r4>(strm, INCR_IN);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_kxu2>(strm, RTN_INDX, RTN_ICNT);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_cn>(strm, _UNITS);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_cn>(strm, _UNITS_IN);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_cn>(strm, _C_RESFMT);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_cn>(strm, _C_LLMFMT);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_cn>(strm, _C_HLMFMT);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_r4>(strm, LO_SPEC);
            if (outputFields.test(field++)) DataTypes::Serialize<DataTypes::_r4>(strm, HI_SPEC);

            return strm;
        }
    }
}

