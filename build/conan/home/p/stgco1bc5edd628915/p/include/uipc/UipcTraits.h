//-----------------------------------------------------------------------------
//
// Provide traits for classes generated from idl interfaces.
//
//-----------------------------------------------------------------------------

#pragma once
#include <type_traits>

namespace LTXC { namespace Uipc {
    // Types that contain a traits<> specialization inherit from true_type.
    template <typename T>
    struct traits : std::false_type
    {
        // Possible traits are:
        // True if this is a UIPC generated type, false otherwise:
        //     static const bool value;
        // Enum value/name count:
        //     static const size_t numElements
    };
}}
