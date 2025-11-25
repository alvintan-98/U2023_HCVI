#pragma once
#include <boost/call_traits.hpp>

template<class UT> struct UnaryAlgorithm
{
	typedef typename boost::call_traits<UT> CT;
	typedef typename CT::param_type PT;
protected:
	template<class T> static T Create();
};

template<class L, class R> struct BinaryAlgorithm
{
	typedef typename boost::call_traits<L> LCT;
	typedef typename boost::call_traits<R> RCT;
	typedef typename LCT::param_type LPT;
	typedef typename RCT::param_type RPT;
protected:
	template<class CT> static CT Create();
};

template< class T > struct DoStuff { };
template< class L, class R, template<typename,typename> class T >
struct DoStuff < T<L,R> >
{
	typedef T<L,R> AT;
	typedef typename AT::RT  RT;
	typedef typename AT::LPT LPT;
	typedef typename AT::RPT RPT;
	static RT run(LPT left, RPT right)
	{
		return AT()(left,right);
	}
};

template< class UT, template<typename> class T >
struct DoStuff < T<UT> >
{
	typedef T<UT> AT;
	typedef typename AT::RT RT;
	typedef typename AT::PT PT;
	static RT run(PT val)
	{
		return AT()(val);
	}
};

template<template<typename L,typename R> class T, typename L, typename R>
typename T<L,R>::RT Evaluate(const L & left, const R & right)
{
	return T<L,R>()(left,right);
}

template<template<typename> class T, typename UT>
typename T<UT>::RT Evaluate(const L & val)
{
	return T<UT>()(val);
}


template<class L, class R>
struct Add : BinaryAlgorithm<L,R>
{
	typedef typename BOOST_TYPEOF(Create<L>() + Create<R>()) RT;
	RT operator()(LPT left, RPT right) { return left + right; }
};

template<class L, class R>
struct Subtract : BinaryAlgorithm<L,R>
{
	typedef typename BOOST_TYPEOF(Create<L>() - Create<R>()) RT;
	RT operator()(LPT left, RPT right) { return left - right; }
};

template<class L, class R>
struct Multiply : BinaryAlgorithm<L,R>
{
	typedef typename BOOST_TYPEOF(Create<L>() * Create<R>()) RT;
	RT operator()(LPT left, RPT right) { return left * right; }
};

template<class L, class R>
struct Divide : BinaryAlgorithm<L,R>
{
	typedef typename BOOST_TYPEOF(Create<L>() / Create<R>()) RT;
	RT operator()(LPT left, RPT right) { return left / right; }
};

template<class L, class R>
struct Modulus : BinaryAlgorithm<L,R>
{
	typedef typename BOOST_TYPEOF(Create<L>() % Create<R>()) RT;
	RT operator()(LPT left, RPT right) { return left % right; }
};

template<class L, class R>
struct BitwiseAnd : BinaryAlgorithm<L,R>
{
	typedef typename BOOST_TYPEOF(Create<L>() & Create<R>()) RT;
	RT operator()(LPT left, RPT right) { return left & right; }
};

template<class L, class R>
struct BitwiseOr : BinaryAlgorithm<L,R>
{
	typedef typename BOOST_TYPEOF(Create<L>() | Create<R>()) RT;
	RT operator()(LPT left, RPT right) { return left | right; }
};

template<class L, class R>
struct BitwiseXor : BinaryAlgorithm<L,R>
{
	typedef typename BOOST_TYPEOF(Create<L>() ^ Create<R>()) RT;
	RT operator()(LPT left, RPT right) { return left ^ right; }
};

template<class L, class R>
struct LeftShift : BinaryAlgorithm<L,R>
{
	typedef typename BOOST_TYPEOF(Create<L>() << Create<R>()) RT;
	RT operator()(LPT left, RPT right) { return left << right; }
};

template<class L, class R>
struct RightShift : BinaryAlgorithm<L,R>
{
	typedef typename BOOST_TYPEOF(Create<L>() >> Create<R>()) RT;
	RT operator()(LPT left, RPT right) { return left >> right; }
};
