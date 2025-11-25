#include <internal/STDFv4RecordSerialize.h>
#include <internal/STDFv4FirstRecordContext.h>

#include <stdexcept>
#include <limits>

namespace LTXC
{
    namespace STDFv4
    {
        GDR_struct::GDR_size GDR_struct::size(bool aligned) const
        {
            GDR_size ret {0, 0};

            ret.bytes += DataTypes::SizeOf<DataTypes::_u2>(FLD_CNT);
            ret.bytes += DataTypes::SizeOf<DataTypes::_vn_vector>(GEN_DATA, FLD_CNT, "GEN_DATA", aligned, ret.count);
            return ret;
        }

        std::ostream & GDR_struct::serialize(std::ostream & strm, Writer & writer) const
        {
            // Simple serialize here as all the complicated pieces are in the Serialize method for _vn_vector.
            // See STDFv4RecordSerialize.h for more details.
            // ST wants GDRs aligned from the start of the GDR, not the current position in the file stream
            bool aligned = true;
            auto gdrSize = size(aligned);
            size_t length = gdrSize.bytes;

            writer._pos += length;
            SerializeHeader<Record::GDR>(strm,length);

            DataTypes::Serialize<DataTypes::_u2>(strm, static_cast<_u2>(gdrSize.count));
            DataTypes::Serialize<DataTypes::_vn_vector>(strm, GEN_DATA, FLD_CNT, aligned);

            return strm;
        }
    }
}

