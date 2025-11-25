#include "Wrap_EVO_Calibration.h"

namespace stgcore { namespace PrivacyWrappers {

    int Access<EVO_Calibration>::GetCalID()
    {
        return ptr()->::EVO_Calibration::GetCalID();
    }

    const char* Access<EVO_Calibration>::GetFileName() const
    {
        return ptr()->::EVO_Calibration::GetFileName();
    }

    int Access<EVO_Calibration>::GetLocalCalID() const
    {
        return ptr()->::EVO_Calibration::GetLocalCalID();
    }

    bool Access<EVO_Calibration>::IsaComposite() const
    {
        return ptr()->::EVO_Calibration::IsaComposite();
    }

    bool Access<EVO_Calibration>::IsaStandardCal(bool checkID) const
    {
        return ptr()->::EVO_Calibration::IsaStandardCal(checkID);
    }

    template class Access<::EVO_Calibration>;
    template class BaseObjectCaster<::EVO_Calibration>;
}}
