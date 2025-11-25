#include "Wrap_Loadboard.h"

namespace stgcore { namespace PrivacyWrappers {

    int Access<Loadboard>::GetMaxSite() const
    {
        return ptr()->::Loadboard::GetMaxSite();
    }

    PackagePin* Access<Loadboard>::GetPin(int index, bool is_pgid)
    {
        return ptr()->::Loadboard::GetPin(index, is_pgid);
    }

    int Access<Loadboard>::NumOfPins() const
    {
        return ptr()->::Loadboard::NumOfPins();
    }

    void Access<Loadboard>::UpdateUnison()
    {
        return ptr()->::Loadboard::UpdateUnison();
    }

    template class Access<::Loadboard>;
    template class BaseObjectCaster<::Loadboard>;
}}
