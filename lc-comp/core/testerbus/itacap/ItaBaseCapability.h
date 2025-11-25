#ifndef _CORE_ITAIMPL_BaseCAPABILITY_HH_
#define _CORE_ITAIMPL_BaseCAPABILITY_HH_
/*************************************************************************\    
* (c) Copyright 2011-2011 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * Cosmos ItaImpl::BaseCapability template for callback registration.
*/
#include "cosmlib/numeric/EngValue.h"
#include "ItaCallBack.h"

namespace LTXC
{
	namespace Core {
		namespace TesterBus {
//----------------------------------------------------------------------------------------------
template<class TYPE, class SET = const TYPE &, class GET = TYPE &, 
	class SETARRAY = const Cosmos::ConstBasicArray<TYPE> &,
	class GETARRAY = Cosmos::BasicArray<TYPE> &>
	class CbHelperItf {
	public:
        CbHelperItf() { }
		virtual ~CbHelperItf() {}
		virtual void set(SET val, ItaContext&, bool)=0;
		virtual void get(GET val, ItaContext&) =0;
		virtual void setA(SETARRAY val, int,int, ItaContext&, bool) =0;
		virtual void getA(GETARRAY val, int,int, ItaContext&) =0;
	private: // Disallow any copies.
		CbHelperItf(CbHelperItf const &);
		CbHelperItf &operator=(CbHelperItf const &);
};

template<class DRIVER, class FACTORY, class TYPE, 
	class SET = const TYPE &, class GET = TYPE &, 
	class SETARRAY = const Cosmos::ConstBasicArray<TYPE> &,
	class GETARRAY = Cosmos::BasicArray<TYPE> &>

	class CbHelper : public CbHelperItf<TYPE,SET,GET,SETARRAY,GETARRAY> {
	public:
        //----------------Signature of callback routines.------------------------------
	    typedef DRIVER* (FACTORY::*DvrMd)(ItaContext &, ItaCallBack*);
	    typedef void (DRIVER::*SetMd) (Cosmos::Token const &, SET, ItaContext &, bool);
	    typedef void (DRIVER::*GetMd) (Cosmos::Token const &, GET, ItaContext &);
	    typedef void (DRIVER::*SetArrMd) (Cosmos::Token const &, SETARRAY, int, int, ItaContext &, bool);
	    typedef void (DRIVER::*GetArrMd) (Cosmos::Token const &, GETARRAY, int, int, ItaContext &);
        //-----------------------------------------------------------------------------

	    CbHelper(FACTORY *f, DvrMd dm, SetMd ss, GetMd gs, SetArrMd sa, GetArrMd ga) 
	        : _msk(0), _hcb(0), _factory(f), _dvrMd(dm), _setMd(ss), _getMd(gs), _setArrMd(sa), _getArrMd(ga) { }
        virtual ~CbHelper() {} 

	    unsigned int setCB(ItaCallBack *c, unsigned int t) { 
			_hcb = c; 
			if (_setMd    != 0) _msk |= (t & (unsigned int) Cosmos::CapImpl::CallBack::SetSMask);
			if (_getMd    != 0) _msk |= (t & (unsigned int) Cosmos::CapImpl::CallBack::GetSMask);
			if (_setArrMd != 0) _msk |= (t & (unsigned int) Cosmos::CapImpl::CallBack::SetAMask);
			if (_getArrMd != 0) _msk |= (t & (unsigned int) Cosmos::CapImpl::CallBack::GetAMask);
			return _msk;
		}

	protected:
	unsigned int _msk;
	ItaCallBack *_hcb;
	FACTORY *_factory;
    DvrMd    _dvrMd;
	SetMd    _setMd;
	GetMd    _getMd;
	SetArrMd _setArrMd;
	GetArrMd _getArrMd;

    //-----------------------------------------------------------------------------
    DRIVER *_getDvr(ItaContext &cxt) { return (_factory->*_dvrMd) (cxt, _hcb); }
    //-----------------------------------------------------------------------------

	void set(SET val, ItaContext &cxt, bool vflg) {
		if (_setMd) (_getDvr(cxt)->*_setMd) (_hcb->getId(), val, cxt, vflg);
		else _hcb->accessErr(_msk, Cosmos::CapImpl::CallBack::SetSMask, cxt, vflg);
	}
	void get(GET val, ItaContext &cxt) {
		if (_getMd) (_getDvr(cxt)->*_getMd) (_hcb->getId(), val, cxt);
		else _hcb->accessErr(_msk, Cosmos::CapImpl::CallBack::GetSMask, cxt);
	}
    //-----------------------------------------------------------------------------	
	void setA(SETARRAY arr, int index, int length, ItaContext &cxt, bool vflg) {
		if (_setArrMd) (_getDvr(cxt)->*_setArrMd) (_hcb->getId(), arr, index, length, cxt, vflg);
		else _hcb->accessErr(_msk, Cosmos::CapImpl::CallBack::SetAMask, cxt, vflg);
	}
	void getA(GETARRAY arr, int index, int length, ItaContext &cxt) {
		if (_getArrMd) (_getDvr(cxt)->*_getArrMd) (_hcb->getId(), arr, index, length, cxt);
		else _hcb->accessErr(_msk, Cosmos::CapImpl::CallBack::GetAMask, cxt);
	}
    //-----------------------------------------------------------------------------		
private: // Disallow any copies.
	CbHelper(CbHelper const &);
    CbHelper &operator=(CbHelper const &);
};

//-----------------------------------------------------------------------------	
 class BaseICallback : public ItaCallBack {
    protected:
	    typedef CbHelperItf<int, int, int&> CbBase;
	    virtual CbBase &helper(ItaContext&) =0;
		void getI(int &v, ItaContext &c) { helper(c).get(v,c); }
		void setI(int  v, ItaContext &c, bool f) { helper(c).set(v,c,f); }
		void getIarray(      Cosmos::ArrayOfInt      &v, int i, int l, ItaContext &c) { helper(c).getA(v,i,l,c); }
		void setIarray(const Cosmos::ConstArrayOfInt &v, int i, int l, ItaContext &c, bool f) { helper(c).setA(v,i,l,c,f); }

		void getLL(Cosmos::long64 &v, ItaContext &c) { int m; helper(c).get(m,c); v=m; }
		void getD (double         &v, ItaContext &c) { int m; helper(c).get(m,c); v=m; }
		void getB (bool           &v, ItaContext &c) { int m; helper(c).get(m,c); v=(m != 0); }
		void getO (unsigned char  &v, ItaContext &c) { int m; helper(c).get(m,c); v=(unsigned char)m; }
		void setLL(Cosmos::long64 v, ItaContext &c, bool f) { helper(c).set((int)v,c,f); }
		void setD (double         v, ItaContext &c, bool f) { helper(c).set((int)v,c,f); }
		void setB (bool           v, ItaContext &c, bool f) { helper(c).set(     v,c,f); }
		void setO (unsigned char  v, ItaContext &c, bool f) { helper(c).set(     v,c,f); }

		BaseICallback(const Cosmos::CapImpl::CallbackToken &n, ItaFactory *f): ItaCallBack(n,f) {}
		virtual ~BaseICallback() {}; // Only deletable by baseclass destroy method.
    private: // Disallow any copies.
		BaseICallback(const BaseICallback&);
		BaseICallback &operator=(const BaseICallback&);
 };

 class BaseLLCallback : public ItaCallBack {
	protected:
	    typedef CbHelperItf<Cosmos::long64, Cosmos::long64, Cosmos::long64&> CbBase;
	    virtual CbBase &helper(ItaContext&) =0;
		void getLL(Cosmos::long64 &v, ItaContext &c) { helper(c).get(v,c); }
		void setLL(Cosmos::long64  v, ItaContext &c, bool f) { helper(c).set(v,c,f); }
		void getLLarray(      Cosmos::ArrayOfLongLong      &v, int i, int l, ItaContext &c) { helper(c).getA(v,i,l,c); }
		void setLLarray(const Cosmos::ConstArrayOfLongLong &v, int i, int l, ItaContext &c, bool f) { helper(c).setA(v,i,l,c,f); }

		void getI(int           &v, ItaContext &c) { Cosmos::long64 m; helper(c).get(m,c); v = (int)m; }
		void getD(double        &v, ItaContext &c) { Cosmos::long64 m; helper(c).get(m,c); v = (double)m; }
		void getB(bool          &v, ItaContext &c) { Cosmos::long64 m; helper(c).get(m,c); v = (m != 0); }
		void getO(unsigned char &v, ItaContext &c) { Cosmos::long64 m; helper(c).get(m,c); v = (unsigned char)m; }
		void setI(int           v, ItaContext &c, bool f) { helper(c).set(                v,c,f); }
		void setD(double        v, ItaContext &c, bool f) { helper(c).set((Cosmos::long64)v,c,f); }
		void setB(bool          v, ItaContext &c, bool f) { helper(c).set(                v,c,f); }
		void setO(unsigned char v, ItaContext &c, bool f) { helper(c).set(                v,c,f); }

		BaseLLCallback(const Cosmos::CapImpl::CallbackToken &n, ItaFactory *f): ItaCallBack(n,f) {}
	    virtual ~BaseLLCallback() {}; // Only deletable by baseclass destroy method.
	private: // Disallow any copies.
		BaseLLCallback(const BaseLLCallback&);
		BaseLLCallback &operator=(const BaseLLCallback&);
 };

 class BaseDCallback : public ItaCallBack {
	protected:
	    typedef CbHelperItf<double, double, double&> CbBase;
	    virtual CbBase &helper(ItaContext&) =0;
		void getD(double &v, ItaContext &c) { helper(c).get(v,c); }
		void setD(double  v, ItaContext &c, bool f) { helper(c).set(v,c,f); }
		void getDarray(      Cosmos::ArrayOfDouble      &v, int i, int l, ItaContext &c) { helper(c).getA(v,i,l,c); }
		void setDarray(const Cosmos::ConstArrayOfDouble &v, int i, int l, ItaContext &c, bool f) { helper(c).setA(v,i,l,c,f); }

		void getI (int            &v, ItaContext &c) { double m; helper(c).get(m,c); v = (int)m; }
		void getLL(Cosmos::long64 &v, ItaContext &c) { double m; helper(c).get(m,c); v = (Cosmos::long64)m; }
		void getB (bool           &v, ItaContext &c) { double m; helper(c).get(m,c); v = !Cosmos::RealValue(m).isZero(); }
		void getO (unsigned char  &v, ItaContext &c) { double m; helper(c).get(m,c); v = (unsigned char)m; }
		void setI (int            v, ItaContext &c, bool f) { helper(c).set(        v,c,f); }
		void setLL(Cosmos::long64 v, ItaContext &c, bool f) { helper(c).set((double)v,c,f); }
		void setB (bool           v, ItaContext &c, bool f) { helper(c).set(        v,c,f); }
		void setO (unsigned char  v, ItaContext &c, bool f) { helper(c).set(        v,c,f); }

	    BaseDCallback(const Cosmos::CapImpl::CallbackToken &n, ItaFactory *f) : ItaCallBack(n,f) {}
	    virtual ~BaseDCallback() {}; // Only deletable by baseclass destroy method.
	private: // Disallow any copies.
		BaseDCallback(const BaseDCallback&);
		BaseDCallback &operator=(const BaseDCallback&);
 };

 class BaseBCallback : public ItaCallBack {
	protected:
	    typedef CbHelperItf<bool, bool, bool&> CbBase;
	    virtual CbBase &helper(ItaContext&) =0;
		void getB(bool &v, ItaContext &c) { helper(c).get(v,c); }
		void setB(bool  v, ItaContext &c, bool f) { helper(c).set(v,c,f); }
		void getBarray(      Cosmos::ArrayOfBool      &v, int i, int l, ItaContext &c) { helper(c).getA(v,i,l,c); }
		void setBarray(const Cosmos::ConstArrayOfBool &v, int i, int l, ItaContext &c, bool f) { helper(c).setA(v,i,l,c,f); }

		void getI (int            &v, ItaContext &c) { bool m; helper(c).get(m,c); v = (m?1:0); }
		void getLL(Cosmos::long64 &v, ItaContext &c) { bool m; helper(c).get(m,c); v = (m?1:0); }
		void getD (double         &v, ItaContext &c) { bool m; helper(c).get(m,c); v = (m?1.0:0.0); }
		void getO (unsigned char  &v, ItaContext &c) { bool m; helper(c).get(m,c); v = (m?1:0); }
		void getS (std::string    &v, ItaContext &c) { bool m; helper(c).get(m,c); v = translateBtoS(m,c); }
		void setI (int                v, ItaContext &c, bool f) { helper(c).set((v!=0),  c,f); }
		void setLL(Cosmos::long64     v, ItaContext &c, bool f) { helper(c).set((v!=0),  c,f); }
		void setD (double             v, ItaContext &c, bool f) { helper(c).set(!Cosmos::RealValue(v).isZero(),c,f); }
		void setO (unsigned char      v, ItaContext &c, bool f) { helper(c).set((v!=0),  c,f); }
		void setS (const std::string &v, ItaContext &c, bool f) { helper(c).set(translateStoB(v,c),c,f); }

		BaseBCallback(const Cosmos::CapImpl::CallbackToken &n, ItaFactory *f): ItaCallBack(n,f) {}
	    virtual ~BaseBCallback() {}; // Only deletable by baseclass destroy method.
	private: // Disallow any copies.
		BaseBCallback(const BaseBCallback&);
		BaseBCallback &operator=(const BaseBCallback&);
 };

 class BaseOCallback : public ItaCallBack {
	protected:
	    typedef CbHelperItf<unsigned char, unsigned char, unsigned char &> CbBase;
	    virtual CbBase &helper(ItaContext&) =0;
		void getO(unsigned char &v, ItaContext &c) { helper(c).get(v,c); }
		void setO(unsigned char  v, ItaContext &c, bool f) { helper(c).set(v,c,f); }
		void getOarray(      Cosmos::ArrayOfOctet      &v, int i, int l, ItaContext &c) { helper(c).getA(v,i,l,c); }
		void setOarray(const Cosmos::ConstArrayOfOctet &v, int i, int l, ItaContext &c, bool f) { helper(c).setA(v,i,l,c,f); }

		void getI (int            &v, ItaContext &c) { unsigned char m; helper(c).get(m,c); v=m; }
		void getLL(Cosmos::long64 &v, ItaContext &c) { unsigned char m; helper(c).get(m,c); v=m; }
		void getD (double         &v, ItaContext &c) { unsigned char m; helper(c).get(m,c); v=m; }
		void getB (bool           &v, ItaContext &c) { unsigned char m; helper(c).get(m,c); v=(m!=0); }
		void setI (int            v, ItaContext &c, bool f) { helper(c).set((unsigned char)v,c,f); }
		void setLL(Cosmos::long64 v, ItaContext &c, bool f) { helper(c).set((unsigned char)v,c,f); }
		void setD (double         v, ItaContext &c, bool f) { helper(c).set((unsigned char)v,c,f); }
		void setB (bool           v, ItaContext &c, bool f) { helper(c).set( (v!=0),c,f); }

		BaseOCallback(const Cosmos::CapImpl::CallbackToken &n, ItaFactory *f): ItaCallBack(n,f) {}
	    virtual ~BaseOCallback() {}; // Only deletable by baseclass destroy method.
	private: // Disallow any copies.
		BaseOCallback(const BaseOCallback&);
		BaseOCallback &operator=(const BaseOCallback&);
 };

 class BaseSCallback : public ItaCallBack {
	protected:
	    typedef CbHelperItf<std::string> CbBase;
	    virtual CbBase &helper(ItaContext&) =0;
		void getS(      std::string &v, ItaContext &c) { helper(c).get(v,c); }
		void setS(const std::string &v, ItaContext &c, bool f) { helper(c).set(v,c,f); }
		void getSarray(      Cosmos::ArrayOfString      &v, int i, int l, ItaContext &c) { helper(c).getA(v,i,l,c); }
		void setSarray(const Cosmos::ConstArrayOfString &v, int i, int l, ItaContext &c, bool f) { helper(c).setA(v,i,l,c,f); }

		BaseSCallback(const Cosmos::CapImpl::CallbackToken &n, ItaFactory *f): ItaCallBack(n,f) {}
	    virtual ~BaseSCallback() {}; // Only deletable by baseclass destroy method.
	private: // Disallow any copies.
		BaseSCallback(const BaseSCallback&);
		BaseSCallback &operator=(const BaseSCallback&);
 };

 class BaseBACallback : public ItaCallBack {
	protected:
	    typedef CbHelperItf<Cosmos::BitArray, const Cosmos::ConstBitArray&, 
			Cosmos::BitArray&, const Cosmos::ConstArrayOfBitArray&, Cosmos::ArrayOfBitArray&> CbBase;
	    virtual CbBase &helper(ItaContext&) =0;
		void getBA(      Cosmos::BitArray      &v, ItaContext &c) { helper(c).get(v,c); }
		void setBA(const Cosmos::ConstBitArray &v, ItaContext &c, bool f) { helper(c).set(v,c,f); }
		void getBAarray(      Cosmos::ArrayOfBitArray      &v, int i, int l, ItaContext &c) { helper(c).getA(v,i,l,c); }
		void setBAarray(const Cosmos::ConstArrayOfBitArray &v, int i, int l, ItaContext &c, bool f) { helper(c).setA(v,i,l,c,f); }

	    BaseBACallback(const Cosmos::CapImpl::CallbackToken &n, ItaFactory *f): ItaCallBack(n,f) {}
	    virtual ~BaseBACallback() {}; // Only deletable by baseclass destroy method.
	private: // Disallow any copies.
		BaseBACallback(const BaseBACallback&);
		BaseBACallback &operator=(const BaseBACallback&);
 };

//-----------------------------------------------------------------------------
template<class DRIVER, class FACTORY>
	class BaseInvokeCallback : public ItaCallBack {
	public:
    //----------------Signature of invoke callback routine.-----------------------
	typedef DRIVER* (FACTORY::*DvrMd)(ItaContext &, ItaCallBack*);
	typedef void (DRIVER::*InvkMd) (const Cosmos::Token&, ItaContext&);

	protected:
	    void invoke(ItaContext &c) { 
			(_getDvr(c)->*_invkMd) (getId(), c);
		}

		BaseInvokeCallback(const Cosmos::CapImpl::CallbackToken &n, FACTORY *f, DvrMd dm, InvkMd in)
			: ItaCallBack(n,f), _factory(f), _dvrMd(dm), _invkMd(in) {
			_methodMask = Cosmos::CapImpl::CallBack::InvokeType;
		}
	    virtual ~BaseInvokeCallback() {} // Only deletable by baseclass destroy method.

    	FACTORY *_factory;
	    DvrMd    _dvrMd;
	    InvkMd   _invkMd;

		DRIVER *_getDvr(ItaContext &cxt) { return (_factory->*_dvrMd) (cxt, this); }

	private: // Disallow any copies.
		BaseInvokeCallback(const BaseInvokeCallback&);
		BaseInvokeCallback &operator=(const BaseInvokeCallback&);
};

//-----------------------------------------------------------------------------
template<class DRIVER, class FACTORY>
	class BaseAreaCallback : public ItaCallBack {
	public:
    //----------------Signature of invoke callback routine.-----------------------
	typedef DRIVER* (FACTORY::*DvrMd)(ItaContext &, ItaCallBack*);
	typedef void (DRIVER::*SAreaMd) (const Cosmos::Token&, ItaContext&, ItaContext&);
	typedef const Cosmos::CapRoute::Node *(DRIVER::*GAreaMd) (const Cosmos::Token&, ItaContext&, ItaContext&);

	protected:
	    void setArea(ItaContext &val, ItaContext &cxt) { 
			if (_setMd) (_getDvr(cxt)->*_setMd) (getId(), val, cxt);
			else accessErr(Cosmos::CapImpl::CallBack::SetAreaType, Cosmos::CapImpl::CallBack::SetAreaType, cxt, false);
		}
	    const Cosmos::CapRoute::Node *getArea(ItaContext &val, ItaContext &cxt) { 
			if (_getMd) return (_getDvr(cxt)->*_getMd) (getId(), val, cxt);
			return 0;
		}

		BaseAreaCallback(const Cosmos::CapImpl::CallbackToken &n, FACTORY *f, DvrMd dm, SAreaMd sa, GAreaMd ga)
			: ItaCallBack(n,f), _factory(f), _dvrMd(dm), _setMd(sa), _getMd(ga) {
			if (sa) _methodMask |= Cosmos::CapImpl::CallBack::SetAreaType;
			if (ga) _methodMask |= Cosmos::CapImpl::CallBack::GetAreaType;
		}
	    virtual ~BaseAreaCallback() {} // Only deletable by baseclass destroy method.

    	FACTORY *_factory;
	    DvrMd    _dvrMd;
	    SAreaMd  _setMd;
	    GAreaMd  _getMd;

		DRIVER *_getDvr(ItaContext &cxt) { return (_factory->*_dvrMd) (cxt, this); }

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

		virtual void invoke (ItaContext&) =0;
		virtual void setArea(ItaContext &value, ItaContext&) =0;
		virtual const Cosmos::CapRoute::Node *getArea(ItaContext &value, ItaContext&) =0;

		virtual void setI (   int, ItaContext&, bool) =0;
		virtual void setLL(Cosmos::long64, ItaContext&, bool) =0;
		virtual void setD (double, ItaContext&, bool) =0;
		virtual void setB (  bool, ItaContext&, bool) =0;
		virtual void setO (unsigned char, ItaContext&, bool) =0;
		virtual void setS (const std::string&, ItaContext&, bool) =0;
		virtual void setBA(const Cosmos::ConstBitArray&, ItaContext&, bool) =0;
		virtual void getI (   int&, ItaContext&) =0;
		virtual void getLL(Cosmos::long64&, ItaContext&) =0;
		virtual void getD (double&, ItaContext&) =0;
		virtual void getB (  bool&, ItaContext&) =0;
		virtual void getO (unsigned char&, ItaContext&) =0;
		virtual void getS (std::string&, ItaContext&) =0;
		virtual void getBA(Cosmos::BitArray&, ItaContext&) =0;
		virtual void setIarr (const Cosmos::ConstArrayOfInt&,     int,int,ItaContext&, bool) =0;
		virtual void setLLarr(const Cosmos::ConstArrayOfLongLong&, int,int,ItaContext&, bool) =0;
		virtual void setDarr (const Cosmos::ConstArrayOfDouble&,   int,int,ItaContext&, bool) =0;
		virtual void setBarr (const Cosmos::ConstArrayOfBool&,     int,int,ItaContext&, bool) =0;
		virtual void setOarr (const Cosmos::ConstArrayOfOctet&,    int,int,ItaContext&, bool) =0;
		virtual void setSarr (const Cosmos::ConstArrayOfString&,   int,int,ItaContext&, bool) =0;
		virtual void setBAarr(const Cosmos::ConstArrayOfBitArray&,int,int,ItaContext&, bool) =0;
		virtual void getIarr (Cosmos::ArrayOfInt&,     int,int,ItaContext&) =0;
		virtual void getLLarr(Cosmos::ArrayOfLongLong&,int,int,ItaContext&) =0;
		virtual void getDarr (Cosmos::ArrayOfDouble&,  int,int,ItaContext&) =0;
		virtual void getBarr (Cosmos::ArrayOfBool&,    int,int,ItaContext&) =0;
		virtual void getOarr (Cosmos::ArrayOfOctet&,   int,int,ItaContext&) =0;
		virtual void getSarr (Cosmos::ArrayOfString&,  int,int,ItaContext&) =0;
		virtual void getBAarr(Cosmos::ArrayOfBitArray&,int,int,ItaContext&) =0;

	private: // Disallow any copies.
		AnyCbHelperItf(AnyCbHelperItf const &);
	    AnyCbHelperItf &operator=(AnyCbHelperItf const &);
 };

template<class DRIVER, class FACTORY>
	class AnyCbHelper : public AnyCbHelperItf {
	public:
	typedef DRIVER* (FACTORY::*DvrMd)(ItaContext &, ItaCallBack*);
	typedef void (DRIVER::*InvkMd) (const Cosmos::Token&, ItaContext&);
	typedef void (DRIVER::*SAreaMd) (const Cosmos::Token&, ItaContext&, ItaContext&);
	typedef const Cosmos::CapRoute::Node *(DRIVER::*GAreaMd) (const Cosmos::Token&, ItaContext&, ItaContext&);
	typedef void (DRIVER::*SIMd) (const Cosmos::Token&,    int, ItaContext&, bool);
	typedef void (DRIVER::*SLLMd)(const Cosmos::Token&, Cosmos::long64, ItaContext&, bool);
	typedef void (DRIVER::*SDMd) (const Cosmos::Token&, double, ItaContext&, bool);
	typedef void (DRIVER::*SBMd) (const Cosmos::Token&,   bool, ItaContext&, bool);
	typedef void (DRIVER::*SOMd) (const Cosmos::Token&, unsigned char, ItaContext&, bool);
	typedef void (DRIVER::*SSMd) (const Cosmos::Token&, const std::string&, ItaContext&, bool);
	typedef void (DRIVER::*SBAMd)(const Cosmos::Token&, const Cosmos::ConstBitArray&, ItaContext&, bool);
	typedef void (DRIVER::*GIMd) (const Cosmos::Token&,    int&, ItaContext&);
	typedef void (DRIVER::*GLLMd)(const Cosmos::Token&, Cosmos::long64&, ItaContext&);
	typedef void (DRIVER::*GDMd) (const Cosmos::Token&, double&, ItaContext&);
	typedef void (DRIVER::*GBMd) (const Cosmos::Token&,   bool&, ItaContext&);
	typedef void (DRIVER::*GOMd) (const Cosmos::Token&, unsigned char&, ItaContext&);
	typedef void (DRIVER::*GSMd) (const Cosmos::Token&, std::string&, ItaContext&);
	typedef void (DRIVER::*GBAMd)(const Cosmos::Token&, Cosmos::BitArray&, ItaContext&);
	typedef void (DRIVER::*SaIMd) (const Cosmos::Token&, const Cosmos::ConstArrayOfInt&,      int, int, ItaContext&, bool);
	typedef void (DRIVER::*SaLLMd)(const Cosmos::Token&, const Cosmos::ConstArrayOfLongLong&, int, int, ItaContext&, bool);
	typedef void (DRIVER::*SaDMd) (const Cosmos::Token&, const Cosmos::ConstArrayOfDouble&,   int, int, ItaContext&, bool);
	typedef void (DRIVER::*SaBMd) (const Cosmos::Token&, const Cosmos::ConstArrayOfBool&,     int, int, ItaContext&, bool);
	typedef void (DRIVER::*SaOMd) (const Cosmos::Token&, const Cosmos::ConstArrayOfOctet&,    int, int, ItaContext&, bool);
	typedef void (DRIVER::*SaSMd) (const Cosmos::Token&, const Cosmos::ConstArrayOfString&,   int, int, ItaContext&, bool);
	typedef void (DRIVER::*SaBAMd)(const Cosmos::Token&, const Cosmos::ConstArrayOfBitArray&, int, int, ItaContext&, bool);
	typedef void (DRIVER::*GaIMd) (const Cosmos::Token&, Cosmos::ArrayOfInt&,      int, int, ItaContext&);
	typedef void (DRIVER::*GaLLMd)(const Cosmos::Token&, Cosmos::ArrayOfLongLong&, int, int, ItaContext&);
	typedef void (DRIVER::*GaDMd) (const Cosmos::Token&, Cosmos::ArrayOfDouble&,   int, int, ItaContext&);
	typedef void (DRIVER::*GaBMd) (const Cosmos::Token&, Cosmos::ArrayOfBool&,     int, int, ItaContext&);
	typedef void (DRIVER::*GaOMd) (const Cosmos::Token&, Cosmos::ArrayOfOctet&,    int, int, ItaContext&);
	typedef void (DRIVER::*GaSMd) (const Cosmos::Token&, Cosmos::ArrayOfString&,   int, int, ItaContext&);
	typedef void (DRIVER::*GaBAMd)(const Cosmos::Token&, Cosmos::ArrayOfBitArray&, int, int, ItaContext&);

	AnyCbHelper(FACTORY *f, DvrMd dm): _msk(0), _hcb(0), _factory(f), _dvrMd(dm),
		_inM(0), _saM(0),
		_ssI(0), _ssLL(0), _ssD(0), _ssB(0), _ssO(0), _ssS(0), _ssBA(0), 
		_gsI(0), _gsLL(0), _gsD(0), _gsB(0), _gsO(0), _gsS(0), _gsBA(0),
		_saI(0), _saLL(0), _saD(0), _saB(0), _saO(0), _saS(0), _saBA(0), 
		_gaI(0), _gaLL(0), _gaD(0), _gaB(0), _gaO(0), _gaS(0), _gaBA(0) {
	}
	virtual ~AnyCbHelper() {} 

	void setCB(ItaCallBack *c) { _hcb = c; }

	unsigned int addInvoke (InvkMd in) {
		_inM = in; _msk |= Cosmos::CapImpl::CallBack::InvokeType;  return Cosmos::CapImpl::CallBack::InvokeType; }
	unsigned int addArea(SAreaMd sa, GAreaMd ga) {
		unsigned int msk(0);
		if (sa) { _saM = sa; msk |= Cosmos::CapImpl::CallBack::SetAreaType; }
		if (ga) { _gaM = ga; msk |= Cosmos::CapImpl::CallBack::GetAreaType; }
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
	    ItaCallBack *_hcb;
	    FACTORY *_factory;
		DvrMd    _dvrMd;
		InvkMd   _inM; SAreaMd _saM; GAreaMd _gaM;
		SIMd  _ssI; SLLMd  _ssLL; SDMd  _ssD; SBMd  _ssB; SOMd  _ssO; SSMd  _ssS; SBAMd  _ssBA;
		GIMd  _gsI; GLLMd  _gsLL; GDMd  _gsD; GBMd  _gsB; GOMd  _gsO; GSMd  _gsS; GBAMd  _gsBA;
		SaIMd _saI; SaLLMd _saLL; SaDMd _saD; SaBMd _saB; SaOMd _saO; SaSMd _saS; SaBAMd _saBA;
		GaIMd _gaI; GaLLMd _gaLL; GaDMd _gaD; GaBMd _gaB; GaOMd _gaO; GaSMd _gaS; GaBAMd _gaBA;

    //-----------------------------------------------------------------------------
    DRIVER *_getDvr(ItaContext &cxt) { return (_factory->*_dvrMd) (cxt, _hcb); }
    //-----------------------------------------------------------------------------	
	void invoke(ItaContext &cxt) { 
		if (_inM) (_getDvr(cxt)->*_inM) (_hcb->getId(), cxt);
		else _hcb->accessErr(Cosmos::CapImpl::CallBack::InvokeType, Cosmos::CapImpl::CallBack::InvokeType, cxt, false);
	}
	void setArea(ItaContext &value, ItaContext &cxt) { 
		if (_saM) (_getDvr(cxt)->*_saM) (_hcb->getId(), value, cxt);
		else _hcb->accessErr(Cosmos::CapImpl::CallBack::SetAreaType, Cosmos::CapImpl::CallBack::SetAreaType, cxt, false);
	}
	const Cosmos::CapRoute::Node *getArea(ItaContext &value, ItaContext &cxt) { 
		if (_gaM) return (_getDvr(cxt)->*_gaM) (_hcb->getId(), value, cxt);
		return 0;
	}

	void setI (int val, ItaContext &cxt, bool vflg) {
		if     (_ssI) (_getDvr(cxt)->*_ssI) (_hcb->getId(),       val, cxt, vflg);
		else if(_ssLL)(_getDvr(cxt)->*_ssLL)(_hcb->getId(),       val, cxt, vflg);
		else if(_ssD) (_getDvr(cxt)->*_ssD) (_hcb->getId(),       val, cxt, vflg);
		else if(_ssB) (_getDvr(cxt)->*_ssB) (_hcb->getId(),  (val!=0), cxt, vflg);
		else if(_ssO) (_getDvr(cxt)->*_ssO) (_hcb->getId(), (unsigned char)val, cxt, vflg);
		else _hcb->accessErr(Cosmos::CapImpl::CallBack::IType, Cosmos::CapImpl::CallBack::SetSMask, cxt, vflg);
	}
	void setLL(Cosmos::long64 val, ItaContext &cxt, bool vflg) {
		if     (_ssLL)(_getDvr(cxt)->*_ssLL)(_hcb->getId(),         val, cxt, vflg);
		else if(_ssI) (_getDvr(cxt)->*_ssI) (_hcb->getId(),    (int)val, cxt, vflg);
		else if(_ssD) (_getDvr(cxt)->*_ssD) (_hcb->getId(), (double)val, cxt, vflg);
		else if(_ssB) (_getDvr(cxt)->*_ssB) (_hcb->getId(),    (val!=0), cxt, vflg);
		else if(_ssO) (_getDvr(cxt)->*_ssO) (_hcb->getId(), (unsigned char)val, cxt, vflg);
		else _hcb->accessErr(Cosmos::CapImpl::CallBack::LLType, Cosmos::CapImpl::CallBack::SetSMask, cxt, vflg);
	}
	void setD (double val, ItaContext &cxt, bool vflg) {
		if     (_ssD) (_getDvr(cxt)->*_ssD) (_hcb->getId(),         val, cxt, vflg);
		else if(_ssI) (_getDvr(cxt)->*_ssI) (_hcb->getId(),    (int)val, cxt, vflg);
		else if(_ssLL)(_getDvr(cxt)->*_ssLL)(_hcb->getId(), (Cosmos::long64)val, cxt, vflg);
		else if(_ssB) (_getDvr(cxt)->*_ssB) (_hcb->getId(), !Cosmos::RealValue(val).isZero(), cxt, vflg);
		else if(_ssO) (_getDvr(cxt)->*_ssO) (_hcb->getId(), (unsigned char)val, cxt, vflg);
		else _hcb->accessErr(Cosmos::CapImpl::CallBack::DType, Cosmos::CapImpl::CallBack::SetSMask, cxt, vflg);
	}
	void setB (bool val, ItaContext &cxt, bool vflg) {
		if     (_ssB) (_getDvr(cxt)->*_ssB) (_hcb->getId(), val, cxt, vflg);
		else if(_ssI) (_getDvr(cxt)->*_ssI) (_hcb->getId(), val, cxt, vflg);
		else if(_ssLL)(_getDvr(cxt)->*_ssLL)(_hcb->getId(), val, cxt, vflg);
		else if(_ssD) (_getDvr(cxt)->*_ssD) (_hcb->getId(), val, cxt, vflg);
		else if(_ssO) (_getDvr(cxt)->*_ssO) (_hcb->getId(), val, cxt, vflg);
		else _hcb->accessErr(Cosmos::CapImpl::CallBack::BType, Cosmos::CapImpl::CallBack::SetSMask, cxt, vflg);
	}
	void setO (unsigned char val, ItaContext &cxt, bool vflg) {
		if     (_ssO) (_getDvr(cxt)->*_ssO) (_hcb->getId(),      val, cxt, vflg);
		else if(_ssI) (_getDvr(cxt)->*_ssI) (_hcb->getId(),      val, cxt, vflg);
		else if(_ssLL)(_getDvr(cxt)->*_ssLL)(_hcb->getId(),      val, cxt, vflg);
		else if(_ssD) (_getDvr(cxt)->*_ssD) (_hcb->getId(),      val, cxt, vflg);
		else if(_ssB) (_getDvr(cxt)->*_ssB) (_hcb->getId(), (val!=0), cxt, vflg);
		else _hcb->accessErr(Cosmos::CapImpl::CallBack::OType, Cosmos::CapImpl::CallBack::SetSMask, cxt, vflg);
	}
	void setS (const std::string &val, ItaContext &cxt, bool vflg) {
		if      (_ssS) (_getDvr(cxt)->*_ssS) (_hcb->getId(), val, cxt, vflg);
		else if (_ssB) (_getDvr(cxt)->*_ssB) (_hcb->getId(), _hcb->translateStoB(val,cxt), cxt, vflg);
		else _hcb->accessErr(Cosmos::CapImpl::CallBack::SType, Cosmos::CapImpl::CallBack::SetSMask, cxt, vflg);
	}
	void setBA(const Cosmos::ConstBitArray &val, ItaContext &cxt, bool vflg) {
		if (_ssBA)(_getDvr(cxt)->*_ssBA)(_hcb->getId(), val, cxt, vflg);
		else _hcb->accessErr(Cosmos::CapImpl::CallBack::BAType, Cosmos::CapImpl::CallBack::SetSMask, cxt, vflg);
	}
    //-----------------------------------------------------------------------------	
	void getI (int &val, ItaContext &cxt) {
		if     (_gsI) {           (_getDvr(cxt)->*_gsI) (_hcb->getId(), val, cxt);                }
		else if(_gsLL){ Cosmos::long64 t; (_getDvr(cxt)->*_gsLL)(_hcb->getId(),   t, cxt); val = (int)t; }
		else if(_gsD) { double t; (_getDvr(cxt)->*_gsD) (_hcb->getId(),   t, cxt); val = (int)t; }
		else if(_gsB) {   bool t; (_getDvr(cxt)->*_gsB) (_hcb->getId(),   t, cxt); val =      t; }
		else if(_gsO) { unsigned char t; (_getDvr(cxt)->*_gsO) (_hcb->getId(), t, cxt); val = t; }
		else _hcb->accessErr(Cosmos::CapImpl::CallBack::IType, Cosmos::CapImpl::CallBack::GetSMask, cxt);
	}
	void getLL(Cosmos::long64 &val, ItaContext &cxt) {
		if     (_gsLL){           (_getDvr(cxt)->*_gsLL)(_hcb->getId(), val, cxt);                  }
		else if(_gsI) {    int t; (_getDvr(cxt)->*_gsI) (_hcb->getId(),   t, cxt); val =         t; }
		else if(_gsD) { double t; (_getDvr(cxt)->*_gsD) (_hcb->getId(),   t, cxt); val = (Cosmos::long64)t; }
		else if(_gsB) {   bool t; (_getDvr(cxt)->*_gsB) (_hcb->getId(),   t, cxt); val =         t; }
		else if(_gsO) { unsigned char t; (_getDvr(cxt)->*_gsO) (_hcb->getId(),   t, cxt); val =  t; }
		else _hcb->accessErr(Cosmos::CapImpl::CallBack::LLType, Cosmos::CapImpl::CallBack::GetSMask, cxt);
	}
	void getD (double &val, ItaContext &cxt) {
		if     (_gsD) {           (_getDvr(cxt)->*_gsD) (_hcb->getId(), val, cxt);                  }
		else if(_gsI) {    int t; (_getDvr(cxt)->*_gsI) (_hcb->getId(),   t, cxt); val =         t; }
		else if(_gsLL){ Cosmos::long64 t; (_getDvr(cxt)->*_gsLL)(_hcb->getId(),   t, cxt); val = (double)t; }
		else if(_gsB) {   bool t; (_getDvr(cxt)->*_gsB) (_hcb->getId(),   t, cxt); val =         t; }
		else if(_gsO) { unsigned char t; (_getDvr(cxt)->*_gsO) (_hcb->getId(),   t, cxt); val =  t; }
		else _hcb->accessErr(Cosmos::CapImpl::CallBack::DType, Cosmos::CapImpl::CallBack::GetSMask, cxt);
	}
	void getB (bool &val, ItaContext &cxt) {
		if     (_gsB) {           (_getDvr(cxt)->*_gsB) (_hcb->getId(), val, cxt);                 }
		else if(_gsI) {    int t; (_getDvr(cxt)->*_gsI) (_hcb->getId(),   t, cxt); val = (t!=0);   }
		else if(_gsLL){ Cosmos::long64 t; (_getDvr(cxt)->*_gsLL)(_hcb->getId(),   t, cxt); val = (t!=0);   }
		else if(_gsD) { double t; (_getDvr(cxt)->*_gsD) (_hcb->getId(),   t, cxt); val = !Cosmos::RealValue(t).isZero(); }
		else if(_gsO) { unsigned char t; (_getDvr(cxt)->*_gsO) (_hcb->getId(),   t, cxt); val = (t!=0); }
		else _hcb->accessErr(Cosmos::CapImpl::CallBack::BType, Cosmos::CapImpl::CallBack::GetSMask, cxt);
	}
	void getO (unsigned char &val, ItaContext &cxt) {
		if     (_gsO) {           (_getDvr(cxt)->*_gsO) (_hcb->getId(), val, cxt);                }
		else if(_gsI) {    int t; (_getDvr(cxt)->*_gsI) (_hcb->getId(),   t, cxt); val = (unsigned char)t; }
		else if(_gsLL){ Cosmos::long64 t; (_getDvr(cxt)->*_gsLL)(_hcb->getId(),   t, cxt); val = (unsigned char)t; }
		else if(_gsD) { double t; (_getDvr(cxt)->*_gsD) (_hcb->getId(),   t, cxt); val = (unsigned char)t; }
		else if(_gsB) {   bool t; (_getDvr(cxt)->*_gsB) (_hcb->getId(),   t, cxt); val = t; }
		else _hcb->accessErr(Cosmos::CapImpl::CallBack::OType, Cosmos::CapImpl::CallBack::GetSMask, cxt);
	}
	void getS (std::string &val, ItaContext &cxt) {
		if      (_gsS) {         (_getDvr(cxt)->*_gsS) (_hcb->getId(), val, cxt); }
		else if (_gsB) { bool t; (_getDvr(cxt)->*_gsB) (_hcb->getId(),   t, cxt); val = _hcb->translateBtoS(t,cxt); }
		else _hcb->accessErr(Cosmos::CapImpl::CallBack::SType, Cosmos::CapImpl::CallBack::GetSMask, cxt);
	}
	void getBA(Cosmos::BitArray &val, ItaContext &cxt) {
		if (_gsBA)(_getDvr(cxt)->*_gsBA)(_hcb->getId(), val, cxt);
		else _hcb->accessErr(Cosmos::CapImpl::CallBack::BAType, Cosmos::CapImpl::CallBack::GetSMask, cxt);
	}
    //-----------------------------------------------------------------------------	
	void setIarr(const Cosmos::ConstArrayOfInt &arr,int i,int l,ItaContext &cxt, bool vflg) {
		if (_saI) (_getDvr(cxt)->*_saI) (_hcb->getId(), arr,i,l,cxt,vflg);
		else _hcb->accessErr(Cosmos::CapImpl::CallBack::IType, Cosmos::CapImpl::CallBack::SetAMask, cxt, vflg);
	}
	void setLLarr(const Cosmos::ConstArrayOfLongLong &arr,int i,int l,ItaContext &cxt, bool vflg) {
		if (_saLL)(_getDvr(cxt)->*_saLL)(_hcb->getId(), arr,i,l,cxt,vflg);
		else _hcb->accessErr(Cosmos::CapImpl::CallBack::LLType, Cosmos::CapImpl::CallBack::SetAMask, cxt, vflg);
	}
	void setDarr(const Cosmos::ConstArrayOfDouble &arr,int i,int l,ItaContext &cxt, bool vflg) {
		if (_saD) (_getDvr(cxt)->*_saD) (_hcb->getId(), arr,i,l,cxt,vflg);
		else _hcb->accessErr(Cosmos::CapImpl::CallBack::DType, Cosmos::CapImpl::CallBack::SetAMask, cxt, vflg);
	}
	void setBarr(const Cosmos::ConstArrayOfBool &arr,int i,int l,ItaContext &cxt, bool vflg) {
		if (_saB) (_getDvr(cxt)->*_saB) (_hcb->getId(), arr,i,l,cxt,vflg);
		else _hcb->accessErr(Cosmos::CapImpl::CallBack::BType, Cosmos::CapImpl::CallBack::SetAMask, cxt, vflg);
	}
	void setOarr(const Cosmos::ConstArrayOfOctet &arr,int i,int l,ItaContext &cxt, bool vflg) {
		if (_saO) (_getDvr(cxt)->*_saO) (_hcb->getId(), arr,i,l,cxt,vflg);
		else _hcb->accessErr(Cosmos::CapImpl::CallBack::OType, Cosmos::CapImpl::CallBack::SetAMask, cxt, vflg);
	}
	void setSarr(const Cosmos::ConstArrayOfString &arr,int i,int l,ItaContext &cxt, bool vflg) {
		if (_saS) (_getDvr(cxt)->*_saS) (_hcb->getId(), arr,i,l,cxt,vflg);
		else _hcb->accessErr(Cosmos::CapImpl::CallBack::IType, Cosmos::CapImpl::CallBack::SetAMask, cxt, vflg);
	}
	void setBAarr(const Cosmos::ConstArrayOfBitArray &arr,int i,int l,ItaContext &cxt, bool vflg) {
		if (_saBA)(_getDvr(cxt)->*_saBA) (_hcb->getId(), arr,i,l,cxt,vflg);
		else _hcb->accessErr(Cosmos::CapImpl::CallBack::BAType, Cosmos::CapImpl::CallBack::SetAMask, cxt, vflg);
	}
    //-----------------------------------------------------------------------------	
	void getIarr(Cosmos::ArrayOfInt &arr,int i,int l,ItaContext &cxt) { 
		if (_gaI) (_getDvr(cxt)->*_gaI) (_hcb->getId(), arr,i,l,cxt);
		else _hcb->accessErr(Cosmos::CapImpl::CallBack::IType, Cosmos::CapImpl::CallBack::GetAMask, cxt);
	}
	void getLLarr(Cosmos::ArrayOfLongLong &arr,int i,int l,ItaContext &cxt) { 
		if (_gaLL)(_getDvr(cxt)->*_gaLL) (_hcb->getId(), arr,i,l,cxt);
		else _hcb->accessErr(Cosmos::CapImpl::CallBack::LLType, Cosmos::CapImpl::CallBack::GetAMask, cxt);
	}
	void getDarr(Cosmos::ArrayOfDouble &arr,int i,int l,ItaContext &cxt) { 
		if (_gaD) (_getDvr(cxt)->*_gaD) (_hcb->getId(), arr,i,l,cxt);
		else _hcb->accessErr(Cosmos::CapImpl::CallBack::DType, Cosmos::CapImpl::CallBack::GetAMask, cxt);
	}
	void getBarr(Cosmos::ArrayOfBool &arr,int i,int l,ItaContext &cxt) { 
		if (_gaB) (_getDvr(cxt)->*_gaB) (_hcb->getId(), arr,i,l,cxt);
		else _hcb->accessErr(Cosmos::CapImpl::CallBack::BType, Cosmos::CapImpl::CallBack::GetAMask, cxt);
	}
	void getOarr(Cosmos::ArrayOfOctet &arr,int i,int l,ItaContext &cxt) { 
		if (_gaO) (_getDvr(cxt)->*_gaO) (_hcb->getId(), arr,i,l,cxt);
		else _hcb->accessErr(Cosmos::CapImpl::CallBack::OType, Cosmos::CapImpl::CallBack::GetAMask, cxt);
	}
	void getSarr(Cosmos::ArrayOfString &arr,int i,int l,ItaContext &cxt) { 
		if (_gaS) (_getDvr(cxt)->*_gaS) (_hcb->getId(), arr,i,l,cxt);
		else _hcb->accessErr(Cosmos::CapImpl::CallBack::IType, Cosmos::CapImpl::CallBack::GetAMask, cxt);
	}
	void getBAarr(Cosmos::ArrayOfBitArray &arr,int i,int l,ItaContext &cxt) { 
		if (_gaBA)(_getDvr(cxt)->*_gaBA)(_hcb->getId(), arr,i,l,cxt);
		else _hcb->accessErr(Cosmos::CapImpl::CallBack::BAType, Cosmos::CapImpl::CallBack::GetAMask, cxt);
	}

	private: // Disallow copies of any kind.
	AnyCbHelper(const AnyCbHelper&);
	AnyCbHelper &operator=(const AnyCbHelper&);
};

 class BaseAnyCallback : public ItaCallBack {
	protected:
	    virtual AnyCbHelperItf &helper(ItaContext&) =0;

		void invoke(ItaContext &c) { helper(c).invoke(c); }
		void setArea(ItaContext &v, ItaContext &c) { helper(c).setArea(v,c); }
		const Cosmos::CapRoute::Node *getArea(ItaContext &v, ItaContext &c) { return helper(c).getArea(v,c); }

	    void getI (   int &v, ItaContext &c) { helper(c).getI (v,c); }
		void getLL(Cosmos::long64 &v, ItaContext &c) { helper(c).getLL(v,c); }
		void getD (double &v, ItaContext &c) { helper(c).getD (v,c); }
		void getB (  bool &v, ItaContext &c) { helper(c).getB (v,c); }
		void getO (unsigned char &v, ItaContext &c) { helper(c).getO (v,c); }
		void getS (std::string &v, ItaContext &c) { helper(c).getS(v,c); }
		void getBA(Cosmos::BitArray &v, ItaContext &c) { helper(c).getBA(v,c); }
		void setI (int v, ItaContext &c, bool f) { helper(c).setI (v,c,f); }
		void setLL(Cosmos::long64 v, ItaContext &c, bool f) { helper(c).setLL(v,c,f); }
		void setD (double v, ItaContext &c, bool f) { helper(c).setD (v,c,f); }
		void setB (bool v, ItaContext &c, bool f) { helper(c).setB (v,c,f); }
		void setO (unsigned char v, ItaContext &c, bool f) { helper(c).setO (v,c,f); }
		void setS (const std::string &v,ItaContext &c, bool f) { helper(c).setS(v,c,f); }
		void setBA(const Cosmos::ConstBitArray &v, ItaContext &c, bool f) { helper(c).setBA(v,c,f); }

		void getIarray (Cosmos::ArrayOfInt      &v,int i,int l,ItaContext &c) { helper(c).getIarr (v,i,l,c); }
		void getLLarray(Cosmos::ArrayOfLongLong &v,int i,int l,ItaContext &c) { helper(c).getLLarr(v,i,l,c); }
		void getDarray (Cosmos::ArrayOfDouble   &v,int i,int l,ItaContext &c) { helper(c).getDarr (v,i,l,c); }
		void getBarray (Cosmos::ArrayOfBool     &v,int i,int l,ItaContext &c) { helper(c).getBarr (v,i,l,c); }
		void getOarray (Cosmos::ArrayOfOctet    &v,int i,int l,ItaContext &c) { helper(c).getOarr (v,i,l,c); }
		void getSarray (Cosmos::ArrayOfString   &v,int i,int l,ItaContext &c) { helper(c).getSarr (v,i,l,c); }
		void getBAarray(Cosmos::ArrayOfBitArray &v,int i,int l,ItaContext &c) { helper(c).getBAarr(v,i,l,c); }
		void setIarray (const Cosmos::ConstArrayOfInt      &v,int i,int l,ItaContext &c, bool f) { helper(c).setIarr (v,i,l,c,f); }
		void setLLarray(const Cosmos::ConstArrayOfLongLong &v,int i,int l,ItaContext &c, bool f) { helper(c).setLLarr(v,i,l,c,f); }
		void setDarray (const Cosmos::ConstArrayOfDouble   &v,int i,int l,ItaContext &c, bool f) { helper(c).setDarr (v,i,l,c,f); }
		void setBarray (const Cosmos::ConstArrayOfBool     &v,int i,int l,ItaContext &c, bool f) { helper(c).setBarr (v,i,l,c,f); }
		void setOarray (const Cosmos::ConstArrayOfOctet    &v,int i,int l,ItaContext &c, bool f) { helper(c).setOarr (v,i,l,c,f); }
		void setSarray (const Cosmos::ConstArrayOfString   &v,int i,int l,ItaContext &c, bool f) { helper(c).setSarr (v,i,l,c,f); }
		void setBAarray(const Cosmos::ConstArrayOfBitArray &v,int i,int l,ItaContext &c, bool f) { helper(c).setBAarr(v,i,l,c,f); }

		BaseAnyCallback(const Cosmos::CapImpl::CallbackToken &n, ItaFactory *f): ItaCallBack(n,f) {}
	    virtual ~BaseAnyCallback() {}; // Only deletable by baseclass destroy method.
	private: // Disallow any copies.
		BaseAnyCallback(const BaseAnyCallback&);
		BaseAnyCallback &operator=(const BaseAnyCallback&);
 };
		} 
	}
}
#endif //_CORE_ITAIMPL_BaseCAPABILITY_HH_
