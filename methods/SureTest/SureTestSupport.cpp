#include "SureTestSupport.h"
#include "UnisonErrors.h"
#include <sstream> // std::ostringstream
#include <cmath>   // For isnan() usage
#include "ExternalVarSupport.h" // For UTL_SV_Helpers::TypeConfigToExternal() usage
#include <iomanip>
#include <string.h>
#include "SureTestPlotter.h"
#include "dev/UTLViSupport.h"
#include "dev/UTLTmuSupport.h"

namespace {
    std::string formatParamName(const StringS &paramName, const UTL::BasicVar& value)
    {
        std::ostringstream rval;
        std::string typeName = UTL_SV_Helpers::TypeConfigToExternal(value.GetType(), value.GetConfig());
        typeName = typeName.substr(typeName.rfind(":") + 1);
        rval << paramName << " (" << typeName << ")";
        return rval.str();
    }
}

namespace UTL {
    namespace SureTest {
        const double RANGE_GUARDBAND = 1.2;
        
        bool SureTestHelpers::debugSureTestHelpers(getenv("DEBUG_SURE_TEST_HELPERS") != NULL);

        // TODO:    Add code gated by extended validation to check that the measure range chosen is bigger than the limits
        //          and so would allow devices to fail.
        FloatS SureTestHelpers::ChooseMeasureRange(const PinML &pins, const VIMeasureTypeS &measure_type, const FloatS &measure_range, const FloatS &max_allowed, const LimitStruct &limits)
        {
#pragma UTL SetFunctionAttribute hide-function
            if (debugSureTestHelpers) std::cout << "    ChooseMeasureRange:" << std::endl;
            FloatS mrange;
            if (measure_range.Valid()) {
                // measure range given, just use it
                if (debugSureTestHelpers) std::cout << "        Using MeasureRange: " << measure_range << std::endl;
                return measure_range;
            } else if (max_allowed.Valid()) {
                // max allowed given, just use it
                if (debugSureTestHelpers) std::cout << "        Using MaxAllowed: " << max_allowed << std::endl;
                UTL_ReportExtValidationWarning("MeasureRange chosen from MaxAllowed.  Use the MeasureRange parameter if a particular range setting is desired.");
                return max_allowed;
            } else if (limits.Valid()) {
                FloatS constraint = GetRangeConstraint(pins,measure_type);
                FloatS high_limit(UTL_VOID), low_limit(UTL_VOID);
                // use helper to get the highest value from the max limit
                // and the lowest value from the min limit
                GetHighLowLimit(limits,high_limit,low_limit);
                // get the absolute values
                FloatS hl_abs = MATH.Abs(high_limit);
                FloatS ll_abs = MATH.Abs(low_limit);
                if (high_limit.Valid() && low_limit.Valid()) {
                    // if both limits given, use the max absolute value
                    mrange = (hl_abs > ll_abs) ? hl_abs : ll_abs;
                } else {
                    if (high_limit.Valid()) {
                        // only high limit given so use absolute value if > 0
                        mrange =  (high_limit > 0) ? hl_abs : constraint;
                    } else if (low_limit.Valid()) {
                        // only low limit given, so use absolute value if < 0
                        mrange =  (low_limit < 0) ? ll_abs : constraint;
                    }
                }
                mrange = std::min(constraint, mrange * RANGE_GUARDBAND);
                if (debugSureTestHelpers) std::cout << "        Using Limit Structure: Upper: " << high_limit << " Lower: " << low_limit << " mrange: " << mrange << std::endl;
                UTL_ReportExtValidationWarning("MeasureRange chosen from Limit Structure.  Use the MeasureRange parameter if a particular range setting is desired.");
                return mrange;
            } else {
                mrange = GetRangeConstraint(pins,measure_type);
                if (debugSureTestHelpers) std::cout << "        Using constraints " << " mrange: " << mrange << std::endl;
                UTL_ReportExtValidationWarning("MeasureRange chosen from pin/PinType constraints.  Use the MeasureRange parameter if a particular range setting is desired.");
                return mrange;
            }
        }
        
        // TODO:    Add code gated by extended validation to check that the clamps chosen are bigger than the limits
        //          and so would allow devices to fail.
        void SureTestHelpers::ChooseClampRange(const PinML &pins, const VIForceTypeS &force_type, const FloatS &measure_range, const FloatS &max_allowed, const LimitStruct &limits, FloatS &max_clamp, FloatS &min_clamp)
        {
#pragma UTL SetFunctionAttribute hide-function
            // initialize, one will get set by the routine
            if (debugSureTestHelpers) std::cout << "    ChooseClampRange:" << std::endl;
            max_clamp = UTL_VOID;
            min_clamp = UTL_VOID;
            // get all the constraints
            // we need to use these because of instruments like GX1x that have asymmetric clamps
            FloatS max_upper, min_upper, max_lower, min_lower;
            GetClampConstraints(pins, force_type, max_upper, min_upper, max_lower, min_lower);
            if (debugSureTestHelpers) std::cout << "        Constraints: max_upper: " << max_upper << " min_upper: " << min_upper << " max_lower: " << max_lower << " min_lower: " << min_lower << std::endl;
            if (max_allowed.Valid()) {
                // use max_allowed if provided, as-is
                // invert it and constrain for the other clamp.
                if (max_allowed < 0) {
                    // if max_allowed is negative assume that direction is the one the user cares about clamping
                    // in this case the minimum clamp is the most important
                    min_clamp = max_allowed;
                    max_clamp = MATH.Min(-max_allowed,max_upper);
                } else {
                    max_clamp = max_allowed;
                    min_clamp = MATH.Max(-max_allowed, min_lower);
                }
                if (debugSureTestHelpers) std::cout << "        Using MaxAllowed: " << max_allowed << " Max: " << max_clamp << " Min: " << min_clamp << std::endl;
            } else {
                if (measure_range.Valid()) {
                    FloatS clamp_val = MATH.Abs(measure_range);
                    if (clamp_val < max_upper) {
                        max_clamp = clamp_val;
                    } else {
                        max_clamp = max_upper;
                    }
                    max_clamp *= RANGE_GUARDBAND;
                    min_clamp = MATH.Max(-max_clamp, min_lower);
                    if (debugSureTestHelpers) std::cout << "        Using MeasureRange: " << measure_range << " Max: " << max_clamp << " Min: " << min_clamp << std::endl;
                    UTL_ReportExtValidationWarning("Clamps chosen from MeasureRange.  Use the MaxAllowed parameter if a particular clamp setting is desired.");
                } else if (limits.Valid()) {
                    FloatS high_limit(UTL_VOID), low_limit(UTL_VOID);
                    // use helper to get the highest value from the max limit
                    // and the lowest value from the min limit
                    GetHighLowLimit(limits,high_limit,low_limit);
                    if (high_limit.Valid() && low_limit.Valid()) {
                        // if both limits given, use the max absolute value
                        if (high_limit >  0.0) {
                        // high limit is positive
                            max_clamp = high_limit * RANGE_GUARDBAND;
                            if (low_limit > 0.0) { /* case 4 */
                                min_clamp = MATH.Max(0, min_lower * RANGE_GUARDBAND);
                            } else { /* case 1,2,3,5 */
                                min_clamp = MATH.Max(low_limit * RANGE_GUARDBAND, min_lower);
                            }
                        } else {
                            // high limit is 0 or negative
                            min_clamp = low_limit * RANGE_GUARDBAND;
                            max_clamp = MATH.Min(0.0, min_upper);
                        }
                    } else {
                        // get value from constraints
                        if (high_limit.Valid()) {
                            max_clamp = (high_limit > 0.0) ? (high_limit * RANGE_GUARDBAND) : FloatS(0.0);
                            min_clamp = min_lower;
                        } else if (low_limit.Valid()) {
                            min_clamp = (low_limit > 0.0) ? FloatS(0.0) : (low_limit * RANGE_GUARDBAND);
                            max_clamp = max_upper;
                        } else {
                            // LimitStruct valid, but no limits chosen.
                            // Use constraints
                            max_clamp = max_upper;
                            min_clamp = min_lower;
                        }
                    }
                    if (debugSureTestHelpers) std::cout << "        Using Limit Structure: Upper: " << high_limit << " Lower: " << low_limit << " Max: " << max_clamp << " Min: " << min_clamp << std::endl;
                    UTL_ReportExtValidationWarning("MeasureRange chosen from Limit Structure.  Use the MeasureRange parameter if a particular range setting is desired.");
                } else {
                    max_clamp = max_upper;
                }
            }
        }

        void SureTestHelpers::GetHighLowLimit(const LimitStruct &limits, FloatS &high_limit, FloatS &low_limit)
        {
#pragma UTL SetFunctionAttribute hide-function
            // Gets all the limit sets and any QA limits and finds the maximum high limit and minimum low limit
            // This makes sure that we are able to measure the whole range of the signal that the user
            // is interested in.
            int n_limits = limits.GetNumberOfLimitSets();
            // Limits are retrieved as BasicVar, and can technically be multisite, so we're going to have to do some
            // gyrations to be sure we can always get to a simple FloatS number.
            FloatS1D high_array(n_limits), low_array(n_limits);
            for (int lim = 0; lim < n_limits; ++lim) {
                BasicVar hl = limits.GetHighLimit(lim);
                FloatS hi = GetFloatSFromBasicVar(hl,false);
                high_array[lim] = hi;
                BasicVar ll = limits.GetLowLimit(lim);
                FloatS lo = GetFloatSFromBasicVar(ll,true);
                low_array[lim] = lo;
            }
            FloatS hi_lim = MATH.Max(high_array);
            FloatS lo_lim = MATH.Min(low_array);
            BasicVar qa_hi = limits.GetQAHighLimit();
            if (qa_hi.Valid()) {
                FloatS qa_hi_lim = GetFloatSFromBasicVar(qa_hi,true);
                hi_lim = MATH.Max(qa_hi_lim,hi_lim);
            }
            BasicVar qa_lo = limits.GetQALowLimit();
            if (qa_lo.Valid()) {
                FloatS qa_lo_lim = GetFloatSFromBasicVar(qa_lo,true);
                lo_lim = MATH.Min(qa_lo_lim,lo_lim);
            }
            high_limit = hi_lim;
            low_limit  = lo_lim;
        }

        FloatS SureTestHelpers::GetRangeConstraint(const PinML &pins, const VIMeasureTypeS &measure_type)
        {
#pragma UTL SetFunctionAttribute hide-function
            if ((measure_type != VI_MEASURE_V) && (measure_type != VI_MEASURE_I)) {
                return UTL_VOID;
            }
            FloatS1D max_constraint, min_constraint;
            VI.GetConstraints(pins,((measure_type == VI_MEASURE_V) ? VI_CONSTR_VMEASURE : VI_CONSTR_IMEASURE), max_constraint, min_constraint);
            FloatS retval = MATH.Min(max_constraint);
            return retval;
        }

        void SureTestHelpers::GetClampConstraints(const PinML &pins, const VIForceTypeS &force_type, FloatS &max_upper_clamp, FloatS &min_upper_clamp, FloatS &max_lower_clamp, FloatS &min_lower_clamp)
        {
#pragma UTL SetFunctionAttribute hide-function
            if ((force_type != VI_FORCE_V) && (force_type != VI_FORCE_I)) {
                max_upper_clamp = UTL_VOID;
                min_upper_clamp = UTL_VOID;
                max_lower_clamp = UTL_VOID;
                min_lower_clamp = UTL_VOID;
                return;
            }
            FloatS1D max_constraint, min_constraint;
            VI.GetConstraints(pins,((force_type == VI_FORCE_V) ? VI_CONSTR_ICLAMP_MAX : VI_CONSTR_VCLAMP_MAX), max_constraint, min_constraint);
            max_upper_clamp = MATH.Min(max_constraint);
            min_upper_clamp = MATH.Max(min_constraint);
            VI.GetConstraints(pins,((force_type == VI_FORCE_V) ? VI_CONSTR_ICLAMP_MIN : VI_CONSTR_VCLAMP_MIN), max_constraint, min_constraint);
            max_lower_clamp = MATH.Min(max_constraint);
            min_lower_clamp = MATH.Max(min_constraint);
        }

        void SureTestHelpers::DisplayBasicData(const PinML &pins, int rowNo, const StringS &workspaceName, const StringS &tabName, const StringS &footNote, const std::vector<std::string> &params, const FloatS userMeasureDelay, const FloatM1D rowValue, const TMResultM1D rowResult)
        {
#pragma UTL SetFunctionAttribute hide-function

            Sites sites = ActiveSites;
            int numSites = sites.GetNumSites();
            int numPins = pins.GetNumPins();
            int numParams = params.size();

            std::ostringstream html;
            html << std::setprecision(3);
            html << "        " << "<b>TestGroup:</b> " << RunTime.GetActiveTest().GetName() << ", <b>Block:</b> " << RunTime.GetActiveTestBlockName() << ", <b>Row:</b> " << GetTag(rowNo, "Pins") << "\n";
            html << "<table border=1 cellpadding=2>\n"
                 << "<tbody>\n"
                 << "<tr>\n"
                 << "    <th rowspan=1 colspan=1 align=left><b>Pins</b></th>\n"
                 << "    <th rowspan=1 colspan=1 align=left><b>Parameter</b></th>\n";

            for (SiteIter it = sites.Begin(); !it.End(); ++it) {
                html << "    <th rowspan=1 colspan=1 align=right><b>Site&nbsp;" << *it << "</b></th>\n";
            }
            html << "</tr>\n";

            for (int pinNo = 0; pinNo < numPins; ++pinNo) {

                const PinM pin = pins[pinNo];
                BasicVar var;

                html << "<tr>\n";
                html << "<td rowspan=" << numParams << " colspan=1 align=left>" << "<b>" << pin.GetName() << "</b>" << "</td>\r";

                VIForceTypeS forceType = VI.GetForceType(pin)[*sites.Begin()];

                for (int paramNo = 0; paramNo < numParams; ++paramNo) {
                    auto param = params[paramNo];

                    if (paramNo != 0) html << "<tr>\n";

                    if (param == "ForceValue") {
                        html << "<th rowspan=1 colspan=1 align=left><b> " << "Force&nbsp;Value" << "</b></th>\n";
                        auto temp = (forceType == VI_FORCE_V) ? VI.GetForceV(pin) : VI.GetForceI(pin);
                        temp.SetUnits((forceType == VI_FORCE_V) ? "V" : "A");
                        var = temp;
                    }
                    else if (param == "ForceRange") {
                        html << "<th rowspan=1 colspan=1 align=left><b> " << "Force&nbsp;Range" << "</b></th>\n";
                        auto temp = (forceType == VI_FORCE_V) ? VI.GetForceVRange(pin) : VI.GetForceIRange(pin);
                        temp.SetUnits((forceType == VI_FORCE_V) ? "V" : "A");
                        var = temp;
                    }
                    else if (param == "ClampMax") {
                        html << "<th rowspan=1 colspan=1 align=left><b> " << "Force&nbsp;Clamp&nbsp;Max" << "</b></th>\n";
                        auto temp = (forceType == VI_FORCE_V) ? VI.GetClampImax(pin) : VI.GetClampVmax(pin);
                        temp.SetUnits((forceType == VI_FORCE_V) ? "A" : "V");
                        var = temp;
                    }
                    else if (param == "ClampMin") {
                        html << "<th rowspan=1 colspan=1 align=left><b> " << "Force&nbsp;Clamp&nbsp;Min" << "</b></th>\n";
                        auto temp = (forceType == VI_FORCE_V) ? VI.GetClampImin(pin) : VI.GetClampVmin(pin);
                        temp.SetUnits((forceType == VI_FORCE_V) ? "A" : "V");
                        var = temp;
                    }
                    else if (param == "MeasureRange") { // TODO: Should it use VI.GetMeasureType() instead
                        html << "<th rowspan=1 colspan=1 align=left><b> " << "Measure&nbsp;Range" << "</b></th>\n";
                        auto temp = (forceType == VI_FORCE_V) ? VI.GetMeasureIRange(pin) : VI.GetMeasureVRange(pin);
                        temp.SetUnits((forceType == VI_FORCE_V) ? "A" : "V");
                        var = temp;
                    }
                    else if (param == "MeasureDelay") {
                        html << "<th rowspan=1 colspan=1 align=left><b> " << "Measurement&nbsp;Delay" << "</b></th>\n";
                        FloatM temp = 0;
                        if (userMeasureDelay != UTL_VOID) temp = userMeasureDelay;;
                        temp.SetUnits("s");
                        var = temp;
                    }
                    else if (param == "MeasuredValue") {
                        html << "<th rowspan=1 colspan=1 align=left><b> " << "Measured&nbsp;Value" << "</b></th>\n";
                        FloatM temp = rowValue == UTL_VOID ? UTL_VOID : rowValue[pinNo];
                        if (temp != UTL_VOID ) temp.SetUnits((forceType == VI_FORCE_V) ? "A" : "V");
                        var = temp;
                    }
                    else if (param == "NumAverages") {
                        html << "<th rowspan=1 colspan=1 align=left><b> " << "Number&nbsp;of&nbsp;Averages" << "</b></th>\n";
                        var = VI.GetMeasureSamples(pin);
                    }
                    else if (param == "MeasureMethod") {
                        html << "<th rowspan=1 colspan=1 align=left><b> " << "Measurement&nbsp;Method" << "</b></th>\n";
                        var = EnumM < MEASURE_METHOD > (VI.GetMeasureMethod());
                    }
                    else if (param == "ConnectMode") {
                        html << "<th rowspan=1 colspan=1 align=left><b> " << "Connect&nbsp;Mode" << "</b></th>\n";
                        var = VI.GetConnectMode(pin);
                    }
                    else if (param == "ForceType") {
                        html << "<th rowspan=1 colspan=1 align=left><b> " << "Force&nbsp;Mode" << "</b></th>\n";
                        var = VI.GetForceType(pin);
                    }
                    else if (param == "GateState") {
                        html << "<th rowspan=1 colspan=1 align=left><b> " << "Gate&nbsp;State" << "</b></th>\n";
                        var = VI.GetGateState(pin);
                    }

                    for (SiteIter it = sites.Begin(); !it.End(); ++it) {

                        SITE site = *it;
                        switch (var.GetType())
                        {
                            case SV_FLOAT:
                                if (var != UTL_VOID) html << "<td rowspan=1 colspan=1 align=right>" << (static_cast<FloatM const&>(var)[site]) << "</td>\r";
                                else html << "<td rowspan=1 colspan=1 align=right>" << " - " << "</td>\r";
                                break;
                            case SV_UINT:
                                if (var != UTL_VOID) html << "<td rowspan=1 colspan=1 align=right>" << static_cast<UnsignedM const&>(var)[site] << "</td>\r";
                                else html << "<td rowspan=1 colspan=1 align=right>" << " - " << "</td>\r";
                                break;
                            case SV_ENUM:
                                if (var != UTL_VOID) html << "<td rowspan=1 colspan=1 align=right>" << strstr(static_cast<BasicEnumM const&>(var)[site].GetText(), "::") + 2 << "</td>\r";
                                else html << "<td rowspan=1 colspan=1 align=right>" << " - " << "</td>\r";
                                break;
                            default:
                                html << "<td rowspan=1 colspan=1 align=right>" << "?" << "</td>\r";
                        }
                    }
                    html << "</tr>\n";
                }
            }
            html << "</tbody>\n"
                 << "</table>\n";
            html << "<br>\n";
            html << "<br>\n";
            html << footNote << "\n";
            Figure(workspaceName, tabName).html(html);
        }
        
        void SureTestHelpers::DisplayBasicData(const PinML &pins,const PinML &refPins, int rowNo, const StringS &workspaceName, const StringS &tabName, const StringS &footNote, const std::vector<std::string> &params, const FloatS userMeasureDelay, const FloatM1D measValues, const FloatM1D refValues, const TMResultM1D rowResult)
        {
#pragma UTL SetFunctionAttribute hide-function
            
            std::ostringstream html;
            html << "        " << "<b>TestGroup:</b> " << RunTime.GetActiveTest().GetName() << ", <b>Block:</b> " << RunTime.GetActiveTestBlockName() << ", <b>Row:</b> " << GetTag(rowNo, "Pins") << "\n";
    
            {
                Sites sites = ActiveSites;
                int numSites = sites.GetNumSites();
                int numPins = pins.GetNumPins();
                int numParams = params.size();
                
                html << std::setprecision(3);
                html << "<table border=1 cellpadding=2>\n"
                     << "<tbody>\n"
                     << "<tr>\n"
                     << "    <th rowspan=1 colspan=1 align=left><b>Pins</b></th>\n"
                     << "    <th rowspan=1 colspan=1 align=left><b>Parameter</b></th>\n";
    
                for (SiteIter it = sites.Begin(); !it.End(); ++it) {
                    html << "    <th rowspan=1 colspan=1 align=right><b>Site&nbsp;" << *it << "</b></th>\n";
                }
                html << "</tr>\n";
    
                for (int pinNo = 0; pinNo < numPins; ++pinNo) {
    
                    const PinM pin = pins[pinNo];
                    BasicVar var;
    
                    html << "<tr>\n";
                    html << "<td rowspan=" << numParams << " colspan=1 align=left>" << "<b>" << pin.GetName() << "</b>" << "</td>\r";
    
                    VIForceTypeS forceType = VI.GetForceType(pin)[*sites.Begin()];
                    VIMeasureTypeS measureType = VI.GetMeasureType(pin)[*sites.Begin()];
    
                    for (int paramNo = 0; paramNo < numParams; ++paramNo) {
                        auto param = params[paramNo];
    
                        if (paramNo != 0) html << "<tr>\n";
    
                        if (param == "ForceValue") {
                            html << "<th rowspan=1 colspan=1 align=left><b> " << "Force&nbsp;Value" << "</b></th>\n";
                            auto temp = (forceType == VI_FORCE_V) ? VI.GetForceV(pin) : VI.GetForceI(pin);
                            temp.SetUnits((forceType == VI_FORCE_V) ? "V" : "A");
                            var = temp;
                        }
                        else if (param == "ForceRange") {
                            html << "<th rowspan=1 colspan=1 align=left><b> " << "Force&nbsp;Range" << "</b></th>\n";
                            auto temp = (forceType == VI_FORCE_V) ? VI.GetForceVRange(pin) : VI.GetForceIRange(pin);
                            temp.SetUnits((forceType == VI_FORCE_V) ? "V" : "A");
                            var = temp;
                        }
                        else if (param == "ClampMax") {
                            html << "<th rowspan=1 colspan=1 align=left><b> " << "Force&nbsp;Clamp&nbsp;Max" << "</b></th>\n";
                            auto temp = (forceType == VI_FORCE_V) ? VI.GetClampImax(pin) : VI.GetClampVmax(pin);
                            temp.SetUnits((forceType == VI_FORCE_V) ? "A" : "V");
                            var = temp;
                        }
                        else if (param == "ClampMin") {
                            html << "<th rowspan=1 colspan=1 align=left><b> " << "Force&nbsp;Clamp&nbsp;Min" << "</b></th>\n";
                            auto temp = (forceType == VI_FORCE_V) ? VI.GetClampImin(pin) : VI.GetClampVmin(pin);
                            temp.SetUnits((forceType == VI_FORCE_V) ? "A" : "V");
                            var = temp;
                        }
                        else if (param == "MeasureRange") { // TODO: Should it use VI.GetMeasureType() instead
                            html << "<th rowspan=1 colspan=1 align=left><b> " << "Measure&nbsp;Range" << "</b></th>\n";
                            auto temp = (forceType == VI_FORCE_V) ? VI.GetMeasureIRange(pin) : VI.GetMeasureVRange(pin);
                            temp.SetUnits((forceType == VI_FORCE_V) ? "A" : "V");
                            var = temp;
                        }
                        else if (param == "MeasureDelay") {
                            html << "<th rowspan=1 colspan=1 align=left><b> " << "Measurement&nbsp;Delay" << "</b></th>\n";
                            FloatM temp = 0;
                            if (userMeasureDelay != UTL_VOID) temp = userMeasureDelay;;
                            temp.SetUnits("s");
                            var = temp;
                        }
                        else if (param == "MeasuredValue") {
                            html << "<th rowspan=1 colspan=1 align=left><b> " << "Measured&nbsp;Value" << "</b></th>\n";
                            FloatM temp = measValues == UTL_VOID ? UTL_VOID : measValues[pinNo];
                            if (temp != UTL_VOID ) temp.SetUnits((measureType == VI_MEASURE_I) ? "A" : "V");
                            var = temp;
                        }
                        else if (param == "NumAverages") {
                            html << "<th rowspan=1 colspan=1 align=left><b> " << "Number&nbsp;of&nbsp;Averages" << "</b></th>\n";
                            var = VI.GetMeasureSamples(pin);
                        }
                        else if (param == "MeasureMethod") {
                            html << "<th rowspan=1 colspan=1 align=left><b> " << "Measurement&nbsp;Method" << "</b></th>\n";
                            var = EnumM < MEASURE_METHOD > (VI.GetMeasureMethod());
                        }
                        else if (param == "ConnectMode") {
                            html << "<th rowspan=1 colspan=1 align=left><b> " << "Connect&nbsp;Mode" << "</b></th>\n";
                            var = VI.GetConnectMode(pin);
                        }
                        else if (param == "ForceType") {
                            html << "<th rowspan=1 colspan=1 align=left><b> " << "Force&nbsp;Mode" << "</b></th>\n";
                            var = VI.GetForceType(pin);
                        }
                        else if (param == "GateState") {
                            html << "<th rowspan=1 colspan=1 align=left><b> " << "Gate&nbsp;State" << "</b></th>\n";
                            var = VI.GetGateState(pin);
                        }
    
                        for (SiteIter it = sites.Begin(); !it.End(); ++it) {
    
                            SITE site = *it;
                            switch (var.GetType())
                            {
                                case SV_FLOAT:
                                    if (var != UTL_VOID) html << "<td rowspan=1 colspan=1 align=right>" << (static_cast<FloatM const&>(var)[site]) << "</td>\r";
                                    else html << "<td rowspan=1 colspan=1 align=right>" << " - " << "</td>\r";
                                    break;
                                case SV_UINT:
                                    if (var != UTL_VOID) html << "<td rowspan=1 colspan=1 align=right>" << static_cast<UnsignedM const&>(var)[site] << "</td>\r";
                                    else html << "<td rowspan=1 colspan=1 align=right>" << " - " << "</td>\r";
                                    break;
                                case SV_ENUM:
                                    if (var != UTL_VOID) html << "<td rowspan=1 colspan=1 align=right>" << strstr(static_cast<BasicEnumM const&>(var)[site].GetText(), "::") + 2 << "</td>\r";
                                    else html << "<td rowspan=1 colspan=1 align=right>" << " - " << "</td>\r";
                                    break;
                                default:
                                    html << "<td rowspan=1 colspan=1 align=right>" << "?" << "</td>\r";
                            }
                        }
                        html << "</tr>\n";
                    }
                }
                html << "</tbody>\n"
                     << "</table>\n";
                html << "<br>\n";
                html << "<br>\n";
            }
            
            {
                Sites sites = ActiveSites;
                int numSites = sites.GetNumSites();
                int numPins = refPins.GetNumPins();
                int numParams = params.size();
                
                html << std::setprecision(3);
                html << "<table border=1 cellpadding=2>\n"
                     << "<tbody>\n"
                     << "<tr>\n"
                     << "    <th rowspan=1 colspan=1 align=left><b>ReferencePins</b></th>\n"
                     << "    <th rowspan=1 colspan=1 align=left><b>Parameter</b></th>\n";
    
                for (SiteIter it = sites.Begin(); !it.End(); ++it) {
                    html << "    <th rowspan=1 colspan=1 align=right><b>Site&nbsp;" << *it << "</b></th>\n";
                }
                html << "</tr>\n";
    
                for (int pinNo = 0; pinNo < numPins; ++pinNo) {
    
                    const PinM pin = refPins[pinNo];
                    BasicVar var;
    
                    html << "<tr>\n";
                    html << "<td rowspan=" << numParams << " colspan=1 align=left>" << "<b>" << pin.GetName() << "</b>" << "</td>\r";
    
                    VIForceTypeS forceType = VI.GetForceType(pin)[*sites.Begin()];
                    VIMeasureTypeS measureType = VI.GetMeasureType(pin)[*sites.Begin()];
    
                    for (int paramNo = 0; paramNo < numParams; ++paramNo) {
                        auto param = params[paramNo];
    
                        if (paramNo != 0) html << "<tr>\n";
    
                        if (param == "ForceValue") {
                            html << "<th rowspan=1 colspan=1 align=left><b> " << "Force&nbsp;Value" << "</b></th>\n";
                            auto temp = (forceType == VI_FORCE_V) ? VI.GetForceV(pin) : VI.GetForceI(pin);
                            temp.SetUnits((forceType == VI_FORCE_V) ? "V" : "A");
                            var = temp;
                        }
                        else if (param == "ForceRange") {
                            html << "<th rowspan=1 colspan=1 align=left><b> " << "Force&nbsp;Range" << "</b></th>\n";
                            auto temp = (forceType == VI_FORCE_V) ? VI.GetForceVRange(pin) : VI.GetForceIRange(pin);
                            temp.SetUnits((forceType == VI_FORCE_V) ? "V" : "A");
                            var = temp;
                        }
                        else if (param == "ClampMax") {
                            html << "<th rowspan=1 colspan=1 align=left><b> " << "Force&nbsp;Clamp&nbsp;Max" << "</b></th>\n";
                            auto temp = (forceType == VI_FORCE_V) ? VI.GetClampImax(pin) : VI.GetClampVmax(pin);
                            temp.SetUnits((forceType == VI_FORCE_V) ? "A" : "V");
                            var = temp;
                        }
                        else if (param == "ClampMin") {
                            html << "<th rowspan=1 colspan=1 align=left><b> " << "Force&nbsp;Clamp&nbsp;Min" << "</b></th>\n";
                            auto temp = (forceType == VI_FORCE_V) ? VI.GetClampImin(pin) : VI.GetClampVmin(pin);
                            temp.SetUnits((forceType == VI_FORCE_V) ? "A" : "V");
                            var = temp;
                        }
                        else if (param == "MeasureRange") { // TODO: Should it use VI.GetMeasureType() instead
                            html << "<th rowspan=1 colspan=1 align=left><b> " << "Measure&nbsp;Range" << "</b></th>\n";
                            auto temp = (forceType == VI_FORCE_V) ? VI.GetMeasureIRange(pin) : VI.GetMeasureVRange(pin);
                            temp.SetUnits((forceType == VI_FORCE_V) ? "A" : "V");
                            var = temp;
                        }
                        else if (param == "MeasureDelay") {
                            html << "<th rowspan=1 colspan=1 align=left><b> " << "Measurement&nbsp;Delay" << "</b></th>\n";
                            FloatM temp = 0;
                            if (userMeasureDelay != UTL_VOID) temp = userMeasureDelay;;
                            temp.SetUnits("s");
                            var = temp;
                        }
                        else if (param == "MeasuredValue") {
                            html << "<th rowspan=1 colspan=1 align=left><b> " << "Measured&nbsp;Value" << "</b></th>\n";
                            FloatM temp = refValues == UTL_VOID ? UTL_VOID : refValues[pinNo];
                            if (temp != UTL_VOID ) temp.SetUnits((measureType == VI_MEASURE_I) ? "A" : "V");
                            var = temp;
                        }
                        else if (param == "NumAverages") {
                            html << "<th rowspan=1 colspan=1 align=left><b> " << "Number&nbsp;of&nbsp;Averages" << "</b></th>\n";
                            var = VI.GetMeasureSamples(pin);
                        }
                        else if (param == "MeasureMethod") {
                            html << "<th rowspan=1 colspan=1 align=left><b> " << "Measurement&nbsp;Method" << "</b></th>\n";
                            var = EnumM < MEASURE_METHOD > (VI.GetMeasureMethod());
                        }
                        else if (param == "ConnectMode") {
                            html << "<th rowspan=1 colspan=1 align=left><b> " << "Connect&nbsp;Mode" << "</b></th>\n";
                            var = VI.GetConnectMode(pin);
                        }
                        else if (param == "ForceType") {
                            html << "<th rowspan=1 colspan=1 align=left><b> " << "Force&nbsp;Mode" << "</b></th>\n";
                            var = VI.GetForceType(pin);
                        }
                        else if (param == "GateState") {
                            html << "<th rowspan=1 colspan=1 align=left><b> " << "Gate&nbsp;State" << "</b></th>\n";
                            var = VI.GetGateState(pin);
                        }
    
                        for (SiteIter it = sites.Begin(); !it.End(); ++it) {
    
                            SITE site = *it;
                            switch (var.GetType())
                            {
                                case SV_FLOAT:
                                    if (var != UTL_VOID) html << "<td rowspan=1 colspan=1 align=right>" << (static_cast<FloatM const&>(var)[site]) << "</td>\r";
                                    else html << "<td rowspan=1 colspan=1 align=right>" << " - " << "</td>\r";
                                    break;
                                case SV_UINT:
                                    if (var != UTL_VOID) html << "<td rowspan=1 colspan=1 align=right>" << static_cast<UnsignedM const&>(var)[site] << "</td>\r";
                                    else html << "<td rowspan=1 colspan=1 align=right>" << " - " << "</td>\r";
                                    break;
                                case SV_ENUM:
                                    if (var != UTL_VOID) html << "<td rowspan=1 colspan=1 align=right>" << strstr(static_cast<BasicEnumM const&>(var)[site].GetText(), "::") + 2 << "</td>\r";
                                    else html << "<td rowspan=1 colspan=1 align=right>" << " - " << "</td>\r";
                                    break;
                                default:
                                    html << "<td rowspan=1 colspan=1 align=right>" << "?" << "</td>\r";
                            }
                        }
                        html << "</tr>\n";
                    }
                }
                html << "</tbody>\n"
                     << "</table>\n";
                html << "<br>\n";
                html << "<br>\n";
                }

            html << footNote << "\n";
            Figure(workspaceName, tabName).html(html);
        }


        void SureTestHelpers::DisplayBasicTmuData(const PinML &pins, int rowNo, const StringS &workspaceName, const StringS &tabName, const StringS &footNote, const std::vector<std::string> &params, const UnsignedS userNumSamples, const FloatS userMeasureDelay, const FloatM1D rowValue, const TMResultM1D rowResult)
        {
#pragma UTL SetFunctionAttribute hide-function

            Sites sites = ActiveSites;
            int numSites = sites.GetNumSites();
            int numPins = pins.GetNumPins();
            int numParams = params.size();

            std::ostringstream html;
            html << std::setprecision(3);
            html << "        " << "<b>TestGroup:</b> " << RunTime.GetActiveTest().GetName() << ", <b>Block:</b> " << RunTime.GetActiveTestBlockName() << ", <b>Row:</b> " << GetTag(rowNo, "Pins") << "\n";
            html << "<table border=1 cellpadding=2>\n"
                    << "<tbody>\n"
                    << "<tr>\n"
                    << "    <th rowspan=1 colspan=1 align=left><b>Pins</b></th>\n"
                    << "    <th rowspan=1 colspan=1 align=left><b>Parameter</b></th>\n";

            for (SiteIter it = sites.Begin(); !it.End(); ++it) {
                html << "    <th rowspan=1 colspan=1 align=right><b>Site&nbsp;" << *it << "</b></th>\n";
            }
            html << "</tr>\n";

            for (int pinNo = 0; pinNo < numPins; ++pinNo) {

                const PinM pin = pins[pinNo];
                BasicVar var;

                html << "<tr>\n";
                html << "<td rowspan=" << numParams << " colspan=1 align=left>" << "<b>" << pin.GetName() << "</b>" << "</td>\r";

                for (int paramNo = 0; paramNo < numParams; ++paramNo) {
                    auto param = params[paramNo];

                    if (paramNo != 0) html << "<tr>\n";

                    if (param == "PulseCount") {
                        html << "<th rowspan=1 colspan=1 align=left><b> " << "Pulse&nbsp;Count" << "</b></th>\n";
                        UnsignedM temp;
                        TMU.ReadPulseCount(pin, temp, (FloatM)UTL_VOID);
                        var = temp;
                    }
                    else if (param == "Resolution") {
                        html << "<th rowspan=1 colspan=1 align=left><b> " << "Resolution" << "</b></th>\n";
                        FloatM temp;
                        TMU.ReadResolution(pin, temp, (FloatM) UTL_VOID);
                        temp.SetUnits("Hz");
                        var = temp;
                    }
                    else if (param == "GateTime") {
                        html << "<th rowspan=1 colspan=1 align=left><b> " << "Gate&nbsp;Time" << "</b></th>\n";
                        FloatM temp;
                        TMU.ReadGateTime(pin, temp, (FloatM) UTL_VOID);
                        temp.SetUnits("s");
                        var = temp;
                    }
                    else if (param == "NumSamples") {
                        html << "<th rowspan=1 colspan=1 align=left><b> " << "Num&nbsp;Samples" << "</b></th>\n";
                        UnsignedM temp = 0;
                        if (userNumSamples != UTL_VOID) temp = userNumSamples;

                        var = temp;
                    }
                    else if (param == "MeasureDelay") {
                        html << "<th rowspan=1 colspan=1 align=left><b> " << "Measurement&nbsp;Delay" << "</b></th>\n";
                        FloatM temp = 0;
                        if (userMeasureDelay != UTL_VOID) temp = userMeasureDelay;
                        temp.SetUnits("s");
                        var = temp;
                    }
                    else if (param == "MeasuredValue") {
                        html << "<th rowspan=1 colspan=1 align=left><b> " << "Measured&nbsp;Value" << "</b></th>\n";
                        FloatM temp = rowValue == UTL_VOID ? UTL_VOID : rowValue[pinNo];
                        if (temp != UTL_VOID) temp.SetUnits("Hz");
                        var = temp;
                    }

                    for (SiteIter it = sites.Begin(); !it.End(); ++it) {

                        SITE site = *it;
                        switch (var.GetType())
                        {
                            case SV_FLOAT:
                                if (var != UTL_VOID) html << "<td rowspan=1 colspan=1 align=right>" << (static_cast<FloatM const&>(var)[site]) << "</td>\r";
                                else html << "<td rowspan=1 colspan=1 align=right>" << " - " << "</td>\r";
                                break;
                            case SV_UINT:
                                if (var != UTL_VOID) html << "<td rowspan=1 colspan=1 align=right>" << static_cast<UnsignedM const&>(var)[site] << "</td>\r";
                                else html << "<td rowspan=1 colspan=1 align=right>" << " - " << "</td>\r";
                                break;
                            case SV_ENUM:
                                if (var != UTL_VOID) html << "<td rowspan=1 colspan=1 align=right>" << strstr(static_cast<BasicEnumM const&>(var)[site].GetText(), "::") + 2 << "</td>\r";
                                else html << "<td rowspan=1 colspan=1 align=right>" << " - " << "</td>\r";
                                break;
                            default:
                                html << "<td rowspan=1 colspan=1 align=right>" << "?" << "</td>\r";
                        }
                    }
                    html << "</tr>\n";
                }
            }
            html << "</tbody>\n"
                    << "</table>\n";
            html << "<br>\n";
            html << "<br>\n";
            html << footNote << "\n";
            Figure(workspaceName, tabName).html(html);
        }

        void SureTestHelpers::DisplayPatternPerPinData(const PinML &pins, int rowNo, const StringS &workspaceName, const StringS &viewName, const StringS & patternBurst)
        {
#pragma UTL SetFunctionAttribute hide-function
            Sites sites = ActiveSites;
            int numSites = sites.GetNumSites();
            int numPins = pins.GetNumPins();

            std::ostringstream html;
            html << std::setprecision(3);
            html << "<b>TestGroup:</b> " << RunTime.GetActiveTest().GetName() << ", <b>Block:</b> " << RunTime.GetActiveTestBlockName() << ", <b>Row:</b> " << GetTag(rowNo, "Pins") <<", <b>Pattern Burst:</b> " << patternBurst << "\n";
            html << "<table border=1 cellpadding=2>\n"
                    << "<tbody>\n"
                    << "<tr>\n"
                    << "    <th rowspan=2 colspan=1 align=left><b>Pins</b></th>\n"
                    << "    <th rowspan=1 colspan=" << numSites << " align=left><b>Fail Flag (bool)</b></th>\n"
                    << "    <th rowspan=1 colspan=" << numSites << " align=left><b>Fail Counter (int)</b></th>\n"
                    << "</tr>"
                    << "<tr>";

            for (SiteIter it = sites.Begin(); !it.End(); ++it) {
                html << "    <th rowspan=1 colspan=1 align=right><b>Site&nbsp;" << *it << "</b></th>\n";
            }
            for (SiteIter it = sites.Begin(); !it.End(); ++it) {
                html << "    <th rowspan=1 colspan=1 align=right><b>Site&nbsp;" << *it << "</b></th>\n";
            }
            html << "</tr>\n";

            for (int pinNo = 0; pinNo < numPins; ++pinNo) {

                const PinM pin = pins[pinNo];

                html << "<tr>\n";
                html << "<td rowspan=" << 1 << " colspan=1 align=left>" << "<b>" << pin.GetName() << "</b>" << "</td>\n";

                BoolM flag = false;
                DIGITAL.ReadFlag(pin, DIGITAL_FLAG_FAIL, flag, BoolM(false));

                for (SiteIter it = sites.Begin(); !it.End(); ++it) {
                    html << "<td rowspan=1 colspan=1 align=right>" << (flag[*it] ? "TRUE" : "FALSE") << "</td>\n";
                }
                UnsignedM counter = 0;
                DIGITAL.ReadCounter(pins[pinNo], DIGITAL_FAIL_COUNTER, counter, UnsignedM(0));

                for (SiteIter it = sites.Begin(); !it.End(); ++it) {
                    html << "<td rowspan=1 colspan=1 align=right>" << counter[*it] << "</td>\n";
                }

                html << "</tr>\n";
            }

            html << "</tbody>\n"
                 << "</table>\n";

            Figure(workspaceName, viewName).html(html);

        }

        void SureTestHelpers::DisplayPatternData(const PinML &pins, int rowNo, const StringS &workspaceName, const StringS &viewName, const StringS &footNote, const StringS& patternBurst)
        {
#pragma UTL SetFunctionAttribute hide-function
            Sites sites = ActiveSites;
            int numSites = sites.GetNumSites();
            int numPins = pins.GetNumPins();

            std::ostringstream html;
            html << std::setprecision(3);
            html << "<b>TestGroup:</b> " << RunTime.GetActiveTest().GetName() << ", <b>Block:</b> " << RunTime.GetActiveTestBlockName() << ", <b>Row:</b> " << GetTag(rowNo, "Pins") <<", <b>Pattern Burst:</b> " << patternBurst << "\n";
            html << "<table border=1 cellpadding=2>\n"
                    << "<tbody>\n"
                    << "<tr>\n"
                    << "    <th rowspan=1 colspan=1 align=left><b>Parameter</b></th>\n";

            for (SiteIter it = sites.Begin(); !it.End(); ++it) {
                html << "    <th rowspan=1 colspan=1 align=right><b>Site&nbsp;" << *it << "</b></th>\n";
            }

            html << "</tr>";
            html << "<tr>";
            html << "    <th rowspan=1 colspan=1 align=left><b>Number&nbsp;Of&nbsp;Cycles&nbsp;Executed" << "</b></th>\n";
            UnsignedM counter = 0;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, UnsignedM(0));
            for (SiteIter it = sites.Begin(); !it.End(); ++it) {
                html << "    <td rowspan=1 colspan=1 align=right>" << counter[*it] << "</td>\n";
            }
            html << "</tr>\n";

            html << "<tr>";
            html << "    <th rowspan=1 colspan=1 align=left><b>Pattern&nbsp;State" << "</b></th>\n";
            DigitalPatternStatusM status;
            DIGITAL.ReadPatternStatus(status);
            for (SiteIter it = sites.Begin(); !it.End(); ++it) {
                html << "    <td rowspan=1 colspan=1 align=right>" << strstr(status[*it].GetText(), "::DIGITAL_PATTERN_") + strlen("::DIGITAL_PATTERN_") << "</td>\n";
            }
            html << "</tr>\n";

            BoolM flag;

            html << "<tr>";
            html << "    <th rowspan=1 colspan=1 align=left><b>Flag&nbsp;CPU" << "</b></th>\n";
            DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, flag, BoolM(false));
            for (SiteIter it = sites.Begin(); !it.End(); ++it) {
                html << "<td rowspan=1 colspan=1 align=right>" << (flag[*it] ? "TRUE" : "FALSE") << "</td>\n";
            }
            html << "</tr>\n";
            html << "<tr>";
            html << "    <th rowspan=1 colspan=1 align=left><b>Flag&nbsp;F1" << "</b></th>\n";
            DIGITAL.ReadFlag(DIGITAL_FLAG_F1, flag, BoolM(false));
            for (SiteIter it = sites.Begin(); !it.End(); ++it) {
                html << "<td rowspan=1 colspan=1 align=right>" << (flag[*it] ? "TRUE" : "FALSE") << "</td>\n";
            }
            html << "</tr>\n";

            html << "<tr>";
            html << "    <th rowspan=1 colspan=1 align=left><b>Flag&nbsp;F2" << "</b></th>\n";
            DIGITAL.ReadFlag(DIGITAL_FLAG_F2, flag, BoolM(true));
            for (SiteIter it = sites.Begin(); !it.End(); ++it) {
                html << "<td rowspan=1 colspan=1 align=right>" << (flag[*it] ? "TRUE" : "FALSE") << "</td>\n";
            }
            html << "</tr>\n";
            html << "<tr>";
            html << "    <th rowspan=1 colspan=1 align=left><b>Flag&nbsp;F3" << "</b></th>\n";
            DIGITAL.ReadFlag(DIGITAL_FLAG_F3, flag, BoolM(false));
            for (SiteIter it = sites.Begin(); !it.End(); ++it) {
                html << "<td rowspan=1 colspan=1 align=right>" << (flag[*it] ? "TRUE" : "FALSE") << "</td>\n";
            }
            html << "</tr>\n";

            html << "</tbody>\n"
                 << "</table>\n";
            html << "<br>\n";
            html << "<br>\n";
            html << footNote << "\n";
            Figure(workspaceName, viewName).html(html);
        }


        void SureTestHelpers::DisplaySamplesPlot(const PinML &pins, int rowNo, const StringS &workspaceName, const StringS &viewName, VIMeasureTypeS measureType, FloatS measureRange, const IntS numAverages, const FloatS userMeasureDelay, const FloatM1D &expectValue, const LimitStruct &limitStruct, const TMResultM1D &result)
        {
#pragma UTL SetFunctionAttribute hide-function

            int numPins = pins.GetNumPins();

            UnsignedS1D minSamples;
            UnsignedS1D maxSamples;
            VI.GetConstraints(pins, VI_CONSTR_MEASURE_SAMPLES, maxSamples, minSamples);

            FloatS1D minDelay;
            FloatS1D maxDelay;
            VI.GetConstraints(pins, VI_CONSTR_MEASURE_DELAY, maxDelay, minDelay);

            for (int pinNo = 0; pinNo < numPins; ++pinNo) {

                PinM pin = pins[pinNo];
                if (strstr ((const char* )pin.GetChannelName(*ActiveSites.Begin()), "DP_") != nullptr) return;

                VI.ClearMeasurements (pin);
                FloatM measureDelay = VI.GetMeasureDelay(pin);

                double measureTimeMax = 0;
                FloatM measureTimeMin = (userMeasureDelay == UTL_VOID ? FloatM(10e-3) : 2 * userMeasureDelay) + (numAverages == UTL_VOID ? IntS(1) : numAverages) * measureDelay;

                unsigned int numSamples = maxSamples[pinNo];

                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it) {
                    SITE siteNo = *it;
                    measureDelay[siteNo] = clip((double) measureTimeMin[siteNo] / maxSamples[pinNo], (double) minDelay[pinNo], (double) maxDelay[pinNo]);
                }

                VI.SetMeasureDelay(pin, measureDelay);
                measureDelay = VI.GetMeasureDelay(pin);

                if (measureDelay.AllNotEqual(0)) {

                    FloatM measureTime;
                    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it) {
                        SITE siteNo = *it;
                        measureTime[siteNo] = std::min((double) measureTimeMin[siteNo], (double) measureDelay[siteNo] * numSamples);
                        measureTimeMax = std::max(measureTimeMax, (double) measureTime[siteNo]);
                        numSamples = measureTime[siteNo] / measureDelay[siteNo];
                    }

                    switch (measureType)
                    {
                        case VI_MEASURE_I:
                            VI.SetMeasureIRange(pin, measureRange);
                            break;
                        case VI_MEASURE_V:
                            VI.SetMeasureVRange(pin, measureRange);
                            break;
                        default:
                            break;
                    }

                    VI.SetMeasureSamples(pin, numSamples);
                    VI.StartMeasure(pin, measureType, VI_MEASURE_SAMPLES);

                    FloatM1D simValue(numSamples, 0);

                    if (!RunTime.ConnectedToTester()) {    //simulator
                        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it) {
                            SITE siteNo = *it;
                            for (unsigned int sampleNo = 0; sampleNo < numSamples; sampleNo++) {
                                simValue[siteNo][sampleNo] = expectValue[siteNo][pinNo] - 1 + (0.02 * double(siteNo)) + (0.01 * pinNo) + double(sampleNo) / (double(sampleNo) + double(numSamples) / 30);
                            }
                        }
                    }

                    FloatM1D samples;
                    VI.ReadMeasureSamples(pin, samples, simValue);

                    FloatM1D samplesXY(numSamples * 2, 0);
                    double maxValue = 0;
                    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it) {
                        SITE siteNo = *it;
                        for (int sampleNo = 0; sampleNo < numSamples; sampleNo++) {
                            samplesXY[siteNo][sampleNo * 2 + 0] = sampleNo * measureDelay[siteNo];
                            if (!RunTime.ConnectedToTester()) samplesXY[siteNo][sampleNo * 2 + 1] = simValue[siteNo][sampleNo];
                            else samplesXY[siteNo][sampleNo * 2 + 1] = samples[siteNo][sampleNo];
                            maxValue = std::max(maxValue, std::abs(samplesXY[siteNo][sampleNo * 2 + 1]));
                        }
                    }

                    std::ostringstream s;
                    s << "Test: " << RunTime.GetActiveTest().GetName() << ", Block: " << RunTime.GetActiveTestBlockName() << ", Row: " << GetTag(rowNo, "Pins");
                    auto figure = Figure((const char*) workspaceName, (const char*) viewName).reset().title(s.str());
                    figure.plotCfg.Legend = PLOT_LEGEND_BOT;
                    figure.xAxis("Time", "ms");
                    switch (measureType)
                    {
                        case VI_MEASURE_I:
                            if (maxValue < 1e-12) figure.yAxis("Current", "pA");
                            else if (maxValue < 1e-9) figure.yAxis("Current", "nA");
                            else if (maxValue < 1e-6) figure.yAxis("Current", "uA");
                            else if (maxValue < 1e-3) figure.yAxis("Current", "mA");
                            else figure.yAxis("Current", "A");
                            break;
                        case VI_MEASURE_V:
                            if (maxValue < 1e-12) figure.yAxis("Voltage", "pV");
                            else if (maxValue < 1e-9) figure.yAxis("Voltage", "nV");
                            else if (maxValue < 1e-6) figure.yAxis("Voltage", "uV");
                            else if (maxValue < 1e-3) figure.yAxis("Voltage", "mV");
                            else figure.yAxis("Voltage", "V");
                            break;
                        default:
                            break;
                    }

                    figure.plot(PAIRS_LINE_PLOT, (const char*) pin.GetName(), samplesXY);

                    if (limitStruct != UTL_VOID) {
                        FloatS1D samplesXY(4, 0);
                        samplesXY[0] = 0;
                        samplesXY[2] = measureTimeMax;

                        if (limitStruct.GetHighLimit() != UTL_VOID) {
                            samplesXY[1] = limitStruct.GetHighLimit().GetFloatM().GetScalarValue();
                            samplesXY[3] = limitStruct.GetHighLimit().GetFloatM().GetScalarValue();
                            figure.color(3).plot(PAIRS_LINE_PLOT, "High Limit", samplesXY);
                        }
                        if (limitStruct.GetLowLimit() != UTL_VOID) {
                            samplesXY[1] = limitStruct.GetLowLimit().GetFloatM().GetScalarValue();
                            samplesXY[3] = limitStruct.GetLowLimit().GetFloatM().GetScalarValue();

                            figure.color(9).plot(PAIRS_LINE_PLOT, "Low Limit", samplesXY);
                        }
                        if (1)
                        {
                            FloatS1D samplesXY(4, 0);
                            samplesXY[0] = samplesXY[2] = userMeasureDelay == UTL_VOID ? FloatS(0) : userMeasureDelay;
                            samplesXY[1] = expectValue[*ActiveSites.Begin()][pinNo] * 0.8;
                            samplesXY[3] = expectValue[*ActiveSites.Begin()][pinNo] * 1.2;

                            figure.color(7).width(1).plot(PAIRS_LINE_PLUSES_PLOT, "Delay", samplesXY);
                        }
                    }
                }
            }
        }

        StringS SureTestHelpers::CreateValueDisplay(const PinML &pins, const FloatM1D &value, const StringS &paramName)
        {
#pragma UTL SetFunctionAttribute hide-function
            if (debugSureTestHelpers) {
                std::cout << "CreateValueDisplay(FloatM1D) called for paramName " << paramName << std::endl;
                std::cout << "CreateValueDisplay FloatM1D  : " << value << std::endl;
            }
            std::ostringstream html;
            html << "<table border=1 cellpadding=2>" << std::endl;
            html << "<tbody>" << std::endl;
            int sites = SelectedSites.GetNumSites();
            html << "<tr><td rowspan=2 valign=bottom><b>Pins</b></td><td colspan=" << sites << "><b>" << formatParamName(paramName, value) << "</b></td></tr>" << std::endl;
            html << "<tr>";
            for (SiteIter s = SelectedSites.Begin(); !s.End(); ++s) {
                html << "<td><b>Site " << int(*s) << "</b></td>";
            }
            html << "</tr>" << std::endl;
            for (int i = 0; i < pins.GetNumPins(); ++i) {
                html << "<tr>";
                html << "<td align=left><b>" << pins[i].GetName() << "</b></td>";
                for (SiteIter s = SelectedSites.Begin(); !s.End(); ++s) {
                    html << "<td align=right><code>";
                    if ((value == UTL_VOID) or (value.GetSize() <= 0) or (std::isnan((double)value[*s][i]))) {
                        html << "-";
                    } else {
                        FloatS val(value[*s][i]);
                        val.SetUnits(value.GetUnits());
                        html << std::setprecision(3) << val;
                    }
                    html << "</code></td>";
                }
                html << "</tr>" << std::endl;
            }
            html << "</tbody>" << std::endl;
            html << "</table>" << std::endl;

            if (debugSureTestHelpers) std::cout << html.str();

            return StringS(html.str().c_str());
        }
        StringS SureTestHelpers::CreateValueDisplay(const TMResultM &value, const StringS &paramName)
        {
#pragma UTL SetFunctionAttribute hide-function
            if (debugSureTestHelpers) {
                std::cout << "CreateValueDisplay(TMResultM) called for paramName " << paramName << std::endl;
                std::cout << "CreateValueDisplay TMResultM : " << value << std::endl;
            }
            std::ostringstream html;
            html << "<table border=1 cellpadding=2>" << std::endl;
            int sites = SelectedSites.GetNumSites();
            html << "<tr><td colspan=" << sites << "><b>" << formatParamName(paramName, value) << "</b></td></tr>" << std::endl;
            html << "<tr>";
            for (SiteIter s = SelectedSites.Begin(); !s.End(); ++s) {
                html << "<td><b>Site " << int(*s) << "</b></td>";
            }
            html << "</tr>" << std::endl;
            html << "<tr>";
            for (SiteIter s = SelectedSites.Begin(); !s.End(); ++s) {
                html << "<td align=left><code>";
                if (value == UTL_VOID) {
                    html << "-";
                }
                else {
                    StringS val_str = value[*s].GetText();
                    // Strip off everything before (and including) the ::
                    int pos = val_str.RFind(":");
                    val_str = val_str.Substring(pos + 1, -1);
                    html << val_str;
                }
                html << "</code></td>";
            }
            html << "</tr>" << std::endl;
            html << "</table>" << std::endl;

            if (debugSureTestHelpers) std::cout << html.str();

            return StringS(html.str().c_str());
        }

        StringS SureTestHelpers::GetParameter(int rowNo, const StringS& parameter)
        {
            const StringS1D tagNames = RunTime.GetActiveTest().GetTagNames(RunTime.GetActiveTestBlockIndex(), parameter);
            return Expression(RunTime.GetActiveTest().GetName() + "." + RunTime.GetActiveTestBlockName() + "." + parameter + "." + RunTime.GetActiveTest().GetTagNames(RunTime.GetActiveTestBlockIndex(), parameter)[rowNo]).GetInputString();
        }

        StringS SureTestHelpers::GetTag(int rowNo, const StringS& parameter)
        {
            return RunTime.GetActiveTest().GetTagNames(RunTime.GetActiveTestBlockIndex(), parameter)[rowNo];
        }

        int SureTestHelpers::GetTagLength(const StringS& parameter)
        {
            StringS1D tagNames = RunTime.GetActiveTest().GetTagNames(RunTime.GetActiveTestBlockIndex(), parameter);

            int tagsLen = 0;
            for (int tagNo = 0; tagNo < tagNames.GetSize(); ++tagNo)
                tagsLen = std::max(tagsLen, (int) tagNames[tagNo].Length());
            return tagsLen;
        }

        UnsignedS SureTestHelpers::MultisiteMin(const UnsignedM &input)
        {
            if (!input.Valid()) return UTL_VOID;
            SiteIter s = ActiveSites.Begin();
            UnsignedS retval = input[*s];
            ++s;
            for (; !s.End(); ++s) {
                if (input[*s] < retval) {
                    retval = input[*s];
                }
            }
            return retval;
        }
        IntS SureTestHelpers::MultisiteMin(const IntM &input)
        {
            if (!input.Valid()) return UTL_VOID;
            SiteIter s = ActiveSites.Begin();
            IntS retval = input[*s];
            ++s;
            for (; !s.End(); ++s) {
                if (input[*s] < retval) {
                    retval = input[*s];
                }
            }
            return retval;
        }
        FloatS SureTestHelpers::MultisiteMin(const FloatM &input)
        {
            if (!input.Valid()) return UTL_VOID;
            SiteIter s = ActiveSites.Begin();
            FloatS retval = input[*s];
            ++s;
            for (; !s.End(); ++s) {
                if (input[*s] < retval) {
                    retval = input[*s];
                }
            }
            return retval;
        }
        UnsignedS SureTestHelpers::MultisiteMax(const UnsignedM &input)
        {
            if (!input.Valid()) return UTL_VOID;
            SiteIter s = ActiveSites.Begin();
            UnsignedS retval = input[*s];
            ++s;
            for (; !s.End(); ++s) {
                if (input[*s] > retval) {
                    retval = input[*s];
                }
            }
            return retval;
        }
        IntS SureTestHelpers::MultisiteMax(const IntM &input)
        {
            if (!input.Valid()) return UTL_VOID;
            SiteIter s = ActiveSites.Begin();
            IntS retval = input[*s];
            ++s;
            for (; !s.End(); ++s) {
                if (input[*s] > retval) {
                    retval = input[*s];
                }
            }
            return retval;
        }
        FloatS SureTestHelpers::MultisiteMax(const FloatM &input)
        {
            if (!input.Valid()) return UTL_VOID;
            SiteIter s = ActiveSites.Begin();
            FloatS retval = input[*s];
            ++s;
            for (; !s.End(); ++s) {
                if (input[*s] > retval) {
                    retval = input[*s];
                }
            }
            return retval;
        }
        FloatS SureTestHelpers::GetFloatSFromBasicVar(const BasicVar &bv, const bool use_max)
        {
            SV_CONFIG bvconf = bv.GetConfig();
            SV_TYPE   bvtype = bv.GetType();
            FloatS vals(UTL_VOID);
            // "S"
            if (bvconf == SV_SCALAR_S) {
                switch (bvtype) {
                    case SV_FLOAT:
                    case SV_INT:
                    case SV_UINT:   vals = bv.GetFloatS();
                                    break;
                    default :       vals = UTL_VOID;
                }
                if (debugSureTestHelpers) std::cout << "Type: " << VarTypeS(bvtype) << " Config: " << VarConfigS(bvconf) << " use_max : " << (use_max ? "max" : "min ") << " Value: " << bv << " FloatS: " << vals << std::endl;
                return vals;
            }
            // "M"
            if (bvconf == SV_SCALAR_M) {
                FloatM valm;
                switch (bvtype) {
                    case SV_FLOAT:
                    case SV_INT:
                    case SV_UINT:   valm = bv.GetFloatM();
                                    vals = use_max ? MultisiteMax(valm) : MultisiteMin(valm);
                                    break;
                    default :       vals = UTL_VOID;
                }
                if (debugSureTestHelpers) std::cout << "Type: " << VarTypeS(bvtype) << " Config: " << VarConfigS(bvconf) << " use_max : " << (use_max ? "max" : "min ") << " Value: " << bv << " FloatS: " << vals << std::endl;
                return vals;
            }
            // "S1D"
            if (bvconf == SV_ARRAY_S1D) {
                FloatS1D vals1d;
                switch (bvtype) {
                    case SV_FLOAT:
                    case SV_INT:
                    case SV_UINT:   vals1d = bv.GetFloatS1D();
                                    vals = use_max ? MATH.Max(vals1d) : MATH.Min(vals1d);
                                    break;
                    default :       vals = UTL_VOID;
                }
                if (debugSureTestHelpers) std::cout << "Type: " << VarTypeS(bvtype) << " Config: " << VarConfigS(bvconf) << " use_max : " << (use_max ? "max" : "min ") << " Value: " << bv << " FloatS: " << vals << std::endl;
                return vals;
            }
            // "M1D"
            if (bvconf == SV_ARRAY_M1D) {
                FloatM1D valm1d;
                FloatM valm;
                switch (bvtype) {
                    case SV_FLOAT:
                    case SV_INT:
                    case SV_UINT:   valm1d = bv.GetFloatM1D();
                                    valm = use_max ? MATH.Max(valm1d) : MATH.Min(valm1d);
                                    vals = use_max ? MultisiteMax(valm) : MultisiteMin(valm);
                                    break;
                    default :       vals = UTL_VOID;
                }
                if (debugSureTestHelpers) std::cout << "Type: " << VarTypeS(bvtype) << " Config: " << VarConfigS(bvconf) << " use_max : " << (use_max ? "max" : "min ") << " Value: " << bv << " FloatS: " << vals << std::endl;
                return vals;
            }
            // "S2D"
            if (bvconf == SV_ARRAY_S2D) {
                FloatS2D vals2d;
                switch (bvtype) {
                    case SV_FLOAT:
                    case SV_INT:
                    case SV_UINT:   vals2d = bv.GetFloatS2D();
                                    vals = use_max ? MATH.Max(vals2d) : MATH.Min(vals2d);
                                    break;
                    default :       vals = UTL_VOID;
                }
                if (debugSureTestHelpers) std::cout << "Type: " << VarTypeS(bvtype) << " Config: " << VarConfigS(bvconf) << " use_max : " << (use_max ? "max" : "min ") << " Value: " << bv << " FloatS: " << vals << std::endl;
                return vals;
            }
            // "M2D"
            if (bvconf == SV_ARRAY_M2D) {
                FloatM2D valm2d;
                FloatM valm;
                switch (bvtype) {
                    case SV_FLOAT:
                    case SV_INT:
                    case SV_UINT:   valm2d = bv.GetFloatM2D();
                                    valm = use_max ? MATH.Max(valm2d) : MATH.Min(valm2d);
                                    vals = use_max ? MultisiteMax(valm) : MultisiteMin(valm) ;
                                    break;
                    default :       vals = UTL_VOID;
                }
                if (debugSureTestHelpers) std::cout << "Type: " << VarTypeS(bvtype) << " Config: " << VarConfigS(bvconf) << " use_max : " << (use_max ? "max" : "min ") << " Value: " << bv << " FloatS: " << vals << std::endl;
                return vals;
            }
            // "S3D"
            if (bvconf == SV_ARRAY_S3D) {
                FloatS3D vals3d;
                FloatS1D vals1d;
                int sz;
                switch (bvtype) {
                    case SV_FLOAT:
                    case SV_INT:
                    case SV_UINT:   vals3d = bv.GetFloatS3D();
                                    // vals = MATH.Max(vals3d); // not implemented, see SPR189220
                                    sz = vals3d.GetSize(1);
                                    vals1d.Resize(sz,SV_CONTENT_LOSE);
                                    for (int i = 0; i < sz; ++i) {
                                        vals1d[i] = use_max ? MATH.Max(vals3d[i]) : MATH.Min(vals3d[i]);
                                    }
                                    vals = use_max ? MATH.Max(vals1d) : MATH.Min(vals1d);
                                    break;
                    default :       vals = UTL_VOID;
                }
                if (debugSureTestHelpers) std::cout << "Type: " << VarTypeS(bvtype) << " Config: " << VarConfigS(bvconf) << " use_max : " << (use_max ? "max" : "min ") << " Value: " << bv << " FloatS: " << vals << std::endl;
                return vals;
            }
            // "M3D"
            if (bvconf == SV_ARRAY_M3D) {
                FloatM3D valm3d;
                FloatM1D valm1d;
                FloatM valm;
                int sz;
                switch (bvtype) {
                    case SV_FLOAT:
                    case SV_INT:
                    case SV_UINT:   valm3d = bv.GetFloatM3D();
                                    // valm = MATH.Max(valm3d); // not implemented, see SPR189220
                                    sz = valm3d.GetSize(1);
                                    valm1d.Resize(sz,SV_CONTENT_LOSE);
                                    for (int i = 0; i < sz; ++i) {
                                        valm1d.SetValue(i,use_max ? MATH.Max(valm3d[i]) : MATH.Min(valm3d[i]));
                                    }
                                    valm = use_max ? MATH.Max(valm1d) : MATH.Min(valm1d);
                                    vals = use_max ? MultisiteMax(valm) : MultisiteMin(valm);
                                    break;
                    default :       vals = UTL_VOID;
                }
                if (debugSureTestHelpers) std::cout << "Type: " << VarTypeS(bvtype) << " Config: " << VarConfigS(bvconf) << " use_max : " << (use_max ? "max" : "min ") << " Value: " << bv << " FloatS: " << vals << std::endl;
                return vals;
            }
            if (debugSureTestHelpers) std::cout << "Type: " << VarTypeS(bvtype) << " Config: " << VarConfigS(bvconf) << " use_max : " << (use_max ? "max" : "min ") << " Value: " << bv << " FloatS: " << vals << std::endl;
            return vals;
        }


        UTL_PROPERTY_MANAGER* SureTestHelpers::GetSelfSufficientPropertyManager(const char *generic_driver_name, UTL_DRIVER::UTL_DRIVER_MODEL model)
        {
            if (generic_driver_name != NULL)
            {
                static UTL_DRIVER_MANAGER *DM = NULL;
                if (DM == NULL)
                    DM = UTL_DRIVER_MANAGER::GetDriverManager();
                if (DM != NULL)
                {
                    UTL_PROPERTY_MANAGER *PM = DM->GetPropertyManager(generic_driver_name);
                    if (PM != NULL)
                    {                                   // check that there are valid self sufficient physical drivers
                        int ndrivers = DM->GetDriversNum();
                        for (int ii = 0; ii < ndrivers; ii++)
                        {
                            UTL_DRIVER *drv = DM->GetDriver(ii);
                            if ((drv != NULL) && ((drv->GetDriverType() == UTL_DRIVER_TYPE_PHYSICAL) ||
                                    (drv->GetDriverType() == UTL_DRIVER_TYPE_GLOBAL_PHYSICAL)))
                            {
                                const char *drv_gen = drv->GetGenericName();
                                if ((drv_gen != NULL) && (strcmp(drv_gen, generic_driver_name) == 0))
                                {
                                    if (drv->ModelSupported(model))
                                        return PM;
                                }
                            }
                        }
                    }
                }
            }
            return NULL;
        }

        StringS SureTestHelpers::SupportedInstrumentsToStringS(const std::set<std::string> &driverNames)
        {
            static std::map<std::string, std::string> drvNameToInstrumentName =
            {
                    {"gx1_digital", "GX1x"},  {"pd3x_digital", "PD3x"},
                    {"gx1_ppmu", "GX1x"},     {"pd3x", "PD3x"},
                    {"hdvi", "HDVI"},
                    {"dps1", "DPS1"},         {"dps16", "DPS16"},
                    {"vi1", "VI1"},           {"vis16", "VIS16"},
            };

            std::set<std::string> uniqueNames;
            for (const auto& name : driverNames) uniqueNames.insert(drvNameToInstrumentName[name]);

            StringS str;
            for (auto it = uniqueNames.cbegin(); it != uniqueNames.cend(); ++it)
            {
                str = str + StringS(it->c_str());
                if (*it != *uniqueNames.crbegin())
                {
                    str += ", ";
                }
            }
            return str;
        }

        bool SureTestHelpers::CheckSupportedInstruments(const PinML& pins, const std::set<std::string>& driverNames)
        {
            static UTL_PROPERTY_MANAGER::DriverList drvList;
            if (drvList.empty())
            {
                for (auto generic_driver_name : std::set<const char*>{"vi","digital"})
                {
                    auto propMgr = GetSelfSufficientPropertyManager(generic_driver_name, UTL_DRIVER::UTL_DRIVER_MODEL_LEVELS);
                    auto drivers = propMgr->GetRegisteredDrivers();
                    drvList.insert(drvList.end(), drivers.begin(), drivers.end());
                }
            }

            for (int i = 0; i < pins.GetNumPins(); ++i)
            {
                utl_IPinML ipin = UTL_GetInternalPinML(pins[i]);
                ipin.DisableInvalidPins();

                bool notSupportedPin = true;
                for (const auto driver : drvList)
                {
                    if ((driver->GetHWTypeFilter() + utl_HWAttr::MaxType()).Contains(ipin.GetHWTypes(0))) // utl_HWAttr::MaxType() == NullPin
                    {
                        if (driverNames.find(driver->GetDriverName()) != driverNames.end())
                        {
                            notSupportedPin = false;
                            break;
                        }
                    }
                }
                if (notSupportedPin) return false;
            }
            return true;
        }
        
        void SureTestHelpers::AutoConnectToVM(const PinML& pins, const FloatS& vClamp)
        {
#pragma UTL SetFunctionAttribute hide-function
            static UTL_PROPERTY_MANAGER* pm= GetSelfSufficientPropertyManager("vi", UTL_DRIVER::UTL_DRIVER_MODEL_LEVELS);
            int numPins = pins.GetNumPins();
            pm->WriteProperty(VI_PR_SURETEST_SUPPORT, pins, UTL_VI_SURETEST_SUPPORT_VCLAMPS_STRUCT(UTL_VI_SURETEST_CHANGE_DISCONNECTED_STATE_TO_VOLTMETER_MODE_TASK, FloatM1D(numPins, fabs(vClamp)), FloatM1D(numPins, -fabs(vClamp))));
        }
        
        void SureTestHelpers::AutoDisconnectFomVM(const PinML& pins)
        {
#pragma UTL SetFunctionAttribute hide-function            
            static UTL_PROPERTY_MANAGER* pm = GetSelfSufficientPropertyManager("vi", UTL_DRIVER::UTL_DRIVER_MODEL_LEVELS);
            pm->WriteProperty(VI_PR_SURETEST_SUPPORT, pins, UTL_VI_SURETEST_SUPPORT_TASK_ONLY_STRUCT(UTL_VI_SURETEST_RESTORE_DISCONNECTED_STATE_TASK));
        }
    
        void SureTestHelpers::TmuConnect(const PinML& pins)
        {
#pragma UTL SetFunctionAttribute hide-function
            static UTL_PROPERTY_MANAGER* pm= GetSelfSufficientPropertyManager("tmu", UTL_DRIVER::UTL_DRIVER_MODEL_LEVELS);
            int numPins = pins.GetNumPins();
            pm->WriteProperty(TMU_PR_SURETEST_SUPPORT, pins, UTL_TMU_SURETEST_SUPPORT_TASK_ONLY_STRUCT(UTL_TMU_SURETEST_CONNECT_DISCONNECTD_PINS_TASK));
        }
        
        void SureTestHelpers::TmuDisconnect(const PinML& pins)
        {
#pragma UTL SetFunctionAttribute hide-function            
            static UTL_PROPERTY_MANAGER* pm = GetSelfSufficientPropertyManager("tmu", UTL_DRIVER::UTL_DRIVER_MODEL_LEVELS);
            pm->WriteProperty(TMU_PR_SURETEST_SUPPORT, pins, UTL_TMU_SURETEST_SUPPORT_TASK_ONLY_STRUCT(UTL_TMU_SURETEST_RESTORE_DISCONNECTED_STATE_TASK));
        }

        
        bool SureTestHelpers::CheckUnits(const StringS& units, const std::string& unit)
        {
            return  std::string((const char*) units).rfind(unit) != std::string::npos;
        }
    }
}
