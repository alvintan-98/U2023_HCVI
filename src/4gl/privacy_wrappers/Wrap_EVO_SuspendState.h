#pragma once
#include "BaseObject.h"
#include "SuspendState.hxx"

namespace stgcore { namespace PrivacyWrappers {

    template <>
    class Access<::EVO_SuspendState> : public BaseObjectCaster<::EVO_SuspendState>
    {
    public:
        using BaseObjectCaster::BaseObjectCaster;
        using BaseObjectCaster::type;
        using BaseObjectCaster::operator=;
        using BaseObjectCaster::operator==;
        using BaseObjectCaster::operator!=;
        using BaseObjectCaster::operator->;

        BaseSymbol* GetSetupObj(int index) const;
        int         NumSetupObj() const;
        boolean     PutSetupObject(BaseSymbol* sym, int which);
        boolean     RemoveSetupObj(int index);
        int         SqueezeSuspendObjs(int index = 0);
    };

    extern template class Access<::EVO_SuspendState>;
    extern template class BaseObjectCaster<::EVO_SuspendState>;
}}
