#include <internal/STDFv4RecordSerialize.h>
#include <internal/STDFv4FirstRecordContext.h>

#include <stdexcept>
#include <limits>

namespace LTXC
{
    namespace STDFv4
    {
        std::ostream & DTR_struct::serialize(std::ostream & strm, Writer & writer) const
        {
            // Simple serialize: Find length, serialize header, serialize data
            int length = DataTypes::SizeOf<DataTypes::_cn>(TEXT_DAT);

            writer._pos += length;
            SerializeHeader<Record::DTR>(strm,length);

            DataTypes::Serialize<DataTypes::_cn>(strm, TEXT_DAT);

            return strm;
        }
    }
}

