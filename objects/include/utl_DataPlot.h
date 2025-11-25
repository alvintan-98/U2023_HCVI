#pragma once

#include <boost/ref.hpp>
#include <boost/shared_ptr.hpp>
#include <boost/make_shared.hpp>
#include <map>
#include <set>
#include <assert.h>

#include "templates/VarCommonGeneric.h"

#include "BaseObjSupport.h"

typedef __uint64_t version_type;

class utl_DataPlotSerializeData;

version_type & CurrentPlotVersion();

void ClearFinderPlotData();

class utl_DataPlot : public utl_BasicObj
{
public:

    struct Point
    {
        int x, y;

        template<class Archive>
        void serialize(Archive & ar, const unsigned int version)
        {
            ar & x;
            ar & y;
        }
    };
    
    struct Rectangle
    {
        Point p1,p2;
    
        bool intersects(const Rectangle & rect) const
        {
            return (p1.x < rect.p2.x && p2.x > rect.p1.x &&
                    p1.y < rect.p2.y && p2.y > rect.p1.y);
        }
    
        bool intersects(const Point & point) const
        {
            return (p1.x <= point.x &&
                    p2.x >= point.x &&
                    p1.y <= point.y &&
                    p2.y >= point.y);
        }

        template<class Archive>
        void serialize(Archive & ar, const unsigned int version)
        {
            ar & p1;
            ar & p2;
        }
    };

    typedef std::map<int, UTL::DataPlot> finder_map_type;
private:
    friend class utl_DataPlotSerializeData;

    typedef std::pair<UTL::PLOT_AXIS, int> pair_type;

    struct map_sort
    {
        bool operator()(const pair_type & p1, const pair_type & p2) const
        {
            if (p1.first == p2.first)
                return p1.second < p2.second;
            return p1.first < p2.first;
        }
    };

    typedef std::map<pair_type, UTL::PlotAxisConfig, map_sort> axis_map_type;

    typedef std::map<int,UTL::DataPlot> instance_map_type;
    typedef std::map<int,utl_DataPlot*> all_map_type;

    typedef std::map<std::string,int> name_map_type;
public:
    const static UTL::OBJECT_TYPE TYPE = UTL::OBJ_DATAPLOT;
    utl_DataPlot(int Handle) :
        utl_BasicObj(TYPE),
        _version(++CurrentPlotVersion()),
        handle(Handle),
        view(UTL::PLOT_DEFAULT_VIEW),
        name(UTL::UTL_VOID),
        group(),
        empty(true),
        showInFinder(false),
        workspaces()
    {
        AllPlots().insert(all_map_type::value_type(handle,this));
    }
    virtual ~utl_DataPlot()
    {
        if (handle >= 0)
        {
            ActiveHandles().erase(handle);
            AllPlots().erase(handle);
        }
        handle = -1;
    }

    virtual const UTL::StringS GetText() const { return ""; }
    virtual void Print() const {}

    virtual void CopyContent(const utl_BasicObj &ot)
    {
        if ( ot.GetType() == TYPE )
        {
            utl_DataPlot *ptr = ((utl_DataPlot *)&ot);
            *this = *ptr;
        }
    }
    utl_DataPlot &operator = (const utl_DataPlot &ot)
    {
        this->empty     = ot.empty;
        this->view      = ot.view;
        this->name      = ot.name;
        this->group     = ot.group;
        this->config    = ot.config;

        this->config.Title = "";
    
        this->axis_config   = ot.axis_config;
        this->name_map      = ot.name_map;
        this->data_vector   = ot.data_vector;

        UpdateVersion();
    
        return *this;
    }
    static utl_DataPlot *ObtainObj(int handle = NextHandle())
    {
        return new utl_DataPlot(handle);
    }
    static utl_DataPlot *ObtainObj(const UTL::StringS & Name)
    {
        utl_DataPlot * rptr = new utl_DataPlot(NextHandle());
        rptr->SetName(Name);
        return rptr;
    }
    virtual void Reclaim()
    {
        delete this;
    }
    UTL::hdr_handle SmartCopy(utl_DataPlot *&ptr)
    {
        ptr = ObtainObj();
        *ptr = *this;
        DecRefs();
        return ptr -> GetHandle(TYPE);
    }

    // Methods

    int GetPlotHandle() const
    {
        return handle;
    }
    bool IsEmpty() const
    {
        return empty;
    }

    void SetView(UTL::PLOT_VIEW_TYPE View)
    {
        view = View;
        UpdateVersion();
    }

    UTL::PLOT_VIEW_TYPE GetView() const
    {
        return view;
    }

    void SetName(const UTL::StringS & Name)
    {
        name = Name;
        UpdateVersion();
    }

    UTL::StringS GetName() const
    {
        if (name.Valid())
            return name;
        return "";
    }

    void ConfigurePlot(const UTL::PlotConfig & Config)
    {
        config = Config;
        empty = false;
        UpdateVersion();
    }

    UTL::PlotConfig GetPlotConfig() const
    {
        return config;
    }

    void ConfigureAxis(UTL::PLOT_AXIS Axis, int Which, const UTL::PlotAxisConfig & Conf)
    {
        if (Which < 0)
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Expected Which parameter to be greater than or equal to 0");
            return;
        }
        if (Axis != UTL::X_PLOT_AXIS && Axis != UTL::Y_PLOT_AXIS && Axis != UTL::Z_PLOT_AXIS)
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid axis parameter");
            return;
        }

        pair_type key(Axis,Which);

        axis_map_type::iterator lb = axis_config.lower_bound(key);
        
        if (lb == axis_config.end() || axis_config.key_comp()(key, lb->first))
        {
            axis_config.insert(lb,axis_map_type::value_type(key,Conf));
            UpdateVersion();
        }
        else
        {
            UpdateVersion();
            lb->second = Conf;
        }
        empty = false;
    }

    UTL::PlotAxisConfig GetAxisConfig(UTL::PLOT_AXIS Axis, int Which) const
    {
        static UTL::PlotAxisConfig _invalid;

        pair_type key(Axis,Which);

        axis_map_type::const_iterator lb = axis_config.lower_bound(key);
        
        if (lb != axis_config.end() && !(axis_config.key_comp()(key, lb->first)))
            return lb->second;

        return _invalid;
    }

    void ResetPlot()
    {
        ClearPlot();
        axis_config.clear();
        config = UTL::PlotConfig();
        view = UTL::PLOT_DEFAULT_VIEW;
        name.Clear();
        SetShowInFinder(false);
        empty = true;
    }

    void ClearPlot()
    {
        data_vector.clear();
        name_map.clear();
        UpdateVersion();
    }

    int GetNumData() const
    {
        return data_vector.size();
    }

    UTL::StringS GetDataName(int Index) const
    {
        UTL::StringS ret(UTL::UTL_VOID);
        if (Index >= 0 && Index < data_vector.size())
            ret = data_vector[Index].name;
        else
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid index parameter");
        return ret;
    }

    int GetDataIndex(const UTL::StringS & DataName) const
    {
        std::string key = DataName.operator const char*();
        if (!key.empty())
        {
            name_map_type::const_iterator lb = name_map.lower_bound(key);
    
            if (lb != name_map.end() && !(name_map.key_comp()(key, lb->first)))
                return lb->second;
        }
        return -1;
    }

    bool ConfigureData(const UTL::StringS & DataName, const UTL::PlotDataConfig & Config)
    {
        std::string key = DataName.operator const char*();
        if (!key.empty())
        {
            name_map_type::iterator lb = name_map.lower_bound(key);
    
            // Does not exist in map
            if (lb == name_map.end() || name_map.key_comp()(key, lb->first))
            {
                int index = data_vector.size();
                DataStruct data = { index, DataName, Config, UTL::UTL_VOID, true };
                data_vector.push_back(data);
                name_map.insert(lb, name_map_type::value_type(key,index));
                empty = false;
                UpdateVersion();
                return true;
            }
            else
            {
                int index = lb->second;
                if (index >= 0 && index < data_vector.size())
                {
                    data_vector[index].config = Config;
                    empty = false;
                    UpdateVersion();
                    return true;
                }
                
            }
        }
        return false;
    }

    // Used internally by the serializer
    bool ConfigureData(int index, const UTL::PlotDataConfig & Config)
    {
        if (index >= 0 && index < data_vector.size())
        {
            data_vector[index].config = Config;
            UpdateVersion();
            return true;
        }
        return false;
    }

    UTL::PlotDataConfig GetDataConfig(const UTL::StringS & DataName) const
    {
        std::string key = DataName.operator const char*();
        name_map_type::const_iterator it = name_map.find(key);
        if (it != name_map.end())
        {
            int Index = it->second;
            if (Index >= 0 && Index < data_vector.size())
                return data_vector[Index].config;
        }
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid DataName parameter");
        return UTL::PlotDataConfig();
    }

    bool SetData(const UTL::StringS &DataName, const UTL::BasicVar &Value)
    {
        std::string key = DataName.operator const char*();
        if (!key.empty())
        {
            name_map_type::iterator lb = name_map.lower_bound(key);
    
            // Does not exist in map
            if (lb == name_map.end() || name_map.key_comp()(key, lb->first))
            {
                int index = data_vector.size();
                DataStruct data = { index, DataName, UTL::PlotDataConfig(), Value, false };
                data_vector.push_back(data);
                name_map.insert(lb, name_map_type::value_type(key,index));
                empty = false;
                UpdateVersion();
                return true;
            }
            else
            {
                int index = lb->second;
                return SetData(index,Value);
            }
        }
        return false;
    }

    bool SetData(int Index, const UTL::BasicVar &Value)
    {
        if (Index >= 0 && Index < data_vector.size())
        {
            data_vector[Index].var = Value;
            data_vector[Index].isVoid = !Value.Valid();
            empty = false;
            return true;
        }
        return false;
    }

    UTL::BasicVar GetData(const UTL::StringS &DataName) const
    {
        std::string key = DataName.operator const char*();
        name_map_type::const_iterator it = name_map.find(key);
        if (it != name_map.end())
        {
            int Index = it->second;
            if (Index >= 0 && Index < data_vector.size())
                return data_vector[Index].var;
        }
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid DataName parameter");
        return UTL::UTL_VOID;
    }

    UTL::BasicVar GetData(int Index) const
    {
        if (Index >= 0 && Index < data_vector.size())
            return data_vector[Index].var;

        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid index parameter");
        return UTL::UTL_VOID;
    }

    bool RemoveData(const UTL::StringS &DataName, bool RemoveConfig)
    {
        std::string key = DataName.operator const char*();
        name_map_type::const_iterator it = name_map.find(key);
        if (it != name_map.end())
        {
            int Index = it->second;
            return RemoveData(Index,RemoveConfig);
        }
        return false;
    }

    bool RemoveData(int Index, bool RemoveConfig)
    {
        if (Index >= 0 && Index < data_vector.size())
        {
            UpdateVersion();
            data_vector[Index].var.Clear();
            data_vector[Index].isVoid = true;
            if (RemoveConfig)
                data_vector[Index].config = UTL::PlotDataConfig();
            return true;
        }
        return false;
    }

    void AddToFinder(const UTL::StringS &GroupName)
    {
        group = GroupName.operator const char*();
        SetShowInFinder(true);
    }

    static UTL::DataPlot Find(int Handle)
    {
        UTL::DataPlot ret(static_cast<UTL::DataPlot&>(UTL::UTL_VOID));
        {
            all_map_type & mp = AllPlots();
            all_map_type::iterator lb = mp.lower_bound(Handle);

            utl_DataPlot * ptr = NULL;

            // Does not exist in map
            if (lb == mp.end() || mp.key_comp()(Handle, lb->first))
            {
                if (ActiveHandles().count(Handle) < 1)
                    ptr = utl_DataPlot::ObtainObj(Handle);
                else
                    ptr = utl_DataPlot::ObtainObj();

                Handle = ptr->GetPlotHandle();
                ActiveHandles().insert(Handle);
            }
            // Return the copy from the map
            else
            {
                ptr = lb->second;
                ptr->IncRefs();
            }
            utl_StdHdr & hd = CommonGeneric::GetStdHdr(ret);
            hd.LO.Ptr = ptr;
        }
        return ret;
    }

    bool ShowInFinder() const
    {
        return showInFinder;
    }

    void SetShowInFinder(bool Show)
    {
        showInFinder = Show;

        finder_map_type & mp = FinderPlots();
        finder_map_type::iterator lb = mp.lower_bound(handle);
    
        if (lb != mp.end() && !mp.key_comp()(handle, lb->first))
        {
            if (Show)
                return;
            else
                mp.erase(lb);
        }
        else if (Show)
            mp.insert(lb, finder_map_type::value_type(handle,UTL::DataPlot(handle)));

        if (Show == false)
            RemoveFromWorkspaces();
    }

    version_type version() const
    {
        return _version;
    }

    void UpdateVersion()
    {
        _version = ++CurrentPlotVersion();
    }

    static finder_map_type & FinderPlots();

    static const UTL::BasicVar & GetData(const std::pair<int,int> & handle)
    {
        if (handle.first < 0 || handle.second < 0)
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid index parameter");
        else
        {
            all_map_type & mp = AllPlots();
            all_map_type::iterator lb = mp.lower_bound(handle.first);
    
            // Found in map
            if (lb != mp.end() && !(mp.key_comp()(handle.first, lb->first)))
            {
                const utl_DataPlot *optr = lb->second;
                if (optr && handle.second < optr->data_vector.size())
                    return optr->data_vector[handle.second].var;
            }
        }
        return UTL::UTL_VOID;
    }

    void AddWorkspaceRef(int handle)
    {
        workspaces.insert(handle);
    }

    void DelWorkspaceRef(int handle)
    {
        workspaces.erase(handle);
    }

    void RemoveFromWorkspaces();
protected:
    friend void ClearFinderPlotData();
    version_type _version;
    int handle;
    std::set<int> workspaces;
    UTL::PLOT_VIEW_TYPE view;
    UTL::StringS name, group;
    UTL::PlotConfig config;

    axis_map_type axis_config;

    bool empty, showInFinder;


    struct DataStruct
    {
        int id;
        UTL::StringS name;
        UTL::PlotDataConfig config;
        UTL::BasicVar var;
        bool isVoid;
    };
    std::vector<DataStruct> data_vector;
    name_map_type name_map;

    void ClearData()
    {
        std::vector<DataStruct>::iterator it = data_vector.begin(), end = data_vector.end();
        for(; it != end; ++it)
        {
            it->var.Clear();
            it->isVoid = true;
        }
    }

    // AllPlots stores a reference to every utl_DataPlot that exists
    static all_map_type & AllPlots();
    static unsigned int & StaticHandleInt();
    
    static std::set<int> & ActiveHandles();
    
    static int NextHandle()
    {
        static unsigned int PLOT_HANDLE_MASK = 0xfff;   // 4K handles at any time
        std::set<int> & idset = ActiveHandles();
        for (int ii = 0; ii <= PLOT_HANDLE_MASK; ++ii)
        {
            int next_handle = (StaticHandleInt()++ + ii) & PLOT_HANDLE_MASK;
            if (idset.find(next_handle) == idset.end())
            {
                idset.insert(next_handle);
                return next_handle;
            }
        }
        // if we get here, there is either a leak or someone created a very large amount of plots
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "Too many DataPlot handles in use.");
        return StaticHandleInt();
    }
};

