#pragma once
#include <boost/typeof/typeof.hpp>
#include <boost/ref.hpp>
#include <iostream>
#include <string>
#include <templates/VarSInHdr.h>

namespace SVOpsImpl {

struct ShortCircuitBool
{
    ShortCircuitBool(bool & bv) : val(bv),checkVal(false) {}
    bool checkVal;
    bool & val;
    template<class T>
    ShortCircuitBool & operator=(T const & ot)
    {
        val = ot;
        return *this;
    }
    bool end() const
    {
        return val == checkVal;
    }
    void reverse()
    {
        val = !val;
        checkVal = !checkVal;
    }
    void swap()
    {
        val = !val;
    }
private:
    ShortCircuitBool(ShortCircuitBool const &);
};

inline bool end(ShortCircuitBool const & b)
{
    return b.end();
}

template<class T>
struct range
{
    T * start, * end;
    ptrdiff_t length() const
    {
        return end - start;
    }
    bool operator==(range const & ot) const
    {
        return (start == ot.start && end == ot.end);
    }
    template<class OT>
    bool operator==(range<OT> const &) const
    {
        return false;
    }
};

template<class T>
struct range_iter
{
    range_iter(range<T> const & in) : range_st(in),pos(range_st.start) {}

    template<class OT>
    range_iter & operator=(OT const & ot)
    {
        *pos = ot;
        return *this;
    }

    range<T> const & range_st;
    T * pos;
};

template<class T> struct begin_type;
template<class T> struct begin_type<T&> { typedef T& type; };
template<class T> struct begin_type<range<T>&> { typedef range_iter<T> type; };
template<class T> struct begin_type<range<T> const &> { typedef range_iter<T> type; };
template<class T> struct begin_type<T const&> { typedef T const & type; };
template<class T> struct begin_type<range<T const> const&> { typedef range_iter<T const> type; };

template<class T>
bool end(T const &)
{
    return false;
}

template<class T>
bool end(range_iter<T> const & iter)
{
    return iter.pos == iter.range_st.end;
}

template<class T> inline __attribute__((always_inline))
bool scalar(T const &)
{
    return true;
}

template<class T> inline __attribute__((always_inline))
bool scalar(range<T> const & iter)
{
    return false;
}

template<class T>
void next(T const &)
{
}

template<class T>
void next(range_iter<T> & iter)
{
    ++iter.pos;
}

template<class T>
T const & data(T const & ot)
{
    return ot;
}

template<class T>
T data(range_iter<T> & iter)
{
    return *iter.pos;
}

template<class T>
T & data_ref(range_iter<T> & iter)
{
    return *iter.pos;
}

template<class LH, class RH> inline __attribute__((always_inline))
typename boost::enable_if<IsSInHdr<LH> >::type
assign(LH & lh, RH const & rh)
{
    reinterpret_cast<typename IsSInHdr<LH>::internal_type&>(lh) = rh;
}

template<class LH, class RH> inline __attribute__((always_inline))
typename boost::disable_if<IsSInHdr<LH> >::type
assign(LH & lh, RH const & rh)
{
    lh = rh;
}

template<class LH> inline __attribute__((always_inline))
void assign(LH & lh, std::string const & rh)
{
    lh = rh.c_str();
}

template<class LH, class RH>
bool equal(LH const &, RH const &)
{
    return false;
}
template<class T>
bool equal(T const & lh, T const & rh)
{
    return lh == rh;
}

inline void set_bool(ShortCircuitBool & val, bool v)
{
    val = v;
}
inline void set_bool(bool & val, bool v)
{
    val = v;
}
template<class T> inline void set_bool(T &, bool) {}

template<class Op, class RV, class LH, class RH> inline __attribute__((always_inline))
typename boost::enable_if<IsSInHdr<RV> >::type
eval_op(RV & rv, LH const & lh, RH const & rh)
{
    typedef typename begin_type<RV&>::type rvType;
    typedef typename begin_type<LH const &>::type lhType;
    typedef typename begin_type<RH const &>::type rhType;
    rvType rvIter = rv;
    lhType lhIter = lh;
    rhType rhIter = rh;

    assign(rvIter, Op()(SVOpsImpl::data(lhIter),SVOpsImpl::data(rhIter)));
}


template<class Op, class RV, class LH, class RH> inline __attribute__((always_inline))
typename boost::disable_if<IsSInHdr<RV> >::type
eval_op(RV & rv, LH const & lh, RH const & rh)
{
    typedef typename begin_type<RV&>::type rvType;
    typedef typename begin_type<LH const &>::type lhType;
    typedef typename begin_type<RH const &>::type rhType;
    rvType rvIter = rv;
    lhType lhIter = lh;
    rhType rhIter = rh;

    // If the values are equal:
    //  for arrays, if the start/end pointers match
    //  for scalars, if the values match using operator==
    // Then some operators can be optimized:
    //  >=, <=, == will be true, >, <, != will be false
    if ((Op::is_equal_op || Op::is_nequal_op) && equal(lh, rh))
    {
        set_bool(rv,Op::is_equal_op ? true : false);
        return;
    }

    bool AllScalar = scalar(rv) && scalar(lh) && scalar(rh);
    if(AllScalar)
       assign(rvIter, Op()(SVOpsImpl::data(lhIter),SVOpsImpl::data(rhIter)));
    else
    {
        for( ; 
            !SVOpsImpl::end(rvIter) && !SVOpsImpl::end(lhIter) && !SVOpsImpl::end(rhIter); 
            SVOpsImpl::next(rvIter), SVOpsImpl::next(lhIter), SVOpsImpl::next(rhIter)
            )
        {
            assign(rvIter, Op()(SVOpsImpl::data(lhIter),SVOpsImpl::data(rhIter)));
        }
    }
}

template<class Op, class LH, class RH> inline __attribute__((always_inline))
void eval_op(LH & lh, RH const & rh)
{
    typedef typename begin_type<LH&>::type lhType;
    typedef typename begin_type<RH const &>::type rhType;
    lhType lhIter = lh;
    rhType rhIter = rh;

    for( ; 
        !SVOpsImpl::end(lhIter) && !SVOpsImpl::end(rhIter); 
        SVOpsImpl::next(lhIter), SVOpsImpl::next(rhIter)
        )
    {
        Op()(data_ref(lhIter),SVOpsImpl::data(rhIter));
    }
}

}
