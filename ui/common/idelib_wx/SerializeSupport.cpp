#undef TC
#include <VarSupport.h>
#include <BaseObjSupport.h>
#include <SerializeSupport.h>
#include <templates/VarCommonGeneric.h>
#include <string>
#include <boost/static_assert.hpp>
#include <boost/assign.hpp>
#include <boost/bimap.hpp>
#include "ExternalVarSerializeSupport.h"
#include <boost/archive/archive_exception.hpp>
#include <boost/archive/binary_iarchive.hpp>
#include <boost/archive/binary_oarchive.hpp>
#include <boost/type_traits/is_same.hpp>
#include <boost/type_traits/remove_const.hpp>
#include <boost/mpl/set.hpp>
#include <boost/mpl/has_key.hpp>

// 144051 vsargsya 2013-05-17
#include <wx/txtstrm.h>
#include "UTLAWave.h"
// 144051 vsargsya 2013-07-03
#include "UTLCsv.h"

using namespace std;
using namespace UTL;
using namespace std;


namespace SVZipSerializeSupport
{
    std::string SerializeToString(const UTL::BasicVar & bv)
    {
        std::stringstream varstrm;
        try
        {
            boost::archive::binary_oarchive oa(varstrm);
            oa << bv;
        }
        catch(std::exception & ex)
        {
        }
        return varstrm.str();
    }
    

    UTL::BasicVar DeserializeFromStringStream(std::stringstream & strm)
    {
        UTL::BasicVar retVal(UTL::UTL_VOID);
        try
        {
            boost::archive::binary_iarchive ia(strm);
            ia >> retVal;
        }
        catch(std::exception & ex)
        {
        }
        return retVal;
    }

    bool WriteMultisiteSVToZip(wxZipOutputStream & zip, const wxString & inPath, const UTL::BasicVar & bv)
    {
        char buff[8] = "";
        wxString sep(wxFileName::GetPathSeparator());
        wxString path = inPath +  wxT("SITE_");
    
        int nsites = 0;
        const UTL::SITE *currentSites = utl_Sites::GetLoadedSites( nsites );
        for (int i = 0; i < nsites; i++)
        {
            if (utl_Sites::ValidLoadedSite(currentSites[i]))
            {
                const utl_BasicVar * ptr = CommonGeneric::GetRDPtr<utl_BasicVar>(bv);
                if (ptr)
                {
                    const UTL::BasicVar * svar = ptr->GetSlaveVar(currentSites[i]);
                    if (svar)
                    {
                        snprintf(buff,sizeof(buff),"%i",currentSites[i]);
                        if ( !zip.PutNextEntry(path + wxT(buff)) )
                            return false;
    
                        std::string str = SerializeToString(*svar);
                        zip.Write(str.c_str(),str.length());
                        if ( zip.LastWrite() != str.length() )
                            return false;
                    }
                }
            }
        }
        return true;
    }
    
    bool WriteSinglesiteSVToZip(wxZipOutputStream & zip, const wxString & inPath,  const UTL::BasicVar & bv)
    {
        wxString sep(wxFileName::GetPathSeparator());
        wxString path = inPath + wxT("DATA");
        if ( !zip.PutNextEntry(path) )
            return false;
    
        std::string str = SerializeToString(bv);
        zip.Write(str.c_str(),str.length());
        if ( zip.LastWrite() != str.length() )
            return false;
    
        return true;
    }
    
    bool WriteSVToZip(wxZipOutputStream & zip, const wxString & path,  const UTL::BasicVar & bv)
    {
        try
        {
            if (bv.Valid())
            {
                const utl_StdHdr & hd = CommonGeneric::GetStdHdr(bv);
                if (hd.RD.Type == UTL::SV_ARRAY_OF)
                {
                    wxString sep(wxFileName::GetPathSeparator());
                    wxString arrPath = path + wxT("arrayof") + sep;
                    const utl_BasicArrayOfVarBase * ptr = dynamic_cast<const utl_BasicArrayOfVarBase*>(hd.RD.GetPtr());
                    if (ptr)
                    {
                        bool success = true;
                        char buff[16] = "";
                        int size = ptr->GetSize();
                        for(int it = 0; it < size; ++it)
                        {
                            snprintf(buff,sizeof(buff),"%i",it);
                            UTL::BasicVar var = ptr->GetVar(it);
                            success = WriteSVToZip(zip,arrPath + buff + sep,var);
                            if (!success)
                                return false;
                        }
                        return success;
                    }
                }
                else if (hd.RD.Type != UTL::SV_PIN)
                {
                    switch (hd.RD.Cfg)
                    {
                    case UTL::SV_SCALAR_M:
                    case UTL::SV_ARRAY_M1D:
                    case UTL::SV_ARRAY_M2D:
                    case UTL::SV_ARRAY_M3D:
                    case UTL::SV_LIST_M:
                        return WriteMultisiteSVToZip(zip,path,bv);
                    }
                }
            }
    
            return WriteSinglesiteSVToZip(zip,path,bv);
    
        }
        catch ( std::exception & ex )
        {
            return false;
        }
    }

    bool ReadArrayOf(const wxString & name, UTL::BasicVar & lh, const UTL::BasicVar & rh)
    {
        utl_StdHdr & hd = CommonGeneric::GetStdHdr(lh);
        const utl_StdHdr & ohd = CommonGeneric::GetStdHdr(rh);
        wxChar sep(wxFileName::GetPathSeparator());
        wxString sepStr(wxFileName::GetPathSeparator());
        const wxString arrOf = wxT("arrayof") + sepStr;
    
    
        if (hd.RD.Type != UTL::SV_ARRAY_OF)
            lh = UTL::ArrayOfBasicVar();
    
        wxString path = name.Mid(name.Find(arrOf) + arrOf.Len());
        if (path.IsEmpty())
            return false;
    
        wxString indexStr = path.BeforeFirst(sep);
        wxString rest = path.AfterFirst(sep);
    
        int index = atoi(indexStr.c_str());
    
        UTL::ArrayOfBasicVar & var = reinterpret_cast<UTL::ArrayOfBasicVar &>(lh);
    
        if (var.GetSize() <= index)
            var.Resize(index+1);
    
        UTL::BasicVar & ivar = var[index];
    
        if (rest.Contains(wxT("arrayof")))
        {
            if (!ReadArrayOf(rest,ivar,rh))
                return false;
        }
        else if (rest == wxT("DATA"))
        {
            ivar = rh;
        }
        else if (rest.StartsWith("SITE_"))
        {
            wxString siteStr = rest.AfterLast('_');
            int siteInt = atoi(siteStr.c_str());
            UTL::SITE site = (UTL::SITE)siteInt;
        
            if (!UTL_SV_Helpers::AssignValueToSite(ivar,rh,site))
                return false;
        }
        else
            return false;
    
        return true;
    }
}


// Plot Enum Support

namespace check_plot_enums
{
    // Ensure that the Plot.h enums haven't had new entries added before updating the code below
    // If new entries are added, make sure to update the maps below

    BOOST_STATIC_ASSERT((int)UTL::MAX_PLOT_VIEW_TYPE    == 4);
    BOOST_STATIC_ASSERT((int)UTL::MAX_PLOT_LEGEND       == 9);
    BOOST_STATIC_ASSERT((int)UTL::MAX_PLOT_AXIS_MODE    == 3);
    BOOST_STATIC_ASSERT((int)UTL::MAX_PLOT_BASIC_TYPE   == 6);
    BOOST_STATIC_ASSERT((int)UTL::MAX_PLOT_AXIS         == 3);
    BOOST_STATIC_ASSERT((int)UTL::MAX_PLOT_DISPLAY_TYPE == 23);
}

typedef boost::bimap<UTL::PLOT_VIEW_TYPE,   std::string> PLOT_VIEW_TYPE_MAP_type;
typedef boost::bimap<UTL::PLOT_LEGEND,      std::string> PLOT_LEGEND_MAP_type;
typedef boost::bimap<UTL::PLOT_AXIS_MODE,   std::string> PLOT_AXIS_MODE_MAP_type;
typedef boost::bimap<UTL::PLOT_BASIC_TYPE,  std::string> PLOT_BASIC_TYPE_MAP_type;
typedef boost::bimap<UTL::PLOT_AXIS,        std::string> PLOT_AXIS_MAP_type;
typedef boost::bimap<UTL::PLOT_DISPLAY_TYPE,std::string> PLOT_DISPLAY_TYPE_MAP_type;

// Plot initial view
const PLOT_VIEW_TYPE_MAP_type PLOT_VIEW_TYPE_MAP = boost::assign::list_of<PLOT_VIEW_TYPE_MAP_type::relation>
    (UTL::PLOT_DEFAULT_VIEW,        "UTL::PLOT_DEFAULT_VIEW")
    (UTL::PLOT_TEXT_VIEW,           "UTL::PLOT_TEXT_VIEW")
    (UTL::PLOT_SHEET_VIEW,          "UTL::PLOT_SHEET_VIEW")
    (UTL::PLOT_WAVE_VIEW,           "UTL::PLOT_WAVE_VIEW")
    (UTL::MAX_PLOT_VIEW_TYPE,       "UTL::MAX_PLOT_VIEW_TYPE");

// Legend enable / setting
const PLOT_LEGEND_MAP_type PLOT_LEGEND_MAP = boost::assign::list_of<PLOT_LEGEND_MAP_type::relation>
    (UTL::PLOT_NO_LEGEND,           "UTL::PLOT_NO_LEGEND")
    (UTL::PLOT_LEGEND_TOP,          "UTL::PLOT_LEGEND_TOP")
    (UTL::PLOT_LEGEND_BOT,          "UTL::PLOT_LEGEND_BOT")
    (UTL::PLOT_LEGEND_LEFT,         "UTL::PLOT_LEGEND_LEFT")
    (UTL::PLOT_LEGEND_RIGHT,        "UTL::PLOT_LEGEND_RIGHT")
    (UTL::PLOT_LEGEND_TOP_LEFT,     "UTL::PLOT_LEGEND_TOP_LEFT")
    (UTL::PLOT_LEGEND_TOP_RIGHT,    "UTL::PLOT_LEGEND_TOP_RIGHT")
    (UTL::PLOT_LEGEND_BOT_LEFT,     "UTL::PLOT_LEGEND_BOT_LEFT")
    (UTL::PLOT_LEGEND_BOT_RIGHT,    "UTL::PLOT_LEGEND_BOT_RIGHT")
    (UTL::MAX_PLOT_LEGEND,          "UTL::MAX_PLOT_LEGEND");

// Axis mode setting
const PLOT_AXIS_MODE_MAP_type PLOT_AXIS_MODE_MAP = boost::assign::list_of<PLOT_AXIS_MODE_MAP_type::relation>
    (UTL::PLOT_SCALE_ON_FIRST,      "UTL::PLOT_SCALE_ON_FIRST")
    (UTL::PLOT_AUTO_SCALE,          "UTL::PLOT_AUTO_SCALE")
    (UTL::PLOT_NO_AUTO_SCALE,       "UTL::PLOT_NO_AUTO_SCALE")
    (UTL::MAX_PLOT_AXIS_MODE,       "UTL::MAX_PLOT_AXIS_MODE");

// Overall Plot type
const PLOT_BASIC_TYPE_MAP_type PLOT_BASIC_TYPE_MAP = boost::assign::list_of<PLOT_BASIC_TYPE_MAP_type::relation>
    (UTL::DEFAULT_BASIC_TYPE,       "UTL::DEFAULT_BASIC_TYPE")
    (UTL::WAVEFORM_PLOT,            "UTL::WAVEFORM_PLOT")
    (UTL::WAVEFORM_HISTOGRAM,       "UTL::WAVEFORM_HISTOGRAM")
    (UTL::WAVEFORM_3D,              "UTL::WAVEFORM_3D")
    (UTL::TEXT_PLOT,                "UTL::TEXT_PLOT")
    (UTL::HTML_PLOT,                "UTL::HTML_PLOT")
    (UTL::MAX_PLOT_BASIC_TYPE,      "UTL::MAX_PLOT_BASIC_TYPE");

const PLOT_AXIS_MAP_type PLOT_AXIS_MAP = boost::assign::list_of<PLOT_AXIS_MAP_type::relation>
    (UTL::X_PLOT_AXIS,              "UTL::X_PLOT_AXIS")
    (UTL::Y_PLOT_AXIS,              "UTL::Y_PLOT_AXIS")
    (UTL::Z_PLOT_AXIS,              "UTL::Z_PLOT_AXIS")
    (UTL::MAX_PLOT_AXIS,            "UTL::MAX_PLOT_AXIS");

// Data display selection
const PLOT_DISPLAY_TYPE_MAP_type PLOT_DISPLAY_TYPE_MAP = boost::assign::list_of<PLOT_DISPLAY_TYPE_MAP_type::relation>
    (UTL::DEFAULT_PLOT_TYPE,        "UTL::DEFAULT_PLOT_TYPE")
    (UTL::SCATTER_PLOT,             "UTL::SCATTER_PLOT")
    (UTL::LINE_PLOT,                "UTL::LINE_PLOT")
    (UTL::LINE_SCATTER_PLOT,        "UTL::LINE_SCATTER_PLOT")
    (UTL::STEP_PLOT,                "UTL::STEP_PLOT")
    (UTL::PAIRS_PLUSES_PLOT,        "UTL::PAIRS_PLUSES_PLOT")
    (UTL::PAIRS_CIRCLES_PLOT,       "UTL::PAIRS_CIRCLES_PLOT")
    (UTL::PAIRS_LINE_PLOT,          "UTL::PAIRS_LINE_PLOT")
    (UTL::PAIRS_LINE_PLUSES_PLOT,   "UTL::PAIRS_LINE_PLUSES_PLOT")
    (UTL::PAIRS_LINE_CIRCLES_PLOT,  "UTL::PAIRS_LINE_CIRCLES_PLOT")

    (UTL::SPECTRUM_PLOT,            "UTL::SPECTRUM_PLOT")
    (UTL::HISTOGRAM_PLOT,           "UTL::HISTOGRAM_PLOT")
    (UTL::SCATTER_3D_PLOT,          "UTL::SCATTER_3D_PLOT")
    (UTL::SURFACE_3D_PLOT,          "UTL::SURFACE_3D_PLOT")

    (UTL::BINARY_RADIX,             "UTL::BINARY_RADIX")
    (UTL::OCTAL_RADIX,              "UTL::OCTAL_RADIX")
    (UTL::DECIMAL_RADIX,            "UTL::DECIMAL_RADIX")
    (UTL::HEX_RADIX,                "UTL::HEX_RADIX")
    (UTL::SCIENTIFIC_FORMAT,        "UTL::SCIENTIFIC_FORMAT")
    (UTL::ENGINEERING_FORMAT,       "UTL::ENGINEERING_FORMAT")
    (UTL::VARIABLE_WIDTH,           "UTL::VARIABLE_WIDTH")
    (UTL::FIXED_WIDTH,              "UTL::FIXED_WIDTH")
    (UTL::HTML_STRING,              "UTL::HTML_STRING")
    (UTL::MAX_PLOT_DISPLAY_TYPE,    "UTL::MAX_PLOT_DISPLAY_TYPE");

#ifdef UNUSED_IDE_LIB_CODE
std::string EnumToString(UTL::PLOT_VIEW_TYPE val)
{
    return PLOT_VIEW_TYPE_MAP.left.at(val);
}
#endif // UNUSED_IDE_LIB_CODE

std::string EnumToString(UTL::PLOT_LEGEND val)
{
    return PLOT_LEGEND_MAP.left.at(val);
}

std::string EnumToString(UTL::PLOT_AXIS_MODE val)
{
    return PLOT_AXIS_MODE_MAP.left.at(val);
}

std::string EnumToString(UTL::PLOT_BASIC_TYPE val)
{
    return PLOT_BASIC_TYPE_MAP.left.at(val);
}

#ifdef UNUSED_IDE_LIB_CODE
std::string EnumToString(UTL::PLOT_AXIS val)
{
    return PLOT_AXIS_MAP.left.at(val);
}
#endif // UNUSED_IDE_LIB_CODE

std::string EnumToString(UTL::PLOT_DISPLAY_TYPE val)
{
    return PLOT_DISPLAY_TYPE_MAP.left.at(val);
}

std::string EnumToString(UTL::SV_TYPE val)
{
    return UTL_SV_Helpers::TypeToString(val);
}

std::string EnumToString(UTL::SV_CONFIG val)
{
    return UTL_SV_Helpers::ConfigToString(val);
}


#ifdef UNUSED_IDE_LIB_CODE
template<> UTL::PLOT_VIEW_TYPE StringToEnum<UTL::PLOT_VIEW_TYPE>(const std::string & val)
{
    return PLOT_VIEW_TYPE_MAP.right.at(val);
}
#endif // UNUSED_IDE_LIB_CODE

template<> UTL::PLOT_LEGEND StringToEnum<UTL::PLOT_LEGEND>(const std::string & val)
{
    return PLOT_LEGEND_MAP.right.at(val);
}

template<> UTL::PLOT_AXIS_MODE StringToEnum<UTL::PLOT_AXIS_MODE>(const std::string & val)
{
    return PLOT_AXIS_MODE_MAP.right.at(val);
}

template<> UTL::PLOT_BASIC_TYPE StringToEnum<UTL::PLOT_BASIC_TYPE>(const std::string & val)
{
    return PLOT_BASIC_TYPE_MAP.right.at(val);
}

#ifdef UNUSED_IDE_LIB_CODE
template<> UTL::PLOT_AXIS StringToEnum<UTL::PLOT_AXIS>(const std::string & val)
{
    return PLOT_AXIS_MAP.right.at(val);
}
#endif // UNUSED_IDE_LIB_CODE

template<> UTL::PLOT_DISPLAY_TYPE StringToEnum<UTL::PLOT_DISPLAY_TYPE>(const std::string & val)
{
    return PLOT_DISPLAY_TYPE_MAP.right.at(val);
}

template<> UTL::SV_TYPE StringToEnum<UTL::SV_TYPE>(const std::string & val)
{
    return UTL_SV_Helpers::StringToType(val);
}

template<> UTL::SV_CONFIG StringToEnum<UTL::SV_CONFIG>(const std::string & val)
{
    return UTL_SV_Helpers::StringToConfig(val);
}

// From http://www.cplusplus.com/forum/general/10898

inline std::string ToBinary(unsigned n)
{
    const size_t size = sizeof(n) * 8;
    char result[size];

    unsigned index = size;
    do
    {
        result[--index] = '0' + (n & 1);
    }
    while (n >>= 1);

    return std::string(result + index,result + size);
}

template<class T, UTL::PLOT_DISPLAY_TYPE Type, class Enable = void> struct value_formatter_impl
{
    static void apply(std::stringstream & strm, T val, const FormatValueConfig &)
    {
        strm << val;
    }
};

// Bools
template<> struct value_formatter_impl<bool, UTL::VARIABLE_WIDTH, void>
{
    static void apply(std::stringstream & strm, bool val, const FormatValueConfig &)
    {
        strm.setf(std::ios::boolalpha);
        strm << val;
    }
};

// Doubles
template<> struct value_formatter_impl<double, UTL::SCIENTIFIC_FORMAT, void>
{
    static void apply(std::stringstream & strm, double val, const FormatValueConfig &)
    {
        strm.setf(std::ios::scientific);
        strm << val;
    }
};

template<> struct value_formatter_impl<double, UTL::ENGINEERING_FORMAT, void>
{
    static void apply(std::stringstream & strm, double val, const FormatValueConfig &)
    {
        strm.setf ( std::ios::fixed | std::ios::showpoint );
        strm << val;
    }
};

// Unsigned/Int
namespace mpl = boost::mpl;
typedef mpl::set<int,unsigned> int_set_type;

template<class T> struct value_formatter_impl<T, UTL::BINARY_RADIX, typename boost::enable_if<mpl::has_key<int_set_type,T> >::type>
{
    static void apply(std::stringstream & strm, T val, const FormatValueConfig & cfg)
    {
	if (cfg.Width > 0)
	    strm.fill( '0' );
        strm << ToBinary((unsigned)val) << "!b";
    }
};

template<class T> struct value_formatter_impl<T, UTL::OCTAL_RADIX, typename boost::enable_if<mpl::has_key<int_set_type,T> >::type>
{
    static void apply(std::stringstream & strm, T val, const FormatValueConfig &)
    {
        strm << std::oct << val;
    }
};

template<class T> struct value_formatter_impl<T, UTL::DECIMAL_RADIX, typename boost::enable_if<mpl::has_key<int_set_type,T> >::type>
{
    static void apply(std::stringstream & strm, T val, const FormatValueConfig &)
    {
        strm << std::dec << val;
    }
};

template<class T> struct value_formatter_impl<T, UTL::HEX_RADIX, typename boost::enable_if<mpl::has_key<int_set_type,T> >::type>
{
    static void apply(std::stringstream & strm, T val, const FormatValueConfig & cfg)
    {
	if (cfg.Width > 0)
	    strm.fill( '0' );
        strm << std::hex << val << "!h";
    }
};

template<class T>
std::string value_formatter(T val, const FormatValueConfig & cfg)
{
    typedef typename boost::remove_const<T>::type Type;

    std::stringstream strm;

    // Fixed width value or 0 for auto (Def: From UIPlotDefaults )
    // Do not use for bools:
    if ( !boost::is_same<Type,bool>::value && cfg.Width > 0 )
        strm.width(cfg.Width);

    // Set precision for doubles
    if ( boost::is_same<Type,double>::value && cfg.Precision > 0 )
        strm.precision (cfg.Precision); // precision if applicable (Def:  From UIPlotDefaults )

    switch ( cfg.Type )
    {
    // Text: Binary integer / unsigned
    case UTL::BINARY_RADIX:
        value_formatter_impl<T,UTL::BINARY_RADIX>::apply(strm,val,cfg);
        break;

    // Text: Octal integer / unsigned
    case UTL::OCTAL_RADIX:
        value_formatter_impl<T,UTL::OCTAL_RADIX>::apply(strm,val,cfg);
        break;

    // Text: Decimal integer / unsigned
    case UTL::DECIMAL_RADIX:
        value_formatter_impl<T,UTL::DECIMAL_RADIX>::apply(strm,val,cfg);
        break;

    // Text: Hexadecimal integer / unsigned
    case UTL::HEX_RADIX:
        value_formatter_impl<T,UTL::HEX_RADIX>::apply(strm,val,cfg);
        break;

    // Text: Scientific float
    case UTL::SCIENTIFIC_FORMAT:
        value_formatter_impl<T,UTL::SCIENTIFIC_FORMAT>::apply(strm,val,cfg);
        break;

    // Text: Engineering format with units
    case UTL::ENGINEERING_FORMAT:
        value_formatter_impl<T,UTL::ENGINEERING_FORMAT>::apply(strm,val,cfg);
        break;

    // Text: Variable width string
    case UTL::VARIABLE_WIDTH:
        value_formatter_impl<T,UTL::VARIABLE_WIDTH>::apply(strm,val,cfg);
        break;

    // Text: Fixed width string
    case UTL::FIXED_WIDTH:
        value_formatter_impl<T,UTL::FIXED_WIDTH>::apply(strm,val,cfg);
        break;

    // Text: HTML formatted string
    case UTL::HTML_STRING:
        value_formatter_impl<T,UTL::HTML_STRING>::apply(strm,val,cfg);
        break;

    default:
        strm << val;
    };

    if ( !cfg.Units.empty() ) // Unit string for axis (Def: "")
        strm << cfg.Units;
    return strm.str();
}

#ifdef UNUSED_IDE_LIB_CODE
std::string FormatValue(int val, const FormatValueConfig & cfg)
{
    return value_formatter(val,cfg);
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
std::string FormatValue(unsigned val, const FormatValueConfig & cfg)
{
    return value_formatter(val,cfg);
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
std::string FormatValue(bool val, const FormatValueConfig & cfg)
{
    return value_formatter(val,cfg);
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
std::string FormatValue(double val, const FormatValueConfig & cfg)
{
    return value_formatter(val,cfg);
}
#endif // UNUSED_IDE_LIB_CODE

// 144051 vsargsya 2013-05-17
namespace SVAwaveSerializeSupport
{
	bool WriteSVToAwave(const wxString & filePath,  const UTL::BasicVar & bv)
	{
		if (!bv.Valid())
			return false;

		const utl_StdHdr & hd = CommonGeneric::GetStdHdr(bv);
		SV_TYPE      bv_type = hd.RD.Type;
		SV_CONFIG    bv_config = hd.RD.Cfg;

		switch (bv_type) 
		{
		case SV_UINT:
			switch (bv_config) 
			{
			case SV_ARRAY_S1D:
				{
					UnsignedS1D var = bv.GetUnsignedS1D();
					FloatS	SampleInterval( 1.0 );
					UTLAWave::Write(filePath.c_str(), UTLAWave::RRect, var, SampleInterval);
				}
				break;
			case SV_ARRAY_M1D:
				{
					UnsignedM1D var = bv.GetUnsignedM1D();
					FloatM	SampleInterval( 1.0 );
					UTLAWave::Write(filePath.c_str(), UTLAWave::RRect, var, SampleInterval);
				}
				break;
			default:
				return false;
				break;
			}
			break;
		case SV_FLOAT:
			switch (bv_config) 
			{
			case SV_ARRAY_S1D:
				{
					FloatS1D var = bv.GetFloatS1D();
					FloatS	SampleInterval( 1.0 );
					UTLAWave::Write(filePath.c_str(), UTLAWave::RRect, var, SampleInterval);
				}
				break;
			case SV_ARRAY_M1D:
				{
					FloatM1D var = bv.GetFloatM1D();
					FloatM	SampleInterval( 1.0 );
					UTLAWave::Write(filePath.c_str(), UTLAWave::RRect, var, SampleInterval);
				}
				break;
			default:
				return false;
				break;
			}
			break;
		default:
			return false;
			break;
		}
		return true;
	}
}

// 144051 vsargsya 2013-07-03
namespace SVCsvSerializeSupport
{
    bool WriteSVToCsv(const wxString & filePath, const vector<UTL::SITE> &plotSites,  const char* wsName, const char* plotName, 
					  const char* xUnit, const char* yUnit, const char* zUnit,
					  const char* variableName, const UTL::BasicVar & bv)
    {
		if (!bv.Valid())
			return false;

        try
        {
			const utl_StdHdr & hd = CommonGeneric::GetStdHdr(bv);
			SV_TYPE      bv_type = hd.RD.Type;
			SV_CONFIG    bv_config = hd.RD.Cfg;

			if (hd.RD.Type == UTL::SV_ARRAY_OF)
			{
				const utl_BasicArrayOfVarBase * ptr = dynamic_cast<const utl_BasicArrayOfVarBase*>(hd.RD.GetPtr());
				if (ptr)
				{
					int size = ptr->GetSize();
					for(int it = 0; it < size; ++it)
					{
						UTL::BasicVar var = ptr->GetVar(it);
						if (!WriteSVToCsv(filePath, plotSites,  wsName, plotName,xUnit, yUnit, zUnit, variableName, var))
							return false;
					}
					return true;
				}
			}
			else 
			{
				switch (bv_type) 
				{
				case SV_BOOL:
					switch (bv_config) 
					{
					case SV_ARRAY_S1D:
						{
							BoolS1D var = bv.GetBoolS1D();
							UTLCsv::Write(filePath.c_str(), wsName, plotName, xUnit, yUnit, zUnit, variableName, var);
						}
						break;
					case SV_ARRAY_S2D:
						{
							BoolS2D var = bv.GetBoolS2D();
							UTLCsv::Write(filePath.c_str(), wsName, plotName, xUnit, yUnit, zUnit, variableName, var);
						}
						break;
					case SV_ARRAY_M1D:
						{
							BoolM1D var = bv.GetBoolM1D();
							UTLCsv::Write(filePath.c_str(), plotSites, wsName, plotName, xUnit, yUnit, zUnit, variableName, var);
						}
						break;
					case SV_ARRAY_M2D:
						{
							BoolM2D var = bv.GetBoolM2D();
							UTLCsv::Write(filePath.c_str(), plotSites, wsName, plotName, xUnit, yUnit, zUnit, variableName, var);
						}
						break;
					}
					break;
				case SV_FLOAT:
					switch (bv_config) 
					{
					case SV_ARRAY_S1D:
						{
							FloatS1D var = bv.GetFloatS1D();
							UTLCsv::Write(filePath.c_str(), wsName, plotName, xUnit, yUnit, zUnit, variableName, var);
						}
						break;
					case SV_ARRAY_S2D:
						{
							FloatS2D var = bv.GetFloatS2D();
							UTLCsv::Write(filePath.c_str(), wsName, plotName, xUnit, yUnit, zUnit, variableName, var);
						}
						break;
					case SV_ARRAY_M1D:
						{
							FloatM1D var = bv.GetFloatM1D();
							UTLCsv::Write(filePath.c_str(), plotSites, wsName, plotName, xUnit, yUnit, zUnit, variableName, var);
						}
						break;
					case SV_ARRAY_M2D:
						{
							FloatM2D var = bv.GetFloatM2D();
							UTLCsv::Write(filePath.c_str(), plotSites, wsName, plotName, xUnit, yUnit, zUnit, variableName, var);
						}
						break;
					}
					break;
				case SV_INT:
					switch (bv_config) 
					{
					case SV_ARRAY_S1D:
						{
							IntS1D var = bv.GetIntS1D();
							UTLCsv::Write(filePath.c_str(), wsName, plotName, xUnit, yUnit, zUnit, variableName, var);
						}
						break;
					case SV_ARRAY_S2D:
						{
							IntS2D var = bv.GetIntS2D();
							UTLCsv::Write(filePath.c_str(), wsName, plotName, xUnit, yUnit, zUnit, variableName, var);
						}
						break;
					case SV_ARRAY_M1D:
						{
							IntM1D var = bv.GetIntM1D();
							UTLCsv::Write(filePath.c_str(), plotSites, wsName, plotName, xUnit, yUnit, zUnit, variableName, var);
						}
						break;
					case SV_ARRAY_M2D:
						{
							IntM2D var = bv.GetIntM2D();
							UTLCsv::Write(filePath.c_str(), plotSites, wsName, plotName, xUnit, yUnit, zUnit, variableName, var);
						}
						break;
					}
					break;
				case SV_UINT:
					switch (bv_config) 
					{
					case SV_ARRAY_S1D:
						{
							UnsignedS1D var = bv.GetUnsignedS1D();
							UTLCsv::Write(filePath.c_str(), wsName, plotName, xUnit, yUnit, zUnit, variableName, var);
						}
						break;
					case SV_ARRAY_S2D:
						{
							UnsignedS2D var = bv.GetUnsignedS2D();
							UTLCsv::Write(filePath.c_str(), wsName, plotName, xUnit, yUnit, zUnit, variableName, var);
						}
						break;
					case SV_ARRAY_M1D:
						{
							UnsignedM1D var = bv.GetUnsignedM1D();
							UTLCsv::Write(filePath.c_str(), plotSites, wsName, plotName, xUnit, yUnit, zUnit, variableName, var);
						}
						break;
					case SV_ARRAY_M2D:
						{
							UnsignedM2D var = bv.GetUnsignedM2D();
							UTLCsv::Write(filePath.c_str(), plotSites, wsName, plotName, xUnit, yUnit, zUnit, variableName, var);
						}
						break;
					}
					break;
				default:
					return false;
				}
			}
        }
        catch ( std::exception & ex )
        {
            return false;
        }
		return true;
    }
}

