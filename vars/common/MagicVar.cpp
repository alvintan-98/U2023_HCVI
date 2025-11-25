#include "VarInternals.h"
#include <limits>
#include "VarMacros.h"

// Global variables

namespace UTL{ 
MagicVar UTL_VOID(UTL_MAGIC_VOID);

UTL_VOID_VALUE_TYPE::UTL_VOID_VALUE_TYPE()
{
}

UTL_VOID_VALUE_TYPE::operator int () const
{
    return std::numeric_limits<int>::max() - 17;
}
UTL_VOID_VALUE_TYPE::operator double () const
{
    return 8.589934592e9;
}
UTL_VOID_VALUE_TYPE::operator unsigned () const
{
    return std::numeric_limits<unsigned>::max() - 17;
}

template<class T>
bool IsVoidValueInHdr(T const & var)
{
    typedef CommonUtils<SV_TYPE_NONE,SV_CONFIG_NONE> COMMON;
    BOOST_AUTO(ptr,COMMON::GetPtr(var));
    if (ptr)
        return ptr->IsVoidValue();
    return false;
}

bool UTL_VOID_VALUE_TYPE::operator==(const BasicVar & ot) const
{
    SV_TYPE type = ot.GetType();
    SV_CONFIG cfg = ot.GetConfig();
    if ( type == SV_INT || type == SV_UINT || type == SV_FLOAT )
    {
        if (cfg == SV_SCALAR_S && IsInHeader(type,cfg))
        {
            switch(type)
            {
            case SV_INT:
                return IsVoidValueInHdr(static_cast<IntS const &>(ot));
            case SV_UINT:
                return IsVoidValueInHdr(static_cast<UnsignedS const &>(ot));
            case SV_FLOAT:
                return IsVoidValueInHdr(static_cast<FloatS const &>(ot));
            default: break;
            }
        }
        else
        {
            const utl_BasicVar * ptr = utl_BackDoor(ot).GetRawPtr();
            if (ptr)
                return ptr->IsVoidValue();
        }
        return false;
    }
    return false;
}

bool UTL_VOID_VALUE_TYPE::operator==(const int & ot) const
{
    return ot == operator int();
}
bool UTL_VOID_VALUE_TYPE::operator==(const double & ot) const
{
    return ot == operator double();
}
bool UTL_VOID_VALUE_TYPE::operator==(const unsigned & ot) const
{
    return ot == operator unsigned();
}

std::ostream & operator<<(std::ostream & st, const UTL_VOID_VALUE_TYPE &)
{
    st << "UTL_VOID_VALUE";
    return st;
}

const UTL_VOID_VALUE_TYPE UTL_VOID_VALUE;

// This is the max float value to represent a fail value in Float.
// We can count down if more such numbers are necessary i.e. 0x1.fffffdp127
// where p127 is 2 to the power of 127.
const double UTL_FAIL_VALUE = 0x1.fffffep127; // about 3.4028234e+38

bool operator == (const MagicVar & lh, const BasicVar & rh)
{
    UTL_BACKTRACE_FUNCTION();
    return rh == lh;
}

bool operator != (const MagicVar & lh, const BasicVar & rh)
{
    UTL_BACKTRACE_FUNCTION();
    return rh != lh;
}

bool operator == (const MagicVar & lh, const Object & rh)
{
    UTL_BACKTRACE_FUNCTION();
    return rh == lh;
}

bool operator != (const MagicVar & lh, const Object & rh)
{
    UTL_BACKTRACE_FUNCTION();
    return rh != lh;
}


// ***************************************************************************** 
// MagicVar class

MagicVar::
MagicVar(int which) : BasicVar(SV_TYPE_NONE)
{
    utl_SVHdr &hd = utl_SVHdr::GetHdr(HD);
    if ( (which >= UTL_MAGIC_VOID) && (which <= UTL_MAGIC_SPARE2) )
        hd.RD.MType = (UTL_MAGIC_TYPE)which;
}

MagicVar::
MagicVar(const MagicVar &ot) : BasicVar(SV_TYPE_NONE)
{
    utl_SVHdr &hd = utl_SVHdr::GetHdr(HD);
    const utl_SVHdr &ohd = utl_SVHdr::GetHdr(ot.HD);
    if ( (ohd.RD.Type != SV_TYPE_NONE) || (ohd.RD.GetPtr() != NULL) )
        utl_SVReportError(UTL_ERR_TYPE_CHANGE, "Attempt to modify UTL_VOID's type");
    hd.HD = ot.HD;
}

MagicVar::
~MagicVar()
{
}

MagicVar &MagicVar::
operator = (const MagicVar &ot)
{
    UTL_SV_BACKTRACE_METHOD();
    utl_SVHdr &hd = utl_SVHdr::GetHdr(HD);
    const utl_SVHdr &ohd = utl_SVHdr::GetHdr(ot.HD);
    if ( (ohd.RD.Type != SV_TYPE_NONE) || (ohd.RD.GetPtr() != NULL) )
        utl_SVReportError(UTL_ERR_TYPE_CHANGE, "Attempt to modify UTL_VOID's type");
    hd.HD = ot.HD;
    return *this;
}

// Casts

#define GLOBAL_MACRO(name) \
    MagicVar::operator name & () const { return reinterpret_cast<name &>(UTL_VOID); } \

#define SV_TYPE_IMPL(display, pre, post, type, cfg) \
    GLOBAL_MACRO(pre ## post) \
    GLOBAL_MACRO(ArrayOf ## pre ## post)

SV_TYPES_MACRO_WITH_PIN()

GLOBAL_MACRO(ArrayOfBasicVar)

#undef SV_TYPE_IMPL

// ObjectAccess

#define OA_TYPE_IMPL(display, type) \
    GLOBAL_MACRO(display)
OA_TYPES_MACRO()

GLOBAL_MACRO(Object)

#undef OA_TYPE_IMPL
#undef GLOBAL_MACRO

}                                                                      // namespace UTL
