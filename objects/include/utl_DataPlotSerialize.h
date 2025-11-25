#pragma once

// Boost 1.62 for GCC4.4 needs this
#define BOOST_NO_CXX11_HDR_UNORDERED_MAP
#include <boost/serialization/utility.hpp>
#include <boost/serialization/split_member.hpp>
#include <boost/serialization/bitset.hpp>
#include <boost/serialization/vector.hpp>
#include <boost/serialization/map.hpp>
#include <boost/serialization/set.hpp>
#include <boost/serialization/shared_ptr.hpp>
#include <boost/serialization/split_free.hpp>

#include "utl_DataPlot.h"
#include "include/user/UnisonVars.h"


struct utl_PlotConfig
{
    utl_PlotConfig() :
        Title(""), SubTitle(""),
        Type(UTL::DEFAULT_BASIC_TYPE),
        BGColor(-1),
        Persistence(1),
        Legend(UTL::PLOT_LEGEND_TOP),
        EnableVertGrid(true), EnableHorizGrid(true),
        SwapXandY(false)
    {
    }

    utl_PlotConfig(const utl_PlotConfig & ot)
    {
        operator=(ot);
    }

    utl_PlotConfig(const UTL::PlotConfig & ot)
    {
        operator=(ot);
    }

    utl_PlotConfig & operator= (const utl_PlotConfig & ot)
    {
        Title = ot.Title;
        SubTitle = ot.SubTitle;
        Type = ot.Type;
        BGColor = ot.BGColor;
        Persistence = ot.Persistence;
        Legend = ot.Legend;
        EnableVertGrid = ot.EnableVertGrid;
        EnableHorizGrid = ot.EnableHorizGrid;
        SwapXandY = ot.SwapXandY;
        return *this;
    }

    utl_PlotConfig & operator= (const UTL::PlotConfig & ot)
    {
        Title = ot.Title.operator const char*();
        SubTitle = ot.SubTitle.operator const char*();
        Type = ot.Type;
        BGColor = ot.BGColor;
        Persistence = ot.Persistence;
        Legend = ot.Legend;
        EnableVertGrid = ot.EnableVertGrid;
        EnableHorizGrid = ot.EnableHorizGrid;
        SwapXandY = ot.SwapXandY;
        return *this;
    }

    template<class Archive>
    void serialize(Archive & ar, const unsigned int)
    {
        ar & Title;
        ar & SubTitle;
        ar & Type;
        ar & BGColor;
        ar & Persistence;
        ar & Legend;
        ar & EnableVertGrid;
        ar & EnableHorizGrid;
        ar & SwapXandY;
    }

    std::string Title;         // Plot title (Def: "")
    std::string SubTitle;      // Plot sub-title (Def: "")
    UTL::PLOT_BASIC_TYPE Type; // Overall display type (Def: DEFAULT_BASIC_TYPE)
    int BGColor;               // Alternative background (Def:-1)
    int Persistence;           // Limited persistence number (Def: 1)
    UTL::PLOT_LEGEND Legend;   // Legend setting (Def: PLOT_LEGEND_TOP)
    bool EnableVertGrid;       // vertical grid at Axis majors (Def: true)
    bool EnableHorizGrid;      // horizontal grid at Axis majors (Def: true)
    bool SwapXandY;            // Display X data on Y axis and vice versa
};

struct utl_PlotAxisConfig
{
    utl_PlotAxisConfig() : 
        Mode(UTL::PLOT_SCALE_ON_FIRST), 
        Label(""), Units(""),
        Multiplier(1.0),
        Offset(0.0),
        TotalTicks(16), NumMajorTicks(8),
        Width(0), Precision(0),
        Min(std::numeric_limits<double>::quiet_NaN()),
        Max(std::numeric_limits<double>::quiet_NaN()),
        DisplayAsLog(false)
    {
    }

    utl_PlotAxisConfig(const utl_PlotAxisConfig & ot)
    {
        operator=(ot);
    }

    utl_PlotAxisConfig(const UTL::PlotAxisConfig & ot)
    {
        operator=(ot);
    }

    utl_PlotAxisConfig & operator=(const utl_PlotAxisConfig & ot)
    {
        Mode = ot.Mode;
        Label = ot.Label;
        Units = ot.Units;
        Multiplier = ot.Multiplier;
        Offset = ot.Offset;
        TotalTicks = ot.TotalTicks;
        NumMajorTicks = ot.NumMajorTicks;
        Width = ot.Width;
        Precision = ot.Precision;
        Min = ot.Min;
        Max = ot.Max;
        DisplayAsLog = ot.DisplayAsLog;
        return *this;
    }

    utl_PlotAxisConfig & operator=(const UTL::PlotAxisConfig & ot)
    {
        Mode = ot.Mode;
        Label = ot.Label.operator const char*();
        Units = ot.Units.operator const char*();
        Multiplier = ot.Multiplier;
        Offset = ot.Offset;
        TotalTicks = ot.TotalTicks;
        NumMajorTicks = ot.NumMajorTicks;
        Width = ot.Width;
        Precision = ot.Precision;
        Min = ot.Min.Valid() ? static_cast<double>(ot.Min) : std::numeric_limits<double>::quiet_NaN();
        Max = ot.Max.Valid() ? static_cast<double>(ot.Max) : std::numeric_limits<double>::quiet_NaN();
        DisplayAsLog = ot.DisplayAsLog;
        return *this;
    }

    template<class Archive>
    void serialize(Archive & ar, const unsigned int)
    {
        ar & Mode;
        ar & Label;
        ar & Units;
        ar & Multiplier;
        ar & Offset;
        ar & TotalTicks;
        ar & NumMajorTicks;
        ar & Width;
        ar & Precision;
        ar & Min;
        ar & Max;
        ar & DisplayAsLog;
    }

    UTL::PLOT_AXIS_MODE Mode; // Auto scaling (Def: PLOT_SCALE_ON_FIRST)
    std::string Label;        // Label for axis (Def: "")
    std::string Units;        // Unit string for axis (Def: "")
    double Multiplier;        // Used to scale (Def: 1.0)
    double Offset;            // Offset added to axis
    int TotalTicks;           // Overall number of ticks (Def: 16)
    int NumMajorTicks;        // Number of major steps along scale (Def: 8)
    int Width;                // Value label width (Def: 0)
    int Precision;            // Value label precision (Def: 2)
    double Min;               // Min value for non autoscale (Def: UTL_VOID (NaN) )
    double Max;               // Max value for non autoscale (Def: UTL_VOID (NaN) )
    bool DisplayAsLog;        // Display axis logarithmically

};

struct utl_PlotDataConfig
{
    utl_PlotDataConfig() :
        Type(UTL::DEFAULT_PLOT_TYPE),
        Color(-1),
        Width(0), Precision(3),
        XAxisIndex(0), YAxisIndex(0), ZAxisIndex(0),
        HistogramBinCount(16)
    {
    }

    utl_PlotDataConfig(const utl_PlotDataConfig & ot)
    {
        operator=(ot);
    }

    utl_PlotDataConfig(const UTL::PlotDataConfig & ot)
    {
        operator=(ot);
    }

    template<class T>
    utl_PlotDataConfig & operator=(const T & ot)
    {
        Type = ot.Type;
        Color = ot.Color;
        Width = ot.Width;
        Precision = ot.Precision;
        XAxisIndex = ot.XAxisIndex;
        YAxisIndex = ot.YAxisIndex;
        ZAxisIndex = ot.ZAxisIndex;
        HistogramBinCount = ot.HistogramBinCount;
        return *this;
    }

    template<class Archive>
    void serialize(Archive & ar, const unsigned int)
    {
        ar & Type;
        ar & Color;
        ar & Width;
        ar & Precision;
        ar & XAxisIndex;
        ar & YAxisIndex;
        ar & ZAxisIndex;
        ar & HistogramBinCount;
    }

    UTL::PLOT_DISPLAY_TYPE Type;  // Data stream type (Def: DEFAULT_PLOT_TYPE)
    int Color;                    // Color number or -1 for auto select (Def: -1)
    int Width;                    // Fixed width value or 0 for auto (Def: 0)
    int Precision;                // precision if applicable (Def: 3)
    int XAxisIndex;               // index into X axis array (Def: 0)
    int YAxisIndex;               // index into Y axis array (Def: 0)
    int ZAxisIndex;               // index into Z axis array (Def: 0)
    int HistogramBinCount;        // Number of bins to use for Histogram plot

};

class utl_DataPlotSerializeData
{
public:
    typedef std::map<utl_DataPlot::pair_type, utl_PlotAxisConfig, utl_DataPlot::map_sort> axis_map_type;

    utl_DataPlotSerializeData() :
        handle(-1), version(0),
        name(""), group(""), view(), config(), axis_config(), data_vector(), show_in_finder(false)
    {
    }

    utl_DataPlotSerializeData(const utl_DataPlot & ot) :
        handle(-1), version(0),
        name(""),  group(""), view(), config(), axis_config(), data_vector(), show_in_finder(false)
    {
        operator=(ot);
    }

    utl_DataPlotSerializeData(const UTL::DataPlot & ot) :
        handle(-1), version(0),
        name(""),  group(""), view(), config(), axis_config(), data_vector(), show_in_finder(false)
    {
        const utl_StdHdr & hd = CommonGeneric::GetStdHdr(ot);
        const utl_DataPlot * ptr = CommonGeneric::GetLOPtr<const utl_DataPlot>(ot);
        if (hd.LO.Type == UTL::OBJ_DATAPLOT && ptr)
            operator=(*ptr);
    }

    utl_DataPlotSerializeData & operator=(const utl_DataPlot & ot)
    {
        handle = ot.handle;
        version = ot._version;
        name = ot.name.operator const char*();
        group = ot.group.operator const char*();
        view = ot.view;
        config = ot.config;
        std::copy(ot.axis_config.begin(), ot.axis_config.end(),
                  std::inserter(axis_config, axis_config.begin()));
        show_in_finder = ot.ShowInFinder();
        data_vector.resize(ot.data_vector.size());
        std::copy(ot.data_vector.begin(), ot.data_vector.end(), data_vector.begin());
        return *this;
    }

    struct DataStruct
    {
        DataStruct() : id(-1),name(),config(),isVoid(true) {}
        DataStruct(const DataStruct & ot) : id(ot.id), name(ot.name), config(ot.config), isVoid(ot.isVoid) {}
        DataStruct(const utl_DataPlot::DataStruct & ot) : id(ot.id), name(ot.name), config(ot.config), isVoid(ot.isVoid) {}

        int id;
        std::string name;
        utl_PlotDataConfig config;
        bool isVoid;

        template<class Archive>
        void serialize(Archive & ar, const unsigned int)
        {
            ar & id;
            ar & name;
            ar & config;
            ar & isVoid;
        }
    };

    template<class Archive>
    void serialize(Archive & ar, const unsigned int)
    {
        ar & handle;
        if (handle != -1)
        {
            ar & version;
            ar & name;
            ar & group;
            ar & view;
            ar & config;
            ar & axis_config;
            ar & data_vector;
            ar & show_in_finder;
        }
    }

    // Data

    version_type version;
    int handle;
    std::string name;
    std::string group;
    UTL::PLOT_VIEW_TYPE view;
    utl_PlotConfig config;
    axis_map_type axis_config;
    std::vector<DataStruct> data_vector;
    bool show_in_finder;
};

