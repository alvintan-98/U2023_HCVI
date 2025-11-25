#include "../DCVOptions.h"
#include "../details.h"
#include <tuple>
#include <iostream>

#pragma GCC visibility push(default)
namespace stgcore { namespace DCVConfigOptions {

    Instruments::DPIN96::DPIN96()
        : enable_high_voltage_leakage_chk(false)
    {
    }

    bool Instruments::DPIN96::operator<(Instruments::DPIN96 const& ot) const
    {
        return std::tie(enable_high_voltage_leakage_chk)
               < std::tie(ot.enable_high_voltage_leakage_chk);
    }

}}
#pragma GCC visibility pop

namespace stgcore { namespace DCVConfigOptions { namespace details {
    template <>
    void fill(Instruments::DPIN96& v, cpptoml::table const& config)
    {
        {
            auto opt = GetTomlBool(config, "instruments.dpin96.enable_high_voltage_leakage_chk");
            if (opt)
                v.enable_high_voltage_leakage_chk = *opt;
        }
    }
}}}
