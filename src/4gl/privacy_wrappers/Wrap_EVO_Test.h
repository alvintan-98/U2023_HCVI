#pragma once
#include "BaseObject.h"
#include "Test.hxx"

namespace stgcore { namespace PrivacyWrappers {

    template <>
    class Access<::EVO_Test> : public BaseObjectCaster<::EVO_Test>
    {
    public:
        using BaseObjectCaster::BaseObjectCaster;
        using BaseObjectCaster::type;
        using BaseObjectCaster::operator=;
        using BaseObjectCaster::operator==;
        using BaseObjectCaster::operator!=;
        using BaseObjectCaster::operator->;

        BaseSymbol*        GetFullyVisibleBasePtr();
//        bool               AddNewBreakpoint(const char* bname);
        Expr*              AllocPort(int which, bool makeAllLocal = true);
        Expr*              AllocPortAction(int which, bool makeAllLocal = true);
//        Expr*              ChangeGlobalResultExpr(const char*);
        void               ClearPortActionPtr(int which);
        void               ClearPortPtr(int which);
//        EVO_Test*          Clone();
        boolean            DelSetupObject(evt_object_type, int which);
        int                ExecMasks(boolean section = FALSE);
//        int                GetBasePeriodCategoryIndex();
//        UTL_BreakpointList GetBreakpointList();
        const char*        GetBreakpointState();
        int                GetExitedPort(ev_SiteNumber) const;
        Expr*              GetGlobalResultExpr();
//        int                GetNumOfPortExprs();
        int                GetNumOfSetupObjects(evt_object_type);
        Expr*              GetPortActionPtr(int which);
        Expr*              GetPortPtr(int which);
        int                GetPortStat(int port, ev_SiteNumber site = 1);
        Expr*              GetResultPtr();
        BaseSymbol*        GetSetupObject(evt_object_type, int which);
        const char*        GetSetupObjectName(evt_object_type, int which);
//        const ev_type*     GetSetupObjectTypes(evt_object_type) const;
//        EVO_FlowNode*      GetTestGroupFlowNode() const;
        bool               GlobalResultIsValid() const;
        boolean            InsertSetupObject(evt_object_type otype, int which);
        bool               MoveDownSetupObject(evt_object_type, int startIdx, int num);
        bool               MoveUpSetupObject(evt_object_type, int startIdx, int num);
//        int                PortLargestDefined();
        boolean            PutSetupObject(evt_object_type, const char* name, ev_type, int which);
//        bool               SetBreakpointList(const UTL_BreakpointList& blist);
        boolean            SqueezeSetupObject(evt_object_type type, int which);
//        bool               UsesGlobalResult() const;
    };

    extern template class Access<::EVO_Test>;
    extern template class BaseObjectCaster<::EVO_Test>;
}}
