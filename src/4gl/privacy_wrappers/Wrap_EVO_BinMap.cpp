#include "Wrap_EVO_BinMap.h"

namespace stgcore { namespace PrivacyWrappers {

    void Access<EVO_BinMap>::AddHWBin(const EVO_Bin& Bin, int BinNum)
    {
        return ptr()->::EVO_BinMap::AddHWBin(Bin, BinNum);
    }

    int Access<EVO_BinMap>::GetHWBin(const EVO_Bin& Bin) const
    {
        return ptr()->::EVO_BinMap::GetHWBin(Bin);
    }

    template class Access<::EVO_BinMap>;
    template class BaseObjectCaster<::EVO_BinMap>;
}}
