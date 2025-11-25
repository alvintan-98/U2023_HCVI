#pragma once
#include <UnisonVars.h>
#include <string>
#include <typeinfo>
#include <boost/bimap.hpp>
#include <boost/shared_ptr.hpp>

namespace LTXC
{
    namespace SVEnumMap
    {
        struct Data
        {
            typedef boost::bimap<std::string,int> values_map;

            std::string name;
            values_map values;
            std::type_info const * info;
        };
        typedef boost::shared_ptr<Data> data_ptr_type;

        data_ptr_type GetData(std::string const & name, bool createIfMissing = false);
        data_ptr_type GetData(std::type_info const * info);
        data_ptr_type GetData(UTL::BasicVar const &);

        std::string GetValueName(data_ptr_type const & data, int value, bool fullName = false);
        std::string GetValueName(std::string const & enumName, int value, bool fullName = false);
        std::string GetValueName(UTL::BasicVar const & var, int value, bool fullName = false);

        void GetValueName(data_ptr_type const & data, int value, std::ostream & strm, bool fullName = false);

        // DLOG requires the following rules for formatting:
        // If we have the value name, use that. ie: TM_PASS
        // If we have the enum name, but not the value name, use ENUM_VAME(value). ie: TM_RESULT(0)
        // Otherwise, just use the value. ie: 0
        std::string GetDlogValueName(UTL::BasicVar const & var, int value);
    }
}
