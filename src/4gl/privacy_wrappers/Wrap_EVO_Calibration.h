#pragma once
#include "BaseObject.h"
#include "Calibration.hxx"

namespace stgcore { namespace PrivacyWrappers {

    template <>
    class Access<::EVO_Calibration> : public BaseObjectCaster<::EVO_Calibration>
    {
    public:
        using BaseObjectCaster::BaseObjectCaster;
        using BaseObjectCaster::type;
        using BaseObjectCaster::operator=;
        using BaseObjectCaster::operator==;
        using BaseObjectCaster::operator!=;
        using BaseObjectCaster::operator->;

        int         GetCalID();
        const char* GetFileName() const;
        int         GetLocalCalID() const;
        bool        IsaComposite() const;
        bool        IsaStandardCal(bool checkID = true) const;
    };

    extern template class Access<::EVO_Calibration>;
    extern template class BaseObjectCaster<::EVO_Calibration>;
}}
