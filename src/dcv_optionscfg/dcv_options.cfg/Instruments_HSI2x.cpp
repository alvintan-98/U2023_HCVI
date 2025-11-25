#include "../DCVOptions.h"
#include "../details.h"
#include <tuple>
#include <iostream>

#pragma GCC visibility push(default)
namespace stgcore { namespace DCVConfigOptions {

    Instruments::HSI2x::HSI2x()
        : enable_cphy_calibration(false)
    {
    }

    bool Instruments::HSI2x::operator<(Instruments::HSI2x const& ot) const
    {
        return std::tie(enable_cphy_calibration)
               < std::tie(ot.enable_cphy_calibration);
    }

}}
#pragma GCC visibility pop

namespace stgcore { namespace DCVConfigOptions { namespace details {
    template <>
    void fill(Instruments::HSI2x& v, cpptoml::table const& config)
    {
        {
            auto opt = GetTomlBool(config, "instruments.hsi2x.enable_cphy_calibration");
            if (opt)
                v.enable_cphy_calibration = *opt;
        }
    }
}}}
