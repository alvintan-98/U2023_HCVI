#include "UipcClassHierarchy.h"
#include <map>
#include <mutex>

using namespace std;
using namespace LTXC::Uipc;

namespace {
    struct ParentIdData
    {
        ParentIdData()
            : mtx {}
            , ids {}
        {
        }
        mutex                           mtx;
        map<uint32_t, vector<uint32_t>> ids;
    };
    ParentIdData& parentIds()
    {
        static auto* instance = new ParentIdData();
        return *instance;
    }
}

ClassHierarchy::ClassHierarchy(uint32_t                childClassId,
                               const vector<uint32_t>& parentClassIds)
{
    lock_guard<mutex> lock(parentIds().mtx);

    parentIds().ids[childClassId] = parentClassIds;
}


ClassHierarchy::~ClassHierarchy()
{
}


static bool recursiveIsParentOf(uint32_t parentClassId, uint32_t childClassId)
{
    auto it = parentIds().ids.find(childClassId);
    if (it == parentIds().ids.end())
        return false;

    auto& parents   = it->second;
    auto  parentsIt = parents.begin(), parentsEnd = parents.end();
    for (; parentsIt != parentsEnd; ++parentsIt)
    {
        uint32_t parent = *parentsIt;
        if (parentClassId == parent)
            return true;

        if (recursiveIsParentOf(parentClassId, parent))
            return true;
    }

    return false;
}


bool ClassHierarchy::isParentOf(uint32_t parentClassId, uint32_t childClassId)
{
    if (parentClassId == childClassId)
        return true;

    lock_guard<mutex> lock(parentIds().mtx);

    return recursiveIsParentOf(parentClassId, childClassId);
}
