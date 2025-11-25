#include <UTL_OA_Plot.h>
#include <UTL_TracerExtensions.h>
#include <utl_PlotWS.h>
#include <utl_DataPlotSerialize.h>
#include "4gl/privacy_wrappers/IsDisplayAccessAllowed.h"

using namespace stgcore;
typedef utl_DataPlot PTR_TYPE;
const static UTL::OBJECT_TYPE TYPE = UTL::OBJ_DATAPLOT;



utl_DataPlot::finder_map_type & 
utl_DataPlot::FinderPlots()
{
    static utl_DataPlot::finder_map_type * plots = new utl_DataPlot::finder_map_type();
    return *plots;
}
utl_DataPlot::all_map_type & 
utl_DataPlot::AllPlots()
{
    static utl_DataPlot::all_map_type * _map = new utl_DataPlot::all_map_type();
    return *_map;
}

unsigned int & 
utl_DataPlot::StaticHandleInt()
{
    static unsigned int _index = 0;
    return _index;
}

std::set<int> & 
utl_DataPlot::ActiveHandles()
{
    static std::set<int> * _set = new std::set<int>();
    return *_set;
}

void utl_DataPlot::RemoveFromWorkspaces()
{
    std::set<int>::iterator it = workspaces.begin(), end = workspaces.end();
    for(; it != end;)
    {
        std::set<int>::iterator cur = it++;
        utl_BasePlotHolder * ws = utl_BasePlotHolder::GetWorkspacePtr(*cur);
        if (ws)
        {
            ws->RemovePlot(handle);
            workspaces.erase(cur);
        }
    }
}

void ClearFinderPlotData()
{
    {
        utl_DataPlot::finder_map_type & plots = utl_DataPlot::FinderPlots();
        utl_DataPlot::finder_map_type::iterator it = plots.begin(), end = plots.end();
        for(; it != end; ++it)
        {
            utl_StdHdr & hd = CommonGeneric::GetStdHdr(it->second);
            utl_DataPlot * ptr = static_cast<utl_DataPlot*>(hd.LO.Ptr);
            if (ptr)
                ptr->ClearData();
        }
    }
}

namespace UTL
{

    DataPlot::
    DataPlot() : Object(TYPE, 0)
    { UTL_TRACE_OBJECTS_NONCONST();
        PTR_TYPE *ptr = PTR_TYPE::ObtainObj();
        HD = ptr -> GetHandle(TYPE);
    }

    DataPlot::
    DataPlot(const MagicVar & ot) : Object(TYPE, 0)
    { UTL_TRACE_OBJECTS_NONCONST();
        HD = utl_StdHdr(TYPE, static_cast<utl_BasicObj*>(NULL)).HD;
        const utl_ObjHdr &ohd = CommonGeneric::GetStdHdr(ot);
        utl_ObjHdr &hd = CommonGeneric::GetStdHdr(*this);
        hd.LO.MType = ohd.LO.MType;
    }

    DataPlot::
    DataPlot(int PlotHandle) : Object(TYPE, 0)
    { UTL_TRACE_OBJECTS_NONCONST();
        DataPlot ot = PTR_TYPE::Find(PlotHandle);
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

    DataPlot::
    DataPlot(const StringS &Name) : Object(TYPE, 0)
    { UTL_TRACE_OBJECTS_NONCONST();
        PTR_TYPE *ptr = PTR_TYPE::ObtainObj(Name);
        HD = ptr -> GetHandle(TYPE);
    }

    DataPlot::
    DataPlot(const DataPlot &ot) : Object(TYPE, 0)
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

    DataPlot::
    ~DataPlot()
    { UTL_TRACE_OBJECTS_NONCONST();
    }

    DataPlot &DataPlot::
    operator = (const DataPlot &ot)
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
                utl_SVReportError(UTL_ERR_TYPE_MISMATCH, "Assignment to DataPlot from non-DataPlot type");
        }
        else
            Clear();

        return *this;
    }

    DataPlot DataPlot::
    Find(int PlotHandle)
    { UTL_TRACE_OBJECTS_NONCONST();
        return PTR_TYPE::Find(PlotHandle);
    }

    DataPlot DataPlot::
    Copy() const
    { UTL_TRACE_OBJECTS_CONST();
        DataPlot retVal(UTL_VOID);
        if (!PrivacyWrappers::IsDisplayAccessAllowedInContext())
            return retVal;
        const PTR_TYPE *ptr = CommonGeneric::GetLOPtr<const PTR_TYPE>(*this);
        if (ptr)
        {
            retVal = DataPlot();
            PTR_TYPE *optr = CommonGeneric::GetLOPtr<PTR_TYPE>(retVal);
            if (optr)
            *optr = *ptr;
            else
                utl_SVReportError(UTL_ERR_INTERNAL, "Internal error in DataPlot::Copy");
        }
        else
            utl_SVReportError(UTL_ERR_INVALID_OBJECT, "Can not make a DataPlot copy of UTL_VOID");
        return retVal;
    }

    int DataPlot::
    GetPlotHandle() const
    { UTL_TRACE_OBJECTS_CONST();
        const PTR_TYPE *ptr = CommonGeneric::GetLOPtr<const PTR_TYPE>(*this);
        if (ptr && PrivacyWrappers::IsDisplayAccessAllowedInContext())
            return ptr->GetPlotHandle();

        return -1;
    }

    bool DataPlot::
    IsInFinder() const
    { UTL_TRACE_OBJECTS_CONST();
        if (!PrivacyWrappers::IsDisplayAccessAllowedInContext())
            return false;
        const PTR_TYPE *ptr = CommonGeneric::GetLOPtr<const PTR_TYPE>(*this);
        if (ptr)
            return ptr->ShowInFinder();

        return false;
    }

    void DataPlot::
    SetView(PLOT_VIEW_TYPE View)
    { UTL_TRACE_OBJECTS_NONCONST();
        if (!PrivacyWrappers::IsDisplayAccessAllowedInContext())
            return;
        PTR_TYPE *ptr = CommonGeneric::GetLOPtr<PTR_TYPE>(*this);
        if (ptr)
            return ptr->SetView(View);
        else
            UTL_ReportError(UTL_ERR_INVALID_OBJECT, "Attempt to modify UTL_VOID");
    }

    PLOT_VIEW_TYPE DataPlot::
    GetView() const
    { UTL_TRACE_OBJECTS_CONST();
        const PTR_TYPE *ptr = CommonGeneric::GetLOPtr<const PTR_TYPE>(*this);
        if (ptr && PrivacyWrappers::IsDisplayAccessAllowedInContext())
            return ptr->GetView();

        return PLOT_VIEW_TYPE();
    }

    void DataPlot::
    SetName(const StringS &Name)
    { UTL_TRACE_OBJECTS_NONCONST();
        if (!PrivacyWrappers::IsDisplayAccessAllowedInContext())
            return;
        PTR_TYPE *ptr = CommonGeneric::GetLOPtr<PTR_TYPE>(*this);
        if (ptr)
            return ptr->SetName(Name);
        else
            UTL_ReportError(UTL_ERR_INVALID_OBJECT, "Attempt to modify UTL_VOID");
    }

    const StringS DataPlot::
    GetName() const
    { UTL_TRACE_OBJECTS_CONST();
        const PTR_TYPE *ptr = CommonGeneric::GetLOPtr<const PTR_TYPE>(*this);
        if (ptr && PrivacyWrappers::IsDisplayAccessAllowedInContext())
            return ptr->GetName();

        return "";
    }

    void DataPlot::
    ConfigurePlot(const PlotConfig &Config)
    { UTL_TRACE_OBJECTS_NONCONST();
        if (!PrivacyWrappers::IsDisplayAccessAllowedInContext())
            return;
        PTR_TYPE *ptr = CommonGeneric::GetLOPtr<PTR_TYPE>(*this);
        if (ptr)
            return ptr->ConfigurePlot(Config);
        else
            UTL_ReportError(UTL_ERR_INVALID_OBJECT, "Attempt to modify UTL_VOID");
    }

    const PlotConfig DataPlot::
    GetPlotConfig()
    { UTL_TRACE_OBJECTS_NONCONST();
        const PTR_TYPE *ptr = CommonGeneric::GetLOPtr<const PTR_TYPE>(*this);
        if (ptr && PrivacyWrappers::IsDisplayAccessAllowedInContext())
            return ptr->GetPlotConfig();

        return PlotConfig("","",DEFAULT_BASIC_TYPE);
    }

    void DataPlot::
    ConfigureAxis(PLOT_AXIS Axis, int Which, const PlotAxisConfig &Conf)
    { UTL_TRACE_OBJECTS_NONCONST();
        if (!PrivacyWrappers::IsDisplayAccessAllowedInContext())
            return;
        PTR_TYPE *ptr = CommonGeneric::GetLOPtr<PTR_TYPE>(*this);
        if (ptr)
            return ptr->ConfigureAxis(Axis, Which, Conf);
        else
            UTL_ReportError(UTL_ERR_INVALID_OBJECT, "Attempt to modify UTL_VOID");
    }

    const PlotAxisConfig DataPlot::
    GetAxisConfig(PLOT_AXIS Axis, int Which) const
    { UTL_TRACE_OBJECTS_CONST();
        const PTR_TYPE *ptr = CommonGeneric::GetLOPtr<const PTR_TYPE>(*this);
        if (ptr && PrivacyWrappers::IsDisplayAccessAllowedInContext())
            return ptr->GetAxisConfig(Axis, Which);

        return PlotAxisConfig(PLOT_SCALE_ON_FIRST,"","",0.0);

    }

    void DataPlot::
    ResetPlot()
    { UTL_TRACE_OBJECTS_NONCONST();
        if (!PrivacyWrappers::IsDisplayAccessAllowedInContext())
            return;
        PTR_TYPE *ptr = CommonGeneric::GetLOPtr<PTR_TYPE>(*this);
        if (ptr)
            return ptr->ResetPlot();
        else
            UTL_ReportError(UTL_ERR_INVALID_OBJECT, "Attempt to modify UTL_VOID");
    }

    void DataPlot::
    ClearPlot()
    { UTL_TRACE_OBJECTS_NONCONST();
        if (!PrivacyWrappers::IsDisplayAccessAllowedInContext())
            return;
        PTR_TYPE *ptr = CommonGeneric::GetLOPtr<PTR_TYPE>(*this);
        if (ptr)
            return ptr->ClearPlot();
        else
            UTL_ReportError(UTL_ERR_INVALID_OBJECT, "Attempt to modify UTL_VOID");
    }

    int DataPlot::
    GetNumData() const
    { UTL_TRACE_OBJECTS_CONST();
        const PTR_TYPE *ptr = CommonGeneric::GetLOPtr<const PTR_TYPE>(*this);
        if (ptr && PrivacyWrappers::IsDisplayAccessAllowedInContext())
            return ptr->GetNumData();

        return 0;
    }

    const StringS DataPlot::
    GetDataName(int Index) const
    { UTL_TRACE_OBJECTS_CONST();
        const PTR_TYPE *ptr = CommonGeneric::GetLOPtr<const PTR_TYPE>(*this);
        if (ptr)
            return ptr->GetDataName(Index);

        return "";
    }

    int DataPlot::
    GetDataIndex(const StringS &DataName) const
    { UTL_TRACE_OBJECTS_CONST();
        const PTR_TYPE *ptr = CommonGeneric::GetLOPtr<const PTR_TYPE>(*this);
        if (ptr && PrivacyWrappers::IsDisplayAccessAllowedInContext())
            return ptr->GetDataIndex(DataName);

        return 0;
    }

    bool DataPlot::
    ConfigureData(const StringS &DataName, const PlotDataConfig &Config)
    { UTL_TRACE_OBJECTS_NONCONST();
        if (!PrivacyWrappers::IsDisplayAccessAllowedInContext())
            return false;
        PTR_TYPE *ptr = CommonGeneric::GetLOPtr<PTR_TYPE>(*this);
        if (ptr)
            return ptr->ConfigureData(DataName, Config);
        else
            UTL_ReportError(UTL_ERR_INVALID_OBJECT, "Attempt to modify UTL_VOID");

        return false;
    }

    PlotDataConfig DataPlot::
    GetDataConfig(const StringS &DataName)
    { UTL_TRACE_OBJECTS_NONCONST();
        const PTR_TYPE *ptr = CommonGeneric::GetLOPtr<const PTR_TYPE>(*this);
        if (ptr && PrivacyWrappers::IsDisplayAccessAllowedInContext())
            return ptr->GetDataConfig(DataName);

        return PlotDataConfig(DEFAULT_PLOT_TYPE,0,0,0,0,0);
    }

    bool DataPlot::
    SetData(const StringS &DataName, const BasicVar &Value)
    { UTL_TRACE_OBJECTS_NONCONST();
        if (!PrivacyWrappers::IsDisplayAccessAllowedInContext())
            return false;
        PTR_TYPE *ptr = CommonGeneric::GetLOPtr<PTR_TYPE>(*this);
        if (ptr)
            return ptr->SetData(DataName, Value);
        else
            UTL_ReportError(UTL_ERR_INVALID_OBJECT, "Attempt to modify UTL_VOID");

        return false;
    }

    bool DataPlot::
    SetData(int Index, const BasicVar &Value)
    { UTL_TRACE_OBJECTS_NONCONST();
        if (!PrivacyWrappers::IsDisplayAccessAllowedInContext())
            return false;
        PTR_TYPE *ptr = CommonGeneric::GetLOPtr<PTR_TYPE>(*this);
        if (ptr)
            return ptr->SetData(Index,Value);
        else
            UTL_ReportError(UTL_ERR_INVALID_OBJECT, "Attempt to modify UTL_VOID");

        return false;
    }

    const BasicVar DataPlot::
    GetData(const StringS &DataName) const
    { UTL_TRACE_OBJECTS_CONST();
        const PTR_TYPE *ptr = CommonGeneric::GetLOPtr<const PTR_TYPE>(*this);
        if (ptr && PrivacyWrappers::IsDisplayAccessAllowedInContext())
            return ptr->GetData(DataName);

        return UTL_VOID;
    }

    const BasicVar DataPlot::
    GetData(int Index) const
    { UTL_TRACE_OBJECTS_CONST();
        const PTR_TYPE *ptr = CommonGeneric::GetLOPtr<const PTR_TYPE>(*this);
        if (ptr && PrivacyWrappers::IsDisplayAccessAllowedInContext())
            return ptr->GetData(Index);

        return UTL_VOID;
    }

    bool DataPlot::
    RemoveData(const StringS &DataName, bool RemoveConfig)
    { UTL_TRACE_OBJECTS_NONCONST();
        if (!PrivacyWrappers::IsDisplayAccessAllowedInContext())
            return false;
        PTR_TYPE *ptr = CommonGeneric::GetLOPtr<PTR_TYPE>(*this);
        if (ptr)
            return ptr->RemoveData(DataName,RemoveConfig);
        else
            UTL_ReportError(UTL_ERR_INVALID_OBJECT, "Attempt to modify UTL_VOID");

        return false;
    }

    bool DataPlot::
    RemoveData(int Index, bool RemoveConfig)
    { UTL_TRACE_OBJECTS_NONCONST();
        if (!PrivacyWrappers::IsDisplayAccessAllowedInContext())
            return false;
        PTR_TYPE *ptr = CommonGeneric::GetLOPtr<PTR_TYPE>(*this);
        if (ptr)
            return ptr->RemoveData(Index,RemoveConfig);
        else
            UTL_ReportError(UTL_ERR_INVALID_OBJECT, "Attempt to modify UTL_VOID");

        return false;
    }

    void DataPlot::
    AddToFinder(const StringS &GroupName)
    { UTL_TRACE_OBJECTS_NONCONST();
        if (!PrivacyWrappers::IsDisplayAccessAllowedInContext())
            return;
        PTR_TYPE *ptr = CommonGeneric::GetLOPtr<PTR_TYPE>(*this);
        if (ptr)
            ptr->AddToFinder(GroupName);
        else
            UTL_ReportError(UTL_ERR_INVALID_OBJECT, "Attempt to modify UTL_VOID");
    }
}
