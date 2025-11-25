
// *************************************************************************************
//  Module      : CoreFamily.cpp
//  Description : CoreFamily class body file for Unison test method support
//
//  Copyright (C) LTX-Credence Corporation 2007-2010.  All rights reserved.
// *************************************************************************************

#include <iomanip>
#include <cstdlib>

#include "CoreFamily.h"

using namespace std;

static PINTYPE_TYPE DigitalTypes[]  = { PINTYPE_DIGITAL_PIN,  PINTYPE_NULL_PIN };
static PINTYPE_TYPE PowerTypes[]    = { PINTYPE_POWER_PIN,    PINTYPE_NULL_PIN };
static PINTYPE_TYPE VITypes[]       = { PINTYPE_VI_PIN,       PINTYPE_NULL_PIN };
static PINTYPE_TYPE ResourceTypes[] = { PINTYPE_RESOURCE_PIN, PINTYPE_NULL_PIN };
static PINTYPE_TYPE CBitTypes[]     = { PINTYPE_CBIT_PIN,     PINTYPE_NULL_PIN };
static PINTYPE_TYPE DSPTypes[]      = { PINTYPE_DSP_PIN,      PINTYPE_NULL_PIN };
static PINTYPE_TYPE SerdesTypes[]   = { PINTYPE_SERDES_PIN,   PINTYPE_NULL_PIN };
static PINTYPE_TYPE TMUTypes[]      = { PINTYPE_TMU_PIN,      PINTYPE_NULL_PIN };

namespace LTXC
{
    PintypeTypeS1D CoreFamily::DIGITAL_PINS  = DigitalTypes;
    PintypeTypeS1D CoreFamily::POWER_PINS    = PowerTypes;
    PintypeTypeS1D CoreFamily::VI_PINS       = VITypes;
    PintypeTypeS1D CoreFamily::RESOURCE_PINS = ResourceTypes;
    PintypeTypeS1D CoreFamily::CBIT_PINS     = CBitTypes;
    PintypeTypeS1D CoreFamily::DSP_PINS      = DSPTypes;
    PintypeTypeS1D CoreFamily::SERDES_PINS   = SerdesTypes;
    PintypeTypeS1D CoreFamily::TMU_PINS      = TMUTypes;

    CoreFamily::CoreFamily()
    {
        AddGlobalBreakpoint("AfterPreset");
        AddGlobalBreakpoint("AfterSetup");
        AddGlobalBreakpoint("AfterTest");
    }

    TM_RETURN CoreFamily::DoAction(TM_ACTION action)
    {
        switch (action) {
            case TM_EXECUTE:          { return Execute();
                                      }
            case TM_EXECUTE_PHASE1:   { return Execute(1); 
                                      }
            case TM_EXECUTE_PHASE3:   { return Execute(3); 
                                      }
            case TM_EXECUTE_PHASE5:   { return Execute(5); 
                                      }
            case TM_EXECUTE_PHASE7:   { return Execute(7); 
                                      }
            case TM_EXECUTE_PHASE9:   { return Execute(9); 
                                      }
            case TM_EXECUTE_PHASE11:  { return Execute(11); 
                                      }
            case TM_EXECUTE_PHASE13:  { return Execute(13); 
                                      }
            case TM_EXECUTE_PHASE15:  { return Execute(15); 
                                      }
            case TM_EXECUTE_PHASE17:  { return Execute(17); 
                                      }
            case TM_EXECUTE_PHASE19:  { return Execute(19); 
                                      }
            case TM_PARAMETER_CHANGE: { SetValue(ParamCheck()); 
                                        return TM_HAS_VALUE; 
                                      }
            case TM_INITIALIZE:       { SetValue(Initialize()); 
                                        return TM_HAS_VALUE; 
                                      }
            default:                  { SetValue(BoolM(false)); 
                                        return TM_HAS_VALUE; 
                                      }
        }
    }
    // ******************************
    // family class virtual functions
    // ******************************

    TM_RETURN CoreFamily::Execute(IntS Phase)
    {
        StringS error_message;

        if (Phase != 0) {
            error_message = "Virtual function Execute(IntS Phase) called.\n";
            error_message += "No phases defined in this method.\n";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, Phase, NO_SITES, UTL_VOID);
      
        }
        return (Execute());
    }
    // ****************************
    // family class service methods
    // ****************************

    FloatM1D CoreFamily::AnalysisPinsMeasurements(const PinML analysis_pins, const FloatM1D per_pin_measurements)
    {
        // filters per_pin_measurements to return values limited to and sorted by analysis_pins
        FloatM1D filtered_results;
        PinMLIter tpin_iter, apin_iter;
        int tresult_index, aresult_index;
        bool match_found;

        for (aresult_index = 0, apin_iter.Begin(); apin_iter.End(); ++apin_iter, ++aresult_index) {
            match_found = false;
            for (tresult_index = 0, tpin_iter.Begin(); tpin_iter.End(); ++tpin_iter, ++tresult_index) {
                if (*apin_iter == *tpin_iter) {
                    // filtered_results[aresult_index] = per_pin_measurements[tresult_index];
                    filtered_results.SetValue(aresult_index, per_pin_measurements[tresult_index]);
                    match_found = true;
                    break;
                }
            }
            if (match_found == false) {
                // filtered_results[aresult_index] = UTL_VOID;
                filtered_results.SetValue(aresult_index, UTL_VOID);
            }
        }
        return filtered_results;
    }

    BoolS CoreFamily::CheckReturnType( const FunctionCall &func, const VarTypeS expected_type, const VarConfigS expected_config, const StringS expected_name) const
    {
        if ((expected_type != UTL_VOID) && (func.GetReturnType() != expected_type))
            return false;
        if ((expected_config != UTL_VOID) && (func.GetReturnConfig() != expected_config))
            return false;
        if (expected_name.Length() && (func.GetReturnTypeName() != expected_name))
            return false;
        return true;
    }

    StringS CoreFamily::FormatBreakpointMessage(const StringS TestName, const StringS EventName, const StringS MethodMessage,
                                                const StringS ExtraMessage, const TMResultM result_break)
    {
        StringS finalMessage = "  "+TestName+" "+MethodMessage+": After "+ExtraMessage;
        StringS eventString = " test ";
        IntS Zero = 0;
      
        if ( EventName.Find("OnFail") == Zero )
            eventString = " fail ";
        else if ( EventName.Find("AfterSetup") == Zero )
            eventString = " setup ";
        else if ( EventName.Find("AfterPreset") == Zero )
            eventString = " preset ";

        finalMessage = finalMessage+eventString;
      
        if ( result_break != UTL_VOID )
        {
            //finalMessage = finalMessage+result_break;
            // SPR 132780
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                finalMessage = finalMessage + "Site" + (IntS)siteItr.GetValue() + ":" + result_break[*siteItr] + " ";
        }

        // For next line and extra information for test methods themselves.
        finalMessage = finalMessage+"\n"+"   ";

        return finalMessage;
    }

    // user functions
    FloatS1D RandomizedOffset( BoolS enable, FloatS1D default_value, FloatS1D return_ratios, FloatS1D return_offsets)
    {
        StringS error_message;
        if (enable) {
            if (return_ratios.GetSize() != return_offsets.GetSize()) {
                // replace this code with the appropriate data structure and call once the
                // StructSL support is in place to allow the structure-based ERR.ReportError call
                error_message = "The return_ratios and return_values arrays have different element quantities.\n";
                IO.Print(error_message, "%s %d != %d\n", error_message, (IntS)return_ratios.GetSize(), (IntS)return_offsets.GetSize());
                ERR.ReportError(ERR_GENERIC_CRITICAL, error_message, UTL_VOID, ACTIVE_SITES, UTL_VOID);
                return default_value;
            }

            // total user ratio values
            float user_total = 0;
            for (RFloatS1DIter ratio_iter = return_ratios.Begin(); !ratio_iter.End(); ++ratio_iter) {
                if (*ratio_iter <= 0) {
                    error_message = "All values in the return ratio array must be greater than zero.\n";
                    ERR.ReportError(ERR_GENERIC_CRITICAL, error_message, UTL_VOID, ACTIVE_SITES, UTL_VOID);
                    return default_value;
                }
                user_total += *ratio_iter;
            }

            // calculate actual ratios based on overall ratio total
            //FloatS1D local_ratios(return_ratios.GetSize());
            //for (IntS ratio_index = 0; ratio_index < return_ratios.GetSize(); ratio_index++) {
            //    local_ratios[ratio_index] = return_ratios[ratio_index] / user_total;
            //}

            // calculate return values
            FloatS1D local_value(default_value.GetSize());
            local_value = default_value;
            for (int element = 0; element < local_value.GetSize(); element++) {
                float rand_val = (float) random() / RAND_MAX; // yields a random value from 0->1;
                float last_value = 0;
                int step = 0;
                for (RFloatS1DIter ratio_iter = return_ratios.Begin(); !ratio_iter.End(); ++ratio_iter, ++step) {
                    if (((*ratio_iter + last_value) / user_total) > rand_val) {
                        local_value[element] += return_offsets[step];
                        break;
                    }
                    last_value += *ratio_iter;
                }
            }

            if (0) {
                for (int element = 0; element < local_value.GetSize(); element++) {
                    cout << local_value[element] << ", ";
                }
                cout << endl;
            }
            return local_value;
        }
        else 
            return default_value;
    }

    TMResultS RandomizedTestResult( BoolS enable, TMResultS default_value, FloatS1D return_ratios, EnumS1D<TM_RESULT> return_values)
    {
        StringS error_message;

        if (enable) {
            if (return_ratios.GetSize() != return_values.GetSize()) {
                // replace this code with the appropriate data structure and call once the
                // StructSL support is in place to allow the structure-based ERR.ReportError call
                error_message = "The return_ratios and return_values arrays have different element quantities.\n";
                IO.Print(error_message, "%s %d != %d\n", error_message, (IntS)return_ratios.GetSize(), (IntS)return_values.GetSize());
                ERR.ReportError(ERR_GENERIC_CRITICAL, error_message, UTL_VOID, ACTIVE_SITES, UTL_VOID);
                return default_value;
            }
            FloatS1D local_ratios(return_ratios.GetSize());

            // total user ratio values
            float user_total = 0;
            for (RFloatS1DIter ratio_iter = return_ratios.Begin(); !ratio_iter.End(); ++ratio_iter) {
                if (*ratio_iter <= 0) {
                    error_message = "All values in the return ratio array must be greater than zero.\n";
                    ERR.ReportError(ERR_GENERIC_CRITICAL, error_message, UTL_VOID, ACTIVE_SITES, UTL_VOID);
                    return default_value;
                }
                user_total += *ratio_iter;
            }

            // calculate return results
            TMResultS local_result = TM_NOTEST;
            float rand_val = (float) random() / RAND_MAX; // yields a random value from 0->1;
            float last_value = 0;
            int step = 0;
            for (RFloatS1DIter ratio_iter = return_ratios.Begin(); !ratio_iter.End(); ++ratio_iter, ++step) {
                if (((*ratio_iter + last_value) / user_total) > rand_val) {
                    local_result = return_values[step];
                    break;
                }
                last_value += *ratio_iter;
            }
            return local_result;
        }
        else 
            return default_value;
    }

    FloatS1D RandomizedMultiple( BoolS enable, FloatS1D default_value, FloatS1D return_ratios, FloatS1D return_multiples)
    {
        StringS error_message;

        if (enable) {
            if (return_ratios.GetSize() != return_multiples.GetSize()) {
                // replace this code with the appropriate data structure and call once the
                // StructSL support is in place to allow the structure-based ERR.ReportError call
                error_message = "The return_ratios and return_values arrays have different element quantities.\n";
                IO.Print(error_message, "%s %d != %d\n", error_message, (IntS)return_ratios.GetSize(), (IntS)return_multiples.GetSize());
                ERR.ReportError(ERR_GENERIC_CRITICAL, error_message, UTL_VOID, ACTIVE_SITES, UTL_VOID);
                return default_value;
            }
            FloatS1D local_ratios(return_ratios.GetSize());

            // total user ratio values
            float user_total = 0;
            for (RFloatS1DIter ratio_iter = return_ratios.Begin(); !ratio_iter.End(); ++ratio_iter) {
                if (*ratio_iter <= 0) {
                    error_message = "All values in the return ratio array must be greater than zero.\n";
                    ERR.ReportError(ERR_GENERIC_CRITICAL, error_message, UTL_VOID, ACTIVE_SITES, UTL_VOID);
                    return default_value;
                }
                user_total += *ratio_iter;
            }

            // calculate return values
            FloatS1D local_value(default_value.GetSize());
            local_value = default_value;
            for (int element = 0; element < local_value.GetSize(); element++) {
                float rand_val = (float) random() / RAND_MAX; // yields a random value from 0->1;
                float last_value = 0;
                int step = 0;
                for (RFloatS1DIter ratio_iter = return_ratios.Begin(); !ratio_iter.End(); ++ratio_iter, ++step) {
                    if (((*ratio_iter + last_value) / user_total) > rand_val) {
                        local_value[element] *= return_multiples[step];
                        break;
                    }
                    last_value += *ratio_iter;
                }
            }

            if (0) {
                for (int element = 0; element < local_value.GetSize(); element++) {
                    cout << local_value[element] << ", ";
                }
                cout << endl;
            }
            return local_value;
        }
        else 
            return default_value;
    }

    BoolS VerifyBasicTypes(PinML TestPins, PintypeTypeS1D ValidTypes)
    {
        PintypeTypeS1D TestPinTypes = TestPins.GetBasicTypes();
        IntS pin_type_size = TestPinTypes.GetSize();
        IntS verify_size = ValidTypes.GetSize();
         
        for (int enum_iter=0; enum_iter<pin_type_size; ++enum_iter) {
            int equal_type = false;
            for (int enum_iter2=0; enum_iter2<verify_size; ++enum_iter2)
                if (TestPinTypes[enum_iter] == ValidTypes[enum_iter2]) equal_type = true;
            if (!equal_type) return false;
        }
        return true;
    }

} // namespace LTXC

