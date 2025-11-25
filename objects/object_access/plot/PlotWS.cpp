#include <UTL_OA_Plot.h>
#include <UTL_TracerExtensions.h>
#include <utl_PlotWSSerialize.h>
#include "4gl/privacy_wrappers/IsDisplayAccessAllowed.h"

using namespace stgcore;
typedef utl_BasePlotHolder PTR_TYPE;
const static UTL::OBJECT_TYPE TYPE = UTL::OBJ_PLOTWS;

version_type & CurrentPlotVersion()
{
    static version_type data = 0;
    return data;
}

utl_BasePlotHolder::finder_map_type & 
utl_BasePlotHolder::FinderWorkspaces()
{
    static utl_BasePlotHolder::finder_map_type * plots = new utl_BasePlotHolder::finder_map_type();
    return *plots;
}
unsigned int & 
utl_BasePlotHolder::StaticHandleInt()
{
    static unsigned int _index = 0;
    return _index;
}

std::set<int> & 
utl_BasePlotHolder::ActiveHandles()
{
    static std::set<int> * _set = new std::set<int>();
    return *_set;
}

utl_BasePlotHolder::all_map_type & 
utl_BasePlotHolder::AllWorkspaces()
{
    static utl_BasePlotHolder::all_map_type * _map = new utl_BasePlotHolder::all_map_type();
    return *_map;
}

int utl_BasePlotHolder::workspace_tab_handle = -1;
version_type utl_BasePlotHolder::workspace_tab_handle_version = 0;

namespace UTL
{

    // Find an allocated PlotWorkspace in memory
    PlotWS PlotWS::
    Find(int WSHandle)
    { UTL_TRACE_OBJECTS_NONCONST();
        return PTR_TYPE::Find(WSHandle);
    }

    void PlotWS::
    ResetAllWorkspaces()
    { UTL_TRACE_OBJECTS_NONCONST();
        PTR_TYPE::ResetAllWorkspaces();
    }

    PlotWS::
    PlotWS() : Object(TYPE, 0)
    { UTL_TRACE_OBJECTS_NONCONST();
        PTR_TYPE *ptr = PTR_TYPE::ObtainObj();
        HD = ptr -> GetHandle(TYPE);
    }

    PlotWS::
    PlotWS(const MagicVar & ot) : Object(TYPE, 0)
    { UTL_TRACE_OBJECTS_NONCONST();
        HD = utl_StdHdr(TYPE, static_cast<utl_BasicObj*>(NULL)).HD;
        const utl_ObjHdr &ohd = CommonGeneric::GetStdHdr(ot);
        utl_ObjHdr &hd = CommonGeneric::GetStdHdr(*this);
        hd.LO.MType = ohd.LO.MType;
    }

    PlotWS::
    PlotWS(int WSHandle) : Object(TYPE, 0)
    { UTL_TRACE_OBJECTS_NONCONST();
        PlotWS ot = PTR_TYPE::Find(WSHandle);
        const PTR_TYPE *optr = CommonGeneric::GetLOPtr<const PTR_TYPE>(ot);
        if (optr)
        {
            utl_ObjHdr &hd = CommonGeneric::GetStdHdr(*this);
            hd.HD = ot.HD;
            hd.LO.Ptr -> IncRefs();
        }
        else
            HD = utl_StdHdr(TYPE, static_cast<utl_BasicObj*>(NULL)).HD;
    }

    PlotWS::
    PlotWS(const PlotWS &ot) : Object(TYPE, 0)
    { UTL_TRACE_OBJECTS_NONCONST();
        const PTR_TYPE *optr = CommonGeneric::GetLOPtr<const PTR_TYPE>(ot);
        if (optr)
        {
            utl_ObjHdr &hd = CommonGeneric::GetStdHdr(*this);
            hd.HD = ot.HD;
            hd.LO.Ptr -> IncRefs();
        }
        else
            HD = utl_StdHdr(TYPE, static_cast<utl_BasicObj*>(NULL)).HD;
    }

    PlotWS::
    ~PlotWS()
    { UTL_TRACE_OBJECTS_NONCONST();
    }

    PlotWS &PlotWS::
    operator = (const PlotWS &ot)
    { UTL_TRACE_OBJECTS_NONCONST();
        utl_ObjHdr &hd = CommonGeneric::GetStdHdr(*this);
        const utl_ObjHdr &ohd = CommonGeneric::GetStdHdr(ot);

        if (hd.LO.Ptr == ohd.LO.Ptr)
            return *this;

        if (ohd.LO.Ptr)
        {
            const PTR_TYPE *optr = CommonGeneric::GetLOPtr<const PTR_TYPE>(ot);
            if (optr && optr->GetType() == TYPE)
            {
                PTR_TYPE *ptr = CommonGeneric::GetLOPtr<PTR_TYPE>(*this);
                if (ptr)
                    Clear();
                hd.HD = ot.HD;
                if (hd.LO.Ptr)
                    hd.LO.Ptr -> IncRefs();
            }
            else
                utl_SVReportError(UTL_ERR_TYPE_MISMATCH, "Assignment to PlotWS from non-PlotWS type");
        }
        else
            Clear();

        return *this;
    }

    PlotWS PlotWS::
    Copy() const
    { UTL_TRACE_OBJECTS_CONST();
        PlotWS retVal(UTL_VOID);
        if (!PrivacyWrappers::IsDisplayAccessAllowedInContext())
            return retVal;
        const PTR_TYPE *ptr = CommonGeneric::GetLOPtr<const PTR_TYPE>(*this);
        if (ptr)
        {
            retVal = PlotWS();
            PTR_TYPE *optr = CommonGeneric::GetLOPtr<PTR_TYPE>(retVal);
            if (optr)
            *optr = *ptr;
            else
                utl_SVReportError(UTL_ERR_INTERNAL, "Internal error in PlotWS::Copy");
        }
        else
            utl_SVReportError(UTL_ERR_INVALID_OBJECT, "Can not make a PlotWS copy of UTL_VOID");
        return retVal;
    }

    int PlotWS::
    GetWorkspaceHandle() const
    { UTL_TRACE_OBJECTS_CONST();
        const PTR_TYPE *ptr = CommonGeneric::GetLOPtr<const PTR_TYPE>(*this);
        if (ptr && PrivacyWrappers::IsDisplayAccessAllowedInContext())
            return ptr->GetWorkspaceHandle();

        return -1;
    }

    bool PlotWS::
    IsShownAsTab() const
    { UTL_TRACE_OBJECTS_CONST();
        const PTR_TYPE *ptr = CommonGeneric::GetLOPtr<const PTR_TYPE>(*this);
        if (ptr)
            return ptr->IsShownAsTab();

        return false;
    }

    bool PlotWS::
    IsLocked() const
    { UTL_TRACE_OBJECTS_CONST();
        const PTR_TYPE *ptr = CommonGeneric::GetLOPtr<const PTR_TYPE>(*this);
        if (ptr)
            return ptr->Locked();

        return false;
    }

    void PlotWS::
    ResetWorkspace(bool Lock)
    { UTL_TRACE_OBJECTS_NONCONST();
        if (!PrivacyWrappers::IsDisplayAccessAllowedInContext())
            return;
        PTR_TYPE *ptr = CommonGeneric::GetLOPtr<PTR_TYPE>(*this);
        if (ptr)
            ptr->ResetWorkspace(Lock);
        else
            UTL_ReportError(UTL_ERR_INVALID_OBJECT, "Attempt to modify UTL_VOID");
    }

    void PlotWS::
    ClearWorkspace()
    { UTL_TRACE_OBJECTS_NONCONST();
        if (!PrivacyWrappers::IsDisplayAccessAllowedInContext())
            return;
        PTR_TYPE *ptr = CommonGeneric::GetLOPtr<PTR_TYPE>(*this);
        if (ptr)
            ptr->ClearWorkspace();
        else
            UTL_ReportError(UTL_ERR_INVALID_OBJECT, "Attempt to modify UTL_VOID");
    }

    int PlotWS::
    AddPlot(const DataPlot &Plot)
    { UTL_TRACE_OBJECTS_NONCONST();
        if (!PrivacyWrappers::IsDisplayAccessAllowedInContext())
            return 0;
        PTR_TYPE *ptr = CommonGeneric::GetLOPtr<PTR_TYPE>(*this);
        if (ptr && Plot.Valid())
            return ptr->AddPlot(Plot);
        else if (!ptr)
            UTL_ReportError(UTL_ERR_INVALID_OBJECT, "Attempt to modify UTL_VOID");
        else
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid DataPlot parameter");

        return 0;
    }

    int PlotWS::
    AddPlot(const DataPlot &Plot, int GridIndex)
    { UTL_TRACE_OBJECTS_NONCONST();
        if (!PrivacyWrappers::IsDisplayAccessAllowedInContext())
            return 0;
        PTR_TYPE *ptr = CommonGeneric::GetLOPtr<PTR_TYPE>(*this);
        if (ptr && Plot.Valid())
            return ptr->AddPlot(Plot, GridIndex);
        else if (!ptr)
            UTL_ReportError(UTL_ERR_INVALID_OBJECT, "Attempt to modify UTL_VOID");
        else
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid DataPlot parameter");

        return 0;
    }

    int PlotWS::
    SetPlot(const DataPlot &Plot, int XP, int YP, int Width, int Height)
    { UTL_TRACE_OBJECTS_NONCONST();
        if (!PrivacyWrappers::IsDisplayAccessAllowedInContext())
            return 0;
        PTR_TYPE *ptr = CommonGeneric::GetLOPtr<PTR_TYPE>(*this);
        if (ptr && Plot.Valid())
            return ptr->SetPlot(Plot,XP,YP,Width,Height);
        else if (!ptr)
            UTL_ReportError(UTL_ERR_INVALID_OBJECT, "Attempt to modify UTL_VOID");
        else
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid DataPlot parameter");

        return 0;
    }

    int PlotWS::
    GetPlotIndex(int XP, int YP) const
    { UTL_TRACE_OBJECTS_CONST();
        const PTR_TYPE *ptr = CommonGeneric::GetLOPtr<const PTR_TYPE>(*this);
        if (ptr && PrivacyWrappers::IsDisplayAccessAllowedInContext())
            return ptr->GetPlotIndex(XP,YP);

        return 0;
    }

    void PlotWS::
    GetPlotAtLocation(int Index, int & XP, int & YP, int & Width, int & Height) const
    { UTL_TRACE_OBJECTS_CONST();
        if (!PrivacyWrappers::IsDisplayAccessAllowedInContext())
            return;
        const PTR_TYPE *ptr = CommonGeneric::GetLOPtr<const PTR_TYPE>(*this);
        if (ptr)
            ptr->GetPlotAtLocation(Index, XP, YP, Width, Height);
    }

    int PlotWS::
    GetNumPlots() const
    { UTL_TRACE_OBJECTS_CONST();
        const PTR_TYPE *ptr = CommonGeneric::GetLOPtr<const PTR_TYPE>(*this);
        if (ptr && PrivacyWrappers::IsDisplayAccessAllowedInContext())
            return ptr->GetNumPlots();

        return 0;
    }

    const DataPlot PlotWS::
    GetPlot(int Index) const
    { UTL_TRACE_OBJECTS_CONST();
        DataPlot ret(static_cast<DataPlot&>(UTL_VOID));

        const PTR_TYPE *ptr = CommonGeneric::GetLOPtr<const PTR_TYPE>(*this);
        if (ptr && PrivacyWrappers::IsDisplayAccessAllowedInContext())
            ptr->GetPlot(ret,Index);

        return ret;
    }

    void PlotWS::
    SetAsTab(const UTL::StringS & TabName)
    { UTL_TRACE_OBJECTS_NONCONST();
        if (!PrivacyWrappers::IsDisplayAccessAllowedInContext())
            return;
        PTR_TYPE *ptr = CommonGeneric::GetLOPtr<PTR_TYPE>(*this);
        if (ptr)
            ptr->SetAsTab(TabName);
        else
            UTL_ReportError(UTL_ERR_INVALID_OBJECT, "Invalid PlotWS");
    }

    void PlotWS::
    SelectWorkspaceTab()
    { UTL_TRACE_OBJECTS_NONCONST();
        if (!PrivacyWrappers::IsDisplayAccessAllowedInContext())
            return;
        PTR_TYPE *ptr = CommonGeneric::GetLOPtr<PTR_TYPE>(*this);
        if (ptr)
            ptr->SelectWorkspaceTab();
        else
            UTL_ReportError(UTL_ERR_INVALID_OBJECT, "Invalid PlotWS");
    }
}
