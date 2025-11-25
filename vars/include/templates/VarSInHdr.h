#pragma once
#include "utl_ObjHdr.h"
#include <iostream>
#include "templates/Traits.h"
#include "templates/VarCommonGeneric.h"
#include "templates/ExtendedData.h"
#include <boost/utility.hpp>
#include "EnumSupport.h"

// Float support from VarSupport.h
namespace utl_Float
{
    UTL::SV_UNIT_RANGE utl_CalcUnitRange(double);
    double utl_GetUnitRange(const UTL::SV_UNIT_RANGE &);
    double utl_GetUnitMulti(const UTL::SV_UNIT_RANGE &);
    char utl_GetRangeChar(const UTL::SV_UNIT_RANGE &);
}


template<UTL::SV_TYPE TYPE>
struct TypeHelper
{
    template<class T>
    static void Print(const T & hdr, std::ostream & strm)
    {
        strm << hdr.Val();
    }

};

template<>
struct TypeHelper<UTL::SV_FLOAT>
{
    typedef LTXC::ExtendedData<UTL::SV_FLOAT> EXTTYPE;
    template<class T>
    static void Print(const T & hdr, std::ostream & strm)
    {
        double Val = hdr.Val();
        const EXTTYPE & ext = hdr.GetExt();
        int Precision = ext.GetPrecision();
        const std::string & Units = ext.GetUnits();
        UTL::SV_UNIT_RANGE UnitRange = ext.GetRange();

        const std::streamsize oldPrecision = strm.precision();
        // If the precision is set on the float, it overrides the precision
        // set on the stream
        if ( Precision > 0 )
            strm.precision(Precision);

        if ( !Units.empty()  )
        {
            UTL::SV_UNIT_RANGE rng = (UnitRange == UTL::SV_RANGE_AUTO) ? utl_Float::utl_CalcUnitRange(Val) : UnitRange;
            strm << (Val * utl_Float::utl_GetUnitMulti(rng));
            char RangeChar = utl_Float::utl_GetRangeChar(rng);
            if ( RangeChar != '\0' )
                strm << RangeChar;
            strm << Units;
        }
        else
            strm << Val;

        strm.precision(oldPrecision);
    }
};

template<>
struct TypeHelper<UTL::SV_ENUM>
{
    typedef LTXC::ExtendedData<UTL::SV_ENUM> EXTTYPE;
    template<class T>
    static void Print(const T & hdr, std::ostream & strm)
    {
        int Val = hdr.Val();
        const EXTTYPE & ext = hdr.GetExt();

        LTXC::SVEnumMap::GetValueName(ext.ptr, Val, strm, true);
    }
};

template<UTL::SV_TYPE TYPE>
class utl_SInHdr
{
    typedef sv_traits::types<TYPE,UTL::SV_SCALAR_S> types;
    typedef typename types::data_type DT;
    typedef LTXC::ExtendedData<TYPE> EXTTYPE;
    enum
    {
        HasExt = LTXC::ExtendedData<TYPE>::HasExt
    };
public:
    void Construct()
    {
        Hdr.RD.Type = TYPE;
        Hdr.RD.Cfg = UTL::SV_SCALAR_S;
        Hdr.RD.IsInHdr = true;
        Hdr.SetGuard();
    }

    template<class T>
    void Construct(T ot)
    {
        Construct();
        SetVal(ot);
    }

    void Reference(utl_SInHdr & ot)
    {
        Construct();
        Hdr.RD.IsSlave = ot.Hdr.RD.IsSlave;
        Hdr.RD.IsBasic = ot.Hdr.RD.IsBasic;
        Hdr.RD.TypeUL = ot.Hdr.RD.TypeUL;
        Hdr.RD.Val().Reference(ot.Hdr.RD.Val());
    }

    void Destroy()
    {
        Hdr.RD.Val().Destroy();
    }

    bool IsVoid() const
    {
        return Hdr.RD.IsInHdr ? Hdr.RD.Val().GetVoid() : (Hdr.RD.GetPtr() == NULL);
    }

    void SetVoid(bool val)
    {
        Hdr.RD.Val().SetVoid(val);
    }

    int GetNumRefs() const
    {
        return 0;
    }

    void IncRefs() {}

    int GetDimension(int dim) const
    {
        return((dim >= 0) && (dim <= 1)) ? 1 : 0;
    }

    inline bool IsOptForLoadedSites() const
    {
        return false;
    }

    inline void OptForLoadedSites(bool opt_loaded = true) {}

    static utl_SInHdr * ObtainObj()
    {
        return NULL;
    }

    

    template<class T>
    static utl_SInHdr * ObtainObj(T)
    {
        return NULL;
    }

    UTL::hdr_handle GetHandle(UTL::SV_TYPE,UTL::SV_CONFIG) const
    {
        return UTL::hdr_handle();
    }

    void Print(std::ostream & strm) const
    {
        TypeHelper<TYPE>::Print(*this,strm);
    }


    // Operators

    bool operator==(const utl_SInHdr & ot) const
    {
        return (Val() == ot.Val() || (IsVoid() && ot.IsVoid()));
    }

    bool operator!=(const utl_SInHdr & ot) const
    {
        return !operator==(ot);
    }

    bool operator>(const utl_SInHdr & ot) const
    {
        if (IsVoid() && ot.IsVoid())
            return false;
        return Val() > ot.Val();
    }

    bool operator<(const utl_SInHdr & ot) const
    {
        if (IsVoid() && ot.IsVoid())
            return false;
        return Val() < ot.Val();
    }

    bool operator>=(const utl_SInHdr & ot) const
    {
        if (IsVoid() && ot.IsVoid())
            return false;
        return Val() >= ot.Val();
    }

    bool operator<=(const utl_SInHdr & ot) const
    {
        if (IsVoid() && ot.IsVoid())
            return false;
        return Val() <= ot.Val();
    }

    utl_SInHdr & operator=(const utl_SInHdr & ot)
    {
        Hdr.SetGuard();
        if (ot.Hdr.IsValid())
        {
            Val() = ot.Val();
            SetVoid(ot.IsVoid());
        }
        else
            SetVoid(true);

        // Copy ext regardless as it may contain Enum data
        if (HasExt)
            Hdr.RD.Val().SetExt(ot.Hdr.RD.Val().GetExt());
        Hdr.RD.IsInHdr = true;
        return *this;
    }

    template<class T>
    utl_SInHdr & operator=(T ot)
    {
        Val() = ot;
        return *this;
    }

    template<class T>
    utl_SInHdr & operator+=(T ot)
    {
        Val() += ot;
        return *this;
    }

    template<class T>
    utl_SInHdr & operator-=(T ot)
    {
        Val() -= ot;
        return *this;
    }

    template<class T>
    utl_SInHdr & operator*=(T ot)
    {
        Val() *= ot;
        return *this;
    }

    template<class T>
    utl_SInHdr & operator/=(T ot)
    {
        Val() /= ot;
        return *this;
    }

    template<class T>
    utl_SInHdr & operator%=(T ot)
    {
        Val() %= ot;
        return *this;
    }

    template<class T>
    utl_SInHdr & operator>>=(T ot)
    {
        Val() >>= ot;
        return *this;
    }

    template<class T>
    utl_SInHdr & operator<<=(T ot)
    {
        Val() <<= ot;
        return *this;
    }

    template<class T>
    utl_SInHdr & operator^=(T ot)
    {
        Val() ^= ot;
        return *this;
    }

    template<class T>
    utl_SInHdr & operator&=(T ot)
    {
        Val() &= ot;
        return *this;
    }

    template<class T>
    utl_SInHdr & operator|=(T ot)
    {
        Val() |= ot;
        return *this;
    }

    utl_SInHdr & operator ++ (int)
    {
        Val()++;
        return *this;
    }

    utl_SInHdr & operator ++ ()
    {
        ++Val();
        return *this;
    }

    utl_SInHdr & operator -- (int)
    {
        Val()--;
        return *this;
    }

    utl_SInHdr & operator -- ()
    {
        --Val();
        return *this;
    }

    void operator ! ()
    {
        SetVal(!Val());
    }

    void operator ~ ()
    {
        SetVal(~Val());
    }

    void operator - ()
    {
        SetVal(-Val());
    }

    void operator + ()
    {
        SetVal(+Val());
    }

    const DT RotateLeft(int bits, unsigned wordsize) const
    {
        DT val = Val();
        if (bits < wordsize)
            bits = (bits % wordsize);
        int mask = (1 << wordsize) - 1;
        int64_t b1 = (val & mask) | (int64_t(val & mask) << wordsize);
        b1 <<= bits;
        DT ret = (DT)((b1 >> wordsize) & mask) | (val & ~mask);
        return ret;
    }
    const DT RotateRight(int bits, unsigned wordsize) const
    {
        DT val = Val();
        if (bits < wordsize)
            bits = (bits % wordsize);
        int mask = (1 << wordsize) - 1;
        int64_t b1 = (val & mask) | (int64_t(val & mask) << wordsize);
        b1 >>= bits;
        DT ret = (DT)(b1 & mask) | (val & ~mask);
        return ret;  
    }

    // Accessors

    DT & Val()
    {
        return Hdr.RD.Val().template GetDataRef<DT>();
    }

    const DT Val() const
    {
        return Hdr.RD.Val().template GetData<DT>();
    }

    void SetVal(DT ot)
    {
        Hdr.RD.Val().SetData(ot);
    }

    operator const DT () const
    {
        return Val();
    }

    const DT GetSingleValue() const
    {
        return Val();
    }

    const DT GetValue() const
    {
        return Val();
    }

    template<class T>
    bool SafeCopy(const T & ot)
    {
        *this = ot;
        return true;
    }

    DT * ValPtr()
    {
        return &(Hdr.RD.Val().template GetDataRef<DT>());
    }

    const DT * ValPtr() const
    {
        return &(Hdr.RD.Val().template GetDataRef<DT>());
    }

    bool GetPointers(DT *&p1, DT *&p2)
    {
        p1 = p2 = ValPtr();
        ++p2;
        return true;
    }
    bool GetPointers(const DT *&p1, const DT *&p2) const
    {
        p1 = p2 = ValPtr();
        ++p2;
        return true;
    }

    template<class T>
    typename boost::disable_if<boost::is_same<DT,typename boost::remove_reference<typename boost::remove_cv<T>::type>::type>,bool>::type
    GetPointers(T *&p1, T *&p2)
    {
        p1 = p2 = NULL;
        return false;
    }
    template<class T>
    typename boost::disable_if<boost::is_same<DT,typename boost::remove_reference<typename boost::remove_cv<T>::type>::type>,bool>::type
    GetPointers(const T *&p1, const T *&p2) const
    {
        p1 = p2 = NULL;
        return false;
    }

    bool GetInternalData(DT *&start, DT *&last)
    {
        start = last = ValPtr();
        return true;
    }

    bool GetInternalData(const DT *&start, const DT *&last) const
    {
        start = last = ValPtr();
        return true;
    }

    bool IsSingleValue() const
    {
        return true;
    }

    const EXTTYPE & GetExt() const
    {
        if (HasExt)
        {
            const EXTTYPE * ext = GetExtPtr();
            if (ext)
                return *ext;
        }
        return StaticValue<EXTTYPE>::val();
    }

    const EXTTYPE * GetExtPtr() const
    {
        if (HasExt)
            return static_cast<const EXTTYPE *>(Hdr.RD.Val().GetExt());
        return NULL;
    }

    template<class T>
    void SetExt(const T & ext)
    {
        if (HasExt)
            SetExtPtr(EXTTYPE::Find(ext).get());
    }

    void SetExtPtr(const EXTTYPE * ext)
    {
        if (HasExt)
            Hdr.RD.Val().SetExt(ext);
    }

    bool IsVoidValue() const
    {
        return Val() == static_cast<DT>(UTL::UTL_VOID_VALUE);
    }

    // Float ext


    void SetUnits(const UTL::StringS & val)
    {
        EXTTYPE ext = GetExt();
        ext.SetUnits((const char *)val);
        SetExt(ext);
    }

    void SetUnits(const std::string & str)
    {
        EXTTYPE ext = GetExt();
        ext.SetUnits(str);
        SetExt(ext);
    }

    void SetUnitsIfUndefined(const UTL::StringS & val)
    {
        EXTTYPE ext = GetExt();
        ext.SetUnitsIfUndefined((const char *)val);
        SetExt(ext);
    }

    void SetUnitRange(double val)
    {
        EXTTYPE ext = GetExt();
        ext.SetRange(utl_Float::utl_CalcUnitRange(val));
        SetExt(ext);
    }

    void SetPrecision(int val)
    {
        EXTTYPE ext = GetExt();
        ext.SetPrecision(val);
        SetExt(ext);
    }

    UTL::StringS GetUnits() const
    {
        const EXTTYPE & ext = GetExt();
        
        return UTL::StringS(ext.GetUnits().c_str());
    }

    int GetPrecision() const
    {
        const EXTTYPE & ext = GetExt();

        return ext.GetPrecision();
    }

    double GetUnitRange() const
    {
        const EXTTYPE & ext = GetExt();

        return utl_Float::utl_GetUnitRange(ext.GetRange());
    }

    // Enum

    void SetEnumData(LTXC::SVEnumMap::data_ptr_type const & ptr)
    {
        EXTTYPE ext = GetExt();
        ext.SetData(ptr);
        SetExt(ext);
    }

    void SetEnumType(const std::type_info * val)
    {
        EXTTYPE ext = GetExt();
        ext.SetType(val);
        SetExt(ext);
    }

    const std::type_info * GetEnumType() const
    {
        const EXTTYPE & ext = GetExt();

        return ext.GetType();
    }

    UTL::StringS GetEnumName() const
    {
        const EXTTYPE & ext = GetExt();

        return ext.GetName().c_str();
    }

private:
    utl_SInHdr();
    utl_StdHdr Hdr;
};

template<class T> struct IsSInHdr : boost::mpl::false_
{
    typedef typename sv_traits::external_types<T>::types::internal_type internal_type;
};

#define IS_S_IN_HDR(CLASS) \
    template<> struct IsSInHdr<CLASS> : boost::mpl::true_ \
    { \
        typedef utl_SInHdr<sv_traits::external_types<CLASS>::types::TYPE> internal_type; \
    }; \
    template<> struct IsSInHdr<CLASS ## Ref> : boost::mpl::true_ \
    { \
        typedef utl_SInHdr<sv_traits::external_types<CLASS ## Ref>::types::TYPE> internal_type; \
    };

IS_S_IN_HDR(UTL::IntS);
IS_S_IN_HDR(UTL::BoolS);
IS_S_IN_HDR(UTL::UnsignedS);
IS_S_IN_HDR(UTL::FloatS);
IS_S_IN_HDR(UTL::BasicEnumS);

template<UTL::SV_TYPE TYPE, UTL::SV_CONFIG CFG> struct IsSInHdrTC : IsSInHdr<typename sv_traits::types<TYPE,CFG>::external_type> {};

inline bool IsInHeader(UTL::SV_TYPE TYPE, UTL::SV_CONFIG CFG)
{
    if (CFG == UTL::SV_SCALAR_S)
    {
        switch(TYPE)
        {
            case UTL::SV_INT:    return IsSInHdrTC<UTL::SV_INT,UTL::SV_SCALAR_S>::value;
            case UTL::SV_UINT:   return IsSInHdrTC<UTL::SV_UINT,UTL::SV_SCALAR_S>::value;
            case UTL::SV_FLOAT:  return IsSInHdrTC<UTL::SV_FLOAT,UTL::SV_SCALAR_S>::value;
            case UTL::SV_BOOL:   return IsSInHdrTC<UTL::SV_BOOL,UTL::SV_SCALAR_S>::value;
            case UTL::SV_STRING: return IsSInHdrTC<UTL::SV_STRING,UTL::SV_SCALAR_S>::value;
            case UTL::SV_PIN:    return IsSInHdrTC<UTL::SV_PIN,UTL::SV_SCALAR_S>::value;
            case UTL::SV_OBJECT: return IsSInHdrTC<UTL::SV_OBJECT,UTL::SV_SCALAR_S>::value;
            case UTL::SV_ENUM:   return IsSInHdrTC<UTL::SV_ENUM,UTL::SV_SCALAR_S>::value;
            default: break;
        }
    }
    return false;
}

template <UTL::SV_TYPE TYPE, class IF>
template <class Val, size_t V> inline
void LTXC::ExtVal<TYPE,IF>::Set(utl_SInHdr<TYPE> & ot, const Val & val)
{
    ext_type data;
    const ext_type * ext = reinterpret_cast<const ext_type *>(ot.GetExtPtr());
    if (ext)
    {
        if (!IF()(boost::get<V>(ext->data)))
            return;
        data = *ext;
    }

    boost::get<V>(data.data) = val;

    const ext_type * ptr = ext_type::Find(data).get();

    ot.SetExtPtr(ptr);
}

#undef IS_S_IN_HDR
