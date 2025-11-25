#pragma once
#include <set>

namespace UTL
{
    void CalculateDerivedPrivacy();

    // for unit test
    const std::set<ev_type>& GetPublicTypes();
    const std::set<ev_type>& GetTopLevelTypes();
    const std::set<ev_type>& GetHierarchicalTypes();
}
