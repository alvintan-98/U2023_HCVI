#include "templates/ExtendedData.h"

using namespace LTXC;

ExtendedData<UTL::SV_FLOAT>::data_map_type & ExtendedData<UTL::SV_FLOAT>::data_map()
{
    static ExtendedData<UTL::SV_FLOAT>::data_map_type _map;
    return _map;
}

ExtendedData<UTL::SV_ENUM>::data_map_type & ExtendedData<UTL::SV_ENUM>::data_map()
{
    static ExtendedData<UTL::SV_ENUM>::data_map_type _map;
    return _map;
}

std::mutex & ExtendedData<UTL::SV_FLOAT>::mutex_lock::mutex()
{
    static std::mutex * mutex = new std::mutex;
    return *mutex;
}
std::mutex & ExtendedData<UTL::SV_ENUM>::mutex_lock::mutex()
{
    static std::mutex * mutex = new std::mutex;
    return *mutex;
}