#include "rf_overlay_callback.h"
#include "cosmlib/thread_support/Mutex.h"
#include <map>

using namespace LTXC;
using namespace LTXC::RFSystem;

typedef int ILLKey;
typedef std::map<ILLKey, OverlayInsertionLossLookup *> ILLMap;
namespace
{
    Cosmos::Mutex _mu;
    ILLMap _lookup {};
}


OverlayInsertionLossLookup *OverlayInsertionLossLookup::getLookup(const int brickHwType)
{
    Cosmos::Mutex::Lock lock(_mu);

    ILLMap::const_iterator findResult(_lookup.find(brickHwType));
    if (findResult != _lookup.cend()) return findResult->second;

    return 0;
}

OverlayInsertionLossLookup::OverlayInsertionLossLookup(const int overHWType, const int brickHWType):
_brickHwType(brickHWType) , _overlayHwType(overHWType)
{
    Cosmos::Mutex::Lock lock(_mu);
    _lookup[brickHWType] = this;
}

OverlayInsertionLossLookup::~OverlayInsertionLossLookup() {};
