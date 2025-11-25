#include <VarInternals.h>
#include <boost/iterator/iterator_adaptor.hpp>


// 1D iterator support:

class Iter1DHelper
{
public:
    template<class T> static T *& current(UTL::Iter1DData<T> & iter) { return iter.current; }
    template<class T> static T *& start(UTL::Iter1DData<T> & iter) { return iter.start; }
    template<class T> static T *& end(UTL::Iter1DData<T> & iter) { return iter.end; }
    static utl_SVRHdr & hdr(UTL::Iter1DDataBase & iter) { return GetRefHdr(iter.HD); }

    template<class T> static UTL::Iter1DData<T> * next(UTL::Iter1DData<T> & iter) { return static_cast<UTL::Iter1DData<T>*>(hdr(iter).Iter.Next); }
    template<class T> static UTL::Iter1DData<T> * prev(UTL::Iter1DData<T> & iter) { return static_cast<UTL::Iter1DData<T>*>(hdr(iter).Iter.Prev); }

    static UTL::Iter1DDataBase *& next(UTL::Iter1DDataBase & iter) { return hdr(iter).Iter.Next; }
    static UTL::Iter1DDataBase *& prev(UTL::Iter1DDataBase & iter) { return hdr(iter).Iter.Prev; }

    template<class T> static void invalidate(UTL::Iter1DData<T> & iter) { iter.current = &UTL::Iter1DData<T>::static_value; }
};

namespace CheckSize
{
    BOOST_STATIC_ASSERT(sizeof(utl_SVRHdr::IterType) < sizeof(UTL::hdr_handle) );
};

template <class Value>
class dll_iter
  : public boost::iterator_adaptor<
        dll_iter<Value>                // Derived
      , Value*                          // Base
      , boost::use_default              // Value
      , boost::bidirectional_traversal_tag    // CategoryOrTraversal
    >
{
 private:
    struct enabler {};  // a private type avoids misuse

    typedef boost::iterator_adaptor<
        dll_iter<Value>, Value*, boost::use_default, boost::bidirectional_traversal_tag
    > super_t;
    
 public:
    dll_iter()
      : super_t(0) {}

    explicit dll_iter(Value* p)
      : super_t(p) {}

    template <class OtherValue>
    dll_iter(
        dll_iter<OtherValue> const& other
      , typename boost::enable_if<
            boost::is_convertible<OtherValue*,Value*>
          , enabler
        >::type = enabler()
    )
      : super_t(other.base()) {}

 private:
    friend class boost::iterator_core_access;
    void increment() { this->base_reference() = Iter1DHelper::next(*this->base()); }
    void decrement() { this->base_reference() = Iter1DHelper::prev(*this->base()); }
};

template<class T>
void DestroyIterator(T & iter)
{
    utl_SVRHdr & hdr = Iter1DHelper::hdr(iter);

    utl_BasicVar * ptr = dynamic_cast<utl_BasicVar*>(hdr.Iter.Ptr);
    if (ptr)
    {
        Iter1DHelper::invalidate(iter);
        utl_IterRefs::remove(iter);
        hdr.Iter.Ptr = NULL;
        ptr->DecRefs();
        if ( ptr -> GetNumCopys() == 0 )
            ptr -> Reclaim();
    }
}

template<class IT, class T>
void SetupIteratorHelper(IT & iter, T * ptr, bool forward, bool invalidate)
{
    typedef typename sv_traits::types<T::TYPE,T::CFG> TYPES;
    typedef typename TYPES::data_type DT;

    utl_SVRHdr & hdr = Iter1DHelper::hdr(iter);

    Iter1DHelper::invalidate(iter);
    if (ptr)
    {
        if (hdr.Iter.Ptr != ptr)
        {
            if (hdr.Iter.Ptr)
                DestroyIterator(iter);

            hdr.Iter.Ptr = ptr;
            ptr->Iterators().insert(iter);
            ptr->IncRefs();
        }

        DT * start = NULL, * end = NULL;
        if (!ptr->IsVoid() && ptr->IterPointers(start, end))
        {
            Iter1DHelper::start(iter) = start;
            Iter1DHelper::end(iter) = end;
            if (!invalidate)
            {
                if (forward)
                    Iter1DHelper::current(iter) = start;
                else
                    Iter1DHelper::current(iter) = end - 1;
            }
        }
        else
        {
            Iter1DHelper::start(iter) = NULL;
            Iter1DHelper::end(iter) = NULL;
        }
    }
}

template<UTL::SV_TYPE TYPE, UTL::SV_CONFIG CFG, class T>
void ResetIterator(T & iter, bool forward, bool invalidate)
{
    typedef typename sv_traits::types<TYPE,CFG> TYPES;
    typedef typename TYPES::internal_type INT;

    utl_SVRHdr & hdr = Iter1DHelper::hdr(iter);
    INT * ptr = dynamic_cast<INT*>(hdr.Iter.Ptr);
    SetupIteratorHelper(iter, ptr, forward, invalidate);
}

template<class IT, class T>
void SetupIterator(IT & iter, T & var, bool forward)
{
    typedef typename sv_traits::external_types<T>::types TYPES;
    typedef Common<TYPES::TYPE,TYPES::CFG> COMMON;
    typedef typename TYPES::internal_type INT;

    T & ref = const_cast<T &>(var);
    INT * ptr = CommonGeneric::GetRDPtr<INT>(ref);

    COMMON::SmartCopyCheck(&ref, ptr);

    SetupIteratorHelper(iter, ptr, forward, false);
}

template<class T>
void InvalidateIterators(T & var)
{
    typedef typename sv_traits::types<T::TYPE,T::CFG> TYPES;
    typedef typename TYPES::data_type DT;
    typedef dll_iter<UTL::Iter1DData<DT> > svr_iterator;

    UTL::Iter1DData<DT> * head = var.Iterators().template head<DT>();
    if (head)
    {
        // Skip the 'head' since it is always empty
        svr_iterator it(Iter1DHelper::next(*head)), end;
        for(; it != end; ++it)
            // Only supports S1D iters currently
            ResetIterator<T::TYPE,UTL::SV_ARRAY_S1D>(*it,true,true);
    }
}

template void InvalidateIterators(utl_BasicS1D<UTL::SV_INT>     &);
template void InvalidateIterators(utl_BasicS1D<UTL::SV_UINT>    &);
template void InvalidateIterators(utl_BasicS1D<UTL::SV_FLOAT>   &);
template void InvalidateIterators(utl_BasicS1D<UTL::SV_BOOL>    &);
template void InvalidateIterators(utl_BasicS1D<UTL::SV_OBJECT>  &);
template void InvalidateIterators(utl_BasicS1D<UTL::SV_STRING>  &);
template void InvalidateIterators(utl_BasicS1D<UTL::SV_ENUM>    &);
template void InvalidateIterators(utl_BasicS2D<UTL::SV_INT>     &);
template void InvalidateIterators(utl_BasicS2D<UTL::SV_UINT>    &);
template void InvalidateIterators(utl_BasicS2D<UTL::SV_FLOAT>   &);
template void InvalidateIterators(utl_BasicS2D<UTL::SV_BOOL>    &);
template void InvalidateIterators(utl_BasicS2D<UTL::SV_OBJECT>  &);
template void InvalidateIterators(utl_BasicS2D<UTL::SV_STRING>  &);
template void InvalidateIterators(utl_BasicS2D<UTL::SV_ENUM>    &);
template void InvalidateIterators(utl_BasicS3D<UTL::SV_INT>     &);
template void InvalidateIterators(utl_BasicS3D<UTL::SV_UINT>    &);
template void InvalidateIterators(utl_BasicS3D<UTL::SV_FLOAT>   &);
template void InvalidateIterators(utl_BasicS3D<UTL::SV_BOOL>    &);
template void InvalidateIterators(utl_BasicS3D<UTL::SV_OBJECT>  &);
template void InvalidateIterators(utl_BasicS3D<UTL::SV_STRING>  &);
template void InvalidateIterators(utl_BasicS3D<UTL::SV_ENUM>    &);
template void InvalidateIterators(utl_BasicSL<UTL::SV_INT>      &);
template void InvalidateIterators(utl_BasicSL<UTL::SV_UINT>     &);
template void InvalidateIterators(utl_BasicSL<UTL::SV_FLOAT>    &);
template void InvalidateIterators(utl_BasicSL<UTL::SV_OBJECT>   &);
template void InvalidateIterators(utl_BasicSL<UTL::SV_STRING>   &);
template void InvalidateIterators(utl_BasicSL<UTL::SV_ENUM>     &);

template void SetupIterator(UTL::Iter1DData<int> &, UTL::IntS1D &, bool);
template void SetupIterator(UTL::Iter1DData<double> &, UTL::FloatS1D &, bool);
template void SetupIterator(UTL::Iter1DData<unsigned> &, UTL::UnsignedS1D &, bool);
template void SetupIterator(UTL::Iter1DData<bool> &, UTL::BoolS1D &, bool);
template void SetupIterator(UTL::Iter1DData<int> &, UTL::BasicEnumS1D &, bool);
template void SetupIterator(UTL::Iter1DData<UTL::Object> &, UTL::ObjectS1D &, bool);
template void SetupIterator(UTL::Iter1DData<UTL::StringS> &, UTL::StringS1D &, bool);

namespace UTL
{
    template<> int      Iter1DData<int>::static_value       = StaticValue<int>::val();
    template<> unsigned Iter1DData<unsigned>::static_value  = StaticValue<unsigned>::val();
    template<> double   Iter1DData<double>::static_value    = StaticValue<double>::val();
    template<> bool     Iter1DData<bool>::static_value      = StaticValue<bool>::val();
    template<> Object   Iter1DData<Object>::static_value    = StaticValue<Object>::val();
    template<> StringS  Iter1DData<StringS>::static_value   = StaticValue<StringS>::val();

    Iter1DDataBase::Iter1DDataBase(const Iter1DDataBase & ot) : HD()
    {
        utl_SVRHdr & hdr = GetRefHdr(HD);
        const utl_SVRHdr & ohdr = GetRefHdr(ot.HD);

        hdr.Iter.Ptr = ohdr.Iter.Ptr;

        if (hdr.Iter.Ptr)
        {
            hdr.Iter.Ptr->IncRefs();
            hdr.Iter.Ptr->Iterators().insert(*this);
        }
    }

    Iter1DDataBase & Iter1DDataBase::operator=(const Iter1DDataBase & ot)
    {
        utl_SVRHdr & hdr = GetRefHdr(HD);
        const utl_SVRHdr & ohdr = GetRefHdr(ot.HD);

        hdr.Iter.Ptr = ohdr.Iter.Ptr;

        if (hdr.Iter.Ptr)
        {
            hdr.Iter.Ptr->IncRefs();
            hdr.Iter.Ptr->Iterators().insert(*this);
        }
        return * this;
    }

    template<class T>
    Iter1DData<T>::Iter1DData() : 
        Iter1DDataBase(), current(&static_value),start(NULL),end(NULL)
    {
    }

    template<class T>
    Iter1DData<T>::Iter1DData(const Iter1DData<T> & ot) : 
        Iter1DDataBase(ot), current(ot.current),start(ot.start),end(ot.end)
    {
    }

    template<class T>
    Iter1DData<T> & Iter1DData<T>::operator=(const Iter1DData<T> & ot)
    {
        DestroyIterator(*this);
        Iter1DDataBase::operator=(ot);
        current = ot.current;
        start = ot.start;
        end = ot.end;
        return *this;
    }

    template<class T>
    Iter1DData<T>::~Iter1DData()
    {
        DestroyIterator(*this);
    }

    template Iter1DData<int>::Iter1DData();
    template Iter1DData<unsigned>::Iter1DData();
    template Iter1DData<double>::Iter1DData();
    template Iter1DData<bool>::Iter1DData();
    template Iter1DData<Object>::Iter1DData();
    template Iter1DData<StringS>::Iter1DData();

    template Iter1DData<int>::Iter1DData(const Iter1DData<int> &);
    template Iter1DData<unsigned>::Iter1DData(const Iter1DData<unsigned> &);
    template Iter1DData<double>::Iter1DData(const Iter1DData<double> &);
    template Iter1DData<bool>::Iter1DData(const Iter1DData<bool> &);
    template Iter1DData<Object>::Iter1DData(const Iter1DData<Object> &);
    template Iter1DData<StringS>::Iter1DData(const Iter1DData<StringS> &);

    template Iter1DData<int> & Iter1DData<int>::operator=(const Iter1DData<int> &);
    template Iter1DData<unsigned> & Iter1DData<unsigned>::operator=(const Iter1DData<unsigned> &);
    template Iter1DData<double> & Iter1DData<double>::operator=(const Iter1DData<double> &);
    template Iter1DData<bool> & Iter1DData<bool>::operator=(const Iter1DData<bool> &);
    template Iter1DData<Object> & Iter1DData<Object>::operator=(const Iter1DData<Object> &);
    template Iter1DData<StringS> & Iter1DData<StringS>::operator=(const Iter1DData<StringS> &);

    template Iter1DData<int>::~Iter1DData();
    template Iter1DData<unsigned>::~Iter1DData();
    template Iter1DData<double>::~Iter1DData();
    template Iter1DData<bool>::~Iter1DData();
    template Iter1DData<Object>::~Iter1DData();
    template Iter1DData<StringS>::~Iter1DData();

}

void utl_IterRefs::insert(UTL::Iter1DDataBase & iter)
{
    UTL::Iter1DDataBase *& next = Iter1DHelper::next(_head);

    if (Iter1DHelper::prev(iter) || Iter1DHelper::next(iter))
        remove(iter);

    Iter1DHelper::prev(iter) = &_head;

    if (next)
    {
        Iter1DHelper::prev(*next) = &iter;
        Iter1DHelper::next(iter) = next;
    }

    next = &iter;
}

void utl_IterRefs::remove(UTL::Iter1DDataBase & iter)
{
    UTL::Iter1DDataBase *& _next = Iter1DHelper::next(iter);
    UTL::Iter1DDataBase *& _prev = Iter1DHelper::prev(iter);

    if (_next)
        Iter1DHelper::prev(*_next) = _prev;
    if (_prev)
        Iter1DHelper::next(*_prev) = _next;

    _next = _prev = NULL;
}
