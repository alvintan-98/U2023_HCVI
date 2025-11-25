#include "Wrap_EVO_WaferDescriptor.h"

namespace stgcore { namespace PrivacyWrappers {

    Expr* Access<EVO_WaferDescriptor>::GetDiamterExpr()
    {
        return ptr()->::EVO_WaferDescriptor::GetDiamterExpr();
    }

    Expr* Access<EVO_WaferDescriptor>::GetDieXExpr()
    {
        return ptr()->::EVO_WaferDescriptor::GetDieXExpr();
    }

    Expr* Access<EVO_WaferDescriptor>::GetDieYExpr()
    {
        return ptr()->::EVO_WaferDescriptor::GetDieYExpr();
    }

    ev_wfr_Direction Access<EVO_WaferDescriptor>::IncreasingXDirection() const
    {
        return ptr()->::EVO_WaferDescriptor::IncreasingXDirection();
    }

    void Access<EVO_WaferDescriptor>::IncreasingXDirection(ev_wfr_Direction arg1)
    {
        return ptr()->::EVO_WaferDescriptor::IncreasingXDirection(arg1);
    }

    ev_wfr_Direction Access<EVO_WaferDescriptor>::IncreasingYDirection() const
    {
        return ptr()->::EVO_WaferDescriptor::IncreasingYDirection();
    }

    void Access<EVO_WaferDescriptor>::IncreasingYDirection(ev_wfr_Direction arg1)
    {
        return ptr()->::EVO_WaferDescriptor::IncreasingYDirection(arg1);
    }

    unsigned int Access<EVO_WaferDescriptor>::NumberOfDie() const
    {
        return ptr()->::EVO_WaferDescriptor::NumberOfDie();
    }

    void Access<EVO_WaferDescriptor>::NumberOfDie(unsigned int arg1)
    {
        return ptr()->::EVO_WaferDescriptor::NumberOfDie(arg1);
    }

    ev_wfr_Direction Access<EVO_WaferDescriptor>::Orientation() const
    {
        return ptr()->::EVO_WaferDescriptor::Orientation();
    }

    void Access<EVO_WaferDescriptor>::Orientation(ev_wfr_Direction oo)
    {
        return ptr()->::EVO_WaferDescriptor::Orientation(oo);
    }

    int Access<EVO_WaferDescriptor>::XCoord1stDie() const
    {
        return ptr()->::EVO_WaferDescriptor::XCoord1stDie();
    }

    void Access<EVO_WaferDescriptor>::XCoord1stDie(int arg1)
    {
        return ptr()->::EVO_WaferDescriptor::XCoord1stDie(arg1);
    }

    int Access<EVO_WaferDescriptor>::XPosition1stDie() const
    {
        return ptr()->::EVO_WaferDescriptor::XPosition1stDie();
    }

    void Access<EVO_WaferDescriptor>::XPosition1stDie(int arg1)
    {
        return ptr()->::EVO_WaferDescriptor::XPosition1stDie(arg1);
    }

    int Access<EVO_WaferDescriptor>::YCoord1stDie() const
    {
        return ptr()->::EVO_WaferDescriptor::YCoord1stDie();
    }

    void Access<EVO_WaferDescriptor>::YCoord1stDie(int arg1)
    {
        return ptr()->::EVO_WaferDescriptor::YCoord1stDie(arg1);
    }

    int Access<EVO_WaferDescriptor>::YPosition1stDie() const
    {
        return ptr()->::EVO_WaferDescriptor::YPosition1stDie();
    }

    void Access<EVO_WaferDescriptor>::YPosition1stDie(int arg1)
    {
        return ptr()->::EVO_WaferDescriptor::YPosition1stDie(arg1);
    }

    template class Access<::EVO_WaferDescriptor>;
    template class BaseObjectCaster<::EVO_WaferDescriptor>;
}}
