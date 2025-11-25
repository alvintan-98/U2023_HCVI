#include "Wrap_UTL_LimitStruct.h"
#include "Wrap_UTL_LimitTable.h"
#include "IsDisplayAccessAllowed.h"

namespace stgcore { namespace PrivacyWrappers {

    bool Access<UTL_LimitStruct>::IsDisplayAccessAllowed() const
    {
        return stgcore::PrivacyWrappers::IsDisplayAccessAllowed(GetDerivedPrivacy());
    }

    stgcore::Privacy Access<UTL_LimitStruct>::GetDerivedPrivacy() const
    {
        return ptr()->::UTL_LimitStruct::GetDerivedPrivacy();
    }

    std::vector<const char*> Access<UTL_LimitStruct>::GetDerivedPrivacyTrail() const
    {
        return ptr()->::UTL_LimitStruct::GetDerivedPrivacyTrail();
    }

    const Access<UTL_LimitTable> Access<UTL_LimitStruct>::GetParent() const
    {
        return ptr()->::UTL_LimitStruct::GetParent();
    }

    bool Access<UTL_LimitStruct>::GetSamplingEnable() const
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_LimitStruct::GetSamplingEnable();
        return false;
    }

    int Access<UTL_LimitStruct>::GetSamplingInterval() const
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_LimitStruct::GetSamplingInterval();
        return 1;
    }

    int Access<UTL_LimitStruct>::GetSamplingStartAfter() const
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_LimitStruct::GetSamplingStartAfter();
        return 0;
    }

    bool Access<UTL_LimitStruct>::GetSkipping() const
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_LimitStruct::GetSkipping();
        return false;
    }

    int Access<UTL_LimitStruct>::GetTestNumber() const
    {
        return ptr()->::UTL_LimitStruct::GetTestNumber();
    }

    stgcore::Privacy Access<UTL_LimitStruct>::GetUserPrivacy() const
    {
        return ptr()->::UTL_LimitStruct::GetUserPrivacy();
    }

    void Access<UTL_LimitStruct>::SetSamplingEnable(bool enable, int grp, int row)
    {
        if (IsDisplayAccessAllowed())
            ptr()->::UTL_LimitStruct::SetSamplingEnable(enable, grp, row);
    }

    void Access<UTL_LimitStruct>::SetSamplingInterval(int num, int grp, int row)
    {
        if (IsDisplayAccessAllowed())
            ptr()->::UTL_LimitStruct::SetSamplingInterval(num, grp, row);
    }

    void Access<UTL_LimitStruct>::SetSamplingStartAfter(int num, int grp, int row)
    {
        if (IsDisplayAccessAllowed())
            ptr()->::UTL_LimitStruct::SetSamplingStartAfter(num, grp, row);
    }

    void Access<UTL_LimitStruct>::SetSkipping(bool enable)
    {
        if (IsDisplayAccessAllowed())
            ptr()->::UTL_LimitStruct::SetSkipping(enable);
    }

    void Access<UTL_LimitStruct>::SetUserPrivacy(stgcore::Privacy privacy)
    {
        return ptr()->::UTL_LimitStruct::SetUserPrivacy(privacy);
    }

    template class Access<::UTL_LimitStruct>;
    template class BaseObjectCaster<::UTL_LimitStruct>;
}}
