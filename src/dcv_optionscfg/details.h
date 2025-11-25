#pragma once

#include <limits>
#include <cpptoml.h>

namespace stgcore { namespace DCVConfigOptions { namespace details {
    cpptoml::option<bool> GetTomlBool(cpptoml::table const&, const char*);

    template <class T>
    void fill(T&, cpptoml::table const&);
}}}
