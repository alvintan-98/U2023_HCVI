#ifndef VAR_DATA_SUPPORT_H
#define VAR_DATA_SUPPORT_H
// *****************************************************************************
// VarTemplateSupport.h
// Template support classes to simplify SV class definitions
// *****************************************************************************

// Include type/config definitions
//#include <UnisonVars.h>

#include <VarTemplateSupport.h>
#include <UTLErrorHandler.hxx>

template<UTL::SV_TYPE VT, UTL::SV_CONFIG CFG = UTL::SV_CONFIG_NONE>
class utl_SVDataContainer
{
protected:
    typedef UTL_SV_VAR_TYPES<VT> VARTYPE;
    typedef UTL_SV_DATA_TYPE<VT,CFG> DATATYPE;
    typedef typename DATATYPE::data_type    ST;
    typedef typename VARTYPE::sv_ext_type_S SV;
public:
    utl_SVDataContainer() : data() {}
    utl_SVDataContainer(const ST & odata) : data(odata) {}
    utl_SVDataContainer(const SV & odata) : data((ST)odata) {}
    utl_SVDataContainer(const utl_SVDataContainer & ot) : data(ot.data) {}
    inline const utl_SVDataContainer & operator= (const ST & odata) { data = odata; return *this; }
    inline const utl_SVDataContainer & operator= (const utl_SVDataContainer & ot) { data = ot.data; return *this; }
    inline operator ST & () { return data; }
    inline operator const ST & () const { return data; }
    inline ST & operator * () { return data; }
    inline const ST & operator * () const { return data; }
    inline ST * operator -> () { return &data; }
    inline const ST * operator -> () const { return &data; }

    // Accessors
    ST & Data() { return data; }
    const ST & Data() const { return data; }

    // Unary Operators
    inline ST operator ~ () const { return ~data; }
    inline ST operator + () const { return +data; }
    inline ST operator - () const { return -data; }

    // Binary Operators
    inline ST operator + (const utl_SVDataContainer & ot) const { return data + ot.data; }
    inline ST operator - (const utl_SVDataContainer & ot) const { return data - ot.data; }
    inline ST operator * (const utl_SVDataContainer & ot) const { return data * ot.data; }
    inline ST operator / (const utl_SVDataContainer & ot) const { return data / ot.data; }
    inline ST operator % (const utl_SVDataContainer & ot) const { return data % ot.data; }
    inline ST operator | (const utl_SVDataContainer & ot) const { return data | ot.data; }
    inline ST operator & (const utl_SVDataContainer & ot) const { return data & ot.data; }
    inline ST operator ^ (const utl_SVDataContainer & ot) const { return data ^ ot.data; }
    inline ST operator << (const utl_SVDataContainer & ot) const { return data << ot; }
    inline ST operator >> (const utl_SVDataContainer & ot) const { return data >> ot; }

    inline ST operator + (const ST & ot) const { return data + ot; }
    inline ST operator - (const ST & ot) const { return data - ot; }
    inline ST operator * (const ST & ot) const { return data * ot; }
    inline ST operator / (const ST & ot) const { return data / ot; }
    inline ST operator % (const ST & ot) const { return data % ot; }
    inline ST operator | (const ST & ot) const { return data | ot; }
    inline ST operator & (const ST & ot) const { return data & ot; }
    inline ST operator ^ (const ST & ot) const { return data ^ ot; }
    inline ST operator << (unsigned ot) const { return data << ot; }
    inline ST operator >> (unsigned ot) const { return data >> ot; }

    inline utl_SVDataContainer & operator += (const utl_SVDataContainer & ot) { data += ot.data; return *this; }
    inline utl_SVDataContainer & operator -= (const utl_SVDataContainer & ot) { data -= ot.data; return *this; }
    inline utl_SVDataContainer & operator *= (const utl_SVDataContainer & ot) { data *= ot.data; return *this; }
    inline utl_SVDataContainer & operator /= (const utl_SVDataContainer & ot) { data /= ot.data; return *this; }
    inline utl_SVDataContainer & operator %= (const utl_SVDataContainer & ot) { data %= ot.data; return *this; }
    inline utl_SVDataContainer & operator |= (const utl_SVDataContainer & ot) { data |= ot.data; return *this; }
    inline utl_SVDataContainer & operator &= (const utl_SVDataContainer & ot) { data &= ot.data; return *this; }
    inline utl_SVDataContainer & operator ^= (const utl_SVDataContainer & ot) { data ^= ot.data; return *this; }
    inline utl_SVDataContainer & operator <<= (const utl_SVDataContainer & ot) { data <<= ot; return *this; }
    inline utl_SVDataContainer & operator >>= (const utl_SVDataContainer & ot) { data >>= ot; return *this; }

    inline utl_SVDataContainer & operator += (const ST & ot) { data += ot; return *this; }
    inline utl_SVDataContainer & operator -= (const ST & ot) { data -= ot; return *this; }
    inline utl_SVDataContainer & operator *= (const ST & ot) { data *= ot; return *this; }
    inline utl_SVDataContainer & operator /= (const ST & ot) { data /= ot; return *this; }
    inline utl_SVDataContainer & operator %= (const ST & ot) { data %= ot; return *this; }
    inline utl_SVDataContainer & operator |= (const ST & ot) { data |= ot; return *this; }
    inline utl_SVDataContainer & operator &= (const ST & ot) { data &= ot; return *this; }
    inline utl_SVDataContainer & operator ^= (const ST & ot) { data ^= ot; return *this; }
    inline utl_SVDataContainer & operator <<= (unsigned ot) { data <<= ot; return *this; }
    inline utl_SVDataContainer & operator >>= (unsigned ot) { data >>= ot; return *this; }

    inline bool operator == (const utl_SVDataContainer & ot) const { return data == ot.data; }
    inline bool operator != (const utl_SVDataContainer & ot) const { return data != ot.data; }
    inline bool operator <  (const utl_SVDataContainer & ot) const { return data <  ot.data; }
    inline bool operator <= (const utl_SVDataContainer & ot) const { return data <= ot.data; }
    inline bool operator >  (const utl_SVDataContainer & ot) const { return data >  ot.data; }
    inline bool operator >= (const utl_SVDataContainer & ot) const { return data >= ot.data; }

    inline bool operator == (const ST & ot) const { return data == ot; }
    inline bool operator != (const ST & ot) const { return data != ot; }
    inline bool operator <  (const ST & ot) const { return data <  ot; }
    inline bool operator <= (const ST & ot) const { return data <= ot; }
    inline bool operator >  (const ST & ot) const { return data >  ot; }
    inline bool operator >= (const ST & ot) const { return data >= ot; }
private:
    ST data;
};

// These should never be called - it's a stub to allow operators to work for SV templates whose ST types have no equivalent operators
#define UTL_SV_DEFINE_NOOP_BINARY_OPERATOR(_type,_cfg,_operation) \
    template<> inline UTL_SV_DATA_TYPE<_type,_cfg>::data_type utl_SVDataContainer<_type,_cfg>::operator _operation(const UTL_SV_DATA_TYPE<_type,_cfg>::data_type &) const { UTL_ReportError(UTL_ERR_INTERNAL,"Internal error"); return UTL_SV_DATA_TYPE<_type,_cfg>::data_type(); } \
    template<> inline UTL_SV_DATA_TYPE<_type,_cfg>::data_type utl_SVDataContainer<_type,_cfg>::operator _operation(const utl_SVDataContainer &) const { UTL_ReportError(UTL_ERR_INTERNAL,"Internal error"); return UTL_SV_DATA_TYPE<_type,_cfg>::data_type(); }
#define UTL_SV_DEFINE_NOOP_UNARY_OPERATOR(_type,_cfg,_operation) \
    template<> inline UTL_SV_DATA_TYPE<_type,_cfg>::data_type utl_SVDataContainer<_type,_cfg>::operator _operation() const { UTL_ReportError(UTL_ERR_INTERNAL,"Internal error"); return UTL_SV_DATA_TYPE<_type,_cfg>::data_type(); }

#define UTL_SV_DEFINE_NOOP_FLOAT(CFG) \
    UTL_SV_DEFINE_NOOP_BINARY_OPERATOR(UTL::SV_FLOAT,CFG,|); \
    UTL_SV_DEFINE_NOOP_BINARY_OPERATOR(UTL::SV_FLOAT,CFG,&); \
    UTL_SV_DEFINE_NOOP_BINARY_OPERATOR(UTL::SV_FLOAT,CFG,^); \
    UTL_SV_DEFINE_NOOP_UNARY_OPERATOR(UTL::SV_FLOAT,CFG,~); \

UTL_SV_DEFINE_NOOP_FLOAT(UTL::SV_SCALAR_S); UTL_SV_DEFINE_NOOP_FLOAT(UTL::SV_ARRAY_S1D); UTL_SV_DEFINE_NOOP_FLOAT(UTL::SV_ARRAY_S2D);
UTL_SV_DEFINE_NOOP_FLOAT(UTL::SV_SCALAR_M); UTL_SV_DEFINE_NOOP_FLOAT(UTL::SV_ARRAY_M1D); UTL_SV_DEFINE_NOOP_FLOAT(UTL::SV_ARRAY_M2D);

#undef UTL_SV_DEFINE_NOOP_FLOAT
#undef UTL_SV_DEFINE_NOOP_UNARY_OPERATOR
#undef UTL_SV_DEFINE_NOOP_BINARY_OPERATOR

// String specialization for const char * access
template<>
class utl_SVDataContainer<UTL::SV_STRING, UTL::SV_SCALAR_S>
{
protected:
    typedef UTL_SV_DATA_TYPE<UTL::SV_STRING,UTL::SV_SCALAR_S> DATATYPE;
    typedef DATATYPE::data_type ST;
public:
    utl_SVDataContainer() : data("") {}
    utl_SVDataContainer(const ST & odata) : data(odata) {}
    utl_SVDataContainer(const utl_SVDataContainer & ot) : data(ot.data) {}
    inline const utl_SVDataContainer & operator= (const ST & odata) { data = odata; return *this; }
    inline const utl_SVDataContainer & operator= (const utl_SVDataContainer & ot) { data = ot.data; return *this; }
    inline operator ST & () { return data; }
    inline operator const ST & () const { return data; }
    inline operator const char * () const { return data.c_str(); }
    inline const char * operator * () { return data.c_str(); }
    inline const char * operator * () const { return data.c_str(); }
    inline ST * operator -> () { return &data; }
    inline const ST * operator -> () const { return &data; }

    // Accessors
    ST & Data() { return data; }
    const ST & Data() const { return data; }

    // Unary Operators
    inline ST operator ~ () const { UTL_ReportError(UTL_ERR_INTERNAL,"Internal error"); return ST(); }
    inline ST operator + () const { UTL_ReportError(UTL_ERR_INTERNAL,"Internal error"); return ST(); }
    inline ST operator - () const { UTL_ReportError(UTL_ERR_INTERNAL,"Internal error"); return ST(); }

    // Binary Operators
    inline ST operator + (const utl_SVDataContainer & ot) const { return data + ot.data; }
    inline ST operator - (const utl_SVDataContainer &) const { UTL_ReportError(UTL_ERR_INTERNAL,"Internal error"); return ST(); }
    inline ST operator * (const utl_SVDataContainer &) const { UTL_ReportError(UTL_ERR_INTERNAL,"Internal error"); return ST(); }
    inline ST operator / (const utl_SVDataContainer &) const { UTL_ReportError(UTL_ERR_INTERNAL,"Internal error"); return ST(); }
    inline ST operator | (const utl_SVDataContainer &) const { UTL_ReportError(UTL_ERR_INTERNAL,"Internal error"); return ST(); }
    inline ST operator & (const utl_SVDataContainer &) const { UTL_ReportError(UTL_ERR_INTERNAL,"Internal error"); return ST(); }

    inline utl_SVDataContainer & operator += (const utl_SVDataContainer & ot) { data += ot.data; return *this; }
    inline utl_SVDataContainer & operator -= (const utl_SVDataContainer &) { UTL_ReportError(UTL_ERR_INTERNAL,"Internal error"); return *this; }
    inline utl_SVDataContainer & operator *= (const utl_SVDataContainer &) { UTL_ReportError(UTL_ERR_INTERNAL,"Internal error"); return *this; }
    inline utl_SVDataContainer & operator /= (const utl_SVDataContainer &) { UTL_ReportError(UTL_ERR_INTERNAL,"Internal error"); return *this; }
    inline utl_SVDataContainer & operator |= (const utl_SVDataContainer &) { UTL_ReportError(UTL_ERR_INTERNAL,"Internal error"); return *this; }
    inline utl_SVDataContainer & operator &= (const utl_SVDataContainer &) { UTL_ReportError(UTL_ERR_INTERNAL,"Internal error"); return *this; }

    inline bool operator == (const utl_SVDataContainer & ot) const { return data == ot.data; }
    inline bool operator != (const utl_SVDataContainer & ot) const { return data != ot.data; }
    inline bool operator <  (const utl_SVDataContainer & ot) const { return data <  ot.data; }
    inline bool operator <= (const utl_SVDataContainer & ot) const { return data <= ot.data; }
    inline bool operator >  (const utl_SVDataContainer & ot) const { return data >  ot.data; }
    inline bool operator >= (const utl_SVDataContainer & ot) const { return data >= ot.data; }
private:
    ST data;
};

// String specialization for const char * access
template<UTL::SV_CONFIG CFG>
class utl_SVDataContainer<UTL::SV_STRING, CFG>
{
protected:
    typedef UTL_SV_DATA_TYPE<UTL::SV_STRING,CFG> DATATYPE;
    typedef typename DATATYPE::data_type ST;
public:
    utl_SVDataContainer() : data("") {}
    utl_SVDataContainer(const ST & odata) : data(odata) {}
    utl_SVDataContainer(const char * odata) : data(odata) {}
    utl_SVDataContainer(const utl_SVDataContainer & ot) : data(ot.data) {}
    inline const utl_SVDataContainer & operator= (const ST & odata) { data = odata; return *this; }
    inline const utl_SVDataContainer & operator= (const utl_SVDataContainer & ot) { data = ot.data; return *this; }
    inline operator ST & () { return data; }
    inline operator const ST & () const { return data; }
    inline ST * operator -> () { return &data; }
    inline const ST * operator -> () const { return &data; }

    // Accessors
    ST & Data() { return data; }
    const ST & Data() const { return data; }

    // Unary Operators
    inline ST operator ~ () const { UTL_ReportError(UTL_ERR_INTERNAL,"Internal error"); }
    inline ST operator + () const { UTL_ReportError(UTL_ERR_INTERNAL,"Internal error"); }
    inline ST operator - () const { UTL_ReportError(UTL_ERR_INTERNAL,"Internal error"); }

    // Binary Operators
    inline ST operator + (const utl_SVDataContainer & ot) const { return data + ot.data; }
    inline ST operator - (const utl_SVDataContainer & ot) const { UTL_ReportError(UTL_ERR_INTERNAL,"Internal error"); }
    inline ST operator * (const utl_SVDataContainer & ot) const { UTL_ReportError(UTL_ERR_INTERNAL,"Internal error"); }
    inline ST operator / (const utl_SVDataContainer & ot) const { UTL_ReportError(UTL_ERR_INTERNAL,"Internal error"); }
    inline ST operator | (const utl_SVDataContainer & ot) const { UTL_ReportError(UTL_ERR_INTERNAL,"Internal error"); }
    inline ST operator & (const utl_SVDataContainer & ot) const { UTL_ReportError(UTL_ERR_INTERNAL,"Internal error"); }

    inline utl_SVDataContainer & operator += (const utl_SVDataContainer & ot) { data += ot.data; return *this; }
    inline utl_SVDataContainer & operator -= (const utl_SVDataContainer & ot) { UTL_ReportError(UTL_ERR_INTERNAL,"Internal error"); }
    inline utl_SVDataContainer & operator *= (const utl_SVDataContainer & ot) { UTL_ReportError(UTL_ERR_INTERNAL,"Internal error"); }
    inline utl_SVDataContainer & operator /= (const utl_SVDataContainer & ot) { UTL_ReportError(UTL_ERR_INTERNAL,"Internal error"); }
    inline utl_SVDataContainer & operator |= (const utl_SVDataContainer & ot) { UTL_ReportError(UTL_ERR_INTERNAL,"Internal error"); }
    inline utl_SVDataContainer & operator &= (const utl_SVDataContainer & ot) { UTL_ReportError(UTL_ERR_INTERNAL,"Internal error"); }

    inline bool operator == (const utl_SVDataContainer & ot) const { return data == ot.data; }
    inline bool operator != (const utl_SVDataContainer & ot) const { return data != ot.data; }
    inline bool operator <  (const utl_SVDataContainer & ot) const { return data <  ot.data; }
    inline bool operator <= (const utl_SVDataContainer & ot) const { return data <= ot.data; }
    inline bool operator >  (const utl_SVDataContainer & ot) const { return data >  ot.data; }
    inline bool operator >= (const utl_SVDataContainer & ot) const { return data >= ot.data; }
private:
    ST data;
};

// Enum specialization

template<UTL::SV_CONFIG CFG>
class utl_SVDataContainer<UTL::SV_ENUM, CFG>
{
protected:
    typedef UTL_SV_VAR_TYPES<UTL::SV_ENUM> VARTYPE;
    typedef UTL_SV_DATA_TYPE<UTL::SV_ENUM,CFG> DATATYPE;
    typedef typename DATATYPE::data_type    ST;
    typedef typename VARTYPE::sv_ext_type_S SV;
public:
    utl_SVDataContainer() : data() {}
    utl_SVDataContainer(const ST & odata) : data(odata) {}
    utl_SVDataContainer(const SV & odata) : data(odata.GetIntVal()) {}
    utl_SVDataContainer(const utl_SVDataContainer & ot) : data(ot.data) {}
    inline const utl_SVDataContainer & operator= (const ST & odata) { data = odata; return *this; }
    inline const utl_SVDataContainer & operator= (const utl_SVDataContainer & ot) { data = ot.data; return *this; }
    inline operator ST & () { return data; }
    inline operator const ST & () const { return data; }
    inline ST & operator * () { return data; }
    inline const ST & operator * () const { return data; }
    inline ST * operator -> () { return &data; }
    inline const ST * operator -> () const { return &data; }

    // Accessors
    ST & Data() { return data; }
    const ST & Data() const { return data; }

    // Unary Operators
    inline ST operator ~ () const { return ~data; }
    inline ST operator + () const { return +data; }
    inline ST operator - () const { return -data; }

    // Binary Operators
    inline ST operator + (const utl_SVDataContainer & ot) const { return data + ot.data; }
    inline ST operator - (const utl_SVDataContainer & ot) const { return data - ot.data; }
    inline ST operator * (const utl_SVDataContainer & ot) const { return data * ot.data; }
    inline ST operator / (const utl_SVDataContainer & ot) const { return data / ot.data; }
    inline ST operator % (const utl_SVDataContainer & ot) const { return data % ot.data; }
    inline ST operator | (const utl_SVDataContainer & ot) const { return data | ot.data; }
    inline ST operator & (const utl_SVDataContainer & ot) const { return data & ot.data; }
    inline ST operator ^ (const utl_SVDataContainer & ot) const { return data ^ ot.data; }
    inline ST operator << (const utl_SVDataContainer & ot) const { return data << ot; }
    inline ST operator >> (const utl_SVDataContainer & ot) const { return data >> ot; }

    inline ST operator + (const ST & ot) const { return data + ot; }
    inline ST operator - (const ST & ot) const { return data - ot; }
    inline ST operator * (const ST & ot) const { return data * ot; }
    inline ST operator / (const ST & ot) const { return data / ot; }
    inline ST operator % (const ST & ot) const { return data % ot; }
    inline ST operator | (const ST & ot) const { return data | ot; }
    inline ST operator & (const ST & ot) const { return data & ot; }
    inline ST operator ^ (const ST & ot) const { return data ^ ot; }
    inline ST operator << (unsigned ot) const { return data << ot; }
    inline ST operator >> (unsigned ot) const { return data >> ot; }

    inline utl_SVDataContainer & operator += (const utl_SVDataContainer & ot) { data += ot.data; return *this; }
    inline utl_SVDataContainer & operator -= (const utl_SVDataContainer & ot) { data -= ot.data; return *this; }
    inline utl_SVDataContainer & operator *= (const utl_SVDataContainer & ot) { data *= ot.data; return *this; }
    inline utl_SVDataContainer & operator /= (const utl_SVDataContainer & ot) { data /= ot.data; return *this; }
    inline utl_SVDataContainer & operator %= (const utl_SVDataContainer & ot) { data %= ot.data; return *this; }
    inline utl_SVDataContainer & operator |= (const utl_SVDataContainer & ot) { data |= ot.data; return *this; }
    inline utl_SVDataContainer & operator &= (const utl_SVDataContainer & ot) { data &= ot.data; return *this; }
    inline utl_SVDataContainer & operator ^= (const utl_SVDataContainer & ot) { data ^= ot.data; return *this; }
    inline utl_SVDataContainer & operator <<= (const utl_SVDataContainer & ot) { data <<= ot; return *this; }
    inline utl_SVDataContainer & operator >>= (const utl_SVDataContainer & ot) { data >>= ot; return *this; }

    inline utl_SVDataContainer & operator += (const ST & ot) { data += ot; return *this; }
    inline utl_SVDataContainer & operator -= (const ST & ot) { data -= ot; return *this; }
    inline utl_SVDataContainer & operator *= (const ST & ot) { data *= ot; return *this; }
    inline utl_SVDataContainer & operator /= (const ST & ot) { data /= ot; return *this; }
    inline utl_SVDataContainer & operator %= (const ST & ot) { data %= ot; return *this; }
    inline utl_SVDataContainer & operator |= (const ST & ot) { data |= ot; return *this; }
    inline utl_SVDataContainer & operator &= (const ST & ot) { data &= ot; return *this; }
    inline utl_SVDataContainer & operator ^= (const ST & ot) { data ^= ot; return *this; }
    inline utl_SVDataContainer & operator <<= (unsigned ot) { data <<= ot; return *this; }
    inline utl_SVDataContainer & operator >>= (unsigned ot) { data >>= ot; return *this; }

    inline bool operator == (const utl_SVDataContainer & ot) const { return data == ot.data; }
    inline bool operator != (const utl_SVDataContainer & ot) const { return data != ot.data; }
    inline bool operator <  (const utl_SVDataContainer & ot) const { return data <  ot.data; }
    inline bool operator <= (const utl_SVDataContainer & ot) const { return data <= ot.data; }
    inline bool operator >  (const utl_SVDataContainer & ot) const { return data >  ot.data; }
    inline bool operator >= (const utl_SVDataContainer & ot) const { return data >= ot.data; }

    inline bool operator == (const ST & ot) const { return data == ot; }
    inline bool operator != (const ST & ot) const { return data != ot; }
    inline bool operator <  (const ST & ot) const { return data <  ot; }
    inline bool operator <= (const ST & ot) const { return data <= ot; }
    inline bool operator >  (const ST & ot) const { return data >  ot; }
    inline bool operator >= (const ST & ot) const { return data >= ot; }
private:
    ST data;
};

#endif
