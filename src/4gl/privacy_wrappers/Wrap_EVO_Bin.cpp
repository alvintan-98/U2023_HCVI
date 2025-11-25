#include "Wrap_EVO_Bin.h"

namespace stgcore { namespace PrivacyWrappers {

    evb_bin_type Access<EVO_Bin>::GetBinType() const
    {
        return ptr()->::EVO_Bin::GetBinType();
    }

    int Access<EVO_Bin>::GetCount() const
    {
        return ptr()->::EVO_Bin::GetCount();
    }

    bool Access<EVO_Bin>::GetEditable() const
    {
        return ptr()->::EVO_Bin::GetEditable();
    }

    int Access<EVO_Bin>::GetHWBin() const
    {
        return ptr()->::EVO_Bin::GetHWBin();
    }

    int Access<EVO_Bin>::GetMaxCount() const
    {
        return ptr()->::EVO_Bin::GetMaxCount();
    }

    boolean Access<EVO_Bin>::GetOverFlow() const
    {
        return ptr()->::EVO_Bin::GetOverFlow();
    }

    int Access<EVO_Bin>::GetSoftBinNumber() const
    {
        return ptr()->::EVO_Bin::GetSoftBinNumber();
    }

    int Access<EVO_Bin>::GetXColorMapIndex() const
    {
        return ptr()->::EVO_Bin::GetXColorMapIndex();
    }

    void Access<EVO_Bin>::PutHWBin(int number)
    {
        return ptr()->::EVO_Bin::PutHWBin(number);
    }

    void Access<EVO_Bin>::PutMaxCount(int max)
    {
        return ptr()->::EVO_Bin::PutMaxCount(max);
    }

    void Access<EVO_Bin>::PutSoftBinNumber(int bin_num)
    {
        return ptr()->::EVO_Bin::PutSoftBinNumber(bin_num);
    }

    void Access<EVO_Bin>::PutXColorMapIndex(int index)
    {
        return ptr()->::EVO_Bin::PutXColorMapIndex(index);
    }

    void Access<EVO_Bin>::SetBinType(evb_bin_type type)
    {
        return ptr()->::EVO_Bin::SetBinType(type);
    }

    void Access<EVO_Bin>::SetOverFlow(boolean overflow)
    {
        return ptr()->::EVO_Bin::SetOverFlow(overflow);
    }

    template class Access<::EVO_Bin>;
    template class BaseObjectCaster<::EVO_Bin>;
}}
