#pragma once
#include "BaseObject.h"
#include "UTL_LimitTable.h"

namespace stgcore { namespace PrivacyWrappers {

    template <>
    class Access<::UTL_LimitStruct> : public BaseObjectCaster<::UTL_LimitStruct>
    {
    public:
        using BaseObjectCaster::BaseObjectCaster;
        using BaseObjectCaster::type;
        using BaseObjectCaster::operator=;
        using BaseObjectCaster::operator==;
        using BaseObjectCaster::operator!=;
        using BaseObjectCaster::operator->;

        stgcore::Privacy             GetDerivedPrivacy() const;
        std::vector<const char*>     GetDerivedPrivacyTrail() const;
        const Access<UTL_LimitTable> GetParent() const;
        bool                         GetSamplingEnable() const;
        int                          GetSamplingInterval() const;
        int                          GetSamplingStartAfter() const;
        bool                         GetSkipping() const;
        int                          GetTestNumber() const;
        stgcore::Privacy             GetUserPrivacy() const;
        void                         SetSamplingEnable(bool enable, int grp = -1, int row = -1);
        void                         SetSamplingInterval(int num, int grp = -1, int row = -1);
        void                         SetSamplingStartAfter(int num, int grp = -1, int row = -1);
        void                         SetSkipping(bool enable);
        void                         SetUserPrivacy(stgcore::Privacy privacy);
        
        bool IsDisplayAccessAllowed() const;
    };

    extern template class Access<::UTL_LimitStruct>;
    extern template class BaseObjectCaster<::UTL_LimitStruct>;
}}
