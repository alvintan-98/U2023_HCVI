#include "IdeApplication.h"
#include "IdeApplicationSerializeImpl.h"

// A hack until the Ide code is const
template<class T>
T & my_remove_const(const T & val)
{
    return const_cast<T&>(val);
}

template<class T>
T * my_remove_const(const T * val)
{
    return const_cast<T*>(val);
}

class SerializeData
{
    typedef std::map<const DAHandle*,size_t> sv_map_type;
    typedef std::map<const plot_proxy_object*,size_t> plot_map_type;
    typedef std::map<const workspace_proxy_object*,size_t> ws_map_type;
public:
    typedef std::set<const plot_element *> plotelements_type;

    SerializeData() :
        sv_map(),sv_index(0),
        plot_map(),plot_index(0),
        ws_map(),ws_index(0),
        sv_vector(),plot_vector(),workspace_vector()
    {
    }

    void AddPlotElement(const plot_element * ptr)
    {
        plot_elements.insert(ptr);
    }

    size_t SVIndex(const DAHandle * key)
    {
        sv_map_type::iterator lb = sv_map.lower_bound(key);

        if ( lb == sv_map.end() || sv_map.key_comp()(key, lb->first) )
        {
            size_t next = sv_index++;
            sv_map.insert(lb,sv_map_type::value_type(key,next));
            return next;
        }
        else
            return lb->second;
    }

    size_t PlotIndex(const plot_proxy_object * key)
    {
        plot_map_type::iterator lb = plot_map.lower_bound(key);

        if ( lb == plot_map.end() || plot_map.key_comp()(key, lb->first) )
        {
            size_t next = plot_index++;
            plot_map.insert(lb,plot_map_type::value_type(key,next));
            return next;
        }
        else
            return lb->second;
    }

    size_t WorkspaceIndex(const workspace_proxy_object * key)
    {
        ws_map_type::iterator lb = ws_map.lower_bound(key);

        if ( lb == ws_map.end() || ws_map.key_comp()(key, lb->first) )
        {
            size_t next = ws_index++;
            ws_map.insert(lb,ws_map_type::value_type(key,next));
            return next;
        }
        else
            return lb->second;
    }

    const plotelements_type & PlotElements() const
    {
        return plot_elements;
    }
private:
    sv_map_type sv_map;
    size_t sv_index;

    plot_map_type plot_map;
    size_t plot_index;

    ws_map_type ws_map;
    size_t ws_index;

    std::vector<DAHandle*> sv_vector;
    std::vector<plot_proxy_object*> plot_vector;
    std::vector<workspace_proxy_object*> workspace_vector;

    plotelements_type plot_elements;
};


SVSerializeData::
SVSerializeData(SerializeData & sdata, const plot_element & sv) :
    Handle(sdata.SVIndex(sv.GetVar())),
    Name(),File(),Line(),Position(),
    DataType(my_remove_const(sv).GetData().GetType()),
    DataConfig(my_remove_const(sv).GetData().GetConfig()),
    Data(my_remove_const(sv).GetData())
{
    DAHandle * ptr = my_remove_const(sv).GetVar();
    if ( ptr )
    {
        Name = ptr->GetVariableName();
        File = ptr->GetFile();
        Line = ptr->GetLine();
        Position = ptr->GetPosition();
    }
}

PlotSerializeData::
PlotSerializeData(SerializeData & sdata, const plot_proxy_object & plot) :
    Handle(sdata.PlotIndex(&plot)),
    Locked(plot.GetLocked()),
    Name(my_remove_const(plot).GetName().c_str()),
    Group(my_remove_const(plot).GetGroup().c_str()),
    Type(plot.GetPType()),
    Config(my_remove_const(plot).GetConfig()),
    XAxisConfigs(),YAxisConfigs(),ZAxisConfigs(),
    VarList()
{
    plot_proxy_object & ncplot = my_remove_const(plot);
    {
        UTL::PLOT_AXIS axis = UTL::X_PLOT_AXIS;
        int Count = ncplot.GetNumAxisConfig(axis);

        XAxisConfigs.reserve(Count);
        for ( int it = 0; it < Count; ++it )
            XAxisConfigs.push_back(ncplot.GetAxisConfig(axis));
    }
    {
        UTL::PLOT_AXIS axis = UTL::Y_PLOT_AXIS;
        int Count = ncplot.GetNumAxisConfig(axis);

        YAxisConfigs.reserve(Count);
        for ( int it = 0; it < Count; ++it )
            YAxisConfigs.push_back(ncplot.GetAxisConfig(axis));
    }
    {
        UTL::PLOT_AXIS axis = UTL::Z_PLOT_AXIS;
        int Count = ncplot.GetNumAxisConfig(axis);

        ZAxisConfigs.reserve(Count);
        for ( int it = 0; it < Count; ++it )
            ZAxisConfigs.push_back(ncplot.GetAxisConfig(axis));
    }

    {
        int Count = plot.NumVars();
        VarList.reserve(Count);

        for ( int it = 0; it < Count ; ++it )
        {
            bool ValidData = ncplot.HasValidData(it);
            std::string Name;
            size_t Handle = 0;

            DAPlotDataConfig Config = ncplot.GetElementConfig(it);
            if ( ValidData )
            {
                Name = ncplot.GetVariableName(it).c_str();
                const DAHandle * ptr = ncplot.GetVar(it);
                Handle = sdata.SVIndex(ptr);
                sdata.AddPlotElement(ncplot.GetArrayVar(it));
            }

            VarStruct var = { Handle,ValidData,Name,Config};
            VarList.push_back(var);
        }
    }
}

WorkspaceSerializeData::
WorkspaceSerializeData(SerializeData & sdata, const workspace_proxy_object & ws) :
    Handle(sdata.WorkspaceIndex(&ws)),
    Name(my_remove_const(ws).GetName().c_str()),
    Locked(ws.IsLockedWs()),
    PlotList(),
    RectList()
{
    {
        int Count = ws.NumProxy();
        PlotList.reserve(Count);
        for ( int it = 0; it < Count; ++it )
        {
            plot_proxy_object * ncplot = my_remove_const(ws).GetProxy(it);
            if ( ncplot )
                PlotList.push_back(sdata.PlotIndex(ncplot));
        }
    }
    if (Locked)
    {
        int Count = ws.NumCustom();
        RectList.resize(Count);
        for ( int it = 0; it < Count; ++it )
        {
            wxRect rect = my_remove_const(ws).GetCustom(it);
            RectList[it].X = rect.x;
            RectList[it].Y = rect.y;
            RectList[it].Width = rect.width;
            RectList[it].Height = rect.height;
        }
    }
}

bool SavePlotElementToZip(wxZipOutputStream & zip, SerializeData & sdata, const plot_element * ptr)
{
    wxString sep(wxFileName::GetPathSeparator());
    try
    {
        if ( ptr )
        {
            std::stringstream handleStrm;
            handleStrm << sdata.SVIndex(ptr->GetVar());
            wxString handle = handleStrm.str().c_str();

            wxString path = wxT("data") + sep + handle + sep;
            std::stringstream cfgstrm;
            SVSerializeData Config(sdata,*ptr);
            {
                boost::archive::xml_oarchive oa(cfgstrm);
                oa << BOOST_SERIALIZATION_NVP(Config);
                if ( !zip.PutNextEntry(path + wxT("config.xml")) )
                    return false;
            }
            std::string str = cfgstrm.str();
            zip.Write(str.c_str(),str.length());
            if ( zip.LastWrite() != str.length() )
                return false;

            if (!SVZipSerializeSupport::WriteSVToZip(zip,path,Config.Data))
                return false;

            return true;
        }
    }
    catch ( std::exception & ex )
    {
    }
    return false;
}

bool SaveToZip(IdeApplication & app, const wxString & file)
{
    try
    {
        wxFFileOutputStream out(file);
        if ( !out.IsOk() )
            return false;

        wxZipOutputStream zip(out);
        wxString sep(wxFileName::GetPathSeparator());

        SerializeData sdata;
        // Plots
        {
            if ( !zip.PutNextEntry(wxT("config") + sep + wxT("Plots.xml")) )
                return false;
            std::stringstream strm;
            {
                boost::archive::xml_oarchive oa(strm);

                int count = app.NumPlots();
                std::map<int,PlotSerializeData> Plots;
                for ( int it = 0; it < count; ++it )
                {
                    const plot_proxy_object * ptr = app.GetPlotFromIndex(it);
                    if ( ptr )
                    {
                        PlotSerializeData obj(sdata,*ptr);
                        Plots.insert(std::make_pair(obj.Handle,obj));
                    }
                }
                oa << BOOST_SERIALIZATION_NVP(Plots);
            }

            std::string str = strm.str();
            zip.Write(str.c_str(),str.length());
            if ( zip.LastWrite() != str.length() )
                return false;
        }
        // Workspaces
        {
            if ( !zip.PutNextEntry(wxT("config") + sep + wxT("Workspaces.xml")) )
                return false;
            std::stringstream strm;
            {
                boost::archive::xml_oarchive oa(strm);

                int count = app.NumWorkspaces();
                std::map<int,WorkspaceSerializeData> Workspaces;
                for ( int it = 0; it < count; ++it )
                {
                    const workspace_proxy_object * ptr = app.GetWorkspaceFromIndex(it);
                    if ( ptr )
                    {
                        WorkspaceSerializeData obj(sdata,*ptr);
                        Workspaces.insert(std::make_pair(obj.Handle,obj));
                    }
                }
                oa << BOOST_SERIALIZATION_NVP(Workspaces);
            }

            std::string str = strm.str();
            zip.Write(str.c_str(),str.length());
            if ( zip.LastWrite() != str.length() )
                return false;
        }
        // Vars
        {
            SerializeData::plotelements_type::iterator it = sdata.PlotElements().begin(), end = sdata.PlotElements().end();
            for ( ; it != end; ++it )
            {
                SavePlotElementToZip(zip,sdata,*it);
            }
        }

        return zip.Close();
    }
    catch ( std::exception & ex )
    {
        return false;
    }
}

bool SaveToZip(IdeApplication & app, const wxString & file, const plot_proxy_object * plptr)
{
    if ( !plptr )
        return false;

    try
    {
        wxFFileOutputStream out(file);
        if ( !out.IsOk() )
            return false;

        wxZipOutputStream zip(out);
        wxString sep(wxFileName::GetPathSeparator());

        SerializeData sdata;
        // Plots
        {
            if ( !zip.PutNextEntry(wxT("config") + sep + wxT("Plots.xml")) )
                return false;
            std::stringstream strm;
            {
                boost::archive::xml_oarchive oa(strm);

                std::map<int,PlotSerializeData> Plots;
                PlotSerializeData obj(sdata,*plptr);
                Plots.insert(std::make_pair(obj.Handle,obj));

                oa << BOOST_SERIALIZATION_NVP(Plots);
            }

            std::string str = strm.str();
            zip.Write(str.c_str(),str.length());
            if ( zip.LastWrite() != str.length() )
                return false;
        }
        // Vars
        {
            SerializeData::plotelements_type::iterator it = sdata.PlotElements().begin(), end = sdata.PlotElements().end();
            for ( ; it != end; ++it )
            {
                SavePlotElementToZip(zip,sdata,*it);
            }
        }

        return zip.Close();
    }
    catch ( std::exception & ex )
    {
        return false;
    }
}

bool SaveToZip(IdeApplication & app, const wxString & file, const workspace_proxy_object * wsptr)
{
    if ( !wsptr )
        return false;

    try
    {
        wxFFileOutputStream out(file);
        if ( !out.IsOk() )
            return false;

        wxZipOutputStream zip(out);
        wxString sep(wxFileName::GetPathSeparator());

        SerializeData sdata;
        // Plots
        {
            if ( !zip.PutNextEntry(wxT("config") + sep + wxT("Plots.xml")) )
                return false;
            std::stringstream strm;
            {
                boost::archive::xml_oarchive oa(strm);

                int count = wsptr->NumProxy();
                std::map<int,PlotSerializeData> Plots;
                for ( int it = 0; it < count; ++it )
                {
                    const plot_proxy_object * ptr = my_remove_const(wsptr)->GetProxy(it);
                    if ( ptr )
                    {
                        PlotSerializeData obj(sdata,*ptr);
                        Plots.insert(std::make_pair(obj.Handle,obj));
                    }
                }
                oa << BOOST_SERIALIZATION_NVP(Plots);
            }

            std::string str = strm.str();
            zip.Write(str.c_str(),str.length());
            if ( zip.LastWrite() != str.length() )
                return false;
        }
        // Workspaces
        {
            if ( !zip.PutNextEntry(wxT("config") + sep + wxT("Workspaces.xml")) )
                return false;
            std::stringstream strm;
            {
                boost::archive::xml_oarchive oa(strm);

                std::map<int,WorkspaceSerializeData> Workspaces;
                WorkspaceSerializeData obj(sdata,*wsptr);
                Workspaces.insert(std::make_pair(obj.Handle,obj));
                oa << BOOST_SERIALIZATION_NVP(Workspaces);
            }

            std::string str = strm.str();
            zip.Write(str.c_str(),str.length());
            if ( zip.LastWrite() != str.length() )
                return false;
        }
        // Vars
        {
            SerializeData::plotelements_type::iterator it = sdata.PlotElements().begin(), end = sdata.PlotElements().end();
            for ( ; it != end; ++it )
            {
                SavePlotElementToZip(zip,sdata,*it);
            }
        }

        return zip.Close();
    }
    catch ( std::exception & ex )
    {
        return false;
    }
}

LoadZipDataStruct LoadFromZip(const wxString & file, bool loadData)
{
    LoadZipDataStruct retVal;
    retVal.Valid = false;

    try
    {
        wxFFileInputStream in(file);
        if ( !in.IsOk() )
            return retVal;

        wxZipInputStream zip(in);
        wxChar sep(wxFileName::GetPathSeparator());
        wxString sepStr(wxFileName::GetPathSeparator());

        wxString dataPath = wxT("data") + sepStr;

        wxString configPath = wxT("config") + sepStr;
        wxString plotFileName = wxZipEntry::GetInternalName(configPath + wxT("Plots.xml"));    // config/Plots.xml
        wxString workspacesFileName = wxZipEntry::GetInternalName(configPath + wxT("Workspaces.xml"));    // config/Workspaces.xml

        std::map<int,PlotSerializeData> & Plots = retVal.Plots;
        std::map<int,WorkspaceSerializeData> & Workspaces = retVal.Workspaces;
        std::map<int, SVSerializeData> & Data = retVal.Data;

        boost::shared_ptr<wxZipEntry> currentEntry;
        while ( currentEntry.reset(zip.GetNextEntry()), currentEntry.get() != NULL )
        {
            wxStringOutputStream buffer;
            zip.Read(buffer);

            wxString bufStr = buffer.GetString();

            std::string_view data(bufStr.c_str(), bufStr.Length());
            std::stringstream strm;
            strm << data;

            // See SPR 192259: U1909 and earlier did not correctly output the final </boost_serialization> tag
            // So, before reading one of the XML files, we add it to the end so boost::archive::xml_iarchive is happy.
            // As a related note, the U2023 and later boost version of xml_archive is not backwards compatible 
            // with U1909's boost, but it can read U1909 files (with this patch).
            std::string_view endSerializationTag = "</boost_serialization>";

            wxString name = currentEntry->GetInternalName();
            if ( name.StartsWith(configPath) )
            {
                if (data.rfind(endSerializationTag) == std::string::npos)
                    strm << endSerializationTag;
                boost::archive::xml_iarchive ia(strm);
                if ( name == plotFileName )
                    ia >> BOOST_SERIALIZATION_NVP(Plots);
                else if ( name == workspacesFileName )
                    ia >> BOOST_SERIALIZATION_NVP(Workspaces);
            }
            else if ( loadData && name.StartsWith(dataPath) )
            {
                wxString handleStr = name.AfterFirst(sep).BeforeLast(sep);
                int handle = atoi(handleStr.c_str());
                SVSerializeData & Config = Data[handle];

                if (name.EndsWith(sepStr + wxT("config.xml")))
                {
                    if (data.rfind(endSerializationTag) == std::string::npos)
                        strm << endSerializationTag;
                    boost::archive::xml_iarchive ia(strm);
                    ia >> BOOST_SERIALIZATION_NVP(Config);
                }
                else if (name.Contains(wxT("arrayof")))
                {
                    UTL::BasicVar data = SVZipSerializeSupport::DeserializeFromStringStream(strm);
                    if (!SVZipSerializeSupport::ReadArrayOf(name,Config.Data,data))
                        return retVal;
                }
                else if (name.EndsWith(sepStr + wxT("DATA")))
                {
                    Config.Data = SVZipSerializeSupport::DeserializeFromStringStream(strm);
                }
                else if (name.AfterLast(sep).StartsWith("SITE_"))
                {
                    wxString siteStr = name.AfterLast('_');
                    int siteInt = atoi(siteStr.c_str());
                    UTL::SITE site = (UTL::SITE)siteInt;
                    if (!utl_Sites::ValidLoadedSite(site))
                        continue;

                    UTL::BasicVar data = SVZipSerializeSupport::DeserializeFromStringStream(strm);

                    if (!UTL_SV_Helpers::AssignValueToSite(Config.Data,data,site))
                        return retVal;
                }
                else
                    return retVal;
            }
        }

        retVal.Valid = true;
    }
    catch ( std::exception & ex )
    {
    }
    return retVal;
}

// 144051 vsargsya 2013-05-17
bool SavePlotElementToAwave(const wxString & path, SerializeData & sdata, const plot_element * ptr, wxString& message)
{
	if (ptr == NULL) return false;

	wxString sep(wxFileName::GetPathSeparator());

	try
	{
		SVSerializeData Config(sdata, *ptr);
		wxString filepath = path + sep + Config.Name.c_str() + ".awav";

		if (!SVAwaveSerializeSupport::WriteSVToAwave(filepath, Config.Data))
		{
			message.Append(Config.Name.c_str()+wxString("\n"));
			return false;
		}
	}
	catch (...)
	{
		return false;
	}
	return true;
}

bool SaveToAwave(const wxString & path, const plot_proxy_object * plptr, wxString& message)
{
	if (!plptr) return false;

	try
	{
		SerializeData sdata;

		PlotSerializeData obj(sdata, *plptr);

		SerializeData::plotelements_type::iterator it = sdata.PlotElements().begin(), end = sdata.PlotElements().end();
		for (; it != end; ++it) 
			SavePlotElementToAwave(path, sdata, *it, message);
	}
	catch (std::exception& ex)
	{
		return false;
	}
	return true;
}

bool SaveToAwave(const wxString& path, const workspace_proxy_object *wsptr, wxString& message)
{
	if (!wsptr) return false;

	try
	{
		SerializeData sdata;

		// Plots
		{
			int count = wsptr->NumProxy();
			std::map<int, PlotSerializeData> Plots;
			for (int it = 0; it < count; ++it)
			{
				const plot_proxy_object *ptr = my_remove_const(wsptr)->GetProxy(it);
				if (ptr)
				{
					PlotSerializeData obj(sdata, *ptr);
					Plots.insert(std::make_pair(obj.Handle, obj));
				}
			}
		}
		// Vars
		{
			SerializeData::plotelements_type::iterator it = sdata.PlotElements().begin(), end = sdata.PlotElements().end();
			for (; it != end; ++it)
				SavePlotElementToAwave(path, sdata, *it, message);
		}
	}
	catch (std::exception& ex)
	{
		return false;
	}
	return true;
}

bool SaveToAwave(const wxString& path, IdeApplication& app, wxString& message)
{
	try
	{
		SerializeData sdata;

		// Plots
		{
			int count = app.NumPlots();
			std::map<int, PlotSerializeData> Plots;
			for (int it = 0; it < count; ++it)
			{
				const plot_proxy_object *ptr = app.GetPlotFromIndex(it);
				if (ptr)
				{
					PlotSerializeData obj(sdata, *ptr);
					Plots.insert(std::make_pair(obj.Handle, obj));
				}
			}
		}
		// Vars
		{
			SerializeData::plotelements_type::iterator it = sdata.PlotElements().begin(), end = sdata.PlotElements().end();
			for (; it != end; ++it)
				SavePlotElementToAwave(path, sdata, *it, message);
		}
	}
	catch (std::exception& ex)
	{
		return false;
	}
	return true;
}

// 144051 vsargsya 2013-07-03
bool SavePlotElementToCsv(const wxString & path, const vector<SITE> &plotSites, const wxString& wsName, plot_proxy_object * plptr, const plot_element * ptr, SerializeData & sdata, wxString& message)
{
	if (ptr == NULL) return false;

	wxString sep(wxFileName::GetPathSeparator());

	try
	{
		SVSerializeData Config(sdata, *ptr);
		wxString filepathName = path + sep + wsName + "_" + plptr->GetName() + "_" + Config.Name.c_str() + ".csv";
		const char * xUnit = plptr->GetAxisConfig (UTL::X_PLOT_AXIS ).Units.c_str();
		const char * yUnit = plptr->GetAxisConfig (UTL::Y_PLOT_AXIS ).Units.c_str();
		const char * zUnit = plptr->GetAxisConfig (UTL::Z_PLOT_AXIS ).Units.c_str();

		if (!SVCsvSerializeSupport::WriteSVToCsv(filepathName, plotSites, wsName, plptr->GetName(), xUnit, yUnit, zUnit, Config.Name.c_str(), Config.Data))
		{
			message.Append(Config.Name.c_str()+wxString("\n"));
			return false;
		}
	}
	catch (...)
	{
		return false;
	}
	return true;
}

bool SaveToCsv(const wxString & path, const vector<SITE> &plotSites, const workspace_proxy_object* wsptr, plot_proxy_object * plptr, wxString& message)
{
	if (!plptr) return false;

	try
	{
		SerializeData sdata;

		PlotSerializeData obj(sdata, *plptr);

		SerializeData::plotelements_type::iterator it = sdata.PlotElements().begin(), end = sdata.PlotElements().end();
		for (; it != end; ++it) 
			SavePlotElementToCsv(path, plotSites, wsptr->GetName(), plptr, *it, sdata, message);
	}
	catch (std::exception& ex)
	{
		return false;
	}
	return true;

}

bool SaveToCsv(const wxString & path, const vector<SITE> &plotSites, const workspace_proxy_object * wsptr, wxString& message)
{
	if (!wsptr) return false;

	try
	{
		// Plots
		{
			int count = wsptr->NumProxy();
			std::map<int, PlotSerializeData> Plots;
			for (int it = 0; it < count; ++it)
			{
				plot_proxy_object *plptr = my_remove_const(wsptr)->GetProxy(it);
				if (plptr)
					SaveToCsv(path, plotSites, wsptr, plptr, message);
			}
		}
	}
	catch (std::exception& ex)
	{
		return false;
	}
	return true;
}

bool SaveToCsv(const wxString & path, const vector<SITE> &plotSites, IdeApplication & app, wxString& message)
{
	try
	{
		// Workspaces
		int numWs = app.NumWorkspaces();
		for ( int iWs = 0; iWs < numWs; ++iWs )
		{
			workspace_proxy_object * wsptr = app.GetWorkspaceFromIndex(iWs);
			if ( wsptr )
				SaveToCsv(path, plotSites, wsptr, message);
		}
	}
	catch (std::exception& ex)
	{
		return false;
	}
	return true;
}


