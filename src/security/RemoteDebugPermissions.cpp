#include "RemoteDebugPermissions.h"
#include "Damage.h"
#include "CheckSumValue.h"

#include <iostream>

#pragma GCC visibility push(hidden)

struct IsDebugAllowedType;
static stgcore::CheckSumValue<int32_t, IsDebugAllowedType> IsDebugAllowed {true};
template <>
int32_t stgcore::CheckSumValue<int32_t, IsDebugAllowedType>::value = true;

#pragma GCC visibility pop

namespace stgcore { inline namespace Security {
    bool GetDebugging()
    {
        return IsDebugAllowed;
    }
    void SetDebugging(int val)
    {
        IsDebugAllowed = val;
    }
}}
