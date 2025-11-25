// ****************************** Unison ***************************************
// BasicVars.cpp
// Source for external structured variables.
// ****************************** Unison ***************************************

#include <UTL_MidData.h>
#include <utl_Expression.h>
#include <BasicVarInterface.h>
#include "VarDoubleDispatch.h"
#include "VarInternals.h"
#include "VarMacros.h"
#include <utl_PinML.h>
#include "include/cxa_demangle.h"

using namespace UTL;
using namespace std;

static const SV_TYPE TYPE = SV_TYPE_NONE;
static const SV_CONFIG CFG = SV_CONFIG_NONE;

typedef Common<TYPE,CFG> COMMON;
typedef COMMON::Construct CONSTRUCT;
typedef COMMON::Operators OPERATOR;
typedef COMMON::Methods METHOD;
typedef COMMON::Enums ENUMS;
// ***************************************************************************** 

namespace check_header
{
    BOOST_STATIC_ASSERT(sizeof(utl_StdHdr) == sizeof(UTL::hdr_handle));
}


__thread bool InSmartCopyContext::inSmartCopy = false;

// SV BackTrace support
__thread BackTrace::utl_BackTrace * BackTrace::utl_BackTrace::Data __attribute__ ((tls_model ("initial-exec"))) = NULL;

__thread bool _UseActiveSites = true;
bool & UseActiveSites()
{
    return _UseActiveSites;
}

size_t utl_BasicVar::nextBasicvar()
{
#ifdef DEBUG
    static LTXC::Cosmos::AtomicCounter count;
    size_t tmp = count.get();
    count.inc();
    return tmp;
#else
    return 0;
#endif
}

void utl_BasicArrBase::NotifyOfStorageChange()
{
    if (Parent)
        Parent->NotifyOfStorageChange();
}

// ***************************************************************************** 
// BasicVar

BasicVar::
BasicVar(SV_TYPE type) : HD(utl_ObjHdr::BasicRD())
{
// no errors generated    UTL_SV_BACKTRACE_METHOD();
    utl_SVHdr &hd = utl_SVHdr::GetHdr(HD);
    hd.RD.IsBasic = true;
    if ((type <= SV_TYPE_NONE) || (type >= SV_MAX_TYPE))
	hd.RD.TypeUL = true;
    else
        hd.RD.Type = type;
}

BasicVar::
BasicVar(const BasicVar &other) : HD(utl_ObjHdr::BasicRD())
{
// no errors generated    UTL_SV_BACKTRACE_METHOD();
    utl_SVHdr &hd = utl_SVHdr::GetHdr(HD);
    hd.RD.IsBasic = true;
    hd.RD.TypeUL = true;
    *this = other;
}

BasicVar::
BasicVar(SV_TYPE type, SV_CONFIG cfg) : HD(utl_ObjHdr::BasicRD())
{
// no errors generated    UTL_SV_BACKTRACE_METHOD();
    utl_SVHdr &hd = utl_SVHdr::GetHdr(HD);
    hd.RD.IsBasic = true;
    hd.RD.Type = type;
    hd.RD.Cfg = cfg;
}

BasicVar::
~BasicVar()
{
// no errors generated    UTL_SV_BACKTRACE_METHOD();
    BASIC_CONSTRUCT::Destruct<true>(this);
}

BasicVar &BasicVar::
operator = (const BasicVar &ot)
{
    UTL_SV_BACKTRACE_METHOD();
    utl_SVHdr &hd = COMMON::GetHdr(this);
    const utl_SVHdr &ohd = COMMON::GetHdr(ot);
    if (ohd.IsObject()) {
	utl_BackDoor::AssignObject(*this, *((Object *)&ot));
	return *this;
    }
    if (hd.IsObject()) {
	utl_SVReportError(UTL_ERR_TYPE_CHANGE, "Attempt to assign BasicVar to Object");
	return *this;
    }
    // Type&Config locked:
    // If ot is an invalid BasicVar with no type/config, allow the assignment to UTL_VOID below
    if (hd.RD.TypeUL == false && 
        (ot.Valid() == false && ohd.RD.Type != SV_TYPE_NONE && ohd.RD.Cfg != SV_CONFIG_NONE) &&
        (hd.RD.Type != ohd.RD.Type || hd.RD.Cfg != ohd.RD.Cfg))
    {
        utl_SVReportError(UTL_ERR_TYPE_CHANGE, "Attempt to modify type or config on type locked variable");
        return *this;
    }

    if (hd.RD.IsRef)
    {
        utl_SVReportError(UTL_ERR_INVALID_CONTEXT, "Attempt to assign to reference through BasicVar interface");
        return *this;
    }

    // Handle PinM case
    if (ohd.RD.Type == SV_PIN && ohd.RD.Cfg == SV_SCALAR_M)
    {
        bool IsBasic = hd.RD.IsBasic;		// save present settings
        bool TypeUL = hd.RD.TypeUL;
        hd.HD = ot.HD;
        hd.RD.IsBasic = IsBasic;			// restore settings
        hd.RD.TypeUL = TypeUL;
        return *this;
    }

    // Handle MagicVar case that is not an S in the header
    if (!ohd.RD.IsInHdr && COMMON::ValidPtr(ohd.RD.GetPtr()) == false)
    {
        if (hd.RD.GetPtr() != NULL)
            Clear();
        hd.RD.MType = ohd.RD.MType;
        if (hd.RD.TypeUL == true)
        {
            hd.RD.Type = ohd.RD.Type;
            hd.RD.Cfg = ohd.RD.Cfg;
        }

        return *this;
    }

    bool IsBasic = hd.RD.IsBasic;		// save present settings
    bool TypeUL = hd.RD.TypeUL;

    if (ohd.RD.IsInHdr)
    {
        Clear();
        hd.RD.Type = ohd.RD.Type;
        hd.RD.Cfg = ohd.RD.Cfg;
        hd.RD.IsInHdr = true;
        hd.RD.Val().Copy(ohd.RD.Val());
    }
    else
    {
        if (hd.RD.GetPtr() != NULL)
    	Clear();
    
        // Smart copy non-ref vars
        hd.HD = ot.HD;			// this is part of the smart copy behavior
        
        if (hd.RD.GetPtr() != NULL)
        {
            hd.RD.GetPtr() -> IncCopys();
            if (ohd.RD.IsRef || hd.RD.GetPtr()->GetNumRefs() > 0)
                hd.HD = hd.RD.GetPtr() -> ForceCopy(hd.RD.GetPtr());
        }
    }
    hd.RD.IsBasic = IsBasic;			// restore settings
    hd.RD.TypeUL = TypeUL;

    return *this;
}

BasicVar &BasicVar::
operator=(const MagicVar & ot)
{
// no errors generated    UTL_SV_BACKTRACE_METHOD();
    return OPERATOR::Assign::Copy(this,ot);
}

bool BasicVar::
operator == (const MagicVar &ot) const
{
// no errors generated    UTL_SV_BACKTRACE_METHOD();
    const utl_SVHdr &hd = COMMON::GetHdr(this);
    const utl_SVHdr &ohd = COMMON::GetHdr(ot);

    if (hd.RD.IsInHdr)
        return (hd.RD.Val().GetVoid() && hd.RD.MType == ohd.RD.MType);

    const utl_BasicVar * ptr = COMMON::GetPtr(this);
    return ((ptr == NULL || ptr->IsVoid()) && (hd.RD.MType == ohd.RD.MType));
}

bool BasicVar::
operator != (const MagicVar &ot) const
{
// no errors generated    UTL_SV_BACKTRACE_METHOD();
    return !operator==(ot);
}

bool BasicVar::
operator == (const BasicVar &ot) const
{
// no errors generated    UTL_SV_BACKTRACE_METHOD();
    const utl_SVHdr &hd = utl_SVHdr::GetHdr(HD);
    const utl_SVHdr &ohd = utl_SVHdr::GetHdr(ot.HD);
    if (hd.RD.Type == ohd.RD.Type && hd.RD.Cfg == ohd.RD.Cfg)
    {
        if (hd.RD.Type == SV_PIN && hd.RD.Cfg == SV_SCALAR_M)
            return hd.RD.Pgid == ohd.RD.Pgid;
        else if (hd.IsObject() == false && ohd.IsObject() == false)
        {
            if (hd.RD.IsInHdr && ohd.RD.IsInHdr)
                return hd.RD.Val() == ohd.RD.Val();
            const bool validThis = COMMON::ValidPtr(hd.RD.GetPtr());
            const bool validOt = COMMON::ValidPtr(ohd.RD.GetPtr());
            if (validThis && validOt)
                return hd.RD.GetPtr() -> Compare(*ohd.RD.GetPtr());
            else
                return (validThis == validOt);
        }
    }
    return false;
}

bool BasicVar::
operator != (const BasicVar &ot) const
{
// no errors generated    UTL_SV_BACKTRACE_METHOD();
    /*const utl_SVHdr &hd = utl_SVHdr::GetHdr(HD);
    const utl_SVHdr &ohd = utl_SVHdr::GetHdr(ot.HD);
    if ((hd.IsObject() == false) && (ohd.IsObject() == false) && (hd.RD.Type == ohd.RD.Type) && 
	(hd.RD.Cfg == ohd.RD.Cfg) && (hd.RD.GetPtr() != NULL) && (ohd.RD.GetPtr() != NULL))
	return (hd.RD.GetPtr() -> Compare(*ohd.RD.GetPtr()) == false);
    return true;*/
    return !(*this == ot);
}

bool BasicVar::
Valid() const
{
// no errors generated    UTL_SV_BACKTRACE_METHOD();
    const utl_SVHdr &hd = utl_SVHdr::GetHdr(HD);
					// because the objects go back on a stack, we need
					// to check that they believe they have parents.
    if (hd.IsValid() == true && hd.IsObject() == false)
    {
        if (hd.RD.GetPtr() != NULL)
            return (!hd.RD.GetPtr() -> IsVoid() && hd.RD.GetPtr() -> GetNumCopys() > 0);
        else if (hd.RD.IsInHdr)
            return !hd.RD.Val().GetVoid();
        else if (hd.RD.Type == SV_PIN && hd.RD.Cfg == SV_SCALAR_M)
            return ((PinM*)this)->ValidPin();
    }
    return false;
}

SV_TYPE BasicVar::
GetType() const
{
// no errors generated    UTL_SV_BACKTRACE_METHOD();
    const utl_SVHdr &hd = utl_SVHdr::GetHdr(HD);
    return (hd.IsObject()) ? SV_TYPE_NONE : hd.RD.Type;
}

void BasicVar::
LockType()
{
    UTL_SV_BACKTRACE_METHOD();
    utl_SVHdr::GetHdr(HD).RD.TypeUL = false;
}

bool BasicVar::
UnlockType()
{
    UTL_SV_BACKTRACE_METHOD();
    utl_SVHdr &hd = utl_SVHdr::GetHdr(HD);
    if (hd.RD.IsBasic) {
   	hd.RD.TypeUL = true; 
	return true;
    }
    return false;
}

bool BasicVar::
GetTypeLock() const
{
// no errors generated    UTL_SV_BACKTRACE_METHOD();
    const utl_SVHdr &hd = utl_SVHdr::GetHdr(HD);
    if ((hd.RD.IsBasic == false) || (hd.RD.TypeUL == false))
	return true;
    return false;
}

void BasicVar::
OptimizeForLoadedSites()
{
// no errors generated    UTL_SV_BACKTRACE_METHOD();
    utl_BasicVar * ptr = COMMON::GetPtr(this);
    if (ptr)
        ptr -> OptForLoadedSites();
}

SV_CONFIG BasicVar::
GetConfig() const
{
// no errors generated    UTL_SV_BACKTRACE_METHOD();
    const utl_SVHdr &hd = utl_SVHdr::GetHdr(HD);
    return (hd.IsObject()) ? SV_CONFIG_NONE : hd.RD.Cfg;
}

SV_CONFIG BasicVar::
GetDataConfig() const
{
    // Until the functionality is put on the SVs for single value optimizations, return the current type
// no errors generated    UTL_SV_BACKTRACE_METHOD();
    const utl_SVHdr &hd = utl_SVHdr::GetHdr(HD);
    if (hd.IsObject()) 
        // Objects have no config
        return SV_CONFIG_NONE;
    else if (hd.RD.GetPtr() != NULL) 
        // Call virtual method to get internal value if there is an internal object
        return hd.RD.GetPtr()->GetDataConfig();
    else 
        // Otherwise, just return the set config
        return hd.RD.Cfg;
}

SV_TYPE BasicVar::
GetArrayType() const
{
// no errors generated    UTL_SV_BACKTRACE_METHOD();
    const utl_SVHdr &hd = utl_SVHdr::GetHdr(HD);
    const utl_BasicArrayOfVar * ptr = dynamic_cast<const utl_BasicArrayOfVar*>(hd.RD.GetPtr());
    if (ptr)
        return ptr->GetArrayType();
    else
        return SV_TYPE_NONE;
}


SV_CONFIG BasicVar::
GetArrayConfig() const
{
// no errors generated    UTL_SV_BACKTRACE_METHOD();
    const utl_SVHdr &hd = utl_SVHdr::GetHdr(HD);
    const utl_BasicArrayOfVar * ptr = dynamic_cast<const utl_BasicArrayOfVar*>(hd.RD.GetPtr());
    if (ptr)
        return ptr->GetArrayConfig();
    else
        return SV_CONFIG_NONE;
}

void BasicVar::
Clear()
{
// no errors generated    UTL_SV_BACKTRACE_METHOD();
    METHOD::Clear(this);
}

const StringS BasicVar::
GetText() const
{
    UTL_SV_BACKTRACE_METHOD();
    const utl_SVHdr &hd = utl_SVHdr::GetHdr(HD);
    if (hd.IsObject()) {
	StringS temp = "Object";
	return temp;
    }
    if ((hd.RD.Type == SV_PIN) && (hd.RD.Cfg == SV_SCALAR_M)) 	// exception for PinM
	return utl_PinM(hd.RD.GetPgid()).GetText();
    if (hd.RD.GetPtr() != NULL)
        return hd.RD.GetPtr() -> GetText();
    if (hd.RD.IsInHdr)
    {
        std::stringstream strm;
        strm << *this;
        return StringS(strm.str().c_str());
    }
    StringS temp = "UTL_VOID";
    return temp;
}

void BasicVar::
Print() const
{
    UTL_SV_BACKTRACE_METHOD();
    const utl_SVHdr &hd = utl_SVHdr::GetHdr(HD);
    if (hd.IsObject())
	((Object *)this) -> Print();
    else
        cout << *this;
    cout << endl;
}

template<UTL::SV_TYPE TYPE1, UTL::SV_TYPE TYPE2> struct ValidConversion { enum { value = false }; };

template<> struct ValidConversion<UTL::SV_INT,UTL::SV_UINT> { enum { value = true }; };
template<> struct ValidConversion<UTL::SV_UINT,UTL::SV_INT> { enum { value = true }; };

template<> struct ValidConversion<UTL::SV_INT,UTL::SV_FLOAT> { enum { value = true }; };
template<> struct ValidConversion<UTL::SV_FLOAT,UTL::SV_INT> { enum { value = true }; };

template<> struct ValidConversion<UTL::SV_FLOAT,UTL::SV_UINT> { enum { value = true }; };
template<> struct ValidConversion<UTL::SV_UINT,UTL::SV_FLOAT> { enum { value = true }; };

template<class T,
         UTL::SV_TYPE TYPE,
         UTL::SV_CONFIG CFG,
         bool Valid = sv_traits::external_types<T>::CFG == CFG && ValidConversion<sv_traits::external_types<T>::TYPE,TYPE>::value>
struct ConvertHelper_impl
{
    template<class DATA>
    static bool execute(DATA & data)
    {
        return false;
    }
};

template<class T,
         UTL::SV_TYPE TYPE,
         UTL::SV_CONFIG CFG>
struct ConvertHelper_impl<T,TYPE,CFG,true>
{
    template<class DATA>
    static bool execute(DATA & data)
    {
        typedef sv_traits::types<TYPE,CFG> types;
        typedef typename types::external_type EXT;

        const EXT & ext = static_cast<const EXT &>(data._var);
        data._retVal = ext.operator const T();
        return true;
    }
};



template<class T>
struct ConvertHelper
{
    ConvertHelper(const BasicVar & var, T & retVal) : _var(var), _retVal(retVal) {}

    template<SV_TYPE TYPE, SV_CONFIG CFG>
    bool operator()()
    {
        ConvertHelper_impl<T,TYPE,CFG>::execute(*this);

        return true;
    }
    T & _retVal;
    const BasicVar & _var;
};

template<class T>
ConvertHelper<T> MakeConvertHelper(const BasicVar & bv, T & ot)
{
    return ConvertHelper<T>(bv,ot);
}


template<class T>
T ConvertToT(const BasicVar & ot)
{
    typedef typename sv_traits::external_types<T>::types types;
    SV_CONFIG cfg = ot.GetConfig();

    typedef typename types::external_type EXT;

    EXT retVal(UTL_VOID);

    if (cfg == types::CFG)
    {
        SV_TYPE type = ot.GetType();
        if (type == types::TYPE)
            retVal = static_cast<const T &>(ot);
        else if ((types::TYPE == SV_INT ||
             types::TYPE == SV_UINT ||
             types::TYPE == SV_FLOAT) &&
            (type == SV_INT ||
             type == SV_UINT ||
             type == SV_FLOAT))
            SV_DoubleDispatch(type,cfg, MakeConvertHelper(ot, retVal));
    }

    return retVal;
}

const PinM BasicVar::
GetPinM() const
{
    UTL_SV_BACKTRACE_METHOD();
    return ConvertToT<PinM>(*this);
}

const PinML BasicVar::
GetPinML() const
{
    UTL_SV_BACKTRACE_METHOD();
    return ConvertToT<PinML>(*this);
}

#define SV_TYPE_IMPL(display,pre,post,type,cfg) \
    const pre ## post BasicVar::Get ## display ## post () const \
    {                                                           \
        UTL_SV_BACKTRACE_METHOD();                              \
        return ConvertToT<pre ## post>(*this);                  \
    }

SV_TYPES_MACRO()

#undef SV_TYPE_IMPL

typedef utl_BasicArrayOf<UTL::BasicVar, UTL::SV_TYPE_NONE,UTL::SV_CONFIG_NONE> BasicVarArrType;

const ArrayOfBasicVar BasicVar::
GetArrayOfBasicVar() const
{
    UTL_SV_BACKTRACE_METHOD();
    const utl_SVHdr &hd = utl_SVHdr::GetHdr(HD);
                // The object will be invalid if the incorrect type and configuration
                // is passed in.
    if ((hd.RD.Type == SV_ARRAY_OF) && (hd.RD.Cfg == SV_CONFIG_NONE)) {
        if ((GetArrayType() == SV_TYPE_NONE) && (GetArrayConfig() == SV_CONFIG_NONE)) {
            const ArrayOfBasicVar &other = *((const ArrayOfBasicVar *)this);

            // diana, 6/10/08  --  Remove restriction that this not be a fixed type array
            // I need this to return the ArrayOfBasicVar for all the arrays so that I can
            // then ask it its type and config - Mark D. says he thinks this is ok and if 
            // later it is a problem then I'll have to use the backdoor instead
            ArrayOfBasicVar temp = other;                           // should smart copy
            return temp;
        }
        // Do a copy of all elements into a new ArrayOfBasicVar
        else
        {
            ArrayOfBasicVar temp;
            utl_SVHdr &ohd = *utl_BackDoor::GetHeader(temp);
            const utl_BasicArrayOfVar * ptr = dynamic_cast<const utl_BasicArrayOfVar *>(hd.RD.GetPtr());
            BasicVarArrType * optr = dynamic_cast<BasicVarArrType *>(ohd.RD.GetPtr());
            if (optr && ptr)
            {
                ptr->CopyTo(optr);
                return temp;
            }
        }
    }
    return UTL_VOID;
}

template<class T>
T ConvertArrayOfToT(const BasicVar & ot)
{
    typedef typename sv_traits::external_types<T>::types types;
    T retVal(UTL_VOID);

    if ((ot.GetType() == SV_ARRAY_OF && ot.GetConfig() == SV_CONFIG_NONE) &&
        (ot.GetArrayType() == types::TYPE && ot.GetArrayConfig() == types::CFG))
        retVal = static_cast<const T &>(ot);
    return retVal;
}



#define SV_TYPE_IMPL(display,pre,post,type,cfg) \
    const ArrayOf ## pre ## post BasicVar::GetArrayOf ## display ## post () const   \
    {                                                                               \
        UTL_SV_BACKTRACE_METHOD();                                                  \
        return ConvertArrayOfToT<ArrayOf ## pre ## post>(*this);                    \
    }

SV_TYPES_MACRO()

#undef SV_TYPE_IMPL

const ArrayOfPinM BasicVar::
GetArrayOfPinM() const
{
    UTL_SV_BACKTRACE_METHOD();
    const utl_SVHdr &hd = utl_SVHdr::GetHdr(HD);
                // The object will be invalid if the incorrect type and configuration
                // is passed in.
    if ((hd.RD.Type == SV_ARRAY_OF) && (hd.RD.Cfg == SV_CONFIG_NONE)) {
        if ((GetArrayType() == SV_PIN) && (GetArrayConfig() == SV_SCALAR_M)) {
            const ArrayOfPinM &other = *((const ArrayOfPinM *)this);        // need one of them to check fixed type
            ArrayOfPinM temp = other;                           // should smart copy
            return temp;
        }
    }
    return UTL_VOID;
}

const ArrayOfPinML BasicVar::
GetArrayOfPinML() const
{
    UTL_SV_BACKTRACE_METHOD();
    const utl_SVHdr &hd = utl_SVHdr::GetHdr(HD);
                // The object will be invalid if the incorrect type and configuration
                // is passed in.
    if ((hd.RD.Type == SV_ARRAY_OF) && (hd.RD.Cfg == SV_CONFIG_NONE)) {
        if ((GetArrayType() == SV_PIN) && (GetArrayConfig() == SV_LIST_M)) {
            const ArrayOfPinML &other = *((const ArrayOfPinML *)this);        // need one of them to check fixed type
            ArrayOfPinML temp = other;                           // should smart copy
            return temp;
        }
    }
    return UTL_VOID;
}

bool BasicVar::
CreatedAsBasicVar() const
{
    UTL_SV_BACKTRACE_METHOD();
    const utl_SVHdr &hd = utl_SVHdr::GetHdr(HD);
    return hd.RD.IsBasic;
}

namespace UTL{ 
ostream &operator << (ostream &st, const BasicVar &var)
{
    utl_BackDoor bd(var);
    const utl_SVHdr &hd = bd.GetHdr();
    const utl_BasicVar * ptr = hd.RD.GetPtr();
    if (!var.Valid())
        st << "UTL_VOID";
    else if (hd.RD.Type == SV_PIN && hd.RD.Cfg == SV_SCALAR_M)
        st << (const char*)var.GetText();
    else if (hd.RD.IsInHdr && 
             hd.RD.Cfg == UTL::SV_SCALAR_S &&
             !hd.RD.Val().GetVoid())
    {
        switch(hd.RD.Type)
        {
        case UTL::SV_INT:
            reinterpret_cast<const utl_SInHdr<UTL::SV_INT>&>(var).Print(st);
            break;
        case UTL::SV_UINT:
            reinterpret_cast<const utl_SInHdr<UTL::SV_UINT>&>(var).Print(st);
            break;
        case UTL::SV_FLOAT:
            reinterpret_cast<const utl_SInHdr<UTL::SV_FLOAT>&>(var).Print(st);
            break;
        case UTL::SV_BOOL:
            reinterpret_cast<const utl_SInHdr<UTL::SV_BOOL>&>(var).Print(st);
            break;
        case UTL::SV_ENUM:
            reinterpret_cast<const utl_SInHdr<UTL::SV_ENUM>&>(var).Print(st);
            break;
        default: break;
        }
    }
    else if (ptr != NULL)
        ptr->Print(st);
    else
        st << "UTL_VOID";
    
    return st;
}
} // namespace UTL 


// ***************************************************************************** 

static const BasicVar &GetErrorObj()
{
    const BasicVar * ptr = BackTrace::utl_BackTrace::ErrorObject();
    return (ptr && BackTrace::utl_BackTrace::InUTLFunc()) ? *ptr : UTL_VOID;
}

static void StuffErrorMessage(stringstream &strm, const char *str)
{
    if (BackTrace::utl_BackTrace::InUTLFunc())
    {
        const BasicVar * ptr = BackTrace::utl_BackTrace::ErrorObject();
        strm << BackTrace::utl_BackTrace::TopLevelFunc() << endl;
    }
    if (str != NULL)
	strm << str;
}

UTL_ERR_DIALOG_ANSWER utl_SVReportError(UTL_ERR_CODE code, const char *str)
{
    stringstream strm;
    StuffErrorMessage(strm, str);
    return UTL_ReportError(code, strm.str().c_str(), NO_SITES, GetErrorObj(), __FILE__, __LINE__);
}

UTL_ERR_DIALOG_ANSWER utl_SVReportError(UTL_ERR_CODE code, const PinML &pins, const char *str)
{
    stringstream strm;
    StuffErrorMessage(strm, str);
    return UTL_ReportError(code, strm.str().c_str(), pins, NO_SITES,  GetErrorObj(), __FILE__, __LINE__);
}

UTL_ERR_DIALOG_ANSWER utl_SVReportError(UTL_ERR_CODE code, SITE site, const char *str)
{
    stringstream strm;
    StuffErrorMessage(strm, str);
    return UTL_ReportError(code, strm.str().c_str(), site,  GetErrorObj(), __FILE__, __LINE__);
}

UTL_ERR_DIALOG_ANSWER utl_SVReportError(UTL_ERR_CODE code, const PinML &pins, SITE site, const char *str)
{
    stringstream strm;
    StuffErrorMessage(strm, str);
    return UTL_ReportError(code, strm.str().c_str(), pins, site,  GetErrorObj(), __FILE__, __LINE__);
}

// ***************************************************************************** 

template<UTL::SV_CONFIG CFG>
const std::type_info * GetEnumType_impl(UTL::BasicVar & var)
{
    typedef Common<UTL::SV_ENUM,CFG> COMMON;
    typedef typename COMMON::EXT EXT;
    EXT & ext = static_cast<EXT&>(var);
    BOOST_AUTO_TPL(ptr,COMMON::GetPtr(ext));
    if (ptr)
        return ptr->GetExt().GetType();

    return NULL;
}

const std::type_info * GetEnumType(UTL::BasicVar & var)
{
    const utl_StdHdr & hd = COMMON::GetHdr(var);
    if (hd.RD.Type == UTL::SV_ENUM)
    {
        switch(hd.RD.Cfg)
        {
          case SV_SCALAR_S: return GetEnumType_impl<SV_SCALAR_S>(var);
          case SV_ARRAY_S1D: return GetEnumType_impl<SV_ARRAY_S1D>(var);
          case SV_ARRAY_S2D: return GetEnumType_impl<SV_ARRAY_S2D>(var);
          case SV_ARRAY_S3D: break;
          case SV_LIST_S: return GetEnumType_impl<SV_LIST_S>(var);
          case SV_SCALAR_M: return GetEnumType_impl<SV_SCALAR_M>(var);
          case SV_ARRAY_M1D: return GetEnumType_impl<SV_ARRAY_M1D>(var);
          case SV_ARRAY_M2D: return GetEnumType_impl<SV_ARRAY_M2D>(var);
          case SV_ARRAY_M3D: break;
          case SV_LIST_M: return GetEnumType_impl<SV_LIST_M>(var);
          default: break;
        }
    }
    return NULL;
}

void AssignExprStrToBasicVar(BasicVar & var, const StringS & expr_str)
{
    const utl_SVHdr &hd = COMMON::GetHdr(var);
    if (hd.RD.Type == SV_ARRAY_OF || hd.RD.Type == SV_OBJECT || hd.RD.IsObj)
    {
        var = UTL_VOID;
        return;
    }

    if (utl_Expression::InitDone() && expr_str && expr_str[0] != '\0')
    {
        std::unique_ptr<Expr> expr(new(BASE_SHMINFO) Expr());
        ExprType exprType;
        SV_TYPE arrType = SV_TYPE_NONE;
        SV_CONFIG arrCfg = SV_CONFIG_NONE;
        UTL_MidUtil::SVTypeToExprType(exprType, arrType, arrCfg, hd.RD.Type, hd.RD.Cfg, "");
        expr->FixType(exprType);
        expr->Change(expr_str);

        BasicVar temp;
        utl_StdHdr & ohd = COMMON::GetHdr(temp);

        ohd.RD.TypeUL = hd.RD.TypeUL;
        ohd.RD.Type = hd.RD.Type;
        ohd.RD.Cfg = hd.RD.Cfg;


        const std::type_info * type_info = GetEnumType(var);

        if (ExprToBasicVar(*expr,temp,type_info,false,hd.RD.TypeUL))
        {
          if (temp.Valid())
          {
            var = temp;
            return;
          }
        }
    }
    var = UTL_VOID;
    utl_SVReportError(UTL_ERR_INVALID_PARAMETER, "Invalid expression.");
}

// Convert enums to string
const char * utl_TypeName(SV_TYPE type)
{
    switch(type)
    {
    case SV_TYPE_NONE : return "SV_TYPE_NONE";
    case SV_INT       : return "SV_INT";
    case SV_UINT      : return "SV_UINT";
    case SV_FLOAT     : return "SV_FLOAT";
    case SV_BOOL      : return "SV_BOOL";
    case SV_STRING    : return "SV_STRING";
    case SV_PIN       : return "SV_PIN";
    case SV_OBJECT    : return "SV_OBJECT";
    case SV_ENUM      : return "SV_ENUM";
    case SV_ARRAY_OF  : return "SV_ARRAY_OF";
    case SV_MAX_TYPE  : return "SV_MAX_TYPE";
    }
    return "";
}

const char * utl_ConfigName(SV_CONFIG cfg)
{
    switch(cfg)
    {
    case SV_CONFIG_NONE: return "SV_CONFIG_NONE";
    case SV_SCALAR_S   : return "SV_SCALAR_S";
    case SV_SCALAR_M   : return "SV_SCALAR_M";
    case SV_ARRAY_S1D  : return "SV_ARRAY_S1D";
    case SV_ARRAY_M1D  : return "SV_ARRAY_M1D";
    case SV_ARRAY_S2D  : return "SV_ARRAY_S2D";
    case SV_ARRAY_M2D  : return "SV_ARRAY_M2D";
    case SV_ARRAY_S3D  : return "SV_ARRAY_S3D";
    case SV_ARRAY_M3D  : return "SV_ARRAY_M3D";
    case SV_LIST_S     : return "SV_LIST_S";
    case SV_LIST_M     : return "SV_LIST_M";
    case SV_MAX_CONFIG : return "SV_MAX_CONFIG";
    }
    return "";
}

const char * utl_ConfigSuffix(SV_CONFIG cfg)
{
    switch(cfg)
    {
    case SV_CONFIG_NONE: return "";
    case SV_SCALAR_S   : return "S";
    case SV_SCALAR_M   : return "M";
    case SV_ARRAY_S1D  : return "S1D";
    case SV_ARRAY_M1D  : return "M1D";
    case SV_ARRAY_S2D  : return "S2D";
    case SV_ARRAY_M2D  : return "M2D";
    case SV_ARRAY_S3D  : return "S3D";
    case SV_ARRAY_M3D  : return "M3D";
    case SV_LIST_S     : return "SL";
    case SV_LIST_M     : return "ML";
    case SV_MAX_CONFIG : return "";
    }
    return "";
}

std::string utl_GetTypeName(const type_info * type)
{
    // Optimize TM_RESULT enum type as most commonly used in datalog
    static const std::type_info * TM_RESULT_TYPE = &typeid(TM_RESULT);
    if (type == TM_RESULT_TYPE)
        return "TM_RESULT";

    int status;
    char *realname;
    std::string temp;
    if (!type)
        return temp;

    temp = type->name();
    realname = __cxxabiv1::demangle( temp.c_str(), 0, 0, &status );

    if( status == 0 )
    {
        temp = realname;
    }

    // Remove anything before the last :
    // ie: UTL::, LTXC::FuncTest::, etc
    auto pos = temp.rfind(':');
    if (pos != std::string::npos)
        temp = temp.substr(pos+1);

    free( realname );
    return temp;

}
