#pragma once

#include <stdint.h>
#include <vector>

namespace LTXC { namespace Uipc {
    class ClassHierarchy
    {
    public:
        ClassHierarchy(uint32_t                     childClassId,
                       const std::vector<uint32_t>& parentClassIds);
        ~ClassHierarchy();

        static bool isParentOf(uint32_t parentClassId,
                               uint32_t childClassId);
    };

}}
