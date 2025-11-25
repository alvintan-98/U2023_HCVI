#include <boost/test/unit_test.hpp>
#include "UipcInterfaces.h"
#include "ubi/SpecInterface.h"
#include <vector>

using namespace std;
using namespace LTXC::UBI;

// Test of the Spec API.
// Only GetData is being tested at this time because that is all that is being used


ostream& operator<< (ostream& out, LTXC::UBI::CategoryValue& value) 
{
    out << value.Value.Range << (value.IsInherited ? ":I" : "");
    return out;
}

ostream& operator<< (ostream& out, LTXC::UBI::Parameter& param) 
{
    if (param.IsBlankRow)
        out << "blank";
    else
    {
        out << param.Name << " " << param.Comment;
        if (!param.Selected.Value.Range.empty())
            out << " selected:" << param.Selected;
        if (!param.Measured.Value.Range.empty())
            out << " measured:" << param.Measured;
        out << " category values ";
        for (auto x : param.CategoryValues)
        {
            out << "{";
            if (!x.Min.Value.Range.empty())
                out << " min:" << x.Min;
            if (!x.Max.Value.Range.empty())
                out << " max:" << x.Max;
            if (!x.Typ.Value.Range.empty())
                out << " typ:" << x.Typ;
            out << "}";
        }
    }
    out << endl;
    return out;
}


void UBISpecTest()
{
    try
    {
        UipcInterfaces& interface = UipcInterfaces::instance();
        BOOST_CHECK_EQUAL("Spec", interface.baseSymbolLookup().GetBaseSymbolTypeName(UBISpec::uipcClassId));
        vector<UBIReference> specs = interface.baseSymbolLookup().GetBaseSymbolList(UBISpec::uipcClassId);
        set<string> expectedSpecNames = { "AC_spec_table", "DC_spec_table", "Globals" };
        set<string> actualSpecNames;
        for (auto entry : specs)
        {
            actualSpecNames.insert(entry.Name);
            if (entry.Name == "AC_spec_table")
            {
                UBISpec spec(static_cast<UBISpec>(entry.Object));
                 AllSpecData specData = spec.GetData(LTXC::UBI::GetDataContext());

                // Spot check some things
                set<string> expectedAcSpecCategories = { "High_7MHz", "High_5MHz", "High_4MHz", "Low_speed" };
                set<string> actualAcSpecCategories;
                set<string> expectedAcSpecParameters = { "Per", "T0", "T1", "T1_dc", "PW", "Tanchor", "Tpd", "Tpd_dc", "Ts", "Th", "Strobe_end", "Strobe_end_dc", "Tpz", "Tpz_dc", "Ton", "Toff", "Tbus_width" };
                set<string> actualAcSpecParameters;
                set<string> expectedAcMasks = { "AC_typical" };
                set<string> actualAcMasks;

                for (auto x : specData.CatNames)
                    actualAcSpecCategories.insert(x);

                BOOST_CHECK_EQUAL_COLLECTIONS(expectedAcSpecCategories.begin(), expectedAcSpecCategories.end(), actualAcSpecCategories.begin(), actualAcSpecCategories.end());

                for (auto x : specData.Parameters)
                    actualAcSpecParameters.insert(x.Name);
                BOOST_CHECK_EQUAL_COLLECTIONS(expectedAcSpecParameters.begin(), expectedAcSpecParameters.end(), actualAcSpecParameters.begin(), actualAcSpecParameters.end());

                SpecMasks specMasks = spec.GetMasksOfSpec();
                for (auto x : specMasks.Masks)
                    actualAcMasks.insert(x);
                BOOST_CHECK_EQUAL_COLLECTIONS(expectedAcMasks.begin(), expectedAcMasks.end(), actualAcMasks.begin(), actualAcMasks.end());

                vector<string> expectedACParams = {
                    "Per Period selected:140ns category values { typ:140ns}{ typ:200ns}{ typ:250ns}{ typ:1us}",
                    "T0 Anchor selected:0s category values { typ:0s}{ typ:0s:I}{ typ:0s:I}{ typ:0s:I}",
                    "T1 Clock rising edge selected:46.666667ns category values { typ:46.666667ns}{ typ:66.666667ns:I}{ typ:83.333333ns:I}{ typ:500ns}",
                    "T1_dc Clock rising edge dc selected:46.666667ns category values { typ:46.666667ns}{ typ:66.666667ns:I}{ typ:83.333333ns:I}{ typ:400ns}",
                    "PW Clock width selected:46.666667ns category values { typ:46.666667ns}{ typ:66.666667ns:I}{ typ:83.333333ns:I}{ typ:166.666667ns}",
                    "Tanchor Offset from T0 selected:14ns category values { typ:14ns}{ typ:20ns:I}{ typ:25ns:I}{ typ:20ns}",
                    "Tpd Propagation delay selected:49ns category values { typ:49ns}{ typ:70ns:I}{ typ:87.5ns:I}{ typ:333.333333ns}",
                    "Tpd_dc Propagation delay dc selected:49ns category values { typ:49ns}{ typ:70ns:I}{ typ:87.5ns:I}{ typ:200ns}",
                    "Ts Setup selected:21ns category values { min:-3.5ns max:3.5ns typ:21ns}{ min:-5ns:I max:5ns:I typ:30ns:I}{ min:-12.5ns max:6.25ns:I typ:37.5ns:I}{ min:-5ns max:5ns typ:300ns}",
                    "Th Hold selected:14ns category values { min:0s max:7ns typ:14ns}{ min:0s:I max:10ns:I typ:20ns:I}{ min:0s:I max:12.5ns:I typ:25ns:I}{ min:0s:I max:10ns typ:100ns:I}",
                    "Strobe_end Window strobe end edge selected:77ns category values { typ:77ns}{ typ:110ns:I}{ typ:137.5ns:I}{ typ:400ns}",
                    "Strobe_end_dc Window strobe end edge dc selected:77ns category values { typ:77ns}{ typ:110ns:I}{ typ:137.5ns:I}{ typ:210ns}",
                    "Tpz Tristate delay selected:70ns category values { typ:70ns}{ typ:100ns:I}{ typ:125ns:I}{ typ:333.333333ns}",
                    "Tpz_dc Tristate delay dc selected:70ns category values { typ:70ns}{ typ:100ns:I}{ typ:125ns:I}{ typ:200ns}",
                    "Ton Driver turn on time selected:42ns category values { typ:42ns}{ typ:60ns:I}{ typ:75ns:I}{ typ:100ns}",
                    "Toff Driver turn off selected:93.333333ns category values { typ:93.333333ns}{ typ:133.333333ns:I}{ typ:166.666667ns:I}{ typ:100ns}",
                    "Tbus_width Bus pulse width selected:15ns category values { min:0s max:15ns}{ min:0s:I max:20ns}{ min:0s:I max:25ns}{ min:0s:I max:100ns}"};

                
                ostringstream message;
                BOOST_CHECK_EQUAL (expectedACParams.size(), specData.Parameters.size());
                int count = min(expectedACParams.size(), specData.Parameters.size());
                for (int i = 0; i < count; ++i)
                {
                    ostringstream actualACParam;
                    actualACParam << specData.Parameters[i];
                    BOOST_CHECK_EQUAL(expectedACParams[i] + '\n', actualACParam.str());
                }
            }
        }
        BOOST_CHECK_EQUAL_COLLECTIONS(expectedSpecNames.begin(), expectedSpecNames.end(), actualSpecNames.begin(), actualSpecNames.end());
    }
    catch (std::exception& e)
    {
        ostringstream errMsg;
        errMsg << "Error in " << __FUNCTION__ << " " << e.what();
        BOOST_ERROR(errMsg.str());
    }
}