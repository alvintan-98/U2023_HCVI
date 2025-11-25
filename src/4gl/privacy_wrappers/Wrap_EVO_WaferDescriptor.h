#pragma once
#include "BaseObject.h"
#include "WaferDescriptor.hxx"

namespace stgcore { namespace PrivacyWrappers {

    template <>
    class Access<::EVO_WaferDescriptor> : public BaseObjectCaster<::EVO_WaferDescriptor>
    {
    public:
        using BaseObjectCaster::BaseObjectCaster;
        using BaseObjectCaster::type;
        using BaseObjectCaster::operator=;
        using BaseObjectCaster::operator==;
        using BaseObjectCaster::operator!=;
        using BaseObjectCaster::operator->;

        Expr*            GetDiamterExpr();
        Expr*            GetDieXExpr();
        Expr*            GetDieYExpr();
        ev_wfr_Direction IncreasingXDirection() const;
        void             IncreasingXDirection(ev_wfr_Direction);
        ev_wfr_Direction IncreasingYDirection() const;
        void             IncreasingYDirection(ev_wfr_Direction);
        unsigned int     NumberOfDie() const;
        void             NumberOfDie(unsigned int);
        ev_wfr_Direction Orientation() const;
        void             Orientation(ev_wfr_Direction oo);
        int              XCoord1stDie() const;
        void             XCoord1stDie(int);
        int              XPosition1stDie() const;
        void             XPosition1stDie(int);
        int              YCoord1stDie() const;
        void             YCoord1stDie(int);
        int              YPosition1stDie() const;
        void             YPosition1stDie(int);
    };

    extern template class Access<::EVO_WaferDescriptor>;
    extern template class BaseObjectCaster<::EVO_WaferDescriptor>;
}}
