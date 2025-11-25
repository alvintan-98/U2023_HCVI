#include "Wrap_EVO_SuspendState.h"

namespace stgcore { namespace PrivacyWrappers {

    BaseSymbol* Access<EVO_SuspendState>::GetSetupObj(int index) const
    {
        return ptr()->::EVO_SuspendState::GetSetupObj(index);
    }

    int Access<EVO_SuspendState>::NumSetupObj() const
    {
        return ptr()->::EVO_SuspendState::NumSetupObj();
    }

    boolean Access<EVO_SuspendState>::PutSetupObject(BaseSymbol* sym, int which)
    {
        return ptr()->::EVO_SuspendState::PutSetupObject(sym, which);
    }

    boolean Access<EVO_SuspendState>::RemoveSetupObj(int index)
    {
        return ptr()->::EVO_SuspendState::RemoveSetupObj(index);
    }

    int Access<EVO_SuspendState>::SqueezeSuspendObjs(int index)
    {
        return ptr()->::EVO_SuspendState::SqueezeSuspendObjs(index);
    }

    template class Access<::EVO_SuspendState>;
    template class BaseObjectCaster<::EVO_SuspendState>;
}}
