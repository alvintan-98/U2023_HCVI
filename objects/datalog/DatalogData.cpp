#include <TestProg.hxx>
#include <Device.hxx>
#include <RunTimeData.hxx>
#include <EVO_CTest.hxx>
#include <UtlDatalogData.h>
#include <DatalogData.h>
#include <UTL_UTest.h>
#include <math.h>
#include <dev/PinSupport.h>
#include <VarSupport.h>
#include <templates/Traits.h>
#include <boost/algorithm/minmax_element.hpp>
#include <UtlDatalogMethod.h>
#include <boost/container/flat_set.hpp>
#include <boost/container/flat_map.hpp>
#include "CommonDatalogUtils.h"
#include "ExternalVarSupport.h"
#include "BaseObjSupport.h"
#include "classlib/tester.hxx"
#include <sys/param.h>
#include <libxml/xmlreader.h>
#include <libxml/parser.h>
#include <libxml/xpath.h>


namespace UTL_SV_Helpers {
    // These are defined in /vobs/vars/common/ExternalSupport.cpp - TM_RESULT cannot be included into ExternalVarSupport.h
    extern int GetPointersForSite(const UTL::BasicVar &bv, const UTL::SITE &site, const UTL::TM_RESULT *& start, const UTL::TM_RESULT *& end);
    extern std::vector<UTL::TM_RESULT> GetSiteData(const UTL::TMResultM &val);
};

using namespace UTL;
using namespace std;
using namespace LTXC::Datalog;


void UTL_UpdateCachedPinGroupInfo(const PinML &pins);   // forward reference

namespace { // local function
  inline void addString(std::string &str, const char *name)
  {
      if (name) {
          if (!str.empty())
              str += "/";
          str += name;
      }
  }

  inline const char *getTestName(const UTL_UTest *utest)
  {
    const char *name = utest->GetDisplayName();
    return (name ? name : "");
  }
}

//====================================================================
//=======================   USER SECTION   ===========================
//====================================================================

DatalogData::DatalogData()
{
    utlData = new UTLDatalogData;
}


DatalogData::~DatalogData()
{
    delete utlData;
}

const Sites &DatalogData::GetDlogSites() const
{
    return utlData -> GetDlogSites();
}
    
const StringS &DatalogData::GetTestName() const
{
    return utlData -> GetTestName();
}

const StringS &DatalogData::GetBlockName() const
{
    return utlData -> GetBlockName();
}

time_t DatalogData::GetDatalogTime() const
{
    return utlData -> GetDatalogTime();
}

void DatalogData::AppendPinNameToTestText(const UTL::PinML &Pins,  UTL::StringS &TestText)
{
    std::string str;
    str = (const char *)TestText;
    if (Pins.Valid() && (Pins.GetNumPins() == 1)) {
	StringS tmpName = Pins[0].GetName();
	const char *pname = tmpName;
	if (pname != NULL) {
	    str += "/";
	    str += pname;
	}
    }
    TestText = str.c_str();
}

void DatalogData::AppendPinNameToTestText(const UTL::StringS &pin_name, UTL::StringS &test_text)
{
    if (pin_name != "") {
	test_text += "/";
	test_text += pin_name;
    }
}


//====================================================================
//=======================   INTERNAL SECTION   =======================
//====================================================================

UTLDatalogData::UTLDatalogData() : DlogSites(), TestName(), BlockName(), DatalogTime()
{
    DlogSites = ActiveSites;
    DatalogTime = time(NULL);
    EVO_FlowNode *FN = ev_RunTime.GetEVOFlowNode();
    if (FN == NULL)
        return;

    UTL_UTest *test_obj = (UTL_UTest *)FN->GetExecuteObj();
    if (test_obj == NULL)
        return;

    switch (test_obj->GetType()) {
        case EV_UTEST: {
            TestName = getTestName(test_obj);
            UUT_Block *block = ev_RunTime.GetActiveTestBlock();
            if (block != NULL)
                BlockName = block->GetTitle();
            break;
        }

        case EV_CTEST:
            if (ev_RunTime.GetActiveSection() >= 0) {
                int testIdx = ev_RunTime.GetActiveSectionTest();
                if (testIdx >= 0) { // entry/exit objects
                    TestName = ((EVO_CTest *)test_obj)->GetTestName(ev_RunTime.GetActiveSection(), testIdx);
                    break;
                }
                UUT_Block *block = ev_RunTime.GetActiveTestBlock();
                if (block) {
                    BlockName = block->GetTitle();
                    const UTL_UTest *parent = block->GetParent();
                    if (parent)
                        TestName = getTestName(parent);
                    break;
                }
            }
            TestName = getTestName(test_obj);
            break;

        default:
            break;
    }
}


UTLDatalogData::~UTLDatalogData()
{
}

const Sites &UTLDatalogData::GetDlogSites() const
{
    return DlogSites;
}

const StringS &UTLDatalogData::GetTestName() const
{
    return TestName;
}

const StringS &UTLDatalogData::GetBlockName() const
{
    return BlockName;
}

const time_t UTLDatalogData::GetDatalogTime() const
{
    return DatalogTime;
}
//====================================================================
//=======================   USER CONTENT DATA   ======================
//====================================================================


bool DigitalPatternPinStruct::StuffPassFailString(StringS &str, SITE site, int cycle_index, char PassChar, char FailChar) const
{
    bool stat = false;
    if ((cycle_index >= 0) && (cycle_index < NumRecords[site]) && (cycle_index < HeaderPinIndex[site].GetSize(0)) && (HeaderPinIndex[site][cycle_index].GetSize(1) > 0) && Pins.Valid()) {
        char buff[16384];
        int nslice = HeaderPinIndex[site].GetSize(1);
        std::vector<int> hdr_indexes(nslice, -1);
        std::vector<bool> pat_header(nslice, true);
        bool hdrs_good = true;
        int si;
        for (si = 0; si < nslice; si++) {
            int hdr_index = HeaderPinIndex[site][cycle_index][si];
            if (hdr_index <= ~1) {
                hdr_index = ~hdr_index;
                pat_header[si] = false;
            }
            if ((hdr_index >= 1) && (hdr_index < HeaderPins.GetSize()) && HeaderPins[hdr_index].Valid()) 		// unique signal header pins
                hdr_indexes[si] = hdr_index;
            else
                hdrs_good = false;
        }
        if (hdrs_good) {
        int total_hpins = 0;
        int npins = Pins.GetNumPins();
        int offs = 0;
            boost::container::flat_set<int> hdrs_done;
        for (si = 0; si < nslice; si++) {
                auto indx = hdr_indexes[si];
                auto pair = hdrs_done.insert(indx);
                if (pair.second) {
                    const PinML HPins = HeaderPins[indx];
                int nhpins = HPins.GetNumPins();
                BoolS1D AStat = PinStatus[site][cycle_index];
                for (int ii = 0; ii < nhpins; ii++) {
                    int pos = Pins.Find(HPins[ii]);
                    if ((pos >= 0) && (pos < npins))
                        buff[offs++] = (pat_header[si] == false) ? '?' : (AStat[pos] == false) ? FailChar : PassChar;
                    else	
                        buff[offs++] = PassChar;
                }
                total_hpins += nhpins;
            }
        }
        buff[total_hpins] = '\0';
	}
	else {											// default pins
	    int npins = Pins.GetNumPins();
	    BoolS1D AStat = PinStatus[site][cycle_index];
	    for (int ii = 0; ii < npins; ii++)
		buff[ii] = (AStat[ii] == false) ? FailChar : PassChar;
	    buff[npins] = '\0';
	}
	str = buff;
	stat = true;
    }
    return stat;
}

bool DigitalPatternPinStruct::StuffComplexString(StringS &str, SITE site, int cycle_index) const
{
    bool stat = false;
    if ((cycle_index >= 0) && (cycle_index < NumRecords[site]) && (cycle_index < HeaderPinIndex[site].GetSize(0)) && (HeaderPinIndex[site][cycle_index].GetSize(1) > 0) && Pins.Valid()) {
        int nslice = HeaderPinIndex[site].GetSize(1);
        std::vector<int> hdr_indexes(nslice, -1);
        std::vector<bool> pat_header(nslice, true);
        bool hdrs_good = true;
        int si;
        for (si = 0; si < nslice; si++) {
            int hdr_index = HeaderPinIndex[site][cycle_index][si];
            if (hdr_index <= ~1) {
                hdr_index = ~hdr_index;
                pat_header[si] = false;
            }
            if ((hdr_index >= 1) && (hdr_index < HeaderPins.GetSize()) && HeaderPins[hdr_index].Valid()) 		// unique signal header pins
                hdr_indexes[si] = hdr_index;
            else
                hdrs_good = false;
        }
        if (hdrs_good) {
            char buff[16384];
            int total_hpins = 0;
	    StringS DLC = DatalogChar[site][cycle_index];
	    int npins = DLC.Length();
            int offs = 0;
            boost::container::flat_set<int> hdrs_done;
            for (si = 0; si < nslice; si++) {
                auto indx = hdr_indexes[si];
                auto pair = hdrs_done.insert(indx);
                if (pair.second) {
                    const PinML HPins = HeaderPins[indx];
                    int nhpins = HPins.GetNumPins();
                    for (int ii = 0; ii < nhpins; ii++) {
                        int pos = Pins.Find(HPins[ii]);
                        if ((pos >= 0) && (pos < npins))
                            buff[offs++] = (pat_header[si] == false) ? '?' : DLC[pos];		// if header was less than -1 then show ? character
                        else	
                            buff[offs++] = '.';
                    }
                    total_hpins += nhpins;
                }
            }
            buff[total_hpins] = '\0';
	    str = buff;
	}
	else
	    str = DatalogChar[site][cycle_index];
	stat = true;
    }
    return stat;
}

bool DigitalPatternPinStruct::StuffComplexString(StringS &str, SITE site, int cycle_index, const StringS &enhanced_chars) const
{
    if (StuffComplexString(str, site, cycle_index)) {
        static const char *orig_chars = "LHMV";
        int nchars = strlen(orig_chars);
        if (enhanced_chars.Length() < nchars)
            nchars = enhanced_chars.Length();
        if (nchars > 0) {
            const char *echars = (const char *)enhanced_chars;
            std::string buff((const char *)str);
            bool changed = false;
            for (int ii = 0; ii < buff.size(); ii++) {
                if (buff[ii] != '.') {
                    for (int zz = 0; zz < nchars; zz++) {
                        if (buff[ii] == orig_chars[zz]) {
                            buff[ii] = echars[zz];
                            changed = true;
                            break;
                        }
                    }
                }
            }
            if (changed)
                str = buff.c_str();
        }
        return true;
    }
    return false;
}

bool DigitalPatternPinStruct::StuffHeaderPins(SITE site, int cycle_index, UTL::PinML &pins) const
{
    bool status = false;
    if ((cycle_index >= 0) && (cycle_index < NumRecords[site]) && (cycle_index < HeaderPinIndex[site].GetSize(0)) && (HeaderPinIndex[site][cycle_index].GetSize(1) > 0) && Pins.Valid()) {
        status = true;
        int nslice = HeaderPinIndex[site].GetSize(1);
        std::vector<int> hdr_indexes(nslice, -1);
        bool hdrs_good = true;
        int si;
        for (si = 0; si < nslice; si++) {
            int hdr_index = (HeaderPinIndex[site][cycle_index][si] <= ~1) ? ~HeaderPinIndex[site][cycle_index][si] : HeaderPinIndex[site][cycle_index][si];
            if ((hdr_index >= 1) && (hdr_index < HeaderPins.GetSize()) && HeaderPins[hdr_index].Valid()) 		// unique signal header pins
                hdr_indexes[si] = hdr_index;
            else
                hdrs_good = false;
        }
        if (hdrs_good) {
            if (nslice == 1)
                pins = HeaderPins[hdr_indexes[0]];
            else {
                pins.Erase();
                for (si = 0; si < nslice; si++)
                    if (hdr_indexes[si] >= 0)
                        pins += HeaderPins[hdr_indexes[si]];
            }
            return true;
        }
    }
    pins = Pins;
    return status;
}

// ***************************************************************************** 

static const char *utl_FormatPinString(char *buff, int size, int pgid, int num_chars)
{
    if ((buff != NULL) && (size > 256) && (pgid >= 0)) {
	if (IS_PIN(pgid)) {
	    const EVO_Pin *pin = EV_CURTP -> GetPinSafe(pgid);
	    if (pin != NULL) {
		strcpy(buff, pin -> GetNameSafe());
		return buff;
	    }
	}
	else if (IS_PGID(pgid)) {
	    const Expr *pge = ev_PG_GetGroupExprSafe(pgid);
	    if (pge != NULL) {
		const BaseSymbol *eep = pge -> GetBaseSymbol();
		if ((eep != NULL) && (eep -> GetType() == EV_PIN_GROUP)) {
		    strcpy(buff, eep -> GetNameSafe());
		    return buff;
		}
	    }
	    int npins = 0;
	    const int *pins = ev_PG_Get_Pin_List_Safe(pgid, npins);
	    if ((pins != NULL) && (npins > 0)) {
		bool not_first = false;
		int total_len = 0;
		buff[0] = '\0';
		for (int ii = 0; ii < npins; ii++) {
		    const EVO_Pin *pin = EV_CURTP -> GetPinSafe(pins[ii]);	
		    const char *name = (pin != NULL) ? pin -> GetNameSafe() : NULL;
		    if (name != NULL) {
			int len = strlen(name);
			if (not_first) {
			    if ((total_len + len + 4) > num_chars) { 		// extra 4 for "+" sign and "..."
				strcat(buff, "...");
				buff[num_chars] = '\0';
				return buff;
			    }
			    strcat(buff, "+");
			    total_len++;
			}
			strcat(buff, name);
			total_len += len;
			not_first = true;
		    }
		}
		if (total_len > 0)
		    return buff;
	    }
	}
    }
    return NULL;
}

void DatalogBaseUserData::FormatPins(StringS &str, const PinML &pins, int num_chars)
{
    char buff[16384];
    if ((num_chars > 0) && pins.Valid()) {
	int npins = pins.GetNumPins();
	if (npins > 0) {
	    EV_Pgid Pgid(UTL_GetPgidFromPinML(pins));
	    if (Pgid.Valid()) {
		const char *pgid_str = utl_FormatPinString(buff, 16384, (int)Pgid, num_chars);
		if (pgid_str != NULL) {
		    int len = strlen(buff);
		    if (len < num_chars)
			memset(&(buff[len]), ' ', num_chars - len);
		    buff[num_chars] = '\0';
		    str = buff;
		    return;
		}
	    }
	}
    }
    memset(buff, ' ', num_chars);
    buff[num_chars] = '\0';
    str = buff;
}


const UnsignedS &DatalogBaseUserData::GetTestID() const
{ 
     static UnsignedS rval(TR_NO_INT); 
     return rval; 
};

double DatalogBaseUserData::CalculateBaseUnitScale(const StringS &units, StringS &ustr)
{
    double scale = 0.0;
    ustr = "";
    if (units.Valid()) {
	const char *cstr = (const char *)units;
	if ((cstr != NULL) && (cstr[0] != '\0')) {
            UTL_UserDefinedUnit *userUnit = EV_CURTP->GetUserDefinedUnit(cstr);
            if (userUnit) {                              // if valid user units, just go with it
                scale = userUnit -> getScale();
                ustr = (userUnit -> getBaseIndex() >= 0) ? StringS(&(cstr[1])) : units;
                return (1.0 / scale);
            }

	    int len = strlen(cstr);
            if (isSystemDefinedUnit(cstr, &scale)) {
                ustr = units;
                if ((scale > 0.99) && (scale < 1.01)) {
                    return 0.0;                          // indicates use auto scaling
                }
                else {                                   // if we got here, there is a valid engineering unit scale
                    if ((len > 1) && (units != "ppm"))
                        ustr = &(cstr[1]);
                    return 1.0 / scale;
                }
            }
            else if ((len > 0) && (cstr[0] == '=')) {    // force the scale to 1.0
                (void)CalculateBaseUnitScale(&(cstr[1]), ustr);
                return 1.0;
            }
                                                         // if we get here, it is an undefined user unit
            if (EV_CURTP -> get_limit_scale_level() > 0)
                return 1.0;                              // force no scaling
        }
    }
    return scale;
}

double DatalogBaseUserData::CalculateUnitScale(const StringS &units, StringS &ustr)
{
    // This routine differs from CalculateBaseUnitScale above by the handling of the ustr parameter. This routine returns
    // the units plus unit scale character (exception on "=") and CalculateBaseUnitScale returns the base unit in ustr.
    double scale = 0.0;
    ustr = "";
    if (units.Valid()) {
	const char *cstr = (const char *)units;
	if ((cstr != NULL) && (cstr[0] != '\0')) {
            UTL_UserDefinedUnit *userUnit = EV_CURTP->GetUserDefinedUnit(cstr);
            if (userUnit) {                              // if valid user units, just go with it
                scale = userUnit -> getScale();
                ustr = units;
                return (1.0 / scale);
            }

	    int len = strlen(cstr);
            if (isSystemDefinedUnit(cstr, &scale)) {
                if ((scale > 0.99) && (scale < 1.01)) {
                    ustr = units;
                    return 0.0;                          // indicates use auto scaling
                }
                else {                                   // if we got here, there is a valid engineering unit scale
                    ustr = units;
                    return 1.0 / scale;
                }
            }
            else if ((len > 0) && (cstr[0] == '=')) {    // force the scale to 1.0
                (void)CalculateUnitScale(&(cstr[1]), ustr);
                return 1.0;
            }
                                                         // if we get here, it is an undefined user unit
            if (EV_CURTP -> get_limit_scale_level() > 0)
                return 1.0;                              // force no scaling
        }
    }
    return scale;
}

double DatalogBaseUserData::CalculateUnitScale(const StringS &units, const BasicVar &result, const BasicVar &low_limit, const BasicVar &high_limit, StringS &si_units, StringS &scale_units)
{
    si_units = "";
    scale_units = "";
    if (units.Valid()) {
	const char *cstr = (const char *)units;
	if ((cstr != NULL) && (cstr[0] != '\0')) {
	    int len = strlen(cstr);
            UTL_UserDefinedUnit *userUnit = EV_CURTP -> GetUserDefinedUnit(cstr);
            if (userUnit) {
                scale_units = units;
                double user_scale = userUnit -> getScale();
                si_units = (userUnit -> getBaseIndex() >= 0) ? StringS(&(cstr[1])) : units;
                return (1.0 / user_scale);
            }

            double scale = 0.0;
            if (isSystemDefinedUnit(cstr, &scale)) {
                if ((scale < 0.99) || (scale > 1.01)) {   // if we got here, there is a valid engineering unit scale
                    si_units =  &(cstr[1]);
                    scale_units = units;
                    return 1.0 / scale;
                }
            }
            else if ((len > 0) && (cstr[0] == '=')) {    // force the scale to 1.0
                si_units = scale_units = &(cstr[1]);
                return 1.0;
            }
            if (len > 0) {
                scale = CalculateAutoRangeUnitScale(units, scale_units, result, low_limit, high_limit);
                if (scale_units.Length() > 0) {
                    si_units = units;
                    return scale;
                }
                si_units = units;
                scale_units = units;
            }
	}
    }
    return 0.0;
}

namespace {

inline double GetMaxAbsBasicVars(const BasicVar *untypedM1d, const BasicVar *untypedScalar1 = nullptr, const BasicVar *untypedScalar2 = nullptr)
{
    typedef sv_traits::types<SV_FLOAT,SV_SCALAR_S> types;
    double max = 0.0;
    if (untypedM1d == nullptr) {
        // Invalid input.  We're done.
        return max;
    }
    
    switch (untypedM1d->GetType()) {
        case SV_FLOAT:
            {
                const FloatM1D &m1d = reinterpret_cast<const FloatM1D&>(*untypedM1d);
                utl_Sites *activeSites = utl_Sites::GetActiveSites();
                for (utl_SiteIterator siteIter(*activeSites); !siteIter.End(); ++siteIter) {
                    const FloatS1D &s1d = m1d[*siteIter];
                    const double *start = nullptr, *stop = nullptr;
                    s1d.GetPointers(start, stop);
                    if ((start != nullptr) && (stop != nullptr)) {
                        for (const double *valueIter = start; valueIter != stop; valueIter++) {
                            double value = fabs(*valueIter);
                            max = std::max(max, value);
                        }
                    }
                }
                if (untypedScalar1 != nullptr) {
                    const types::external_type &var = reinterpret_cast<const types::external_type&>(*untypedScalar1);
                    double value = fabs((double) var);
                    max = std::max(max, value);
                }
                if (untypedScalar2 != nullptr) {
                    const types::external_type &var = reinterpret_cast<const types::external_type&>(*untypedScalar2);
                    double value = fabs((double) var);
                    max = std::max(max, value);
                }
            }
            break;
        case SV_INT:
            {
                const IntM1D &m1d = reinterpret_cast<const IntM1D&>(*untypedM1d);
                utl_Sites *activeSites = utl_Sites::GetActiveSites();
                for (utl_SiteIterator siteIter(*activeSites); !siteIter.End(); ++siteIter) {
                    const IntS1D &s1d = m1d[*siteIter];
                    const int *start = nullptr, *stop = nullptr;
                    s1d.GetPointers(start, stop);
                    if ((start != nullptr) && (stop != nullptr)) {
                        for (const int *valueIter = start; valueIter != stop; valueIter++) {
                            double value = (double) abs(*valueIter);
                            max = std::max(max, value);
                        }
                    }
                }
                if (untypedScalar1 != nullptr) {
                    const types::external_type &var = reinterpret_cast<const types::external_type&>(*untypedScalar1);
                    double value = (double) abs((int) var);
                    max = std::max(max, value);
                }
                if (untypedScalar2 != nullptr) {
                    const types::external_type &var = reinterpret_cast<const types::external_type&>(*untypedScalar2);
                    double value = (double) abs((int) var);
                    max = std::max(max, value);
                }
            }
            break;
        case SV_UINT:
            {
                const UnsignedM1D &m1d = reinterpret_cast<const UnsignedM1D&>(*untypedM1d);
                utl_Sites *activeSites = utl_Sites::GetActiveSites();
                for (utl_SiteIterator siteIter(*activeSites); !siteIter.End(); ++siteIter) {
                    const UnsignedS1D &s1d = m1d[*siteIter];
                    const unsigned *start = nullptr, *stop = nullptr;
                    s1d.GetPointers(start, stop);
                    if ((start != nullptr) && (stop != nullptr)) {
                        for (const unsigned *valueIter = start; valueIter != stop; valueIter++) {
                            double value = (double) *valueIter;
                            max = std::max(max, value);
                        }
                    }
                }
                if (untypedScalar1 != nullptr) {
                    const types::external_type &var = reinterpret_cast<const types::external_type&>(*untypedScalar1);
                    double value = (double) ((unsigned) var);
                    max = std::max(max, value);
                }
                if (untypedScalar2 != nullptr) {
                    const types::external_type &var = reinterpret_cast<const types::external_type&>(*untypedScalar2);
                    double value = (double) ((unsigned) var);
                    max = std::max(max, value);
                }
            }
            break;
        default:
            break;
    }

    return max;
}
// Returns the true on success, false on failure.
inline bool GetScalarsAndM1d(int mask, const BasicVar &data1, const BasicVar &data2, const BasicVar &data3, const BasicVar **scalar1, const BasicVar **scalar2, const BasicVar **m1d)
{
    bool rv = false;

    if ((mask & 1) && (data1.GetConfig() == SV_ARRAY_M1D)) {
        if ((((mask & 2) == 0) || (data2.GetConfig() == SV_SCALAR_S))
            && (((mask & 4) == 0) || (data3.GetConfig() == SV_SCALAR_S))
        ) {
            if ((mask & 2) && (scalar1 != nullptr)) {
                *scalar1 = &data2;
            }
            if ((mask & 4) && (scalar2 != nullptr)) {
                *scalar2 = &data3;
            }
            if (m1d != nullptr) {
                *m1d = &data1;
            }
            rv = true;
        }
    } else if ((mask & 2) && (data2.GetConfig() == SV_ARRAY_M1D)) {
        if ((((mask & 1) == 0) || (data1.GetConfig() == SV_SCALAR_S))
            && (((mask & 4) == 0) || (data3.GetConfig() == SV_SCALAR_S))
        ) {
            if ((mask & 1) && (scalar1 != nullptr)) {
                *scalar1 = &data1;
            }
            if ((mask & 4) && (scalar2 != nullptr)) {
                *scalar2 = &data3;
            }
            if (m1d != nullptr) {
                *m1d = &data2;
            }
            rv = true;
        }
    } else if ((mask & 4) && (data3.GetConfig() == SV_ARRAY_M1D)) {
        if ((((mask & 1) == 0) || (data1.GetConfig() == SV_SCALAR_S))
            && (((mask & 2) == 0) || (data2.GetConfig() == SV_SCALAR_S))
        ) {
            if ((mask & 1) && (scalar1 != nullptr)) {
                *scalar1 = &data1;
            }
            if ((mask & 2) && (scalar2 != nullptr)) {
                *scalar2 = &data2;
            }
            if (m1d != nullptr) {
                *m1d = &data3;
            }
            rv = true;
        }
    }

    return rv;
}

// Returns true if GetType() returns the same type for each BasicVar, false otherwise.
inline bool SameVariableType(int mask, const BasicVar &data1, const BasicVar &data2, const BasicVar &data3)
{
    bool rv = false;
    switch(mask) {
        case 1:
            rv = true;
            break;
        case 2:
            rv = true;
            break;
        case 3:
            rv = (UTL_SV_Helpers::GetVarType(data1) == UTL_SV_Helpers::GetVarType(data2));
            break;
        case 4:
            rv = true;
            break;
        case 5:
            rv = (UTL_SV_Helpers::GetVarType(data1) == UTL_SV_Helpers::GetVarType(data3));
            break;
        case 6:
            rv = (UTL_SV_Helpers::GetVarType(data2) == UTL_SV_Helpers::GetVarType(data3));
            break;
        case 7:
            rv = (
                (UTL_SV_Helpers::GetVarType(data1) == UTL_SV_Helpers::GetVarType(data2))
                && (UTL_SV_Helpers::GetVarType(data1) == UTL_SV_Helpers::GetVarType(data3))
            );
            break;
        default:
            break;
    }

    return rv;
}

inline bool SameVariableConfig(int mask, const BasicVar &dataS1, const BasicVar &dataS2, const BasicVar &dataS3)
{
    switch(mask) {
	case 1:		return true;
	case 2:		return true;
	case 3:		return (UTL_SV_Helpers::GetVarConfig(dataS1) == UTL_SV_Helpers::GetVarConfig(dataS2));
	case 4:		return true;
        case 5:		return (UTL_SV_Helpers::GetVarConfig(dataS1) == UTL_SV_Helpers::GetVarConfig(dataS3));
	case 6:		return (UTL_SV_Helpers::GetVarConfig(dataS2) == UTL_SV_Helpers::GetVarConfig(dataS3));
	case 7:		return (UTL_SV_Helpers::GetVarConfig(dataS1) == UTL_SV_Helpers::GetVarConfig(dataS2) &&
			        UTL_SV_Helpers::GetVarConfig(dataS1) == UTL_SV_Helpers::GetVarConfig(dataS3));
	default:
	    break;
    }
    return false;
}

inline int ValidVariableMap(const BasicVar &dataS1, const BasicVar &dataS2, const BasicVar &dataS3)
{
    int ret = (dataS1 == UTL_VOID) ? 0 : 1;
    ret |= (dataS2 == UTL_VOID) ? 0 : 2;
    ret |= (dataS3 == UTL_VOID) ? 0 : 4;
    return ret;
}

inline bool isValidVal(double val)
{
    return (val != UTL_VOID_VALUE && val != UTL_FAIL_VALUE);
}

double utl_GetMaxAbs(double v1, double v2 = 0.0, double v3 = 0.0)
{
    double ret = (isValidVal(v1) ? fabs(v1) : 0.0);
    double temp = (v2 != 0.0) ? fabs(v2) : 0.0;
    if (temp > ret)
	ret = temp;
    temp = (v3 != 0.0) ? fabs(v3) : 0.0;
    if (temp > ret)
	ret = temp;
    return ret;
}

double utl_GetMaxAbs(int v1, int v2 = 0, int v3 = 0)
{
    int ret = abs(v1);
    int temp = (v2 != 0) ? abs(v2) : 0;
    if (temp > ret)
	ret = temp;
    temp = (v3 != 0) ? abs(v3) : 0;
    if (temp > ret)
	ret = temp;
    return (double)ret;
}

double utl_GetMaxAbs(unsigned int v1, unsigned int v2 = 0, unsigned int v3 = 0)
{
    unsigned int ret = v1;
    if (v2 > ret)
	ret = v2;
    if (v3 > ret)
	ret = v3;
    return (double)ret;
}

struct EngTermsStruct {
    double Comp;
    double Scale;
    const char *Term;
    SV_UNIT_RANGE Range;
} EngTerms[] = {
    {	1e-18,	1e18, 	"a",	SV_RANGE_1a},
    {	1e-15,	1e15, 	"f",	SV_RANGE_1f},
    {	1e-12,	1e12, 	"p",	SV_RANGE_1p},
    {	1e-9,	1e9, 	"n",	SV_RANGE_1n},
    {	1e-6,	1e6, 	"u",	SV_RANGE_1u},
    {	1e-3,	1e3, 	"m",	SV_RANGE_1m},
    {	1.0,	1.0,	 NULL,	SV_RANGE_1},
    {	1e3,	1e-3,	"K",	SV_RANGE_1K},
    {	1e6,	1e-6,	"M",	SV_RANGE_1M},
    {	1e9,	1e-9,	"G",	SV_RANGE_1G},
    {	1e12,	1e-12,	"T",	SV_RANGE_1T},
    {	1e15,	1e-15,	"P",	SV_RANGE_1P},
    {	1e18,	1e-18,	"E",	SV_RANGE_1E}
};

double utl_FindScale(const StringS &units, StringS &ustr, double abs_value)
{
    double comp = 1e-15;
    for (int ii = 1; ii < sizeof(EngTerms)/sizeof(EngTerms[0]); ii++) {
	if (abs_value < EngTerms[ii].Comp) {
	    if (EngTerms[ii - 1].Term == NULL)
		ustr = units;
	    else {
		ustr = EngTerms[ii - 1].Term;
		ustr += units;
	    }
	    return EngTerms[ii - 1].Scale;
	}
    }
    int sel = (sizeof(EngTerms)/sizeof(EngTerms[0])) - 1;
    ustr = EngTerms[sel].Term;
    ustr += units;
    return EngTerms[sel].Scale;
}

double utl_GetScale(StringS &ustr, const FloatS &val) 
{
    StringS units = val.GetUnits();
    if (units.Length() > 0) {
    	double scale = val.GetUnitRange();
    	if (scale != 0.0)
	    return utl_FindScale(units, ustr, scale);
	double absval = (double)val;
	if (absval < 0.0)
	     absval *= -1.0;
    	return utl_FindScale(val.GetUnits(), ustr, absval);
    }
    ustr = "";
    return 1.0;
}

double utl_GetScale(StringS &ustr, const FloatS1D &val) 
{
    StringS units = val.GetUnits();
    if (units.Length() > 0) {
    	double scale = val.GetUnitRange();
    	if (scale != 0.0)
	    return utl_FindScale(units, ustr, scale);
    	const utl_BasicVar *ptr = UTL_SV_Helpers::GetPointer(val);
    	if (ptr != NULL) {
	    const double *start, *stop;
	    if (ptr -> GetPointers(start, stop)) {
	    	double mval = 0.0;
	    	while(start < stop) {
		    double absval = (*start < 0.0) ? *start * -1.0 : *start;
		    if (absval > mval)
		    	mval = absval;
		    start++;
	    	}
	    	return utl_FindScale(units, ustr, mval);
	    }
	}
    	if (val.GetSize() > 0) {
	    double absval = val[0];
	    if (absval < 0.0)
	     	absval *= -1.0;
    	    return utl_FindScale(units, ustr, absval);
	}
    	return utl_FindScale(units, ustr, 1.1);
    }
    ustr = "";
    return 1.0;
}

double utl_GetScale(StringS &ustr, const FloatSL &val) 
{
    StringS units = val.GetUnits();
    if (units.Length() > 0) {
    	double scale = val.GetUnitRange();
    	if (scale != 0.0)
	    return utl_FindScale(units, ustr, scale);
    	const utl_BasicVar *ptr = UTL_SV_Helpers::GetPointer(val);
    	if (ptr != NULL) {
	    const double *start, *stop;
	    if (ptr -> GetPointers(start, stop)) {
	    	double mval = 0.0;
	    	while(start < stop) {
		    double absval = (*start < 0.0) ? *start * -1.0 : *start;
		    if (absval > mval)
		    	mval = absval;
		    start++;
	    	}
	    	return utl_FindScale(units, ustr, mval);
	    }
	}
    	if (val.GetSize() > 0) {
	    double absval = val[0];
	    if (absval < 0.0)
	     	absval *= -1.0;
    	    return utl_FindScale(units, ustr, absval);
	}
    	return utl_FindScale(units, ustr, 1.1);
    }
    ustr = "";
    return 1.0;
}

// SPR146604 - treat VOID_VALUE as 0.
template<class T>
T checkValue(T val)
{
	if (val != UTL_VOID_VALUE)
		return val;
	return T();
}

double checkValue(double val)
{
	if (val != UTL_VOID_VALUE)
		return val;
	return 0;
}

// These are used for the Scale function only - they will modify the value if it is UTL_VOID_VALUE and change it to 0 instead
inline unsigned getAbs(unsigned v)
{
    return checkValue(v);
}

inline int getAbs(int v)
{
    return abs(checkValue(v));
}

inline double getAbs(double v)
{
    return fabs(checkValue(v));
}

// getVal is used for the Scale function only
// It can modify the value from UTL_VOID_VALUE to 0
template<class CDT, SV_TYPE TYPE, SV_CONFIG CFG>
struct getVal_impl
{
    typedef typename sv_traits::primitive<TYPE>::type DT;
    typedef sv_traits::types<TYPE,CFG> types;
    typedef typename types::external_type EXT;

    CDT operator()(const BasicVar & bv) const
    {
        const EXT & var = static_cast<const EXT &>(bv);
        const utl_BasicVar *ptr = UTL_SV_Helpers::GetPointer(var);

        if (ptr)
        {
            const DT * start, * end = NULL;
            if (ptr->GetPointers(start,end))
            {
                std::pair<const DT *, const DT *> result = boost::minmax_element(start,end);
                if (result.first && result.second)
                    return (CDT)std::max(getAbs(*result.first), getAbs(*result.second));
            }
        }
        return CDT();
    }
};

// getVal is used for the Scale function only
// It can modify the value from UTL_VOID_VALUE to 0
template<class CDT,SV_TYPE TYPE>
struct getVal_impl<CDT,TYPE,SV_SCALAR_S>
{
    typedef typename sv_traits::primitive<TYPE>::type DT;
    typedef sv_traits::types<TYPE,SV_SCALAR_S> types;
    typedef typename types::external_type EXT;

    CDT operator()(const BasicVar & bv) const
    {
        const EXT & var = static_cast<const EXT &>(bv);
        return (CDT)checkValue((DT)var);
    }
};

template<class DT, UTL::SV_TYPE TYPE, UTL::SV_CONFIG CFG>
DT getVal(const BasicVar &data)
{
    return getVal_impl<DT,TYPE,CFG>()(data);
}

// getVal is used for the Scale function only
// It can modify the value from UTL_VOID_VALUE to 0
template<class DT, UTL::SV_TYPE TYPE>
DT getVal(const BasicVar &data)
{
    switch (UTL_SV_Helpers::GetVarConfig(data))
    {
    case SV_SCALAR_S:
        return getVal<DT,TYPE,SV_SCALAR_S>(data);
    case SV_ARRAY_S1D:
        return getVal<DT,TYPE,SV_ARRAY_S1D>(data);
    case SV_LIST_S:
        return getVal<DT,TYPE,SV_LIST_S>(data);
    default:
        return DT();
    }
}

// getVal is used for the Scale function only
// It can modify the value from UTL_VOID_VALUE to 0
template<class DT>
DT getVal(const BasicVar &data, bool valid)
{
    if (valid) {
        switch (UTL_SV_Helpers::GetVarType(data))
        {
        case SV_INT:
            return getVal<DT,SV_INT>(data);
        case SV_UINT:
            return getVal<DT,SV_UINT>(data);
        case SV_FLOAT:
            return getVal<DT,SV_FLOAT>(data);
        default:
            return DT();
        }
    }
    return DT();
}

} // End anonymous namespace


double DatalogBaseUserData::CalculateAutoRangeUnitScale(StringS &ustr, const BasicVar &float_data)
{
    if (float_data.Valid() && (UTL_SV_Helpers::GetVarType(float_data) == SV_FLOAT)) {
    SV_CONFIG Cfg = UTL_SV_Helpers::GetVarConfig(float_data);
    switch(Cfg) {
        case SV_SCALAR_S:   return utl_GetScale(ustr, ((const FloatS &)float_data));
        case SV_ARRAY_S1D:  return utl_GetScale(ustr, ((const FloatS1D &)float_data));
        case SV_LIST_S: return utl_GetScale(ustr, ((const FloatSL &)float_data));
        default: break;
    }
    }
    ustr = "";
    return 1.0;
}

double DatalogBaseUserData::CalculateAutoRangeUnitScale(const StringS &units, StringS &ustr, const BasicVar &dataS1, const BasicVar &dataS2, const BasicVar &dataS3)
{
    if (units.Length() > 0) {
    	int mask = ValidVariableMap(dataS1, dataS2, dataS3);
    	if (SameVariableConfig(mask, dataS1, dataS2, dataS3)) {
	    const BasicVar &Ref = (mask & 1) ? dataS1 : (mask & 2) ? dataS2 : dataS3;
            SV_CONFIG Cfg = UTL_SV_Helpers::GetVarConfig(Ref);
	    if (Cfg == SV_SCALAR_S || Cfg == SV_ARRAY_S1D || Cfg == SV_LIST_S) {
                SV_TYPE type = UTL_SV_Helpers::GetVarType(Ref);
	    	switch(type) {
		  case SV_FLOAT:
		  	return utl_FindScale(units, ustr,
                                   utl_GetMaxAbs(getVal<double>(dataS1, mask & 1),
                                                 getVal<double>(dataS2, mask & 2),
                                                 getVal<double>(dataS3, mask & 4)));
		  case SV_INT:
		  	return utl_FindScale(units, ustr,
                                   utl_GetMaxAbs(getVal<int>(dataS1, mask & 1),
                                                 getVal<int>(dataS2, mask & 2),
                                                 getVal<int>(dataS3, mask & 4)));
		  case SV_UINT:
		  	return utl_FindScale(units, ustr,
                                   utl_GetMaxAbs(getVal<unsigned>(dataS1, mask & 1),
                                                 getVal<unsigned>(dataS2, mask & 2),
                                                 getVal<unsigned>(dataS3, mask & 4)));
		  default:
		      break;
            }
        } else if (Ref.GetConfig() == SV_ARRAY_M1D) {
            // There is only one value provided and it's an M1D.
            double max = GetMaxAbsBasicVars(&Ref);
            return utl_FindScale(units, ustr, max);
        }
        }
        else if (SameVariableType(mask, dataS1, dataS2, dataS3)) {
            // All variables are not the same config, but they are of the same
            // type.  We support one of the variables being an M1D and the others
            // being scalars.
            const BasicVar *scalar1 = nullptr;
            const BasicVar *scalar2 = nullptr;
            const BasicVar *m1d     = nullptr;
            if (GetScalarsAndM1d(mask, dataS1, dataS2, dataS3, &scalar1, &scalar2, &m1d)) {
                double max = GetMaxAbsBasicVars(m1d, scalar1, scalar2);
                return utl_FindScale(units, ustr, max);
            }
        }
    }
    ustr = "";
    return 1.0;
}

static void utl_FormatValue(StringS &str, double val, int num_chars, const double scale, int int_part_width)
{
    char buff[16384];
    double rval = double(val) * scale;
    char fmt[32];
    if (num_chars > int_part_width)
        sprintf(fmt, "%% %d.%df", num_chars, num_chars - int_part_width); // to allow for leading " " or "-" due to % x.yf format
    else
	sprintf(fmt, "%% %df", num_chars);
    sprintf(buff, fmt, rval);
    str = buff;
}

static void utl_FormatValue(StringS &str, int val, int num_chars, const double scale, int int_part_width)
{
    if ((scale < 0.9999) || (scale > 1.0001)) {		// account for FP errors
	utl_FormatValue(str, (double)val, num_chars, scale, int_part_width);
	return;
    }
    char buff[16384];
    char fmt[32];
    sprintf(buff, "% d", val);
    str = buff;
}

static void utl_FormatValue(StringS &str, unsigned int val, int num_chars, const double scale, int int_part_width)
{
    if ((scale < 0.9999) || (scale > 1.0001)) {		// account for FP errors
	utl_FormatValue(str, (double)val, num_chars, scale, int_part_width);
	return;
    }
    char buff[16384];
    char fmt[32];
    sprintf(buff, "%u", val);//32_to_64_porting
    str = buff;
}

static void utl_FormatValue(StringS &str, bool val, int num_chars)
{
    if (num_chars >= 5)
    {
        str = val ? "true" : "false";
    }
    else
        str = val ? "T" : "F";
}

static StringS GetEnumName(const BasicVar & var, int val, int num_chars)
{
    std::string name = UTL_SV_Helpers::GetEnumValueName(var, val, UTL_SV_Helpers::DLOG);
    if (name.size() > num_chars)
        name.resize(num_chars);
    return name.c_str();
}


bool DatalogBaseUserData::FormatSVData(StringS &str, const BasicVar &dataS, int num_chars, const double scale, int int_part_width)
{
    if ((num_chars > 0) && dataS.Valid() && (UTL_SV_Helpers::GetVarConfig(dataS) == SV_SCALAR_S)) {
	switch(UTL_SV_Helpers::GetVarType(dataS)) {
	    case SV_FLOAT:
            {
                double val = (double)(static_cast<const FloatS &>(dataS));
                if (isValidVal(val)) {
                    utl_FormatValue(str, val, num_chars, scale, int_part_width);
                    return true;
                }
                break;
            }
	    case SV_INT:
            {
                int val = (int)(static_cast<const IntS &>(dataS));
                if (val != UTL_VOID_VALUE) {
                    utl_FormatValue(str, val, num_chars, scale, int_part_width);
                    return true;
                }
                break;
            }
	    case SV_UINT:
            {
                unsigned int val = (unsigned int)(static_cast<const UnsignedS &>(dataS));
                if (val != UTL_VOID_VALUE) {
                    utl_FormatValue(str, val, num_chars, scale, int_part_width);
                    return true;
                }
                break;
            }
        case SV_BOOL:
            {
                bool val = (bool)(static_cast<const BoolS &>(dataS));
                utl_FormatValue(str, val, num_chars);
                return true;
            }
        case SV_ENUM:
            {
                int val = static_cast<const BasicEnumS &>(dataS).GetIntVal();
                str = GetEnumName(dataS,val,num_chars);
                return true;
            }
        case SV_STRING:
            {
                str = static_cast<const StringS&>(dataS);
                if (str.Length() > num_chars)
                    str.Erase(num_chars+1, str.Length());
                return true;
            }
	    default:
		break;
	}
    }
    char buff[16384];
    memset(&(buff[0]), char(' '), num_chars);
    buff[num_chars] = '\0';
    str = buff;
    return false;
}

bool DatalogBaseUserData::FormatSVData(StringS &str, SV_TYPE type, const BasicVar &dataS, int num_chars, const double scale, int int_part_width)
{
    if (num_chars > 0) {
	if (dataS.Valid() && (UTL_SV_Helpers::GetVarConfig(dataS) == SV_SCALAR_S)) {
	switch(UTL_SV_Helpers::GetVarType(dataS)) {
	  case SV_FLOAT:
          {
              double val = (double)((const FloatS &)dataS);
              if (isValidVal(val)) {
                  switch (type) {
                      case SV_FLOAT:
                          utl_FormatValue(str, val, num_chars, scale, int_part_width);
                          return true;
                      case SV_INT:
                          utl_FormatValue(str, (int)val, num_chars, scale, int_part_width);
                          return true;
                      case SV_UINT:
                          utl_FormatValue(str, (unsigned int)val, num_chars, scale, int_part_width);
                          return true;
                      default: break;
                  }
              }
              break;
          }
	  case SV_INT:
          {
              int val = (int)((const IntS &)dataS);
              if (val != UTL_VOID_VALUE) {
                  switch (type) {
                      case SV_FLOAT:
                          utl_FormatValue(str, (double)val, num_chars, scale, int_part_width);
                          return true;
                      case SV_INT:
                          utl_FormatValue(str, (int)val, num_chars, scale, int_part_width);
                          return true;
                      case SV_UINT:
                          utl_FormatValue(str, (unsigned int)val, num_chars, scale, int_part_width);
                          return true;
                      default: break;
                  }
             }
             break;
          }
	  case SV_UINT:
          {
              unsigned int val = (unsigned int)((const UnsignedS &)dataS);
              if (val != UTL_VOID_VALUE) {
                  switch (type) {
                      case SV_FLOAT:
                          utl_FormatValue(str, (double)val, num_chars, scale, int_part_width);
                          return true;
                      case SV_INT:
                          utl_FormatValue(str, (int)val, num_chars, scale, int_part_width);
                          return true;
                      case SV_UINT:
                          utl_FormatValue(str, (unsigned int)val, num_chars, scale, int_part_width);
                          return true;
                      default: break;
                  }
              }
              break;
          }
	  default:
	     break;
	}
    }
    char buff[16384];
    memset(&(buff[0]), char(' '), num_chars);
    buff[num_chars] = '\0';
    str = buff;
    }
    else
	str.Erase();
    return false;
}

int DatalogBaseUserData::GetNumberOfElements(const BasicVar &data)
{
    if (UTL_SV_Helpers::GetVarConfig(data) == UTL::SV_SCALAR_S)
        return 1;

    const utl_BasicVar *ptr = UTL_SV_Helpers::GetPointer(data);
    if (ptr != NULL)
	return ptr -> GetDimension(1);
    return 0;
}

bool DatalogBaseUserData::FormatSVData(StringS &str, const BasicVar &data, int index, int num_chars, const double scale, int int_part_width)
{
    if (data.Valid()) {
        int size = GetNumberOfElements(data);
	if ((index >= 0) && (index < size)) {
	     switch(UTL_SV_Helpers::GetVarType(data)) {
		case SV_FLOAT: {
			const double *start, *stop;
			if (UTL_SV_Helpers::GetPointers(data, start, stop) && isValidVal(start[index])) {
			    utl_FormatValue(str, start[index], num_chars, scale, int_part_width);
			    return true;
			}
		    }
		    break;
		case SV_INT: {
			const int *start, *stop;
			if ((UTL_SV_Helpers::GetPointers(data, start, stop)) && (start[index] != UTL_VOID_VALUE)) {
			    utl_FormatValue(str, start[index], num_chars, scale, int_part_width);
			    return true;
			}
		    }
		    break;
		case SV_UINT: {
			const unsigned int *start, *stop;
			if ((UTL_SV_Helpers::GetPointers(data, start, stop)) && (start[index] != UTL_VOID_VALUE)) {
			    utl_FormatValue(str, start[index], num_chars, scale, int_part_width);
			    return true;
			}
		    }
		    break;
        case SV_BOOL:
            {
                const bool * start, * stop;
                if (UTL_SV_Helpers::GetPointers(data, start, stop))
                {
                    BoolS val = start[index];
                    return DatalogBaseUserData::FormatSVData(str, val, num_chars, scale);
                }
                break;
            }
        case SV_ENUM:
            {
                const int * start, * stop;
                if (UTL_SV_Helpers::GetPointers(data, start, stop))
                {
                    BasicEnumS val;
                    UTL_SV_Helpers::SetupBasicVar(val, UTL_SV_Helpers::GetEnumType(data));
                    val = start[index];
                    return DatalogBaseUserData::FormatSVData(str, val, num_chars, scale);
                }
                break;
            }
        case SV_STRING:
            {
                const StringS * start, * stop;
                if (UTL_SV_Helpers::GetPointers(data, start, stop))
                {
                    StringS val = start[index];
                    return DatalogBaseUserData::FormatSVData(str, val, num_chars, scale);
                }
                break;
            }
		default:
		    break;
	     }
	}
    }
    char buff[16384];
    memset(&(buff[0]), char(' '), num_chars);
    buff[num_chars] = '\0';
    str = buff;
    return false;
}

bool DatalogBaseUserData::FormatSVData(StringS &str, SV_TYPE type, const BasicVar &data, int index, int num_chars, const double scale, int int_part_width)
{
    if (data.Valid()) {
        int size = GetNumberOfElements(data);
	if ((index >= 0) && (index < size)) {
	     switch(UTL_SV_Helpers::GetVarType(data)) {
		case SV_FLOAT: {
			const double *start, *stop;
			if (UTL_SV_Helpers::GetPointers(data, start, stop) && isValidVal(start[index])) {
                            switch (type) {
                              case SV_FLOAT:
                                  utl_FormatValue(str, start[index], num_chars, scale, int_part_width);
                                  return true;
                              case SV_INT:
                                  utl_FormatValue(str, (int)start[index], num_chars, scale, int_part_width);
                                  return true;
                              case SV_UINT:
                                  utl_FormatValue(str, (unsigned int)start[index], num_chars, scale, int_part_width);
                                  return true;
                              default: break;
                            }
			}
		    }
		    break;

		case SV_INT: {
			const int *start, *stop;
			if ((UTL_SV_Helpers::GetPointers(data, start, stop)) && (start[index] != UTL_VOID_VALUE)) {
                            switch (type) {
                              case SV_FLOAT:
			          utl_FormatValue(str, (double)start[index], num_chars, scale, int_part_width);
			          return true;
                              case SV_INT:
			          utl_FormatValue(str, start[index], num_chars, scale, int_part_width);
			          return true;
                              case SV_UINT:
			          utl_FormatValue(str, (unsigned int)start[index], num_chars, scale, int_part_width);
			          return true;
                              default: break;
                            }
			}
		    }
		    break;

		case SV_UINT: {
			const unsigned int *start, *stop;
			if ((UTL_SV_Helpers::GetPointers(data, start, stop)) && (start[index] != UTL_VOID_VALUE)) {
                            switch (type) {
                              case SV_FLOAT:
			          utl_FormatValue(str, (double)start[index], num_chars, scale, int_part_width);
			          return true;
                              case SV_INT:
			          utl_FormatValue(str, (int)start[index], num_chars, scale, int_part_width);
			          return true;
                              case SV_UINT:
			          utl_FormatValue(str, start[index], num_chars, scale, int_part_width);
			          return true;
                              default: break;
                            }
			}
		    }
		    break;
		default:
		    break;
	     }
	}
    }
    char buff[16384];
    memset(&(buff[0]), char(' '), num_chars);
    buff[num_chars] = '\0';
    str = buff;
    return false;
}



StringS DatalogBaseUserData::GetCellIdentityField(const StringS &field)
{
    static bool identity_loaded = false;
    static std::map<std::string, std::string> identity_cache;
    if (identity_loaded == false) {
        const char *xml_file_path = pathToTestCellIdentityXml();
        if (xml_file_path != NULL) {
            try {
                LIBXML_TEST_VERSION
                xmlTextReaderPtr reader;
                int ret = 0;
                reader = xmlReaderForFile(xml_file_path, NULL, 0);
                if (reader != NULL) {
                    ret = xmlTextReaderRead(reader);
                    while (ret == 1) {
                        int type = xmlTextReaderNodeType(reader);
                        if (type == XML_READER_TYPE_ELEMENT) {
                            xmlChar *xmlname = xmlTextReaderGetAttribute(reader, (xmlChar *)"name");
                            const char *name = (const char *)xmlname;
                            if (name != NULL) {
                                ret = xmlTextReaderRead(reader);
                                if (ret == 1) {
                                    type = xmlTextReaderNodeType(reader);
                                    const char *value = (const char *)xmlTextReaderConstValue(reader);
                                    if ((type == XML_READER_TYPE_TEXT) && (value != NULL) && (strlen(value) > 0)) {
                                        identity_cache[name] = value; 
                                    }
                                }
                            }
                            xmlFree(xmlname);
                        }
                        ret = xmlTextReaderRead(reader);
                    }
                    xmlFreeTextReader(reader);
                }
            }
            catch(std::exception&) {
                // no crashing here
            }
            identity_loaded = true;
        }
    }
    auto it1 = identity_cache.find((const char *)field);
    if (it1 != identity_cache.end())
        return it1 -> second.c_str();
    return UTL_VOID;
}

// ***************************************************************************** 

DatalogSummaryInfo::
DatalogSummaryInfo() :
	DatalogBaseUserData(),
	DoPartial(false),
	EndOfWafer(false),
        FileClosingAfterSummary(false)
{
}

DatalogSummaryInfo::
DatalogSummaryInfo(bool do_partial, bool end_of_wafer) :
	DatalogBaseUserData(),
	DoPartial(do_partial),
	EndOfWafer(end_of_wafer),
        FileClosingAfterSummary(false)
{
}

DatalogSummaryInfo::
DatalogSummaryInfo(bool do_partial, bool end_of_wafer, bool file_closing_after_summary) :
	DatalogBaseUserData(),
	DoPartial(do_partial),
	EndOfWafer(end_of_wafer),
        FileClosingAfterSummary(file_closing_after_summary)
{
}

DatalogSummaryInfo::
DatalogSummaryInfo(const DatalogSummaryInfo &ot) :
	DatalogBaseUserData(),
	DoPartial(ot.DoPartial),
	EndOfWafer(ot.EndOfWafer),
        FileClosingAfterSummary(ot.FileClosingAfterSummary)
{
}

DatalogSummaryInfo::
~DatalogSummaryInfo()
{
}

DatalogSummaryInfo &DatalogSummaryInfo::
operator=(const DatalogSummaryInfo &ot)
{
    DoPartial = ot.DoPartial;
    EndOfWafer = ot.EndOfWafer;
    FileClosingAfterSummary = ot.FileClosingAfterSummary;
    return *this;
}

bool DatalogSummaryInfo::
GetPartialSummary() const
{
    return DoPartial;
}

bool DatalogSummaryInfo::
GetEndOfWafer() const
{
    return EndOfWafer;
}


bool DatalogSummaryInfo::
GetFileClosingAfterSummary() const
{
    return FileClosingAfterSummary;
}

bool DatalogSummaryInfo::
GetTSRAvailable() const
{
    return false;	// Method is not used anymore but customers may be refering to it. It was always programmed to false.
}

// ***************************************************************************** 

// We need to ensure these objects don't change size (unless we require a recompile):

static_assert(sizeof(UTL::DatalogParametric) == 528, "Size can not change - will break backwards compatibility for user datalogs");
static_assert(sizeof(UTL::DatalogParametricArray) == 528, "Size can not change - will break backwards compatibility for user datalogs");
static_assert(sizeof(UTL::DatalogFunctional) == 264, "Size can not change - will break backwards compatibility for user datalogs");

struct DatalogParametric::Impl
{
    Impl(
        SV_TYPE Type,
        PinML const & Pins,
        BasicVar const & TestValue,
        BasicVar const & LimitLow,
        BasicVar const & LimitHigh,
        TMResultM const & Result,
        StringS const & Units,
        StringS const & Comment,
        UnsignedS const & TestID,
        IntS const & LimitStructID
    )
        : Type(Type)
        , Pins(Pins)
        , TestValue(TestValue)
        , LimitLow(LimitLow)
        , LimitHigh(LimitHigh)
        , Result(Result)
        , Units(Units)
        , Comment(Comment)
        , TestID(TestID)
        , LimitStructID(LimitStructID)
    {}
    SV_TYPE Type;           // Type of data, one of SV_FLOAT, SV_INT, SV_UINT, or SV_TYPE_NONE
    PinML Pins;             // Optional Pin or PinGroup related to the TestValue
    BasicVar TestValue;     // Test value, can be FloatM, IntM, or UnsignedM
    BasicVar LimitLow;      // Optional low limit, will be the same type as TestValue
    BasicVar LimitHigh;     // Optional high limit, will be the same type as TestValue
    TMResultM Result;       // Multisite result of test
    StringS Units;          // Optional unit. See comment above.
    StringS Comment;        // Optional user comment string.
    UnsignedS TestID;       // TestID for data
    IntS LimitStructID;     // Limit Struct lookup or -1 if not applicable.
};


DatalogParametric::DatalogParametric() : 
	DatalogBaseUserData(),
    dataPtr(std::make_shared<Impl>(
        SV_TYPE_NONE,
        UTL_VOID,
        UTL_VOID,
        UTL_VOID,
        UTL_VOID,
        UTL::TM_FAIL,
        UTL_VOID,
        UTL_VOID,
        UTL_VOID,
        UTL_VOID
    ))
{
}

DatalogParametric::DatalogParametric(
	const PinML &pins, const BasicVar &test_value, const BasicVar &limit_low, const BasicVar &limit_high,
	const UTL::TMResultM &result, const StringS &units, const StringS &comment, const UnsignedS &test_id) :
	DatalogBaseUserData(),
    dataPtr(std::make_shared<Impl>(
        SV_TYPE_NONE,
        pins,
        test_value,
        limit_low,
        limit_high,
        result,
        units,
        comment,
        test_id,
        UTL_VOID
    ))
{
    auto & data = *dataPtr;
    if (pins != UTL_VOID)
        UTL_UpdateCachedPinGroupInfo(pins);
    if (data.TestValue != UTL_VOID) {
	bool IsValid = false;
	if (UTL_SV_Helpers::GetVarConfig(data.TestValue) == SV_SCALAR_M) {
	    IsValid = true;
	    if ((data.LimitLow != UTL_VOID) && (UTL_SV_Helpers::GetVarConfig(data.LimitLow) != SV_SCALAR_M))
		IsValid = false;
	    if ((data.LimitHigh != UTL_VOID) && (UTL_SV_Helpers::GetVarConfig(data.LimitHigh) != SV_SCALAR_M))
		IsValid = false;
	    if (IsValid)
	    	data.Type = UTL_SV_Helpers::GetVarType(data.TestValue);
	}
	if (IsValid == false) {
	    data.TestValue = UTL_VOID;
	    data.LimitLow = UTL_VOID;
	    data.LimitHigh = UTL_VOID;
	}
    }
}

DatalogParametric::DatalogParametric(
	const PinML &pins, const BasicVar &test_value, const BasicVar &limit_low, const BasicVar &limit_high,
	const UTL::TMResultM &result, const StringS &units, const StringS &comment, const UnsignedS &test_id, const IntS &ls_id) :
	DatalogBaseUserData(),
    dataPtr(std::make_shared<Impl>(
        SV_TYPE_NONE,
        pins,
        test_value,
        limit_low,
        limit_high,
        result,
        units,
        comment,
        test_id,
        ls_id
    ))
{
    auto & data = *dataPtr;
    if (pins != UTL_VOID)
        UTL_UpdateCachedPinGroupInfo(pins);
    if (data.TestValue != UTL_VOID) {
	bool IsValid = false;
	if (UTL_SV_Helpers::GetVarConfig(data.TestValue) == SV_SCALAR_M) {
	    IsValid = true;
	    if ((data.LimitLow != UTL_VOID) && (UTL_SV_Helpers::GetVarConfig(data.LimitLow) != SV_SCALAR_M))
		IsValid = false;
	    if ((data.LimitHigh != UTL_VOID) && (UTL_SV_Helpers::GetVarConfig(data.LimitHigh) != SV_SCALAR_M))
		IsValid = false;
	    if (IsValid)
	    	data.Type = UTL_SV_Helpers::GetVarType(data.TestValue);
	}
	if (IsValid == false) {
	    data.TestValue = UTL_VOID;
	    data.LimitLow = UTL_VOID;
	    data.LimitHigh = UTL_VOID;
	}
    }
}

DatalogParametric::DatalogParametric(const DatalogParametric &ot):
	DatalogBaseUserData(),
    dataPtr(ot.dataPtr)
{
}

DatalogParametric::~DatalogParametric()
{
}

DatalogParametric &DatalogParametric::operator=(const DatalogParametric &ot)
{
    dataPtr = ot.dataPtr;
    return *this;
}

const PinML &DatalogParametric::GetPins() const
{
    return dataPtr->Pins;
}

const UTL::TMResultM &DatalogParametric::GetResult() const
{
    return dataPtr->Result;
}

const StringS &DatalogParametric::GetUnits() const
{
    return dataPtr->Units;
}

const StringS &DatalogParametric::GetComment() const
{
    return dataPtr->Comment;
}

const UnsignedS &DatalogParametric::GetTestID() const
{
    return dataPtr->TestID;
}

const IntS &DatalogParametric::GetLimitStructID() const
{
    return dataPtr->LimitStructID;
}

SV_TYPE DatalogParametric::GetType() const
{
    return dataPtr->Type;
}

bool DatalogParametric::Valid(Values which) const
{
    auto & data = *dataPtr;
    switch(which) {
	case Test:      return (data.TestValue != UTL_VOID && data.TestValue != UTL_VOID_VALUE) ? true : false;
	case LowLimit:  return (data.LimitLow != UTL_VOID && data.LimitLow != UTL_VOID_VALUE) ? true : false;
	case HighLimit: return (data.LimitHigh != UTL_VOID && data.LimitHigh != UTL_VOID_VALUE) ? true : false;
	default:		break;
    }
    return false;
}

FloatM DatalogParametric::GetFloatValue(Values which) const
{
    auto & data = *dataPtr;
    if (data.Type == SV_FLOAT) {
        switch (which) {
          case Test:
              if (data.TestValue != UTL_VOID && data.TestValue != UTL_VOID_VALUE)
                  return data.TestValue.GetFloatM();
              break;

          case LowLimit:
              if (data.LimitLow != UTL_VOID && data.LimitLow != UTL_VOID_VALUE)
                  return data.LimitLow.GetFloatM();
              break;

          case HighLimit:
              if (data.LimitHigh != UTL_VOID && data.LimitHigh != UTL_VOID_VALUE)
                  return data.LimitHigh.GetFloatM();
              break;

          default: break;
        }
    }
    return UTL_VOID;
}

IntM DatalogParametric::GetIntValue(Values which) const
{
    auto & data = *dataPtr;
    if (data.Type == SV_INT) {
        switch (which) {
          case Test:
              if (data.TestValue != UTL_VOID && data.TestValue != UTL_VOID_VALUE)
                  return data.TestValue.GetIntM();
              break;

          case LowLimit:
              if (data.LimitLow != UTL_VOID && data.LimitLow != UTL_VOID_VALUE)
                  return data.LimitLow.GetIntM();
              break;

          case HighLimit:
              if (data.LimitHigh != UTL_VOID && data.LimitHigh != UTL_VOID_VALUE)
                  return data.LimitHigh.GetIntM();
              break;

          default: break;
        }
    }
    return UTL_VOID;
}

UnsignedM DatalogParametric::GetUnsignedValue(Values which) const
{
    auto & data = *dataPtr;
    if (data.Type == SV_UINT) {
        switch (which) {
          case Test:
              if (data.TestValue != UTL_VOID && data.TestValue != UTL_VOID_VALUE)
                  return data.TestValue.GetUnsignedM();
              break;

          case LowLimit:
              if (data.LimitLow != UTL_VOID && data.LimitLow != UTL_VOID_VALUE)
                  return data.LimitLow.GetUnsignedM();
              break;

          case HighLimit:
              if (data.LimitHigh != UTL_VOID && data.LimitHigh != UTL_VOID_VALUE)
                  return data.LimitHigh.GetUnsignedM();
              break;

          default: break;
        }
    }
    return UTL_VOID;
}

template<class T>
static const BasicVar & GetSiteData(const T & var, SITE site)
{
    if (var.Valid())
    {
        const utl_BasicVar *ptr = UTL_SV_Helpers::GetPointer(var);
        if (ptr)
        {
            const UTL::BasicVar * svar = ptr->GetSlaveVar(site);
            if (svar)
                return *svar;
        }
    }
    return UTL_VOID;
}

const BasicVar &DatalogParametric::GetBaseSData(Values which, SITE site) const
{
    auto & data = *dataPtr;
    const BasicVar &MVal = GetBaseMData(which);
    if (MVal != UTL_VOID) {
	switch(UTL_SV_Helpers::GetVarType(MVal)) {
	    case SV_FLOAT:
			{
				SV_CONFIG cfg = UTL_SV_Helpers::GetVarConfig(MVal);
				if (cfg == SV_SCALAR_M) {
					const FloatS & var = static_cast<const FloatS &>(GetSiteData(static_cast<const FloatM &>(MVal),site));
					if ((double)var == UTL_VOID_VALUE)
						return UTL_VOID;
					return var;
				}
				const BasicVar & var = GetSiteData(static_cast<const FloatM &>(MVal),site);
				return var;
			}
	    case SV_INT:
			{
				SV_CONFIG cfg = UTL_SV_Helpers::GetVarConfig(MVal);
				if (cfg == SV_SCALAR_M) {
					const IntS & var = static_cast<const IntS &>(GetSiteData(static_cast<const IntM &>(MVal),site));
					if ((int)var == UTL_VOID_VALUE)
						return UTL_VOID;
					return var;
				}
				const BasicVar & var = GetSiteData(static_cast<const IntM &>(MVal),site);
				return var;
			}
	    case SV_UINT:
			{
				SV_CONFIG cfg = UTL_SV_Helpers::GetVarConfig(MVal);
				if (cfg == SV_SCALAR_M) {
					const UnsignedS & var = static_cast<const UnsignedS &>(GetSiteData(static_cast<const UnsignedM &>(MVal),site));
					if ((unsigned int)var == UTL_VOID_VALUE)
						return UTL_VOID;
					return var;
				}
				const BasicVar & var = GetSiteData(static_cast<const UnsignedM &>(MVal),site);
				return var;
			}
	    default:		break;
	}
    }
    return UTL_VOID;
}

const BasicVar &DatalogParametric::GetBaseMData(Values which) const
{
    auto & data = *dataPtr;
    switch(which) {
	case Test:	return (UTL_SV_Helpers::GetVarConfig(data.TestValue) == SV_SCALAR_M) ? data.TestValue : UTL_VOID;
	case LowLimit:	return (UTL_SV_Helpers::GetVarConfig(data.LimitLow) == SV_SCALAR_M) ? data.LimitLow : UTL_VOID;
	case HighLimit:	return (UTL_SV_Helpers::GetVarConfig(data.LimitHigh) == SV_SCALAR_M) ? data.LimitHigh : UTL_VOID;
	default:	break;
    }
    return UTL_VOID;
}

// ***************************************************************************** 

struct DatalogParametricArray::Impl
{
    Impl(
        SV_TYPE Type,
        PinML const & Pins,
        BasicVar const & TestValue,
        BasicVar const & LimitLow,
        BasicVar const & LimitHigh,
        TMResultM1D const & Results,
        StringS const & Units,
        StringS const & Comment,
        UnsignedS const & TestID,
        IntS const & LimitStructID
    )
        : Type(Type)
        , Pins(Pins)
        , TestValue(TestValue)
        , LimitLow(LimitLow)
        , LimitHigh(LimitHigh)
        , Results(Results)
        , Units(Units)
        , Comment(Comment)
        , TestID(TestID)
        , LimitStructID(LimitStructID)
    {
    }
    SV_TYPE Type;           // Type of data, one of SV_FLOAT, SV_INT, SV_UINT, or SV_TYPE_NONE
    PinML Pins;             // Optional Pin or PinGroup related to the TestValue
    BasicVar TestValue;     // Test value, can be FloatM1D, IntM1D, or UnsignedM1D
    BasicVar LimitLow;      // Optional low limit, will be the same type as TestValue
    BasicVar LimitHigh;     // Optional high limit, will be the same type as TestValue
    TMResultM1D Results;    // Multisite test results per TestValue
    StringS Units;          // Optional unit. See comment above.
    StringS Comment;        // Optional user comment string.
    UnsignedS TestID;       // TestID for data
    IntS LimitStructID;     // Limit Struct lookup or -1 if not applicable.
};

DatalogParametricArray::DatalogParametricArray() :
	DatalogBaseUserData(),
    dataPtr(std::make_shared<Impl>(
        SV_TYPE_NONE,
        UTL_VOID,
        UTL_VOID,
        UTL_VOID,
        UTL_VOID,
        UTL_VOID,
        UTL_VOID,
        UTL_VOID,
        UTL_VOID,
        UTL_VOID
    ))
{
}

template<class VT, class LT>
static bool ValidValues(const VT &TV, const LT &LL, const LT &LH, int &len)
{
    len = TV.GetSize();
    if ((LL != UTL_VOID) && ((UTL_SV_Helpers::GetVarConfig(LL) != SV_ARRAY_M1D) || (LL.GetSize() != len)))
	return false;
    if ((LH != UTL_VOID) && ((UTL_SV_Helpers::GetVarConfig(LH) != SV_ARRAY_M1D) || (LH.GetSize() != len)))
	return false;
    return true;
}

static bool ValidateValues(const BasicVar &TV, const BasicVar &LL, const BasicVar &HV, int &len)
{
    SV_TYPE type = (LL != UTL_VOID ? UTL_SV_Helpers::GetVarType(LL) :
                   (HV != UTL_VOID ? UTL_SV_Helpers::GetVarType(HV) : UTL_SV_Helpers::GetVarType(TV)));
    switch(UTL_SV_Helpers::GetVarType(TV)) {
	case SV_FLOAT:
            switch (type) {
                case SV_FLOAT:
                    return ValidValues(static_cast<const FloatM1D&>(TV),
                                       static_cast<const FloatM1D&>(LL),
                                       static_cast<const FloatM1D&>(HV), len);
                case SV_INT:
                    return ValidValues(static_cast<const FloatM1D&>(TV),
                                       static_cast<const IntM1D&>(LL),
                                       static_cast<const IntM1D&>(HV), len);
                case SV_UINT:
                    return ValidValues(static_cast<const FloatM1D&>(TV),
                                       static_cast<const UnsignedM1D&>(LL),
                                       static_cast<const UnsignedM1D&>(HV), len);
                default: break;
            }
            break;

	case SV_INT:
            switch (type) {
                case SV_FLOAT:
                    return ValidValues(static_cast<const IntM1D&>(TV),
                                       static_cast<const FloatM1D&>(LL),
                                       static_cast<const FloatM1D&>(HV), len);
                case SV_INT:
                    return ValidValues(static_cast<const IntM1D&>(TV),
                                       static_cast<const IntM1D&>(LL),
                                       static_cast<const IntM1D&>(HV), len);
                case SV_UINT:
                    return ValidValues(static_cast<const IntM1D&>(TV),
                                       static_cast<const UnsignedM1D&>(LL),
                                       static_cast<const UnsignedM1D&>(HV), len);
                default: break;
            }
            break;

	case SV_UINT:
            switch (type) {
                case SV_FLOAT:
                    return ValidValues(static_cast<const UnsignedM1D&>(TV),
                                       static_cast<const FloatM1D&>(LL),
                                       static_cast<const FloatM1D&>(HV), len);
                case SV_INT:
                    return ValidValues(static_cast<const UnsignedM1D&>(TV),
                                       static_cast<const IntM1D&>(LL),
                                       static_cast<const IntM1D&>(HV), len);
                case SV_UINT:
                    return ValidValues(static_cast<const UnsignedM1D&>(TV),
                                       static_cast<const UnsignedM1D&>(LL),
                                       static_cast<const UnsignedM1D&>(HV), len);
                default: break;
            }
            break;

	default:	break;
    }
    return false;
}

DatalogParametricArray::DatalogParametricArray(
	const PinML &pins, const BasicVar &test_value, const BasicVar &limit_low, const BasicVar &limit_high,
	const UTL::TMResultM1D &results, const StringS &units, const StringS &comment, const UnsignedS &test_id) :
	DatalogBaseUserData(),
    dataPtr(std::make_shared<Impl>(
        SV_TYPE_NONE,
        pins,
        test_value,
        limit_low,
        limit_high,
        results,
        units,
        comment,
        test_id,
        UTL_VOID
    ))
{
    auto & data = *dataPtr;
    bool IsValid = false;
    if (pins != UTL_VOID)
        UTL_UpdateCachedPinGroupInfo(pins);
    if (data.TestValue != UTL_VOID) {
	int len = 0;
   	if ((UTL_SV_Helpers::GetVarConfig(data.TestValue) == SV_ARRAY_M1D) && (ValidateValues(data.TestValue, data.LimitLow, data.LimitHigh, len))) {
	    IsValid = true;
	    if ((data.Results == UTL_VOID) || (data.Results.GetSize() != len))
		IsValid = false;
	    if (IsValid)
	    	data.Type = UTL_SV_Helpers::GetVarType(data.TestValue);
	}
	if (IsValid == false) {
	    data.TestValue = UTL_VOID;
	    data.LimitLow = UTL_VOID;
	    data.LimitHigh = UTL_VOID;
	}
    }
}

DatalogParametricArray::DatalogParametricArray(
	const PinML &pins, const BasicVar &test_value, const BasicVar &limit_low, const BasicVar &limit_high,
	const UTL::TMResultM1D &results, const StringS &units, const StringS &comment, const UnsignedS &test_id, const IntS &ls_id) :
	DatalogBaseUserData(),
    dataPtr(std::make_shared<Impl>(
        SV_TYPE_NONE,
        pins,
        test_value,
        limit_low,
        limit_high,
        results,
        units,
        comment,
        test_id,
        ls_id
    ))
{
    auto & data = *dataPtr;
    bool IsValid = false;
    if (pins != UTL_VOID)
        UTL_UpdateCachedPinGroupInfo(pins);
    if (data.TestValue != UTL_VOID) {
	int len = 0;
   	if ((UTL_SV_Helpers::GetVarConfig(data.TestValue) == SV_ARRAY_M1D) && (ValidateValues(data.TestValue, data.LimitLow, data.LimitHigh, len))) {
	    IsValid = true;
	    if ((data.Results == UTL_VOID) || (data.Results.GetSize() != len))
		IsValid = false;
	    if (IsValid)
	    	data.Type = UTL_SV_Helpers::GetVarType(data.TestValue);
	}
	if (IsValid == false) {
	    data.TestValue = UTL_VOID;
	    data.LimitLow = UTL_VOID;
	    data.LimitHigh = UTL_VOID;
	}
    }
}

DatalogParametricArray::DatalogParametricArray(const DatalogParametricArray &ot) :
	DatalogBaseUserData(),
    dataPtr(ot.dataPtr)
{
}

DatalogParametricArray::~DatalogParametricArray()
{
}

DatalogParametricArray &DatalogParametricArray::operator=(const DatalogParametricArray &ot)
{
    dataPtr = ot.dataPtr;
    return *this;
}

const PinML &DatalogParametricArray::GetPins() const
{
    return dataPtr->Pins;
}

const UTL::TMResultM1D &DatalogParametricArray::GetResults() const
{
    return dataPtr->Results;
}

const StringS &DatalogParametricArray::GetUnits() const
{
    return dataPtr->Units;
}

const StringS &DatalogParametricArray::GetComment() const
{
    return dataPtr->Comment;
}

const UnsignedS &DatalogParametricArray::GetTestID() const
{
    return dataPtr->TestID;
}

const IntS &DatalogParametricArray::GetLimitStructID() const
{
    return dataPtr->LimitStructID;
}

int DatalogParametricArray::GetNumValues(Values which) const
{
    const BasicVar &MVal = GetBaseM1DData(which);
    if (MVal != UTL_VOID) {
        switch (UTL_SV_Helpers::GetVarType(MVal)) {
            case SV_FLOAT: return static_cast<const FloatM1D &>(MVal).GetSize();
            case SV_INT:   return static_cast<const IntM1D &>(MVal).GetSize();
            case SV_UINT:  return static_cast<const UnsignedM1D &>(MVal).GetSize();
            default:       break;
        }
    }
    return 0;
}

SV_TYPE DatalogParametricArray::GetType() const
{
    return dataPtr->Type;
}

bool DatalogParametricArray::Valid(Values which) const
{
    auto & data = *dataPtr;
    switch(which) {
	case Test:         return (data.TestValue != UTL_VOID && data.TestValue != UTL_VOID_VALUE) ? true : false;
	case LowLimit:     return (data.LimitLow != UTL_VOID && data.LimitLow != UTL_VOID_VALUE) ? true : false;
	case HighLimit:    return (data.LimitHigh != UTL_VOID && data.LimitHigh != UTL_VOID_VALUE) ? true : false;
	default:		break;
    }
    return false;
}

FloatM1D DatalogParametricArray::GetFloatValue(Values which) const
{
    auto & data = *dataPtr;
    if (data.Type != SV_FLOAT)
        return UTL_VOID;

    switch (which) {
      case Test:
          if (data.TestValue != UTL_VOID && data.TestValue != UTL_VOID_VALUE) {
              switch (UTL_SV_Helpers::GetVarType(data.TestValue)) {
                case SV_FLOAT: return           static_cast<const FloatM1D &>(data.TestValue);
                case SV_INT  : return (FloatM1D)static_cast<const IntM1D &>(data.TestValue);
                case SV_UINT : return (FloatM1D)static_cast<const UnsignedM1D &>(data.TestValue);
                default: break;
              }
          }
          break;

      case LowLimit:
          if (data.LimitLow != UTL_VOID && data.LimitLow != UTL_VOID_VALUE) {
              switch (UTL_SV_Helpers::GetVarType(data.LimitLow)) {
                case SV_FLOAT: return           static_cast<const FloatM1D &>(data.LimitLow);
                case SV_INT  : return (FloatM1D)static_cast<const IntM1D &>(data.LimitLow);
                case SV_UINT : return (FloatM1D)static_cast<const UnsignedM1D &>(data.LimitLow);
                default: break;
              }
          }
          break;

      case HighLimit:
          if (data.LimitHigh != UTL_VOID && data.LimitHigh != UTL_VOID_VALUE) {
              switch (UTL_SV_Helpers::GetVarType(data.LimitHigh)) {
                case SV_FLOAT: return           static_cast<const FloatM1D &>(data.LimitHigh);
                case SV_INT  : return (FloatM1D)static_cast<const IntM1D &>(data.LimitHigh);
                case SV_UINT : return (FloatM1D)static_cast<const UnsignedM1D &>(data.LimitHigh);
                default: break;
              }
          }
          break;

      default: break;
    }
    return UTL_VOID;
}

IntM1D DatalogParametricArray::GetIntValue(Values which) const
{
    auto & data = *dataPtr;
    if (data.Type != SV_INT)
        return UTL_VOID;

    switch (which) {
      case Test:
          if (data.TestValue != UTL_VOID && data.TestValue != UTL_VOID_VALUE) {
              switch (UTL_SV_Helpers::GetVarType(data.TestValue)) {
                case SV_FLOAT: return (IntM1D)static_cast<const FloatM1D &>(data.TestValue);
                case SV_INT  : return         static_cast<const IntM1D &>(data.TestValue);
                case SV_UINT : return (IntM1D)static_cast<const UnsignedM1D &>(data.TestValue);
                default: break;
              }
          }
          break;

      case LowLimit:
          if (data.LimitLow != UTL_VOID && data.LimitLow != UTL_VOID_VALUE) {
              switch (UTL_SV_Helpers::GetVarType(data.LimitLow)) {
                case SV_FLOAT: return (IntM1D)static_cast<const FloatM1D &>(data.LimitLow);
                case SV_INT  : return         static_cast<const IntM1D &>(data.LimitLow);
                case SV_UINT : return (IntM1D)static_cast<const UnsignedM1D &>(data.LimitLow);
                default: break;
              }
          }
          break;

      case HighLimit:
          if (data.LimitHigh != UTL_VOID && data.LimitHigh != UTL_VOID_VALUE) {
              switch (UTL_SV_Helpers::GetVarType(data.LimitHigh)) {
                case SV_FLOAT: return (IntM1D)static_cast<const FloatM1D &>(data.LimitHigh);
                case SV_INT  : return         static_cast<const IntM1D &>(data.LimitHigh);
                case SV_UINT : return (IntM1D)static_cast<const UnsignedM1D &>(data.LimitHigh);
                default: break;
              }
          }
          break;

      default: break;
    }
    return UTL_VOID;
}

UnsignedM1D DatalogParametricArray::GetUnsignedValue(Values which) const
{
    auto & data = *dataPtr;
    if (data.Type != SV_UINT)
        return UTL_VOID;

    switch (which) {
      case Test:
          if (data.TestValue != UTL_VOID && data.TestValue != UTL_VOID_VALUE) {
              switch (UTL_SV_Helpers::GetVarType(data.TestValue)) {
                case SV_FLOAT: return (UnsignedM1D)static_cast<const FloatM1D &>(data.TestValue);
                case SV_INT  : return (UnsignedM1D)static_cast<const IntM1D &>(data.TestValue);
                case SV_UINT : return              static_cast<const UnsignedM1D &>(data.TestValue);
                default: break;
              }
          }
          break;

      case LowLimit:
          if (data.LimitLow != UTL_VOID && data.LimitLow != UTL_VOID_VALUE) {
              switch (UTL_SV_Helpers::GetVarType(data.LimitLow)) {
                case SV_FLOAT: return (UnsignedM1D)static_cast<const FloatM1D &>(data.LimitLow);
                case SV_INT  : return (UnsignedM1D)static_cast<const IntM1D &>(data.LimitLow);
                case SV_UINT : return              static_cast<const UnsignedM1D &>(data.LimitLow);
                default: break;
              }
          }
          break;

      case HighLimit:
          if (data.LimitHigh != UTL_VOID && data.LimitHigh != UTL_VOID_VALUE) {
              switch (UTL_SV_Helpers::GetVarType(data.LimitHigh)) {
                case SV_FLOAT: return (UnsignedM1D)static_cast<const FloatM1D &>(data.LimitHigh);
                case SV_INT  : return (UnsignedM1D)static_cast<const IntM1D &>(data.LimitHigh);
                case SV_UINT : return              static_cast<const UnsignedM1D &>(data.LimitHigh);
                default: break;
              }
          }
          break;

      default: break;
    }
    return UTL_VOID;
}

const BasicVar &DatalogParametricArray::GetBaseS1DData(Values which, SITE site) const
{
    const BasicVar &MVal = GetBaseM1DData(which);
    if (MVal != UTL_VOID) {
	switch(UTL_SV_Helpers::GetVarType(MVal)) {
	    case SV_FLOAT:	return GetSiteData(static_cast<const FloatM1D &>(MVal),site);
	    case SV_INT:	return GetSiteData(static_cast<const IntM1D &>(MVal),site);
	    case SV_UINT:	return GetSiteData(static_cast<const UnsignedM1D &>(MVal),site);
	    default:		break;
	}
    }
    return UTL_VOID;
}

const BasicVar &DatalogParametricArray::GetBaseM1DData(Values which) const
{
    auto & data = *dataPtr;
    switch(which) {
	case Test:	return (UTL_SV_Helpers::GetVarConfig(data.TestValue) == SV_ARRAY_M1D) ? data.TestValue : UTL_VOID;
	case LowLimit:	return (UTL_SV_Helpers::GetVarConfig(data.LimitLow) == SV_ARRAY_M1D) ? data.LimitLow : UTL_VOID;
	case HighLimit:	return (UTL_SV_Helpers::GetVarConfig(data.LimitHigh) == SV_ARRAY_M1D) ? data.LimitHigh : UTL_VOID;
	default:	break;
    }
    return UTL_VOID;
}

void DatalogParametricArray::StuffSData(BasicVar &Var, Values which, int index, SITE site) const
{
    const BasicVar &M1DVal = GetBaseM1DData(which);
    if (M1DVal != UTL_VOID) {
        switch(UTL_SV_Helpers::GetVarType(M1DVal)) {
        case SV_FLOAT: {
            const double *start = nullptr, *end = nullptr;
            int size = UTL_SV_Helpers::GetPointersForSite(M1DVal, site, start, end);
            if ((index >= 0) && (index < size)) {
                double val = start[index];
                if (!isValidVal(val))
                    Var = UTL_VOID;
                else
                    Var = FloatS(val);
                return;
            }
        }
        break;
        case SV_INT: {
            const int *start = nullptr, *end = nullptr;
            int size = UTL_SV_Helpers::GetPointersForSite(M1DVal, site, start, end);
            if ((index >= 0) && (index < size)) {
                int val = start[index];
                if (!isValidVal(val))
                    Var = UTL_VOID;
                else
                    Var = IntS(val);
                return;
            }
        }
        break;
        case SV_UINT: {
            const unsigned int *start = nullptr, *end = nullptr;
            int size = UTL_SV_Helpers::GetPointersForSite(M1DVal, site, start, end);
            if ((index >= 0) && (index < size)) {
                unsigned int val = start[index];
                if (!isValidVal(val))
                    Var = UTL_VOID;
                else
                    Var = UnsignedS(val);
                return;
            }
        }
        break;
	default:
	break;
	}
    }
    Var = UTL_VOID;
}

// ***************************************************************************** 

struct DatalogFunctional::Impl
{
    PinML Pins;         // Optional Pin or PinGroup related to the TestValue
    TMResultM Result;   // Multisite test result
    StringS Comment;    // Optional user comment string.
    UnsignedS TestID;   // TestID for data
    IntS LimitStructID; // Limit Struct lookup or -1 if not applicable.
};

DatalogFunctional::DatalogFunctional() :
	DatalogBaseUserData(),
    dataPtr(std::make_shared<Impl>(Impl{
        UTL_VOID,
        UTL_VOID,
        UTL_VOID,
        UTL_VOID,
        -1
    }))
{
}

DatalogFunctional::DatalogFunctional(  
	const PinML &pins, 
	const UTL::TMResultM &result, 
	const StringS &comment, 
	const UnsignedS &test_id) :
	DatalogBaseUserData(),
    dataPtr(std::make_shared<Impl>(Impl{
        pins,
        result,
        comment,
        test_id,
        -1
    }))
{
    if (pins != UTL_VOID)
        UTL_UpdateCachedPinGroupInfo(pins);
}

DatalogFunctional::DatalogFunctional(  
	const PinML &pins, 
	const UTL::TMResultM &result, 
	const StringS &comment, 
	const UnsignedS &test_id,
        const IntS &ls_id) :
	DatalogBaseUserData(),
    dataPtr(std::make_shared<Impl>(Impl{
        pins,
        result,
        comment,
        test_id,
        ls_id
    }))
{
    if (pins != UTL_VOID)
        UTL_UpdateCachedPinGroupInfo(pins);
}

DatalogFunctional::DatalogFunctional(const DatalogFunctional &ot) :
	DatalogBaseUserData(),
    dataPtr(ot.dataPtr)
{
}

DatalogFunctional::~DatalogFunctional()
{
}

DatalogFunctional &DatalogFunctional::operator=(const DatalogFunctional &ot)
{
    dataPtr = ot.dataPtr;
    return *this;
}

const PinML &DatalogFunctional::GetPins() const
{
    return dataPtr->Pins;
}

const UTL::TMResultM &DatalogFunctional::GetResult() const
{
    return dataPtr->Result;
}

const StringS &DatalogFunctional::GetComment() const
{
    return dataPtr->Comment;
}

const UnsignedS &DatalogFunctional::GetTestID() const
{
    return dataPtr->TestID;
}

const IntS &DatalogFunctional::GetLimitStructID() const
{
    return dataPtr->LimitStructID;
}

// ***************************************************************************** 

DatalogText::DatalogText(const StringS &text, bool is_debug) :
	DatalogBaseUserData(),
	Text(text),
	IsDebug(is_debug)
{
}

DatalogText::DatalogText(const DatalogText &ot) :
	DatalogBaseUserData(),
	Text(ot.Text),
	IsDebug(ot.IsDebug)
{
}

DatalogText::~DatalogText()
{
}

DatalogText &DatalogText::operator=(const DatalogText &ot)
{
    Text = ot.Text;
    IsDebug = ot.IsDebug;
    return *this;
}

const StringS &DatalogText::GetText() const
{
    return Text;
}

bool DatalogText::GetIsDebug() const
{
    return IsDebug;
}

// ***************************************************************************** 

DatalogGeneric::DatalogGeneric(const ArrayOfBasicVar &data) :
	DatalogBaseUserData(),
	Data(data)
{
}

DatalogGeneric::DatalogGeneric(const DatalogGeneric &ot) :
	DatalogBaseUserData(),
	Data(ot.Data)
{
}

DatalogGeneric::~DatalogGeneric()
{
}

DatalogGeneric &DatalogGeneric::operator=(const DatalogGeneric &ot)
{
    Data = ot.Data;
    return *this;
}

const ArrayOfBasicVar &DatalogGeneric::GetData() const
{
    return Data;
}

// ***************************************************************************** 

void UTLTsrValues::
AddValue(double val)
{
    if (val < Min)
	Min = val;
    if (val > Max)
	Max = val;
    Sum += val;
    SumOfSquare += (val * val);
    LastValue = val;
}

// ***************************************************************************** 

UTLTsrBase::
UTLTsrBase(TSRRecType type) : Stat(), Type(type)
{
}

UTLTsrBase::
UTLTsrBase(const UTLTsrBase &ot) : Stat(), Type(ot.Type)
{
    *this = ot;
}

UTLTsrBase::
~UTLTsrBase()
{
    Reset();
    Type = None;
}

UTLTsrBase &UTLTsrBase::
operator = (const UTLTsrBase &ot)
{
    UTLTsrBase::operator = (ot);
    Stat = ot.Stat;
    return *this;
}

// ***************************************************************************** 

UTLPtrData::
UTLPtrData() : UTLTsrBase(UTLTsrBase::PTR), Vals()
{
}

UTLPtrData::
UTLPtrData(const UTLPtrData &ot) : UTLTsrBase(ot), Vals()
{
    *this = ot;
}

UTLPtrData::
~UTLPtrData()
{
}

UTLPtrData &UTLPtrData::
operator = (const UTLPtrData &ot)
{
    UTLTsrBase::operator = (ot);
    Vals = ot.Vals;
    return *this;
}

void UTLPtrData::
AddResult(TM_RESULT res, double val)
{
    UTLTsrBase::AddResult(res);
    Vals.AddValue(val);
}

// ***************************************************************************** 

UTLMprData::
UTLMprData() : UTLTsrBase(UTLTsrBase::MPR), OverallValues(), PinLookup(), PinStats(), PinValues()
{
}

UTLMprData::
UTLMprData(const UTLMprData &ot) : UTLTsrBase(ot), OverallValues(), PinLookup(), PinStats(), PinValues()
{
    *this = ot;
}

UTLMprData::
~UTLMprData()
{
}

UTLMprData &UTLMprData::
operator = (const UTLMprData &ot)
{
    UTLTsrBase::operator = (ot);
    OverallValues = ot.OverallValues;
    PinLookup = ot.PinLookup;
    PinStats = ot.PinStats;
    PinValues = ot.PinValues;
    return *this;
}


void UTLMprData::
SetPins(int npins, int *pins)
{
    if (npins != PinLookup.size()) {
	PinLookup.clear();
	PinStats.clear();
	PinValues.clear();
	OverallValues.Reset();
	UTLTsrBase::Reset();
	if (npins > 0) {
	    for (int ii = 0; ii < npins; ii++)
		PinLookup[pins[ii]] = ii;
	    PinStats.resize(npins);
	    PinValues.resize(npins);
	}
    }
}

void UTLMprData::
AddResult(int pin, TM_RESULT res, double val)
{
    auto it1 = PinLookup.lower_bound(pin);
    if (it1 == PinLookup.end() || PinLookup.key_comp()(pin, it1->first)) {
		int loc = PinLookup.size();
		PinStats.resize(loc + 1);
		PinValues.resize(loc + 1);
        it1 = PinLookup.insert(it1, std::make_pair(pin, loc));
    }
    
		int index = it1 -> second;
		if ((index >= 0) && (index < PinStats.size())) {
        PinStats[index].AddResult(res);
        PinValues[index].AddValue(val);
		}
    UTLTsrBase::AddResult(res);
    OverallValues.AddValue(val);
}

void UTLMprData::
AddResults(int npins, const int *pins, const TM_RESULT *res, const double *vals)
{
    if (pins == nullptr || res == nullptr || vals == nullptr)
        return;

    for (int ii = 0; ii < npins; ii++)
        AddResult(pins[ii], res[ii], vals[ii]);
}


int UTLMprData::
GetNumPins() const
{
    return PinLookup.size();
}


static UTLTsrStat utl_DefTsrStat;


const UTLTsrStat &UTLMprData::
GetPinStat(int index) const
{
    if ((index >= 0) && (index < PinLookup.size()))
	return PinStats[index];
    return utl_DefTsrStat;
}

static UTLTsrValues utl_DefTsrValues;


const UTLTsrValues &UTLMprData::
GetPinValues(int index) const
{
    if ((index >= 0) && (index < PinLookup.size()))
	return PinValues[index];
    return utl_DefTsrValues;
}

// ***************************************************************************** 

UTLFtrData::
UTLFtrData() : UTLTsrBase(UTLTsrBase::FTR)
{
}

UTLFtrData::
UTLFtrData(const UTLFtrData &ot) : UTLTsrBase(ot)
{
}

UTLFtrData::
~UTLFtrData()
{
}

UTLFtrData &UTLFtrData::
operator = (const UTLFtrData &ot)
{
    UTLTsrBase::operator = (ot);
    return *this;
}

// ***************************************************************************** 

UTLTsrSiteDatabase::
UTLTsrSiteDatabase() : Recs()
{
}

UTLTsrSiteDatabase::
UTLTsrSiteDatabase(const UTLTsrSiteDatabase &ot) : Recs()
{
    *this = ot;
}

UTLTsrSiteDatabase::
~UTLTsrSiteDatabase()
{
    int size = Recs.size();
    for (int ii = 0; ii < size; ii++) {
	UTLTsrBase *rec = Recs[ii];
	if (rec != NULL) {
	    delete rec;
	    Recs[ii] = NULL;
	}
    }
}

UTLTsrSiteDatabase &UTLTsrSiteDatabase::
operator = (const UTLTsrSiteDatabase &ot)
{
    Recs.clear();
    Recs.resize(ot.Recs.size());
    for (int ii = 0; ii < ot.Recs.size(); ii++) {
	const UTLTsrBase *rec = ot.Recs[ii];
	if (rec != NULL) {
	    switch(rec -> GetType()) {
		case UTLTsrBase::PTR:
		    Recs[ii] = new UTLPtrData(*((UTLPtrData *)rec));
		    break;
		case UTLTsrBase::MPR:
		    Recs[ii] = new UTLMprData(*((UTLMprData *)rec));
		    break;
		case UTLTsrBase::FTR:
		    Recs[ii] = new UTLFtrData(*((UTLFtrData *)rec));
		    break;
		default:
		    break;
	    }
	}
    }
    return *this;
}

void UTLTsrSiteDatabase::
ResetLastResults()
{
    for (int ii = 0; ii < Recs.size(); ii++)
	if (Recs[ii] != NULL)
	    Recs[ii] -> ResetLastResult();
}

void UTLTsrSiteDatabase::
AddResult(int index, const TMResultS &res)
{
    if (Resize(index)) {
	UTLTsrBase *rec = Recs[index];
	if (rec == NULL)
	    Recs[index] = rec = new UTLFtrData();
	if ((rec != NULL) && (rec -> GetType() == UTLTsrBase::FTR))
	    rec -> AddResult(res);
    }
}

void UTLTsrSiteDatabase::
AddResult(int index, const TMResultS &res, const FloatS &val)
{
    if (Resize(index)) {
	UTLTsrBase *rec = Recs[index];
	if (rec == NULL)
	    Recs[index] = rec = new UTLPtrData();
	if ((rec != NULL) && (rec -> GetType() == UTLTsrBase::PTR))
	    ((UTLPtrData *)rec) -> AddResult(res, (double)val);
    }
}

void UTLTsrSiteDatabase::
AddResult(int index, const TMResultS &res, const IntS &val)
{
    if (Resize(index)) {
	UTLTsrBase *rec = Recs[index];
	if (rec == NULL)
	    Recs[index] = rec = new UTLPtrData();
	if ((rec != NULL) && (rec -> GetType() == UTLTsrBase::PTR))
	    ((UTLPtrData *)rec) -> AddResult(res, (double)val);
    }
}

void UTLTsrSiteDatabase::
AddResult(int index, const TMResultS &res, const UnsignedS &val)
{
    if (Resize(index)) {
	UTLTsrBase *rec = Recs[index];
	if (rec == NULL)
	    Recs[index] = rec = new UTLPtrData();
	if ((rec != NULL) && (rec -> GetType() == UTLTsrBase::PTR))
	    ((UTLPtrData *)rec) -> AddResult(res, (double)val);
    }
}

template<class T>
void UTLTsrSiteDatabase::AddResultImpl(int index, const PinML &pins, const TMResultS1D &res, const T &val)
{
    typedef typename T::type type;
    if (!Resize(index))
        return;

    UTLTsrBase *& rec = Recs[index];
    if (rec == nullptr)
        rec = new UTLMprData();

    if (rec == nullptr || rec -> GetType() != UTLTsrBase::MPR)
        return;

    // val and res must be the same size
    // pins must be the same size as val if there are pins
    size_t count = val.GetSize();

    UTLMprData & mprRec = static_cast<UTLMprData&>(*rec);

    int const * beginRes = nullptr, * endRes = nullptr;
    type const * beginVal = nullptr, * endVal = nullptr;
    if (!UTL_SV_Helpers::GetPointers(res, beginRes, endRes) ||
        !UTL_SV_Helpers::GetPointers(val, beginVal, endVal))
        return;

    if (pins.Valid())
    {
        const utl_IPinML &ipinml = UTL_GetInternalPinML(pins);
        SITE firstSite = utl_Sites::GetFirstActiveSite();

        for (int idx = 0; idx < count; ++idx)
        {
            int pgid = ipinml.GetPinRec(firstSite, idx).GetPgid();
            mprRec.AddResult(pgid, static_cast<TM_RESULT>(*beginRes), *beginVal);

            ++beginRes;
            ++beginVal;
        }
    }
    else
    {
        for (int idx = 0; idx < count; ++idx)
        {
            mprRec.AddResult(-1, static_cast<TM_RESULT>(*beginRes), *beginVal);

            ++beginRes;
            ++beginVal;
        }
    }        
}

void UTLTsrSiteDatabase::
AddResult(int index, const int *pins, int npins, const UTL::TM_RESULT *res, int nres, const double *values, int nvals)
{
    if (!Resize(index))
        return;

    UTLTsrBase *& rec = Recs[index];
    if (rec == nullptr)
        rec = new UTLMprData();

    if (rec == nullptr || rec -> GetType() != UTLTsrBase::MPR)
        return;
    if (res == nullptr || values == nullptr || nres == 0 || nvals == 0 || nres != nvals)
        return;
    UTLMprData & mprRec = static_cast<UTLMprData&>(*rec);
    if (npins == nvals) {
       for (int idx = 0; idx < nvals; ++idx)
           mprRec.AddResult(pins[idx], res[idx], values[idx]);
    }
    else {
       for (int idx = 0; idx < nvals; ++idx)
           mprRec.AddResult(-1, res[idx], values[idx]);
    }
}

void UTLTsrSiteDatabase::
AddResult(int index, const int *pins, int npins, const UTL::TM_RESULT *res, int nres, const int *values, int nvals)
{
    if (!Resize(index))
        return;

    UTLTsrBase *& rec = Recs[index];
    if (rec == nullptr)
        rec = new UTLMprData();

    if (rec == nullptr || rec -> GetType() != UTLTsrBase::MPR)
        return;
    if (res == nullptr || values == nullptr || nres == 0 || nvals == 0 || nres != nvals)
        return;
    UTLMprData & mprRec = static_cast<UTLMprData&>(*rec);
    if (npins == nvals) {
       for (int idx = 0; idx < nvals; ++idx)
           mprRec.AddResult(pins[idx], res[idx], values[idx]);
    }
    else {
       for (int idx = 0; idx < nvals; ++idx)
           mprRec.AddResult(-1, res[idx], values[idx]);
    }
}

void UTLTsrSiteDatabase::
AddResult(int index, const int *pins, int npins, const UTL::TM_RESULT *res, int nres, const unsigned int *values, int nvals)
{
    if (!Resize(index))
        return;

    UTLTsrBase *& rec = Recs[index];
    if (rec == nullptr)
        rec = new UTLMprData();

    if (rec == nullptr || rec -> GetType() != UTLTsrBase::MPR)
        return;
    if (res == nullptr || values == nullptr || nres == 0 || nvals == 0 || nres != nvals)
        return;
    UTLMprData & mprRec = static_cast<UTLMprData&>(*rec);
    if (npins == nvals) {
       for (int idx = 0; idx < nvals; ++idx)
           mprRec.AddResult(pins[idx], res[idx], values[idx]);
    }
    else {
       for (int idx = 0; idx < nvals; ++idx)
           mprRec.AddResult(-1, res[idx], values[idx]);
    }
}

void UTLTsrSiteDatabase::
AddResult(int index, const PinML &pins, const TMResultS1D &res, const FloatS1D &val)
{
    AddResultImpl(index, pins, res, val);
}

void UTLTsrSiteDatabase::
AddResult(int index, const PinML &pins, const TMResultS1D &res, const IntS1D &val)
{
    AddResultImpl(index, pins, res, val);
}

void UTLTsrSiteDatabase::
AddResult(int index, const PinML &pins, const TMResultS1D &res, const UnsignedS1D &val)
{
    AddResultImpl(index, pins, res, val);
}

void UTLTsrSiteDatabase::
AddResult(int index, const UTL::TM_RESULT &res)
{
    if (Resize(index)) {
	UTLTsrBase *rec = Recs[index];
	if (rec == NULL)
	    Recs[index] = rec = new UTLFtrData();
	if ((rec != NULL) && (rec -> GetType() == UTLTsrBase::FTR))
	    rec -> AddResult(res);
    }
}

void UTLTsrSiteDatabase::
AddResult(int index, const UTL::TM_RESULT &res, const double &val)
{
    if (Resize(index)) {
	UTLTsrBase *rec = Recs[index];
	if (rec == NULL)
	    Recs[index] = rec = new UTLPtrData();
	if ((rec != NULL) && (rec -> GetType() == UTLTsrBase::PTR))
	    ((UTLPtrData *)rec) -> AddResult(res, val);
    }
}

void UTLTsrSiteDatabase::
AddResult(int index, const UTL::TM_RESULT &res, const int &val)
{
    if (Resize(index)) {
	UTLTsrBase *rec = Recs[index];
	if (rec == NULL)
	    Recs[index] = rec = new UTLPtrData();
	if ((rec != NULL) && (rec -> GetType() == UTLTsrBase::PTR))
	    ((UTLPtrData *)rec) -> AddResult(res, (double)val);
    }
}

void UTLTsrSiteDatabase::
AddResult(int index, const UTL::TM_RESULT &res, const unsigned int &val)
{
    if (Resize(index)) {
	UTLTsrBase *rec = Recs[index];
	if (rec == NULL)
	    Recs[index] = rec = new UTLPtrData();
	if ((rec != NULL) && (rec -> GetType() == UTLTsrBase::PTR))
	    ((UTLPtrData *)rec) -> AddResult(res, (double)val);
    }
}

const UTLTsrBase *UTLTsrSiteDatabase::
GetSiteRec(int index) const
{
    if ((index >= 0) && (index < Recs.size()))
	return Recs[index];
    return NULL;
}

bool UTLTsrSiteDatabase::
Resize(int index)
{
    if (index < 0)
	return false;
    if (index >= Recs.size())
	Recs.resize(index + 1);
    return true;
}

// ***************************************************************************** 

#define USER_DEF_BIT 	1
#define USER_FRC_BIT	2
#define SYS_FRC_BIT	4

UTLTsrDatabase::
UTLTsrDatabase() : Lookup(), TSRInfo(), Sites(), Enable(USER_DEF_BIT)
{
    SITE max_site = LoadedSites.GetLargestSite();
    Sites.resize(max_site + 1);
}

UTLTsrDatabase::
UTLTsrDatabase(const UTLTsrDatabase &ot) : Lookup(ot.Lookup), TSRInfo(ot.TSRInfo), Sites(ot.Sites), Enable(ot.Enable)
{
}

UTLTsrDatabase::
~UTLTsrDatabase()
{
}

UTLTsrDatabase &UTLTsrDatabase::
operator = (const UTLTsrDatabase &ot)
{
    Lookup = ot.Lookup;
    TSRInfo = ot.TSRInfo;
    Sites = ot.Sites;
    return *this;
}

void UTLTsrDatabase::
Reset()
{
    Lookup.clear();
    TSRInfo.clear();
    Sites.clear();
    SITE max_site = LoadedSites.GetLargestSite();
    Sites.resize(max_site + 1);
}

void UTLTsrDatabase::
ResetLastResults()
{
    for (int ii = SITE_1; ii < Sites.size(); ii++)
	Sites[ii].ResetLastResults();
}

void UTLTsrDatabase::
AddResult(const IntS &test_num, const StringS &test_text, const TMResultM &res)
{
    int index = GetIndex((int)test_num, (const char *)test_text);
    if ((index >= 0) && res.Valid()) {
	for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1)
	    Sites[*s1].AddResult(index, res[*s1]);
    }
}

void UTLTsrDatabase::
AddResult(const IntS &test_num, const StringS &test_text, const TMResultM &res, const FloatM &val)
{
    int index = GetIndex((int)test_num, (const char *)test_text);
    if ((index >= 0) && res.Valid() && val.Valid()) {
	for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1)
	    Sites[*s1].AddResult(index, res[*s1], val[*s1]);
    }
}

void UTLTsrDatabase::
AddResult(const IntS &test_num, const StringS &test_text, const TMResultM &res, const IntM &val)
{
    int index = GetIndex((int)test_num, (const char *)test_text);
    if ((index >= 0) && res.Valid() && val.Valid()) {
	for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1)
	    Sites[*s1].AddResult(index, res[*s1], val[*s1]);
    }
}

void UTLTsrDatabase::
AddResult(const IntS &test_num, const StringS &test_text, const TMResultM &res, const UnsignedM &val)
{
    int index = GetIndex((int)test_num, (const char *)test_text);
    if ((index >= 0) && res.Valid() && val.Valid()) {
	for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1)
	    Sites[*s1].AddResult(index, res[*s1], val[*s1]);
    }
}

void UTLTsrDatabase::
AddResult(const IntS &test_num, const StringS &test_text, const PinML &pins, const TMResultM1D &res, const FloatM1D &val)
{
    int index = GetIndex((int)test_num, (const char *)test_text);
    if ((index >= 0) && res.Valid() && val.Valid()) {
        int nsites = 0, npins = 0;
        int *ppins = nullptr;
        const SITE *sites = UTL_SiteInfo::GetActiveSites(nsites);
        if (pins.Valid()) {
            int pgid = UTL_GetPgidFromPinML(pins);
            ppins = EV_Pgid(pgid).GetPinList(npins);
        }
        for (int si = 0; si < nsites; ++si) {
            const TM_RESULT *rstart = nullptr, *rend = nullptr;
            int rsize = UTL_SV_Helpers::GetPointersForSite(res, sites[si], rstart, rend);
            const double *vstart = nullptr, *vend = nullptr;
            int vsize = UTL_SV_Helpers::GetPointersForSite(val, sites[si], vstart, vend);
            if ((rstart != nullptr) && (vstart != nullptr))
                Sites[sites[si]].AddResult(index, ppins, npins, rstart, rsize, vstart, vsize);
        }
    }
}

void UTLTsrDatabase::
AddResult(const IntS &test_num, const StringS &test_text, const PinML &pins, const TMResultM1D &res, const IntM1D &val)
{
    int index = GetIndex((int)test_num, (const char *)test_text);
    if ((index >= 0) && res.Valid() && val.Valid()) {
        int nsites = 0, npins = 0;
        int *ppins = nullptr;
        const SITE *sites = UTL_SiteInfo::GetActiveSites(nsites);
        if (pins.Valid()) {
            int pgid = UTL_GetPgidFromPinML(pins);
            ppins = EV_Pgid(pgid).GetPinList(npins);
        }
        for (int si = 0; si < nsites; ++si) {
            const TM_RESULT *rstart = nullptr, *rend = nullptr;
            int rsize = UTL_SV_Helpers::GetPointersForSite(res, sites[si], rstart, rend);
            const int *vstart = nullptr, *vend = nullptr;
            int vsize = UTL_SV_Helpers::GetPointersForSite(val, sites[si], vstart, vend);
            if ((rstart != nullptr) && (vstart != nullptr))
                Sites[sites[si]].AddResult(index, ppins, npins, rstart, rsize, vstart, vsize);
        }
    }
}

void UTLTsrDatabase::
AddResult(const IntS &test_num, const StringS &test_text, const PinML &pins, const TMResultM1D &res, const UnsignedM1D &val)
{
    int index = GetIndex((int)test_num, (const char *)test_text);
    if ((index >= 0) && res.Valid() && val.Valid()) {
        int nsites = 0, npins = 0;
        int *ppins = nullptr;
        const SITE *sites = UTL_SiteInfo::GetActiveSites(nsites);
        if (pins.Valid()) {
            int pgid = UTL_GetPgidFromPinML(pins);
            ppins = EV_Pgid(pgid).GetPinList(npins);
        }
        for (int si = 0; si < nsites; ++si) {
            const TM_RESULT *rstart = nullptr, *rend = nullptr;
            int rsize = UTL_SV_Helpers::GetPointersForSite(res, sites[si], rstart, rend);
            const unsigned int *vstart = nullptr, *vend = nullptr;
            int vsize = UTL_SV_Helpers::GetPointersForSite(val, sites[si], vstart, vend);
            if ((rstart != nullptr) && (vstart != nullptr))
                Sites[sites[si]].AddResult(index, ppins, npins, rstart, rsize, vstart, vsize);
        }
    }
}

void UTLTsrDatabase::
AddResult(const IntS &test_num, const StringS &test_text, const TMResultM &res, const FloatM &val, const StringS &pin_name)
{
    int index = GetIndex((int)test_num, (const char *)test_text, (const char *)pin_name);
    if ((index >= 0) && res.Valid() && val.Valid()) {
        std::vector<double> valv = UTL_SV_Helpers::GetSiteData(val);
        std::vector<TM_RESULT> resv = UTL_SV_Helpers::GetSiteData(res);
        int nsites = 0;
        const SITE *sites = UTL_SiteInfo::GetActiveSites(nsites);
        for (int si = 0; si < nsites; ++si)
            Sites[sites[si]].AddResult(index, resv[sites[si]], valv[sites[si]]);
    }
}

bool UTLTsrDatabase::
GetTSREnable() const
{
    return (Enable & USER_DEF_BIT) ? ((Enable & SYS_FRC_BIT) ? true : false) : ((Enable & USER_FRC_BIT) ? true : false);
}

void UTLTsrDatabase::
SetUserEnable(bool enable, bool use_default)
{
    if (enable)
	Enable |= USER_FRC_BIT;
    else
	Enable &= ~USER_FRC_BIT;
    if (use_default)
	Enable |= USER_DEF_BIT;
    else
	Enable &= ~USER_DEF_BIT;
    UTLDatalogMethod::UpdateTSREnable();		// Will cause the global state to be updated
}

void UTLTsrDatabase::
SetSystemEnable(bool enable)
{
    if (enable)
	Enable |= SYS_FRC_BIT;
    else
	Enable &= ~SYS_FRC_BIT;
    UTLDatalogMethod::UpdateTSREnable();		// Will cause the global state to be updated
}

int UTLTsrDatabase::
StuffData(TSRInfoStruct &Info)
{
    int num_recs = TSRInfo.size();
    Info.TestNum.Resize(num_recs, -1, SV_CONTENT_LOSE);
    Info.TestText.Resize(num_recs, SV_CONTENT_LOSE);
    Info.PinName.Resize(num_recs, SV_CONTENT_LOSE);
    Info.TestType.Resize(num_recs, " ", SV_CONTENT_LOSE);
    Info.NumTested.Resize(num_recs, 0, SV_CONTENT_LOSE);
    Info.NumFails.Resize(num_recs, 0, SV_CONTENT_LOSE);
    Info.PassPercent.Resize(num_recs, 0.0, SV_CONTENT_LOSE);
    Info.MinValue.Resize(num_recs, 0.0, SV_CONTENT_LOSE);
    Info.MaxValue.Resize(num_recs, 0.0, SV_CONTENT_LOSE);
    Info.Sums.Resize(num_recs, 0.0, SV_CONTENT_LOSE);
    Info.SumOfSquares.Resize(num_recs, 0.0, SV_CONTENT_LOSE);
    Info.LastStatus.Resize(num_recs, TM_NOTEST, SV_CONTENT_LOSE);
    Info.LastValue.Resize(num_recs, UTL_VOID_VALUE, SV_CONTENT_LOSE);
    for (int ii = 0; ii < num_recs; ii++) {
	Info.TestNum[ii] = TSRInfo[ii].TestNum;
	Info.TestText[ii] = TSRInfo[ii].TestText.c_str();
	Info.PinName[ii] = TSRInfo[ii].PinName.c_str();
	bool NotDone = true;
	for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
	    SITE site = *s1;
	    const UTLTsrBase *rec = Sites[site].GetSiteRec(ii);
	    if (rec != NULL) {
		UTLTsrBase::TSRRecType type = rec -> GetType();
		if (type != UTLTsrBase::None) {
		    const UTLTsrStat &stat = rec -> GetStatusRec();
		    Info.NumTested[site][ii] = stat.NumTested;
		    Info.NumFails[site][ii] = stat.NumFails;
		    Info.LastStatus[site][ii] = stat.LastResult;
		    Info.PassPercent[site][ii] = double(stat.NumTested - stat.NumFails) / double(stat.NumTested);
		    if (type == UTLTsrBase::PTR) {
			if (NotDone) {
			    Info.TestType[ii] = "P";
			    NotDone = false;
			}
			const UTLPtrData *ptr_rec = dynamic_cast<const UTLPtrData *>(rec);
			if (ptr_rec != NULL) {
			    const UTLTsrValues &val = ptr_rec -> GetValues();
			    Info.MinValue[site][ii] = val.Min;
			    Info.MaxValue[site][ii] = val.Max;
			    Info.Sums[site][ii] = val.Sum;
			    Info.SumOfSquares[site][ii] = val.SumOfSquare;
			    if (stat.LastResult != TM_NOTEST)
			    	Info.LastValue[site][ii] = val.LastValue;
			}
		    }
		    else if (type == UTLTsrBase::MPR) {
			if (NotDone) {
			    Info.TestType[ii] = "M";
			    NotDone = false;
			}
			const UTLMprData *mpr_rec = dynamic_cast<const UTLMprData *>(rec);
			if (mpr_rec != NULL) {
			    const UTLTsrValues &val = mpr_rec -> GetOverallValues();
			    Info.MinValue[site][ii] = val.Min;
			    Info.MaxValue[site][ii] = val.Max;
			    Info.Sums[site][ii] = val.Sum;
			    Info.SumOfSquares[site][ii] = val.SumOfSquare;
			    if (stat.LastResult != TM_NOTEST)
			    	Info.LastValue[site][ii] = val.LastValue;
			}
		    }
		    else if (NotDone && (type == UTLTsrBase::FTR)) {
			Info.TestType[ii] = "F";
			NotDone = false;
		    }
		}
	    }
	}
    }
    return num_recs;
}


UTLTsrDatabase &UTLTsrDatabase::
GetTSR()
{
    static UTLTsrDatabase *TSR_Production_DB = new UTLTsrDatabase();
    static UTLTsrDatabase *TSR_ILQA_DB = new UTLTsrDatabase();
    if (IsILQARunning)
        return *TSR_ILQA_DB;
    return *TSR_Production_DB;
}

bool UTLTsrDatabase::
DefaultTestText(const char *test_text, std::string &str)
{
    str = "";
    if (test_text != NULL)
	str += test_text;
    bool do_append = (((test_text == NULL) || (strlen(test_text) < 1)) ? true : ((EV_CURTP -> GetDlogAllTestDescInfo() == TRUE) ? true : false));
    if (do_append) {
	EVO_FlowNode *FN = ev_RunTime.GetEVOFlowNode();
	if (FN != NULL) {
	    UTL_UTest *test_obj = (UTL_UTest *)FN->GetExecuteObj();
	    if (test_obj != NULL) {
                switch (test_obj->GetType()) {
                    case EV_UTEST: {
                        addString(str, getTestName(test_obj));
                        UUT_Block *block = ev_RunTime.GetActiveTestBlock();
                        if (block != NULL)
                            addString(str, block->GetTitle());
                        break;
                    }

                    case EV_CTEST:
                        if (ev_RunTime.GetActiveSection() >= 0) {
                            int testIdx = ev_RunTime.GetActiveSectionTest();
                            if (testIdx >= 0) { // entry/exit objects
                                addString(str, ((EVO_CTest *)test_obj)->GetTestName(ev_RunTime.GetActiveSection(), testIdx));
                                break;
                            }
                            UUT_Block *block = ev_RunTime.GetActiveTestBlock();
                            if (block) {
                                const UTL_UTest *parent = block->GetParent();
                                if (parent)
                                    addString(str, getTestName(parent));
                                addString(str, block->GetTitle());
                                break;
                            }
                        }
                        addString(str, getTestName(test_obj));
                        break;

                    default:
                        break;
                }
            }
        }
    }
    return do_append;
}


bool UTLTsrDatabase::
DefaultTestText(const char *test_text, const UTL::PinML &pins, std::string &str)
{
    bool append = DefaultTestText(test_text, str);
    if (/* append */ true && pins.Valid() && (pins.GetNumPins() == 1)) {
	StringS tmpName = pins[0].GetName();
	const char *pname = tmpName;
	if (pname != NULL) {
	    str += "/";
	    str += pname;
	}
	return true;
    }
    return append;
}

UTL::StringS UTLTsrDatabase::
GetPinName(const UTL::PinML &pins)
{
   if (pins.Valid() && (pins.GetNumPins() > 0)) {
	StringS tmpName = pins[0].GetName();
	const char *pname = tmpName;
	if (pname != NULL) {
	    return pname;
	}
   }
   return "";
}

int UTLTsrDatabase::
GetIndex(int test_num, const char *test_text)
{
    int RTN = (test_num < 0) ? ~test_num : test_num;
    auto it1 = Lookup.find(RTN);
    if (it1 == Lookup.end()) {
	int loc = TSRInfo.size();
	UTLTsrNode nd;
	nd.Set(RTN, test_text);
	TSRInfo.push_back(nd);
	Lookup[RTN] = loc;
	return loc;
    }
    return it1 -> second;
}

int UTLTsrDatabase::
GetIndex(int test_num, const char *test_text, const char *pin_name)
{
    int RTN = (test_num < 0) ? ~test_num : test_num;
    auto it1 = Lookup.find(RTN);
    if (it1 == Lookup.end()) {
	int loc = TSRInfo.size();
	UTLTsrNode nd;
	nd.Set(RTN, test_text, pin_name);
	TSRInfo.push_back(nd);
	Lookup[RTN] = loc;
	return loc;
    }
    return it1 -> second;
}

//=======================   DatalogCachedPinInfo  ===========================
// This class is updated by the Unison runtime software. Whenever an Adapterboard
// is resolved, a hidden function is called to update the structure. This structure returns
// an identifier (unique number) to the callers so they can use the identifier to store
// additional information and to track if something got removed or changed. To this end
// the structure has an external interface that points into a cache for Adapterboard,
// PinGroups, and PinType objects. There is also an internal function for identifying 
// Expression based PinGroups which are cached by the DLOG BIF usage before calling the
// Datalog subsystem. This way the Datalog subsystem has read only APIs.

DatalogCachedPinInfo DLPinCache;        // Global instance to keep internal implementation hidden.

static int PinCacheTransaction = 0;
static std::string AdapterboardName;
// Pin Cache
static std::map<int, int> Pgid2Index;   // Indexed by pgid, contans index into Pins variable
static std::set<int> ValidPinIndexes;   // Contains all the currently valid Pin entries
static std::vector<std::tuple<UTL::StringS, UTL::StringS, UTL::StringS, std::map<SITE, UTL::StringS> > > Pins;
// PinGroup Cache
static int NextPinGroupId = 0;
static std::map<int, std::pair<int, int> > PGPgid2Index;
static std::vector<int> InvalidPinGroupIndexes;
static std::vector<int> AvailablePinGroupIndexes;
static std::map<int, std::pair<StringS, std::vector<int> > > PinGroups;
// PinType Cache
static std::map<std::string, std::pair<int, std::string> > PinTypes;   // indexed by PinType name, contains identifiers and string version of PinType type

void UTL_UpdateCachedPinTypeInfo(const EVO_PinType *pt)
{
    if (pt != NULL) {
        std::string ptname(pt -> GetName());
        auto it1 = PinTypes.find(ptname);
        if (it1 == PinTypes.end()) {
            PinTypes[ptname] = std::pair<int, std::string>(0, "");
            it1 = PinTypes.find(ptname);
        }
        it1 -> second.first = pt -> GetPinTypeID();
        it1 -> second.second = pt -> GetPinTypeName(pt -> GetType());
    }
}

#if 0
static void xxx_showPinGroups(int pgid = -1)
{
    if (pgid < 0)
        std::cout << std::endl << "Full Table" << std::endl;
    else
        std::cout << std::endl << "Incremental for pgid " << pgid << std::endl;
    for (auto it1 = PGPgid2Index.begin(); it1 != PGPgid2Index.end(); ++it1) {
        auto it2 = ValidPinGroupIndexes.find(it1 -> second.first);
        std::cout << "    pgid " << it1 -> first << ", group_id " << it1 -> second.first << ", tr count " << it1 -> second.second;
        if (it2 != ValidPinGroupIndexes.end()) {
            int npins = PinGroups[it1 -> second.first].second.size();
            std::cout << ", num_pins " << npins << ", valid = true" << std::endl;
        }
        else
            std::cout << ", valid = false" << std::endl;
    }
}
#endif

void UTL_UpdateCachedPinGroupInfo(const PinML &pins)
{
    if (pins.Valid()) {
        int pgid = UTL_GetPgidFromPinML(pins);
        auto it1 = PGPgid2Index.find(pgid);
        if ((it1 == PGPgid2Index.end()) && (pgid >= 0)) {
            int group_id = 0; 
            if (AvailablePinGroupIndexes.size() > 0) {
                group_id = AvailablePinGroupIndexes.back();
                AvailablePinGroupIndexes.pop_back();
            }
            else
                group_id = NextPinGroupId++;
            StringS name = pins.GetName();
            std::vector<int> pinvec;
            int npins = 0;
            int *pinarr = EV_Pgid(pgid).GetPinList(npins);
            if ((npins == 1) && (pins[0].Valid()))
                name = pins[0].GetName();
            for (int ii = 0; ii < npins; ii++)
                pinvec.push_back(pinarr[ii]);
            PinGroups[group_id] = std::pair<StringS, std::vector<int> >(name, pinvec);
            PGPgid2Index[pgid] = std::pair<int, int>(group_id, IS_PGID(pgid) ? EV_CURTP -> GetGroupTransactionCount()[pgid - EV_GROUP_START] : 0);
        }
        else if (IS_PGID(pgid)) {
            const int count = EV_CURTP -> GetGroupTransactionCount()[pgid - EV_GROUP_START];
            if (count != it1 -> second.second) {
                InvalidPinGroupIndexes.push_back(it1 -> second.first);
                PGPgid2Index.erase(pgid);
                UTL_UpdateCachedPinGroupInfo(pins);
            }
        }
    }
}

void UTL_ResyncCachedPinGroupInfo()
{
    for (int ii = 0; ii < InvalidPinGroupIndexes.size(); ii++) {
        auto it1 = PinGroups.find(InvalidPinGroupIndexes[ii]);
        if (it1 != PinGroups.end())
            PinGroups.erase(InvalidPinGroupIndexes[ii]);
    }
    AvailablePinGroupIndexes = InvalidPinGroupIndexes;
    InvalidPinGroupIndexes.clear();
}

void UTL_UpdateCachedPinInfo()
{
    Loadboard *LB = (Loadboard *)EV_CURTP -> GetActiveLoadboard();
    Pgid2Index.clear();
    ValidPinIndexes.clear();
    PGPgid2Index.clear();
    InvalidPinGroupIndexes.clear();
    AvailablePinGroupIndexes.clear();
    NextPinGroupId = 0;
    PinGroups.clear();
    AdapterboardName.clear();
    if (LB != NULL) {
        std::set<EVO_PinType *> ptdone;
        ev_SiteIterator SIter (EV_CURTP -> GetLoadedSites());
        int NSites = EV_CURTP -> GetLoadedSites().GetMaxSite() + 1;
        int npins = LB -> NumOfPins();
        AdapterboardName = LB -> GetFullName();
        for (int ii = 0; ii < npins; ii++) {
            PackagePin *PP = LB -> GetPin(ii);
            if ((PP != NULL) && (PP -> GetPinName() != NULL) && (strlen(PP -> GetPinName()))) {
                const std::string pin_name(PP -> GetPinName());
                int nconn = PP -> GetNumConnections();
                for (int zz = 0; zz < nconn; zz++) {
                    Connection *CC = PP -> GetConnection(zz);
                    if ((CC != NULL) && ((zz == 0) || (CC -> GetName() != NULL))) {
                        int loc = Pins.size();
                        int pgid = PP -> GetPgid(zz);
                        Pgid2Index[pgid] = loc;
                        ValidPinIndexes.insert(loc);
                        std::tuple<UTL::StringS, UTL::StringS, UTL::StringS, std::map<SITE, UTL::StringS> > temp;
                        StringS &pname = std::get<0>(temp);
                        pname = pin_name.c_str();
                        if (zz > 0) {
                            pname += ".";
                            pname += CC -> GetName();
                        }
                        StringS &ppid = std::get<1>(temp);
                        const char *ppid_ptr = PP -> GetPPID();
                        if (ppid_ptr != NULL)
                            ppid = ppid_ptr;
                        StringS &ptype = std::get<2>(temp);
                        EVO_PinType *pt_ptr = (EVO_PinType *)PP -> GetPinTypePtr();
                        if (pt_ptr != NULL) {
                            ptype = pt_ptr -> GetName();
                            if (ptdone.find(pt_ptr) == ptdone.end()) {
                                UTL_UpdateCachedPinTypeInfo(pt_ptr);
                                ptdone.insert(pt_ptr);
                            }
                        }
                        std::map<SITE, StringS> &chans = std::get<3>(temp);
                        for (ev_SiteNumber site = SIter.Start(); !SIter.Done(); site = SIter.Next()) {
                            const char *cname = CC -> GetTCStr(site);
                            if (cname != NULL)
                                chans[SITE(site)] = cname;
                        }
                        Pins.push_back(temp);
                    }
                }
            }
        }
        int num_groups =  TR_GetNumOfNames(EV_PIN_GROUP);
        if (num_groups) {
            EVO_PinGroup **pin_groups = new EVO_PinGroup *[num_groups];
            EV_GetObjectPtrList((BaseSymbol **)pin_groups, num_groups, EV_PIN_GROUP);
            for (int ii = 0; ii < num_groups; ii++) {
	        int pgid = ((EVO_PinGroup *)pin_groups[ii]) -> GetGroupID();
                if (IS_PGID(pgid)) {
                    int npins = 0;
                    int *flat_pins = EV_Pgid(pgid).GetPinList(npins);
                    bool valid_pg = true;
                    for (int pi = 0; pi < npins; pi++) {
                        if (LB -> PinIsInLoadboard(flat_pins[pi]) == false) {
                            valid_pg = false;
                            break;
                        }
                    }
                    if (valid_pg) {
                        UTL::PinML pins = UTL_GetPinMLFromPgid(pgid);;
                        if (pins.Valid())
                            UTL_UpdateCachedPinGroupInfo(pins);
                    }
                }
            }
            delete[] pin_groups;
        }
    }
    PinCacheTransaction++;
}

StringS DatalogCachedPinInfo::
GetAdapterboardName()
{
    return AdapterboardName.c_str();
}

int DatalogCachedPinInfo::
GetTransactionCount()
{
    return PinCacheTransaction;
}

int DatalogCachedPinInfo::
GetNumPins()
{
    return Pgid2Index.size();
}

int DatalogCachedPinInfo::
GetPinIdentifier(int pin_index)
{
    if ((pin_index >= 0) && (pin_index < Pgid2Index.size())) {
        auto it1 = Pgid2Index.begin();
        std::advance(it1, pin_index);
        return it1 -> second;
    }
    return -1;
}

int DatalogCachedPinInfo::
GetPinIdentifier(const PinM &pin)
{
    if (pin.Valid()) {
        int pgid = UTL_GetPgidFromPinM(pin);
        auto it1 = Pgid2Index.find(pgid);
        if (it1 != Pgid2Index.end())
            return it1 -> second;
    }
    return -1;
}

StringS DatalogCachedPinInfo::
GetPinName(int pin_identifier)
{
    if (ValidPinIndexes.find(pin_identifier) != ValidPinIndexes.end())
        return std::get<0>(Pins[pin_identifier]);
    return UTL_VOID;
}

StringS DatalogCachedPinInfo::
GetPinPPId(int pin_identifier)
{
    if (ValidPinIndexes.find(pin_identifier) != ValidPinIndexes.end())
        return std::get<1>(Pins[pin_identifier]);
    return UTL_VOID;
}

StringS DatalogCachedPinInfo::
GetPinPinType(int pin_identifier)
{
    if (ValidPinIndexes.find(pin_identifier) != ValidPinIndexes.end())
        return std::get<2>(Pins[pin_identifier]);
    return UTL_VOID;
}

StringS DatalogCachedPinInfo::
GetPinChannelName(int pin_identifier, SITE site)
{
    if (ValidPinIndexes.find(pin_identifier) != ValidPinIndexes.end()) {
        std::map<SITE,  UTL::StringS> &chans = std::get<3>(Pins[pin_identifier]);
        auto it2 = chans.find(site);
        if (it2 != chans.end())
            return it2 -> second;
    }
    return UTL_VOID;
}


int DatalogCachedPinInfo::
GetNumPinGroups()
{
    return PGPgid2Index.size();

}

int DatalogCachedPinInfo::
GetPinGroupIdentifier(int pg_index)
{
    if ((pg_index >= 0) && (pg_index < PGPgid2Index.size())) {
        auto it1 = PGPgid2Index.begin();
        std::advance(it1, pg_index);
        return it1 -> second.first;
    }
    return -1;
}

int DatalogCachedPinInfo::
GetPinGroupIdentifier(const PinML &group)
{
    int pgid = UTL_GetPgidFromPinML(group);
    auto it1 = PGPgid2Index.find(pgid);
    if (it1 != PGPgid2Index.end())
        return it1 -> second.first;
    return -1;
}

StringS DatalogCachedPinInfo::
GetGroupName(int pg_identifier)
{
    auto it1 = PinGroups.find(pg_identifier);
    if (it1 != PinGroups.end())
        return it1 -> second.first;
    return UTL_VOID;
}

int DatalogCachedPinInfo::
GetNumPinsInGroup(int pg_identifier)
{
    auto it1 = PinGroups.find(pg_identifier);
    if (it1 != PinGroups.end())
        return it1 -> second.second.size();
    return 0;
}

int DatalogCachedPinInfo::
GetPinIdentifier(int pg_identifier, int pin_index)
{
    auto it1 = PinGroups.find(pg_identifier);
    if ((it1 != PinGroups.end()) && (pin_index >= 0) && (pin_index < it1 -> second.second.size())) {
        int pgid = it1 -> second.second[pin_index];
        auto it2 = Pgid2Index.find(pgid);
        if (it2 != Pgid2Index.end())
            return it2 -> second;
    }
    return -1;
}

int DatalogCachedPinInfo::
GetPinTypeIdentifier(const StringS &pintype_name)
{
    if (pintype_name.Valid()) {
        auto it1 = PinTypes.find((const char *)pintype_name);
        if (it1 != PinTypes.end())
            return it1 -> second.first;
    }
    return -1;
}

StringS DatalogCachedPinInfo::
GetPinTypeType(const StringS &pintype_name)
{
    if (pintype_name.Valid()) {
        auto it1 = PinTypes.find((const char *)pintype_name);
        if (it1 != PinTypes.end())
            return it1 -> second.second.c_str();
    }
    return "Unknown";
}
