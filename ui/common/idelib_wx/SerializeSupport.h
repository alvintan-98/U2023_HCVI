#pragma once
#include <vector>
#include <sstream>
#include <wx/string.h>
#include <wx/zipstrm.h>
#include <UTL_OA_Plot.h>
// 144051 vsargsya 2013-07-03

namespace UTL
{
    class BasicVar;
}

namespace SVZipSerializeSupport
{
    std::string SerializeToString(const UTL::BasicVar & bv);
    UTL::BasicVar DeserializeFromStringStream(std::stringstream & strm);

    bool WriteSVToZip(wxZipOutputStream & zip, const wxString & path,  const UTL::BasicVar & bv);
    bool ReadArrayOf(const wxString & name, UTL::BasicVar & lh, const UTL::BasicVar & rh);
}

// 144051 vsargsya 2013-05-17
namespace SVAwaveSerializeSupport
{
    bool WriteSVToAwave(const wxString & filePath,  const UTL::BasicVar & bv);
}

// 144051 vsargsya 2013-07-03
namespace SVCsvSerializeSupport
{
    bool WriteSVToCsv(const wxString & filePath, const std::vector<UTL::SITE> &plotSites,  const char* wsName, const char* plotName, 
					  const char* xUnit, const char* yUnit, const char* zUnit,
					  const char* variableName, const UTL::BasicVar & bv);
}


// Plot enum support
#ifdef UNUSED_IDE_LIB_CODE
std::string EnumToString(UTL::PLOT_VIEW_TYPE);
#endif // UNUSED_IDE_LIB_CODE
std::string EnumToString(UTL::PLOT_LEGEND);
std::string EnumToString(UTL::PLOT_AXIS_MODE);
std::string EnumToString(UTL::PLOT_BASIC_TYPE);
#ifdef UNUSED_IDE_LIB_CODE
std::string EnumToString(UTL::PLOT_AXIS);
#endif // UNUSED_IDE_LIB_CODE
std::string EnumToString(UTL::PLOT_DISPLAY_TYPE);
std::string EnumToString(UTL::SV_TYPE);
std::string EnumToString(UTL::SV_CONFIG);

template<class T> T StringToEnum(const std::string &);


// Value formatting code to format arithmetic values:
struct FormatValueConfig
{
    UTL::PLOT_DISPLAY_TYPE Type;
    int Width, Precision;
    std::string Units;

    FormatValueConfig(UTL::PLOT_DISPLAY_TYPE iType,
                 int iWidth, int iPrecision,
                 std::string iUnits) :
        Type(iType),
        Width(iWidth),Precision(iPrecision),
        Units(iUnits)
    {
    }

    template<class T>
    FormatValueConfig(const T & ot)
    {
        Type = ot.Type;
        Width = ot.Width;
        Precision = ot.Precision;
        Units = ot.Units;
    }

    template<class T>
    FormatValueConfig & operator =(const T & ot)
    {
        Type = ot.Type;
        Width = ot.Width;
        Precision = ot.Precision;
        Units = ot.Units;
        return *this;
    }
};

template<class T>
std::string FormatValue(const T  & val, const FormatValueConfig &)
{
    std::stringstream strm;
    strm << val;
    return strm.str();
}

#ifdef UNUSED_IDE_LIB_CODE
std::string FormatValue(int,        const FormatValueConfig &);
#endif // UNUSED_IDE_LIB_CODE
#ifdef UNUSED_IDE_LIB_CODE
std::string FormatValue(unsigned,   const FormatValueConfig &);
#endif // UNUSED_IDE_LIB_CODE
#ifdef UNUSED_IDE_LIB_CODE
std::string FormatValue(bool,       const FormatValueConfig &);
#endif // UNUSED_IDE_LIB_CODE
#ifdef UNUSED_IDE_LIB_CODE
std::string FormatValue(double,     const FormatValueConfig &);
#endif // UNUSED_IDE_LIB_CODE

