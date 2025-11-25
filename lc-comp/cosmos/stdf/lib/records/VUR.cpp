#include <internal/STDFv4RecordSerialize.h>
#include <internal/STDFv4FirstRecordContext.h>

#include <stdexcept>
#include <limits>

namespace LTXC
{
    namespace STDFv4
    {
        std::ostream & VUR_struct::serialize(std::ostream & strm, Writer & writer) const
        {
            // Simple serialize: Find length, serialize header, serialize data
            // do not write record unless data has been posted, allows for compatibility with original STDFv4
            if (UPD_CNT > 0)
            {
                int length = 0;
                length += DataTypes::SizeOf<DataTypes::_u1>(UPD_CNT);
                length += DataTypes::SizeOf<DataTypes::_kxcn>(UPD_NAM, UPD_CNT, "UPD_NAM");
    
                writer._pos += length;
                SerializeHeader<Record::VUR>(strm,length);
    
                DataTypes::Serialize<DataTypes::_u1>(strm, UPD_CNT);
                DataTypes::Serialize<DataTypes::_kxcn>(strm, UPD_NAM, UPD_CNT);
            }
            return strm;
        }
    }
}

