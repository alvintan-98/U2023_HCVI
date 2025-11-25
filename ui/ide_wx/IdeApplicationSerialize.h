#pragma once

#include <map>
#include <set>
#include <vector>
#include <string>

#include <IdePlotConfStructs.h>

class IdeApplication;
class plot_element;
class DAHandle;
class plot_proxy_object;
class workspace_proxy_object;
class SerializeData;
class wxString;

struct SVSerializeData
{
    SVSerializeData() :
        Handle(),Name(),File(),Line(),Position(),DataType(),DataConfig(),Data(UTL::UTL_VOID),SiteData()
    {
    }

    SVSerializeData(SerializeData & sdata, const plot_element & sv);

    SVSerializeData & operator=(const SVSerializeData & ot)
    {
        Handle = ot.Handle;
        Name = ot.Name;
        File = ot.File;
        Line = ot.Line;
        Position = ot.Position;
        Data = ot.Data;
        SiteData = ot.SiteData;
        DataType = ot.DataType;
        DataConfig = ot.DataConfig;
        return *this;
    }

    int Handle;
    std::string Name;
    std::string File;
    int Line;
    int Position;
    UTL::SV_TYPE DataType;
    UTL::SV_CONFIG DataConfig;
    UTL::BasicVar Data;
    std::map<UTL::SITE, UTL::BasicVar> SiteData;
};

struct VarStruct
{
    size_t Handle;
    bool ValidData;
    std::string Name;
    DAPlotDataConfig Config;
};

struct Rect
{
    int X, Y, Width, Height;
};

struct PlotSerializeData
{
    PlotSerializeData() :
        Handle(),Locked(),Name(),Group(),Type(),Config(),
        XAxisConfigs(),YAxisConfigs(),ZAxisConfigs(),
        VarList()
    {
    }

    PlotSerializeData(SerializeData & sdata, const plot_proxy_object & plot);

    PlotSerializeData & operator=(const PlotSerializeData & ot)
    {
        Handle = ot.Handle;
        Locked = ot.Locked;
        Name = ot.Name;
        Group = ot.Group;
        Type = ot.Type;
        Config = ot.Config;
        XAxisConfigs = ot.XAxisConfigs;
        YAxisConfigs = ot.YAxisConfigs;
        ZAxisConfigs = ot.ZAxisConfigs;
        VarList = ot.VarList;
        return *this;
    }

    size_t Handle;
    bool Locked;
    std::string Name;
    std::string Group;
    int Type;
    DAPlotConfig Config;

    std::vector<DAPlotAxisConfig> XAxisConfigs,YAxisConfigs,ZAxisConfigs;
    std::vector<VarStruct> VarList;
};

struct WorkspaceSerializeData
{
    WorkspaceSerializeData() :
        Handle(),Locked(false),Name(),PlotList()
    {
    }

    WorkspaceSerializeData(SerializeData & sdata, const workspace_proxy_object & ws);

    WorkspaceSerializeData & operator=(const WorkspaceSerializeData & ot)
    {
        Handle = ot.Handle;
        Locked = ot.Locked;
        Name = ot.Name;
        PlotList = ot.PlotList;
        RectList = ot.RectList;
        return *this;
    }

    size_t Handle;
    bool Locked;
    std::string Name;
    std::vector<size_t> PlotList;
    std::vector<Rect> RectList;
};

bool SaveToZip(IdeApplication & app, const wxString & file);
bool SaveToZip(IdeApplication & app, const wxString & file, const plot_proxy_object * plptr);
bool SaveToZip(IdeApplication & app, const wxString & file, const workspace_proxy_object * wsptr);

// 144051 vsargsya 2013-05-17
bool SaveToAwave(const wxString & path, const plot_proxy_object * plptr, wxString& message);
bool SaveToAwave(const wxString & path, const workspace_proxy_object * wsptr, wxString& message);
bool SaveToAwave(const wxString & path, IdeApplication & app, wxString& message);

// 144051 vsargsya 2013-07-03
bool SaveToCsv(const wxString & path, const std::vector<UTL::SITE> &plotSites, 
			   const workspace_proxy_object* wsptr, plot_proxy_object* plptr, wxString& message);
bool SaveToCsv(const wxString & path, const std::vector<UTL::SITE> &plotSites, 
			   const workspace_proxy_object* wsptr, wxString& message);
bool SaveToCsv(const wxString & path, const std::vector<UTL::SITE> &plotSites, 
			   IdeApplication & app, wxString& message);

struct LoadZipDataStruct
{
    bool Valid;
    std::map<int,PlotSerializeData> Plots;
    std::map<int,WorkspaceSerializeData> Workspaces;
    std::map<int,SVSerializeData> Data;
};

LoadZipDataStruct LoadFromZip(const wxString & file, bool loadData = true);
