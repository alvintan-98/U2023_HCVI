#pragma once
#include <map>
#include <boost/serialization/nvp.hpp>
#include <boost/serialization/map.hpp>
#include <boost/serialization/array.hpp>
#include <boost/serialization/list.hpp>
#include <boost/serialization/string.hpp>
#include <boost/serialization/version.hpp>
#include <boost/serialization/split_member.hpp>
#include <boost/serialization/vector.hpp>

#include <sstream>
#include <wx/wfstream.h>
#include <wx/zipstrm.h>
#include <wx/sstream.h>
#include <wx/buffer.h>
#include <wx/string.h>
#include <boost/archive/xml_iarchive.hpp>
#include <boost/archive/xml_oarchive.hpp>
#include <boost/shared_ptr.hpp>
#include <IdeApplicationSerialize.h>
#include "include/user/UnisonVars.h"
#include "include/user/UTL_OA_Plot.h"
#include "include/user/UnisonGlobals.h"
#include "include/user/UnisonVars.h"
#include <templates/VarCommonGeneric.h>
#include <ExternalVarSupport.h>
#include <SerializeSupport.h>
#include "include/user/UnisonGlobals.h"
#include <boost/type_traits/remove_const.hpp>
#include <boost/mpl/has_key.hpp>
#include <boost/mpl/set.hpp>

#include <boost/serialization/level.hpp>
#include <boost/serialization/tracking.hpp>
#include <boost/serialization/base_object.hpp>
#include <boost/serialization/traits.hpp>
#include <boost/serialization/wrapper.hpp>

// Define versions:
BOOST_CLASS_VERSION(DAPlotDataConfig,0)
BOOST_CLASS_VERSION(DAPlotAxisConfig,0)
BOOST_CLASS_VERSION(DAPlotConfig,0)
BOOST_CLASS_VERSION(SVSerializeData,0)
BOOST_CLASS_VERSION(Rect,0)
BOOST_CLASS_VERSION(VarStruct,0)
BOOST_CLASS_VERSION(PlotSerializeData,0)
BOOST_CLASS_VERSION(WorkspaceSerializeData,0)

namespace boost_unison { namespace serialization {

    typedef boost::mpl::set<
        UTL::PLOT_VIEW_TYPE,
        UTL::PLOT_LEGEND,
        UTL::PLOT_AXIS_MODE,
        UTL::PLOT_BASIC_TYPE,
        UTL::PLOT_AXIS,
        UTL::PLOT_DISPLAY_TYPE,
        UTL::SV_TYPE,
        UTL::SV_CONFIG
    > enum_set;

    // Enum handling:
    
    template<class T> std::string GetTypeName()
    {
        std::string name = __PRETTY_FUNCTION__;
        size_t pos = name.find('=');
        return name.substr(pos+2,name.length() - (pos+3));
    }

    template<class T>
    struct EnumWrapper : public wrapper_traits<const EnumWrapper<T> >
    {
        enum { IsInSet = boost::mpl::has_key<enum_set,typename boost::remove_const<T>::type>::type::value };
        EnumWrapper(T & val) : _val((T*)&val) {}
        EnumWrapper(const EnumWrapper & ot) : _val((T*)ot._val) {}

        EnumWrapper & operator = ( const EnumWrapper & ot )
        {
            _val = (T*)ot._val;
            return *this;
        }

        template<class Archive>
        void save(Archive & ar, const unsigned int) const
        {
            if (IsInSet)
            {
                try
                {
                    std::string str = EnumToString(*_val);
                    ar << boost::serialization::make_nvp(NULL, str);
                }
                catch(std::exception & ex)
                {
                    std::stringstream strm;
                    strm << "Invalid enum string for " << GetTypeName<T>() << ": " << ((int)*_val);
                    throw std::runtime_error(strm.str());
                }
            }
            else
            {
                const int i = static_cast<int>(*_val);
                ar << boost::serialization::make_nvp(NULL, i);
            }
        }

        template<class Archive>
        void load(Archive & ar, const unsigned int)
        {
            if (IsInSet)
            {
                std::string str;
                ar >> boost::serialization::make_nvp(NULL, str);
                try
                {
                    *_val = StringToEnum<T>(str);
                }
                catch(std::exception & ex)
                {
                    std::stringstream strm;
                    strm << "Invalid enum value for " << GetTypeName<T>() << ": " << str;
                    throw std::runtime_error(strm.str());
                }
            }
            else
            {
                int i;
                ar >> boost::serialization::make_nvp(NULL, i);
                *_val = static_cast<T>(i);
            }
        }

        BOOST_SERIALIZATION_SPLIT_MEMBER()

        T * _val;
    };

    template<class T>
    inline const EnumWrapper<T> wrap_enum(T & val)
    {
        return EnumWrapper<T>(val);
    }

    struct DoubleWrapper : public wrapper_traits<const DoubleWrapper >
    {
        DoubleWrapper(double & val) : _val((double*)&val) {}
        DoubleWrapper(const DoubleWrapper & ot) : _val((double*)ot._val) {}

        DoubleWrapper & operator = ( const DoubleWrapper & ot )
        {
            _val = (double*)ot._val;
            return *this;
        }

        template<class Archive>
        void save(Archive & ar, const unsigned int) const
        {
            std::stringstream strm;
            strm << *_val;
            std::string str = strm.str();
            ar << boost::serialization::make_nvp(NULL, str);
        }

        template<class Archive>
        void load(Archive & ar, const unsigned int)
        {
            std::string str;
            ar >> boost::serialization::make_nvp(NULL, str);

            if (str.compare("inf") == 0)
                *_val = std::numeric_limits<double>::infinity();
            else if (str.compare("nan") == 0)
                *_val = std::numeric_limits<double>::quiet_NaN();
            else
            {
                std::stringstream strm(str);
                strm >> *_val;
            }
        }

        BOOST_SERIALIZATION_SPLIT_MEMBER()

        double * _val;
    };

    inline const DoubleWrapper wrap_double(double & val)
    {
        return DoubleWrapper(val);
    }

    template<class Archive>
    void serialize(Archive & ar,DAPlotDataConfig & data, const unsigned int version)
    {
        ar & make_nvp("Type",wrap_enum(data.Type));
        ar & make_nvp("Color",data.Color);
        ar & make_nvp("Width",data.Width);
        ar & make_nvp("Precision",data.Precision);
        ar & make_nvp("Units",data.Units);
        ar & make_nvp("XAxisSetting",data.XAxisSetting);
        ar & make_nvp("YAxisSetting",data.YAxisSetting);
        ar & make_nvp("ZAxisSetting",data.ZAxisSetting);
        ar & make_nvp("HistogramBinCount",data.HistogramBinCount);
    }
    
    template<class Archive> 
    void serialize(Archive & ar, DAPlotAxisConfig &data, const unsigned int version) 
    {
        ar & make_nvp("Mode",wrap_enum(data.Mode));
        ar & make_nvp("Label",data.Label);
        ar & make_nvp("Units",data.Units);
        ar & make_nvp("Multiplier",wrap_double(data.Multiplier));
        ar & make_nvp("Offset",wrap_double(data.Offset));
        ar & make_nvp("TotalTicks",data.TotalTicks);
        ar & make_nvp("NumMajorTicks",data.NumMajorTicks);
        ar & make_nvp("Width",data.Width);
        ar & make_nvp("Precision",data.Precision);
        ar & make_nvp("Min",wrap_double(data.Min));
        ar & make_nvp("Max",wrap_double(data.Max));
        ar & make_nvp("DisplayAsLog",data.DisplayAsLog);
    }

    template<class Archive>
    void serialize(Archive & ar,DAPlotConfig & data, const unsigned int version)
    {
        ar & make_nvp("Title",data.Title);
        ar & make_nvp("SubTitle",data.SubTitle);
        ar & make_nvp("Type",wrap_enum(data.Type));
        ar & make_nvp("BGColor",data.BGColor);
        ar & make_nvp("Persistence",data.Persistence);
        ar & make_nvp("Legend",wrap_enum(data.Legend));
        ar & make_nvp("EnableVertGrid",data.EnableVertGrid);
        ar & make_nvp("EnableHorizGrid",data.EnableHorizGrid);
        ar & make_nvp("SwapXandY",data.SwapXandY);
    }


    template<class Archive>
    void serialize(Archive & ar, SVSerializeData & data, const unsigned int version)
    {
        ar & make_nvp("Handle",data.Handle);
        ar & make_nvp("Name",data.Name);
        ar & make_nvp("File",data.File);
        ar & make_nvp("Line",data.Line);
        ar & make_nvp("Position",data.Position);
        ar & make_nvp("DataType",wrap_enum(data.DataType));
        ar & make_nvp("DataConfig",wrap_enum(data.DataConfig));
    }

    template<class Archive>
    void serialize(Archive & ar, VarStruct & data, const unsigned int version)
    {
        ar & make_nvp("Handle",data.Handle);
        ar & make_nvp("ValidData",data.ValidData);
        ar & make_nvp("Name",data.Name);
        ar & make_nvp("Config",data.Config);
    }

    template<class Archive>
    void serialize(Archive & ar, PlotSerializeData & data, const unsigned int version)
    {
        ar & make_nvp("Handle",data.Handle);
        ar & make_nvp("Name",data.Name);
        ar & make_nvp("Group",data.Group);
        ar & make_nvp("Locked",data.Locked);
        ar & make_nvp("Type",data.Type);
        ar & make_nvp("Config",data.Config);

        ar & make_nvp("XAxisConfigs",data.XAxisConfigs);
        ar & make_nvp("YAxisConfigs",data.YAxisConfigs);
        ar & make_nvp("ZAxisConfigs",data.ZAxisConfigs);

        ar & make_nvp("VarList",data.VarList);
    }

    template<class Archive>
    void serialize(Archive & ar, Rect & data, const unsigned int version)
    {
        ar & make_nvp("X",data.X);
        ar & make_nvp("Y",data.Y);
        ar & make_nvp("Width",data.Width);
        ar & make_nvp("Height",data.Height);
    }

    template<class Archive>
    void serialize(Archive & ar, WorkspaceSerializeData & data, const unsigned int version)
    {
        ar & make_nvp("Handle",data.Handle);
        ar & make_nvp("Locked",data.Locked);
        ar & make_nvp("Name",data.Name);
        ar & make_nvp("PlotList",data.PlotList);
        ar & make_nvp("RectList",data.RectList);
    }
}}

struct wxZipEntryCompare
{
    typedef boost::shared_ptr<wxZipEntry> entry_type;
    bool operator()(const entry_type & lh, const entry_type & rh) const
    {
        return lh->GetInternalName() < rh->GetInternalName();
    }
};

class DAZipLoader
{
public:
    enum FILTER_TYPE { NO_FILTER, FILTER_SITE, FILTER_NAME, FILTER_NAME_SITE };

    typedef boost::shared_ptr<wxZipEntry> entry_type;
    typedef std::set<entry_type,wxZipEntryCompare> set_type;
    typedef std::map<int, std::pair<SVSerializeData, set_type> > map_type;
    typedef std::map<int,PlotSerializeData> plotcfg_map_type;

    DAZipLoader() : 
        in(),zip(),valid(false),
        siteStr(), data_map(), data_set(), plot_map(),
        filter(NO_FILTER), filter_site(UTL::NO_SITES), filter_name("")
    {
    }
    ~DAZipLoader()
    {
        zip.reset();
        in.reset();
    }

    bool Close()
    {
        if (!valid)
            return false;

        valid = false;
        zip.reset();
        in.reset();
        filter = NO_FILTER;
        filter_site = UTL::NO_SITES;
        filter_name = "";

        return true;
    }

    bool Open(const wxString & filename)
    {
        if (valid)
            return false;

        valid = true;

        in.reset(new wxFFileInputStream(filename));
        zip.reset(new wxZipInputStream(*in));

        if (!in->IsOk() || !zip->IsOk())
        {
            Close();
            return false;
        }

        Init();
        return true;
    }

    bool Open(const wxString & filename, UTL::SITE site)
    {
        if (valid)
            return false;
        filter = FILTER_SITE;
        filter_site = site;
        return Open(filename);
    }

    bool Open(const wxString & filename, const wxString & name)
    {
        if (valid)
            return false;
        filter = FILTER_NAME;
        filter_name = name;
        return Open(filename);
    }

    bool Open(const wxString & filename, const wxString & name, UTL::SITE site)
    {
        if (valid)
            return false;
        filter = FILTER_NAME_SITE;
        filter_name = name;
        filter_site = site;
        return Open(filename);
    }

    bool Valid() const
    {
        return in.get() && zip.get() && valid;
    }

    const map_type & Entries() const
    {
        return data_map;
    }

    const plotcfg_map_type & Plots() const
    {
        return plot_map;
    }


private:

    void Init()
    {
        data_set.clear();

        if (filter == FILTER_SITE || filter == FILTER_NAME_SITE)
        {
            char buff[8] = "";
            snprintf(buff,sizeof(buff),"%i",filter_site);
            siteStr = wxT("SITE_");
            siteStr += wxT(buff);
        }

        if (Valid())
        {
            wxChar sep(wxFileName::GetPathSeparator());
            wxString sepStr(wxFileName::GetPathSeparator());

            wxString configPath = wxT("config") + sepStr;
            wxString plotFileName = wxZipEntry::GetInternalName(configPath + wxT("Plots.xml"));    // config/Plots.xml
            wxString dataPath = wxT("data") + wxString(wxFileName::GetPathSeparator());

            std::set<int> validHandles;
            typedef std::vector<std::pair<int,entry_type> > entries_type;
            entries_type entries;
            entries.reserve(10);


            entry_type currentEntry;
            while ( currentEntry.reset(zip->GetNextEntry()), currentEntry.get() != NULL )
            {
                wxString name = currentEntry->GetInternalName();

                if (name == plotFileName)
                {
                    std::stringstream strm(readCurrentEntry());
                    boost::archive::xml_iarchive ia(strm);
                    ia >> boost::serialization::make_nvp("Plots",plot_map);
                }
                else if (name.StartsWith(dataPath))
                {
                    wxString handleStr = name.AfterFirst(sep).BeforeLast(sep);
                    int handle = atoi(handleStr.c_str());

                    wxString rest = name.AfterLast(sep);
        
                    if (rest == wxT("config.xml"))
                    {
                        std::string buff = readCurrentEntry();
                        std::stringstream strm(buff);
                        boost::archive::xml_iarchive ia(strm);
                        SVSerializeData Config;
                        ia >> BOOST_SERIALIZATION_NVP(Config);
        
                        wxString Name = Config.Name;
                        if ((filter != FILTER_NAME && filter != FILTER_NAME_SITE) || Name == filter_name)
                        {
                            data_map[handle].first = Config;
                            validHandles.insert(handle);
                        }
                        continue;
                    }
                    else if ((filter == FILTER_SITE || filter == FILTER_NAME_SITE) && rest != siteStr)
                        continue;

                    entries.push_back(std::make_pair(handle,currentEntry));
                }
            }

            entries_type::iterator it = entries.begin(), end = entries.end();
            if (filter == FILTER_NAME || filter == FILTER_NAME_SITE)
            {
                for(; it != end; ++it)
                {
                    if (validHandles.count(it->first))
                        data_map[it->first].second.insert(it->second);
                }
            }
            else
            {
                for(; it != end; ++it)
                {
                    data_map[it->first].second.insert(it->second);
                }
            }

        }
    }

    std::unique_ptr<wxFFileInputStream> in;
    std::unique_ptr<wxZipInputStream> zip;
    bool valid;

    wxString siteStr;

    map_type data_map;
    set_type data_set;
    plotcfg_map_type plot_map;

    FILTER_TYPE filter;
    UTL::SITE filter_site;
    wxString filter_name;

    std::string readCurrentEntry()
    {
        if (!zip.get())
            return "";

        wxStringOutputStream buffer;
        zip->Read(buffer);

        wxString bufStr = buffer.GetString();

        std::string data(bufStr.c_str(), bufStr.Length());
        return data;
    }
};
