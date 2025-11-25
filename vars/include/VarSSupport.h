#pragma once
// ****************************** Unison ***************************************
// VarSSupport.h
// Internal "S" structured variable definitions
// ****************************** Unison ***************************************

#include <VarSupport.h>
#include "templates/VarCommonMultisite.h"
#include "VarDataSupport.h"

// ***************************************************************************** 
// utl_BasicS class. Template for most scalar versions of the structured variables.
// ST is the scalar type, VT is the variable type, and SV is the representative 
// external variable. Note: Default for the last argument is in VarSupport.h

template<UTL::SV_TYPE VT> 
class utl_BasicS : public utl_BasicVar {
    public:
        // Config
        static const UTL::SV_TYPE TYPE = VT;
        static const UTL::SV_CONFIG CFG = UTL::SV_SCALAR_S;
    private:
        // Typedefs
        typedef sv_traits::types<TYPE,CFG> traits;
        typedef typename traits::data_type ST;
        typedef typename traits::external_type CV;
        typedef typename traits::external_type SV;

        typedef utl_SVDataContainer<VT,CFG>     DT;

        typedef LTXC::ExtendedData<VT> EXTTYPE;
        typedef utl_BasicS INT;

        friend class utl_BasicM<VT>;
    public:
        utl_BasicS() : utl_BasicVar(VT, UTL::SV_SCALAR_S), TotalViewHack(false)            { }
        utl_BasicS(ST v1) : utl_BasicVar(VT, UTL::SV_SCALAR_S), Val(v1), TotalViewHack(false)              { }
        utl_BasicS(const utl_BasicS &ot) : utl_BasicVar(VT, UTL::SV_SCALAR_S), Val(ot.Val), TotalViewHack(false), Ext(ot.Ext) { }
        virtual ~utl_BasicS()                                                   { }
        virtual const UTL::StringS GetText() const
        { 
            std::stringstream strm;
            Print(strm);
            UTL::StringS temp = strm.str().c_str(); 
            return temp;
        }
        virtual void Print(std::ostream & st = std::cout) const                           { st << Val; }
        virtual void CopyContent(const utl_BasicVar &ot)                        
        { 
            if ((ot.GetType() == VT) && (ot.GetConfig() == UTL::SV_SCALAR_S))
                *this = *((utl_BasicS *)&ot);
        }
        virtual bool Compare(const utl_BasicVar &ot) const
        { 
            if ((ot.GetType() == VT) && (ot.GetConfig() == UTL::SV_SCALAR_S))
                return (*this == *((utl_BasicS *)&ot));
            return false;
        }
        virtual bool AddRef(utl_BasicRef &) const                               { return false; }
        virtual bool DelRef(utl_BasicRef &) const                               { return false; }
        bool GetInternalData(ST *&start, ST *&last)
        {
            start = last = &Val;
            return true;
        }
        bool GetInternalData(const ST *&start, const ST *&last) const
        {
            start = last = &Val;
            return true;
        }
        ST & GetValueReference()                { return Val; }
        const ST & GetValueReference() const    { return Val; }
        DT GetValue() const                      { return Val; }

                                                // Unary operators
        utl_BasicS &operator ++ (int)                             { Val++; return *this; }
        utl_BasicS &operator ++ ()                                { ++Val; return *this; }
        utl_BasicS &operator -- (int)                             { Val--; return *this; }
        utl_BasicS &operator -- ()                                { --Val; return *this; }
        void operator ! ()                                        { Val = !Val; }
        void operator ~ ()                                        { Val = ~Val; }
        void operator - ()                                        { Val = -Val; }
        void operator + ()                                        { Val = +Val; }
                                                // Arithmitic operators
        const SV operator + (ST v1) const                                       { SV tp(Val + v1); return tp; }
        const SV operator + (const utl_BasicS &ot) const          { SV tp(Val + ot.Val); return tp; }
        const SV operator - (ST v1) const                                       { SV tp(Val - v1); return tp; }
        const SV operator - (const utl_BasicS &ot) const          { SV tp(Val - ot.Val); return tp; }
        const SV operator * (ST v1) const                                       { SV tp(Val * v1); return tp; }
        const SV operator * (const utl_BasicS &ot) const          { SV tp(Val * ot.Val); return tp; }
        const SV operator / (ST v1) const                                       { SV tp(Val / v1); return tp; }
        const SV operator / (const utl_BasicS &ot) const          { SV tp(Val / ot.Val); return tp; }
        const SV operator % (ST v1) const                                       { SV tp(Val % v1); return tp; }
        const SV operator % (const utl_BasicS &ot) const          { SV tp(Val % ot.Val); return tp; }
                                                // Bitwise operators
        const SV operator << (unsigned int v1) const                            { SV tp(Val << v1); return tp; }
        const SV operator << (const utl_BasicS &ot) const         { SV tp(Val << ot.Val); return tp; }
        const SV operator >> (unsigned int v1) const                            { SV tp(Val >> v1); return tp; }
        const SV operator >> (const utl_BasicS &ot) const         { SV tp(Val >> ot.Val); return tp; }
        const SV operator & (ST v1) const                                       { SV tp(Val & v1); return tp; }
        const SV operator & (const utl_BasicS &ot) const          { SV tp(Val & ot.Val); return tp; }
        const SV operator | (ST v1) const                                       { SV tp(Val | v1); return tp; }
        const SV operator | (const utl_BasicS &ot) const          { SV tp(Val | ot.Val); return tp; }
        const SV operator ^ (ST v1) const                                       { SV tp(Val ^ v1); return tp; }
        const SV operator ^ (const utl_BasicS &ot) const          { SV tp(Val ^ ot.Val); return tp; }
                                                // Conditional operators
        bool operator == (ST v1) const                                          { return (Val == v1); }
        bool operator == (const utl_BasicS &ot) const             { return (Val == ot.Val); }
        bool operator != (ST v1) const                                          { return (Val != v1); }
        bool operator != (const utl_BasicS &ot) const             { return (Val != ot.Val); }
        bool operator < (ST v1) const                                           { return (Val < v1); }
        bool operator < (const utl_BasicS &ot) const              { return (Val < ot.Val); }
        bool operator <= (ST v1) const                                          { return (Val <= v1); }
        bool operator <= (const utl_BasicS &ot) const             { return (Val <= ot.Val); }
        bool operator > (ST v1) const                                           { return (Val > v1); }
        bool operator > (const utl_BasicS &ot) const              { return (Val > ot.Val); }
        bool operator >= (ST v1) const                                          { return (Val >= v1); }
        bool operator >= (const utl_BasicS &ot) const             { return (Val >= ot.Val); }
                                                // Assignment operators
        utl_BasicS &operator = (ST v1)                                { SetVoid(false); Val = v1; return *this; }
        utl_BasicS &operator = (const utl_BasicS &ot)   { SetVoid(ot.IsVoid()); Val = ot.Val; Ext = ot.Ext; return *this; }
        utl_BasicS &operator += (ST v1)                               { Val += v1; return *this; }
        utl_BasicS &operator += (const utl_BasicS &ot)  { Val += ot.Val; return *this; }
        utl_BasicS &operator -= (ST v1)                               { Val -= v1; return *this; }
        utl_BasicS &operator -= (const utl_BasicS &ot)  { Val -= ot.Val; return *this; }
        utl_BasicS &operator *= (ST v1)                               { Val *= v1; return *this; }
        utl_BasicS &operator *= (const utl_BasicS &ot)  { Val *= ot.Val; return *this; }
        utl_BasicS &operator /= (ST v1)                               { Val /= v1; return *this; }
        utl_BasicS &operator /= (const utl_BasicS &ot)  { Val /= ot.Val; return *this; }
        utl_BasicS &operator %= (ST v1)                               { Val %= v1; return *this; }
        utl_BasicS &operator %= (const utl_BasicS &ot)  { Val %= ot.Val; return *this; }
        utl_BasicS &operator <<= (unsigned int v1)                    { Val <<= v1; return *this; }
        utl_BasicS &operator <<= (const utl_BasicS &ot) { Val <<= ot.Val; return *this; }
        utl_BasicS &operator >>= (unsigned int v1)                    { Val >>= v1; return *this; }
        utl_BasicS &operator >>= (const utl_BasicS &ot) { Val >>= ot.Val; return *this; }
        utl_BasicS &operator &= (ST v1)                               { Val &= v1; return *this; }
        utl_BasicS &operator &= (const utl_BasicS &ot)  { Val &= ot.Val; return *this; }
        utl_BasicS &operator |= (ST v1)                               { Val |= v1; return *this; }
        utl_BasicS &operator |= (const utl_BasicS &ot)  { Val |= ot.Val; return *this; }
        utl_BasicS &operator ^= (ST v1)                               { Val ^= v1; return *this; }
        utl_BasicS &operator ^= (const utl_BasicS &ot)  { Val ^= ot.Val; return *this; }
                                                // Casting operators
        operator ST () const                                                    { return Val; }
                                                // Services
        const SV RotateLeft(int bits, unsigned wordsize) const
        {
            if (bits < wordsize)
                bits = (bits % wordsize);
            int mask = (1 << wordsize) - 1;
            int64_t b1 = (Val & mask) | (int64_t(Val & mask) << wordsize);
            b1 <<= bits;
            ST ret = (ST)((b1 >> wordsize) & mask) | (Val & ~mask);
            SV tp(ret);
            return tp;  
        }
        const SV RotateRight(int bits, unsigned wordsize) const
        {
            if (bits < wordsize)
                bits = (bits % wordsize);
            int mask = (1 << wordsize) - 1;
            int64_t b1 = (Val & mask) | (int64_t(Val & mask) << wordsize);
            b1 >>= bits;
            ST ret = (ST)(b1 & mask) | (Val & ~mask);
            SV tp(ret);
            return tp;  
        }

        static utl_BasicS *ObtainObj()
        {
            INT * ret = new utl_BasicS();
            return ret;
        }
        static utl_BasicS *ObtainObj(ST v1)
        {
            INT * ret = new utl_BasicS(v1);
            return ret;
        }
        static utl_BasicS *ObtainObj(const utl_BasicS &ot)
        {
            INT * ret = new utl_BasicS(ot);
            return ret;
        }
        virtual void Cleanup()                                                      { Ext.Clear(); }
        virtual void Reclaim()                                                  
        { 
            Cleanup();
            delete this;
        }
        UTL::hdr_handle SmartCopy(utl_BasicS *&ptr, const CV & ot) {
            utl_SVHdr ohd = utl_BackDoor(ot).GetHdr();
            ptr = ObtainObj(*this);
            DecCopys();
            utl_SVHdr hd(ptr->GetType(), ptr->GetConfig(), ptr);
            hd.RD.IsSlave = ohd.RD.IsSlave;
            return hd.HD;
        }
        virtual UTL::BasicVar *GetSlaveVar(UTL::SITE site)
        {
            return NULL;
        }
        virtual const UTL::BasicVar *GetSlaveVar(UTL::SITE site) const
        {
            return NULL;
        }
        virtual UTL::hdr_handle ForceCopy(utl_BasicVar *&ptr) {
            return SmartCopy((utl_BasicS *&)ptr, UTL::UTL_VOID);
        }

        bool SafeCopy(const utl_BasicS & ot)
        {
            *this = ot;
            return true;
        }

        // Enum Interface
        const std::type_info *GetEnumType() const;
        UTL::StringS GetEnumName() const;
        void SetEnumType(const std::type_info *);
        void SetEnumData(LTXC::SVEnumMap::data_ptr_type const &);

        // String Interface
        const UTL::IntS Length() const;
        utl_BasicS &Insert(int, const char *);
        utl_BasicS &Erase(int, int);
        utl_BasicS &Erase();
        utl_BasicS &Replace(int, int, const char *);
        const UTL::IntS Find(const char *, int) const;
        const UTL::IntS RFind(const char *, int) const;
        const UTL::StringS Substring(int, int) const;
        void Reserve(size_t);

        // Float Interface
        void SetUnitsIfUndefined(const UTL::StringS &);
        void SetUnits(const UTL::StringS &);
        const UTL::StringS GetUnits() const;
        void SetUnitRange(double);
        double GetUnitRange() const;
        char GetRangeChar() const;
        void SetPrecision(int);
        int GetPrecision() const;
        void SetUnits(const std::string & str)
        {
            Ext.SetUnits(str);
        }

        // General interface (Should be used only in other utl_Basic templates, any functionality
        // used elsewhere should make a specific API above.)
        EXTTYPE &GetExt() { return Ext; }
        const EXTTYPE &GetExt() const { return Ext; }
        void SetExt(const EXTTYPE &ot)
        {
            if (!EXTTYPE::HasExt)
                return;

            Ext = ot;
        }

        // Single Value interface
        bool IsSingleValue() const { return true; }
        UTL::SV_CONFIG GetDataConfig() const { return UTL::SV_SCALAR_S; }
        ST & GetSingleValue() { return Val; }
        ST GetSingleValue() const { return Val; }

        bool IsVoidValue() const
        {
            return false;
        }
        // Used by common/TVView.cpp for a StringS hack
        bool TotalViewHack;

    private:
        ST Val;                                 // single value

        bool iGetPointers(ST *&p1, ST *&p2) { p1 = p2 = &Val; ++p2; return true; }
        bool iGetPointers(const ST *&p1, const ST *&p2) const { p1 = p2 = &Val; ++p2; return true; }

    private:
        // Ext changes size and must be at the end of the class to prevent problems when
        // casting between other types (such as utl_ArrayOfBasicVar)
        EXTTYPE Ext;
};

// ***************************************************************************** 

typedef utl_BasicS<UTL::SV_INT> utl_IntS;
typedef utl_BasicS<UTL::SV_UINT> utl_UnsignedS;
typedef utl_BasicS<UTL::SV_BOOL> utl_BoolS;
typedef utl_BasicS<UTL::SV_STRING> utl_StringS;
typedef utl_BasicS<UTL::SV_FLOAT> utl_FloatS;
typedef utl_BasicS<UTL::SV_ENUM> utl_EnumS;
typedef utl_BasicS<UTL::SV_OBJECT> utl_ObjectS;

// ***************************************************************************** 
// Specializations for utl_EnumS

template<> void utl_EnumS::Print(std::ostream &) const;
template<> const UTL::StringS utl_EnumS::GetText() const;

// Specializations below allow for explicitally instantiating utl_EnumS in EnumS.cpp
template<> inline void utl_EnumS::operator ~ () {}
template<> inline void utl_EnumS::operator - () {}
template<> inline void utl_EnumS::operator + () {}
                                        // Arithmitic operators
template<> inline const UTL::BasicEnumS utl_EnumS::operator + (int) const                 { return UTL::UTL_VOID; }
template<> inline const UTL::BasicEnumS utl_EnumS::operator + (const utl_EnumS &) const   { return UTL::UTL_VOID; }
template<> inline const UTL::BasicEnumS utl_EnumS::operator - (int) const                 { return UTL::UTL_VOID; }
template<> inline const UTL::BasicEnumS utl_EnumS::operator - (const utl_EnumS &) const   { return UTL::UTL_VOID; }
template<> inline const UTL::BasicEnumS utl_EnumS::operator * (int) const                 { return UTL::UTL_VOID; }
template<> inline const UTL::BasicEnumS utl_EnumS::operator * (const utl_EnumS &) const   { return UTL::UTL_VOID; }
template<> inline const UTL::BasicEnumS utl_EnumS::operator / (int) const                 { return UTL::UTL_VOID; }
template<> inline const UTL::BasicEnumS utl_EnumS::operator / (const utl_EnumS &) const   { return UTL::UTL_VOID; }
template<> inline const UTL::BasicEnumS utl_EnumS::operator % (int) const                 { return UTL::UTL_VOID; }
template<> inline const UTL::BasicEnumS utl_EnumS::operator % (const utl_EnumS &) const   { return UTL::UTL_VOID; }
                                        // Bitwise operators
template<> inline const UTL::BasicEnumS utl_EnumS::operator << (unsigned int) const       { return UTL::UTL_VOID; }
template<> inline const UTL::BasicEnumS utl_EnumS::operator << (const utl_EnumS &) const  { return UTL::UTL_VOID; }
template<> inline const UTL::BasicEnumS utl_EnumS::operator >> (unsigned int) const       { return UTL::UTL_VOID; }
template<> inline const UTL::BasicEnumS utl_EnumS::operator >> (const utl_EnumS &) const  { return UTL::UTL_VOID; }
template<> inline const UTL::BasicEnumS utl_EnumS::operator & (int) const                 { return UTL::UTL_VOID; }
template<> inline const UTL::BasicEnumS utl_EnumS::operator & (const utl_EnumS &) const   { return UTL::UTL_VOID; }
template<> inline const UTL::BasicEnumS utl_EnumS::operator | (int) const                 { return UTL::UTL_VOID; }
template<> inline const UTL::BasicEnumS utl_EnumS::operator | (const utl_EnumS &) const   { return UTL::UTL_VOID; }
template<> inline const UTL::BasicEnumS utl_EnumS::operator ^ (int) const                 { return UTL::UTL_VOID; }
template<> inline const UTL::BasicEnumS utl_EnumS::operator ^ (const utl_EnumS &) const   { return UTL::UTL_VOID; }
template<> inline const UTL::BasicEnumS utl_EnumS::RotateLeft(int /*bits*/, unsigned /*wordsize*/) const     { return UTL::UTL_VOID; }
template<> inline const UTL::BasicEnumS utl_EnumS::RotateRight(int /*bits*/, unsigned /*wordsize*/) const    { return UTL::UTL_VOID; }

// ***************************************************************************** 
// Specializations for utl_StringS
template<> const UTL::StringS utl_StringS::operator + (std::string v1) const;
template<> const UTL::StringS utl_StringS::operator + (const utl_StringS &ot) const;

// ***************************************************************************** 
// Helper for utl_StringS
inline const char *SStr(const char *str) { return (str != NULL) ? str : ""; }
 
// ***************************************************************************** 
// Specializations for utl_FloatS
template<> void utl_FloatS::Print(std::ostream &) const;

// Enum specializations
template<> inline const std::type_info *utl_EnumS::GetEnumType() const { return Ext.GetType(); }
template<> inline void utl_EnumS::SetEnumType(const std::type_info *type) { Ext.SetType(type); }
template<> inline void utl_EnumS::SetEnumData(LTXC::SVEnumMap::data_ptr_type const & data) { Ext.SetData(data); }
template<> inline UTL::StringS utl_EnumS::GetEnumName() const { return Ext.GetName().c_str(); }

template<UTL::SV_TYPE VT> inline const std::type_info *utl_BasicS<VT>::GetEnumType() const { return NULL; }
template<UTL::SV_TYPE VT> inline UTL::StringS utl_BasicS<VT>::GetEnumName() const { return UTL::UTL_VOID; }

template<> inline bool utl_BasicS<UTL::SV_INT>::IsVoidValue() const { return operator==((int)UTL::UTL_VOID_VALUE); }
template<> inline bool utl_BasicS<UTL::SV_UINT>::IsVoidValue() const { return operator==((unsigned)UTL::UTL_VOID_VALUE); }
template<> inline bool utl_BasicS<UTL::SV_FLOAT>::IsVoidValue() const { return operator==((double)UTL::UTL_VOID_VALUE); }

