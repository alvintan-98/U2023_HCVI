#ifndef VAR_ARRAYOF_SUPPORT_H
#define VAR_ARRAYOF_SUPPORT_H

#include <ArrSupport.h>
#include "include/user/UnisonGlobals.h"
#include "include/user/ObjectBase.h"
#include "include/templates/Utils.h"
#include <VarSupport.h>
#include "templates/VarCommon.h"

#include <cstring>

// ***************************************************************************** 
// utl_BasicArrayOf class - internal class for all ArrayOf variables.

template<class ST, UTL::SV_TYPE VT, UTL::SV_CONFIG CF> class utl_BasicArrayOf;

class utl_BasicArrayOfVar : public utl_BasicArrayOfVarBase
{
protected:
    typedef utl_BasicArrayOf<UTL::BasicVar, UTL::SV_TYPE_NONE,UTL::SV_CONFIG_NONE> BasicVarArrType;
public:
    utl_BasicArrayOfVar(UTL::SV_TYPE type, UTL::SV_CONFIG cfg)
    : utl_BasicArrayOfVarBase(type,cfg), Refs()
    {
    }
    virtual ~utl_BasicArrayOfVar()
    {
    }

    virtual void CopyTo(BasicVarArrType *) const = 0;

    // Reference methods:
    virtual bool AddRef(utl_BasicRef &ref) const
    {
        const_cast<utl_BasicArrayOfVar*>(this) -> Refs.push_back(&ref);
        const_cast<utl_BasicArrayOfVar*>(this) -> IncRefs();
        return true;
    }
    virtual bool DelRef(utl_BasicRef &ref) const
    {
        const_cast<utl_BasicArrayOfVar*>(this) -> Refs.remove(&ref);
        const_cast<utl_BasicArrayOfVar*>(this) -> DecRefs();
        return true;
    }
    void NotifyRefsOfChange()
    {
        if ( GetNumRefs() > 0 )
        {
            for ( std::list<utl_BasicRef *>::iterator it1 = Refs.begin(); it1 != Refs.end(); it1++ )
            {
                if ( *it1 != NULL )
                    (*it1) -> ParentChange();
            }
        }
    }
    void NotifyRefsOfDelete()
    {
        if ( GetNumRefs() > 0 )
        {
            for ( std::list<utl_BasicRef *>::iterator it1 = Refs.begin(); it1 != Refs.end(); it1++ )
            {
                if ( *it1 != NULL )
                    (*it1) -> ParentDelete();
            }
        }
    }
private:
    std::list<utl_BasicRef *> Refs;
};

template<class ST, UTL::SV_TYPE VT, UTL::SV_CONFIG CF>
class utl_BasicArrayOf : public utl_BasicArrayOfVar
{
public:
    // Typedefs
    typedef LTXC::ExtendedData<VT> EXTTYPE;
    typedef utl_BasicArrayOf INT;
public:
    utl_BasicArrayOf(int size = 0) : utl_BasicArrayOfVar(VT,CF), Arr()
    {
        if ( size > 0 )
            Arr.Resize(UTL::SV_CONTENT_LOSE, size);
    }
    template<class T>
    utl_BasicArrayOf(int size, const T &val) : utl_BasicArrayOfVar(VT,CF), Arr()
    {
        if ( size > 0 )
            Arr.Resize(UTL::SV_CONTENT_LOSE, size, 0, 0, val);
    }

    utl_BasicArrayOf(const utl_BasicArrayOf &ot) : utl_BasicArrayOfVar(VT,CF), Arr(), Ext(ot.Ext)
    {
        *this = ot;
    }
    virtual ~utl_BasicArrayOf()
    {
    }
    virtual const UTL::StringS GetText() const
    {
        std::stringstream strm;
        int len = Arr.GetSize();
        strm << "ArrayOf[" << len << "] = ";
        const ST *from, *to;
        if ( Arr.GetRangePointers(from, to) )
        {
            if ( len > 0 )
                strm << *from;
            if ( len > 1 )
            {
                strm << "...";
                strm << *(to-1);
            }
        }
        UTL::StringS temp = strm.str().c_str(); 
        return temp;
    }
    virtual void Print() const
    {
        std::cout << (const char *)GetText(); 
    }
    virtual void CopyContent(const utl_BasicVar &ot)                        
    {
        if ( (ot.GetType() == UTL::SV_ARRAY_OF) && (ot.GetConfig() == UTL::SV_CONFIG_NONE) )
            *this = *((utl_BasicArrayOf *)&ot);
    }
    virtual bool Compare(const utl_BasicVar &ot) const
    {
        if ( (ot.GetType() == UTL::SV_ARRAY_OF) && (ot.GetConfig() == UTL::SV_CONFIG_NONE) )
            return(*this == *((utl_BasicArrayOf *)&ot));
        return false;
    }
    bool GetInternalData(ST *&start, ST *&last)
    {
        return Arr.GetRangePointers(start, last);
    }
    bool GetInternalData(const ST *&start, const ST *&last) const
    {
        return Arr.GetRangePointers(start, last);
    }

    virtual utl_BasicArrayOfVar & operator=(const UTL::BasicVar & ot)
    {
        if ((VT == UTL::SV_TYPE_NONE && CF == UTL::SV_CONFIG_NONE) ||
            (VT == ot.GetType() && CF == ot.GetConfig()))
        {
            ST *from = NULL;
            ST *to = NULL;
            if ( Arr.GetRangePointers(from, to) )
            {
                while ( from != to )
                    *from++ = reinterpret_cast<const ST &>(ot);
            }
        }
        return *this;
    }

    // Special operators
    ST &operator [] (int index)
    {
        ST *val = Arr.GetValue(index);
        if ( val != NULL )
            return *val;
        utl_SVReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Attempt to index beyond array");
        static ST retval;
        retval = ST();
        return retval;
    }
    ST operator [] (int index) const
    {
        const ST *val = Arr.GetValue(index);
        if ( val != NULL )
            return *val;
        return ST();
    }

    virtual UTL::BasicVar GetVar(int index) const
    {
        const ST *val = Arr.GetValue(index);
        if ( val != NULL )
            return *val;
        return UTL::UTL_VOID;
    }

    // Copy to an ArrayOfBasicVar
    virtual void CopyTo(BasicVarArrType * optr) const
    {
        int size = GetSize();
        if(optr)
        {
            optr->Resize(size,UTL::SV_CONTENT_LOSE);
            const ST *from = NULL, *to = NULL;
            UTL::BasicVar *ofrom = NULL, *oto = NULL;
            if ( Arr.GetRangePointers(from, to) && optr->Arr.GetRangePointers(ofrom,oto) )
            {
                while ( from != to && ofrom != oto )
                    *ofrom++ = *from++;
            }
        }
    }

    // Conditional operators
    template<class T>
    bool operator == (const T &val) const
    {
        const ST *from, *to;
        if ( Arr.GetRangePointers(from, to) )
        {
            while ( from != to )
                if ( (*from++ == val) == false )
                    return false;
        }
        return true;
    }
    bool operator == (const utl_BasicArrayOf &ot) const
    {
        if ( Arr.SameSize(ot.Arr) )
        {
            const ST *from1, *from2, *to1, *to2;
            if ( Arr.GetRangePointers(from1, to1) && ot.Arr.GetRangePointers(from2, to2) )
            {
                while ( from1 != to1 )
                    if ( (*from1++ == *from2++) == false )
                        return false;
            }
            return true;
        }
        return false;
    }
    template<class T>
    bool operator != (const T &val) const
    {
        const ST *from, *to;
        if ( Arr.GetRangePointers(from, to) )
        {
            while ( from != to )
                if ( (*from++ != val) == false )
                    return false;
        }
        return true;
    }
    bool operator != (const utl_BasicArrayOf &ot) const
    {
        if ( Arr.SameSize(ot.Arr) )
        {
            const ST *from1, *from2, *to1, *to2;
            if ( Arr.GetRangePointers(from1, to1) && ot.Arr.GetRangePointers(from2, to2) )
            {
                while ( from1 != to1 )
                    if ( (*from1++ != *from2++) == false )
                        return false;
            }
            return true;
        }
        return false;
    }

    // Assignment operators
    template<class T>
    utl_BasicArrayOf &operator = (const T &val)
    {
        SetVoid(false);
        ST *from = NULL;
        ST *to = NULL;
        if ( Arr.GetRangePointers(from, to) )
        {
            while ( from != to )
                *from++ = val;
        }
        return *this;
    }
    utl_BasicArrayOf &operator = (const utl_BasicArrayOf &ot)
    {
        typedef CommonUtils<VT,CF> COMMON;
        SetVoid(ot.IsVoid());
        Arr.DeepCopy(ot.Arr);
        SetExt(Ext);
        ST *start, *end;
        const ST *ostart, *oend;
        if ( Arr.GetRangePointers(start, end) && ot.Arr.GetRangePointers(ostart, oend) )
        {
            for(; start != end; ++start, ++ostart)
            {
                BOOST_AUTO(ptr,COMMON::GetPtr(*start));
                BOOST_AUTO(optr,COMMON::GetPtr(*ostart));
                if (ptr && optr)
                    ptr->SetExt(optr->GetExt());
            }
        }
        return *this;
    }
    // Services
    void SetArray(utl_BasicArr<ST,VT> &arr)
    {
        Arr = arr;
    }
    utl_BasicArr<ST,VT> &GetArray()
    {
        return Arr;
    }
    const utl_BasicArr<ST,VT> &GetArray() const
    {
        return Arr;
    }
    void GetSlice(utl_BasicArrayOf &ot, int start, int end)
    {
        Arr = ot.Arr.GetSlice(start, end);
    }
    void CopySlice(const utl_BasicArrayOf &ot, int start, int end)
    {
        Arr.DeepCopy(ot.Arr.GetSlice(start, end));
        SetExt(ot.Ext);
    }
    utl_BasicArrayOf *Slice(int start, int end) const
    {
        utl_BasicArrayOf *ret = ObtainObj(start - end + 1);
        ret->Arr = Arr.GetSlice(start, end);
        ret->SetExt(Ext);
        return ret;
    }
    int GetSize() const
    {
        return Arr.GetSize();
    }
    void Resize(int size, UTL::SV_CONTENT content)
    {
        Arr.Resize(content, size);
    }
    template<class T>
    void Resize(int size, const T &init, UTL::SV_CONTENT content)
    {
        Arr.Resize(content, size, 0, 0, init);
    }
    void Resize(const std::type_info & type, int size, UTL::SV_CONTENT content)
    {
        Resize(size, content);
        SetEnumType(&type);
    }
    template<class T>
    void Resize(const std::type_info & type, int size, const T &init, UTL::SV_CONTENT content)
    {
        Resize(size, init, content);
        SetEnumType(&type);
    }
    void SetOffset(int offset)
    {
        return Arr.SetDimOff(UTL_DIM_TYPE_1D,offset);
    }
    int GetOffset() const
    {
        return Arr.GetDimOff(UTL_DIM_TYPE_1D);
    }
    // data iterator over specified range and step
    template<class T>
    bool AnyEqual(const T &val) const
    {
        const ST *from, *to;
        if ( Arr.GetRangePointers(from, to) )
        {
            while ( from != to )
                if ( *from++ == val )
                    return true;
        }
        return false;
    }
    bool AnyEqual(const utl_BasicArrayOf &ot) const
    {
        if ( Arr.SameSize(ot.Arr) )
        {
            const ST *from1, *from2, *to1, *to2;
            if ( Arr.GetRangePointers(from1, to1) && ot.Arr.GetRangePointers(from2, to2) )
            {
                while ( from1 != to1 )
                    if ( *from1++ == *from2++ )
                        return true;
            }
        }
        return false;
    }
    template<class T>
    const UTL::BoolS1D Equal(const T &val) const
    {
        UTL::BoolS1D temp(Arr.GetSize());
        utl_BasicRIter<ST,VT> it1;
        Arr.SetupIter(it1);
        UTL::RWBoolS1DIter bi1 = temp.Begin();
        for ( it1.Begin(); !it1.End(); ++it1, ++bi1)
            *(bi1) = ((*it1) == val) ? true : false;
        return temp;
    }
    template<class T>
    const UTL::BoolS1D NotEqual(const T &val) const
    {
        UTL::BoolS1D temp(Arr.GetSize());
        utl_BasicRIter<ST,VT> it1;
        Arr.SetupIter(it1);
        UTL::RWBoolS1DIter bi1 = temp.Begin();
        for ( it1.Begin(); !it1.End(); ++it1, ++bi1)
            *(bi1) = ((*it1) != val) ? true : false;
        return temp;
    }
    const UTL::BoolS1D Equal(const utl_BasicArrayOf &ot) const
    {
        if ( Arr.SameSize(ot.Arr) )
        {
            UTL::BoolS1D temp(Arr.GetSize());
            UTL::RWBoolS1DIter bi1 = temp.Begin();
            utl_BasicRIter<ST,VT> it1;
            Arr.SetupIter(it1);
            utl_BasicRIter<ST,VT> it2;
            ot.Arr.SetupIter(it2);
            for ( it1.Begin(), it2.Begin(); !it1.End(); ++it1, ++it2, ++bi1 )
                (*bi1) = ((*it1) == (*it2));
            return temp;
        }
        return UTL::UTL_VOID;
    }
    const UTL::BoolS1D NotEqual(const utl_BasicArrayOf &ot) const
    {
        if ( Arr.SameSize(ot.Arr) )
        {
            UTL::BoolS1D temp(Arr.GetSize());
            UTL::RWBoolS1DIter bi1 = temp.Begin();
            utl_BasicRIter<ST,VT> it1;
            Arr.SetupIter(it1);
            utl_BasicRIter<ST,VT> it2;
            ot.Arr.SetupIter(it2);
            for ( it1.Begin(), it2.Begin(); !it1.End(); ++it1, ++it2, ++bi1 )
                (*bi1) = ((*it1) != (*it2));
            return temp;
        }
        return UTL::UTL_VOID;
    }

    void SetupIter(utl_BasicRIter<ST,VT> &iter) const
    {
        Arr.SetupIter(iter);
    }
    void SetupIter(utl_BasicRWIter<ST,VT> &iter) const
    {
        Arr.SetupIter(iter);
    }
    static utl_BasicArrayOf *ObtainObj(int size)
    {
        INT * ret = new utl_BasicArrayOf(size);
        return ret;
    }
    template<class T>
    static utl_BasicArrayOf *ObtainObj(int size, const T &v1)
    {
        INT * ret = new utl_BasicArrayOf(size, v1);
        return ret;
    }
    static utl_BasicArrayOf *ObtainObj(const utl_BasicArrayOf &ot)
    {
        INT * ret = new utl_BasicArrayOf(ot);
        return ret;
    }
    virtual void Reclaim()                                                  
    {
        Arr.Disconnect();
        Ext.Clear();
        delete this;
    }
    bool SafeCopy(const utl_BasicArrayOf &ot)
    {
        SetVoid(ot.IsVoid());
        if ( Arr.SameSize(ot.Arr) )
        {
            ST *from1, *to1;
            const ST *from2, *to2;
            if ( Arr.GetRangePointers(from1, to1) && ot.Arr.GetRangePointers(from2, to2) )
            {
                while ( from1 != to1 )
                    *from1++ = *from2++;
                return true;
            }
        }
        return false;
    }
    UTL::hdr_handle GetHandle()
    {
        return utl_BasicVar::GetHandle(UTL::SV_ARRAY_OF,UTL::SV_CONFIG_NONE);
    }
    UTL::hdr_handle SmartCopy(utl_BasicArrayOf *&ptr)
    {
        ptr = ObtainObj(*this);
        ptr->SetExt(Ext);
        DecCopys();
        return ptr -> GetHandle();
    }
    virtual UTL::BasicVar *GetSlaveVar(UTL::SITE site)
    {
        return NULL;
    }
    virtual const UTL::BasicVar *GetSlaveVar(UTL::SITE site) const
    {
        return NULL;
    }
    virtual UTL::hdr_handle ForceCopy(utl_BasicVar *&ptr)
    {
        return SmartCopy((utl_BasicArrayOf *&)ptr);
    }

    // Enum Interface
    const std::type_info *GetEnumType() const;
    UTL::StringS GetEnumName() const;
    //        UTL::StringS GetEnumName() const;
    void SetEnumType(const std::type_info * type)
    {
        Ext.SetType(type);
        SetExt(Ext);
    }

    // Struct Interface
    //        const SVStructInfo *GetStructInfo() const;
    //        void SetStructInfo(const SVStructInfo *);
    //        UTL::StringS GetStructName() const;
    //        void SetStruct(const void *);
    //        void SetStruct(const SVStructInfo *, const void *);
    //        void SetStruct(const BasicStruct &);

    // General interface (Should be used only in other utl_Basic templates, any functionality
    // used elsewhere should make a specific API above.)
    EXTTYPE &GetExt()
    {
        return Ext;
    }
    const EXTTYPE &GetExt() const
    {
        return Ext;
    }
    void SetExt(const EXTTYPE &ot)
    {
        typedef Common<VT,CF> COMMON;
        if (!EXTTYPE::HasExt)
            return;

        Ext = ot;

        // Only set the enum ext info for the std::type_info
        // FloatS should retain their individual ext info
        if (VT != UTL::SV_ENUM)
            return;

        ST *from, *to;
        if ( Arr.GetRangePointers(from, to) )
        {
            while ( from != to )
            {
                BOOST_AUTO(optr,COMMON::GetPtr(*from++));
                if (optr)
                    optr->SetExt(Ext);
            }
        }
    }
private:
    utl_BasicArr<ST,VT> Arr;
private:
    // Ext changes size and must be at the end of the class to prevent problems when
    // casting between other types (such as utl_ArrayOfBasicVar)
    EXTTYPE Ext;

    template<class, UTL::SV_TYPE, UTL::SV_CONFIG> friend class utl_BasicArrayOf;
};


typedef utl_BasicArrayOf<UTL::BasicVar, UTL::SV_TYPE_NONE, UTL::SV_CONFIG_NONE> utl_ArrayOfBasicVar;

typedef utl_BasicArrayOf<UTL::IntS, UTL::SV_INT, UTL::SV_SCALAR_S> utl_ArrayOfIntS;
typedef utl_BasicArrayOf<UTL::IntM, UTL::SV_INT, UTL::SV_SCALAR_M> utl_ArrayOfIntM;
typedef utl_BasicArrayOf<UTL::IntS1D, UTL::SV_INT, UTL::SV_ARRAY_S1D> utl_ArrayOfIntS1D;
typedef utl_BasicArrayOf<UTL::IntM1D, UTL::SV_INT, UTL::SV_ARRAY_M1D> utl_ArrayOfIntM1D;
typedef utl_BasicArrayOf<UTL::IntS2D, UTL::SV_INT, UTL::SV_ARRAY_S2D> utl_ArrayOfIntS2D;
typedef utl_BasicArrayOf<UTL::IntM2D, UTL::SV_INT, UTL::SV_ARRAY_M2D> utl_ArrayOfIntM2D;
typedef utl_BasicArrayOf<UTL::IntSL, UTL::SV_INT, UTL::SV_LIST_S> utl_ArrayOfIntSL;
typedef utl_BasicArrayOf<UTL::IntML, UTL::SV_INT, UTL::SV_LIST_M> utl_ArrayOfIntML;

typedef utl_BasicArrayOf<UTL::UnsignedS, UTL::SV_UINT, UTL::SV_SCALAR_S> utl_ArrayOfUnsignedS;
typedef utl_BasicArrayOf<UTL::UnsignedM, UTL::SV_UINT, UTL::SV_SCALAR_M> utl_ArrayOfUnsignedM;
typedef utl_BasicArrayOf<UTL::UnsignedS1D, UTL::SV_UINT, UTL::SV_ARRAY_S1D> utl_ArrayOfUnsignedS1D;
typedef utl_BasicArrayOf<UTL::UnsignedM1D, UTL::SV_UINT, UTL::SV_ARRAY_M1D> utl_ArrayOfUnsignedM1D;
typedef utl_BasicArrayOf<UTL::UnsignedS2D, UTL::SV_UINT, UTL::SV_ARRAY_S2D> utl_ArrayOfUnsignedS2D;
typedef utl_BasicArrayOf<UTL::UnsignedM2D, UTL::SV_UINT, UTL::SV_ARRAY_M2D> utl_ArrayOfUnsignedM2D;
typedef utl_BasicArrayOf<UTL::UnsignedSL, UTL::SV_UINT, UTL::SV_LIST_S> utl_ArrayOfUnsignedSL;
typedef utl_BasicArrayOf<UTL::UnsignedML, UTL::SV_UINT, UTL::SV_LIST_M> utl_ArrayOfUnsignedML;

typedef utl_BasicArrayOf<UTL::FloatS, UTL::SV_FLOAT, UTL::SV_SCALAR_S> utl_ArrayOfFloatS;
typedef utl_BasicArrayOf<UTL::FloatM, UTL::SV_FLOAT, UTL::SV_SCALAR_M> utl_ArrayOfFloatM;
typedef utl_BasicArrayOf<UTL::FloatS1D, UTL::SV_FLOAT, UTL::SV_ARRAY_S1D> utl_ArrayOfFloatS1D;
typedef utl_BasicArrayOf<UTL::FloatM1D, UTL::SV_FLOAT, UTL::SV_ARRAY_M1D> utl_ArrayOfFloatM1D;
typedef utl_BasicArrayOf<UTL::FloatS2D, UTL::SV_FLOAT, UTL::SV_ARRAY_S2D> utl_ArrayOfFloatS2D;
typedef utl_BasicArrayOf<UTL::FloatM2D, UTL::SV_FLOAT, UTL::SV_ARRAY_M2D> utl_ArrayOfFloatM2D;
typedef utl_BasicArrayOf<UTL::FloatSL, UTL::SV_FLOAT, UTL::SV_LIST_S> utl_ArrayOfFloatSL;
typedef utl_BasicArrayOf<UTL::FloatML, UTL::SV_FLOAT, UTL::SV_LIST_M> utl_ArrayOfFloatML;

typedef utl_BasicArrayOf<UTL::BoolS, UTL::SV_BOOL, UTL::SV_SCALAR_S> utl_ArrayOfBoolS;
typedef utl_BasicArrayOf<UTL::BoolM, UTL::SV_BOOL, UTL::SV_SCALAR_M> utl_ArrayOfBoolM;
typedef utl_BasicArrayOf<UTL::BoolS1D, UTL::SV_BOOL, UTL::SV_ARRAY_S1D> utl_ArrayOfBoolS1D;
typedef utl_BasicArrayOf<UTL::BoolM1D, UTL::SV_BOOL, UTL::SV_ARRAY_M1D> utl_ArrayOfBoolM1D;
typedef utl_BasicArrayOf<UTL::BoolS2D, UTL::SV_BOOL, UTL::SV_ARRAY_S2D> utl_ArrayOfBoolS2D;
typedef utl_BasicArrayOf<UTL::BoolM2D, UTL::SV_BOOL, UTL::SV_ARRAY_M2D> utl_ArrayOfBoolM2D;

typedef utl_BasicArrayOf<UTL::StringS, UTL::SV_STRING, UTL::SV_SCALAR_S> utl_ArrayOfStringS;
typedef utl_BasicArrayOf<UTL::StringM, UTL::SV_STRING, UTL::SV_SCALAR_M> utl_ArrayOfStringM;
typedef utl_BasicArrayOf<UTL::StringS1D, UTL::SV_STRING, UTL::SV_ARRAY_S1D> utl_ArrayOfStringS1D;
typedef utl_BasicArrayOf<UTL::StringM1D, UTL::SV_STRING, UTL::SV_ARRAY_M1D> utl_ArrayOfStringM1D;
typedef utl_BasicArrayOf<UTL::StringS2D, UTL::SV_STRING, UTL::SV_ARRAY_S2D> utl_ArrayOfStringS2D;
typedef utl_BasicArrayOf<UTL::StringM2D, UTL::SV_STRING, UTL::SV_ARRAY_M2D> utl_ArrayOfStringM2D;
typedef utl_BasicArrayOf<UTL::StringSL, UTL::SV_STRING, UTL::SV_LIST_S> utl_ArrayOfStringSL;
typedef utl_BasicArrayOf<UTL::StringML, UTL::SV_STRING, UTL::SV_LIST_M> utl_ArrayOfStringML;

typedef utl_BasicArrayOf<UTL::ObjectS, UTL::SV_OBJECT, UTL::SV_SCALAR_S> utl_ArrayOfObjectS;
typedef utl_BasicArrayOf<UTL::ObjectM, UTL::SV_OBJECT, UTL::SV_SCALAR_M> utl_ArrayOfObjectM;
typedef utl_BasicArrayOf<UTL::ObjectS1D, UTL::SV_OBJECT, UTL::SV_ARRAY_S1D> utl_ArrayOfObjectS1D;
typedef utl_BasicArrayOf<UTL::ObjectM1D, UTL::SV_OBJECT, UTL::SV_ARRAY_M1D> utl_ArrayOfObjectM1D;
typedef utl_BasicArrayOf<UTL::ObjectS2D, UTL::SV_OBJECT, UTL::SV_ARRAY_S2D> utl_ArrayOfObjectS2D;
typedef utl_BasicArrayOf<UTL::ObjectM2D, UTL::SV_OBJECT, UTL::SV_ARRAY_M2D> utl_ArrayOfObjectM2D;
typedef utl_BasicArrayOf<UTL::ObjectSL, UTL::SV_OBJECT, UTL::SV_LIST_S> utl_ArrayOfObjectSL;
typedef utl_BasicArrayOf<UTL::ObjectML, UTL::SV_OBJECT, UTL::SV_LIST_M> utl_ArrayOfObjectML;

typedef utl_BasicArrayOf<UTL::BasicEnumS, UTL::SV_ENUM, UTL::SV_SCALAR_S> utl_ArrayOfEnumS;
typedef utl_BasicArrayOf<UTL::BasicEnumM, UTL::SV_ENUM, UTL::SV_SCALAR_M> utl_ArrayOfEnumM;
typedef utl_BasicArrayOf<UTL::BasicEnumS1D, UTL::SV_ENUM, UTL::SV_ARRAY_S1D> utl_ArrayOfEnumS1D;
typedef utl_BasicArrayOf<UTL::BasicEnumM1D, UTL::SV_ENUM, UTL::SV_ARRAY_M1D> utl_ArrayOfEnumM1D;
typedef utl_BasicArrayOf<UTL::BasicEnumS2D, UTL::SV_ENUM, UTL::SV_ARRAY_S2D> utl_ArrayOfEnumS2D;
typedef utl_BasicArrayOf<UTL::BasicEnumM2D, UTL::SV_ENUM, UTL::SV_ARRAY_M2D> utl_ArrayOfEnumM2D;
typedef utl_BasicArrayOf<UTL::BasicEnumSL, UTL::SV_ENUM, UTL::SV_LIST_S> utl_ArrayOfEnumSL;
typedef utl_BasicArrayOf<UTL::BasicEnumML, UTL::SV_ENUM, UTL::SV_LIST_M> utl_ArrayOfEnumML;

typedef utl_BasicArrayOf<UTL::PinM, UTL::SV_PIN, UTL::SV_SCALAR_M> utl_ArrayOfPinM;
typedef utl_BasicArrayOf<UTL::PinML, UTL::SV_PIN, UTL::SV_LIST_M> utl_ArrayOfPinML;


template<> inline
utl_ArrayOfBasicVar &utl_ArrayOfBasicVar::operator = (const utl_ArrayOfBasicVar &ot)
{
    SetVoid(ot.IsVoid());
    Arr.DeepCopy(ot.Arr);
    return *this;
}
template<> inline
utl_ArrayOfPinM &utl_ArrayOfPinM::operator = (const utl_ArrayOfPinM &ot)
{
    SetVoid(ot.IsVoid());
    Arr.DeepCopy(ot.Arr);
    return *this;
}
template<> inline
utl_ArrayOfPinML &utl_ArrayOfPinML::operator = (const utl_ArrayOfPinML &ot)
{
    SetVoid(ot.IsVoid());
    Arr.DeepCopy(ot.Arr);
    return *this;
}

template<> inline void utl_ArrayOfBasicVar::SetExt(const utl_ArrayOfBasicVar::EXTTYPE &)
{
}
template<> inline void utl_ArrayOfPinM::SetExt(const utl_ArrayOfPinM::EXTTYPE &)
{
}
template<> inline void utl_ArrayOfPinML::SetExt(const utl_ArrayOfPinML::EXTTYPE &)
{
}

template<> inline const std::type_info *   utl_ArrayOfEnumS::GetEnumType() const
{
    return Ext.GetType();
}
template<> inline const std::type_info *   utl_ArrayOfEnumM::GetEnumType() const
{
    return Ext.GetType();
}
template<> inline const std::type_info * utl_ArrayOfEnumS1D::GetEnumType() const
{
    return Ext.GetType();
}
template<> inline const std::type_info * utl_ArrayOfEnumM1D::GetEnumType() const
{
    return Ext.GetType();
}
template<> inline const std::type_info * utl_ArrayOfEnumS2D::GetEnumType() const
{
    return Ext.GetType();
}
template<> inline const std::type_info * utl_ArrayOfEnumM2D::GetEnumType() const
{
    return Ext.GetType();
}
template<> inline const std::type_info *  utl_ArrayOfEnumSL::GetEnumType() const
{
    return Ext.GetType();
}
template<> inline const std::type_info *  utl_ArrayOfEnumML::GetEnumType() const
{
    return Ext.GetType();
}

template<> inline UTL::StringS   utl_ArrayOfEnumS::GetEnumName() const
{
    return Ext.GetName().c_str();
}
template<> inline UTL::StringS   utl_ArrayOfEnumM::GetEnumName() const
{
    return Ext.GetName().c_str();
}
template<> inline UTL::StringS utl_ArrayOfEnumS1D::GetEnumName() const
{
    return Ext.GetName().c_str();
}
template<> inline UTL::StringS utl_ArrayOfEnumM1D::GetEnumName() const
{
    return Ext.GetName().c_str();
}
template<> inline UTL::StringS utl_ArrayOfEnumS2D::GetEnumName() const
{
    return Ext.GetName().c_str();
}
template<> inline UTL::StringS utl_ArrayOfEnumM2D::GetEnumName() const
{
    return Ext.GetName().c_str();
}
template<> inline UTL::StringS  utl_ArrayOfEnumSL::GetEnumName() const
{
    return Ext.GetName().c_str();
}
template<> inline UTL::StringS  utl_ArrayOfEnumML::GetEnumName() const
{
    return Ext.GetName().c_str();
}

template<class ST, UTL::SV_TYPE VT, UTL::SV_CONFIG CF> inline
const std::type_info * utl_BasicArrayOf<ST,VT,CF>::GetEnumType() const
{
    return NULL;
}

template<class ST, UTL::SV_TYPE VT, UTL::SV_CONFIG CF> inline
UTL::StringS utl_BasicArrayOf<ST,VT,CF>::GetEnumName() const
{
    return UTL::UTL_VOID;
}

#endif
