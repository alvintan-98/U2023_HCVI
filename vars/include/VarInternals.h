#pragma once
// ****************************** Unison ***************************************
// VarSupport.h
// Internal structured variable definitions
// ****************************** Unison ***************************************

#include "VarSupport.h"
#include <utl_ObjHdr.h>
#include <BaseObjSupport.h>
#include <ArrSupport.h>
#include "include/user/UnisonGlobals.h"
#include "include/user/ObjectBase.h"
#include "include/templates/Utils.h"
#include <RefSupport.h>
#include <UTLErrorHandlerEnum.hxx>
#include <VarExtSupport.h>
#include <list>
#include <vector>
#include <string>
#include <sstream>
#include <cosmlib/thread_support/AtomicCounter.h>

// ***************************************************************************** 
#include "templates/ExtendedData.h"
#include "templates/VarSInHdr.h"
#include "VarMutex.h"
#include <mutex>

// ***************************************************************************** 


// Keeps track of the first UTL function called from a callstack into UTL code
// from non-UTL code

    namespace BackTrace
    {

    class utl_BackTrace
    {
    public:
        SV_ALWAYS_INLINE utl_BackTrace(const char * PF, const UTL::BasicVar * EO = NULL)
        {
            if (!Data)
            {
                Data = this;
                FuncName = PF;
                SVPtr = EO;
            }
        }
        SV_ALWAYS_INLINE ~utl_BackTrace()
        {
            if (Data == this)
                Data = NULL;
        }
        SV_ALWAYS_INLINE static bool InUTLFunc() { return Data != NULL; }
        SV_ALWAYS_INLINE static const char * TopLevelFunc() { return Data ? Data->FuncName : NULL; }
        SV_ALWAYS_INLINE static const UTL::BasicVar * ErrorObject() { return Data ? Data->SVPtr : NULL; }
    private:
        utl_BackTrace();
        utl_BackTrace(const utl_BackTrace &);
        utl_BackTrace & operator= (const utl_BackTrace & ot);

        const char * FuncName;
        const UTL::BasicVar * SVPtr;
        
        static __thread utl_BackTrace * Data __attribute__ ((tls_model ("initial-exec")));
    };

}

#define UTL_BACKTRACE_FUNCTION() \
    BackTrace::utl_BackTrace __BT(__PRETTY_FUNCTION__);
#define UTL_SV_BACKTRACE_METHOD() \
    BackTrace::utl_BackTrace __BT(__PRETTY_FUNCTION__, this);
#define UTL_BACKTRACE_METHOD() \
    BackTrace::utl_BackTrace __BT(__PRETTY_FUNCTION__);


// ***************************************************************************** 
// Code to get basic metrics on SVs
class utl_BasicVar;

// Utility methods to return a string of the UTL::SV_TYPE or UTL::SV_CONFIG
const char * utl_TypeName(UTL::SV_TYPE type);        // utl_TypeName(UTL::SV_INT) : "UTL::SV_INT"
const char * utl_ConfigName(UTL::SV_CONFIG cfg);     // utl_ConfigName(UTL::SV_SCALAR_S) : "UTL::SV_SCALAR_S"
const char * utl_ConfigSuffix(UTL::SV_CONFIG cfg);   // utl_ConfigSuffix(UTL::SV_LIST_S) : "SL"


// *****************************************************************************
// utl_Float* Helpers defined in UTL::FloatS.cpp
namespace utl_Float
{
    UTL::SV_UNIT_RANGE utl_CalcUnitRange(double);
    double utl_GetUnitRange(const UTL::SV_UNIT_RANGE &);
    double utl_GetUnitMulti(const UTL::SV_UNIT_RANGE &);
    char utl_GetRangeChar(const UTL::SV_UNIT_RANGE &);
}

#include "Backdoor.h"

// ***************************************************************************** 

inline utl_BasicVar *utl_GetInternalVariable(UTL::BasicVar &val)
{
    return utl_BackDoor(val).GetRawPtr();
}

inline const utl_BasicVar *utl_GetInternalVariable(const UTL::BasicVar &val)
{
    return utl_BackDoor(val).GetRawPtr();
}

inline utl_BasicVar *utl_GetValidInternalVariable(UTL::BasicVar &val)
{
    utl_BasicVar *ptr = utl_BackDoor(val).GetRawPtr();
    if (ptr == NULL)
        utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "GetInternalVariable used on UTL_VOID");
    return ptr;
}

inline const utl_BasicVar *utl_GetValidInternalVariable(const UTL::BasicVar &val)
{
    const utl_BasicVar *ptr = utl_BackDoor::GetHeader(val) -> RD.GetPtr();
    if (ptr == NULL)
        utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "GetInternalVariable used on UTL_VOID");
    return ptr;
}

template<class T>
inline bool GetPointers(UTL::BasicVar & var, T *& start, T *& stop)
{
    const utl_StdHdr & hd = reinterpret_cast<const utl_StdHdr &>(var);
    if ( hd.RD.IsInHdr && hd.RD.Cfg == UTL::SV_SCALAR_S )
    {
        switch(hd.RD.Type)
        {
        case UTL::SV_INT:
            reinterpret_cast<utl_SInHdr<UTL::SV_INT>&>(var).GetPointers(start,stop);
            return true;
        case UTL::SV_UINT:
            reinterpret_cast<utl_SInHdr<UTL::SV_UINT>&>(var).GetPointers(start,stop);
            return true;
        case UTL::SV_FLOAT:
            reinterpret_cast<utl_SInHdr<UTL::SV_FLOAT>&>(var).GetPointers(start,stop);
            return true;
        case UTL::SV_BOOL:
            reinterpret_cast<utl_SInHdr<UTL::SV_BOOL>&>(var).GetPointers(start,stop);
            return true;
        case UTL::SV_ENUM:
            reinterpret_cast<utl_SInHdr<UTL::SV_ENUM>&>(var).GetPointers(start,stop);
            return true;
        default: break;
        }
    }
    utl_BasicVar * ptr = utl_GetValidInternalVariable(var);
    if (ptr)
        return ptr->GetPointers(start,stop);
    return false;
}

template<class T>
inline bool GetPointers(const UTL::BasicVar & var, const T *& start, const T *& stop)
{
    const utl_StdHdr & hd = reinterpret_cast<const utl_StdHdr &>(var);
    if ( hd.RD.IsInHdr && hd.RD.Cfg == UTL::SV_SCALAR_S )
    {
        switch(hd.RD.Type)
        {
        case UTL::SV_INT:
            reinterpret_cast<const utl_SInHdr<UTL::SV_INT>&>(var).GetPointers(start,stop);
            return true;
        case UTL::SV_UINT:
            reinterpret_cast<const utl_SInHdr<UTL::SV_UINT>&>(var).GetPointers(start,stop);
            return true;
        case UTL::SV_FLOAT:
            reinterpret_cast<const utl_SInHdr<UTL::SV_FLOAT>&>(var).GetPointers(start,stop);
            return true;
        case UTL::SV_BOOL:
            reinterpret_cast<const utl_SInHdr<UTL::SV_BOOL>&>(var).GetPointers(start,stop);
            return true;
        case UTL::SV_ENUM:
            reinterpret_cast<const utl_SInHdr<UTL::SV_ENUM>&>(var).GetPointers(start,stop);
            return true;
        default: break;
        }
    }
    const utl_BasicVar * ptr = utl_GetValidInternalVariable(var);
    if (ptr)
        return ptr->GetPointers(start,stop);
    return false;
}

std::string utl_GetTypeName(const std::type_info * type);

//class moved into new header file to remove circular dependency
#include "InSmartCopyContext.h" 

// ***************************************************************************** 
// The VirtualMemory functions provide internal access to the var memory. These
// services are designed for the IDE to access the variables. Please don't use
// these functions unless you understand exactly what you are doing. The variables
// have incremental behavior that might be bypassed through this access.

int UTL_GetVirtualMemorySize(const utl_SVHdr &var); 
int UTL_GetVirtualMemorySize(const utl_SVHdr &var, UTL::SITE site); 
int UTL_GetDimensionSizes(const utl_SVHdr &var, int *dims, int dimsize);
int UTL_GetDimensionSizes(const utl_SVHdr &var, UTL::SITE site, int *dims, int dimsize);
bool UTL_GetVirtualMemory(const utl_SVHdr &var, void *data, int num_bytes);
bool UTL_GetVirtualMemory(const utl_SVHdr &var, UTL::SITE site, void *data, int num_bytes);
bool UTL_SetVirtualMemory(utl_SVHdr &var, const void *data, int num_bytes);
bool UTL_SetVirtualMemory(utl_SVHdr &var, UTL::SITE site, const void *data, int num_bytes);

#include <templates/Traits.h>
#include <templates/VarCommon.h>
#include <templates/VarCommonArrayOf.h>

typedef Common<UTL::SV_TYPE_NONE,UTL::SV_CONFIG_NONE> BASIC_COMMON;
typedef BASIC_COMMON::Construct     BASIC_CONSTRUCT;
typedef BASIC_COMMON::Operators     BASIC_OPERATOR;
typedef BASIC_COMMON::Methods       BASIC_METHOD;
typedef BASIC_COMMON::Enums         BASIC_ENUMS;

#include <VarDataSupport.h>
#include "include/user/UnisonGlobals.h"
#include <VarTemplateSupport.h>

#ifndef VAR_S_SUPPORT_H
#include <VarSSupport.h>
#endif

#ifndef VAR_M_SUPPORT_H
#include <VarMSupport.h>
#endif

#ifndef VAR_SL_SUPPORT_H
#include <VarSLSupport.h>
#endif

#ifndef VAR_ML_SUPPORT_H
#include <VarMLSupport.h>
#endif

#ifndef VAR_S1D_SUPPORT_H
#include <VarS1DSupport.h>
#endif

#ifndef VAR_M1D_SUPPORT_H
#include <VarM1DSupport.h>
#endif

#ifndef VAR_S2D_SUPPORT_H
#include <VarS2DSupport.h>
#endif

#ifndef VAR_M2D_SUPPORT_H
#include <VarM2DSupport.h>
#endif

#ifndef VAR_S3D_SUPPORT_H
#include <VarS3DSupport.h>
#endif

#ifndef VAR_M3D_SUPPORT_H
#include <VarM3DSupport.h>
#endif

#ifndef VAR_ARRAYOF_SUPPORT_H
#include <VarArrayOfSupport.h>
#endif

#include <IterSupport.h>
#include "include/ArrSupport.h"
#include "include/templates/Traits.h"
#include "include/user/ObjectBase.h"
#include "include/RefSupport.h"
#include "include/VarDataSupport.h"
#include "include/user/UnisonGlobals.h"
#include "include/VarSupport.h"
#include "include/templates/Utils.h"

