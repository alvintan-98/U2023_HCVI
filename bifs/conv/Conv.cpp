// ****************************** Unison ***************************************
// Conv.cpp
// Source for data conversion functions
// ****************************** Unison ***************************************

#include <MtStack.h>
#include "vector"
#include "UnisonErrors.h"
#include <UTL_TracerExtensions.h>
#include <Profiler/ProfilerTimer.hxx>
#include <errno.h>
#include <math.h>

using namespace UTL;

namespace UTL {
  UTL_CONV CONV; // useless since all methods are static be still define for completeness
}

#define STR_SIZE  30
#define FRACT_DOUBLE_MAX_BITS       32
#define FRACT_MIN_BITS              4
#define RAD_TO_DEG 				(180.0 / M_PI)
#define DEG_TO_RAD 				(M_PI / 180.0)

//##############################################################################
//##########  FloatToString           ##########################################
//##############################################################################

static StringS floatToString(double value)
{
	// with format %.8g DBL_MAX is 1.7976931e+308 - (14 symbol length )
	// buffer "result" has length the 30 bytes (STR_SIZE)
    char  result[STR_SIZE];
    snprintf (result, STR_SIZE, "%.8g", value);
    return result;
}


StringS UTL_CONV::FloatToString (double Value)
    {
    UTL_TRACE_BIFS_SSITE();

    return floatToString(Value);
}


StringS UTL_CONV::FloatToString (const FloatS& Value)
    {
	UTL_TRACE_BIFS_SSITE();

    return floatToString(Value);
    }


StringS1D UTL_CONV::FloatToString (const FloatS1D& Value)
    {
    UTL_TRACE_BIFS_SSITE();

    int asize = Value.GetSize();
    StringS1D result(asize);
    
    for (int iloop = 0; iloop <asize; iloop++)
        {
        result[iloop] = floatToString(Value[iloop]);
        }
    return result;
    }


StringS2D UTL_CONV::FloatToString (const FloatS2D& Value)
    {
    UTL_TRACE_BIFS_SSITE();

    int asize = Value.GetSize(1);
    int asize2 = Value.GetSize(2);
    StringS2D result(asize2, asize);

    for (int iloop2 = 0; iloop2 < asize2; iloop2++)
        {
        for (int iloop = 0; iloop < asize; iloop++)
            {
            result[iloop2][iloop] = floatToString(Value[iloop2][iloop]);
            }
        }
    return result;
    }


#ifdef ENABLE_3D
StringS3D UTL_CONV::FloatToString (const FloatS3D& Value)
    {
    UTL_TRACE_BIFS_SSITE();

    int asize = Value.GetSize(1);
    int asize2 = Value.GetSize(2);
    int asize3 = Value.GetSize(3);
    StringS3D result(asize3, asize2, asize);

    for (int iloop3 = 0; iloop3 < asize3; iloop3++)
        {
        for (int iloop2 = 0; iloop2 < asize2; iloop2++)
            {
            for (int iloop = 0; iloop < asize; iloop++)
                {
                result[iloop3][iloop2][iloop] = floatToString(Value[iloop3][iloop2][iloop]);
                }
            }
        }
    return result;
    }
#endif


StringM UTL_CONV::FloatToString (const FloatM& Value)
    {
    UTL_TRACE_BIFS_MSITE();
    
    StringM result;
    
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        result[*si1] = floatToString(Value[*si1]);
        }
    return result;
    }


//
// Single site Float to String
//
void float_to_string_ss1d (UTL_MT_StackS& stack)
    {
    const double *array_from, *array_to;
    double tmp_val;
    int  iloop;
    stack.PopConstFloat (array_from, array_to); 
    StringS1D &result = stack.PopStringS1D();
    
    for (iloop = 0; array_from < array_to; iloop++)
        {
        tmp_val = *array_from++;
        result[iloop] = floatToString(tmp_val);
        }
    }

StringM1D UTL_CONV::FloatToString (const FloatM1D& Value)
    {
    UTL_TRACE_BIFS_MSITE();
    
    int asize = Value.GetSize();
    StringM1D result(asize);

    UTL_MT_Stack stack;
    stack.Push(Value);
    stack.Push(result);
    UTL_MT_Execute(float_to_string_ss1d, stack);

    return result;
    }


//
// Single site Float to String
//
void float_to_string_ss2d (UTL_MT_StackS& stack)
    {
    int  iloop, iloop2;
    const FloatS2D &Array = stack.PopConstFloatS2D();
    StringS2D &result = stack.PopStringS2D();
    int asize = result.GetSize(1);
    int asize2 = result.GetSize(2);
    
    for (iloop = 0; iloop < asize; iloop++)
        {
        for (iloop2 = 0; iloop2 < asize2; iloop2++)
            {
            result[iloop2][iloop] = floatToString(Array[iloop2][iloop]);
            }
        }
    }

StringM2D UTL_CONV::FloatToString (const FloatM2D& Value)
    {
    UTL_TRACE_BIFS_MSITE();
    
    int asize = Value.GetSize(1);
    int asize2 = Value.GetSize(2);
    StringM2D result(asize2, asize);

    UTL_MT_Stack stack;
    stack.Push(Value);
    stack.Push(result);
    UTL_MT_Execute(float_to_string_ss2d, stack);

    return result;
    }


#ifdef ENABLE_3D
//
// Single site Float to String
//
void float_to_string_ss3d (UTL_MT_StackS& stack)
    {
    int  iloop, iloop2, iloop3;
    const FloatS3D &Array = stack.PopConstFloats3D;
    StringS3D &result = stack.PopStringS3D();
    int asize = result.GetSize(1);
    int asize2 = result.GetSize(2);
    int asize3 = result.GetSize(3);
    
    for (iloop = 0; iloop < asize; iloop++)
        {
        for (iloop2 = 0; iloop2 < asize2; iloop2++)
            {
            for (iloop3 = 0; iloop3 < asize3; iloop3++)
                {
                result[iloop3][iloop2][iloop] = floatToString(Array[iloop3][iloop2][iloop]);
                }
            }
        }
    }

StringM3D UTL_CONV::FloatToString (const FloatM3D& Value)
    {
    UTL_TRACE_BIFS_MSITE();
    
    int asize = Value.GetSize(1);
    int asize2 = Value.GetSize(2);
    int asize3 = Value.GetSize(3);
    StringM3D result(asize3, asize2, asize);

    UTL_MT_Stack stack;
    stack.Push(Value);
    stack.Push(result);
    UTL_MT_Execute(float_to_string_ss3d, stack);

    return result;
    }
#endif


//##############################################################################
//##########  StringToFloat           ##########################################
//##############################################################################

FloatS UTL_CONV::StringToFloat (const StringS& Value)
    {
    UTL_TRACE_BIFS_SSITE();
    
    FloatS result;
    char    *end_ptr;
    double  tmp_res;

    errno = 0;  /* To distinguish error from legit val of 0 */

    tmp_res = strtod(Value, &end_ptr);

    /* Check for various possible errors */
    if ((errno == ERANGE && (tmp_res == HUGE_VAL || tmp_res == -HUGE_VAL))
            || (errno != 0 && tmp_res == 0))
        {
        UTL_ErrorValueList  value_list;
        value_list.push_back (UTL_ErrorValueInfo("FloatS: Value", Value));
        UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of range", 
                         UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
        }
    result = tmp_res;
    return result;
    }


FloatS1D UTL_CONV::StringToFloat (const StringS1D& Value)
    {
    UTL_TRACE_BIFS_SSITE();
    
    int asize = Value.GetSize();
    FloatS1D result(asize);
    double  tmp_res;
    const char *tmp_val;
    char *end_ptr;
    
    for (int iloop = 0; iloop <asize; iloop++)
        {
        tmp_val =   Value[iloop];
        errno = 0;  /* To distinguish error from legit val of 0 */
        
        tmp_res = strtod(tmp_val, &end_ptr);

        /* Check for various possible errors */
        if ((errno == ERANGE && (tmp_res == HUGE_VAL || tmp_res == -HUGE_VAL))
            || (errno != 0 && tmp_res == 0))
            {
            UTL_ErrorValueList  value_list;
            value_list.push_back (UTL_ErrorValueInfo("FloatS1D: [index]", IntS(iloop)));
            value_list.push_back (UTL_ErrorValueInfo("Value", Value[iloop]));
            UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of range", 
                             UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
            }
        result[iloop] = tmp_res;
        }
    return result;
    }


FloatS2D UTL_CONV::StringToFloat (const StringS2D& Value)
    {
    UTL_TRACE_BIFS_SSITE();
    
    int asize = Value.GetSize(1);
    int asize2 = Value.GetSize(2);
    FloatS2D result(asize2, asize);
    double  tmp_res;
    const char *tmp_val;
    char *end_ptr;
    
    for (int iloop2 = 0; iloop2 < asize2; iloop2++)
        {
        for (int iloop = 0; iloop <asize; iloop++)
            {
            tmp_val =   Value[iloop2][iloop];
            errno = 0;  /* To distinguish error from legit val of 0 */
            
            tmp_res = strtod(tmp_val, &end_ptr);
            
            /* Check for various possible errors */
            if ((errno == ERANGE && (tmp_res == HUGE_VAL || tmp_res == -HUGE_VAL))
                || (errno != 0 && tmp_res == 0))
                {
                UTL_ErrorValueList  value_list;
                value_list.push_back (UTL_ErrorValueInfo("FloatS2D: [ ][index1]", IntS(iloop)));
                value_list.push_back (UTL_ErrorValueInfo("          [index2][ ]", IntS(iloop2)));
                value_list.push_back (UTL_ErrorValueInfo("Value", Value[iloop2][iloop]));
                UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of range", 
                                 UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
                }
            result[iloop2][iloop] = tmp_res;
            }
        }
    return result;
    }


#ifdef ENABLE_3D
FloatS3D  UTL_CONV::StringToFloat (const StringS3D& Value)
    {
    UTL_TRACE_BIFS_SSITE();
    
    int asize = Value.GetSize(1);
    int asize2 = Value.GetSize(2);
    int asize3 = Value.GetSize(3);
    FloatS3D result(asize3, asize2, asize);
    double  tmp_res;
    const char *tmp_val;
    char *end_ptr;
    
    for (int iloop3 = 0; iloop3 < asize3; iloop3++)
        {
        for (int iloop2 = 0; iloop2 < asize2; iloop2++)
            {
            for (int iloop = 0; iloop <asize; iloop++)
                {
                tmp_val =   Value[iloop3][iloop2][iloop];
                errno = 0;  /* To distinguish error from legit val of 0 */
                
                tmp_res = strtod(tmp_val, &end_ptr);
                
                /* Check for various possible errors */
                if ((errno == ERANGE && (tmp_res == HUGE_VAL || tmp_res == -HUGE_VAL))
                    || (errno != 0 && tmp_res == 0))
                    {
                    UTL_ErrorValueList  value_list;
                    value_list.push_back (UTL_ErrorValueInfo("FloatS3D: [ ][ ][index1]", IntS(iloop)));
                    value_list.push_back (UTL_ErrorValueInfo("          [ ][index2][ ]", IntS(iloop2)));
                    value_list.push_back (UTL_ErrorValueInfo("          [index3][ ][ ]", IntS(iloop3)));
                    value_list.push_back (UTL_ErrorValueInfo("Value", Value[iloop3][iloop2][iloop]));
                    UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of range", 
                                     UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
                    }
                result[iloop3][iloop2][iloop] = tmp_res;
                }
            }
        }
    return result;
    }
#endif


FloatM UTL_CONV::StringToFloat (const StringM& Value)
    {
    UTL_TRACE_BIFS_MSITE();
    
    FloatM result;
    const char *tmp_val;
    char *end_ptr;
    double tmp_res;
    
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        tmp_val =   Value[*si1];
        errno = 0;  /* To distinguish error from legit val of 0 */
        
        tmp_res = strtod(tmp_val, &end_ptr);
        
        /* Check for various possible errors */
        if ((errno == ERANGE && (tmp_res == HUGE_VAL || tmp_res == -HUGE_VAL))
            || (errno != 0 && tmp_res == 0))
            {
            UTL_ErrorValueList  value_list;
            value_list.push_back (UTL_ErrorValueInfo("FloatM: Value", Value[*si1]));
            UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of range", 
                             UTL_VOID, *si1, value_list, __FILE__, __LINE__);
            }
        result[*si1] = tmp_res;
        }
    return result;
    }


//
// Single site String to Float
//
void string_to_float_ss1d (UTL_MT_StackS& stack)
    {
    double *result_from, *result_to;
    const char *tmp_val;
    char *end_ptr;
    double tmp_res;
    int  iloop;
    
    const StringS1D &Value = stack.PopConstStringS1D();
    stack.PopFloat (result_from, result_to); 
    
    for (iloop = 0; result_from < result_to; iloop++)
        {
        tmp_val = Value[iloop];
        errno = 0;  /* To distinguish error from legit val of 0 */
        
        tmp_res = strtod(tmp_val, &end_ptr);
        
        /* Check for various possible errors */
        if ((errno == ERANGE && (tmp_res == HUGE_VAL || tmp_res == -HUGE_VAL))
            || (errno != 0 && tmp_res == 0))
            {
            UTL_ErrorValueList  value_list;
            value_list.push_back (UTL_ErrorValueInfo("FloatM1D: [index]", IntS(iloop)));
            value_list.push_back (UTL_ErrorValueInfo("Value", Value[iloop]));
            UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of range", 
                             UTL_VOID, stack.GetSite(), value_list, __FILE__, __LINE__);
            }
        *result_from++ = tmp_res;
        }
    }

FloatM1D UTL_CONV::StringToFloat (const StringM1D& Value)
    {
    UTL_TRACE_BIFS_MSITE();
    
    int asize = Value.GetSize();
    FloatM1D result(asize);

    UTL_MT_Stack stack;
    stack.Push(Value);
    stack.Push(result);
    UTL_MT_Execute(string_to_float_ss1d, stack);

    return result;
    }


//
// Single site String to Float
//
void string_to_float_ss2d (UTL_MT_StackS& stack)
    {
    const char *tmp_val;
    char *end_ptr;
    double tmp_res;
    int  iloop, iloop2;
    
    const StringS2D &Value = stack.PopConstStringS2D();
    FloatS2D &result = stack.PopFloatS2D();
    int asize = Value.GetSize(1);
    int asize2 = Value.GetSize(2);
    
    for (iloop = 0; iloop < asize; iloop++)
        {
        for (iloop2 = 0; iloop2 < asize2; iloop2++)
            {
            tmp_val = Value[iloop2][iloop];
            errno = 0;  /* To distinguish error from legit val of 0 */
            
            tmp_res = strtod(tmp_val, &end_ptr);
            
            /* Check for various possible errors */
            if ((errno == ERANGE && (tmp_res == HUGE_VAL || tmp_res == -HUGE_VAL))
                || (errno != 0 && tmp_res == 0))
                {
                UTL_ErrorValueList  value_list;
                value_list.push_back (UTL_ErrorValueInfo("FloatM2D: [ ][index1]", IntS(iloop)));
                value_list.push_back (UTL_ErrorValueInfo("          [index2][ ]", IntS(iloop2)));
                value_list.push_back (UTL_ErrorValueInfo("Value", Value[iloop2][iloop]));
                UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of range", 
                                 UTL_VOID, stack.GetSite(), value_list, __FILE__, __LINE__);
                }
            result[iloop2][iloop] = tmp_res;
            }
        }
    }

FloatM2D UTL_CONV::StringToFloat (const StringM2D& Value)
    {
    UTL_TRACE_BIFS_MSITE();
    
    int asize = Value.GetSize(1);
    int asize2 = Value.GetSize(2);
    FloatM2D result(asize2, asize);

    UTL_MT_Stack stack;
    stack.Push(Value);
    stack.Push(result);
    UTL_MT_Execute(string_to_float_ss2d, stack);

    return result;
    }


#ifdef ENABLE_3D
//
// Single site String to Float
//
void string_to_float_ss3d (UTL_MT_StackS& stack)
    {
    const char *tmp_val;
    char *end_ptr;
    double tmp_res;
    int  iloop, iloop2, iloop3;
    
    const StringS3D &Value = stack.PopConstStringS3D();
    FloatS3D &result = stack.PopFloatS3D();
    int asize = Value.GetSize(1);
    int asize2 = Value.GetSize(2);
    int asize3 = Value.GetSize(3);
    
    for (iloop = 0; iloop < asize; iloop++)
        {
        for (iloop2 = 0; iloop2 < asize2; iloop2++)
            {
            for (iloop3 = 0; iloop3 < asize3; iloop3++)
                {
                tmp_val = Value[iloop3][iloop2][iloop];
                errno = 0;  /* To distinguish error from legit val of 0 */
                
                tmp_res = strtod(tmp_val, &end_ptr);
                
                /* Check for various possible errors */
                if ((errno == ERANGE && (tmp_res == HUGE_VAL || tmp_res == -HUGE_VAL))
                    || (errno != 0 && tmp_res == 0))
                    {
                    UTL_ErrorValueList  value_list;
                    value_list.push_back (UTL_ErrorValueInfo("FloatM3D: [ ][ ][index1]", IntS(iloop)));
                    value_list.push_back (UTL_ErrorValueInfo("          [ ][index2][ ]", IntS(iloop2)));
                    value_list.push_back (UTL_ErrorValueInfo("          [index3][ ][ ]", IntS(iloop3)));
                    value_list.push_back (UTL_ErrorValueInfo("Value", Value[iloop3][iloop2][iloop]));
                    UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of range", 
                                     UTL_VOID, stack.GetSite(), value_list, __FILE__, __LINE__);
                    }
                result[iloop3][iloop2][iloop] = tmp_res;
                }
            }
        }
    }

FloatM3D  UTL_CONV::StringToFloat (const StringM3D& Value)
    {
    UTL_TRACE_BIFS_MSITE();
    
    int asize = Value.GetSize(1);
    int asize2 = Value.GetSize(2);
    int asize3 = Value.GetSize(3);
    FloatM3D result(asize3, asize2, asize);

    UTL_MT_Stack stack;
    stack.Push(Value);
    stack.Push(result);
    UTL_MT_Execute(string_to_float_ss3d, stack);

    return result;
    }
#endif


//##############################################################################
//##########  IntToString             ##########################################
//##############################################################################

static StringS intToString (int value)
{
    char result[STR_SIZE];
    snprintf (result, STR_SIZE, "%d", value);
    return result;
}

    
StringS UTL_CONV::IntToString (int Value)
{
	UTL_TRACE_BIFS_SSITE();

    return intToString(Value);
}


StringS UTL_CONV::IntToString (const IntS& Value)
{
	UTL_TRACE_BIFS_SSITE();

    return intToString(Value);
}


StringS1D UTL_CONV::IntToString (const IntS1D& Value)
    {
    UTL_TRACE_BIFS_SSITE();
    
    int asize = Value.GetSize();
    StringS1D result(asize);
    
    for (int iloop = 0; iloop <asize; iloop++)
        {
        result[iloop] = intToString(Value[iloop]);
        }
    return result;
    }


StringS2D UTL_CONV::IntToString (const IntS2D& Value)
    {
    UTL_TRACE_BIFS_SSITE();
    
    int asize = Value.GetSize(1);
    int asize2 = Value.GetSize(2);
    StringS2D result(asize2, asize);
 
    for (int iloop2 = 0; iloop2 < asize2; iloop2++)
        {
        for (int iloop = 0; iloop < asize; iloop++)
            {
            result[iloop2][iloop] = intToString(Value[iloop2][iloop]);
            }
        }
    return result;
    }


#ifdef ENABLE_3D
StringS3D UTL_CONV::IntToString (const IntS3D& Value)
    {
    UTL_TRACE_BIFS_SSITE();
    
    int asize = Value.GetSize(1);
    int asize2 = Value.GetSize(2);
    int asize3 = Value.GetSize(3);
    StringS3D result(asize3, asize2, asize);

    for (int iloop3 = 0; iloop3 < asize3; iloop3++)
        {
        for (int iloop2 = 0; iloop2 < asize2; iloop2++)
            {
            for (int iloop = 0; iloop < asize; iloop++)
                {
                result[iloop3][iloop2][iloop] = intToString(Value[iloop3][iloop2][iloop]);
                }
            }
        }
    return result;
    }
#endif


StringM UTL_CONV::IntToString (const IntM& Value)
    {
    UTL_TRACE_BIFS_MSITE();
    
    StringM result;
    
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        result[*si1] = intToString(Value[*si1]);
        }
    return result;
    }


//
// Single site Int to String
//
void int_to_string_ss1d (UTL_MT_StackS& stack)
    {
    const int *array_from, *array_to;
    int tmp_val;
    int  iloop;
    stack.PopConstInt(array_from, array_to); 
    StringS1D &result = stack.PopStringS1D();
    
    for (iloop = 0; array_from < array_to; iloop++)
        {
        tmp_val = *array_from++;
        result[iloop] = intToString(tmp_val);
        }
    }

StringM1D UTL_CONV::IntToString (const IntM1D& Value)
    {
    UTL_TRACE_BIFS_MSITE();
    
    int asize = Value.GetSize();
    StringM1D result(asize);

    UTL_MT_Stack stack;
    stack.Push(Value);
    stack.Push(result);
    UTL_MT_Execute(int_to_string_ss1d, stack);

    return result;
    }


//
// Single site Int to String
//
void int_to_string_ss2d (UTL_MT_StackS& stack)
    {
    int  iloop, iloop2;
    const IntS2D &Array = stack.PopConstIntS2D();
    StringS2D &result = stack.PopStringS2D();
    int asize = result.GetSize(1);
    int asize2 = result.GetSize(2);
    
    for (iloop = 0; iloop < asize; iloop++)
        {
        for (iloop2 = 0; iloop2 < asize2; iloop2++)
            {
            result[iloop2][iloop] = intToString(Array[iloop2][iloop]);
            }
        }
    }

StringM2D UTL_CONV::IntToString (const IntM2D& Value)
    {
    UTL_TRACE_BIFS_MSITE();
    
    int asize = Value.GetSize(1);
    int asize2 = Value.GetSize(2);
    StringM2D result(asize2, asize);

    UTL_MT_Stack stack;
    stack.Push(Value);
    stack.Push(result);
    UTL_MT_Execute(int_to_string_ss2d, stack);

    return result;
    }


#ifdef ENABLE_3D
//
// Single site Int to String
//
void int_to_string_ss3d (UTL_MT_StackS& stack)
    {
    int  iloop, iloop2, iloop3;
    const IntS3D &Array = stack.PopConstIntS3d();
    StringS3D &result = stack.PopStringS3D();
    int asize = result.GetSize(1);
    int asize2 = result.GetSize(2);
    int asize3 = result.GetSize(3);
    
    for (iloop = 0; iloop < asize; iloop++)
        {
        for (iloop2 = 0; iloop2 < asize2; iloop2++)
            {
            for (iloop3 = 0; iloop3 < asize3; iloop3++)
                {
                result[iloop3][iloop2][iloop] = intToString(Array[iloop3][iloop2][iloop]);
                }
            }
        }
    }

StringM3D UTL_CONV::IntToString (const IntM3D& Value)
    {
    UTL_TRACE_BIFS_MSITE();
    
    int asize = Value.GetSize(1);
    int asize2 = Value.GetSize(2);
    int asize3 = Value.GetSize(3);
    StringM3D result(asize3, asize2, asize);

    UTL_MT_Stack stack;
    stack.Push(Value);
    stack.Push(result);
    UTL_MT_Execute(int_to_string_ss3d, stack);

    return result;
    }
#endif


//##############################################################################
//##########  StringToInt             ##########################################
//##############################################################################

IntS UTL_CONV::StringToInt(const StringS& Value)
    {
    UTL_TRACE_BIFS_SSITE();
    
    IntS result;
    char    *end_ptr;
    int  tmp_res;

    errno = 0;  /* To distinguish error from legit val of 0 */

    long tmp_long = strtol(Value, &end_ptr, 10);
    if (tmp_long >= INT_MAX)
        tmp_res = INT_MAX;
    else if (tmp_long <= INT_MIN)
        tmp_res = INT_MIN;
    else
        tmp_res = tmp_long;

    /* Check for various possible errors */
    if ((errno == ERANGE || (tmp_long > INT_MAX || tmp_long < INT_MIN))
            || (errno != 0 && tmp_res == 0))
        {
        UTL_ErrorValueList  value_list;
        value_list.push_back (UTL_ErrorValueInfo("IntS: Value", Value));
        UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of range", 
                         UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
        }
    result = tmp_res;
    return result;
    }


IntS1D UTL_CONV::StringToInt(const StringS1D& Value)
    {
    UTL_TRACE_BIFS_SSITE();
    
    int asize = Value.GetSize();
    IntS1D result(asize);
    int  tmp_res;
    const char *tmp_val;
    char *end_ptr;
    
    for (int iloop = 0; iloop <asize; iloop++)
        {
        tmp_val =   Value[iloop];
        errno = 0;  /* To distinguish error from legit val of 0 */
        
        long tmp_long = strtol(tmp_val, &end_ptr, 10);
        if (tmp_long >= INT_MAX)
            tmp_res = INT_MAX;
        else if (tmp_long <= INT_MIN)
            tmp_res = INT_MIN;
        else
            tmp_res = tmp_long;

        /* Check for various possible errors */
        if ((errno == ERANGE || (tmp_long > INT_MAX || tmp_long < INT_MIN))
            || (errno != 0 && tmp_res == 0))
            {
            UTL_ErrorValueList  value_list;
            value_list.push_back (UTL_ErrorValueInfo("IntS1D: [index]", IntS(iloop)));
            value_list.push_back (UTL_ErrorValueInfo("Value", Value[iloop]));
            UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of range", 
                             UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
            }
        result[iloop] = tmp_res;
        }
    return result;
    }


IntS2D UTL_CONV::StringToInt(const StringS2D& Value)
    {
    UTL_TRACE_BIFS_SSITE();
    
    int asize = Value.GetSize(1);
    int asize2 = Value.GetSize(2);
    IntS2D result(asize2, asize);
    int  tmp_res;
    const char *tmp_val;
    char *end_ptr;
    
    for (int iloop2 = 0; iloop2 < asize2; iloop2++)
        {
        for (int iloop = 0; iloop <asize; iloop++)
            {
            tmp_val =   Value[iloop2][iloop];
            errno = 0;  /* To distinguish error from legit val of 0 */
            
            long tmp_long = strtol(tmp_val, &end_ptr, 10);
            if (tmp_long >= INT_MAX)
                tmp_res = INT_MAX;
            else if (tmp_long <= INT_MIN)
                tmp_res = INT_MIN;
            else
                tmp_res = tmp_long;
            
            /* Check for various possible errors */
            if ((errno == ERANGE || (tmp_long > INT_MAX || tmp_long < INT_MIN))
                || (errno != 0 && tmp_res == 0))
                {
                UTL_ErrorValueList  value_list;
                value_list.push_back (UTL_ErrorValueInfo("IntS2D: [ ][index1]", IntS(iloop)));
                value_list.push_back (UTL_ErrorValueInfo("        [index2][ ]", IntS(iloop2)));
                value_list.push_back (UTL_ErrorValueInfo("Value", Value[iloop2][iloop]));
                UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of range", 
                                 UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
                }
            result[iloop2][iloop] = tmp_res;
            }
        }
    return result;
    }


#ifdef ENABLE_3D
IntS3D UTL_CONV::StringToInt(const StringS3D& Value)
    {
    UTL_TRACE_BIFS_SSITE();
    
    int asize = Value.GetSize(1);
    int asize2 = Value.GetSize(2);
    int asize3 = Value.GetSize(3);
    IntS3D result(asize3, asize2, asize);
    int  tmp_res;
    const char *tmp_val;
    char *end_ptr;
    
    for (int iloop3 = 0; iloop3 < asize3; iloop3++)
        {
        for (int iloop2 = 0; iloop2 < asize2; iloop2++)
            {
            for (int iloop = 0; iloop <asize; iloop++)
                {
                tmp_val =   Value[iloop3][iloop2][iloop];
                errno = 0;  /* To distinguish error from legit val of 0 */
                
                long tmp_long = strtol(tmp_val, &end_ptr, 10);
                if (tmp_long >= INT_MAX)
                    tmp_res = INT_MAX;
                else if (tmp_long <= INT_MIN)
                    tmp_res = INT_MIN;
                else
                    tmp_res = tmp_long;
                
                /* Check for various possible errors */
                if ((errno == ERANGE || (tmp_long > INT_MAX || tmp_long < INT_MIN))
                    || (errno != 0 && tmp_res == 0))
                    {
                    UTL_ErrorValueList  value_list;
                    value_list.push_back (UTL_ErrorValueInfo("IntS3D: [ ][ ][index1]", IntS(iloop)));
                    value_list.push_back (UTL_ErrorValueInfo("        [ ][index2][ ]", IntS(iloop2)));
                    value_list.push_back (UTL_ErrorValueInfo("        [index3][ ][ ]", IntS(iloop3)));
                    value_list.push_back (UTL_ErrorValueInfo("Value", Value[iloop3][iloop2][iloop]));
                    UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of range", 
                                     UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
                    }
                result[iloop3][iloop2][iloop] = tmp_res;
                }
            }
        }
    return result;
    }
#endif


IntM UTL_CONV::StringToInt(const StringM& Value)
    {
    UTL_TRACE_BIFS_MSITE();
    
    IntM result;
    const char *tmp_val;
    char *end_ptr;
    int tmp_res;
    
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        tmp_val =   Value[*si1];
        errno = 0;  /* To distinguish error from legit val of 0 */
        
        long tmp_long = strtol(tmp_val, &end_ptr, 10);
        if (tmp_long >= INT_MAX)
            tmp_res = INT_MAX;
        else if (tmp_long <= INT_MIN)
            tmp_res = INT_MIN;
        else
            tmp_res = tmp_long;
        
        /* Check for various possible errors */
        if ((errno == ERANGE || (tmp_long > INT_MAX || tmp_long < INT_MIN))
            || (errno != 0 && tmp_res == 0))
            {
            UTL_ErrorValueList  value_list;
            value_list.push_back (UTL_ErrorValueInfo("IntM: Value", Value[*si1]));
            UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of range", 
                             UTL_VOID, *si1, value_list, __FILE__, __LINE__);
            }
        result[*si1] = tmp_res;
        }
    return result;
    }


//
// Single site String to Int
//
void string_to_int_ss1d (UTL_MT_StackS& stack)
    {
    int *result_from, *result_to;
    const char *tmp_val;
    char *end_ptr;
    int tmp_res;
    int  iloop;
    
    const StringS1D &Value = stack.PopConstStringS1D();
    stack.PopInt(result_from, result_to); 
    
    for (iloop = 0; result_from < result_to; iloop++)
        {
        tmp_val = Value[iloop];
        errno = 0;  /* To distinguish error from legit val of 0 */
        
        long tmp_long = strtol(tmp_val, &end_ptr, 10);
        if (tmp_long >= INT_MAX)
            tmp_res = INT_MAX;
        else if (tmp_long <= INT_MIN)
            tmp_res = INT_MIN;
        else
            tmp_res = tmp_long;
        
        /* Check for various possible errors */
        if ((errno == ERANGE || (tmp_long > INT_MAX || tmp_long < INT_MIN))
            || (errno != 0 && tmp_res == 0))
            {
            UTL_ErrorValueList  value_list;
            value_list.push_back (UTL_ErrorValueInfo("IntM1D: [index]", IntS(iloop)));
            value_list.push_back (UTL_ErrorValueInfo("Value", Value[iloop]));
            UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of range", 
                             UTL_VOID, stack.GetSite(), value_list, __FILE__, __LINE__);
            }
        *result_from++ = tmp_res;
        }
    }

IntM1D UTL_CONV::StringToInt(const StringM1D& Value)
    {
    UTL_TRACE_BIFS_MSITE();
    
    int asize = Value.GetSize();
    IntM1D result(asize);

    UTL_MT_Stack stack;
    stack.Push(Value);
    stack.Push(result);
    UTL_MT_Execute(string_to_int_ss1d, stack);

    return result;
    }


//
// Single site String to Int
//
void string_to_int_ss2d (UTL_MT_StackS& stack)
    {
    const char *tmp_val;
    char *end_ptr;
    int tmp_res;
    int  iloop, iloop2;
    
    const StringS2D &Value = stack.PopConstStringS2D();
    IntS2D &result = stack.PopIntS2D();
    int asize = Value.GetSize(1);
    int asize2 = Value.GetSize(2);
    
    for (iloop = 0; iloop < asize; iloop++)
        {
        for (iloop2 = 0; iloop2 < asize2; iloop2++)
            {
            tmp_val = Value[iloop2][iloop];
            errno = 0;  /* To distinguish error from legit val of 0 */
            
            long tmp_long = strtol(tmp_val, &end_ptr, 10);
            if (tmp_long >= INT_MAX)
                tmp_res = INT_MAX;
            else if (tmp_long <= INT_MIN)
                tmp_res = INT_MIN;
            else
                tmp_res = tmp_long;
            
            /* Check for various possible errors */
            if ((errno == ERANGE || (tmp_long > INT_MAX || tmp_long < INT_MIN))
                || (errno != 0 && tmp_res == 0))
                {
                UTL_ErrorValueList  value_list;
                value_list.push_back (UTL_ErrorValueInfo("IntM2D: [ ][index1]", IntS(iloop)));
                value_list.push_back (UTL_ErrorValueInfo("        [index2][ ]", IntS(iloop2)));
                value_list.push_back (UTL_ErrorValueInfo("Value", Value[iloop2][iloop]));
                UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of range", 
                                 UTL_VOID, stack.GetSite(), value_list, __FILE__, __LINE__);
                }
            result[iloop2][iloop] = tmp_res;
            }
        }
    }

IntM2D UTL_CONV::StringToInt(const StringM2D& Value)
    {
    UTL_TRACE_BIFS_MSITE();
    
    int asize = Value.GetSize(1);
    int asize2 = Value.GetSize(2);
    IntM2D result(asize2, asize);

    UTL_MT_Stack stack;
    stack.Push(Value);
    stack.Push(result);
    UTL_MT_Execute(string_to_int_ss2d, stack);

    return result;
    }


#ifdef ENABLE_3D
//
// Single site String to Int
//
void string_to_int_ss3d (UTL_MT_StackS& stack)
    {
    const char *tmp_val;
    char *end_ptr;
    int tmp_res;
    int  iloop, iloop2, iloop3;
    
    const StringS3D &Value = stack.PopConstStringS3D();
    IntS3D &result = stack.PopIntS3D();
    int asize = Value.GetSize(1);
    int asize2 = Value.GetSize(2);
    int asize3 = Value.GetSize(3);
    
    for (iloop = 0; iloop < asize; iloop++)
        {
        for (iloop2 = 0; iloop2 < asize2; iloop2++)
            {
            for (iloop3 = 0; iloop3 < asize3; iloop3++)
                {
                tmp_val = Value[iloop3][iloop2][iloop];
                errno = 0;  /* To distinguish error from legit val of 0 */
                
                long tmp_long = strtol(tmp_val, &end_ptr, 10);
                if (tmp_long >= INT_MAX)
                    tmp_res = INT_MAX;
                else if (tmp_long <= INT_MIN)
                    tmp_res = INT_MIN;
                else
                    tmp_res = tmp_long;
                
                /* Check for various possible errors */
                if ((errno == ERANGE || (tmp_long > INT_MAX || tmp_long < INT_MIN))
                    || (errno != 0 && tmp_res == 0))
                    {
                    UTL_ErrorValueList  value_list;
                    value_list.push_back (UTL_ErrorValueInfo("IntM3D: [ ][ ][index1]", IntS(iloop)));
                    value_list.push_back (UTL_ErrorValueInfo("        [ ][index2][ ]", IntS(iloop2)));
                    value_list.push_back (UTL_ErrorValueInfo("        [index3][ ][ ]", IntS(iloop3)));
                    value_list.push_back (UTL_ErrorValueInfo("Value", Value[iloop3][iloop2][iloop]));
                    UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of range", 
                                     UTL_VOID, stack.GetSite(), value_list, __FILE__, __LINE__);
                    }
                result[iloop3][iloop2][iloop] = tmp_res;
                }
            }
        }
    }

IntM3D UTL_CONV::StringToInt(const StringM3D& Value)
    {
    UTL_TRACE_BIFS_MSITE();
    
    int asize = Value.GetSize(1);
    int asize2 = Value.GetSize(2);
    int asize3 = Value.GetSize(3);
    IntM3D result(asize3, asize2, asize);

    UTL_MT_Stack stack;
    stack.Push(Value);
    stack.Push(result);
    UTL_MT_Execute(string_to_int_ss3d, stack);

    return result;
    }
#endif


//##############################################################################
//##########  UnsignedToString             #####################################
//##############################################################################

static StringS unsignedToString (unsigned value)
{
    char result[STR_SIZE];
	snprintf (result, STR_SIZE, "%u", value);
	return result;
}


StringS UTL_CONV::UnsignedToString (unsigned int Value)
{
	UTL_TRACE_BIFS_SSITE();

    return unsignedToString(Value);
}


StringS UTL_CONV::UnsignedToString (const UnsignedS& Value)
    {
    UTL_TRACE_BIFS_SSITE();

    return unsignedToString(Value);
    }


StringS1D UTL_CONV::UnsignedToString (const UnsignedS1D& Value)
    {
    UTL_TRACE_BIFS_SSITE();
    
    int asize = Value.GetSize();
    StringS1D result(asize);
    
    for (int iloop = 0; iloop <asize; iloop++)
        {
        result[iloop] = unsignedToString(Value[iloop]);
        }
    return result;
    }


StringS2D UTL_CONV::UnsignedToString (const UnsignedS2D& Value)
    {
    UTL_TRACE_BIFS_SSITE();
    
    int asize = Value.GetSize(1);
    int asize2 = Value.GetSize(2);
    StringS2D result(asize2, asize);

    for (int iloop2 = 0; iloop2 < asize2; iloop2++)
        {
        for (int iloop = 0; iloop < asize; iloop++)
            {
            result[iloop2][iloop] = unsignedToString(Value[iloop2][iloop]);
            }
        }
    return result;
    }


#ifdef ENABLE_3D
StringS3D UTL_CONV::UnsignedToString (const UnsignedS3D& Value)
    {
    UTL_TRACE_BIFS_SSITE();
    
    int asize = Value.GetSize(1);
    int asize2 = Value.GetSize(2);
    int asize3 = Value.GetSize(3);
    StringS3D result(asize3, asize2, asize);

    for (int iloop3 = 0; iloop3 < asize3; iloop3++)
        {
        for (int iloop2 = 0; iloop2 < asize2; iloop2++)
            {
            for (int iloop = 0; iloop < asize; iloop++)
                {
                result[iloop3][iloop2][iloop] = unsignedToString(Value[iloop3][iloop2][iloop]);
                }
            }
        }
    return result;
    }
#endif


StringM UTL_CONV::UnsignedToString (const UnsignedM& Value)
    {
    UTL_TRACE_BIFS_MSITE();
    
    StringM result;
    
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        result[*si1] = unsignedToString(Value[*si1]);
        }
    return result;
    }


//
// Single site Unsigned to String
//
void unsigned_to_string_ss1d (UTL_MT_StackS& stack)
    {
    const unsigned *array_from, *array_to;
    unsigned tmp_val;
    int  iloop;
    stack.PopConstUnsigned(array_from, array_to); 
    StringS1D &result = stack.PopStringS1D();
    
    for (iloop = 0; array_from < array_to; iloop++)
        {
        tmp_val = *array_from++;
        result[iloop] = unsignedToString(tmp_val);
        }
    }

StringM1D UTL_CONV::UnsignedToString (const UnsignedM1D& Value)
    {
    UTL_TRACE_BIFS_MSITE();
    
    int asize = Value.GetSize();
    StringM1D result(asize);

    UTL_MT_Stack stack;
    stack.Push(Value);
    stack.Push(result);
    UTL_MT_Execute(unsigned_to_string_ss1d, stack);

    return result;
    }


//
// Single site Unsigned to String
//
void unsigned_to_string_ss2d (UTL_MT_StackS& stack)
    {
    int  iloop, iloop2;
    const UnsignedS2D &Array = stack.PopConstUnsignedS2D();
    StringS2D &result = stack.PopStringS2D();
    int asize = result.GetSize(1);
    int asize2 = result.GetSize(2);
    
    for (iloop = 0; iloop < asize; iloop++)
        {
        for (iloop2 = 0; iloop2 < asize2; iloop2++)
            {
            result[iloop2][iloop] = unsignedToString(Array[iloop2][iloop]);
            }
        }
    }

StringM2D UTL_CONV::UnsignedToString (const UnsignedM2D& Value)
    {
    UTL_TRACE_BIFS_MSITE();
    
    int asize = Value.GetSize(1);
    int asize2 = Value.GetSize(2);
    StringM2D result(asize2, asize);

    UTL_MT_Stack stack;
    stack.Push(Value);
    stack.Push(result);
    UTL_MT_Execute(unsigned_to_string_ss2d, stack);

    return result;
    }


#ifdef ENABLE_3D
//
// Single site Unsigned to String
//
void unsigned_to_string_ss3d (UTL_MT_StackS& stack)
    {
    int  iloop, iloop2, iloop3;
    const UnsignedS3D &Array = stack.PopConstUnsignedS3D();
    StringS3D &result = stack.PopStringS3D();
    int asize = result.GetSize(1);
    int asize2 = result.GetSize(2);
    int asize3 = result.GetSize(3);
    
    for (iloop = 0; iloop < asize; iloop++)
        {
        for (iloop2 = 0; iloop2 < asize2; iloop2++)
            {
            for (iloop3 = 0; iloop3 < asize3; iloop3++)
                {
                result[iloop3][iloop2][iloop] = unsignedToString(Array[iloop3][iloop2][iloop]);
                }
            }
        }
    }

StringM3D UTL_CONV::UnsignedToString (const UnsignedM3D& Value)
    {
    UTL_TRACE_BIFS_MSITE();
    
    int asize = Value.GetSize(1);
    int asize2 = Value.GetSize(2);
    int asize3 = Value.GetSize(3);
    StringM3D result(asize3, asize2, asize);

    UTL_MT_Stack stack;
    stack.Push(Value);
    stack.Push(result);
    UTL_MT_Execute(unsigned_to_string_ss3d, stack);

    return result;
    }
#endif


//##############################################################################
//##########  StringToUnsigned             #####################################
//##############################################################################

UnsignedS UTL_CONV::StringToUnsigned(const StringS& Value)
    {
    UTL_TRACE_BIFS_SSITE();
    
    UnsignedS result;
    char    *end_ptr;
    unsigned  tmp_res;

    errno = 0;  /* To distinguish error from legit val of 0 */

    unsigned long tmp_long = strtoul(Value, &end_ptr, 10);
    if (tmp_long >= UINT_MAX)
        tmp_res = UINT_MAX;
    else
        tmp_res = tmp_long;

    /* Check for various possible errors */
    if ((errno == ERANGE || tmp_long > UINT_MAX)
            || (errno != 0 && tmp_res == 0))
        {
        UTL_ErrorValueList  value_list;
        value_list.push_back (UTL_ErrorValueInfo("UnsignedS: Value", Value));
        UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of range", 
                         UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
        }
    result = tmp_res;
    return result;
    }


UnsignedS1D UTL_CONV::StringToUnsigned(const StringS1D& Value)
    {
    UTL_TRACE_BIFS_SSITE();
    
    int asize = Value.GetSize();
    UnsignedS1D result(asize);
    unsigned  tmp_res;
    const char *tmp_val;
    char *end_ptr;
    
    for (int iloop = 0; iloop <asize; iloop++)
        {
        tmp_val =   Value[iloop];
        errno = 0;  /* To distinguish error from legit val of 0 */
        
        unsigned long tmp_long = strtoul(tmp_val, &end_ptr, 10);
        if (tmp_long >= UINT_MAX)
            tmp_res = UINT_MAX;
        else
            tmp_res = tmp_long;

        /* Check for various possible errors */
        if ((errno == ERANGE || tmp_long > UINT_MAX)
            || (errno != 0 && tmp_res == 0))
            {
            UTL_ErrorValueList  value_list;
            value_list.push_back (UTL_ErrorValueInfo("UnsignedS1D: [index]", IntS(iloop)));
            value_list.push_back (UTL_ErrorValueInfo("Value", Value[iloop]));
            UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of range", 
                             UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
            }
        result[iloop] = tmp_res;
        }
    return result;
    }


UnsignedS2D UTL_CONV::StringToUnsigned(const StringS2D& Value)
    {
    UTL_TRACE_BIFS_SSITE();
    
    int asize = Value.GetSize(1);
    int asize2 = Value.GetSize(2);
    UnsignedS2D result(asize2, asize);
    unsigned  tmp_res;
    const char *tmp_val;
    char *end_ptr;
    
    for (int iloop2 = 0; iloop2 < asize2; iloop2++)
        {
        for (int iloop = 0; iloop <asize; iloop++)
            {
            tmp_val =   Value[iloop2][iloop];
            errno = 0;  /* To distinguish error from legit val of 0 */
            
            unsigned long tmp_long = strtoul(tmp_val, &end_ptr, 10);
            if (tmp_long >= UINT_MAX)
                tmp_res = UINT_MAX;
            else
                tmp_res = tmp_long;
            
            /* Check for various possible errors */
            if ((errno == ERANGE || tmp_long > UINT_MAX)
                || (errno != 0 && tmp_res == 0))
                {
                UTL_ErrorValueList  value_list;
                value_list.push_back (UTL_ErrorValueInfo("UnsignedS2D: [ ][index1]", IntS(iloop)));
                value_list.push_back (UTL_ErrorValueInfo("             [index2][ ]", IntS(iloop2)));
                value_list.push_back (UTL_ErrorValueInfo("Value", Value[iloop2][iloop]));
                UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of range", 
                                 UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
                }
            result[iloop2][iloop] = tmp_res;
            }
        }
    return result;
    }


#ifdef ENABLE_3D
UnsignedS3D UTL_CONV::StringToUnsigned(const StringS3D& Value)
    {
    UTL_TRACE_BIFS_SSITE();
    
    int asize = Value.GetSize(1);
    int asize2 = Value.GetSize(2);
    int asize3 = Value.GetSize(3);
    UnsignedS3D result(asize3, asize2, asize);
    unsigned  tmp_res;
    const char *tmp_val;
    char *end_ptr;
    
    for (int iloop3 = 0; iloop3 < asize3; iloop3++)
        {
        for (int iloop2 = 0; iloop2 < asize2; iloop2++)
            {
            for (int iloop = 0; iloop <asize; iloop++)
                {
                tmp_val =   Value[iloop3][iloop2][iloop];
                errno = 0;  /* To distinguish error from legit val of 0 */
                
                unsigned long tmp_long = strtoul(tmp_val, &end_ptr, 10);
                if (tmp_long >= UINT_MAX)
                    tmp_res = UINT_MAX;
                else
                    tmp_res = tmp_long;
                
                /* Check for various possible errors */
                if ((errno == ERANGE || tmp_long > UINT_MAX)
                    || (errno != 0 && tmp_res == 0))
                    {
                    UTL_ErrorValueList  value_list;
                    value_list.push_back (UTL_ErrorValueInfo("UnsignedS3D: [ ][ ][index1]", IntS(iloop)));
                    value_list.push_back (UTL_ErrorValueInfo("             [ ][index2][ ]", IntS(iloop2)));
                    value_list.push_back (UTL_ErrorValueInfo("             [index3][ ][ ]", IntS(iloop3)));
                    value_list.push_back (UTL_ErrorValueInfo("Value", Value[iloop3][iloop2][iloop]));
                    UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of range", 
                                     UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
                    }
                result[iloop3][iloop2][iloop] = tmp_res;
                }
            }
        }
    return result;
    }
#endif


UnsignedM UTL_CONV::StringToUnsigned(const StringM& Value)
    {
    UTL_TRACE_BIFS_MSITE();
    
    UnsignedM result;
    const char *tmp_val;
    char *end_ptr;
    unsigned tmp_res;
    
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        tmp_val =   Value[*si1];
        errno = 0;  /* To distinguish error from legit val of 0 */
        
        unsigned long tmp_long = strtoul(tmp_val, &end_ptr, 10);
        if (tmp_long >= UINT_MAX)
            tmp_res = UINT_MAX;
        else
            tmp_res = tmp_long;
        
        /* Check for various possible errors */
        if ((errno == ERANGE || tmp_long > UINT_MAX)
            || (errno != 0 && tmp_res == 0))
            {
            UTL_ErrorValueList  value_list;
            value_list.push_back (UTL_ErrorValueInfo("UnsignedM: Value", Value[*si1]));
            UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of range", 
                             UTL_VOID, *si1, value_list, __FILE__, __LINE__);
            }
        result[*si1] = tmp_res;
        }
    return result;
    }


//
// Single site String to Unsigned
//
void string_to_unsigned_ss1d (UTL_MT_StackS& stack)
    {
    unsigned *result_from, *result_to;
    const char *tmp_val;
    char *end_ptr;
    unsigned tmp_res;
    int  iloop;
    
    const StringS1D &Value = stack.PopConstStringS1D();
    stack.PopUnsigned(result_from, result_to); 
    
    for (iloop = 0; result_from < result_to; iloop++)
        {
        tmp_val = Value[iloop];
        errno = 0;  /* To distinguish error from legit val of 0 */
        
        unsigned long tmp_long = strtoul(tmp_val, &end_ptr, 10);
        if (tmp_long >= UINT_MAX)
            tmp_res = UINT_MAX;
        else
            tmp_res = tmp_long;
        
        /* Check for various possible errors */
        if ((errno == ERANGE || tmp_long > UINT_MAX)
            || (errno != 0 && tmp_res == 0))
            {
            UTL_ErrorValueList  value_list;
            value_list.push_back (UTL_ErrorValueInfo("UnsignedM1D: [index]", IntS(iloop)));
            value_list.push_back (UTL_ErrorValueInfo("Value", Value[iloop]));
            UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of range", 
                             UTL_VOID, stack.GetSite(), value_list, __FILE__, __LINE__);
            }
        *result_from++ = tmp_res;
        }
    }

UnsignedM1D UTL_CONV::StringToUnsigned(const StringM1D& Value)
    {
    UTL_TRACE_BIFS_MSITE();
    
    int asize = Value.GetSize();
    UnsignedM1D result(asize);

    UTL_MT_Stack stack;
    stack.Push(Value);
    stack.Push(result);
    UTL_MT_Execute(string_to_unsigned_ss1d, stack);

    return result;
    }


//
// Single site String to Unsigned
//
void string_to_unsigned_ss2d (UTL_MT_StackS& stack)
    {
    const char *tmp_val;
    char *end_ptr;
    unsigned tmp_res;
    int  iloop, iloop2;
    
    const StringS2D &Value = stack.PopConstStringS2D();
    UnsignedS2D &result = stack.PopUnsignedS2D();
    int asize = Value.GetSize(1);
    int asize2 = Value.GetSize(2);
    
    for (iloop = 0; iloop < asize; iloop++)
        {
        for (iloop2 = 0; iloop2 < asize2; iloop2++)
            {
            tmp_val = Value[iloop2][iloop];
            errno = 0;  /* To distinguish error from legit val of 0 */
            
            unsigned long tmp_long = strtoul(tmp_val, &end_ptr, 10);
            if (tmp_long >= UINT_MAX)
                tmp_res = UINT_MAX;
            else
                tmp_res = tmp_long;
            
            /* Check for various possible errors */
            if ((errno == ERANGE || tmp_long > UINT_MAX)
                || (errno != 0 && tmp_res == 0))
                {
                UTL_ErrorValueList  value_list;
                value_list.push_back (UTL_ErrorValueInfo("UnsignedM2D: [ ][index1]", IntS(iloop)));
                value_list.push_back (UTL_ErrorValueInfo("             [index2][ ]", IntS(iloop2)));
                value_list.push_back (UTL_ErrorValueInfo("Value", Value[iloop2][iloop]));
                UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of range", 
                                 UTL_VOID, stack.GetSite(), value_list, __FILE__, __LINE__);
                }
            result[iloop2][iloop] = tmp_res;
            }
        }
    }

UnsignedM2D UTL_CONV::StringToUnsigned(const StringM2D& Value)
    {
    UTL_TRACE_BIFS_MSITE();
    
    int asize = Value.GetSize();
    int asize2 = Value.GetSize(2);
    UnsignedM2D result(asize2, asize);

    UTL_MT_Stack stack;
    stack.Push(Value);
    stack.Push(result);
    UTL_MT_Execute(string_to_unsigned_ss2d, stack);

    return result;
    }


#ifdef ENABLE_3D
//
// Single site String to Unsigned
//
void string_to_unsigned_ss3d (UTL_MT_StackS& stack)
    {
    const char *tmp_val;
    char *end_ptr;
    unsigned tmp_res;
    int  iloop, iloop2, iloop3;
    
    const StringS3D &Value = stack.PopConstStringS2D();
    UnsignedS3D &result = stack.PopUnsignedS2D();
    int asize = Value.GetSize(1);
    int asize2 = Value.GetSize(2);
    int asize3 = Value.GetSize(3);
    
    for (iloop = 0; iloop < asize; iloop++)
        {
        for (iloop2 = 0; iloop2 < asize2; iloop2++)
            {
            for (iloop3 = 0; iloop3 < asize3; iloop3++)
                {
            tmp_val = Value[iloop3][iloop2][iloop];
            errno = 0;  /* To distinguish error from legit val of 0 */
            
            unsigned long tmp_long = strtoul(tmp_val, &end_ptr, 10);
            if (tmp_long >= UINT_MAX)
                tmp_res = UINT_MAX;
            else
                tmp_res = tmp_long;
            
            /* Check for various possible errors */
            	if ((errno == ERANGE || tmp_long > UINT_MAX)
                || (errno != 0 && tmp_res == 0))
                {
                UTL_ErrorValueList  value_list;
            		value_list.push_back (UTL_ErrorValueInfo("UnsignedM3D: [ ][ ][index1]", IntS(iloop)));
            		value_list.push_back (UTL_ErrorValueInfo("             [ ][index2][ ]", IntS(iloop2)));
            		value_list.push_back (UTL_ErrorValueInfo("             [index3][ ][ ]", IntS(iloop3)));
            		value_list.push_back (UTL_ErrorValueInfo("Value", Value[iloop3][iloop2][iloop]));
            		UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of range",
                                     UTL_VOID, stack.GetSite(), value_list, __FILE__, __LINE__);
					}
            	result[iloop3][iloop2][iloop] = tmp_res;
                }
            }
        }
    }

UnsignedM3D UTL_CONV::StringToUnsigned(const StringM3D& Value)
    {
    UTL_TRACE_BIFS_MSITE();
    
    int asize = Value.GetSize();
    int asize2 = Value.GetSize(2);
    int asize3 = Value.GetSize(3);
    UnsignedM3D result(asize3, asize2, asize);

    UTL_MT_Stack stack;
    stack.Push(Value);
    stack.Push(result);
    UTL_MT_Execute(string_to_unsigned_ss3d, stack);

    return result;
    }
#endif


//##############################################################################
//##########  Fractional Int To Float    #######################################
//##############################################################################

//
// Check number of bits
//
static bool CheckValidBits(const UnsignedS &Bits)
	{
	if (Bits < FRACT_MIN_BITS || Bits > FRACT_DOUBLE_MAX_BITS)
		{
		UTL_ErrorValueList  value_list;
		value_list.push_back (UTL_ErrorValueInfo("Bits", Bits));
		value_list.push_back (UTL_ErrorValueInfo("Min constraint", FloatS(FRACT_MIN_BITS)));
		value_list.push_back (UTL_ErrorValueInfo("Max constraint", FloatS(FRACT_DOUBLE_MAX_BITS)));

		// Report the error:
		UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of range",
						 UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
		return false;
		}
	return true;
	}

FloatS UTL_CONV::FractionalToFloat (const IntS& Value, const UnsignedS& Bits)
    {
    return FractionalToFloat(Value, Bits, FloatS(1.0));
    }


FloatS1D UTL_CONV::FractionalToFloat (const IntS1D& Value, const UnsignedS& Bits)
    {
    return FractionalToFloat(Value, Bits, FloatS(1.0));
    }


FloatS2D UTL_CONV::FractionalToFloat (const IntS2D& Value, const UnsignedS& Bits)
    {
    return FractionalToFloat(Value, Bits, FloatS(1.0));
    }


#ifdef ENABLE_3D
FloatS3D UTL_CONV::FractionalToFloat (const IntS3D& Value, const UnsignedS& Bits)
    {
    return FractionalToFloat(Value, Bits, FloatS(1.0));
    }
#endif


FloatM UTL_CONV::FractionalToFloat (const IntM& Value, const UnsignedS& Bits)
    {
    return FractionalToFloat(Value, Bits, FloatS(1.0));
    }


FloatM1D UTL_CONV::FractionalToFloat (const IntM1D& Value, const UnsignedS& Bits)
    {
    return FractionalToFloat(Value, Bits, FloatS(1.0));
    }


FloatM2D UTL_CONV::FractionalToFloat (const IntM2D& Value, const UnsignedS& Bits)
    {
    return FractionalToFloat(Value, Bits, FloatS(1.0));
    }


#ifdef ENABLE_3D
FloatM3D UTL_CONV::FractionalToFloat (const IntM3D& Value, const UnsignedS& Bits)
    {
    return FractionalToFloat(Value, Bits, FloatS(1.0));
    }
#endif


//-----------------------------------------------------------------------------
//
// We need to be careful about full-scale when converting. Suppose we want to
// represent a number between +1.0 and -1.0 using 8 bits. So the positive
// integers need to go from 0x00 to 0x7f. This is, as expected, 128 numbers.
// But the biggest integer, 0x7f, is actually 127. So when we are doing the
// conversion math, we end up using the following calculation:
//
//     (1 << bits-1) ... this -1 is because one bit is used to contain the sign
//     (1 << bits-1) - 1 ... this -1 then gives us 127 instead of 128.
//
// Note, the calculation works for other bits sizes, not just 8 bits.
//
//-----------------------------------------------------------------------------

FloatS UTL_CONV::FractionalToFloat (const IntS& Value, const UnsignedS& Bits, const FloatS& ScaleFactor)
    {
    UTL_TRACE_BIFS_SSITE();      

    FloatS result = 0.0;
    double scale_factor;
    int tmp, sign_shift;

    if (CheckValidBits(Bits))
        {
        unsigned bits = Bits;

        /* calculate a bit shift */
        sign_shift = 8 * sizeof( int ) - bits;
        
        /* calculate a scale factor value */
        scale_factor = ScaleFactor / (double)((1U << (bits-1)) - 1);
        
        /* propagate bit sign into all high bits */
        tmp = Value;
        tmp = ( tmp << sign_shift ) >> sign_shift;
        
        /* multiply by a scale factor */
        result = (double)(scale_factor * ( (double)tmp ));
        }
    return result;
    }


//-----------------------------------------------------------------------------
//
// We need to be careful about full-scale when converting. Suppose we want to
// represent a number between +1.0 and -1.0 using 8 bits. So the positive
// integers need to go from 0x00 to 0x7f. This is, as expected, 128 numbers.
// But the biggest integer, 0x7f, is actually 127. So when we are doing the
// conversion math, we end up using the following calculation:
//
//     (1 << bits-1) ... this -1 is because one bit is used to contain the sign
//     (1 << bits-1) - 1 ... this -1 then gives us 127 instead of 128.
//
// Note, the calculation works for other bits sizes, not just 8 bits.
//
//-----------------------------------------------------------------------------

FloatS1D UTL_CONV::FractionalToFloat (const IntS1D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor)
    {
    UTL_TRACE_BIFS_SSITE();      

    FloatS1D result(Value.GetSize(), 0.0);
    double   scale_factor;
    int tmp, sign_shift;

    // Obtain pointers to the raw data:
    const int *value_from, *value_to;
    double    *result_from, *result_to;
    if (CheckValidBits(Bits))
        {
    if ((UTL_SV_Helpers::GetPointers(Value, value_from, value_to)) &&
        (UTL_SV_Helpers::GetPointers(result, result_from, result_to)))
            {
            unsigned bits = Bits;

            /* calculate a bit shift */
            sign_shift = 8 * sizeof( int ) - bits;
                
            /* calculate a scale factor value */
            scale_factor = ScaleFactor / (double)((1U << (bits-1)) - 1);
            
            for( ;value_from < value_to;  value_from++, result_from++ )
                {
                /* propagate bit sign into all high bits */
                tmp = ( *value_from << sign_shift ) >> sign_shift;
                
                /* multiply by a scale factor */
                *result_from = (double)(scale_factor * ( (double)tmp ));
                }
            }
        }
    return result;
    }


//-----------------------------------------------------------------------------
//
// We need to be careful about full-scale when converting. Suppose we want to
// represent a number between +1.0 and -1.0 using 8 bits. So the positive
// integers need to go from 0x00 to 0x7f. This is, as expected, 128 numbers.
// But the biggest integer, 0x7f, is actually 127. So when we are doing the
// conversion math, we end up using the following calculation:
//
//     (1 << bits-1) ... this -1 is because one bit is used to contain the sign
//     (1 << bits-1) - 1 ... this -1 then gives us 127 instead of 128.
//
// Note, the calculation works for other bits sizes, not just 8 bits.
//
//-----------------------------------------------------------------------------

FloatS2D UTL_CONV::FractionalToFloat (const IntS2D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor)
    {
    UTL_TRACE_BIFS_SSITE();      

    FloatS2D result(Value.GetSize(2), Value.GetSize(1));
    double   scale_factor;
    int tmp, sign_shift;

    // Obtain pointers to the raw data:
    const int *value_from, *value_to;
    double    *result_from, *result_to;
    if (CheckValidBits(Bits))
        {
    if ((UTL_SV_Helpers::GetPointers(Value, value_from, value_to)) &&
        (UTL_SV_Helpers::GetPointers(result, result_from, result_to)))
        {
            unsigned bits = Bits;

            /* calculate a bit shift */
            sign_shift = 8 * sizeof( int ) - bits;
                
            /* calculate a scale factor value */
            scale_factor = ScaleFactor / (double)((1U << (bits-1)) - 1);
            
            for( ;value_from < value_to;  value_from++, result_from++ )
                {
                /* propagate bit sign into all high bits */
                tmp = ( *value_from << sign_shift ) >> sign_shift;
                
                /* multiply by a scale factor */
                *result_from = (double)(scale_factor * ( (double)tmp ));
                }
            }
        }
    else
    	result = 0.0;
    return result;
    }


#ifdef ENABLE_3D
//-----------------------------------------------------------------------------
//
// We need to be careful about full-scale when converting. Suppose we want to
// represent a number between +1.0 and -1.0 using 8 bits. So the positive
// integers need to go from 0x00 to 0x7f. This is, as expected, 128 numbers.
// But the biggest integer, 0x7f, is actually 127. So when we are doing the
// conversion math, we end up using the following calculation:
//
//     (1 << bits-1) ... this -1 is because one bit is used to contain the sign
//     (1 << bits-1) - 1 ... this -1 then gives us 127 instead of 128.
//
// Note, the calculation works for other bits sizes, not just 8 bits.
//
//-----------------------------------------------------------------------------

FloatS3D UTL_CONV::FractionalToFloat (const IntS3D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor)
    {
    UTL_TRACE_BIFS_SSITE();      

    FloatS3D result(Value.GetSize(3),Value.GetSize(2), Value.GetSize(1));
    double   scale_factor;
    int tmp, sign_shift;

    // Obtain pointers to the raw data:
    const int *value_from, *value_to;
    double    *result_from, *result_to;
    if (CheckValidBits(Bits))
        {
    if ((UTL_SV_Helpers::GetPointers(Value, value_from, value_to)) &&
        (UTL_SV_Helpers::GetPointers(result, result_from, result_to)))
        {
            unsigned bits = Bits;

            /* calculate a bit shift */
            sign_shift = 8 * sizeof( int ) - bits;
                
            /* calculate a scale factor value */
            scale_factor = ScaleFactor / (double)((1U << (bits-1)) - 1);
            
            for( ;value_from < value_to;  value_from++, result_from++ )
                {
                /* propagate bit sign into all high bits */
                tmp = ( *value_from << sign_shift ) >> sign_shift;
                
                /* multiply by a scale factor */
                *result_from = (double)(scale_factor * ( (double)tmp ));
                }
            }
        }
    else
    	result = 0.0;
    return result;
    }
#endif


//-----------------------------------------------------------------------------
//
// We need to be careful about full-scale when converting. Suppose we want to
// represent a number between +1.0 and -1.0 using 8 bits. So the positive
// integers need to go from 0x00 to 0x7f. This is, as expected, 128 numbers.
// But the biggest integer, 0x7f, is actually 127. So when we are doing the
// conversion math, we end up using the following calculation:
//
//     (1 << bits-1) ... this -1 is because one bit is used to contain the sign
//     (1 << bits-1) - 1 ... this -1 then gives us 127 instead of 128.
//
// Note, the calculation works for other bits sizes, not just 8 bits.
//
//-----------------------------------------------------------------------------

FloatM UTL_CONV::FractionalToFloat (const IntM& Value, const UnsignedS& Bits, const FloatS& ScaleFactor)
    {
    UTL_TRACE_BIFS_MSITE();

    FloatM result(0.0);
    double   scale_factor;
    int tmp, sign_shift;

    if (CheckValidBits(Bits))
        {
        unsigned bits = Bits;

        /* calculate a bit shift */
        sign_shift = 8 * sizeof( int ) - bits;
        
        /* calculate a scale factor value */
        scale_factor = ScaleFactor / (double)((1U << (bits-1)) - 1);
        
        for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
            {
            tmp = Value[*si1];
            /* propagate bit sign into all high bits */
            tmp = ( tmp << sign_shift ) >> sign_shift;
            
            /* multiply by a scale factor */
            result[*si1] = (double)(scale_factor * ( (double)tmp ));
            }
        }
    return result;
    }


//-----------------------------------------------------------------------------
//
// Single site FractionalToFloat routine
//
// We need to be careful about full-scale when converting. Suppose we want to
// represent a number between +1.0 and -1.0 using 8 bits. So the positive
// integers need to go from 0x00 to 0x7f. This is, as expected, 128 numbers.
// But the biggest integer, 0x7f, is actually 127. So when we are doing the
// conversion math, we end up using the following calculation:
//
//     (1 << bits-1) ... this -1 is because one bit is used to contain the sign
//     (1 << bits-1) - 1 ... this -1 then gives us 127 instead of 128.
//
// Note, the calculation works for other bits sizes, not just 8 bits.
//
//-----------------------------------------------------------------------------

void FractionalIntToFloat_ss (UTL_MT_StackS& stack)
    {
    // Pop pointers to the arguments from the stack:
    const int *value_from, *value_to;
    UnsignedS Bits;
    FloatS ScaleFactor;
    double       *result_from, *result_to;
    double   scale_factor;
    int tmp, sign_shift;

    // Pop pointers to the arguments from the stack:
    stack.PopConstInt(value_from, value_to);
    Bits = stack.PopUnsignedS();
    ScaleFactor = stack.PopFloatS();
    stack.PopFloat (result_from, result_to);

    unsigned bits = Bits;

    /* calculate a bit shift */
    sign_shift = 8 * sizeof( int ) - bits;

    /* calculate a scale factor value */
    scale_factor = ScaleFactor / (double)((1U << (bits-1)) - 1);

    for (; value_from < value_to; )
		{
                tmp = *value_from++;
                /* propagate bit sign into all high bits */
                tmp = ( tmp << sign_shift ) >> sign_shift;
            
                /* multiply by a scale factor */
                *result_from++ = (double)(scale_factor * ( (double)tmp ));
                }
            }


FloatM1D UTL_CONV::FractionalToFloat (const IntM1D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor)
    {
    UTL_TRACE_BIFS_MSITE();      
    FloatM1D result (Value.GetSize(), 0.0);
    UnsignedM MultisiteBits (Bits);
    FloatM MultisiteScaleFactor(ScaleFactor);

    if (CheckValidBits(Bits))
        {
        UTL_MT_Stack stack;
        stack.Push(Value);
        stack.Push(MultisiteBits);
        stack.Push(MultisiteScaleFactor);
        stack.Push(result);
        UTL_MT_Execute(FractionalIntToFloat_ss, stack);
        }
    return result;
    }


FloatM2D UTL_CONV::FractionalToFloat (const IntM2D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor)
    {
    UTL_TRACE_BIFS_MSITE();      
    FloatM2D result (Value.GetSize(2), Value.GetSize(1));
    UnsignedM MultisiteBits (Bits);
    FloatM MultisiteScaleFactor(ScaleFactor);

    if (CheckValidBits(Bits))
        {
        UTL_MT_Stack stack;
        stack.Push(Value);
        stack.Push(MultisiteBits);
        stack.Push(MultisiteScaleFactor);
        stack.Push(result);
        UTL_MT_Execute(FractionalIntToFloat_ss, stack);
        }
    else
    	result = 0.0;
    return result;
    }


#ifdef ENABLE_3D
FloatM3D UTL_CONV::FractionalToFloat (const IntM3D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor)
    {
    UTL_TRACE_BIFS_MSITE();      
    FloatM3D result (Value.GetSize(3), Value.GetSize(2), Value.GetSize(1));
    UnsignedM MultisiteBits (Bits);
    FloatM MultisiteScaleFactor(ScaleFactor);

    if (CheckValidBits(Bits))
        {
        UTL_MT_Stack stack;
        stack.Push(Value);
        stack.Push(MultisiteBits);
        stack.Push(MultisiteScaleFactor);
        stack.Push(result);
        UTL_MT_Execute(FractionalIntToFloat_ss, stack);
        }
    else
    	result = 0.0;
    return result;
    }
#endif


//##############################################################################
//##########  Fractional Unsigned To Float   ###################################
//##############################################################################

FloatS UTL_CONV::FractionalToFloat (const UnsignedS& Value, const UnsignedS& Bits)
    {
    return FractionalToFloat( Value, Bits, FloatS(1.0));
    }


FloatS1D UTL_CONV::FractionalToFloat (const UnsignedS1D& Value, const UnsignedS& Bits)
    {
    return FractionalToFloat( Value, Bits, FloatS(1.0));
    }


FloatS2D UTL_CONV::FractionalToFloat (const UnsignedS2D& Value, const UnsignedS& Bits)
    {
    return FractionalToFloat( Value, Bits, FloatS(1.0));
    }


#ifdef ENABLE_3D
FloatS3D UTL_CONV::FractionalToFloat (const UnsignedS3D& Value, const UnsignedS& Bits)
    {
    return FractionalToFloat( Value, Bits, FloatS(1.0));
    }
#endif


FloatM UTL_CONV::FractionalToFloat (const UnsignedM& Value, const UnsignedS& Bits)
    {
    return FractionalToFloat( Value, Bits, FloatS(1.0));
    }


FloatM1D UTL_CONV::FractionalToFloat (const UnsignedM1D& Value, const UnsignedS& Bits)
    {
    return FractionalToFloat( Value, Bits, FloatS(1.0));
    }


FloatM2D UTL_CONV::FractionalToFloat (const UnsignedM2D& Value, const UnsignedS& Bits)
    {
    return FractionalToFloat( Value, Bits, FloatS(1.0));
    }


#ifdef ENABLE_3D
FloatM3D UTL_CONV::FractionalToFloat (const UnsignedM3D& Value, const UnsignedS& Bits)
    {
    return FractionalToFloat( Value, Bits, FloatS(1.0));
    }
#endif


//-----------------------------------------------------------------------------
//
// We need to be careful about full-scale when converting. Suppose we want to
// represent a number between +1.0 and -1.0 using 8 bits. So the positive
// integers need to go from 0x00 to 0x7f. This is, as expected, 128 numbers.
// But the biggest integer, 0x7f, is actually 127. So when we are doing the
// conversion math, we end up using the following calculation:
//
//     (1 << bits-1) ... this -1 is because one bit is used to contain the sign
//     (1 << bits-1) - 1 ... this -1 then gives us 127 instead of 128.
//
// Note, the calculation works for other bits sizes, not just 8 bits.
//
//-----------------------------------------------------------------------------

FloatS UTL_CONV::FractionalToFloat (const UnsignedS& Value, const UnsignedS& Bits, const FloatS& ScaleFactor)
    {
    UTL_TRACE_BIFS_SSITE();      

    FloatS result = 0.0;
    double scale_factor;
    int tmp, sign_shift;

    if (CheckValidBits(Bits))
        {
         unsigned bits = Bits;

        /* calculate a bit shift */
         sign_shift = 8 * sizeof( int ) - bits;

         /* calculate a scale factor value */
         scale_factor = ScaleFactor / (double)((1U << (bits-1)) - 1);

         /* propagate bit sign into all high bits */
         tmp = (int)Value;
         tmp = ( tmp << sign_shift ) >> sign_shift;
        
        /* multiply by a scale factor */
        result = (double)(scale_factor * ( (double)tmp ));
        }
    return result;
    }


//-----------------------------------------------------------------------------
//
// We need to be careful about full-scale when converting. Suppose we want to
// represent a number between +1.0 and -1.0 using 8 bits. So the positive
// integers need to go from 0x00 to 0x7f. This is, as expected, 128 numbers.
// But the biggest integer, 0x7f, is actually 127. So when we are doing the
// conversion math, we end up using the following calculation:
//
//     (1 << bits-1) ... this -1 is because one bit is used to contain the sign
//     (1 << bits-1) - 1 ... this -1 then gives us 127 instead of 128.
//
// Note, the calculation works for other bits sizes, not just 8 bits.
//
//-----------------------------------------------------------------------------

FloatS1D UTL_CONV::FractionalToFloat (const UnsignedS1D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor)
    {
    UTL_TRACE_BIFS_SSITE();
    
    FloatS1D result(Value.GetSize(), 0.0);
    double   scale_factor;
    int tmp, sign_shift;

    // Obtain pointers to the raw data:
    const unsigned *value_from, *value_to;
    double    *result_from, *result_to;
    if (CheckValidBits(Bits))
        {
        if ((UTL_SV_Helpers::GetPointers(Value, value_from, value_to)) &&
            (UTL_SV_Helpers::GetPointers(result, result_from, result_to)))
            {
            unsigned bits = Bits;

            /* calculate a bit shift */
            sign_shift = 8 * sizeof( int ) - bits;

            /* calculate a scale factor value */
            scale_factor = ScaleFactor / (double)((1U << (bits-1)) - 1);
            
            for( ;value_from < value_to;  value_from++, result_from++ )
                {
                /* propagate bit sign into all high bits */
            	tmp = (int)*value_from;
                tmp = ( tmp << sign_shift ) >> sign_shift;
                
                /* multiply by a scale factor */
                *result_from = (double)(scale_factor * ( (double)tmp ));
                }
            }
        }
    return result;
    }


//-----------------------------------------------------------------------------
//
// We need to be careful about full-scale when converting. Suppose we want to
// represent a number between +1.0 and -1.0 using 8 bits. So the positive
// integers need to go from 0x00 to 0x7f. This is, as expected, 128 numbers.
// But the biggest integer, 0x7f, is actually 127. So when we are doing the
// conversion math, we end up using the following calculation:
//
//     (1 << bits-1) ... this -1 is because one bit is used to contain the sign
//     (1 << bits-1) - 1 ... this -1 then gives us 127 instead of 128.
//
// Note, the calculation works for other bits sizes, not just 8 bits.
//
//-----------------------------------------------------------------------------

FloatS2D UTL_CONV::FractionalToFloat (const UnsignedS2D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor)
    {
    UTL_TRACE_BIFS_SSITE();
    
    FloatS2D result(Value.GetSize(2), Value.GetSize(1));
    double   scale_factor;
    int tmp, sign_shift;

    // Obtain pointers to the raw data:
    const unsigned *value_from, *value_to;
    double    *result_from, *result_to;
    if (CheckValidBits(Bits))
        {
    if ((UTL_SV_Helpers::GetPointers(Value, value_from, value_to)) &&
        (UTL_SV_Helpers::GetPointers(result, result_from, result_to)))
        {
            unsigned bits = Bits;

            /* calculate a bit shift */
            sign_shift = 8 * sizeof( int ) - bits;

            /* calculate a scale factor value */
            scale_factor = ScaleFactor / (double)((1U << (bits-1)) - 1);
            
            for( ;value_from < value_to;  value_from++, result_from++ )
                {
                /* propagate bit sign into all high bits */
            	tmp = (int)*value_from;
                tmp = ( tmp << sign_shift ) >> sign_shift;
                
                /* multiply by a scale factor */
                *result_from = (double)(scale_factor * ( (double)tmp ));
                }
            }
        }
    else
    	result = 0.0;
    return result;
    }


#ifdef ENABLE_3D

//-----------------------------------------------------------------------------
//
// We need to be careful about full-scale when converting. Suppose we want to
// represent a number between +1.0 and -1.0 using 8 bits. So the positive
// integers need to go from 0x00 to 0x7f. This is, as expected, 128 numbers.
// But the biggest integer, 0x7f, is actually 127. So when we are doing the
// conversion math, we end up using the following calculation:
//
//     (1 << bits-1) ... this -1 is because one bit is used to contain the sign
//     (1 << bits-1) - 1 ... this -1 then gives us 127 instead of 128.
//
// Note, the calculation works for other bits sizes, not just 8 bits.
//
//-----------------------------------------------------------------------------

FloatS3D UTL_CONV::FractionalToFloat (const UnsignedS3D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor)
    {
    UTL_TRACE_BIFS_SSITE();
    
    FloatS3D result (Value.GetSize(3), Value.GetSize(2), Value.GetSize(1));
    double   scale_factor;
    int tmp, sign_shift;

    // Obtain pointers to the raw data:
    const unsigned *value_from, *value_to;
    double    *result_from, *result_to;
    if (CheckValidBits(Bits))
        {
    if ((UTL_SV_Helpers::GetPointers(Value, value_from, value_to)) &&
        (UTL_SV_Helpers::GetPointers(result, result_from, result_to)))
        {
            unsigned bits = Bits;

            /* calculate a bit shift */
            sign_shift = 8 * sizeof( int ) - bits;

            /* calculate a scale factor value */
            scale_factor = ScaleFactor / (double)((1U << (bits-1)) - 1);
            
            for( ;value_from < value_to;  value_from++, result_from++ )
                {
                /* propagate bit sign into all high bits */
            	tmp = (int)*value_from;
                tmp = ( tmp << sign_shift ) >> sign_shift;
                
                /* multiply by a scale factor */
                *result_from = (double)(scale_factor * ( (double)tmp ));
                }
            }
        }
    else
    	result = 0.0;
    return result;
    }
#endif


//-----------------------------------------------------------------------------
//
// We need to be careful about full-scale when converting. Suppose we want to
// represent a number between +1.0 and -1.0 using 8 bits. So the positive
// integers need to go from 0x00 to 0x7f. This is, as expected, 128 numbers.
// But the biggest integer, 0x7f, is actually 127. So when we are doing the
// conversion math, we end up using the following calculation:
//
//     (1 << bits-1) ... this -1 is because one bit is used to contain the sign
//     (1 << bits-1) - 1 ... this -1 then gives us 127 instead of 128.
//
// Note, the calculation works for other bits sizes, not just 8 bits.
//
//-----------------------------------------------------------------------------

FloatM UTL_CONV::FractionalToFloat (const UnsignedM& Value, const UnsignedS& Bits, const FloatS& ScaleFactor)
    {
    UTL_TRACE_BIFS_MSITE();
    
    FloatM result(0.0);
    double   scale_factor;
    int tmp, sign_shift;

    if (CheckValidBits(Bits))
        {
        unsigned bits = Bits;

        /* calculate a bit shift */
        sign_shift = 8 * sizeof( int ) - bits;

        /* calculate a scale factor value */
        scale_factor = ScaleFactor / (double)((1U << (bits-1)) - 1);

        for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
            {
            tmp = (int)Value[*si1];
            /* propagate bit sign into all high bits */
            tmp = ( tmp << sign_shift ) >> sign_shift;
            
            /* multiply by a scale factor */
            result[*si1] = (double)(scale_factor * ( (double)tmp ));
            }
        }
    return result;
    }


//-----------------------------------------------------------------------------
//
// Single site FractionalToFloat routine
//
// We need to be careful about full-scale when converting. Suppose we want to
// represent a number between +1.0 and -1.0 using 8 bits. So the positive
// integers need to go from 0x00 to 0x7f. This is, as expected, 128 numbers.
// But the biggest integer, 0x7f, is actually 127. So when we are doing the
// conversion math, we end up using the following calculation:
//
//     (1 << bits-1) ... this -1 is because one bit is used to contain the sign
//     (1 << bits-1) - 1 ... this -1 then gives us 127 instead of 128.
//
// Note, the calculation works for other bits sizes, not just 8 bits.
//
//-----------------------------------------------------------------------------

void FractionalUnsToFloat_ss (UTL_MT_StackS& stack)
    {
    // Pop pointers to the arguments from the stack:
    const unsigned *value_from, *value_to;
    UnsignedS Bits;
    FloatS ScaleFactor;
    double       *result_from, *result_to;
    double   scale_factor;
    int tmp, sign_shift;

    // Pop pointers to the arguments from the stack:
    stack.PopConstUnsigned(value_from, value_to);
    Bits = stack.PopUnsignedS();
    ScaleFactor = stack.PopFloatS();
    stack.PopFloat (result_from, result_to);

    unsigned bits = Bits;

    /* calculate a bit shift */
    sign_shift = 8 * sizeof( int ) - bits;

    /* calculate a scale factor value */
    scale_factor = ScaleFactor / (double)((1U << (bits-1)) - 1);

    for (; value_from < value_to; )
		{
        tmp = (int)*value_from++;
        /* propagate bit sign into all high bits */
        tmp = ( tmp << sign_shift ) >> sign_shift;
            
        /* multiply by a scale factor */
        *result_from++ = (double)(scale_factor * ( (double)tmp ));
        }
    }


FloatM1D UTL_CONV::FractionalToFloat (const UnsignedM1D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor)
    {
    UTL_TRACE_BIFS_MSITE();
    
    FloatM1D result (Value.GetSize(), 0.0);
    UnsignedM MultisiteBits (Bits);
    FloatM MultisiteScaleFactor(ScaleFactor);

    if (CheckValidBits(Bits))
        {
        UTL_MT_Stack stack;
        stack.Push(Value);
        stack.Push(MultisiteBits);
        stack.Push(MultisiteScaleFactor);
        stack.Push(result);
        UTL_MT_Execute(FractionalUnsToFloat_ss, stack);
        }
    return result;
    }


FloatM2D UTL_CONV::FractionalToFloat (const UnsignedM2D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor)
    {
    UTL_TRACE_BIFS_MSITE();
    
    FloatM2D result (Value.GetSize(2), Value.GetSize(1));
    UnsignedM MultisiteBits (Bits);
    FloatM MultisiteScaleFactor(ScaleFactor);

    if (CheckValidBits(Bits))
        {
        UTL_MT_Stack stack;
        stack.Push(Value);
        stack.Push(MultisiteBits);
        stack.Push(MultisiteScaleFactor);
        stack.Push(result);
        UTL_MT_Execute(FractionalUnsToFloat_ss, stack);
        }
    else
    	result = 0.0;
    return result;

    }


#ifdef ENABLE_3D
FloatM3D UTL_CONV::FractionalToFloat (const UnsignedM3D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor)
    {
    UTL_TRACE_BIFS_MSITE();
    
    FloatM3D result (Value.GetSize(3), Value.GetSize(2), Value.GetSize(1));
    UnsignedM MultisiteBits (Bits);
    FloatM MultisiteScaleFactor(ScaleFactor);

    if (CheckValidBits(Bits))
        {
        UTL_MT_Stack stack;
        stack.Push(Value);
        stack.Push(MultisiteBits);
        stack.Push(MultisiteScaleFactor);
        stack.Push(result);
        UTL_MT_Execute(FractionalUnsToFloat_ss, stack);
        }
    else
    	result = 0.0;
    return result;
    }
#endif


//##############################################################################
//#############   Float to Fractional Int  #####################################
//##############################################################################

//
// Report value error
//
static void ReportErrorFloatToFract(const double &tmp_val, const FloatS &ScaleFactor, int global_index = -1, SITE site = NO_SITES)
	{
	UTL_ErrorValueList  value_list;
	if (global_index >= 0)
		value_list.push_back (UTL_ErrorValueInfo("Global index", FloatS(global_index)));
	value_list.push_back (UTL_ErrorValueInfo("Value", FloatS(tmp_val)));
	value_list.push_back (UTL_ErrorValueInfo("Min constraint", FloatS(-ScaleFactor)));
	value_list.push_back (UTL_ErrorValueInfo("Max constraint", ScaleFactor));

	// Report the error:
	UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of range",
					 UTL_VOID, site, value_list, __FILE__, __LINE__);
	}


IntS UTL_CONV::FloatToFractionalInt(const FloatS &Value, const UnsignedS &Bits)
    {
    return FloatToFractionalInt(Value, Bits, 1.0);
    }


IntS1D UTL_CONV::FloatToFractionalInt(const FloatS1D &Value, const UnsignedS &Bits)
    {
    return FloatToFractionalInt(Value, Bits, 1.0);
    }
 

IntS2D UTL_CONV::FloatToFractionalInt(const FloatS2D &Value, const UnsignedS &Bits)
    {
    return FloatToFractionalInt(Value, Bits, 1.0);
    }


#ifdef ENABLE_3D
IntS3D UTL_CONV::FloatToFractionalInt(const FloatS3D &Value, const UnsignedS &Bits)
    {
    return FloatToFractionalInt(Value, Bits, 1.0);
    }
#endif


IntM UTL_CONV::FloatToFractionalInt(const FloatM &Value, const UnsignedS &Bits)
    {
    return FloatToFractionalInt(Value, Bits, 1.0);
    }


IntM1D UTL_CONV::FloatToFractionalInt(const FloatM1D &Value, const UnsignedS &Bits)
    {
    return FloatToFractionalInt(Value, Bits, 1.0);
    }


IntM2D UTL_CONV::FloatToFractionalInt(const FloatM2D &Value, const UnsignedS &Bits)
    {
    return FloatToFractionalInt(Value, Bits, 1.0);
    }


#ifdef ENABLE_3D
IntM3D UTL_CONV::FloatToFractionalInt(const FloatM3D &Value, const UnsignedS &Bits)
    {
    return FloatToFractionalInt(Value, Bits, 1.0);
    }
#endif


IntS UTL_CONV::FloatToFractionalInt(const FloatS &Value, const UnsignedS &Bits, const FloatS &ScaleFactor)
    {
    UTL_TRACE_BIFS_SSITE();
    
    IntS result(0);
    int    var;
    unsigned sign_bit, mask;
    double tmp_val;

    if (!CheckValidBits(Bits))
        return result;

    tmp_val = Value;

    if (fabs( tmp_val ) > ScaleFactor)
        {
    	ReportErrorFloatToFract(tmp_val, ScaleFactor);
        return result;
        }
    
    sign_bit = 1 << (Bits - 1);
    mask = ((sign_bit - 1) << 1) + 1;
    tmp_val /= ScaleFactor;
    var = (int)(tmp_val * (double)sign_bit);
    result = (tmp_val > 0 && (var & sign_bit)) ? (sign_bit - 1) : (int)((unsigned)var & mask);

    return result;
    }


IntS1D UTL_CONV::FloatToFractionalInt(const FloatS1D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor)
    {
    UTL_TRACE_BIFS_SSITE();      
    
    IntS1D result(Value.GetSize(), 0);
    int    var;
    unsigned sign_bit, mask;
    double tmp_val;

    // Obtain pointers to the raw data:
    const double *value_from, *value_to;
    int    *result_from, *result_to;
    if (CheckValidBits(Bits))
        {
        if ((UTL_SV_Helpers::GetPointers(Value, value_from, value_to)) &&
            (UTL_SV_Helpers::GetPointers(result, result_from, result_to)))
            {
            sign_bit = 1 << (Bits - 1);
            mask = ((sign_bit - 1) << 1) + 1;

        	for (int global_index = 0; value_from < value_to; value_from++, result_from++, global_index++)
                {
                tmp_val = *value_from;
                if (fabs( tmp_val ) > ScaleFactor)
                    {
                	ReportErrorFloatToFract(tmp_val, ScaleFactor, global_index);
                    *result_from = 0;
                    }
                else
                    {
                    tmp_val /= ScaleFactor;
                    var = (int)(tmp_val * (double)sign_bit);
                    *result_from = (tmp_val > 0 && (var & sign_bit)) ? (sign_bit - 1) : (int)((unsigned)var & mask);
                    }
                }
            }
        }
    return result;
    }


IntS2D UTL_CONV::FloatToFractionalInt(const FloatS2D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor)
    {
    UTL_TRACE_BIFS_SSITE();      

    IntS2D result(Value.GetSize(2), Value.GetSize(1));
    int    var;
    unsigned sign_bit, mask;
    double tmp_val;

    // Obtain pointers to the raw data:
    const double *value_from, *value_to;
    int    *result_from, *result_to;
    if (CheckValidBits(Bits))
        {
    if ((UTL_SV_Helpers::GetPointers(Value, value_from, value_to)) &&
        (UTL_SV_Helpers::GetPointers(result, result_from, result_to)))
        {
            sign_bit = 1 << (Bits - 1);
            mask = ((sign_bit - 1) << 1) + 1;

        	for (int global_index = 0; value_from < value_to; value_from++, result_from++, global_index++)
                {
                tmp_val = *value_from;
                if (fabs( tmp_val ) > ScaleFactor)
                    {
                	ReportErrorFloatToFract(tmp_val, ScaleFactor, global_index);
                    *result_from = 0;
                    }
                else
                    {
                    tmp_val /= ScaleFactor;
                    var = (int)(tmp_val * (double)sign_bit);
                    *result_from = (tmp_val > 0 && (var & sign_bit)) ? (sign_bit - 1) : (int)((unsigned)var & mask);
                    }
                }
            }
        }
    else
    	result = 0;
    return result;
    }


#ifdef ENABLE_3D
IntS3D UTL_CONV::FloatToFractionalInt(const FloatS3D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor)
    {
    UTL_TRACE_BIFS_SSITE();      
    
    IntS3D result(Value.GetSize(3), Value.GetSize(2), Value.GetSize(1));
    int    var;
    unsigned sign_bit, mask;
    double tmp_val;

    // Obtain pointers to the raw data:
    const double *value_from, *value_to;
    int    *result_from, *result_to;
    if (CheckValidBits(Bits))
        {
    if ((UTL_SV_Helpers::GetPointers(Value, value_from, value_to)) &&
        (UTL_SV_Helpers::GetPointers(result, result_from, result_to)))
        {
            sign_bit = 1 << (Bits - 1);
            mask = ((sign_bit - 1) << 1) + 1;

        	for (int global_index = 0; value_from < value_to; value_from++, result_from++, global_index++)
                {
                tmp_val = *value_from;
                if (fabs( tmp_val ) > ScaleFactor)
                    {
                	ReportErrorFloatToFract(tmp_val, ScaleFactor, global_index);
                    *result_from = 0;
                    }
                else
                    {
                    tmp_val /= ScaleFactor;
                    var = (int)(tmp_val * (double)sign_bit);
                    *result_from = (tmp_val > 0 && (var & sign_bit)) ? (sign_bit - 1) : (int)((unsigned)var & mask);
                    }
                }
            }
        }
    else
    	result = 0;
    return result;
    }
#endif


IntM UTL_CONV::FloatToFractionalInt(const FloatM& Value, const UnsignedS& Bits, const FloatS& ScaleFactor)
    {
    UTL_TRACE_BIFS_MSITE();      
    
    IntM result(0);
    int    var;
    unsigned sign_bit, mask;
    double tmp_val;

    if (!CheckValidBits(Bits))
        return result;

    sign_bit = 1 << (Bits - 1);
    mask = ((sign_bit - 1) << 1) + 1;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        tmp_val = Value[*si1];
        
        if (fabs( tmp_val ) > ScaleFactor)
            {
        	ReportErrorFloatToFract(tmp_val, ScaleFactor, -1, *si1);
            result[*si1] = 0;
            }
        else
            {
            tmp_val /= ScaleFactor;
            var = (int)(tmp_val * (double)sign_bit);
            result[*si1] = (tmp_val > 0 && (var & sign_bit)) ? (sign_bit - 1) : (int)((unsigned)var & mask);
            }
        }

    return result;
    }


//
// Single site Float to Fractional Int routine
//
void FloatToFractionalInt_ss (UTL_MT_StackS& stack)
    {
    // Pop pointers to the arguments from the stack:
    const double *value_from, *value_to;
    UnsignedS Bits;
    FloatS ScaleFactor;
    int       *result_from, *result_to;
    int    var;
    unsigned sign_bit, mask;
    double tmp_val;

    // Pop pointers to the arguments from the stack:
    stack.PopConstFloat (value_from, value_to);
    Bits = stack.PopConstUnsignedS();
    ScaleFactor = stack.PopConstFloatS();
    stack.PopInt(result_from, result_to);
    SITE site = stack.GetSite();

    sign_bit = 1 << (Bits - 1);
    mask = ((sign_bit - 1) << 1) + 1;

    for (int global_index = 0; value_from < value_to; global_index++)
		{
    	tmp_val = *value_from++;
                
    	if (fabs( tmp_val ) > ScaleFactor)
			{
    		ReportErrorFloatToFract(tmp_val, ScaleFactor, global_index, site);
            *result_from++ = 0;
			}
    	else
			{
            tmp_val /= ScaleFactor;
            var = (int)(tmp_val * (double)sign_bit);
            *result_from++ = (tmp_val > 0 && (var & sign_bit)) ? (sign_bit - 1) : (int)((unsigned)var & mask);
			}
		}
    }


IntM1D UTL_CONV::FloatToFractionalInt(const FloatM1D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor)
    {
    UTL_TRACE_BIFS_MSITE();      
    
    IntM1D result (Value.GetSize(), 0);

    if (CheckValidBits(Bits))
        {
        UTL_MT_Stack stack;
        stack.Push(Value);
        stack.Push(Bits);
        stack.Push(ScaleFactor);
        stack.Push(result);
        UTL_MT_Execute(FloatToFractionalInt_ss, stack);
        }
    return result;
    }


IntM2D UTL_CONV::FloatToFractionalInt(const FloatM2D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor)
    {
    UTL_TRACE_BIFS_MSITE();      

    IntM2D result (Value.GetSize(2), Value.GetSize(1));

    if (CheckValidBits(Bits))
        {
        UTL_MT_Stack stack;
        stack.Push(Value);
        stack.Push(Bits);
        stack.Push(ScaleFactor);
        stack.Push(result);
        UTL_MT_Execute( FloatToFractionalInt_ss, stack);
        }
    else
    	result = 0;
    return result;
    }


#ifdef ENABLE_3D
IntM3D UTL_CONV::FloatToFractionalInt(const FloatM3D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor)
    {
    UTL_TRACE_BIFS_MSITE();      
    
    IntM3D result (Value.GetSize(3), Value.GetSize(2), Value.GetSize(1));

    if (CheckValidBits(Bits))
        {
        UTL_MT_Stack stack;
        stack.Push(Value);
        stack.Push(Bits);
        stack.Push(ScaleFactor);
        stack.Push(result);
        UTL_MT_Execute( FloatToFractionalInt_ss, stack);
        }
    else
    	result = 0;
    return result;
    }
#endif


//##############################################################################
//#############   Float to Fractional Unsigned #################################
//##############################################################################

UnsignedS UTL_CONV::FloatToFractionalUnsigned(const FloatS &Value, const UnsignedS &Bits)
    {
    return FloatToFractionalUnsigned(Value, Bits, 1.0);
    }


UnsignedS1D UTL_CONV::FloatToFractionalUnsigned(const FloatS1D &Value, const UnsignedS &Bits)
    {
    return FloatToFractionalUnsigned(Value, Bits, 1.0);
    }
 

UnsignedS2D UTL_CONV::FloatToFractionalUnsigned(const FloatS2D &Value, const UnsignedS &Bits)
    {
    return FloatToFractionalUnsigned(Value, Bits, 1.0);
    }


#ifdef ENABLE_3D
UnsignedS3D UTL_CONV::FloatToFractionalUnsigned(const FloatS3D &Value, const UnsignedS &Bits)
    {
    return FloatToFractionalUnsigned(Value, Bits, 1.0);
    }
#endif


UnsignedM UTL_CONV::FloatToFractionalUnsigned(const FloatM &Value, const UnsignedS &Bits)
    {
    return FloatToFractionalUnsigned(Value, Bits, 1.0);
    }


UnsignedM1D UTL_CONV::FloatToFractionalUnsigned(const FloatM1D &Value, const UnsignedS &Bits)
    {
    return FloatToFractionalUnsigned(Value, Bits, 1.0);
    }


UnsignedM2D UTL_CONV::FloatToFractionalUnsigned(const FloatM2D &Value, const UnsignedS &Bits)
    {
    return FloatToFractionalUnsigned(Value, Bits, 1.0);
    }


#ifdef ENABLE_3D
UnsignedM3D UTL_CONV::FloatToFractionalUnsigned(const FloatM3D &Value, const UnsignedS &Bits)
    {
    return FloatToFractionalUnsigned(Value, Bits, 1.0);
    }
#endif


UnsignedS UTL_CONV::FloatToFractionalUnsigned(const FloatS &Value, const UnsignedS &Bits, const FloatS &ScaleFactor)
    {
    UTL_TRACE_BIFS_SSITE();
    
    UnsignedS result(0);
    unsigned var, sign_bit, mask;
    double tmp_val;

    if (!CheckValidBits(Bits))
        return result;

    tmp_val = Value;

    if (fabs( tmp_val ) > ScaleFactor)
        {
    	ReportErrorFloatToFract(tmp_val, ScaleFactor);
        return result;
        }

    sign_bit = 1 << (Bits - 1);
    mask = ((sign_bit - 1) << 1) + 1;
    tmp_val /= ScaleFactor;
    var = (unsigned)(tmp_val * (double)sign_bit);
    result = (tmp_val > 0 && (var & sign_bit)) ? (sign_bit - 1) : (var & mask);

    return result;
    }


UnsignedS1D UTL_CONV::FloatToFractionalUnsigned(const FloatS1D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor)
    {
    UTL_TRACE_BIFS_SSITE();      
    
    UnsignedS1D result(Value.GetSize(), 0);
    unsigned var, sign_bit, mask;
    double tmp_val;

    // Obtain pointers to the raw data:
    const double *value_from, *value_to;
    unsigned *result_from, *result_to;
    if (CheckValidBits(Bits))
        {
        if ((UTL_SV_Helpers::GetPointers(Value, value_from, value_to)) &&
            (UTL_SV_Helpers::GetPointers(result, result_from, result_to)))
            {
            sign_bit = 1 << (Bits - 1);
            mask = ((sign_bit - 1) << 1) + 1;

        	for (int global_index = 0; value_from < value_to; value_from++, result_from++, global_index++)
                {
                tmp_val = *value_from;
                if (fabs( tmp_val ) > ScaleFactor)
                    {
                	ReportErrorFloatToFract(tmp_val, ScaleFactor, global_index);
                    *result_from = 0;
                    }
                else
                    {
                    tmp_val /= ScaleFactor;
                    var = (unsigned)(tmp_val * (double)sign_bit);
                    *result_from = (tmp_val > 0 && (var & sign_bit)) ? (sign_bit - 1) : (var & mask);
                    }
                }
            }
        }
    return result;
    }


UnsignedS2D UTL_CONV::FloatToFractionalUnsigned(const FloatS2D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor)
    {
    UTL_TRACE_BIFS_SSITE();      

    UnsignedS2D result(Value.GetSize(2), Value.GetSize(1));
    unsigned var, sign_bit, mask;
    double tmp_val;
    
    // Obtain pointers to the raw data:
    const double *value_from, *value_to;
    unsigned *result_from, *result_to;
    if (CheckValidBits(Bits))
        {
        if ((UTL_SV_Helpers::GetPointers(Value, value_from, value_to)) &&
            (UTL_SV_Helpers::GetPointers(result, result_from, result_to)))
            {
            sign_bit = 1 << (Bits - 1);
            mask = ((sign_bit - 1) << 1) + 1;

        	for (int global_index = 0; value_from < value_to; value_from++, result_from++, global_index++)
                {
                tmp_val = *value_from;
                if (fabs( tmp_val ) > ScaleFactor)
                    {
                	ReportErrorFloatToFract(tmp_val, ScaleFactor, global_index);
                    *result_from = 0;
                    }
                else
                    {
                    tmp_val /= ScaleFactor;
                    var = (unsigned)(tmp_val * (double)sign_bit);
                    *result_from = (tmp_val > 0 && (var & sign_bit)) ? (sign_bit - 1) : (var & mask);
                    }
                }
            }
        }
    else
    	result = 0;
    return result;
    }


#ifdef ENABLE_3D
UnsignedS3D UTL_CONV::FloatToFractionalUnsigned(const FloatS3D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor)
    {
    UTL_TRACE_BIFS_SSITE();      
    
    UnsignedS3D result(Value.GetSize(3), Value.GetSize(2), Value.GetSize(1));
    unsigned var, sign_bit, mask;
    double tmp_val;

    // Obtain pointers to the raw data:
    const double *value_from, *value_to;
    unsigned *result_from, *result_to;
    if (CheckValidBits(Bits))
        {
        if ((UTL_SV_Helpers::GetPointers(Value, value_from, value_to)) &&
            (UTL_SV_Helpers::GetPointers(result, result_from, result_to)))
            {
            sign_bit = 1 << (Bits - 1);
            mask = ((sign_bit - 1) << 1) + 1;

        	for (int global_index = 0; value_from < value_to; value_from++, result_from++, global_index++)
                {
                tmp_val = *value_from;
                if (fabs( tmp_val ) > ScaleFactor)
                    {
                	ReportErrorFloatToFract(tmp_val, ScaleFactor, global_index);
                    *result_from = 0;
                    }
                else
                    {
                    tmp_val /= ScaleFactor;
                    var = (unsigned)(tmp_val * (double)sign_bit);
                    *result_from = (tmp_val > 0 && (var & sign_bit)) ? (sign_bit - 1) : (var & mask);
                    }
                }
            }
        }
    else
    	result = 0;
    return result;
    }
#endif


UnsignedM UTL_CONV::FloatToFractionalUnsigned(const FloatM& Value, const UnsignedS& Bits, const FloatS& ScaleFactor)
    {
    UTL_TRACE_BIFS_MSITE();      
    
    UnsignedM result(0);
    unsigned var, sign_bit, mask;
    double tmp_val;

    if (!CheckValidBits(Bits))
        return result;

    sign_bit = 1 << (Bits - 1);
    mask = ((sign_bit - 1) << 1) + 1;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        tmp_val = Value[*si1];
        
        if (fabs( tmp_val ) > ScaleFactor)
            {
        	ReportErrorFloatToFract(tmp_val, ScaleFactor, -1, *si1);
            result[*si1] = 0;
            }
        else
            {
            tmp_val /= ScaleFactor;
            var = (unsigned)(tmp_val * (double)sign_bit);
            result[*si1] = (tmp_val > 0 && (var & sign_bit)) ? (sign_bit - 1) : (var & mask);
            }
        }

    return result;
    }


//
// Single site Float to Fractional Unsigned routine
//
void FloatToFractionalUnsigned_ss (UTL_MT_StackS& stack)
    {
    // Pop pointers to the arguments from the stack:
    const double *value_from, *value_to;
    UnsignedS Bits;
    FloatS ScaleFactor;
    unsigned *result_from, *result_to;
    unsigned var, sign_bit, mask;
    double tmp_val;

    // Pop pointers to the arguments from the stack:
    stack.PopConstFloat (value_from, value_to);
    Bits = stack.PopConstUnsignedS();
    ScaleFactor = stack.PopConstFloatS();
    stack.PopUnsigned(result_from, result_to);
    SITE site = stack.GetSite();

    sign_bit = 1 << (Bits - 1);
    mask = ((sign_bit - 1) << 1) + 1;

    for (int global_index = 0; value_from < value_to; global_index++)
		{
    	tmp_val = *value_from++;
                
    	if (fabs( tmp_val ) > ScaleFactor)
			{
    		ReportErrorFloatToFract(tmp_val, ScaleFactor, global_index, site);
    		*result_from++ = 0;
			}
    	else
			{
            tmp_val /= ScaleFactor;
            var = (unsigned)(tmp_val * (double)sign_bit);
            *result_from++ = (tmp_val > 0 && (var & sign_bit)) ? (sign_bit - 1) : (var & mask);
			}
		}
    }


UnsignedM1D UTL_CONV::FloatToFractionalUnsigned(const FloatM1D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor)
    {
    UTL_TRACE_BIFS_MSITE();      
    
    UnsignedM1D result (Value.GetSize(), 0);

    if (CheckValidBits(Bits))
        {
        UTL_MT_Stack stack;
        stack.Push (Value);
        stack.Push (Bits);
        stack.Push (ScaleFactor);
        stack.Push (result);
        UTL_MT_Execute ( FloatToFractionalUnsigned_ss, stack);
        }
    return result;
    }


UnsignedM2D UTL_CONV::FloatToFractionalUnsigned(const FloatM2D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor)
    {
    UTL_TRACE_BIFS_MSITE();      

    UnsignedM2D result (Value.GetSize(2), Value.GetSize(1));

    if (CheckValidBits(Bits))
        {
        UTL_MT_Stack stack;
        stack.Push (Value);
        stack.Push (Bits);
        stack.Push (ScaleFactor);
        stack.Push (result);
        UTL_MT_Execute ( FloatToFractionalUnsigned_ss, stack);
        }
    else
    	result = 0;
    return result;
    }


#ifdef ENABLE_3D
UnsignedM3D UTL_CONV::FloatToFractionalUnsigned(const FloatM3D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor)
    {
    UTL_TRACE_BIFS_MSITE();      
    
    UnsignedM3D result (Value.GetSize(3), Value.GetSize(2), Value.GetSize(1));

    if (CheckValidBits(Bits))
        {
        UTL_MT_Stack stack;
        stack.Push (Value);
        stack.Push (Bits);
        stack.Push (ScaleFactor);
        stack.Push (result);
        UTL_MT_Execute ( FloatToFractionalUnsigned_ss, stack);
        }
    else
    	result = 0;
    return result;
    }
#endif


//##############################################################################
//
//    Cartesian to Polar
//
//##############################################################################

FloatS1D UTL_CONV::CartesianToPolar (const FloatS1D& Array)
    {
    return CartesianToPolar(Array, UNITS_DEGREES);
    }


FloatS2D UTL_CONV::CartesianToPolar (const FloatS2D& Array)
    {
    return CartesianToPolar(Array, UNITS_DEGREES);
    }


FloatM1D UTL_CONV::CartesianToPolar (const FloatM1D& Array)
    {
    return CartesianToPolar(Array, UNITS_DEGREES);
    }


FloatM2D UTL_CONV::CartesianToPolar (const FloatM2D& Array)
    {
    return CartesianToPolar(Array, UNITS_DEGREES);
    }


FloatS1D UTL_CONV::CartesianToPolar (const FloatS1D& Array, const UnitsTypeS& AngleUnits)
    {
    UTL_TRACE_BIFS_SSITE();      
    
    FloatS1D result(Array.GetSize(), 0.0);
    int asize = Array.GetSize();
    double x, y;

    if (asize % 2)
        {
        UTL_ErrorValueList  value_list;
        value_list.push_back (UTL_ErrorValueInfo("Array", FloatS(asize)));
        
        // Report the error:
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Input array size is odd",
                         UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
        return result;
        }
    
    // Obtain pointers to the raw data:
    const double *array_from, *array_to;
          double *result_from, *result_to;
    if ((UTL_SV_Helpers::GetPointers(Array, array_from, array_to)) &&
        (UTL_SV_Helpers::GetPointers(result, result_from, result_to)))
        {
        while ((array_from + 1) < array_to)  // Need 2 values per loop
            {
            x = *array_from++;
            y = *array_from++;
            *result_from++ = sqrt((x * x)+ (y * y));
            if ((x == 0.0) && (y == 0.0))
                *result_from++ = 0.0;
            else
                *result_from++ = (atan2(y, x) * (AngleUnits == UNITS_DEGREES ? RAD_TO_DEG : 1.0));
            }
        }
    return result;
    }


FloatS2D UTL_CONV::CartesianToPolar (const FloatS2D& Array, const UnitsTypeS& AngleUnits)
    {
    UTL_TRACE_BIFS_SSITE();      
    
    FloatS2D result(Array.GetSize(2), Array.GetSize(1), 0.0);

    double x, y;
    IntS dim1 = Array.GetSize(1);
    IntS dim2 = Array.GetSize(2);

    if (dim2 != 2)
    {
        UTL_ErrorValueList  value_list;
        value_list.push_back (UTL_ErrorValueInfo("dim2", dim2));
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
                         "CartesianToPolar - "
                         "Array 2D dimension should be (dim2=2,dim1=N)\n"
                         "Format should be [0][Real1,Real2,...RealN](X), [1][Imag1,Imag2,...ImagN](Y)",
                         UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
        return result;
    }

    // Obtain pointers to the raw data:
    const double *array_from, *array_to;
    const double *array_x, *array_y;
    double *result_from, *result_to;
    double *result_a, *result_r;

    if ((UTL_SV_Helpers::GetPointers(Array, array_from, array_to)) &&
        (UTL_SV_Helpers::GetPointers(result, result_from, result_to)))
        {
        array_x = array_from;
        array_y = array_from + dim1;
        result_r = result_from;
        result_a = result_from + dim1;

        for (int iloop = 0; iloop < dim1; iloop++) 
            {
            x = *array_x++;
            y = *array_y++;
            *result_r++ = sqrt((x * x)+ (y * y));
            if ((x == 0.0) && (y == 0.0))
                *result_a++ = 0.0;
            else
                *result_a++ = (atan2(y, x) * (AngleUnits == UNITS_DEGREES ? RAD_TO_DEG : 1.0));
            }
        }
    return result;
    }


//
// Single site cartesian to polar routines
//
void cartesian_to_polar_ss1d (UTL_MT_StackS& stack)
    {
    double x, y;
    // Pop pointers to the arguments from the stack:
    const double *array_from, *array_to;
    double       *result_from, *result_to;
    double rad_deg = 1.0;

    stack.PopConstFloat (array_from, array_to); 
    stack.PopFloat (result_from, result_to); 
    rad_deg = stack.PopFloatS();

    while ((array_from+1) < array_to)  // Need 2 values per loop
        {
        x = *array_from++;
        y = *array_from++;
        *result_from++ = sqrt((x * x)+ (y * y));
        if ((x == 0.0) && (y == 0.0))
            *result_from++ = 0.0;
        else
            *result_from++ = (atan2(y, x) * rad_deg);
        }
    }


void cartesian_to_polar_ss2d (UTL_MT_StackS& stack)
    {
    double x, y;
    // Pop pointers to the arguments from the stack:
    const double *array_from, *array_to;
    const double *array_x, *array_y;
    double *result_from, *result_to;
    double *result_a, *result_r;
    double rad_deg = 1.0;
    int    dim1;

    stack.PopConstFloat (array_from, array_to);
    stack.PopFloat (result_from, result_to);
        rad_deg = stack.PopFloatS();
        dim1 = stack.PopIntS();
        stack.PopIntS();

        array_x = array_from;
        array_y = array_from + dim1;
        result_r = result_from;
        result_a = result_from + dim1;
        
        for (int iloop = 0; iloop < dim1; iloop++) 
            {
            x = *array_x++;
            y = *array_y++;
            *result_r++ = sqrt((x * x)+ (y * y));
            if ((x == 0.0) && (y == 0.0))
                *result_a++ = 0.0;
            else
                *result_a++ = (atan2(y, x) * rad_deg);
            }
        }


FloatM1D UTL_CONV::CartesianToPolar (const FloatM1D& Array, const UnitsTypeS& AngleUnits)
    {
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM1D result (Array.GetSize(), 0.0);
    int asize = Array.GetSize();

    if (asize % 2)
        {
        UTL_ErrorValueList  value_list;
        value_list.push_back (UTL_ErrorValueInfo("Array", FloatS(asize)));
        
        // Report the error:
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Input array size is odd",
                         UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
        return result;
        }
    
    FloatM rad_deg(AngleUnits == UNITS_DEGREES ? RAD_TO_DEG : 1.0);
    
    UTL_MT_Stack stack;
    stack.Push(Array);
    stack.Push(result);
    stack.Push(rad_deg);
    UTL_MT_Execute(cartesian_to_polar_ss1d, stack);
    
    return result;
    }


FloatM2D UTL_CONV::CartesianToPolar (const FloatM2D& Array, const UnitsTypeS& AngleUnits)
    {
    UTL_TRACE_BIFS_MSITE();      
    
    IntM dim1(Array.GetSize(1));
    IntM dim2(Array.GetSize(2));
    FloatM2D result (Array.GetSize(2), Array.GetSize(1));

    if (dim2 != 2)
    {
        UTL_ErrorValueList  value_list;
        value_list.push_back (UTL_ErrorValueInfo("dim2", dim2));
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
                         "CartesianToPolar - "
                         "Array 2D dimension should be (dim2=2,dim1=N)\n"
                         "Format should be [0][Real1,Real2,...RealN](X), [1][Imag1,Imag2,...ImagN](Y)",
                         UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
        return result;
    }

    FloatM rad_deg(AngleUnits == UNITS_DEGREES ? RAD_TO_DEG : 1.0);

    UTL_MT_Stack stack;
    stack.Push(Array);
    stack.Push(result);
    stack.Push(rad_deg);
    stack.Push(dim1);
    stack.Push(dim2);
    UTL_MT_Execute(cartesian_to_polar_ss2d, stack);
    
    return result;
    }


//##############################################################################
//
//    Polar to Cartesian 
//
//##############################################################################

FloatS1D UTL_CONV::PolarToCartesian (const FloatS1D& Array)
    {
    return PolarToCartesian(Array, UNITS_DEGREES);
    }


FloatS2D UTL_CONV::PolarToCartesian (const FloatS2D& Array)
    {
    return PolarToCartesian(Array, UNITS_DEGREES);
    }


FloatM1D UTL_CONV::PolarToCartesian (const FloatM1D& Array)
    {
    return PolarToCartesian(Array, UNITS_DEGREES);
    }


FloatM2D UTL_CONV::PolarToCartesian (const FloatM2D& Array)
    {
    return PolarToCartesian(Array, UNITS_DEGREES);
    }


FloatS1D UTL_CONV::PolarToCartesian (const FloatS1D& Array, const UnitsTypeS& AngleUnits)
    {
    UTL_TRACE_BIFS_SSITE();      
    
    FloatS1D result(Array.GetSize(), 0.0);
    int asize = Array.GetSize();
    double a, r;

    if (asize % 2)
        {
        UTL_ErrorValueList  value_list;
        value_list.push_back (UTL_ErrorValueInfo("Array", FloatS(asize)));
        
        // Report the error:
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Input array size is odd",
                         UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
        return result;
        }
    
    // Obtain pointers to the raw data:
    const double *array_from, *array_to;
          double *result_from, *result_to;
    if ((UTL_SV_Helpers::GetPointers(Array, array_from, array_to)) &&
        (UTL_SV_Helpers::GetPointers(result, result_from, result_to)))
        {
        while ((array_from + 1) < array_to)  // Need 2 values per loop
            {
            r = *array_from++;
            a = *array_from++;
            *result_from++ = r * cos(a * (AngleUnits == UNITS_DEGREES ? DEG_TO_RAD : 1.0));
            *result_from++ = r * sin(a * (AngleUnits == UNITS_DEGREES ? DEG_TO_RAD : 1.0));
            }
        }
    return result;
    }


FloatS2D UTL_CONV::PolarToCartesian (const FloatS2D& Array, const UnitsTypeS& AngleUnits)
    {
    UTL_TRACE_BIFS_SSITE();      
    
    FloatS2D result(Array.GetSize(2), Array.GetSize(1), 0.0);
    double a, r;
    IntS dim1 = Array.GetSize(1);
    IntS dim2 = Array.GetSize(2);

    if (dim2 != 2)
    {
        UTL_ErrorValueList  value_list;
        value_list.push_back (UTL_ErrorValueInfo("dim2", dim2));
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
                         "PolarToCartesian - "
                         "Array 2D dimension should be (dim2=2,dim1=N)\n"
                         "Format should be [0][Magnitude1,Magnitude2,...MagnitudeN], [1][Angle1,Angle2,...AngleN]",
                         UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
        return result;
    }

    // Obtain pointers to the raw data:
    const double *array_from, *array_to;
    const double *array_a, *array_r;
    double *result_from, *result_to;
    double *result_y, *result_x;

    if ((UTL_SV_Helpers::GetPointers(Array, array_from, array_to)) &&
        (UTL_SV_Helpers::GetPointers(result, result_from, result_to)))
        {
        array_r = array_from;
        array_a = array_from + dim1;
        result_x = result_from;
        result_y = result_from + dim1;
        
        for (int iloop = 0; iloop < dim1; iloop++) 
            {
            r = *array_r++;
            a = *array_a++;
            *result_x++ = r * cos(a * (AngleUnits == UNITS_DEGREES ? DEG_TO_RAD : 1.0));
            *result_y++ = r * sin(a * (AngleUnits == UNITS_DEGREES ? DEG_TO_RAD : 1.0));
            }
        }
    return result;
    }


//
// Single site polar to cartesian routines
//
void polar_to_cartesian_ss1d (UTL_MT_StackS& stack)
    {
    double r, a;
    // Pop pointers to the arguments from the stack:
    const double *array_from, *array_to;
    double       *result_from, *result_to;
    double rad_deg = 1.0;

    stack.PopConstFloat (array_from, array_to); 
    stack.PopFloat (result_from, result_to); 
    rad_deg = stack.PopFloatS();

    while ((array_from+1) < array_to)  // Need 2 values per loop
        {
        r = *array_from++;
        a = *array_from++;
        *result_from++ = r * cos(a * rad_deg);
        *result_from++ = r * sin(a * rad_deg);
        }
    }


void polar_to_cartesian_ss2d (UTL_MT_StackS& stack)
    {
    double r, a;
    // Pop pointers to the arguments from the stack:
    const double *array_from, *array_to;
    const double *array_r, *array_a;
    double *result_from, *result_to;
    double *result_x, *result_y;
    double rad_deg = 1.0;
    int    dim1;

    stack.PopConstFloat (array_from, array_to);
    stack.PopFloat (result_from, result_to);
        rad_deg = stack.PopFloatS();
        dim1 = stack.PopIntS();
        stack.PopIntS();

        array_r = array_from;
        array_a = array_from + dim1;
        result_x = result_from;
        result_y = result_from + dim1;
        
        for (int iloop = 0; iloop < dim1; iloop++) 
            {
            r = *array_r++;
            a = *array_a++;
            *result_x++ = r * cos(a * rad_deg);
            *result_y++ = r * sin(a * rad_deg);
            }
        }


FloatM1D UTL_CONV::PolarToCartesian (const FloatM1D& Array, const UnitsTypeS& AngleUnits)
    {
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM1D result (Array.GetSize(), 0.0);
    int asize = Array.GetSize();
    FloatM rad_deg(AngleUnits == UNITS_DEGREES ? DEG_TO_RAD : 1.0);

    if (asize % 2)
        {
        UTL_ErrorValueList  value_list;
        value_list.push_back (UTL_ErrorValueInfo("Array", FloatS(asize)));
        
        // Report the error:
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Input array size is odd",
                         UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
        return result;
        }
    
    UTL_MT_Stack stack;
    stack.Push(Array);
    stack.Push(result);
    stack.Push(rad_deg);
    UTL_MT_Execute(polar_to_cartesian_ss1d, stack);
    
    return result;
    }


FloatM2D UTL_CONV::PolarToCartesian (const FloatM2D& Array, const UnitsTypeS& AngleUnits)
    {
    UTL_TRACE_BIFS_MSITE();      
    
    IntM dim1(Array.GetSize(1));
    IntM dim2(Array.GetSize(2));
    FloatM2D result (Array.GetSize(2), Array.GetSize(1));
    
    if (dim2 != 2)
    {
        UTL_ErrorValueList  value_list;
        value_list.push_back (UTL_ErrorValueInfo("dim2", dim2));
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
                         "PolarToCartesian - "
                         "Array 2D dimension should be (dim2=2,dim1=N)\n"
                         "Format should be [0][Magnitude1,Magnitude2,...MagnitudeN], [1][Angle1,Angle2,...AngleN]",
                         UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
        return result;
    }

    FloatM rad_deg(AngleUnits == UNITS_DEGREES ? DEG_TO_RAD : 1.0);

    UTL_MT_Stack stack;
    stack.Push(Array);
    stack.Push(result);
    stack.Push(rad_deg);
    stack.Push(dim1);
    stack.Push(dim2);
    UTL_MT_Execute(polar_to_cartesian_ss2d, stack);
    
    return result;
    }


//##############################################################################
//
//    Array to List
//
//##############################################################################

IntSL UTL_CONV::ArrayToList (const IntS1D& Array)
    {
    UTL_TRACE_BIFS_SSITE();      
    
    int asize = Array.GetSize();
    IntSL result(asize, 0);
    const int *array_from, *array_to;

    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
        for (int iloop = 0; array_from < array_to; iloop++ )
            result[iloop] = *array_from++;
        }
    return result;
    }


//
// Single site array to list
//
void array_to_list_int_ss (UTL_MT_StackS& stack)
    {
    // Pop pointers to the arguments from the stack:
    const int *array_from, *array_to;
    
    stack.PopConstInt(array_from, array_to); 
    IntSL &result = stack.PopIntSL();

    for (int iloop = 0; array_from < array_to; iloop++ )
        result[iloop] = *array_from++;
    }

IntML UTL_CONV::ArrayToList (const IntM1D& Array)
    {
    UTL_TRACE_BIFS_MSITE();      
    
    int asize = Array.GetSize();
    IntML result(asize, 0);
    
    UTL_MT_Stack stack;
    stack.Push(Array);
    stack.Push(result);
    UTL_MT_Execute(array_to_list_int_ss, stack);
    
    return result;
    }


UnsignedSL UTL_CONV::ArrayToList (const UnsignedS1D& Array)
    {
    UTL_TRACE_BIFS_SSITE();      
    
    int asize = Array.GetSize();
    UnsignedSL result(asize, 0);
    const unsigned *array_from, *array_to;

    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
        for (int iloop = 0; array_from < array_to; iloop++ )
            result[iloop] = *array_from++;
        }
    return result;
    }


//
// Single site array to list
//
void array_to_list_unsigned_ss (UTL_MT_StackS& stack)
    {
    // Pop pointers to the arguments from the stack:
    const unsigned *array_from, *array_to;

    stack.PopConstUnsigned(array_from, array_to); 
    UnsignedSL &result = stack.PopUnsignedSL();

    for (int iloop = 0; array_from < array_to; iloop++ )
        result[iloop] = *array_from++;
    }

UnsignedML UTL_CONV::ArrayToList (const UnsignedM1D& Array)
    {
    UTL_TRACE_BIFS_MSITE();      
    
    int asize = Array.GetSize();
    UnsignedML result(asize, 0);
    
    UTL_MT_Stack stack;
    stack.Push(Array);
    stack.Push(result);
    UTL_MT_Execute(array_to_list_unsigned_ss, stack);
    
    return result;
    }


FloatSL UTL_CONV::ArrayToList (const FloatS1D& Array)
    {
    UTL_TRACE_BIFS_SSITE();      
    
    int asize = Array.GetSize();
    FloatSL result(asize, 0);
    const double *array_from, *array_to;

    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
        for (int iloop = 0; array_from < array_to; iloop++ )
            result[iloop] = *array_from++;
        }
    return result;
    }


//
// Single site array to list
//
void array_to_list_float_ss (UTL_MT_StackS& stack)
    {
    // Pop pointers to the arguments from the stack:
    const double *array_from, *array_to;

    stack.PopConstFloat (array_from, array_to); 
    FloatSL &result = stack.PopFloatSL();

    for (int iloop = 0; array_from < array_to; iloop++)  
        result[iloop] = *array_from++;
    }

FloatML UTL_CONV::ArrayToList (const FloatM1D& Array)
    {
    UTL_TRACE_BIFS_MSITE();      
    
    int asize = Array.GetSize();
    FloatML result(asize, 0);
    
    UTL_MT_Stack stack;
    stack.Push(Array);
    stack.Push(result);
    UTL_MT_Execute(array_to_list_float_ss, stack);
    
    return result;
    }


StringSL UTL_CONV::ArrayToList (const StringS1D& Array)
    {
    UTL_TRACE_BIFS_SSITE();      
    
    int asize = Array.GetSize();
    StringSL result(asize, 0);

    for (int iloop = 0; iloop < asize ; iloop++ )
        result[iloop] = Array[iloop];
    
    return result;
    }


//
// Single site array to list
//
void array_to_list_string_ss (UTL_MT_StackS& stack)
    {
    const StringS1D array = stack.PopConstStringS1D(); 
    StringSL &result = stack.PopStringSL(); 

    int asize = array.GetSize();

    for (int iloop = 0; iloop < asize; iloop++)  
        result[iloop] = array[iloop];
    }

StringML UTL_CONV::ArrayToList (const StringM1D& Array)
    {
    UTL_TRACE_BIFS_MSITE();      
    
    int asize = Array.GetSize();
    StringML result(asize, 0);
    
    UTL_MT_Stack stack;
    stack.Push(Array);
    stack.Push(result);
    UTL_MT_Execute(array_to_list_string_ss, stack);
    
    return result;
    }


//##############################################################################
//
//    List to Array
//
//##############################################################################

IntS1D UTL_CONV::ListToArray (const IntSL& List)
    {
    UTL_TRACE_BIFS_SSITE();      
    
    int asize = List.GetSize();
    IntS1D result(asize, 0);
    int *result_from, *result_to;

    if (UTL_SV_Helpers::GetPointers(result, result_from, result_to))
        {
        for (int iloop = 0; result_from < result_to; iloop++ )
            *result_from++ = List[iloop];
        }
    return result;
    }


//
// Single site list to array
//
void list_to_array_int_ss (UTL_MT_StackS& stack)
    {
    // Pop pointers to the arguments from the stack:
    int *result_from, *result_to;
    
    const IntSL &list = stack.PopConstIntSL(); 
    stack.PopInt(result_from, result_to);

    /* The array size may be greater than the list size */
    int lsize = list.GetSize();

    for (int iloop = 0; iloop < lsize ; iloop++ )
        *result_from++ = list[iloop];
    }

IntM1D UTL_CONV::ListToArray (const IntML& List)
    {
    UTL_TRACE_BIFS_MSITE();      
    
    IntM asize = List.GetSize();
    int rsize = 0;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        if (asize[*si1] > rsize)
            rsize = asize[*si1];
        }

    IntM1D result(rsize, 0);
    
    UTL_MT_Stack stack;
    stack.Push(List);
    stack.Push(result);
    UTL_MT_Execute(list_to_array_int_ss, stack);
    
    return result;
    }


UnsignedS1D UTL_CONV::ListToArray (const UnsignedSL& List)
    {
    UTL_TRACE_BIFS_SSITE();      
    
    int asize = List.GetSize();
    UnsignedS1D result(asize, 0);
    unsigned *result_from, *result_to;

    if (UTL_SV_Helpers::GetPointers(result, result_from, result_to))
        {
        for (int iloop = 0; result_from < result_to; iloop++ )
            *result_from++ = List[iloop];
        }
    return result;
    }


//
// Single site list to array
//
void list_to_array_unsigned_ss (UTL_MT_StackS& stack)
    {
    // Pop pointers to the arguments from the stack:
    unsigned *result_from, *result_to;
    
    const UnsignedSL &list = stack.PopConstUnsignedSL(); 
    stack.PopUnsigned(result_from, result_to);

    /* The array size may be greater than the list size */
    int lsize = list.GetSize();

    for (int iloop = 0; iloop < lsize ; iloop++ )
        *result_from++ = list[iloop];
    }

UnsignedM1D UTL_CONV::ListToArray (const UnsignedML& List)
    {
    UTL_TRACE_BIFS_MSITE();      
    
    UnsignedM asize = List.GetSize();
    unsigned rsize = 0;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        if (asize[*si1] > rsize)
            rsize = asize[*si1];
        }

    UnsignedM1D result(rsize, 0);
    
    UTL_MT_Stack stack;
    stack.Push(List);
    stack.Push(result);
    UTL_MT_Execute(list_to_array_unsigned_ss, stack);
    
    return result;
    }


FloatS1D UTL_CONV::ListToArray (const FloatSL& List)
    {
    UTL_TRACE_BIFS_SSITE();      
    
    int asize = List.GetSize();
    FloatS1D result(asize, 0);
    double *result_from, *result_to;

    if (UTL_SV_Helpers::GetPointers(result, result_from, result_to))
        {
        for (int iloop = 0; result_from < result_to; iloop++ )
            *result_from++ = List[iloop];
        }
    return result;
    }


//
// Single site list to array
//
void list_to_array_float_ss (UTL_MT_StackS& stack)
    {
    // Pop pointers to the arguments from the stack:
    double *result_from, *result_to;
    
    const FloatSL &list = stack.PopConstFloatSL(); 
    stack.PopFloat (result_from, result_to);

    /* The array size may be greater than the list size */
    int lsize = list.GetSize();

    for (int iloop = 0; iloop < lsize ; iloop++ )
        *result_from++ = list[iloop];
    }

FloatM1D UTL_CONV::ListToArray (const FloatML& List)
    {
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM asize = List.GetSize();
    int rsize = 0;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        if (asize[*si1] > rsize)
            rsize = asize[*si1];
        }

    FloatM1D result(rsize, 0);
    
    UTL_MT_Stack stack;
    stack.Push(List);
    stack.Push(result);
    UTL_MT_Execute(list_to_array_float_ss, stack);
    
    return result;
    }


StringS1D UTL_CONV::ListToArray (const StringSL& List)
    {
    UTL_TRACE_BIFS_SSITE();      
    
    int asize = List.GetSize();
    StringS1D result(asize, 0);

    for (int iloop = 0; iloop < asize ; iloop++ )
        result[iloop] = List[iloop];

    return result;
    }


//
// Single site list to array
//
void list_to_array_string_ss (UTL_MT_StackS& stack)
    {
    // Pop pointers to the arguments from the stack:
    const StringSL &list = stack.PopConstStringSL(); 
    StringS1D &result = stack.PopStringS1D();

    /* The array size may be greater than the list size */
    int lsize = list.GetSize();

    for (int iloop = 0; iloop < lsize ; iloop++ )
        result[iloop] = list[iloop];
    }

StringM1D UTL_CONV::ListToArray (const StringML& List)
    {
    UTL_TRACE_BIFS_MSITE();      
    
    IntM asize = List.GetSize();
    int rsize = 0;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        if (asize[*si1] > rsize)
            rsize = asize[*si1];
        }

    StringM1D result(rsize, 0);
    
    UTL_MT_Stack stack;
    stack.Push(List);
    stack.Push(result);
    UTL_MT_Execute(list_to_array_string_ss, stack);
    
    return result;
    }


//##############################################################################
//
//    FlipBits
//
//##############################################################################

unsigned int UTL_CONV::FlipBits (unsigned int Value)
{
	UnsignedS SVal( Value );

    return(FlipBits(SVal, 31, 0));
}


UnsignedS UTL_CONV::FlipBits (const UnsignedS& Value)
    {
    return(FlipBits(Value, 31, 0));
    }


UnsignedS1D UTL_CONV::FlipBits (const UnsignedS1D& Value)
    {
    return(FlipBits(Value, 31, 0));
    }


UnsignedS2D UTL_CONV::FlipBits (const UnsignedS2D& Value)
    {
    return(FlipBits(Value, 31, 0));
    }


#ifdef ENABLE_3D
UnsignedS3D UTL_CONV::FlipBits (const UnsignedS3D& Value)
    {
    return(FlipBits(Value, 31, 0));
    }
#endif


UnsignedM UTL_CONV::FlipBits (const UnsignedM& Value)
    {
    return(FlipBits(Value, 31, 0));
    }


UnsignedM1D UTL_CONV::FlipBits (const UnsignedM1D& Value)
    {
    return(FlipBits(Value, 31, 0));
    }


UnsignedM2D UTL_CONV::FlipBits (const UnsignedM2D& Value)
    {
    return(FlipBits(Value, 31, 0));
    }


#ifdef ENABLE_3D
UnsignedM3D UTL_CONV::FlipBits (const UnsignedM3D& Value)
    {
    return(FlipBits(Value, 31, 0));
    }
#endif


//
// Check MSB and LSB boundary conditions 
//
static bool checkFlipBitsMSBLSB(const UnsignedS& MSB, const UnsignedS& LSB)
    {
	bool ret = true;
	unsigned nbits = 8 * sizeof(unsigned);
	if (MSB <= LSB)
	    {
        UTL_ErrorValueList  value_list;
        value_list.push_back (UTL_ErrorValueInfo("MSB", MSB));
        value_list.push_back (UTL_ErrorValueInfo("LSB", LSB));
        UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, "MSB must be greater of LSB", 
                         UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
        ret = false;
	    }
    /* Check MSB boundary conditions */
    if (MSB > (nbits - 1) || MSB < 1)
        {
        UTL_ErrorValueList  value_list;
        value_list.push_back (UTL_ErrorValueInfo("MSB", MSB));
        value_list.push_back (UTL_ErrorValueInfo("Min constraint", IntS(1)));
        value_list.push_back (UTL_ErrorValueInfo("Max constraint", IntS(nbits - 1)));
        UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, "MSB out of range", 
                         UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
        ret = false;
        }

    /* Check LSB boundary conditions */
    if (LSB > (nbits - 2))
        {
        UTL_ErrorValueList  value_list;
        value_list.push_back (UTL_ErrorValueInfo("LSB", LSB));
        value_list.push_back (UTL_ErrorValueInfo("Min constraint", IntS(0)));
        value_list.push_back (UTL_ErrorValueInfo("Max constraint", IntS(nbits - 2)));
        UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, "LSB out of range", 
                         UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
        ret = false;
        }
    return ret;
}


UnsignedS UTL_CONV::FlipBits (const UnsignedS& Value, const UnsignedS& MSB, const UnsignedS& LSB)
    {
    UTL_TRACE_BIFS_SSITE();

    UnsignedS result = 0;

    // Check MSB, LSB values
    if (!checkFlipBitsMSBLSB(MSB,LSB))
        return Value;

    int shift;
    unsigned  var, tmp, mmask, lmask, midx, lidx, init_mask;

    init_mask = ( ( ~(unsigned)0 << MSB ) << 1 ) | ~( ~(unsigned)0 << LSB );
    var = Value;
    tmp = var & init_mask;
    
    // iterate through bits
    for (midx = MSB, lidx = LSB, mmask = (1 << midx), lmask = (1 << lidx);  (shift = midx - lidx) >= 0;  midx--, lidx++, mmask >>= 1, lmask <<= 1)
        {
        tmp |= ( var & mmask ) >> shift;
        tmp |= ( var & lmask ) << shift;
        }
    result = tmp;
    return result;
    }


UnsignedS1D UTL_CONV::FlipBits (const UnsignedS1D& Value, const UnsignedS& MSB, const UnsignedS& LSB)
    {
    UTL_TRACE_BIFS_SSITE();      
    
    UnsignedS1D result (Value.GetSize(), 0);

    // Check MSB, LSB values
    if (!checkFlipBitsMSBLSB(MSB,LSB))
        return Value;

    int shift;
    unsigned  var, tmp, mmask, lmask, midx, lidx, init_mask;

    const unsigned *value_from, *value_to;
    unsigned       *result_from, *result_to;

    init_mask = ( ( ~(unsigned)0 << MSB ) << 1 ) | ~( ~(unsigned)0 << LSB );

    if ((UTL_SV_Helpers::GetPointers(Value, value_from, value_to)) &&
        (UTL_SV_Helpers::GetPointers(result, result_from, result_to)))
        {
        while (value_from < value_to)
            {
            var = *value_from++;
            tmp = var & init_mask;
            
            // iterate through bits
            for (midx = MSB, lidx = LSB, mmask = (1 << midx), lmask = (1 << lidx); (shift = midx - lidx) >= 0; midx--, lidx++, mmask >>= 1, lmask <<= 1)
    			{
            	tmp |= ( var & mmask ) >> shift;
            	tmp |= ( var & lmask ) << shift;
                }
            *result_from++ = tmp;
            }
        }
    return result;
    }


UnsignedS2D UTL_CONV::FlipBits (const UnsignedS2D& Value, const UnsignedS& MSB, const UnsignedS& LSB)
    {
    UTL_TRACE_BIFS_SSITE();      
    
    UnsignedS2D result (Value.GetSize(2), Value.GetSize(1), 0);

    // Check MSB, LSB values
    if (!checkFlipBitsMSBLSB(MSB,LSB))
        return Value;

    int shift;
    unsigned  var, tmp, mmask, lmask, midx, lidx, init_mask;

    const unsigned *value_from, *value_to;
    unsigned       *result_from, *result_to;

    init_mask = ( ( ~(unsigned)0 << MSB ) << 1 ) | ~( ~(unsigned)0 << LSB );

    if ((UTL_SV_Helpers::GetPointers(Value, value_from, value_to)) &&
        (UTL_SV_Helpers::GetPointers(result, result_from, result_to)))
        {
        while (value_from < value_to)
            {
            var = *value_from++;
            tmp = var & init_mask;
            
            // iterate through bits
            for (midx = MSB, lidx = LSB, mmask = (1 << midx), lmask = (1 << lidx); (shift = midx - lidx) >= 0; midx--, lidx++, mmask >>= 1, lmask <<= 1)
    			{
            	tmp |= ( var & mmask ) >> shift;
            	tmp |= ( var & lmask ) << shift;
                }
            *result_from++ = tmp;
            }
        }
    return result;
    }


#ifdef ENABLE_3D
UnsignedS3D UTL_CONV::FlipBits (const UnsignedS3D& Value, const UnsignedS& MSB, const UnsignedS& LSB)
    {
    UTL_TRACE_BIFS_SSITE();      
    
    UnsignedS3D result (Value.GetSize(3), Value.GetSize(2), Value.GetSize(1), 0);

    // Check MSB, LSB values
    if (!checkFlipBitsMSBLSB(MSB,LSB))
        return Value;

    int shift;
    unsigned  var, tmp, mmask, lmask, midx, lidx, init_mask;

    const unsigned *value_from, *value_to;
    unsigned       *result_from, *result_to;

    init_mask = ( ( ~(unsigned)0 << MSB ) << 1 ) | ~( ~(unsigned)0 << LSB );

    if ((UTL_SV_Helpers::GetPointers(Value, value_from, value_to)) &&
        (UTL_SV_Helpers::GetPointers(result, result_from, result_to)))
        {
        while (value_from < value_to)
            {
            var = *value_from++;
            tmp = var & init_mask;
            
            // iterate through bits
            for (midx = MSB, lidx = LSB, mmask = (1 << midx), lmask = (1 << lidx); (shift = midx - lidx) >= 0; midx--, lidx++, mmask >>= 1, lmask <<= 1)
    			{
            	tmp |= ( var & mmask ) >> shift;
            	tmp |= ( var & lmask ) << shift;
                }
            *result_from++ = tmp;
            }
        }
    return result;
    }
#endif


UnsignedM UTL_CONV::FlipBits (const UnsignedM& Value, const UnsignedS& MSB, const UnsignedS& LSB)
    {
    UTL_TRACE_BIFS_MSITE();      
    
    UnsignedM result(0);

    // Check MSB, LSB values
    if (!checkFlipBitsMSBLSB(MSB,LSB))
        return Value;

    int shift;
    unsigned  var, tmp, mmask, lmask, midx, lidx, init_mask;

    init_mask = ( ( ~(unsigned)0 << MSB ) << 1 ) | ~( ~(unsigned)0 << LSB );

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        var = Value[*si1];
        tmp = var & init_mask;
        
        // iterate through bits
        for (midx = MSB, lidx = LSB, mmask = (1 << midx), lmask = (1 << lidx); (shift = midx - lidx) >= 0; midx--, lidx++, mmask >>= 1, lmask <<= 1)
            {
            tmp |= ( var & mmask ) >> shift;
            tmp |= ( var & lmask ) << shift;
            }
        result[*si1] = tmp;
        }
    return result;
    }


//
// Single site FlipBits routine
//
void FlipBitsUnsigned_ss (UTL_MT_StackS& stack)
    {
    // Pop pointers to the arguments from the stack:
    const unsigned *value_from, *value_to;
    unsigned       *result_from, *result_to;
    int shift;
    unsigned var, tmp, mmask, lmask, midx, lidx, init_mask;
    UnsignedS LSB, MSB;

    // Pop pointers to the arguments from the stack:
    stack.PopConstUnsigned(value_from, value_to);
        MSB = stack.PopUnsignedS();
        LSB = stack.PopUnsignedS();
    stack.PopUnsigned(result_from, result_to);
    init_mask = ( ( ~(unsigned)0 << MSB ) << 1 ) | ~( ~(unsigned)0 << LSB );

    while (value_from < value_to)
                {
                var = (unsigned)(*value_from++);
    	tmp = var & init_mask;
                
        // iterate through bits
        for (midx = MSB, lidx = LSB, mmask = (1 << midx), lmask = (1 << lidx); (shift = midx - lidx) >= 0; midx--, lidx++, mmask >>= 1, lmask <<= 1)
			{
        	tmp |= ( var & mmask ) >> shift;
        	tmp |= ( var & lmask ) << shift;
            }
        *result_from++ = tmp;
        }
    }

UnsignedM1D UTL_CONV::FlipBits (const UnsignedM1D& Value, const UnsignedS& MSB, const UnsignedS& LSB)
    {
    UTL_TRACE_BIFS_MSITE();      
    
    UnsignedM1D result(Value.GetSize(), 0);

    UnsignedM mMSB(MSB);
    UnsignedM mLSB(LSB);
    
    // Check MSB, LSB values
    if (!checkFlipBitsMSBLSB(MSB,LSB))
        return Value;

    UTL_MT_Stack stack;
    stack.Push(Value);
    stack.Push(mMSB);
    stack.Push(mLSB);
    stack.Push(result);
    UTL_MT_Execute(FlipBitsUnsigned_ss, stack);
    
    return result;
    }


UnsignedM2D UTL_CONV::FlipBits (const UnsignedM2D& Value, const UnsignedS& MSB, const UnsignedS& LSB)
    {
    UTL_TRACE_BIFS_MSITE();      
    
    UnsignedM2D result (Value.GetSize(2), Value.GetSize(1), 0);

    UnsignedM mMSB(MSB);
    UnsignedM mLSB(LSB);
    
    // Check MSB, LSB values
    if (!checkFlipBitsMSBLSB(MSB,LSB))
        return Value;

    UTL_MT_Stack stack;
    stack.Push(Value);
    stack.Push(mMSB);
    stack.Push(mLSB);
    stack.Push(result);
    UTL_MT_Execute(FlipBitsUnsigned_ss, stack);
    
    return result;
    }


#ifdef ENABLE_3D
UnsignedM3D UTL_CONV::FlipBits (const UnsignedM3D& Value, const UnsignedS& MSB, const UnsignedS& LSB)
    {
    UTL_TRACE_BIFS_MSITE();      
    
    UnsignedM3D result (Value.GetSize(3), Value.GetSize(2), Value.GetSize(1), 0);

    UnsignedM mMSB = MSB;
    UnsignedM mLSB = LSB;
    
    // Check MSB, LSB values
    if (!checkFlipBitsMSBLSB(MSB,LSB))
        return Value;

    UTL_MT_Stack stack;
    stack.Push(Value);
    stack.Push(mMSB);
    stack.Push(mLSB);
    stack.Push(result);
    UTL_MT_Execute(FlipBitsUnsigned_ss, stack);
    
    return result;
    }
#endif


//##############################################################################
//
//    Pack Words
//
//##############################################################################

UnsignedS1D UTL_CONV::PackWords (const UnsignedS1D& Array)
    {
    return(PackWords(Array, BIG_ENDIAN));
    }


UnsignedM1D UTL_CONV::PackWords (const UnsignedM1D& Array)
    {
    return(PackWords(Array, BIG_ENDIAN));
    }


UnsignedS1D UTL_CONV::PackWords (const UnsignedS1D& Array, const EndianTypeS& EndianType)
    {
    UTL_TRACE_BIFS_SSITE();      
    
    unsigned asize = Array.GetSize();
    unsigned a, b;
    
    if (asize % 2)
        {
        UTL_ErrorValueList  Value_list;
        Value_list.push_back (UTL_ErrorValueInfo("Array", IntS(asize)));
        
        // Report the error:
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Input Array size is odd",
                         UTL_VOID, NO_SITES, Value_list, __FILE__, __LINE__);
        }

    UnsignedS1D result(asize/2, 0);
    
    // Obtain pointers to the raw data:
    const unsigned *array_from, *array_to;
          unsigned *result_from, *result_to;
    if ((UTL_SV_Helpers::GetPointers(Array, array_from, array_to)) &&
        (UTL_SV_Helpers::GetPointers(result, result_from, result_to)))
        {
        while ((array_from + 1) < array_to)  // Need 2 Arrays per loop
            {
            a = (unsigned)(*array_from++);
            b = (unsigned)(*array_from++);
            if (EndianType == BIG_ENDIAN)
                *result_from++ = (a << 16) | (b & 0xffff);
            else
                *result_from++ = (b << 16) | (a & 0xffff);
            }
        }
    return result;
    }


//
// Single site PackWords routine
//
void PackWordsUnsigned_ss (UTL_MT_StackS& stack)
    {
    // Pop pointers to the arguments from the stack:
    const unsigned *array_from, *array_to;
    unsigned       *result_from, *result_to;
    unsigned a, b, endian;

    // Pop pointers to the arguments from the stack:
    stack.PopConstUnsigned(array_from, array_to);
    endian = stack.PopUnsignedS();
    stack.PopUnsigned(result_from, result_to);

    while ((array_from + 1) < array_to)  // Need 2 Arrays per loop
		{
    	a = (unsigned)(*array_from++);
    	b = (unsigned)(*array_from++);
    	if (endian)
    		*result_from++ = (a << 16) | (b & 0xffff);
    	else
    		*result_from++ = (b << 16) | (a & 0xffff);
        }
    }

UnsignedM1D UTL_CONV::PackWords (const UnsignedM1D& Array, const EndianTypeS& EndianType)
    {
    UTL_TRACE_BIFS_MSITE();      
    
    unsigned asize = Array.GetSize();
    UnsignedM endian;
    
    if (asize % 2)
        {
        UTL_ErrorValueList  Value_list;
        Value_list.push_back (UTL_ErrorValueInfo("Array", IntS(asize)));
        
        // Report the error:
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Input Array size is odd",
                         UTL_VOID, NO_SITES, Value_list, __FILE__, __LINE__);
        }

    UnsignedM1D result(asize/2, 0);

    endian = (EndianType == BIG_ENDIAN) ? 1 : 0;
    
    UTL_MT_Stack stack;
    stack.Push(Array);
    stack.Push(endian);
    stack.Push(result);
    UTL_MT_Execute(PackWordsUnsigned_ss, stack);
    
    return result;
    }


//##############################################################################
//
//    UnPack Words
//
//##############################################################################

UnsignedS1D UTL_CONV::UnpackWords (const UnsignedS1D& Array)
    {
    return(UnpackWords(Array, BIG_ENDIAN));
    }


UnsignedM1D UTL_CONV::UnpackWords (const UnsignedM1D& Array)
    {
    return(UnpackWords(Array, BIG_ENDIAN));
    }


UnsignedS1D UTL_CONV::UnpackWords (const UnsignedS1D& Array, const EndianTypeS& EndianType)
    {
    UTL_TRACE_BIFS_SSITE();      
    
    unsigned asize = Array.GetSize();
    unsigned val;
    
    UnsignedS1D result(asize * 2, 0);
    
    // Obtain pointers to the raw data:
    const unsigned *array_from, *array_to;
          unsigned *result_from, *result_to;
    if ((UTL_SV_Helpers::GetPointers(Array, array_from, array_to)) &&
        (UTL_SV_Helpers::GetPointers(result, result_from, result_to)))
        {
        while (array_from < array_to) 
            {
            val = (unsigned)(*array_from++);
            if (EndianType == BIG_ENDIAN)
                {
                *result_from++ = val >> 16;
                *result_from++ = val  & 0xffff;
                }
            else
                {
                *result_from++ = val  & 0xffff;
                *result_from++ = val >> 16;
                }
            }
        }
    return result;
    }


//
// Single site UnpackWords routine
//
void UnpackWordsUnsigned_ss (UTL_MT_StackS& stack)
    {
    // Pop pointers to the arguments from the stack:
    const unsigned *array_from, *array_to;
    unsigned *result_from, *result_to;
    unsigned endian, val;

    // Pop pointers to the arguments from the stack:
    stack.PopConstUnsigned(array_from, array_to);
    endian = stack.PopUnsignedS();
    stack.PopUnsigned(result_from, result_to);
            while (array_from < array_to) 
		{
                val = (unsigned)(*array_from++);
                if (endian)
                    {
                    *result_from++ = val >> 16;
                    *result_from++ = val  & 0xffff;
                    }
                else
                    {
                    *result_from++ = val  & 0xffff;
                    *result_from++ = val >> 16;
            }
        }
    }

UnsignedM1D UTL_CONV::UnpackWords (const UnsignedM1D& Array, const EndianTypeS& EndianType)
    {
    UTL_TRACE_BIFS_MSITE();      
    
    unsigned asize = Array.GetSize();
    UnsignedM endian;
    
    UnsignedM1D result(asize * 2, 0);

    endian = (EndianType == BIG_ENDIAN) ? 1 : 0;
    
    UTL_MT_Stack stack;
    stack.Push(Array);
    stack.Push(endian);
    stack.Push(result);
    UTL_MT_Execute(UnpackWordsUnsigned_ss, stack);
    
    return result;
    }


//##############################################################################
//
//    Volts To dBm
//
//##############################################################################

FloatS UTL_CONV::VoltsTodBm (const FloatS& Volts, const FloatS& Impedance)
{
	// result dBm = 20.0 * log( Volts [V]/sqr(Impedance [ohms]*.001 [W]) )

	UTL_TRACE_BIFS_SSITE();

	FloatS result(0);
	double temp_result;
	bool valid_values = true;

	// Valid domain for Impedance > 0  
	if (Impedance <=0)
	{
		UTL_ErrorValueList value_list;
		value_list.push_back (UTL_ErrorValueInfo("Impedance", Impedance));
		UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, "Impedance is non-positive in VoltsTodBm() call",
					     UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
		valid_values = false;
	}

	// Valid domain for Volts > 0
	if (Volts <= 0)
	{
		UTL_ErrorValueList value_list;
		value_list.push_back (UTL_ErrorValueInfo("Volts", Volts));
		UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, "Volts is non-positive in VoltsTodBm() call",
				 UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
		valid_values = false;
	}

	if (valid_values)
	{
		temp_result = sqrt(Impedance * .001);
		result = 20.0 * log10(Volts / temp_result);
	}
	return result; 
}


FloatS1D UTL_CONV::VoltsTodBm (const FloatS1D& Volts, const FloatS& Impedance)
{
	// result dBm = 20.0 * log( Volts [V]/sqr(Impedance [ohms]*1 [mW]) )

	UTL_TRACE_BIFS_SSITE();

	int asize = Volts.GetSize();
	FloatS1D result(asize);
	double temp_result;
	bool valid_values = true;

	// Valid domain for Impedance > 0
	if (Impedance <= 0)
	{
		UTL_ErrorValueList value_list;
		value_list.push_back (UTL_ErrorValueInfo("Impedance", Impedance));
		UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, "Impedance is non-positive in VoltsTodBm() call",
					     UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
		valid_values = false;
		temp_result = 0.0;
	}
	else
		temp_result = sqrt(Impedance * .001);

	for (int loop = 0; loop < asize; loop++)
	{
		// Valid domain for Volts > 0
		if (Volts[loop] <= 0)
		{
			UTL_ErrorValueList value_list;
            value_list.push_back (UTL_ErrorValueInfo("FloatS1D: [index]", IntS(loop)));
			value_list.push_back (UTL_ErrorValueInfo("Volts", FloatS(Volts[loop])));
			UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, "Volts is non-positive in VoltsTodBm() call",
						     UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
			result[loop] = 0;
		}
		else
			if (valid_values)
				result[loop] = 20.0 * log10(Volts[loop] / temp_result);
			else
				result[loop] = 0;
	}
	return result;
}


FloatS2D UTL_CONV::VoltsTodBm (const FloatS2D& Volts, const FloatS& Impedance)
{
	// result dBm = 20.0 * log( Volts [V]/sqr(Impedance [ohms]*1 [mW]) )

	UTL_TRACE_BIFS_SSITE();

	int asize = Volts.GetSize(1);
	int asize2 = Volts.GetSize(2);
	FloatS2D result(asize2, asize);
	double temp_result;
	bool valid_values = true;

	// Valid domain for Impedance > 0
	if (Impedance <=0)
	{
		UTL_ErrorValueList value_list;
		value_list.push_back (UTL_ErrorValueInfo("Impedance", Impedance));
		UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, "Impedance is non-positive in VoltsTodBm() call",
			 UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
		valid_values = false;
		temp_result = 0.0;
	}
	else
		temp_result = sqrt(Impedance * .001);

	for (int loop2 = 0; loop2 < asize2; loop2++)
	{
		for (int loop = 0; loop < asize; loop++)
		{
			// Valid domain for Volts > 0
			if (Volts[loop2][loop] <= 0)
			{
				UTL_ErrorValueList value_list;
                value_list.push_back (UTL_ErrorValueInfo("FloatS2D: [ ][index1]", IntS(loop)));
                value_list.push_back (UTL_ErrorValueInfo("          [index2][ ]", IntS(loop2)));
				value_list.push_back (UTL_ErrorValueInfo("Volts", FloatS(Volts[loop2][loop])));
				UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, "Volts is non-positive in VoltsTodBm() call",
					 UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
				result[loop2][loop] = 0;
			}
			else
				if (valid_values)
					result[loop2][loop] = 20.0 * log10(Volts[loop2][loop] / temp_result);
				else
					result[loop2][loop] = 0;
		}
	}
	return result;
}


#ifdef ENABLE_3D
FloatS3D UTL_CONV::VoltsTodBm (const FloatS3D& Volts, const FloatS& Impedance)
{
	// result dBm = 20.0 * log( Volts [V]/sqr(Impedance [ohms]*1 [mW]) )
	UTL_TRACE_BIFS_SSITE();

	int asize = Volts.GetSize(1);
	int asize2 = Volts.GetSize(2);
	int asize3 = Volts.GetSize(3);
	FloatS3D result(asize3, asize2, asize);
	double temp_result;
	bool valid_values = true;

	// Valid domain for Impedance > 0
	if (Impedance <=0)
	{
		UTL_ErrorValueList value_list;
		value_list.push_back (UTL_ErrorValueInfo("Impedance", Impedance));
		UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, "Impedance is non-positive in VoltsTodBm() call",
					     UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
		valid_values = false;
	}
	else
		temp_result = sqrt(Impedance * .001);

	for (int loop3; loop3 < asize3; loop3++)
	{
		for (int loop2; loop2 < asize2; loop2++)
		{
			for (int loop = 0; loop < asize; loop++)
			{
				// Valid domain for Volts  > 0
				if (Volts[loop3][loop2][loop] <= 0)
				{
					UTL_ErrorValueList value_list;
                    value_list.push_back (UTL_ErrorValueInfo("FloatS3D: [ ][ ][index1]", IntS(loop)));
                    value_list.push_back (UTL_ErrorValueInfo("          [ ][index2][ ]", IntS(loop2)));
                    value_list.push_back (UTL_ErrorValueInfo("          [index3][ ][ ]", IntS(loop3)));
					value_list.push_back (UTL_ErrorValueInfo("Volts", FloatS(Volts[loop3][loop2][loop])));
					UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, "Volts is non-positive in VoltsTodBm() call",
						 UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
					result[loop3][loop2][loop] = 0;
				}
				else
					if (valid_values)
						result[loop3][loop2][loop] = 20.0 * log10(Volts[loop3][loop2][loop] / temp_result);
					else
						result[loop3][loop2][loop] = 0;
			}
		}
	}
	return result;
}
#endif


FloatM UTL_CONV::VoltsTodBm (const FloatM& Volts, const FloatM& Impedance)
{
	// result dBm = 20.0 * log( Volts [V]/sqr(Impedance [ohms]*1 [mW]) )
	UTL_TRACE_BIFS_MSITE();
	
	FloatM result(0);
	double temp_result;
	bool valid_values;

	for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		// Valid domain for Impedance > 0  
		if (Impedance[*si1] <=0)
		{
			UTL_ErrorValueList value_list;
			value_list.push_back (UTL_ErrorValueInfo("Impedance", Impedance[*si1]));
			UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, "Impedance is non-positive in VoltsTodBm() call",
					         UTL_VOID, *si1, value_list, __FILE__, __LINE__);
			valid_values = false;
		}
		else
			valid_values = true;

		// Valid domain for Volts > 0
		if (Volts[*si1] <= 0)
		{
			UTL_ErrorValueList value_list;
			value_list.push_back (UTL_ErrorValueInfo("Volts", FloatS(Volts[*si1])));
			UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, "Volts is non-positive in VoltsTodBm() call",
				 UTL_VOID, *si1, value_list, __FILE__, __LINE__);
			valid_values = false;
		}

		if (valid_values)
		{
			temp_result = sqrt(Impedance[*si1] * .001);
			result[*si1] = 20.0 * log10(Volts[*si1] / temp_result);
		}
	}
	return result;
}


void volts_to_dBm_ss (UTL_MT_StackS& stack)
{
	const double *volts_from, *volts_to;
	double *result_from, *result_to;
	double temp_result, temp_volts;
	bool valid_values = true;

	stack.PopConstFloat (volts_from, volts_to);
    const FloatS &Impedance = stack.PopConstFloatS();
	stack.PopFloat (result_from, result_to);

	// Valid domain for Impedance > 0
	if (Impedance <=0)
	{
		UTL_ErrorValueList value_list;
		value_list.push_back (UTL_ErrorValueInfo("Impedance", Impedance));
		UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, "Impedance is non-positive",
					     UTL_VOID, stack.GetSite(), value_list, __FILE__, __LINE__);
		valid_values = false;
		temp_result = 0.0;
	}
	else
		temp_result = sqrt(Impedance * .001);

	for (int global_index = 0; volts_from < volts_to; volts_from++, result_from++, global_index++)
	{
		temp_volts = *volts_from;

		// Valid domain for Volts > 0
		if (temp_volts <= 0)
		{
			UTL_ErrorValueList value_list;
			value_list.push_back (UTL_ErrorValueInfo("Global index", FloatS(global_index)));
			value_list.push_back (UTL_ErrorValueInfo("Volts", FloatS(temp_volts)));
			UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, "Volts is non-positive",
				 UTL_VOID, stack.GetSite(), value_list, __FILE__, __LINE__);
			*result_from = 0;
		}
		else
			if (valid_values)
				*result_from = 20.0 * log10(temp_volts / temp_result);
			else
				*result_from = 0;

	}
}

FloatM1D UTL_CONV::VoltsTodBm (const FloatM1D& Volts, const FloatM& Impedance)
{
	UTL_TRACE_BIFS_MSITE();

	FloatM1D result(Volts.GetSize(), 0.0);

	UTL_MT_Stack stack;
	stack.Push(Volts);
	stack.Push(Impedance);
	stack.Push(result);
	UTL_MT_Execute(volts_to_dBm_ss, stack);

	return result;
}

FloatM2D UTL_CONV::VoltsTodBm (const FloatM2D& Volts, const FloatM& Impedance)
{
	UTL_TRACE_BIFS_MSITE();

	FloatM2D result (Volts.GetSize(2), Volts.GetSize(1), 0.0);

	UTL_MT_Stack stack;
	stack.Push(Volts);
	stack.Push(Impedance);
	stack.Push(result);
	UTL_MT_Execute(volts_to_dBm_ss, stack);

	return result;
}

#ifdef ENABLE_3D
FloatM3D UTL_CONV::VoltsTodBm(const FloatM3D& Volts, const FloatM& Impedance)
{
	UTL_TRACE_BIFS_MSITE();
	
	FloatM3D result(Volts.GetSize(3), Volts.GetSize(2), Volts.GetSize(1), 0.0);

	UTL_MT_Stack stack;
	stack.Push(Volts);
	stack.Push(Impedance);
	stack.Push(result);
	UTL_MT_Execute(volts_to_dBm_ss, stack);
	
	return result;
}
#endif


//###############################################################################
//
//  dBm To Volts
//
//##############################################################################
	
FloatS UTL_CONV::dBmToVolts (const FloatS& PowerRatio, const FloatS& Impedance)
{
	// result Volts = sqr(Impedance * .001 [W]) * 10.0^(PowerRatio / 20.0)

	UTL_TRACE_BIFS_SSITE();

	FloatS result(0);
	double temp_result;

	// Valid domain for Impedance > 0  
	if (Impedance < 0)
	{
		UTL_ErrorValueList value_list;
		value_list.push_back (UTL_ErrorValueInfo("Impedance", Impedance));
		UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, "Impedance is non-positive in dBmToVolts() call",
					     UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
	}
	else
	{
		temp_result = (sqrt(Impedance * .001));
		result = temp_result * pow(10.0, (PowerRatio / 20.0));
	}
	return result; 
}


FloatS1D UTL_CONV::dBmToVolts (const FloatS1D& PowerRatio, const FloatS& Impedance)
{
	// result Volts = sqr(Impedance * .001 [W]) * 10.0^(PowerRatio / 20.0)

	UTL_TRACE_BIFS_SSITE();

	int asize = PowerRatio.GetSize();
	FloatS1D result(asize);
	double temp_result;
	
	// Valid domain for Impedance > 0
	if (Impedance < 0)
	{
		UTL_ErrorValueList value_list;
		value_list.push_back (UTL_ErrorValueInfo("Impedance", Impedance));
		UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, "Impedance is non-positive in dBmToVolts() call",
					     UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
		result = 0;
		return result;
	}
	temp_result = sqrt(Impedance * .001);

	for (int loop = 0; loop < asize; loop++)
	{
		result[loop] = temp_result * pow(10, (PowerRatio[loop] / 20.0));
	}
	return result;
}


FloatS2D UTL_CONV::dBmToVolts (const FloatS2D& PowerRatio, const FloatS& Impedance)
{
	// result Volts = sqr(Impedance * .001 [W]) * 10.0^(PowerRatio / 20.0)

	UTL_TRACE_BIFS_SSITE();

	int asize = PowerRatio.GetSize(1);
	int asize2 = PowerRatio.GetSize(2);
	FloatS2D result(asize2, asize);
	double temp_result;

	// Valid domain for Impedance > 0
	if (Impedance < 0)
		{
		UTL_ErrorValueList value_list;
		value_list.push_back (UTL_ErrorValueInfo("Impedance", Impedance));
		UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, "Impedance is non-positive in dBmToVolts() call",
						 UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
		result = 0;
		return result;
	}
	temp_result = sqrt(Impedance * .001);

	for (int loop2 = 0; loop2 < asize2; loop2++)
	{
		for(int loop = 0; loop < asize; loop++)
		{
			result[loop2][loop] = temp_result * pow(10.0, (PowerRatio[loop2][loop] / 20.0));
		}
	}
	return result;
}


#ifdef ENABLE_3D
FloatS3D UTL_CONV::dBmToVolts (const FloatS3D& PowerRatio, const FloatS& Impedance)
{
	// result Volts = sqr(Impedance * .001 [W]) * 10.0^(PowerRatio / 20.0)

	UTL_TRACE_BIFS_SSITE();

	int asize = PowerRatio.GetSize(1);
	int asize2 = PowerRatio.GetSize(2);
	int asize3 = PowerRatio.GetSize(3);
	FloatS3D result(asize3, asize2, asize);
	double temp_result,;

	// Valid domain for Impedance > 0
	if (Impedance < 0)
	{
		UTL_ErrorValueList value_list;
		value_list.push_back (UTL_ErrorValueInfo("Impedance", Impedance));
		UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, "Impedance is non-positive in dBmToVolts() call",
						 UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
		result = 0;
		return result;
	}
	temp_result = sqrt(Impedance * .001);

	for (int loop3; loop3 < asize3; loop3++)
	{
		for (int loop2; loop2 < asize2; loop2++)
		{
			for (int loop = 0; loop < asize; loop++)
			{
				result[loop3][loop2][loop] = temp_result * pow(10.0, (PowerRatio[loop3][loop2][loop] / 20.0));
			}
		}
	}
	return result;
}
#endif


FloatM UTL_CONV::dBmToVolts (const FloatM& PowerRatio, const FloatM& Impedance)
{
	// result Volts = sqr(Impedance * .001 [W]) * 10.0^(PowerRatio / 20.0)

	UTL_TRACE_BIFS_MSITE();
	
	FloatM result(0);
	double temp_result;

	for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		// Valid domain for Impedance > 0  
		if (Impedance[*si1] < 0)
		{
			UTL_ErrorValueList value_list;
			value_list.push_back (UTL_ErrorValueInfo("Impedance", Impedance[*si1]));
			UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, "Impedance is non-positive in dBmToVolts() call",
						     UTL_VOID, *si1, value_list, __FILE__, __LINE__);
		}
		else
		{
			temp_result = sqrt(Impedance[*si1] * .001);
			result[*si1] = temp_result * pow(10.0, (PowerRatio[*si1] / 20.0));
		}
	}
	return result;
}


void dBm_to_volts_ss (UTL_MT_StackS& stack)
{
	// result Volts = sqr(Impedance * .001 [W]) * 10.0^(PowerRatio / 20.0)

	const double *dBm_from, *dBm_to;
	double *result_from, *result_to;
	double temp_result;

	stack.PopConstFloat (dBm_from, dBm_to);
    const FloatS &Impedance = stack.PopConstFloatS();
	stack.PopFloat (result_from, result_to);

	if (Impedance < 0)
	{
		UTL_ErrorValueList value_list;
		value_list.push_back (UTL_ErrorValueInfo("Impedance", Impedance));
		UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, "Impedance is non-positive",
					     UTL_VOID, stack.GetSite(), value_list, __FILE__, __LINE__);

		while (result_from < result_to)
			*result_from++ = 0;

		return;
	}
	temp_result = sqrt(Impedance * .001);

	for (;dBm_from < dBm_to; dBm_from++, result_from++)
	{
		*result_from = temp_result * pow(10.0, (*dBm_from / 20.0));
	}
}

FloatM1D UTL_CONV::dBmToVolts (const FloatM1D& PowerRatio, const FloatM& Impedance)
{
	UTL_TRACE_BIFS_MSITE();

	FloatM1D result(PowerRatio.GetSize(), 0.0);

	UTL_MT_Stack stack;
	stack.Push(PowerRatio);
	stack.Push(Impedance);
	stack.Push(result);
	UTL_MT_Execute(dBm_to_volts_ss, stack);

	return result;
}

FloatM2D UTL_CONV::dBmToVolts (const FloatM2D& PowerRatio, const FloatM& Impedance)
{
	UTL_TRACE_BIFS_MSITE();

	FloatM2D result (PowerRatio.GetSize(2), PowerRatio.GetSize(1), 0.0);

	UTL_MT_Stack stack;
	stack.Push(PowerRatio);
	stack.Push(Impedance);
	stack.Push(result);
	UTL_MT_Execute(dBm_to_volts_ss, stack);

	return result;
}

#ifdef ENABLE_3D
FloatM3D UTL_CONV::dBmToVolts(const FloatM3D& PowerRatio, const FloatM& Impedance)
{
	UTL_TRACE_BIFS_MSITE();
	
	FloatM3D result(PowerRatio.GetSize(3), PowerRatio.GetSize(2), PowerRatio.GetSize(1), 0.0);

	UTL_MT_Stack stack;
	stack.Push(PowerRatio);
	stack.Push(Impedance);
	stack.Push(result);
	UTL_MT_Execute(dBm_to_volts_ss, stack);
	
	return result;
}
#endif

