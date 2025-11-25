#pragma once
#include "BaseObject.h"
#include "EVO_ExternalRef.hxx"

namespace stgcore { namespace PrivacyWrappers {

    template <>
    class Access<::EVO_ExternalRef> : public BaseObjectCaster<::EVO_ExternalRef>
    {
    public:
        using BaseObjectCaster::BaseObjectCaster;
        using BaseObjectCaster::type;
        using BaseObjectCaster::operator=;
        using BaseObjectCaster::operator==;
        using BaseObjectCaster::operator!=;
        using BaseObjectCaster::operator->;

        void                             DeleteAllObjects();
        EVO_ExternalRef::ExternalRefType get_external_type_val() const;
        BaseSymbol*                      get_object_list(int the_index);
        int                              total_files() const;
    };

    extern template class Access<::EVO_ExternalRef>;
    extern template class BaseObjectCaster<::EVO_ExternalRef>;
}}
