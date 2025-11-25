#pragma once
// Support API that doesn't include VarSupport.h and the rest of the libvars world

#include <UnisonVars.h>
#include <vector>
#include <UTLErrorHandlerEnum.hxx>
#include "utl_ObjHdr.h"
#include <MethodInterface.h>
#include <typeinfo>
#include <set>

UTL_ERR_DIALOG_ANSWER utl_SVReportError(UTL_ERR_CODE code, const char *str = NULL);

class BaseSymbol;

namespace UTL_SV_Helpers
{
    // Sets up a BasicVar to have internal data based off the passed in type/cfg, as if it were
    // constructed as that type to begin with
    // 
    // Preserves units on any SV_FLOAT variables
    // Overrides enum type with passed in std::type_info
    
    bool SetupBasicVar(UTL::BasicVar & ot, const std::type_info * info = NULL);
    bool SetupBasicVarHdr(UTL::BasicVar &ot, UTL::SV_TYPE type, UTL::SV_CONFIG config);

    // lh[site] = rh;
    // silentErrors == false will cause errors to be output, for example if the site sizes do not match
    bool AssignValueToSite(UTL::BasicVar & lh, const UTL::BasicVar & rh, UTL::SITE site, bool silentErrors = true);

    // Creates a std::vector of the dimensions of the SV
    // Returns an empty std::vector for ML because each site can have a different size
    std::vector<int> GetDimensions(const UTL::BasicVar & ot);

    // Get the internal pointer from a BasicVar
    // - avoid using if possible since ScalarS variables do not all have an internal pointer
    utl_BasicVar * GetPointer(UTL::BasicVar & ot);
    const utl_BasicVar * GetPointer(const UTL::BasicVar & ot);

    inline utl_StdHdr & GetHeader(UTL::BasicVar & ot)
    {
        return reinterpret_cast<utl_StdHdr&>(ot);
    }
    inline const utl_StdHdr & GetHeader(const UTL::BasicVar & ot)
    {
        return reinterpret_cast<const utl_StdHdr&>(ot);
    }

    inline utl_StdHdr & GetHeader(UTL::Object & ot)
    {
        return reinterpret_cast<utl_StdHdr&>(ot);
    }
    inline const utl_StdHdr & GetHeader(const UTL::Object & ot)
    {
        return reinterpret_cast<const utl_StdHdr&>(ot);
    }

    std::string TypeToString(UTL::SV_TYPE);
    std::string ConfigToString(UTL::SV_CONFIG);

    UTL::SV_TYPE StringToType(const std::string &);
    UTL::SV_CONFIG StringToConfig(const std::string &);

    std::string TypeConfigToExternal(UTL::SV_TYPE, UTL::SV_CONFIG);

    void SetUnits(UTL::BasicVar & var, const std::string & units);

    const std::type_info * GetEnumType(const UTL::BasicVar & var);
    UTL::StringS GetEnumName(const UTL::BasicVar & var);
    // fullname will provide the enum value as: ENUM_NAME::ENUM_VALUE where possible
    // dlog 
    enum EnumValueNameType
    {
        NONE,
        FULLNAME,  // will provide the enum value as: ENUM_NAME::ENUM_VALUE where possible
        DLOG        // will attempt to return: ENUM_VALUE, otherwise, ENUM_NAME(val), otherwise, val
    };
    std::string GetEnumValueName(UTL::BasicVar const & var, int val, EnumValueNameType formatType = NONE);

    
    // utility function to get some config and array stats about a var
    bool GetVarSetup (const UTL::BasicVar &var, UTL::SV_TYPE& type, UTL::SV_CONFIG &cfg, int &ndim, int &count1, int &count2, int &count3 );
    // fast access for var type (bypasses trace)
    UTL::SV_TYPE GetVarType(const UTL::BasicVar &var);
    // fast access for var config (bypasses trace)
    UTL::SV_CONFIG GetVarConfig(const UTL::BasicVar &var);

    //void SetLoadedSites(const UTL::SITE[], int N);
    //void SetActiveSites(const UTL::SITE[], int N);

    //const std::vector<UTL::SITE> & GetLoadedSites();
    //const std::vector<UTL::SITE> & GetActiveSites();

    bool IsScalarValue(UTL::BasicVar const &);
    bool IsScalarValue(UTL::BasicVar const &,UTL::SITE);

    template<class T> T GetScalarValue(UTL::BasicVar const &);
    template<class T> T GetScalarValue(UTL::BasicVar const &, UTL::SITE);



    // Back doors
    const UTL::Object *GetObject(const UTL::BasicVar &ot);
    UTL::Object *GetObject(UTL::BasicVar &ot);
    void AssignObject(UTL::BasicVar &ot, const UTL::Object &obj);

    BaseSymbol *GetBaseSymbol(const UTL::Object &ot);

    const char * TypeName(UTL::SV_TYPE);
    const char * ConfigName(UTL::SV_CONFIG);

    template<class T> bool GetPointers(UTL::BasicVar & bv, T *& start, T *& end);
    template<class T> bool GetPointers(const UTL::BasicVar & bv, const T *& start, const T *& end);

    extern template bool GetPointers<int>(UTL::BasicVar & bv, int *& start, int *& end);
    extern template bool GetPointers<const int>(UTL::BasicVar & bv, const int *& start, const int *& end);
    extern template bool GetPointers<int>(const UTL::BasicVar & bv, const int *& start, const int *& end);

    extern template bool GetPointers<unsigned>(UTL::BasicVar & bv, unsigned *& start, unsigned *& end);
    extern template bool GetPointers<const unsigned>(UTL::BasicVar & bv, const unsigned *& start, const unsigned *& end);
    extern template bool GetPointers<unsigned>(const UTL::BasicVar & bv, const unsigned *& start, const unsigned *& end);

    extern template bool GetPointers<double>(UTL::BasicVar & bv, double *& start, double *& end);
    extern template bool GetPointers<const double>(UTL::BasicVar & bv, const double *& start, const double *& end);
    extern template bool GetPointers<double>(const UTL::BasicVar & bv, const double *& start, const double *& end);

    extern template bool GetPointers<bool>(UTL::BasicVar & bv, bool *& start, bool *& end);
    extern template bool GetPointers<const bool>(UTL::BasicVar & bv, const bool *& start, const bool *& end);
    extern template bool GetPointers<bool>(const UTL::BasicVar & bv, const bool *& start, const bool *& end);

    extern template bool GetPointers<UTL::StringS>(UTL::BasicVar & bv, UTL::StringS *& start, UTL::StringS *& end);
    extern template bool GetPointers<const UTL::StringS>(UTL::BasicVar & bv, const UTL::StringS *& start, const UTL::StringS *& end);
    extern template bool GetPointers<UTL::StringS>(const UTL::BasicVar & bv, const UTL::StringS *& start, const UTL::StringS *& end);

    extern template bool GetPointers<std::string>(UTL::BasicVar & bv, std::string *& start, std::string *& end);
    extern template bool GetPointers<const std::string>(UTL::BasicVar & bv, const std::string *& start, const std::string *& end);
    extern template bool GetPointers<std::string>(const UTL::BasicVar & bv, const std::string *& start, const std::string *& end);

    extern template bool GetPointers<UTL::Object>(UTL::BasicVar & bv, UTL::Object *& start, UTL::Object *& end);
    extern template bool GetPointers<const UTL::Object>(UTL::BasicVar & bv, const UTL::Object *& start, const UTL::Object *& end);
    extern template bool GetPointers<UTL::Object>(const UTL::BasicVar & bv, const UTL::Object *& start, const UTL::Object *& end);

    // This will configure the multisite setup of a non-const "M" variable which can be programmed as:
    // siteless (set_as_single variable = true)
    //     When the variable is configured as siteless, it will ensure there is a single instance 
    //     of the slave "S" variables, shared by every site. This is typical for input variables.
    // multisite (set_as_single parameter = false)
    //     When the variable is configured as multisite, it will ensure that each "S" variable 
    //     is unique. This is what is typical for output variables.
    // In either config this function will also ensure the "M" variable is not a copy.
    // Keep in mind that you can Resize the variable before calling this routine but it may result
    // in additional performance. Also keep in mind that if you resized bv after the call to this
    // function, Resize(SV_CONTENT_LOSE_NO_INIT will force the variable into multisite configuration 
    // and Resize(SV_CONTENT_LOSE) will force the variable into siteless configuration.
    // This function supports all "M" variables and will return false if the variable is set to UTL_VOID
    // or the configuration is not an "M" variable.
    bool SetupMultisiteVariable(UTL::BasicVar &bv, bool set_as_single = false);

    // Fast access to array data specified by site, used for datalog support. Will not change the setup of the variable.
    // This supports M1D, M2D, and M3D arrays for const Float (double), Int (int), Unsigned (unsigned int), and
    // TMResult (Enum) variables. The returned value of the function is the size of the data pointed to or zero 
    // upon error. The start and end variables will be set to virtual pointers to the data within the specified
    // bv variable or nullptr upon error. See also GetPointersForActive below to get all active site's pointers 
    // in a single call.
    int GetPointersForSite(const UTL::BasicVar &bv, const UTL::SITE &site, const double *& start, const double *& end);
    int GetPointersForSite(const UTL::BasicVar &bv, const UTL::SITE &site, const int *& start, const int *& end);
    int GetPointersForSite(const UTL::BasicVar &bv, const UTL::SITE &site, const unsigned int *& start, const unsigned int *& end);
//  int GetPointersForSite(const UTL::BasicVar &bv, const UTL::SITE &site, const UTL::TM_RESULT *& start, const UTL::TM_RESULT *& end);
//      The TM_RESULT version cannot be supplied in this include file as this include file is too high in the include stack 
//      to include TM_RESULT here.

    // Fast access to array data specified by site, used for datalog support. Will not change the setup of the variable.
    // Use SetupMultisiteVariable to configure the variable as needed for your application. This supports M1D, M2D, 
    // and M3D arrays for Float (double), Int (int), Unsigned (unsigned int), and TMResult (Enum) variables. 
    // The returned value of the function is the size of the data pointed to or zero upon error. The start and end 
    // variables will be set to virtual pointers to the data within the specified bv variable or nullptr upon error. 
    // See also GetPointersForActive below to get all active site's pointers in a single call.
    int GetPointersForSite(UTL::BasicVar &bv, const UTL::SITE &site, double *& start, double *& end);
    int GetPointersForSite(UTL::BasicVar &bv, const UTL::SITE &site, int *& start, int *& end);
    int GetPointersForSite(UTL::BasicVar &bv, const UTL::SITE &site, unsigned int *& start, unsigned int *& end);
//  int GetPointersForSite(UTL::BasicVar &bv, UTL::SITE &site, UTL::TM_RESULT *& start, UTL::TM_RESULT *& end);
//      The TM_RESULT version cannot be supplied in this include file as this include file is too high in the include stack 
//      to include TM_RESULT here.

    // Fast access to array data for Active sites, used for datalog support. Will not change the setup of the 
    // variable. This supports M1D, M2D, and M3D arrays for const Float (double), Int (int), Unsigned (unsigned int), 
    // and TMResult (Enum) variables. The returned value of the function is the size of the data pointed to or zero 
    // upon error. The pointers variable will be set to virtual pointers, indexed by site, to the data within the 
    // specified bv variable or the array will be empty upon error. 
    int GetPointersForActive(const UTL::BasicVar &bv, std::vector<const double *> &pointers);
    int GetPointersForActive(const UTL::BasicVar &bv, std::vector<const int *> &pointers);
    int GetPointersForActive(const UTL::BasicVar &bv, std::vector<const unsigned int *> &pointers);
//  int GetPointersForActive(const UTL::BasicVar &bv, std::vector<const UTL::TM_RESULT *> &pointers);
//      The TM_RESULT version cannot be supplied in this include file as this include file is too high in the include 
//      stack to include TM_RESULT here.

    // Fast access to array data for Active sites, used for datalog support. Will not change the setup of the variable.
    // Use SetupMultisiteVariable to configure the variable as needed for your application. This supports M1D, M2D, 
    // and M3D arrays for Float (double), Int (int), Unsigned (unsigned int), and TMResult (Enum) variables. 
    // The returned value of the function is the size of the data pointed to or zero upon error. The pointers variable 
    // will be set to virtual pointers, indexed by site, to the data within the specified bv variable or the array 
    // will be empty upon error. 
    int GetPointersForActive(UTL::BasicVar &bv, std::vector<double *> &pointers);
    int GetPointersForActive(UTL::BasicVar &bv, std::vector<int *> &pointers);
    int GetPointersForActive(UTL::BasicVar &bv, std::vector<unsigned int *> &pointers);
//  int GetPointersForActive(UTL::BasicVar &bv, std::vector<UTL::TM_RESULT *> &pointers);
//      The TM_RESULT version cannot be supplied in this include file as this include file is too high in the include 
//      stack to include TM_RESULT here.

    // Fast access to multisite data for scalars, used for datalog support
    std::vector<double> GetSiteData(const UTL::FloatM &val);
    std::vector<int> GetSiteData(const UTL::IntM &val);
    std::vector<unsigned int> GetSiteData(const UTL::UnsignedM &val);
//  std::vector<UTL::TM_RESULT> GetSiteData(const UTL::TMResultM &val);
//      The TMResultM version cannot be supplied in this include file as this include file is too high in the include 
//      stack to include TMResultM here.

    // Defined in EnumSupport.cpp
    void AddEnum(const std::string & name, const std::type_info *info,
                 std::vector<UTL::EnumData::EnumValue> const & vals);


    // Unit test helpers to avoid including more of libvar header files:
    void SetActiveSites(const std::set<UTL::SITE> &);
    void SetLoadedSites(const std::set<UTL::SITE> &);

    void ClearScalarValue(UTL::BasicVar&);

    // If UTL_VOID, returns a static, empty std::string
    std::string const & GetStdString(UTL::StringS const &);
}

// Checks if an M variable needs to be reevaluated due to being a scalar value but
// sites having changed.
bool NeedsEvaluation(const UTL::BasicVar & ot);

