/*************************************************************************\    
* (c) Copyright 2002-2009 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * Cosmos CapImpl::BaseCapability template for callback registration.
*/
/*
Acknowledgments: Derived from the XTOS ITA::BaseCapability implementation.
*/

#pragma once

#include "cosmlib/numeric/EngValue.h"
#include "CallBack.h"

namespace LTXC
{
	namespace Cosmos {
		namespace CapImpl {
//----------------------------------------------------------------------------------------------
template<class TYPE, class SET = const TYPE &, class GET = TYPE &, 
	class SETARRAY = const ConstBasicArray<TYPE> &,
	class GETARRAY = BasicArray<TYPE> &>
	class CbHelperItf {
	public:
        CbHelperItf() { }
		virtual ~CbHelperItf() {}
		virtual void set(SET val, CapContext&, bool)=0;
		virtual void get(GET val, CapContext&) =0;
		virtual void setA(SETARRAY val, int,int, CapContext&, bool) =0;
		virtual void getA(GETARRAY val, int,int, CapContext&) =0;
	private: // Disallow any copies.
		CbHelperItf(CbHelperItf const &);
		CbHelperItf &operator=(CbHelperItf const &);
};

template<class DRIVER, class FACTORY, class TYPE, 
	class SET = const TYPE &, class GET = TYPE &, 
	class SETARRAY = const ConstBasicArray<TYPE> &,
	class GETARRAY = BasicArray<TYPE> &>

	class CbHelper : public CbHelperItf<TYPE,SET,GET,SETARRAY,GETARRAY> {
	public:
        //----------------Signature of callback routines.------------------------------
	    typedef DRIVER* (FACTORY::*DvrMd)(CapContext &, CallBack*);
	    typedef void (DRIVER::*SetMd) (Token const &, SET, CapContext &, bool);
	    typedef void (DRIVER::*GetMd) (Token const &, GET, CapContext &);
	    typedef void (DRIVER::*SetArrMd) (Token const &, SETARRAY, int, int, CapContext &, bool);
	    typedef void (DRIVER::*GetArrMd) (Token const &, GETARRAY, int, int, CapContext &);
        //-----------------------------------------------------------------------------

	    CbHelper(FACTORY *f, DvrMd dm, SetMd ss, GetMd gs, SetArrMd sa, GetArrMd ga) 
	        : _msk(0), _hcb(0), _factory(f), _dvrMd(dm), _setMd(ss), _getMd(gs), _setArrMd(sa), _getArrMd(ga) { }
        virtual ~CbHelper() {} 

	    unsigned int setCB(CallBack *c, unsigned int t) { 
			_hcb = c; 
			if (_setMd    != 0) _msk |= (t & (unsigned int) CallBack::SetSMask);
			if (_getMd    != 0) _msk |= (t & (unsigned int) CallBack::GetSMask);
			if (_setArrMd != 0) _msk |= (t & (unsigned int) CallBack::SetAMask);
			if (_getArrMd != 0) _msk |= (t & (unsigned int) CallBack::GetAMask);
			return _msk;
		}

	protected:
	unsigned int _msk;
	CallBack *_hcb;
	FACTORY *_factory;
    DvrMd    _dvrMd;
	SetMd    _setMd;
	GetMd    _getMd;
	SetArrMd _setArrMd;
	GetArrMd _getArrMd;

    //-----------------------------------------------------------------------------
    DRIVER *_getDvr(CapContext &ctxt) { return (_factory->*_dvrMd) (ctxt, _hcb); }
    //-----------------------------------------------------------------------------

	void set(SET val, CapContext &ctxt, bool vflg) {
		if (_setMd) (_getDvr(ctxt)->*_setMd) (_hcb->getId(), val, ctxt, vflg);
		else _hcb->accessErr(_msk, CallBack::SetSMask, ctxt, vflg);
	}
	void get(GET val, CapContext &ctxt) {
		if (_getMd) (_getDvr(ctxt)->*_getMd) (_hcb->getId(), val, ctxt);
		else _hcb->accessErr(_msk, CallBack::GetSMask, ctxt);
	}
    //-----------------------------------------------------------------------------	
	void setA(SETARRAY val, int index, int length, CapContext &ctxt, bool vflg) {
		if (_setArrMd) (_getDvr(ctxt)->*_setArrMd) (_hcb->getId(), val, index, length, ctxt, vflg);
		else _hcb->accessErr(_msk, CallBack::SetAMask, ctxt, vflg);
	}
	void getA(GETARRAY val, int index, int length, CapContext &ctxt) {
		if (_getArrMd) (_getDvr(ctxt)->*_getArrMd) (_hcb->getId(), val, index, length, ctxt);
		else _hcb->accessErr(_msk, CallBack::GetAMask, ctxt);
	}
    //-----------------------------------------------------------------------------		
private: // Disallow any copies.
	CbHelper(CbHelper const &);
    CbHelper &operator=(CbHelper const &);
};

//-----------------------------------------------------------------------------	
 class BaseICallback : public CallBack {
    protected:
	    typedef CbHelperItf<int, int, int&> CbBase;
	    virtual CbBase &helper(CapContext&) =0;
		void getI     (int &v, CapContext &c) { helper(c).get(v,c); }
		void setI     (int  v, CapContext &c) { helper(c).set(v,c,0); }
		void validateI(int  v, CapContext &c) { helper(c).set(v,c,1); }
		void getIarray     (      ArrayOfInt      &v, int i, int l, CapContext &c) { helper(c).getA(v,i,l,c); }
		void setIarray     (const ConstArrayOfInt &v, int i, int l, CapContext &c) { helper(c).setA(v,i,l,c,0); }
		void validateIarray(const ConstArrayOfInt &v, int i, int l, CapContext &c) { helper(c).setA(v,i,l,c,1); }

		void getLL(long64 &v, CapContext &c) { int m; helper(c).get(m,c); v=m; }
		void getD (double &v, CapContext &c) { int m; helper(c).get(m,c); v=m; }
		void getB (bool   &v, CapContext &c) { int m; helper(c).get(m,c); v=(m != 0); }
		void getO (unsigned char &v, CapContext &c) { int m; helper(c).get(m,c); v=(unsigned char)m; }
		void setLL(long64 v, CapContext &c) { helper(c).set((int)v,c,0); }
		void setD (double v, CapContext &c) { helper(c).set((int)v,c,0); }
		void setB (bool   v, CapContext &c) { helper(c).set(     v,c,0); }
		void setO (unsigned char v, CapContext &c) { helper(c).set(   v,c,0); }
		void validateLL(long64 v, CapContext &c) { helper(c).set((int)v,c,1); }
		void validateD (double v, CapContext &c) { helper(c).set((int)v,c,1); }
		void validateB (bool   v, CapContext &c) { helper(c).set(     v,c,1); }
		void validateO (unsigned char v, CapContext &c) { helper(c).set(      v,c,1); }

		BaseICallback(const CallbackToken &n, CapFactory *f): CallBack(n,f) {}
		virtual ~BaseICallback() {}; // Only deletable by baseclass destroy method.
    private: // Disallow any copies.
		BaseICallback(const BaseICallback&);
		BaseICallback &operator=(const BaseICallback&);
 };

 class BaseLLCallback : public CallBack {
	protected:
	    typedef CbHelperItf<long64, long64, long64&> CbBase;
	    virtual CbBase &helper(CapContext&) =0;
		void getLL     (long64 &v, CapContext &c) { helper(c).get(v,c); }
		void setLL     (long64  v, CapContext &c) { helper(c).set(v,c,0); }
		void validateLL(long64  v, CapContext &c) { helper(c).set(v,c,1); }
		void getLLarray     (      ArrayOfLongLong      &v, int i, int l, CapContext &c) { helper(c).getA(v,i,l,c); }
		void setLLarray     (const ConstArrayOfLongLong &v, int i, int l, CapContext &c) { helper(c).setA(v,i,l,c,0); }
		void validateLLarray(const ConstArrayOfLongLong &v, int i, int l, CapContext &c) { helper(c).setA(v,i,l,c,1); }

		void getI(int    &v, CapContext &c) { long64 m; helper(c).get(m,c); v = (int)m; }
		void getD(double &v, CapContext &c) { long64 m; helper(c).get(m,c); v = (double)m; }
		void getB(bool   &v, CapContext &c) { long64 m; helper(c).get(m,c); v = (m != 0); }
		void getO(unsigned char &v, CapContext &c) { long64 m; helper(c).get(m,c); v = (unsigned char)m; }
		void setI(int     v, CapContext &c) { helper(c).set(        v,c,0); }
		void setD(double  v, CapContext &c) { helper(c).set((long64)v,c,0); }
		void setB(bool    v, CapContext &c) { helper(c).set(        v,c,0); }
		void setO(unsigned char v, CapContext &c) { helper(c).set(      v,c,0); }
		void validateI(int    v, CapContext &c) { helper(c).set(        v,c,1); }
		void validateD(double v, CapContext &c) { helper(c).set((long64)v,c,1); }
		void validateB(bool   v, CapContext &c) { helper(c).set(        v,c,1); }
		void validateO(unsigned char v, CapContext &c) { helper(c).set( v,c,1); }

		BaseLLCallback(const CallbackToken &n, CapFactory *f): CallBack(n,f) {}
	    virtual ~BaseLLCallback() {}; // Only deletable by baseclass destroy method.
	private: // Disallow any copies.
		BaseLLCallback(const BaseLLCallback&);
		BaseLLCallback &operator=(const BaseLLCallback&);
 };

 class BaseDCallback : public CallBack {
	protected:
	    typedef CbHelperItf<double, double, double&> CbBase;
	    virtual CbBase &helper(CapContext&) =0;
		void getD     (double &v, CapContext &c) { helper(c).get(v,c); }
		void setD     (double  v, CapContext &c) { helper(c).set(v,c,0); }
		void validateD(double  v, CapContext &c) { helper(c).set(v,c,1); }
		void getDarray     (      ArrayOfDouble      &v, int i, int l, CapContext &c) { helper(c).getA(v,i,l,c); }
		void setDarray     (const ConstArrayOfDouble &v, int i, int l, CapContext &c) { helper(c).setA(v,i,l,c,0); }
		void validateDarray(const ConstArrayOfDouble &v, int i, int l, CapContext &c) { helper(c).setA(v,i,l,c,1); }

		void getI (int    &v, CapContext &c) { double m; helper(c).get(m,c); v = (int)m; }
		void getLL(long64 &v, CapContext &c) { double m; helper(c).get(m,c); v = (long64)m; }
		void getB (bool   &v, CapContext &c) { double m; helper(c).get(m,c); v = !RealValue(m).isZero(); }
		void getO (unsigned char &v, CapContext &c) { double m; helper(c).get(m,c); v = (unsigned char)m; }
		void setI (int    v, CapContext &c) { helper(c).set(        v,c,0); }
		void setLL(long64 v, CapContext &c) { helper(c).set((double)v,c,0); }
		void setB (bool   v, CapContext &c) { helper(c).set(        v,c,0); }
		void setO (unsigned char v, CapContext &c) { helper(c).set(      v,c,0); }
		void validateI (int    v, CapContext &c) { helper(c).set(        v,c,1); }
		void validateLL(long64 v, CapContext &c) { helper(c).set((double)v,c,1); }
		void validateB (bool   v, CapContext &c) { helper(c).set(        v,c,1); }
		void validateO (unsigned char v, CapContext &c) { helper(c).set( v,c,1); }

	    BaseDCallback(const CallbackToken &n, CapFactory *f) : CallBack(n,f) {}
	    virtual ~BaseDCallback() {}; // Only deletable by baseclass destroy method.
	private: // Disallow any copies.
		BaseDCallback(const BaseDCallback&);
		BaseDCallback &operator=(const BaseDCallback&);
 };

 class BaseBCallback : public CallBack {
	protected:
	    typedef CbHelperItf<bool, bool, bool&> CbBase;
	    virtual CbBase &helper(CapContext&) =0;
		void getB     (bool &v, CapContext &c) { helper(c).get(v,c); }
		void setB     (bool  v, CapContext &c) { helper(c).set(v,c,0); }
		void validateB(bool  v, CapContext &c) { helper(c).set(v,c,1); }
		void getBarray     (      ArrayOfBool      &v, int i, int l, CapContext &c) { helper(c).getA(v,i,l,c); }
		void setBarray     (const ConstArrayOfBool &v, int i, int l, CapContext &c) { helper(c).setA(v,i,l,c,0); }
		void validateBarray(const ConstArrayOfBool &v, int i, int l, CapContext &c) { helper(c).setA(v,i,l,c,1); }

		void getI (int    &v, CapContext &c) { bool m; helper(c).get(m,c); v = (m?1:0); }
		void getLL(long64 &v, CapContext &c) { bool m; helper(c).get(m,c); v = (m?1:0); }
		void getD (double &v, CapContext &c) { bool m; helper(c).get(m,c); v = (m?1.0:0.0); }
		void getO (unsigned char &v, CapContext &c) { bool m; helper(c).get(m,c); v = (m?1:0); }
		void getS (std::string &v, CapContext &c) { bool m; helper(c).get(m,c); v = translateBtoS(m,c); }
		void setI (int    v, CapContext &c) { helper(c).set((v!=0),  c,0); }
		void setLL(long64 v, CapContext &c) { helper(c).set((v!=0),  c,0); }
		void setD (double v, CapContext &c) { helper(c).set(!RealValue(v).isZero(),c,0); }
		void setO (unsigned char v, CapContext &c) { helper(c).set((v!=0),  c,0); }
		void setS (const std::string &v, CapContext &c) { helper(c).set(translateStoB(v,c),c,0); }
		void validateI (int    v, CapContext &c) { helper(c).set((v!=0),  c,1); }
		void validateLL(long64 v, CapContext &c) { helper(c).set((v!=0),  c,1); }
		void validateD (double v, CapContext &c) { helper(c).set(!RealValue(v).isZero(),c,1); }
		void validateO (unsigned char v, CapContext &c) { helper(c).set((v!=0),  c,1); }
		void validateS (const std::string &v, CapContext &c) { helper(c).set(translateStoB(v,c),c,1); }

		BaseBCallback(const CallbackToken &n, CapFactory *f): CallBack(n,f) {}
	    virtual ~BaseBCallback() {}; // Only deletable by baseclass destroy method.
	private: // Disallow any copies.
		BaseBCallback(const BaseBCallback&);
		BaseBCallback &operator=(const BaseBCallback&);
 };

 class BaseOCallback : public CallBack {
	protected:
	    typedef CbHelperItf<unsigned char, unsigned char, unsigned char &> CbBase;
	    virtual CbBase &helper(CapContext&) =0;
		void getO     (unsigned char &v, CapContext &c) { helper(c).get(v,c); }
		void setO     (unsigned char  v, CapContext &c) { helper(c).set(v,c,0); }
		void validateO(unsigned char  v, CapContext &c) { helper(c).set(v,c,1); }
		void getOarray     (      ArrayOfOctet      &v, int i, int l, CapContext &c) { helper(c).getA(v,i,l,c); }
		void setOarray     (const ConstArrayOfOctet &v, int i, int l, CapContext &c) { helper(c).setA(v,i,l,c,0); }
		void validateOarray(const ConstArrayOfOctet &v, int i, int l, CapContext &c) { helper(c).setA(v,i,l,c,1); }

		void getI (int    &v, CapContext &c) { unsigned char m; helper(c).get(m,c); v=m; }
		void getLL(long64 &v, CapContext &c) { unsigned char m; helper(c).get(m,c); v=m; }
		void getD (double &v, CapContext &c) { unsigned char m; helper(c).get(m,c); v=m; }
		void getB (bool   &v, CapContext &c) { unsigned char m; helper(c).get(m,c); v=(m!=0); }
		void setI (int    v, CapContext &c) { helper(c).set((unsigned char)v,c,0); }
		void setLL(long64 v, CapContext &c) { helper(c).set((unsigned char)v,c,0); }
		void setD (double v, CapContext &c) { helper(c).set((unsigned char)v,c,0); }
		void setB (bool   v, CapContext &c) { helper(c).set( (v!=0),c,0); }
		void validateI (int    v, CapContext &c) { helper(c).set((unsigned char)v,c,1); }
		void validateLL(long64 v, CapContext &c) { helper(c).set((unsigned char)v,c,1); }
		void validateD (double v, CapContext &c) { helper(c).set((unsigned char)v,c,1); }
		void validateB (bool   v, CapContext &c) { helper(c).set( (v!=0),c,1); }

		BaseOCallback(const CallbackToken &n, CapFactory *f): CallBack(n,f) {}
	    virtual ~BaseOCallback() {}; // Only deletable by baseclass destroy method.
	private: // Disallow any copies.
		BaseOCallback(const BaseOCallback&);
		BaseOCallback &operator=(const BaseOCallback&);
 };

 class BaseSCallback : public CallBack {
	protected:
	    typedef CbHelperItf<std::string> CbBase;
	    virtual CbBase &helper(CapContext&) =0;
		void getS     (      std::string &v, CapContext &c) { helper(c).get(v,c); }
		void setS     (const std::string &v, CapContext &c) { helper(c).set(v,c,0); }
		void validateS(const std::string &v, CapContext &c) { helper(c).set(v,c,1); }
		void getSarray     (      ArrayOfString      &v, int i, int l, CapContext &c) { helper(c).getA(v,i,l,c); }
		void setSarray     (const ConstArrayOfString &v, int i, int l, CapContext &c) { helper(c).setA(v,i,l,c,0); }
		void validateSarray(const ConstArrayOfString &v, int i, int l, CapContext &c) { helper(c).setA(v,i,l,c,1); }

		BaseSCallback(const CallbackToken &n, CapFactory *f): CallBack(n,f) {}
	    virtual ~BaseSCallback() {}; // Only deletable by baseclass destroy method.
	private: // Disallow any copies.
		BaseSCallback(const BaseSCallback&);
		BaseSCallback &operator=(const BaseSCallback&);
 };

 class BaseBACallback : public CallBack {
	protected:
	    typedef CbHelperItf<BitArray, const ConstBitArray&, 
			BitArray&, const ConstArrayOfBitArray&, ArrayOfBitArray&> CbBase;
	    virtual CbBase &helper(CapContext&) =0;
		void getBA     (      BitArray      &v, CapContext &c) { helper(c).get(v,c); }
		void setBA     (const ConstBitArray &v, CapContext &c) { helper(c).set(v,c,0); }
		void validateBA(const ConstBitArray &v, CapContext &c) { helper(c).set(v,c,1); }
		void getBAarray     (      ArrayOfBitArray      &v, int i, int l, CapContext &c) { helper(c).getA(v,i,l,c); }
		void setBAarray     (const ConstArrayOfBitArray &v, int i, int l, CapContext &c) { helper(c).setA(v,i,l,c,0); }
		void validateBAarray(const ConstArrayOfBitArray &v, int i, int l, CapContext &c) { helper(c).setA(v,i,l,c,1); }

	    BaseBACallback(const CallbackToken &n, CapFactory *f): CallBack(n,f) {}
	    virtual ~BaseBACallback() {}; // Only deletable by baseclass destroy method.
	private: // Disallow any copies.
		BaseBACallback(const BaseBACallback&);
		BaseBACallback &operator=(const BaseBACallback&);
 };

//-----------------------------------------------------------------------------
template<class DRIVER, class FACTORY>
	class BaseInvokeCallback : public CallBack {
	public:
    //----------------Signature of invoke callback routine.-----------------------
	typedef DRIVER* (FACTORY::*DvrMd)(CapContext &, CallBack*);
	typedef void (DRIVER::*InvkMd) (const Token&, CapContext&);

	protected:
	    void invoke(CapContext &c) { 
			(_getDvr(c)->*_invkMd) (getId(), c);
		}

		BaseInvokeCallback(const CallbackToken &n, FACTORY *f, DvrMd dm, InvkMd in)
			: CallBack(n,f), _factory(f), _dvrMd(dm), _invkMd(in) {
			_methodMask = InvokeType;
		}
	    virtual ~BaseInvokeCallback() {} // Only deletable by baseclass destroy method.

    	FACTORY *_factory;
	    DvrMd    _dvrMd;
	    InvkMd   _invkMd;

		DRIVER *_getDvr(CapContext &ctxt) { return (_factory->*_dvrMd) (ctxt, this); }

	private: // Disallow any copies.
		BaseInvokeCallback(const BaseInvokeCallback&);
		BaseInvokeCallback &operator=(const BaseInvokeCallback&);
};

//-----------------------------------------------------------------------------
template<class DRIVER, class FACTORY>
	class BaseAreaCallback : public CallBack {
	public:
    //----------------Signature of invoke callback routine.-----------------------
	typedef DRIVER* (FACTORY::*DvrMd)(CapContext &, CallBack*);
	typedef void (DRIVER::*SAreaMd) (const Token&, CapContext&, CapContext&);
	typedef const CapRoute::Node *(DRIVER::*GAreaMd) (const Token&, CapContext&, CapContext&);

	protected:
	    void setArea(CapContext &val, CapContext &cxt) { 
			if (_setMd) (_getDvr(cxt)->*_setMd) (getId(), val, cxt);
			else accessErr(SetAreaType, SetAreaType, cxt, false);
		}
	    const CapRoute::Node *getArea(CapContext &val, CapContext &cxt) { 
			if (_getMd) return (_getDvr(cxt)->*_getMd) (getId(), val, cxt);
			return 0;
		}

		BaseAreaCallback(const CallbackToken &n, FACTORY *f, DvrMd dm, SAreaMd sa, GAreaMd ga)
			: CallBack(n,f), _factory(f), _dvrMd(dm), _setMd(sa), _getMd(ga) {
			if (sa) _methodMask |= SetAreaType;
			if (ga) _methodMask |= GetAreaType;
		}
	    virtual ~BaseAreaCallback() {} // Only deletable by baseclass destroy method.

    	FACTORY *_factory;
	    DvrMd    _dvrMd;
	    SAreaMd  _setMd;
	    GAreaMd  _getMd;

		DRIVER *_getDvr(CapContext &ctxt) { return (_factory->*_dvrMd) (ctxt, this); }

	private: // Disallow any copies.
		BaseAreaCallback(const BaseAreaCallback&);
		BaseAreaCallback &operator=(const BaseAreaCallback&);
};

//-----------------------------------------------------------------------------		
//----------------------------------------------------------------------------------------------
 class AnyCbHelperItf {
    public:
	    AnyCbHelperItf() { }
		virtual ~AnyCbHelperItf() {}

		virtual void invoke (CapContext&) =0;
		virtual void setArea(CapContext &value, CapContext&) =0;
		virtual const CapRoute::Node *getArea(CapContext &value, CapContext&) =0;

		virtual void setI (   int, CapContext&, bool) =0;
		virtual void setLL(long64, CapContext&, bool) =0;
		virtual void setD (double, CapContext&, bool) =0;
		virtual void setB (  bool, CapContext&, bool) =0;
		virtual void setO (unsigned char, CapContext&, bool) =0;
		virtual void setS (const std::string&, CapContext&, bool) =0;
		virtual void setBA(const ConstBitArray&, CapContext&, bool) =0;
		virtual void getI (   int&, CapContext&) =0;
		virtual void getLL(long64&, CapContext&) =0;
		virtual void getD (double&, CapContext&) =0;
		virtual void getB (  bool&, CapContext&) =0;
		virtual void getO (unsigned char&, CapContext&) =0;
		virtual void getS (std::string&, CapContext&) =0;
		virtual void getBA(BitArray&, CapContext&) =0;
		virtual void setIarr (const ConstArrayOfInt&,     int,int,CapContext&, bool) =0;
		virtual void setLLarr(const ConstArrayOfLongLong&, int,int,CapContext&, bool) =0;
		virtual void setDarr (const ConstArrayOfDouble&,   int,int,CapContext&, bool) =0;
		virtual void setBarr (const ConstArrayOfBool&,     int,int,CapContext&, bool) =0;
		virtual void setOarr (const ConstArrayOfOctet&,    int,int,CapContext&, bool) =0;
		virtual void setSarr (const ConstArrayOfString&,   int,int,CapContext&, bool) =0;
		virtual void setBAarr(const ConstArrayOfBitArray&,int,int,CapContext&, bool) =0;
		virtual void getIarr (ArrayOfInt&,      int,int,CapContext&) =0;
		virtual void getLLarr(ArrayOfLongLong&,  int,int,CapContext&) =0;
		virtual void getDarr (ArrayOfDouble&,    int,int,CapContext&) =0;
		virtual void getBarr (ArrayOfBool&,      int,int,CapContext&) =0;
		virtual void getOarr (ArrayOfOctet&,     int,int,CapContext&) =0;
		virtual void getSarr (ArrayOfString&,    int,int,CapContext&) =0;
		virtual void getBAarr(ArrayOfBitArray&,int,int,CapContext&) =0;

	private: // Disallow any copies.
		AnyCbHelperItf(AnyCbHelperItf const &);
	    AnyCbHelperItf &operator=(AnyCbHelperItf const &);
 };

template<class DRIVER, class FACTORY>
	class AnyCbHelper : public AnyCbHelperItf {
	public:
	typedef DRIVER* (FACTORY::*DvrMd)(CapContext &, CallBack*);
	typedef void (DRIVER::*InvkMd) (const Token&, CapContext&);
	typedef void (DRIVER::*SAreaMd) (const Token&, CapContext&, CapContext&);
	typedef const CapRoute::Node *(DRIVER::*GAreaMd) (const Token&, CapContext&, CapContext&);
	typedef void (DRIVER::*SIMd) (const Token&,    int, CapContext&, bool);
	typedef void (DRIVER::*SLLMd)(const Token&, long64, CapContext&, bool);
	typedef void (DRIVER::*SDMd) (const Token&, double, CapContext&, bool);
	typedef void (DRIVER::*SBMd) (const Token&,   bool, CapContext&, bool);
	typedef void (DRIVER::*SOMd) (const Token&, unsigned char, CapContext&, bool);
	typedef void (DRIVER::*SSMd) (const Token&, const std::string&, CapContext&, bool);
	typedef void (DRIVER::*SBAMd)(const Token&, const ConstBitArray&, CapContext&, bool);
	typedef void (DRIVER::*GIMd) (const Token&,    int&, CapContext&);
	typedef void (DRIVER::*GLLMd)(const Token&, long64&, CapContext&);
	typedef void (DRIVER::*GDMd) (const Token&, double&, CapContext&);
	typedef void (DRIVER::*GBMd) (const Token&,   bool&, CapContext&);
	typedef void (DRIVER::*GOMd) (const Token&, unsigned char&, CapContext&);
	typedef void (DRIVER::*GSMd) (const Token&, std::string&, CapContext&);
	typedef void (DRIVER::*GBAMd)(const Token&, BitArray&, CapContext&);
	typedef void (DRIVER::*SaIMd) (const Token&, const ConstArrayOfInt&,      int, int, CapContext&, bool);
	typedef void (DRIVER::*SaLLMd)(const Token&, const ConstArrayOfLongLong&, int, int, CapContext&, bool);
	typedef void (DRIVER::*SaDMd) (const Token&, const ConstArrayOfDouble&,   int, int, CapContext&, bool);
	typedef void (DRIVER::*SaBMd) (const Token&, const ConstArrayOfBool&,     int, int, CapContext&, bool);
	typedef void (DRIVER::*SaOMd) (const Token&, const ConstArrayOfOctet&,    int, int, CapContext&, bool);
	typedef void (DRIVER::*SaSMd) (const Token&, const ConstArrayOfString&,   int, int, CapContext&, bool);
	typedef void (DRIVER::*SaBAMd)(const Token&, const ConstArrayOfBitArray&, int, int, CapContext&, bool);
	typedef void (DRIVER::*GaIMd) (const Token&, ArrayOfInt&,      int, int, CapContext&);
	typedef void (DRIVER::*GaLLMd)(const Token&, ArrayOfLongLong&, int, int, CapContext&);
	typedef void (DRIVER::*GaDMd) (const Token&, ArrayOfDouble&,   int, int, CapContext&);
	typedef void (DRIVER::*GaBMd) (const Token&, ArrayOfBool&,     int, int, CapContext&);
	typedef void (DRIVER::*GaOMd) (const Token&, ArrayOfOctet&,    int, int, CapContext&);
	typedef void (DRIVER::*GaSMd) (const Token&, ArrayOfString&,   int, int, CapContext&);
	typedef void (DRIVER::*GaBAMd)(const Token&, ArrayOfBitArray&, int, int, CapContext&);

	AnyCbHelper(FACTORY *f, DvrMd dm): _msk(0), _hcb(0), _factory(f), _dvrMd(dm),
		_inM(0), _saM(0),
		_ssI(0), _ssLL(0), _ssD(0), _ssB(0), _ssO(0), _ssS(0), _ssBA(0), 
		_gsI(0), _gsLL(0), _gsD(0), _gsB(0), _gsO(0), _gsS(0), _gsBA(0),
		_saI(0), _saLL(0), _saD(0), _saB(0), _saO(0), _saS(0), _saBA(0), 
		_gaI(0), _gaLL(0), _gaD(0), _gaB(0), _gaO(0), _gaS(0), _gaBA(0) {
	}
	virtual ~AnyCbHelper() {} 

	void setCB(CallBack *c) { _hcb = c; }

	unsigned int addInvoke (InvkMd in) {
		_inM = in; _msk |= CallBack::InvokeType;  return CallBack::InvokeType; }
	unsigned int addArea(SAreaMd sa, GAreaMd ga) {
		unsigned int msk(0);
		if (sa) { _saM = sa; msk |= CallBack::SetAreaType; }
		if (ga) { _gaM = ga; msk |= CallBack::GetAreaType; }
		_msk |= msk; return msk; }

	unsigned int addI (SIMd  ss, GIMd  gs, SaIMd  sa, GaIMd  ga) {
		unsigned int msk(0);
		if (ss) { _ssI  = ss; msk |= 0x00000001; }
		if (gs) { _gsI  = gs; msk |= 0x00000100; }
		if (sa) { _saI  = sa; msk |= 0x00010000; }
		if (ga) { _gaI  = ga; msk |= 0x01000000; } 
	    _msk |= msk; return msk; }
	unsigned int addLL(SLLMd ss, GLLMd gs, SaLLMd sa, GaLLMd ga) {
		unsigned int msk(0);
		if (ss) { _ssLL = ss; msk |= 0x00000002; }
		if (gs) { _gsLL = gs; msk |= 0x00000200; }
		if (sa) { _saLL = sa; msk |= 0x00020000; }
		if (ga) { _gaLL = ga; msk |= 0x02000000; } 
	    _msk |= msk; return msk; }
	unsigned int addD (SDMd  ss, GDMd  gs, SaDMd  sa, GaDMd  ga) {
		unsigned int msk(0);
		if (ss) { _ssD  = ss; msk |= 0x00000004; }
		if (gs) { _gsD  = gs; msk |= 0x00000400; }
		if (sa) { _saD  = sa; msk |= 0x00040000; }
		if (ga) { _gaD  = ga; msk |= 0x04000000; }
	    _msk |= msk; return msk; }
	unsigned int addB (SBMd  ss, GBMd  gs, SaBMd  sa, GaBMd  ga) {
		unsigned int msk(0);
		if (ss) { _ssB  = ss; msk |= 0x00000008; }
		if (gs) { _gsB  = gs; msk |= 0x00000800; }
		if (sa) { _saB  = sa; msk |= 0x00080000; }
		if (ga) { _gaB  = ga; msk |= 0x08000000; }
	    _msk |= msk; return msk; }
	unsigned int addO (SOMd  ss, GOMd  gs, SaOMd  sa, GaOMd  ga) {
		unsigned int msk(0);
		if (ss) { _ssO  = ss; msk |= 0x00000010; }
		if (gs) { _gsO  = gs; msk |= 0x00001000; }
		if (sa) { _saO  = sa; msk |= 0x00100000; }
		if (ga) { _gaO  = ga; msk |= 0x10000000; }
	    _msk |= msk; return msk; }
	unsigned int addS (SSMd  ss, GSMd  gs, SaSMd  sa, GaSMd  ga) {
		unsigned int msk(0);
		if (ss) { _ssS  = ss; msk |= 0x00000020; }
		if (gs) { _gsS  = gs; msk |= 0x00002000; }
		if (sa) { _saS  = sa; msk |= 0x00200000; }
		if (ga) { _gaS  = ga; msk |= 0x20000000; }
	    _msk |= msk; return msk; }
	unsigned int addBA(SBAMd ss, GBAMd gs, SaBAMd sa, GaBAMd ga) {
		unsigned int msk(0);
		if (ss) { _ssBA = ss; msk |= 0x00000040; }
		if (gs) { _gsBA = gs; msk |= 0x00004000; }
		if (sa) { _saBA = sa; msk |= 0x00400000; }
		if (ga) { _gaBA = ga; msk |= 0x40000000; }
	    _msk |= msk; return msk; }

	protected:
		unsigned int _msk;
	    CallBack *_hcb;
	    FACTORY *_factory;
		DvrMd    _dvrMd;
		InvkMd   _inM; SAreaMd _saM; GAreaMd _gaM;
		SIMd  _ssI; SLLMd  _ssLL; SDMd  _ssD; SBMd  _ssB; SOMd  _ssO; SSMd  _ssS; SBAMd  _ssBA;
		GIMd  _gsI; GLLMd  _gsLL; GDMd  _gsD; GBMd  _gsB; GOMd  _gsO; GSMd  _gsS; GBAMd  _gsBA;
		SaIMd _saI; SaLLMd _saLL; SaDMd _saD; SaBMd _saB; SaOMd _saO; SaSMd _saS; SaBAMd _saBA;
		GaIMd _gaI; GaLLMd _gaLL; GaDMd _gaD; GaBMd _gaB; GaOMd _gaO; GaSMd _gaS; GaBAMd _gaBA;

    //-----------------------------------------------------------------------------
    DRIVER *_getDvr(CapContext &ctxt) { return (_factory->*_dvrMd) (ctxt, _hcb); }
    //-----------------------------------------------------------------------------	
	void invoke(CapContext &ctxt) { 
		if (_inM) (_getDvr(ctxt)->*_inM) (_hcb->getId(), ctxt);
		else _hcb->accessErr(CallBack::InvokeType, CallBack::InvokeType, ctxt, false);
	}
	void setArea(CapContext &value, CapContext &ctxt) { 
		if (_saM) (_getDvr(ctxt)->*_saM) (_hcb->getId(), value, ctxt);
		else _hcb->accessErr(CallBack::SetAreaType, CallBack::SetAreaType, ctxt, false);
	}
	const CapRoute::Node *getArea(CapContext &value, CapContext &ctxt) { 
		if (_gaM) return (_getDvr(ctxt)->*_gaM) (_hcb->getId(), value, ctxt);
		return 0;
	}

	void setI (int val, CapContext &ctxt, bool vflg) {
		if     (_ssI) (_getDvr(ctxt)->*_ssI) (_hcb->getId(),       val, ctxt, vflg);
		else if(_ssLL)(_getDvr(ctxt)->*_ssLL)(_hcb->getId(),       val, ctxt, vflg);
		else if(_ssD) (_getDvr(ctxt)->*_ssD) (_hcb->getId(),       val, ctxt, vflg);
		else if(_ssB) (_getDvr(ctxt)->*_ssB) (_hcb->getId(),  (val!=0), ctxt, vflg);
		else if(_ssO) (_getDvr(ctxt)->*_ssO) (_hcb->getId(), (unsigned char)val, ctxt, vflg);
		else _hcb->accessErr(CallBack::IType, CallBack::SetSMask, ctxt, vflg);
	}
	void setLL(long64 val, CapContext &ctxt, bool vflg) {
		if     (_ssLL)(_getDvr(ctxt)->*_ssLL)(_hcb->getId(),         val, ctxt, vflg);
		else if(_ssI) (_getDvr(ctxt)->*_ssI) (_hcb->getId(),    (int)val, ctxt, vflg);
		else if(_ssD) (_getDvr(ctxt)->*_ssD) (_hcb->getId(), (double)val, ctxt, vflg);
		else if(_ssB) (_getDvr(ctxt)->*_ssB) (_hcb->getId(),    (val!=0), ctxt, vflg);
		else if(_ssO) (_getDvr(ctxt)->*_ssO) (_hcb->getId(), (unsigned char)val, ctxt, vflg);
		else _hcb->accessErr(CallBack::LLType, CallBack::SetSMask, ctxt, vflg);
	}
	void setD (double val, CapContext &ctxt, bool vflg) {
		if     (_ssD) (_getDvr(ctxt)->*_ssD) (_hcb->getId(),         val, ctxt, vflg);
		else if(_ssI) (_getDvr(ctxt)->*_ssI) (_hcb->getId(),    (int)val, ctxt, vflg);
		else if(_ssLL)(_getDvr(ctxt)->*_ssLL)(_hcb->getId(), (long64)val, ctxt, vflg);
		else if(_ssB) (_getDvr(ctxt)->*_ssB) (_hcb->getId(), !RealValue(val).isZero(), ctxt, vflg);
		else if(_ssO) (_getDvr(ctxt)->*_ssO) (_hcb->getId(), (unsigned char)val, ctxt, vflg);
		else _hcb->accessErr(CallBack::DType, CallBack::SetSMask, ctxt, vflg);
	}
	void setB (bool val, CapContext &ctxt, bool vflg) {
		if     (_ssB) (_getDvr(ctxt)->*_ssB) (_hcb->getId(), val, ctxt, vflg);
		else if(_ssI) (_getDvr(ctxt)->*_ssI) (_hcb->getId(), val, ctxt, vflg);
		else if(_ssLL)(_getDvr(ctxt)->*_ssLL)(_hcb->getId(), val, ctxt, vflg);
		else if(_ssD) (_getDvr(ctxt)->*_ssD) (_hcb->getId(), val, ctxt, vflg);
		else if(_ssO) (_getDvr(ctxt)->*_ssO) (_hcb->getId(), val, ctxt, vflg);
		else _hcb->accessErr(CallBack::BType, CallBack::SetSMask, ctxt, vflg);
	}
	void setO (unsigned char val, CapContext &ctxt, bool vflg) {
		if     (_ssO) (_getDvr(ctxt)->*_ssO) (_hcb->getId(),      val, ctxt, vflg);
		else if(_ssI) (_getDvr(ctxt)->*_ssI) (_hcb->getId(),      val, ctxt, vflg);
		else if(_ssLL)(_getDvr(ctxt)->*_ssLL)(_hcb->getId(),      val, ctxt, vflg);
		else if(_ssD) (_getDvr(ctxt)->*_ssD) (_hcb->getId(),      val, ctxt, vflg);
		else if(_ssB) (_getDvr(ctxt)->*_ssB) (_hcb->getId(), (val!=0), ctxt, vflg);
		else _hcb->accessErr(CallBack::OType, CallBack::SetSMask, ctxt, vflg);
	}
	void setS (const std::string &val, CapContext &ctxt, bool vflg) {
		if      (_ssS) (_getDvr(ctxt)->*_ssS) (_hcb->getId(), val, ctxt, vflg);
		else if (_ssB) (_getDvr(ctxt)->*_ssB) (_hcb->getId(), _hcb->translateStoB(val,ctxt), ctxt, vflg);
		else _hcb->accessErr(CallBack::SType, CallBack::SetSMask, ctxt, vflg);
	}
	void setBA(const ConstBitArray &val, CapContext &ctxt, bool vflg) {
		if (_ssBA)(_getDvr(ctxt)->*_ssBA)(_hcb->getId(), val, ctxt, vflg);
		else _hcb->accessErr(CallBack::BAType, CallBack::SetSMask, ctxt, vflg);
	}
    //-----------------------------------------------------------------------------	
	void getI (int &val, CapContext &ctxt) {
		if     (_gsI) {           (_getDvr(ctxt)->*_gsI) (_hcb->getId(), val, ctxt);                }
		else if(_gsLL){ long64 t; (_getDvr(ctxt)->*_gsLL)(_hcb->getId(),   t, ctxt); val = (int)t; }
		else if(_gsD) { double t; (_getDvr(ctxt)->*_gsD) (_hcb->getId(),   t, ctxt); val = (int)t; }
		else if(_gsB) {   bool t; (_getDvr(ctxt)->*_gsB) (_hcb->getId(),   t, ctxt); val =      t; }
		else if(_gsO) { unsigned char t; (_getDvr(ctxt)->*_gsO) (_hcb->getId(), t, ctxt); val = t; }
		else _hcb->accessErr(CallBack::IType, CallBack::GetSMask, ctxt);
	}
	void getLL(long64 &val, CapContext &ctxt) {
		if     (_gsLL){           (_getDvr(ctxt)->*_gsLL)(_hcb->getId(), val, ctxt);                  }
		else if(_gsI) {    int t; (_getDvr(ctxt)->*_gsI) (_hcb->getId(),   t, ctxt); val =         t; }
		else if(_gsD) { double t; (_getDvr(ctxt)->*_gsD) (_hcb->getId(),   t, ctxt); val = (long64)t; }
		else if(_gsB) {   bool t; (_getDvr(ctxt)->*_gsB) (_hcb->getId(),   t, ctxt); val =         t; }
		else if(_gsO) { unsigned char t; (_getDvr(ctxt)->*_gsO) (_hcb->getId(),   t, ctxt); val =  t; }
		else _hcb->accessErr(CallBack::LLType, CallBack::GetSMask, ctxt);
	}
	void getD (double &val, CapContext &ctxt) {
		if     (_gsD) {           (_getDvr(ctxt)->*_gsD) (_hcb->getId(), val, ctxt);                  }
		else if(_gsI) {    int t; (_getDvr(ctxt)->*_gsI) (_hcb->getId(),   t, ctxt); val =         t; }
		else if(_gsLL){ long64 t; (_getDvr(ctxt)->*_gsLL)(_hcb->getId(),   t, ctxt); val = (double)t; }
		else if(_gsB) {   bool t; (_getDvr(ctxt)->*_gsB) (_hcb->getId(),   t, ctxt); val =         t; }
		else if(_gsO) { unsigned char t; (_getDvr(ctxt)->*_gsO) (_hcb->getId(),   t, ctxt); val =  t; }
		else _hcb->accessErr(CallBack::DType, CallBack::GetSMask, ctxt);
	}
	void getB (bool &val, CapContext &ctxt) {
		if     (_gsB) {           (_getDvr(ctxt)->*_gsB) (_hcb->getId(), val, ctxt);                 }
		else if(_gsI) {    int t; (_getDvr(ctxt)->*_gsI) (_hcb->getId(),   t, ctxt); val = (t!=0);   }
		else if(_gsLL){ long64 t; (_getDvr(ctxt)->*_gsLL)(_hcb->getId(),   t, ctxt); val = (t!=0);   }
		else if(_gsD) { double t; (_getDvr(ctxt)->*_gsD) (_hcb->getId(),   t, ctxt); val = !RealValue(t).isZero(); }
		else if(_gsO) { unsigned char t; (_getDvr(ctxt)->*_gsO) (_hcb->getId(),   t, ctxt); val = (t!=0); }
		else _hcb->accessErr(CallBack::BType, CallBack::GetSMask, ctxt);
	}
	void getO (unsigned char &val, CapContext &ctxt) {
		if     (_gsO) {           (_getDvr(ctxt)->*_gsO) (_hcb->getId(), val, ctxt);                }
		else if(_gsI) {    int t; (_getDvr(ctxt)->*_gsI) (_hcb->getId(),   t, ctxt); val = (unsigned char)t; }
		else if(_gsLL){ long64 t; (_getDvr(ctxt)->*_gsLL)(_hcb->getId(),   t, ctxt); val = (unsigned char)t; }
		else if(_gsD) { double t; (_getDvr(ctxt)->*_gsD) (_hcb->getId(),   t, ctxt); val = (unsigned char)t; }
		else if(_gsB) {   bool t; (_getDvr(ctxt)->*_gsB) (_hcb->getId(),   t, ctxt); val = t; }
		else _hcb->accessErr(CallBack::OType, CallBack::GetSMask, ctxt);
	}
	void getS (std::string &val, CapContext &ctxt) {
		if      (_gsS) {         (_getDvr(ctxt)->*_gsS) (_hcb->getId(), val, ctxt); }
		else if (_gsB) { bool t; (_getDvr(ctxt)->*_gsB) (_hcb->getId(),   t, ctxt); val = _hcb->translateBtoS(t,ctxt); }
		else _hcb->accessErr(CallBack::SType, CallBack::GetSMask, ctxt);
	}
	void getBA(BitArray &val, CapContext &ctxt) {
		if (_gsBA)(_getDvr(ctxt)->*_gsBA)(_hcb->getId(), val, ctxt);
		else _hcb->accessErr(CallBack::BAType, CallBack::GetSMask, ctxt);
	}
    //-----------------------------------------------------------------------------	
	void setIarr(const ConstArrayOfInt &val,int i,int l,CapContext &ctxt, bool vflg) {
		if (_saI) (_getDvr(ctxt)->*_saI) (_hcb->getId(), val,i,l,ctxt,vflg);
		else _hcb->accessErr(CallBack::IType, CallBack::SetAMask, ctxt, vflg);
	}
	void setLLarr(const ConstArrayOfLongLong &val,int i,int l,CapContext &ctxt, bool vflg) {
		if (_saLL)(_getDvr(ctxt)->*_saLL)(_hcb->getId(), val,i,l,ctxt,vflg);
		else _hcb->accessErr(CallBack::LLType, CallBack::SetAMask, ctxt, vflg);
	}
	void setDarr(const ConstArrayOfDouble &val,int i,int l,CapContext &ctxt, bool vflg) {
		if (_saD) (_getDvr(ctxt)->*_saD) (_hcb->getId(), val,i,l,ctxt,vflg);
		else _hcb->accessErr(CallBack::DType, CallBack::SetAMask, ctxt, vflg);
	}
	void setBarr(const ConstArrayOfBool &val,int i,int l,CapContext &ctxt, bool vflg) {
		if (_saB) (_getDvr(ctxt)->*_saB) (_hcb->getId(), val,i,l,ctxt,vflg);
		else _hcb->accessErr(CallBack::BType, CallBack::SetAMask, ctxt, vflg);
	}
	void setOarr(const ConstArrayOfOctet &val,int i,int l,CapContext &ctxt, bool vflg) {
		if (_saO) (_getDvr(ctxt)->*_saO) (_hcb->getId(), val,i,l,ctxt,vflg);
		else _hcb->accessErr(CallBack::OType, CallBack::SetAMask, ctxt, vflg);
	}
	void setSarr(const ConstArrayOfString &val,int i,int l,CapContext &ctxt, bool vflg) {
		if (_saS) (_getDvr(ctxt)->*_saS) (_hcb->getId(), val,i,l,ctxt,vflg);
		else _hcb->accessErr(CallBack::IType, CallBack::SetAMask, ctxt, vflg);
	}
	void setBAarr(const ConstArrayOfBitArray &val,int i,int l,CapContext &ctxt, bool vflg) {
		if (_saBA)(_getDvr(ctxt)->*_saBA) (_hcb->getId(), val,i,l,ctxt,vflg);
		else _hcb->accessErr(CallBack::BAType, CallBack::SetAMask, ctxt, vflg);
	}
    //-----------------------------------------------------------------------------	
	void getIarr(ArrayOfInt &val,int i,int l,CapContext &ctxt) { 
		if (_gaI) (_getDvr(ctxt)->*_gaI) (_hcb->getId(), val,i,l,ctxt);
		else _hcb->accessErr(CallBack::IType, CallBack::GetAMask, ctxt);
	}
	void getLLarr(ArrayOfLongLong &val,int i,int l,CapContext &ctxt) { 
		if (_gaLL)(_getDvr(ctxt)->*_gaLL) (_hcb->getId(), val,i,l,ctxt);
		else _hcb->accessErr(CallBack::LLType, CallBack::GetAMask, ctxt);
	}
	void getDarr(ArrayOfDouble &val,int i,int l,CapContext &ctxt) { 
		if (_gaD) (_getDvr(ctxt)->*_gaD) (_hcb->getId(), val,i,l,ctxt);
		else _hcb->accessErr(CallBack::DType, CallBack::GetAMask, ctxt);
	}
	void getBarr(ArrayOfBool &val,int i,int l,CapContext &ctxt) { 
		if (_gaB) (_getDvr(ctxt)->*_gaB) (_hcb->getId(), val,i,l,ctxt);
		else _hcb->accessErr(CallBack::BType, CallBack::GetAMask, ctxt);
	}
	void getOarr(ArrayOfOctet &val,int i,int l,CapContext &ctxt) { 
		if (_gaO) (_getDvr(ctxt)->*_gaO) (_hcb->getId(), val,i,l,ctxt);
		else _hcb->accessErr(CallBack::OType, CallBack::GetAMask, ctxt);
	}
	void getSarr(ArrayOfString &val,int i,int l,CapContext &ctxt) { 
		if (_gaS) (_getDvr(ctxt)->*_gaS) (_hcb->getId(), val,i,l,ctxt);
		else _hcb->accessErr(CallBack::IType, CallBack::GetAMask, ctxt);
	}
	void getBAarr(ArrayOfBitArray &val,int i,int l,CapContext &ctxt) { 
		if (_gaBA)(_getDvr(ctxt)->*_gaBA)(_hcb->getId(), val,i,l,ctxt);
		else _hcb->accessErr(CallBack::BAType, CallBack::GetAMask, ctxt);
	}

	private: // Disallow copies of any kind.
	AnyCbHelper(const AnyCbHelper&);
	AnyCbHelper &operator=(const AnyCbHelper&);
};

 class BaseAnyCallback : public CallBack {
	protected:
	    virtual AnyCbHelperItf &helper(CapContext&) =0;

		void invoke(CapContext &c) { helper(c).invoke(c); }
		void setArea(CapContext &v, CapContext &c) { helper(c).setArea(v,c); }
		const CapRoute::Node *getArea(CapContext &v, CapContext &c) { return helper(c).getArea(v,c); }

	    void getI (   int &v, CapContext &c) { helper(c).getI (v,c); }
		void getLL(long64 &v, CapContext &c) { helper(c).getLL(v,c); }
		void getD (double &v, CapContext &c) { helper(c).getD (v,c); }
		void getB (  bool &v, CapContext &c) { helper(c).getB (v,c); }
		void getO (unsigned char &v, CapContext &c) { helper(c).getO (v,c); }
		void getS (std::string &v, CapContext &c) { helper(c).getS(v,c); }
		void getBA(BitArray &v, CapContext &c) { helper(c).getBA(v,c); }
		void setI (   int v, CapContext &c) { helper(c).setI (v,c,0); }
		void setLL(long64 v, CapContext &c) { helper(c).setLL(v,c,0); }
		void setD (double v, CapContext &c) { helper(c).setD (v,c,0); }
		void setB (  bool v, CapContext &c) { helper(c).setB (v,c,0); }
		void setO (unsigned char v, CapContext &c) { helper(c).setO (v,c,0); }
		void setS (const std::string &v,CapContext &c) { helper(c).setS(v,c,0); }
		void setBA(const ConstBitArray &v, CapContext &c) { helper(c).setBA(v,c,0); }
		void validateI (   int v, CapContext &c) { helper(c).setI (v,c,1); }
		void validateLL(long64 v, CapContext &c) { helper(c).setLL(v,c,1); }
		void validateD (double v, CapContext &c) { helper(c).setD (v,c,1); }
		void validateB (  bool v, CapContext &c) { helper(c).setB (v,c,1); }
		void validateO (unsigned char v, CapContext &c) { helper(c).setO (v,c,1); }
		void validateS (const std::string &v,CapContext &c) { helper(c).setS(v,c,1); }
		void validateBA(const ConstBitArray &v, CapContext &c) { helper(c).setBA(v,c,1); }

		void getIarray (ArrayOfInt      &v,int i,int l,CapContext &c) { helper(c).getIarr (v,i,l,c); }
		void getLLarray(ArrayOfLongLong &v,int i,int l,CapContext &c) { helper(c).getLLarr(v,i,l,c); }
		void getDarray (ArrayOfDouble   &v,int i,int l,CapContext &c) { helper(c).getDarr (v,i,l,c); }
		void getBarray (ArrayOfBool     &v,int i,int l,CapContext &c) { helper(c).getBarr (v,i,l,c); }
		void getOarray (ArrayOfOctet    &v,int i,int l,CapContext &c) { helper(c).getOarr (v,i,l,c); }
		void getSarray (ArrayOfString   &v,int i,int l,CapContext &c) { helper(c).getSarr (v,i,l,c); }
		void getBAarray(ArrayOfBitArray &v,int i,int l,CapContext &c) { helper(c).getBAarr(v,i,l,c); }
		void setIarray (const ConstArrayOfInt      &v,int i,int l,CapContext &c) { helper(c).setIarr (v,i,l,c,0); }
		void setLLarray(const ConstArrayOfLongLong &v,int i,int l,CapContext &c) { helper(c).setLLarr(v,i,l,c,0); }
		void setDarray (const ConstArrayOfDouble   &v,int i,int l,CapContext &c) { helper(c).setDarr (v,i,l,c,0); }
		void setBarray (const ConstArrayOfBool     &v,int i,int l,CapContext &c) { helper(c).setBarr (v,i,l,c,0); }
		void setOarray (const ConstArrayOfOctet    &v,int i,int l,CapContext &c) { helper(c).setOarr (v,i,l,c,0); }
		void setSarray (const ConstArrayOfString   &v,int i,int l,CapContext &c) { helper(c).setSarr (v,i,l,c,0); }
		void setBAarray(const ConstArrayOfBitArray &v,int i,int l,CapContext &c) { helper(c).setBAarr(v,i,l,c,0); }
		void validateIarray (const ConstArrayOfInt      &v,int i,int l,CapContext &c) { helper(c).setIarr (v,i,l,c,1); }
		void validateLLarray(const ConstArrayOfLongLong &v,int i,int l,CapContext &c) { helper(c).setLLarr(v,i,l,c,1); }
		void validateDarray (const ConstArrayOfDouble   &v,int i,int l,CapContext &c) { helper(c).setDarr (v,i,l,c,1); }
		void validateBarray (const ConstArrayOfBool     &v,int i,int l,CapContext &c) { helper(c).setBarr (v,i,l,c,1); }
		void validateOarray (const ConstArrayOfOctet    &v,int i,int l,CapContext &c) { helper(c).setOarr (v,i,l,c,1); }
		void validateSarray (const ConstArrayOfString   &v,int i,int l,CapContext &c) { helper(c).setSarr (v,i,l,c,1); }
		void validateBAarray(const ConstArrayOfBitArray &v,int i,int l,CapContext &c) { helper(c).setBAarr(v,i,l,c,1); }

		BaseAnyCallback(const CallbackToken &n, CapFactory *f): CallBack(n,f) {}
	    virtual ~BaseAnyCallback() {}; // Only deletable by baseclass destroy method.
	private: // Disallow any copies.
		BaseAnyCallback(const BaseAnyCallback&);
		BaseAnyCallback &operator=(const BaseAnyCallback&);
 };
		} 
	}
}
