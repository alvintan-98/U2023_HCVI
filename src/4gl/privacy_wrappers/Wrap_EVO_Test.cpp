#include "Wrap_EVO_Test.h"
#include "include/Breakpoint.h"
#include "IsDisplayAccessAllowed.h"

namespace stgcore { namespace PrivacyWrappers {

    BaseSymbol* Access<EVO_Test>::GetFullyVisibleBasePtr()
    {
        return IsDisplayAccessAllowed() ? GetBasePointer() : NULL;
    }

    // bool Access<EVO_Test>::AddNewBreakpoint(const char* bname)
    // {
    //    if (IsDisplayAccessAllowed())
    //         return ptr()->::EVO_Test::AddNewBreakpoint(bname);
    //     else
    //         return false;
    // }

    Expr* Access<EVO_Test>::AllocPort(int which, bool makeAllLocal)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::EVO_Test::AllocPort(which, makeAllLocal);
        else
            return NULL;
    }

    Expr* Access<EVO_Test>::AllocPortAction(int which, bool makeAllLocal)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::EVO_Test::AllocPortAction(which, makeAllLocal);
        else
            return NULL;
    }

    // Expr* Access<EVO_Test>::ChangeGlobalResultExpr(const char* arg1)
    // {
    //    if (IsDisplayAccessAllowed())
    //         return ptr()->::EVO_Test::ChangeGlobalResultExpr(arg1);
    //     else
    //         return NULL;
    // }

    void Access<EVO_Test>::ClearPortActionPtr(int which)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::EVO_Test::ClearPortActionPtr(which);
    }

    void Access<EVO_Test>::ClearPortPtr(int which)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::EVO_Test::ClearPortPtr(which);
    }

    // EVO_Test* Access<EVO_Test>::Clone()
    // {
    //    if (IsDisplayAccessAllowed())
    //         return ptr()->::EVO_Test::Clone();
    //     else
    //         return NULL;
    // }

    boolean Access<EVO_Test>::DelSetupObject(evt_object_type arg1, int which)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::EVO_Test::DelSetupObject(arg1, which);
        else
            return false;
    }

    int Access<EVO_Test>::ExecMasks(boolean section)
    {
        return ptr()->::EVO_Test::ExecMasks(section);
    }

    // int Access<EVO_Test>::GetBasePeriodCategoryIndex()
    // {
    //     return ptr()->::EVO_Test::GetBasePeriodCategoryIndex();
    // }

    // UTL_BreakpointList Access<EVO_Test>::GetBreakpointList()
    // {
    //    if (IsDisplayAccessAllowed())
    //         return ptr()->::EVO_Test::GetBreakpointList();
    //     else
    //         return UTL_BreakpointList();
    // }

    const char* Access<EVO_Test>::GetBreakpointState()
    {
        return ptr()->::EVO_Test::GetBreakpointState();
    }

    int Access<EVO_Test>::GetExitedPort(ev_SiteNumber arg1) const
    {
        return ptr()->::EVO_Test::GetExitedPort(arg1);
    }

    Expr* Access<EVO_Test>::GetGlobalResultExpr()
    {
        return ptr()->::EVO_Test::GetGlobalResultExpr();
    }

    // int Access<EVO_Test>::GetNumOfPortExprs()
    // {
    //    if (IsDisplayAccessAllowed())
    //         return ptr()->::EVO_Test::GetNumOfPortExprs();
    //     else
    //         return 0;
    // }

    int Access<EVO_Test>::GetNumOfSetupObjects(evt_object_type arg1)
    {
        return ptr()->::EVO_Test::GetNumOfSetupObjects(arg1);
    }

    Expr* Access<EVO_Test>::GetPortActionPtr(int which)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::EVO_Test::GetPortActionPtr(which);
        else
            return NULL;
    }

    Expr* Access<EVO_Test>::GetPortPtr(int which)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::EVO_Test::GetPortPtr(which);
        else
            return NULL;
    }

    int Access<EVO_Test>::GetPortStat(int port, ev_SiteNumber site)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::EVO_Test::GetPortStat(port, site);
        else
            return 0;
    }

    Expr* Access<EVO_Test>::GetResultPtr()
    {
        return ptr()->::EVO_Test::GetResultPtr();
    }

    BaseSymbol* Access<EVO_Test>::GetSetupObject(evt_object_type arg1, int which)
    {
        return ptr()->::EVO_Test::GetSetupObject(arg1, which);
    }

    const char* Access<EVO_Test>::GetSetupObjectName(evt_object_type arg1, int which)
    {
        return ptr()->::EVO_Test::GetSetupObjectName(arg1, which);
    }

    // const ev_type* Access<EVO_Test>::GetSetupObjectTypes(evt_object_type arg1) const
    // {
    //     return ptr()->::EVO_Test::GetSetupObjectTypes(arg1);
    // }

    // EVO_FlowNode* Access<EVO_Test>::GetTestGroupFlowNode() const
    // {
    //     return ptr()->::EVO_Test::GetTestGroupFlowNode();
    // }

    bool Access<EVO_Test>::GlobalResultIsValid() const
    {
        return ptr()->::EVO_Test::GlobalResultIsValid();
    }

    boolean Access<EVO_Test>::InsertSetupObject(evt_object_type otype, int which)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::EVO_Test::InsertSetupObject(otype, which);
        else
            return false;
    }

    bool Access<EVO_Test>::MoveDownSetupObject(evt_object_type arg1, int startIdx, int num)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::EVO_Test::MoveDownSetupObject(arg1, startIdx, num);
        else
            return false;
    }

    bool Access<EVO_Test>::MoveUpSetupObject(evt_object_type arg1, int startIdx, int num)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::EVO_Test::MoveUpSetupObject(arg1, startIdx, num);
        else
            return false;
    }

    // int Access<EVO_Test>::PortLargestDefined()
    // {
    //     return ptr()->::EVO_Test::PortLargestDefined();
    // }

    boolean Access<EVO_Test>::PutSetupObject(evt_object_type arg1, const char* name, ev_type arg3, int which)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::EVO_Test::PutSetupObject(arg1, name, arg3, which);
        else
            return false;
    }

    // bool Access<EVO_Test>::SetBreakpointList(const UTL_BreakpointList& blist)
    // {
    //     if (IsDisplayAccessAllowed())
    //         return ptr()->::EVO_Test::SetBreakpointList(blist);
    //     else
    //         return false;
    // }

    boolean Access<EVO_Test>::SqueezeSetupObject(evt_object_type type, int which)
    {
        return ptr()->::EVO_Test::SqueezeSetupObject(type, which);
    }

    // bool Access<EVO_Test>::UsesGlobalResult() const
    // {
    //     return ptr()->::EVO_Test::UsesGlobalResult();
    // }

    template class Access<::EVO_Test>;
    template class BaseObjectCaster<::EVO_Test>;
}}
