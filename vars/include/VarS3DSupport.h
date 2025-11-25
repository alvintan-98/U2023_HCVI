#pragma once
// ****************************** Unison ***************************************
// VarS3DSupport.h
// Internal "S3D" structured variable definitions
// ****************************** Unison ***************************************

#include <VarSupport.h>
#include "VarS3DSupport.h"
#include "templates/Traits.h"
#include "templates/ExtendedData.h"
#include "VarArrayOfSupport.h"
#include "InSmartCopyContext.h"
#include "Backdoor.h"

// ***************************************************************************** 
// utl_BasicS3D class. Note: Default for the last argument is in VarSupport.h

template<UTL::SV_TYPE VT> 
class utl_BasicS3D : public utl_BasicVar {
    public:
        // Config
        static const UTL::SV_TYPE TYPE = VT;
        static const UTL::SV_CONFIG CFG = UTL::SV_ARRAY_S3D;
    private:
        // Typedefs
        typedef sv_traits::types<TYPE,CFG> traits;
        typedef typename traits::data_type ST;
        typedef typename traits::external_type CV;
        typedef typename sv_traits::types<TYPE,UTL::SV_SCALAR_S>::external_type SV;

        typedef LTXC::ExtendedData<VT> EXTTYPE;
        typedef utl_BasicS3D INT;
    public:
        utl_BasicS3D(int dim3 = 0, int dim2 = 0, int dim1 = 0) : utl_BasicVar(VT, UTL::SV_ARRAY_S3D), Parent(NULL), IsRef(false), Arr(this), Refs(), SingleValue(false), DataConfig(UTL::SV_ARRAY_S3D)
        {
            if ((dim1 > 0) && (dim2 > 0) && (dim3 > 0))
                Arr.Resize(UTL::SV_CONTENT_LOSE, dim1, dim2, dim3, ST());
        }
        utl_BasicS3D(int dim3, int dim2, int dim1, const ST &val) : utl_BasicVar(VT, UTL::SV_ARRAY_S3D), Parent(NULL), IsRef(false), Arr(this), Refs(), SingleValue(false), DataConfig(UTL::SV_ARRAY_S3D)
        {
            if ((dim1 > 0) && (dim2 > 0) && (dim3 > 0)) {
                SetSingleValueST(val);
                Arr.Resize(UTL::SV_CONTENT_LOSE, dim1, dim2, dim3, val);
            }
        }
        utl_BasicS3D(const utl_BasicS3D &ot) : utl_BasicVar(VT, UTL::SV_ARRAY_S3D), Parent(NULL), IsRef(false), Arr(this), Refs(), Ext(ot.Ext), SingleValue(false), DataConfig(UTL::SV_ARRAY_S3D)
        {
            SetSingleValueOT(ot);
            Arr.DeepCopy(ot.Arr);
        }
        utl_BasicS3D(const utl_BasicS3D &ot, UTL::SV_CONTENT content) : utl_BasicVar(VT, UTL::SV_ARRAY_S3D), Parent(NULL), IsRef(false), Arr(this), Refs(), Ext(ot.Ext), SingleValue(false), DataConfig(UTL::SV_ARRAY_S3D)
        {
            SetSingleValueOT(ot);
            if (content == UTL::SV_CONTENT_KEEP)
                Arr.DeepCopy(ot.Arr);
        }
        template<class T>
        utl_BasicS3D(size_t dim3, size_t dim2, size_t dim1, const T * arr) : utl_BasicVar(VT, UTL::SV_ARRAY_S3D), Parent(NULL), IsRef(false), Arr(this), Refs(), SingleValue(false), DataConfig(UTL::SV_ARRAY_S3D)
        {
            Arr.FullCopy(arr, dim1, dim2, dim3);
        }
        virtual ~utl_BasicS3D()
        { 
        }
        inline virtual const UTL::StringS GetText() const
        {
            std::stringstream strm;
            Print(strm);
            UTL::StringS temp = strm.str().c_str(); 
            return temp;
        }
        inline virtual void Print(std::ostream & strm = std::cout) const
        {
            iPrint(strm);
        }
        inline virtual void CopyContent(const utl_BasicVar &ot)                        
        { 
            if ((ot.GetType() == VT) && (ot.GetConfig() == UTL::SV_ARRAY_S3D))
                *this = *((utl_BasicS3D *)&ot);
        }
        inline virtual bool Compare(const utl_BasicVar &ot) const
        { 
            if ((ot.GetType() == VT) && (ot.GetConfig() == UTL::SV_ARRAY_S3D))
                return (*this == *((utl_BasicS3D *)&ot));
            return false;
        }
        inline virtual bool AddRef(utl_BasicRef &ref) const
        {
            ((utl_BasicS3D *) this) -> Refs.push_back(&ref);
            ((utl_BasicS3D *) this) -> IncRefs();
            return true;
        }
        inline virtual bool DelRef(utl_BasicRef &ref) const
        {
            ((utl_BasicS3D *) this) -> Refs.remove(&ref);
            ((utl_BasicS3D *) this) -> DecRefs();
            return true;
        }
        inline virtual int GetDimension(int dim) const // dim 0 is number of dimensions, dim 1 - 3 are dimension sizes
        {
            return (dim == 0) ? 2 : Arr.GetSize(dim - 1);
        }
        inline bool GetInternalData(ST *&start, ST *&last)
        {
            UnsetSingleValue();
            return Arr.GetRangePointers(start, last);
        }
        inline bool GetInternalData(const ST *&start, const ST *&last) const
        {
            return Arr.GetRangePointers(start, last);
        }
                                                // Special operators
        inline bool SetArrayIndex(utl_BasicArr<ST,VT> &arr1, int index)
        {
            UnsetSingleValue();
            return Arr.SetArrayIndex(arr1, index);
        }
                                                // Special operators
        inline bool SetArrayIndex(utl_BasicArr<ST,VT> &arr1, int index) const
        {
            return Arr.SetArrayIndex(arr1, index);
        }

        // Unary operators
        template <class Func>
        utl_BasicS3D& Unary(Func&& func)
        {
            if (SingleValue == true)
                func(SingleValueData);

            ST *from, *to;
            if (Arr.GetRangePointers(from, to))
            {
                std::for_each(from, to, func);
            }
            return *this;
        }

        utl_BasicS3D& operator++(int)
        {
            return Unary([](ST& v) { v++; });
        }
        utl_BasicS3D& operator++()
        {
            return Unary([](ST& v) { v++; });
        }
        utl_BasicS3D& operator--(int)
        {
            return Unary([](ST& v) { v--; });
        }
        utl_BasicS3D& operator--()
        {
            return Unary([](ST& v) { v--; });
        }
        void operator~()
        {
            Unary([](ST& v) { v = ~v; });
        }
        void operator-()
        {
            Unary([](ST& v) { v = -v; });
        }
        void operator+()
        {
            Unary([](ST& v) { v = +v; });
        }
        void operator!()
        {
            Unary([](ST& v) { v = !v; });
        }
        // Conditional operators
        // Scalar
        template <class Func>
        bool Conditional(Func&& func) const
        {
            if (SingleValue == true)
                return func(SingleValueData);

            const ST *from, *to;
            if (Arr.GetRangePointers(from, to))
            {
                return std::all_of(from, to, func);
            }
            return true;
        }
        bool operator==(const ST& val) const
        {
            return Conditional([&](ST const& ot) { return ot == val; });
        }
        bool operator!=(const ST& val) const
        {
            return Conditional([&](ST const& ot) { return ot != val; });
        }
        bool operator<(const ST& val) const
        {
            return Conditional([&](ST const& ot) { return ot < val; });
        }
        bool operator<=(const ST& val) const
        {
            return Conditional([&](ST const& ot) { return ot <= val; });
        }
        bool operator>(const ST& val) const
        {
            return Conditional([&](ST const& ot) { return ot > val; });
        }
        bool operator>=(const ST& val) const
        {
            return Conditional([&](ST const& ot) { return ot >= val; });
        }

        // Array
        template <class Func>
        bool Conditional(utl_BasicS3D const& ot, Func&& func) const
        {
            if (this == &ot)
                return true;
            if (Arr.SameSize(ot.Arr))
            {
                if (SingleValue && ot.SingleValue)
                    return func(SingleValueData, ot.SingleValueData);

                const ST *from1, *from2, *to1, *to2;
                if (Arr.GetRangePointers(from1, to1) && ot.Arr.GetRangePointers(from2, to2))
                {
                    if (from1 == from2 && to1 == to2)
                        return true;
                    return std::equal(from1, to1, from2, func);
                }
                return true;
            }
            return false;
        }
        bool operator==(const utl_BasicS3D& ot) const
        {
            return Conditional(ot, [](ST const& lh, ST const& rh) { return lh == rh; });
        }
        bool operator!=(const utl_BasicS3D& ot) const
        {
            return Conditional(ot, [](ST const& lh, ST const& rh) { return lh != rh; });
        }
        bool operator<(const utl_BasicS3D& ot) const
        {
            return Conditional(ot, [](ST const& lh, ST const& rh) { return lh < rh; });
        }
        bool operator<=(const utl_BasicS3D& ot) const
        {
            return Conditional(ot, [](ST const& lh, ST const& rh) { return lh <= rh; });
        }
        bool operator>(const utl_BasicS3D& ot) const
        {
            return Conditional(ot, [](ST const& lh, ST const& rh) { return lh > rh; });
        }
        bool operator>=(const utl_BasicS3D& ot) const
        {
            return Conditional(ot, [](ST const& lh, ST const& rh) { return lh >= rh; });
        }

        // Assignment operators
        utl_BasicS3D& operator=(const ST& val)
        {
            SetSingleValueST(val);
            ST *from, *to;
            if (Arr.GetRangePointers(from, to))
            {
                std::fill(from, to, val);
            }
            else if (!InSmartCopyContext::InSmartCopy())
            {
                utl_SVReportError(UTL_ERR_INVALID_OBJECT, "Attempt to assign to array with no size");
            }
            return *this;
        }
        utl_BasicS3D &operator = (const utl_BasicS3D &ot)
        {
            SetSingleValueOT(ot);
            SetVoid(ot.IsVoid());
            Arr.DeepCopy(ot.Arr);
            Ext = ot.Ext;
            return *this;
        }

        // Scalar
        template <class Func>
        utl_BasicS3D& Assignment(Func&& func)
        {
            if (SingleValue == true)
                func(SingleValueData);
            ST *from, *to;
            if (Arr.GetRangePointers(from, to))
            {
                std::for_each(from, to, func);
            }
            else if (!InSmartCopyContext::InSmartCopy())
            {
                utl_SVReportError(UTL_ERR_INVALID_OBJECT, "Attempt to assign to array with no size");
            }
            return *this;
        }

        utl_BasicS3D& operator+=(const ST& val)
        {
            return Assignment([&](ST& ot) { ot += val; });
        }
        utl_BasicS3D& operator-=(const ST& val)
        {
            return Assignment([&](ST& ot) { ot -= val; });
        }
        utl_BasicS3D& operator*=(const ST& val)
        {
            return Assignment([&](ST& ot) { ot *= val; });
        }
        utl_BasicS3D& operator/=(const ST& val)
        {
            return Assignment([&](ST& ot) { ot /= val; });
        }
        utl_BasicS3D& operator%=(const ST& val)
        {
            return Assignment([&](ST& ot) { ot %= val; });
        }
        utl_BasicS3D& operator<<=(unsigned val)
        {
            return Assignment([&](ST& ot) { ot <<= val; });
        }
        utl_BasicS3D& operator>>=(unsigned val)
        {
            return Assignment([&](ST& ot) { ot >>= val; });
        }
        utl_BasicS3D& operator&=(const ST& val)
        {
            return Assignment([&](ST& ot) { ot &= val; });
        }
        utl_BasicS3D& operator|=(const ST& val)
        {
            return Assignment([&](ST& ot) { ot |= val; });
        }
        utl_BasicS3D& operator^=(const ST& val)
        {
            return Assignment([&](ST& ot) { ot ^= val; });
        }

        // Array
        template <class Func>
        utl_BasicS3D& Assignment(utl_BasicS3D const& ot, Func&& func)
        {
            if (SingleValue == true)
            {
                if (ot.SingleValue == false)
                    UnsetSingleValue();
                else
                    SingleValueData = func(SingleValueData, ot.SingleValueData);
            }
            if (Arr.SameSize(ot.Arr))
            {
                ST *      from1, *to1;
                const ST *from2, *to2;
                if (Arr.GetRangePointers(from1, to1) && ot.Arr.GetRangePointers(from2, to2))
                {
                    std::transform(from1, to1, from2, from1, func);
                }
                else if (!InSmartCopyContext::InSmartCopy())
                {
                    utl_SVReportError(UTL_ERR_INVALID_OBJECT, "Attempt to assign to array with no size");
                }
                return *this;
            }
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "Attempt to operate on arrays of different sizes");
            return *this;
        }

        utl_BasicS3D& operator+=(const utl_BasicS3D& ot)
        {
            return Assignment(ot, [](ST const& lh, ST const& rh) { return lh + rh; });
        }
        utl_BasicS3D& operator-=(const utl_BasicS3D& ot)
        {
            return Assignment(ot, [](ST const& lh, ST const& rh) { return lh - rh; });
        }
        utl_BasicS3D& operator*=(const utl_BasicS3D& ot)
        {
            return Assignment(ot, [](ST const& lh, ST const& rh) { return lh * rh; });
        }
        utl_BasicS3D& operator/=(const utl_BasicS3D& ot)
        {
            return Assignment(ot, [](ST const& lh, ST const& rh) { return lh / rh; });
        }
        utl_BasicS3D& operator%=(const utl_BasicS3D& ot)
        {
            return Assignment(ot, [](ST const& lh, ST const& rh) { return lh % rh; });
        }
        utl_BasicS3D& operator<<=(const utl_BasicS3D& ot)
        {
            return Assignment(ot, [](ST const& lh, ST const& rh) { return lh << rh; });
        }
        utl_BasicS3D& operator>>=(const utl_BasicS3D& ot)
        {
            return Assignment(ot, [](ST const& lh, ST const& rh) { return lh >> rh; });
        }
        utl_BasicS3D& operator&=(const utl_BasicS3D& ot)
        {
            return Assignment(ot, [](ST const& lh, ST const& rh) { return lh & rh; });
        }
        utl_BasicS3D& operator|=(const utl_BasicS3D& ot)
        {
            return Assignment(ot, [](ST const& lh, ST const& rh) { return lh | rh; });
        }
        utl_BasicS3D& operator^=(const utl_BasicS3D& ot)
        {
            return Assignment(ot, [](ST const& lh, ST const& rh) { return lh ^ rh; });
        }


        template <class Func>
        bool AnyCompare(Func&& func) const
        {
            const ST *from, *to;
            if (Arr.GetRangePointers(from, to))
            {
                return std::any_of(from, to, func);
            }
            return false;
        }

        bool AnyEqual(const ST& val) const
        {
            return AnyCompare([&](ST const& ot) { return ot == val; });
        }
        bool AnyLess(const ST& val) const
        {
            return AnyCompare([&](ST const& ot) { return ot < val; });
        }
        bool AnyLessOrEqual(const ST& val) const
        {
            return AnyCompare([&](ST const& ot) { return ot <= val; });
        }
        bool AnyGreater(const ST& val) const
        {
            return AnyCompare([&](ST const& ot) { return ot > val; });
        }
        bool AnyGreaterOrEqual(const ST& val) const
        {
            return AnyCompare([&](ST const& ot) { return ot >= val; });
        }

        template <class Func>
        bool AnyCompare(utl_BasicS3D const& ot, Func&& func) const
        {
            if (Arr.SameSize(ot.Arr))
            {
                const ST *from1, *from2, *to1, *to2;
                if (Arr.GetRangePointers(from1, to1) && ot.Arr.GetRangePointers(from2, to2))
                {
                    // Negate the comparison and return value to short circuit on first found match
                    // Couldn't locate an STL algorithm that does the same as std::any_of for two ranges
                    return !std::equal(from1, to1, from2, [&](ST const& lh, ST const& rh) { return !func(lh, rh); });
                }
            }
            return false;
        }

        bool AnyEqual(const utl_BasicS3D& ot) const
        {
            return AnyCompare(ot, [](ST const& lh, ST const& rh) { return lh == rh; });
        }
        bool AnyLess(const utl_BasicS3D& ot) const
        {
            return AnyCompare(ot, [](ST const& lh, ST const& rh) { return lh < rh; });
        }
        bool AnyLessOrEqual(const utl_BasicS3D& ot) const
        {
            return AnyCompare(ot, [](ST const& lh, ST const& rh) { return lh <= rh; });
        }
        bool AnyGreater(const utl_BasicS3D& ot) const
        {
            return AnyCompare(ot, [](ST const& lh, ST const& rh) { return lh > rh; });
        }
        bool AnyGreaterOrEqual(const utl_BasicS3D& ot) const
        {
            return AnyCompare(ot, [](ST const& lh, ST const& rh) { return lh >= rh; });
        }

        template <class Func>
        UTL::BoolS3D Compare(Func&& func) const
        {
            UTL::BoolS3D temp(Arr.GetSize(UTL_DIM_TYPE_3D), Arr.GetSize(UTL_DIM_TYPE_2D), Arr.GetSize(UTL_DIM_TYPE_1D));
            utl_BackDoor                     bd(temp);
            utl_BasicS3D<UTL::SV_BOOL>* ptrb = (utl_BasicS3D<UTL::SV_BOOL>*)bd.GetPtr(UTL::SV_BOOL, CFG);
            if (ptrb != NULL)
            {
                const ST *from1, *to1;
                bool *    fromb, *tob;
                if (Arr.GetRangePointers(from1, to1) && (ptrb->GetArray().GetRangePointers(fromb, tob)))
                {
                    std::transform(from1, to1, fromb, func);
                }
            }
            return temp;
        }
        UTL::BoolS3D Equal(const ST& val) const
        {
            return Compare([&](ST const& ot) { return ot == val; });
        }
        UTL::BoolS3D NotEqual(const ST& val) const
        {
            return Compare([&](ST const& ot) { return ot != val; });
        }
        UTL::BoolS3D Less(const ST& val) const
        {
            return Compare([&](ST const& ot) { return ot < val; });
        }
        UTL::BoolS3D LessOrEqual(const ST& val) const
        {
            return Compare([&](ST const& ot) { return ot <= val; });
        }
        UTL::BoolS3D Greater(const ST& val) const
        {
            return Compare([&](ST const& ot) { return ot > val; });
        }
        UTL::BoolS3D GreaterOrEqual(const ST& val) const
        {
            return Compare([&](ST const& ot) { return ot >= val; });
        }

        template <class Func>
        UTL::BoolS3D Compare(utl_BasicS3D const& ot, Func&& func) const
        {
            UTL::BoolS3D temp(UTL::UTL_VOID);
            if (Arr.SameSize(ot.Arr))
            {
                temp = UTL::BoolS3D(Arr.GetSize(UTL_DIM_TYPE_3D), Arr.GetSize(UTL_DIM_TYPE_2D), Arr.GetSize(UTL_DIM_TYPE_1D));
                utl_BackDoor                     bd(temp);
                utl_BasicS3D<UTL::SV_BOOL>* ptrb = (utl_BasicS3D<UTL::SV_BOOL>*)bd.GetPtr(UTL::SV_BOOL, CFG);
                if (ptrb != NULL)
                {
                    const ST *from1, *from2, *to1, *to2;
                    bool *    fromb, *tob;
                    if (Arr.GetRangePointers(from1, to1) && ot.Arr.GetRangePointers(from2, to2) && (ptrb->GetArray().GetRangePointers(fromb, tob)))
                    {
                        std::transform(from1, to1, from2, fromb, func);
                    }
                }
            }
            return temp;
        }
        UTL::BoolS3D Equal(const utl_BasicS3D& val) const
        {
            return Compare(val, [](ST const& lh, ST const& rh) { return lh == rh; });
        }
        UTL::BoolS3D NotEqual(const utl_BasicS3D& val) const
        {
            return Compare(val, [](ST const& lh, ST const& rh) { return lh != rh; });
        }
        UTL::BoolS3D Less(const utl_BasicS3D& val) const
        {
            return Compare(val, [](ST const& lh, ST const& rh) { return lh < rh; });
        }
        UTL::BoolS3D LessOrEqual(const utl_BasicS3D& val) const
        {
            return Compare(val, [](ST const& lh, ST const& rh) { return lh <= rh; });
        }
        UTL::BoolS3D Greater(const utl_BasicS3D& val) const
        {
            return Compare(val, [](ST const& lh, ST const& rh) { return lh > rh; });
        }
        UTL::BoolS3D GreaterOrEqual(const utl_BasicS3D& val) const
        {
            return Compare(val, [](ST const& lh, ST const& rh) { return lh >= rh; });
        }

                                                // Services
        inline void SetArray(utl_BasicArr<ST,VT> &arr)
        {
            UnsetSingleValue();
            Arr = arr;
        }
        inline const utl_BasicArr<ST,VT> &GetArray() const
        {
            return Arr;
        }
        inline utl_BasicArr<ST,VT> &GetArray() 
        {
            UnsetSingleValue();
            return Arr;
        }
        inline void GetSlice(utl_BasicS3D &ot, int start, int end)
        {
            ot.UnsetSingleValue();
            UnsetSingleValue();
            Arr = ot.Arr.GetSlice(start, end);
            SetParent(&ot);
        }
        inline void CopySlice(const utl_BasicS3D &ot, int start, int end)
        {
            UnsetSingleValue();
            Arr.DeepCopy(ot.Arr.GetSlice(start, end));
        }
        inline bool CopySubArray(utl_BasicArr<ST,VT> &arr1, int index) const
        {
            utl_BasicArr<ST,VT> temp;
            if (Arr.SetArrayIndex(temp, index)) {
                arr1.DeepCopy(temp);
                return true;
            }
            return false;
        }
        /*
        utl_BasicS3D *Slice(int start, int end) const
        {
            utl_BasicS3D *ret = ObtainObj(start - end + 1);
            ret->Arr = Arr.GetSlice(start, end);
            return ret;
        }*/
        inline bool SafeCopy(const utl_BasicS3D &ot)
        {
            SetVoid(ot.IsVoid());
            if (Arr.SameSize(ot.Arr)) {
                SetSingleValueOT(ot);
                if (Arr.GetSize() == 0)
                    return true;
                ST *from1, *to1;
                const ST *from2, *to2;
                if (Arr.GetRangePointers(from1, to1) && ot.Arr.GetRangePointers(from2, to2)) {
                    if (from1 >= from2 && from1 < to2)
                        std::copy_backward(from2,to2,to1);
                    else
                        std::copy(from2,to2,from1);
                    return true;
                }
            }
            return false;
        }
        inline int GetSize(int dim) const
        {
            if (dim == 0)
                return Arr.GetSize();
            return Arr.GetSize(dim - 1);
        }
        inline void Resize(int dim3, int dim2, int dim1, UTL::SV_CONTENT content)
        {
            UnsetSingleValue();
            SetVoid(false);
            Arr.Resize(content, dim1, dim2, dim3);
        }
        inline void Resize(int dim3, int dim2, int dim1, const ST &init, UTL::SV_CONTENT content)
        {
            if (content == UTL::SV_CONTENT_KEEP && IsSingleValue())
            {
                if (GetSingleValue() != init)
                    UnsetSingleValue();
            }
            else if (content == UTL::SV_CONTENT_LOSE) {
                if (dim1 && dim2 && dim3)
                    SetSingleValueST(init);
                else
                    UnsetSingleValue();
            }
            else if (content == UTL::SV_CONTENT_LOSE_NO_INIT)
                UnsetSingleValue();

            SetVoid(false);
            if (content == UTL::SV_CONTENT_LOSE_NO_INIT)
                Arr.Resize(content, dim1, dim2, dim3);
            else
                Arr.Resize(content, dim1, dim2, dim3, init);
        }
        inline void Resize(int dim3, int dim2, int dim1, const UTL::BasicEnumS &init, UTL::SV_CONTENT content)
        {
            Resize(dim3,dim2,dim1,init.GetIntVal(),content);
        }
        template<class T>
        inline void Resize(size_t dim1, size_t dim2, size_t dim3, const T * arr)
        {
            UnsetSingleValue();
            SetVoid(false);
            Arr.FullCopy(arr, dim3, dim2, dim1);
        }
        inline void ResizeDim(int dim, int size, UTL::SV_CONTENT content)
        {
            UnsetSingleValue();
            switch(dim) {
                case 1:
                    Arr.Resize(content, size, -1, -1);
                    break;
                case 2:
                    Arr.Resize(content, -1, size, -1);
                    break;
                case 3:
                    Arr.Resize(content, -1, -1, size);
                    break;
                default:
                    utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "Invalid dimension number passed ResizeDimension");
            }
        }
        inline void ResizeDim(int dim, int size, const ST &init, UTL::SV_CONTENT content)
        {
            UnsetSingleValue();
            switch(dim) {
                case 1:
                    Arr.Resize(content, size, -1, -1, init);
                    break;
                case 2:
                    Arr.Resize(content, -1, size, -1, init);
                    break;
                case 3:
                    Arr.Resize(content, -1, -1, size, init);
                    break;
                default:
                    utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "Invalid dimension number passed ResizeDimension");
            }
        }

        inline void SetupIter(utl_BasicDimRIter<ST,VT> &iter) const
        {
            Arr.SetupIter(iter);
        }
        inline void SetupIter(utl_BasicDimRWIter<ST,VT> &iter) const
        {
            Arr.SetupIter(iter);
        }
        inline static utl_BasicS3D *ObtainObj()
        {
            return ObtainObj(0,0,0);
        }
        inline static utl_BasicS3D *ObtainObj(int dim3, int dim2, int dim1)
        {
            INT * ret = new utl_BasicS3D(dim3, dim2, dim1);
            return ret;
        }
        inline static utl_BasicS3D *ObtainObj(int dim3, int dim2, int dim1, const ST &v1)
        {
            INT * ret = new utl_BasicS3D(dim3, dim2, dim1, v1);
            return ret;
        }
        inline static utl_BasicS3D *ObtainObj(int dim3, int dim2, int dim1, const UTL::BasicEnumS & ot)
        {
            return ObtainObj(dim3, dim2, dim1, ot.GetIntVal());
        }
        inline static utl_BasicS3D *ObtainObj(const utl_BasicS3D &ot)
        {
            INT * ret = new utl_BasicS3D(ot);
            return ret;
        }
        inline static utl_BasicS3D *ObtainObj(const utl_BasicS3D &ot, UTL::SV_CONTENT content)
        {
            INT * ret = new utl_BasicS3D(ot, content);
            return ret;
        }
        template<class T>
        inline static utl_BasicS3D *ObtainObj(size_t dim3, size_t dim2, size_t dim1, const T * arr)
        {
            INT * ret = new utl_BasicS3D(dim3, dim2, dim1, arr);
            return ret;
        }
        inline virtual void Cleanup()
        {
            UnsetSingleValue();
            Ext.Clear();
        }
        inline virtual void Reclaim()                                                  
        { 
            Arr.Disconnect();
            Arr.Resize(UTL::SV_CONTENT_LOSE,0,0);
            SetParent(NULL);
            Cleanup();
            NotifyRefsOfDelete();
            delete this;
        }
        inline UTL::hdr_handle SmartCopy(utl_BasicS3D *&ptr, const CV & ot) {
            InSmartCopyContext smartCopyContext;
            utl_SVHdr ohd = utl_BackDoor(ot).GetHdr();
            ptr = ObtainObj(*this);
            DecCopys();
            utl_SVHdr hd(ptr->GetType(), ptr->GetConfig(), ptr);
            hd.RD.IsSlave = ohd.RD.IsSlave;
            return hd.HD;
        }
        inline UTL::hdr_handle SmartCopy(utl_BasicS3D *&ptr, const CV & ot, UTL::SV_CONTENT content) {
            InSmartCopyContext smartCopyContext;
            utl_SVHdr ohd = utl_BackDoor(ot).GetHdr();
            ptr = ObtainObj(*this, content);
            DecCopys();
            utl_SVHdr hd(ptr->GetType(), ptr->GetConfig(), ptr);
            hd.RD.IsSlave = ohd.RD.IsSlave;
            return hd.HD;
        }
        inline virtual UTL::BasicVar *GetSlaveVar(UTL::SITE site)
        {
            return NULL;
        }
        inline virtual const UTL::BasicVar *GetSlaveVar(UTL::SITE site) const
        {
            return NULL;
        }
        inline virtual UTL::hdr_handle ForceCopy(utl_BasicVar *&ptr) {
            return SmartCopy((utl_BasicS3D *&)ptr, UTL::UTL_VOID);
        }
        inline void NotifyRefsOfChange()
        {
            if (GetNumRefs() > 0) {
                for (typename std::list<utl_BasicRef *>::iterator it1 = Refs.begin(); it1 != Refs.end(); it1++) {
                    if (*it1 != NULL)
                        (*it1) -> ParentChange();
                }
            }
            NotifyOfStorageChange();
        }
        inline void NotifyRefsOfDelete()
        {
            if (GetNumRefs() > 0) {
                std::list<utl_BasicRef*> copyRefs(Refs);
                for (typename std::list<utl_BasicRef *>::iterator it1 = copyRefs.begin(); it1 != copyRefs.end(); it1++) {
                    if (*it1 != NULL)
                        (*it1) -> ParentDelete();
                }
            }
            NotifyOfStorageChange();
        }

        inline void SetParent(const utl_BasicVar * ptr, bool ref = true)
        {
            if (Parent != NULL)
            {
                if (IsRef)
                    Parent -> DecRefs();
                else
                    Parent -> DecCopys();

                if ( Parent -> GetNumCopys() == 0 )
                    Parent -> Reclaim();
            }
            Parent = const_cast<utl_BasicVar*>(ptr);
            IsRef = ptr ? ref : false;
            if (Parent)
            {
                if (ref)
                    Parent -> IncRefs();
                else
                    Parent -> IncCopys();
            }
        }

        // String Support
        const UTL::IntS3D Length() const
        {
            UTL::IntS3D temp(GetSize(3), GetSize(2), GetSize(1),0);
            const ST * start, *stop;
            if (GetPointers(start,stop))
            {
                utl_BasicS3D<UTL::SV_INT> *sptr = dynamic_cast<utl_BasicS3D<UTL::SV_INT> *>(utl_BackDoor(temp).GetRawPtr());
                int * ostart,*ostop;
                if (sptr && sptr->GetPointers(ostart,ostop))
                    for(;start != stop && ostart != ostop; ++start, ++ostart)
                        (*ostart) = (*start).Length();
            }
            return temp;
        }

        void Insert(const UTL::IntS &position, const UTL::StringS &str)
        {
            ST * start, *stop;
            if (GetPointers(start,stop))
            {
                for(;start != stop; ++start)
                    (*start).Insert(position,str);
            }
        }

        void Erase()
        {
            ST * start, *stop;
            if (GetPointers(start,stop))
            {
                for(;start != stop; ++start)
                    (*start).Erase();
            }
        }

        void Replace(const UTL::IntS &position, const UTL::IntS& length, const UTL::StringS &str)
        {
            ST * start, *stop;
            if (GetPointers(start,stop))
            {
                for(;start != stop; ++start)
                    (*start).Replace(position,length,str);
            }
        }

        // Enum support

        utl_BasicS3D & operator =(const UTL::BasicEnumS & ot)
        {
            return operator =(ot.GetIntVal());
        }
        utl_BasicS3D & operator|=(const UTL::BasicEnumS & ot)
        {
            return operator|=(ot.GetIntVal());
        }
        utl_BasicS3D & operator^=(const UTL::BasicEnumS & ot)
        {
            return operator^=(ot.GetIntVal());
        }
        utl_BasicS3D & operator&=(const UTL::BasicEnumS & ot)
        {
            return operator&=(ot.GetIntVal());
        }

        bool operator==(const UTL::BasicEnumS & ot) const
        {
            return operator==(ot.GetIntVal());
        }
        bool operator!=(const UTL::BasicEnumS & ot) const
        {
            return operator!=(ot.GetIntVal());
        }
        bool operator >(const UTL::BasicEnumS & ot) const
        {
            return operator >(ot.GetIntVal());
        }
        bool operator>=(const UTL::BasicEnumS & ot) const
        {
            return operator>=(ot.GetIntVal());
        }
        bool operator <(const UTL::BasicEnumS & ot) const
        {
            return operator <(ot.GetIntVal());
        }
        bool operator<=(const UTL::BasicEnumS & ot) const
        {
            return operator<=(ot.GetIntVal());
        }

        bool AnyEqual(const UTL::BasicEnumS & ot) const
        {
            return AnyEqual(ot.GetIntVal());
        }
        bool AnyLess(const UTL::BasicEnumS & ot) const
        {
            return AnyLess(ot.GetIntVal());
        }
        bool AnyLessOrEqual(const UTL::BasicEnumS & ot) const
        {
            return AnyLessOrEqual(ot.GetIntVal());
        }
        bool AnyGreater(const UTL::BasicEnumS & ot) const
        {
            return AnyGreater(ot.GetIntVal());
        }
        bool AnyGreaterOrEqual(const UTL::BasicEnumS & ot) const
        {
            return AnyGreaterOrEqual(ot.GetIntVal());
        }

        const UTL::BoolS3D Equal(const UTL::BasicEnumS & ot) const
        {
            return Equal(ot.GetIntVal());
        }
        const UTL::BoolS3D NotEqual(const UTL::BasicEnumS & ot) const
        {
            return NotEqual(ot.GetIntVal());
        }
        const UTL::BoolS3D LessOrEqual(const UTL::BasicEnumS & ot) const
        {
            return LessOrEqual(ot.GetIntVal());
        }
        const UTL::BoolS3D Less(const UTL::BasicEnumS & ot) const
        {
            return Less(ot.GetIntVal());
        }
        const UTL::BoolS3D GreaterOrEqual(const UTL::BasicEnumS & ot) const
        {
            return GreaterOrEqual(ot.GetIntVal());
        }
        const UTL::BoolS3D Greater(const UTL::BasicEnumS & ot) const
        {
            return Greater(ot.GetIntVal());
        }

        // Enum Interface
        const std::type_info *GetEnumType() const;
        UTL::StringS GetEnumName() const;
        void SetEnumType(const std::type_info *);
        void SetEnumData(LTXC::SVEnumMap::data_ptr_type const &);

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
        inline EXTTYPE &GetExt() { return Ext; }
        inline const EXTTYPE &GetExt() const { return Ext; }
        inline void SetExt(const EXTTYPE &ot)
        {
            if (!EXTTYPE::HasExt)
                return;

            Ext = ot;
        }

        // Single Value interface
        inline bool IsSingleValue() const { return SingleValue; }
        inline UTL::SV_CONFIG GetDataConfig() const { return DataConfig; }
        ST & GetSingleValue() { return SingleValueData; }
        inline ST GetSingleValue() const { return SingleValueData; }

        bool IsVoidValue() const
        {
            return false;
        }
        bool GetIsRef() const
        {
            return IsRef;
        }
        inline void UnsetSingleValue()
        {
            if (!SingleValue)
                return;
            // Currently no need to expand single value across Vars
            SingleValue = false;
            DataConfig = UTL::SV_ARRAY_S3D;
            if (Parent)
                Parent->ClearScalarValue();
        }

        void ClearScalarValue()
        {
            UnsetSingleValue();
        }
    private:
        utl_BasicVar * Parent;                  // SV being referenced by this S3D so that Reclaim can decrement the refcount
        bool IsRef;
        utl_BasicArr<ST,VT> Arr;
        std::list<utl_BasicRef *> Refs;              // classes that are referencing me

        // Single Value variables
        UTL::SV_CONFIG DataConfig;
        // BasicM can only be M or S, no need to store any other type
        ST SingleValueData;
        bool SingleValue;
        inline void SetSingleValueST(const ST & Sval)
        {
            if (VT != UTL::SV_STRING && VT != UTL::SV_OBJECT)
            {
                if (!Parent)
                {
                    SingleValueData = Sval;
                    DataConfig = UTL::SV_SCALAR_S;
                    SingleValue = true;
                }
                else
                    Parent->ClearScalarValue();
            }
        }
        inline void SetSingleValueOT(const utl_BasicS3D &ot)
        {
	    if (ot.SingleValue == true)
            {
                if (!Parent)
                {
    		SingleValueData = ot.SingleValueData;
                    DataConfig = ot.DataConfig;
                    SingleValue = true;
                }
                else
                    Parent->ClearScalarValue();
            }
            else
                UnsetSingleValue();
        }

        // Internal print, necessary to allow overloading of Print for utl_FloatS3D
        inline void iPrint(std::ostream & strm = std::cout) const
        {
            strm << "S3D[" << Arr.GetSize(UTL_DIM_TYPE_3D) << "][" << Arr.GetSize(UTL_DIM_TYPE_2D) << "][" << Arr.GetSize(UTL_DIM_TYPE_1D) << "] = ";
            const ST *from, *to;

            SV local;
            typedef Common<VT,UTL::SV_SCALAR_S> COMMON_S;
            BOOST_AUTO(lptr,COMMON_S::GetPtr(local));
            lptr->SetExt(GetExt());

            if (Arr.GetRangePointers(from, to)) {
                int len = Arr.GetSize();
                if (len > 8) {
                    ST min = *from;
                    ST max = *from;
                    for (const ST *ptr = from; ptr != to; ptr++) {
                        if (*ptr < min)
                            min = *ptr;
                        if (*ptr > max)
                            max = *ptr;
                    }
                    local = min;
                    strm << local << "...";
                    local = max;
                    strm << max;
                }
                else {
                    const ST *ptr = from;
                    local = *ptr;
                    strm << local;
                    ptr ++;
                    for (; ptr != to; ptr++)
                    {
                        local = *ptr;
                        strm << "," << local;
                    }
                }
            }
            else
                strm << "Empty";
        }

        bool iGetPointers(ST *&p1, ST *&p2) { UnsetSingleValue(); return Arr.GetRangePointers(p1, p2); }
        bool iGetPointers(const ST *&p1, const ST *&p2) const { return Arr.GetRangePointers(p1, p2); }

        void NotifyOfStorageChange()
        {
            InvalidateIterators(*this);
        }

    private:
        // Ext changes size and must be at the end of the class to prevent problems when
        // casting between other types (such as utl_ArrayOfBasicVar)
        EXTTYPE Ext;

        friend class utl_SVMetrics;
        friend class UnitTestHelper;
};

typedef utl_BasicS3D<UTL::SV_INT> utl_IntS3D;
typedef utl_BasicS3D<UTL::SV_UINT> utl_UnsignedS3D;
typedef utl_BasicS3D<UTL::SV_FLOAT> utl_FloatS3D;
typedef utl_BasicS3D<UTL::SV_BOOL> utl_BoolS3D;
typedef utl_BasicS3D<UTL::SV_OBJECT> utl_ObjectS3D;
typedef utl_BasicS3D<UTL::SV_STRING> utl_StringS3D;
typedef utl_BasicS3D<UTL::SV_ENUM> utl_EnumS3D;

// ***************************************************************************** 
// Specializations for stream output

template<> inline void utl_ObjectS3D::iPrint(std::ostream & strm) const
{
    strm << "S3D[" << Arr.GetSize(UTL_DIM_TYPE_3D) << "][" << Arr.GetSize(UTL_DIM_TYPE_2D) << "][" << Arr.GetSize(UTL_DIM_TYPE_1D) << "] = ";
    const ST *from, *to;

    if (Arr.GetRangePointers(from, to)) {
        int len = Arr.GetSize();
        if (len > 8) {
            strm << (*from) << "..." << *(to - 1);
        }
        else {
            const ST *ptr = from;
            strm << (*ptr);
            ptr ++;
            for (; ptr != to; ptr++)
            {
                strm << "," << (*ptr);
            }
        }
    }
    else
        strm << "Empty";
}

// Enum specializations
template<> inline const std::type_info *utl_EnumS3D::GetEnumType() const { return Ext.GetType(); }
template<> inline void utl_EnumS3D::SetEnumType(const std::type_info *type) { Ext.SetType(type); }
template<> inline void utl_EnumS3D::SetEnumData(LTXC::SVEnumMap::data_ptr_type const & data) { Ext.SetData(data); }
template<> inline UTL::StringS utl_EnumS3D::GetEnumName() const { return Ext.GetName().c_str(); }

template<UTL::SV_TYPE VT> inline const std::type_info *utl_BasicS3D<VT>::GetEnumType() const { return NULL; }
template<UTL::SV_TYPE VT> inline UTL::StringS utl_BasicS3D<VT>::GetEnumName() const { return UTL::UTL_VOID; }

template<> inline bool utl_BasicS3D<UTL::SV_INT>::IsVoidValue() const { return operator==((int)UTL::UTL_VOID_VALUE); }
template<> inline bool utl_BasicS3D<UTL::SV_UINT>::IsVoidValue() const { return operator==((unsigned)UTL::UTL_VOID_VALUE); }
template<> inline bool utl_BasicS3D<UTL::SV_FLOAT>::IsVoidValue() const { return operator==((double)UTL::UTL_VOID_VALUE); }

