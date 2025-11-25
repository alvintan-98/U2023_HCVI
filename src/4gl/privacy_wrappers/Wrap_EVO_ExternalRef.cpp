#include "Wrap_EVO_ExternalRef.h"

namespace stgcore { namespace PrivacyWrappers {

    void Access<EVO_ExternalRef>::DeleteAllObjects()
    {
        return ptr()->::EVO_ExternalRef::DeleteAllObjects();
    }

    EVO_ExternalRef::ExternalRefType Access<EVO_ExternalRef>::get_external_type_val() const
    {
        return ptr()->::EVO_ExternalRef::get_external_type_val();
    }

    BaseSymbol* Access<EVO_ExternalRef>::get_object_list(int the_index)
    {
        return ptr()->::EVO_ExternalRef::get_object_list(the_index);
    }

    int Access<EVO_ExternalRef>::total_files() const
    {
        return ptr()->::EVO_ExternalRef::total_files();
    }

    template class Access<::EVO_ExternalRef>;
    template class BaseObjectCaster<::EVO_ExternalRef>;
}}
