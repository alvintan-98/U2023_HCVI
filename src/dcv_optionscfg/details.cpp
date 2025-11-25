#include "details.h"

#include <boost/algorithm/string/predicate.hpp>
#include <sstream>

namespace stgcore { namespace DCVConfigOptions { namespace details {
    cpptoml::option<bool> GetTomlBool(cpptoml::table const& config, const char* val)
    {
        auto opt = config.get_qualified(val);
        if (!opt)
            return {};

        auto ptr = opt->as<bool>();
        if (!ptr)
        {
            std::stringstream strm;
            strm << "Unexpected value for boolean option '" << val << "', expected true or false";
            throw std::runtime_error(strm.str());
        }

        return ptr->get();
    }
}}}