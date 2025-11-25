#ifndef _CORE_ITA_FactoryCAPABILITY_HH_
#define _CORE_ITA_FactoryCAPABILITY_HH_
/*************************************************************************\    
* (c) Copyright 2011-2011 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * Core::ItaFactoryCapability callback registration helper interface.
 *  Used to register ITA callbacks which are on the ItaFactory object.
*/
#include "ItaBaseCapability.h"

namespace LTXC
{
	namespace Core {

		//- Int (32bit) callback registration. ----------------------------
		template<class FACTORY>
			class ItaFactoryICallback : public TesterBus::BaseICallback {
			typedef TesterBus::CbHelper<FACTORY,FACTORY, int,int,int&> MyCB; MyCB _helper;
			CbBase &helper(ItaContext&) { return _helper; }
		protected:
			virtual ~ItaFactoryICallback() {}; // Only deletable by baseclass destroy method.
		public:
			ItaFactoryICallback(const Cosmos::CapImpl::CallbackToken &n, FACTORY *f,
								typename MyCB::SetMd sm, typename MyCB::GetMd gm, 
								typename MyCB::SetArrMd sam=0, typename MyCB::GetArrMd gam=0)
				: BaseICallback(n,f), _helper(f, &FACTORY::factoryTokenHandler, sm, gm, sam, gam) { 
				_methodMask |= _helper.setCB(this, Cosmos::CapImpl::CallBack::IType); }
		private: // Disallow any copies.
			ItaFactoryICallback(const ItaFactoryICallback&);
			ItaFactoryICallback &operator=(const ItaFactoryICallback&);
		};

		//- LongLong (64bit) callback registration. ------------------------
		template<class FACTORY>
			class ItaFactoryLLCallback : public TesterBus::BaseLLCallback {
			typedef TesterBus::CbHelper<FACTORY,FACTORY, Cosmos::long64,Cosmos::long64,Cosmos::long64&> MyCB; MyCB _helper;
			CbBase &helper(ItaContext&) { return _helper; }
		protected:
			virtual ~ItaFactoryLLCallback() {}; // Only deletable by baseclass destroy method.
		public:
			ItaFactoryLLCallback(const Cosmos::CapImpl::CallbackToken &n, FACTORY *f,
								 typename MyCB::SetMd sm, typename MyCB::GetMd gm, 
								 typename MyCB::SetArrMd sam=0, typename MyCB::GetArrMd gam=0)
				: BaseLLCallback(n,f), _helper(f, &FACTORY::factoryTokenHandler, sm, gm, sam, gam) {
				_methodMask |= _helper.setCB(this, Cosmos::CapImpl::CallBack::LLType); }
		private: // Disallow any copies.
			ItaFactoryLLCallback(const ItaFactoryLLCallback&);
			ItaFactoryLLCallback &operator=(const ItaFactoryLLCallback&);
		};

		//- Double callback registration. ----------------------------------
		template<class FACTORY>
			class ItaFactoryDCallback : public TesterBus::BaseDCallback {
			typedef TesterBus::CbHelper<FACTORY,FACTORY, double,double,double&> MyCB; MyCB _helper;
			CbBase &helper(ItaContext&) { return _helper; }
		protected:
			virtual ~ItaFactoryDCallback() {}; // Only deletable by baseclass destroy method.
		public:
			ItaFactoryDCallback(const Cosmos::CapImpl::CallbackToken &n, FACTORY *f, 
								typename MyCB::SetMd sm, typename MyCB::GetMd gm,
								typename MyCB::SetArrMd sam=0, typename MyCB::GetArrMd gam=0)
				: BaseDCallback(n,f), _helper(f, &FACTORY::factoryTokenHandler, sm, gm, sam, gam) {
				_methodMask |= _helper.setCB(this, Cosmos::CapImpl::CallBack::DType); }
		private: // Disallow any copies.
			ItaFactoryDCallback(const ItaFactoryDCallback&);
			ItaFactoryDCallback &operator=(const ItaFactoryDCallback&);
		};

		//- Bool (1bit) callback registration. -----------------------------
		template<class FACTORY>
			class ItaFactoryBCallback : public TesterBus::BaseBCallback {
			typedef TesterBus::CbHelper<FACTORY,FACTORY, bool,bool,bool&> MyCB; MyCB _helper;
			CbBase &helper(ItaContext&) { return _helper; }
		protected:
			virtual ~ItaFactoryBCallback() {}; // Only deletable by baseclass destroy method.
		public:
			ItaFactoryBCallback(const Cosmos::CapImpl::CallbackToken &n, FACTORY *f, 
								typename MyCB::SetMd sm, typename MyCB::GetMd gm, 
								typename MyCB::SetArrMd sam=0, typename MyCB::GetArrMd gam=0)
				: BaseBCallback(n,f), _helper(f, &FACTORY::factoryTokenHandler, sm, gm, sam, gam) {
				_methodMask |= _helper.setCB(this, Cosmos::CapImpl::CallBack::BType); }
		private: // Disallow any copies.
			ItaFactoryBCallback(const ItaFactoryBCallback&);
			ItaFactoryBCallback &operator=(const ItaFactoryBCallback&);
		};

		//- Octet (8bit) callback registration. ----------------------------
		template<class FACTORY>
			class ItaFactoryOCallback : public TesterBus::BaseOCallback {
			typedef TesterBus::CbHelper<FACTORY,FACTORY, unsigned char, unsigned char, unsigned char &> MyCB; MyCB _helper;
			CbBase &helper(ItaContext&) { return _helper; }
		protected:
			virtual ~ItaFactoryOCallback() {}; // Only deletable by baseclass destroy method.
		public:
			ItaFactoryOCallback(const Cosmos::CapImpl::CallbackToken &n, FACTORY *f, 
								typename MyCB::SetMd sm, typename MyCB::GetMd gm, 
								typename MyCB::SetArrMd sam=0, typename MyCB::GetArrMd gam=0)
				: BaseOCallback(n,f), _helper(f, &FACTORY::factoryTokenHandler, sm, gm, sam, gam) {
				_methodMask |= _helper.setCB(this, Cosmos::CapImpl::CallBack::OType); }
		private: // Disallow any copies.
			ItaFactoryOCallback(const ItaFactoryOCallback&);
			ItaFactoryOCallback &operator=(const ItaFactoryOCallback&);
		};

		//- String callback registration. ----------------------------------
		template<class FACTORY>
			class ItaFactorySCallback : public TesterBus::BaseSCallback {
			typedef TesterBus::CbHelper<FACTORY,FACTORY, std::string> MyCB; MyCB _helper;
			CbBase &helper(ItaContext&) { return _helper; }
		protected:
			virtual ~ItaFactorySCallback() {}; // Only deletable by baseclass destroy method.
		public:
			ItaFactorySCallback(const Cosmos::CapImpl::CallbackToken &n, FACTORY *f, 
								typename MyCB::SetMd sm, typename MyCB::GetMd gm, 
								typename MyCB::SetArrMd sam=0, typename MyCB::GetArrMd gam=0)
				: BaseSCallback(n,f), _helper(f, &FACTORY::factoryTokenHandler, sm, gm, sam, gam) {
				_methodMask |= _helper.setCB(this, Cosmos::CapImpl::CallBack::SType); }
		private: // Disallow any copies.
			ItaFactorySCallback(const ItaFactorySCallback&);
			ItaFactorySCallback &operator=(const ItaFactorySCallback&);
		};

		//- BitArray callback registration. --------------------------------
		template<class FACTORY>
			class ItaFactoryBACallback : public TesterBus::BaseBACallback {
			typedef TesterBus::CbHelper<FACTORY,FACTORY, Cosmos::BitArray, const Cosmos::ConstBitArray&, 
				Cosmos::BitArray&, const Cosmos::ConstArrayOfBitArray&, Cosmos::ArrayOfBitArray&> MyCB;
			MyCB _helper;
			CbBase &helper(ItaContext&) { return _helper; }
		protected:
			virtual ~ItaFactoryBACallback() {}; // Only deletable by baseclass destroy method.
		public:
			ItaFactoryBACallback(const Cosmos::CapImpl::CallbackToken &n, FACTORY *f,
								 typename MyCB::SetMd sm, typename MyCB::GetMd gm, 
								 typename MyCB::SetArrMd sam=0, typename MyCB::GetArrMd gam=0)
				: BaseBACallback(n,f), _helper(f, &FACTORY::factoryTokenHandler, sm, gm, sam, gam) {
				_methodMask |= _helper.setCB(this, Cosmos::CapImpl::CallBack::BAType); }
		private: // Disallow any copies.
			ItaFactoryBACallback(const ItaFactoryBACallback&);
			ItaFactoryBACallback &operator=(const ItaFactoryBACallback&);
		};

		//- Invoke callback. -----------------------------------------------
		template<class FACTORY>
			class ItaFactoryInvokeCallback : public TesterBus::BaseInvokeCallback<FACTORY, FACTORY> {
			typedef TesterBus::BaseInvokeCallback<FACTORY,FACTORY> MyBase;
		protected:
			virtual ~ItaFactoryInvokeCallback() {}; // Only deletable by baseclass destroy method.
		public:
			ItaFactoryInvokeCallback(const Cosmos::CapImpl::CallbackToken &n, FACTORY *c, typename MyBase::InvkMd in)
				: MyBase (n, c, &FACTORY::factoryTokenHandler, in) {}
		private: // Disallow any copies.
			ItaFactoryInvokeCallback(const ItaFactoryInvokeCallback&);
			ItaFactoryInvokeCallback &operator=(const ItaFactoryInvokeCallback&);
		};

		//- Set/GetArea callback. -----------------------------------------------
		template<class FACTORY>
			class ItaFactoryAreaCallback : public TesterBus::BaseAreaCallback<FACTORY, FACTORY> {
			typedef TesterBus::BaseAreaCallback<FACTORY,FACTORY> MyBase;
		protected:
			virtual ~ItaFactoryAreaCallback() {}; // Only deletable by baseclass destroy method.
		public:
			ItaFactoryAreaCallback(const Cosmos::CapImpl::CallbackToken &n, FACTORY *c, 
								   typename MyBase::SAreaMd sa, typename MyBase::GAreaMd ga)
				: MyBase (n, c, &FACTORY::factoryTokenHandler, sa, ga) {}
		private: // Disallow any copies.
			ItaFactoryAreaCallback(const ItaFactoryAreaCallback&);
			ItaFactoryAreaCallback &operator=(const ItaFactoryAreaCallback&);
		};

		//- Any type handler callback. -------------------------------------
		template<class FACTORY>
			class ItaFactoryAnyCallback : public TesterBus::BaseAnyCallback {
			typedef TesterBus::AnyCbHelper<FACTORY,FACTORY> MyCB; MyCB _helper;
			TesterBus::AnyCbHelperItf &helper(ItaContext&) { return _helper; }
		protected:
			virtual ~ItaFactoryAnyCallback() {} // Only deletable by baseclass destroy method.
		public:
			ItaFactoryAnyCallback(const Cosmos::CapImpl::CallbackToken &n, FACTORY *f): 
				BaseAnyCallback(n,f), _helper(f, &FACTORY::factoryTokenHandler) {
				_helper.setCB(this); }
				void addInvoke (typename MyCB::InvkMd  in) { _methodMask|=_helper.addInvoke(in); }
				void addArea(typename MyCB::SAreaMd sa, typename MyCB::GAreaMd ga) {
					_methodMask |= _helper.addArea(sa,ga); }
				void addI (typename MyCB::SIMd  ss, typename MyCB::GIMd  gs, 
						   typename MyCB::SaIMd  sa=0, typename MyCB::GaIMd  ga=0) {
					_methodMask |= _helper.addI (ss,gs,sa,ga); }
				void addLL(typename MyCB::SLLMd ss, typename MyCB::GLLMd gs,
						   typename MyCB::SaLLMd sa=0, typename MyCB::GaLLMd ga=0) {
					_methodMask |= _helper.addLL(ss,gs,sa,ga); }
				void addD (typename MyCB::SDMd  ss, typename MyCB::GDMd  gs,
						   typename MyCB::SaDMd  sa=0, typename MyCB::GaDMd  ga=0) {
					_methodMask |= _helper.addD (ss,gs,sa,ga); }
				void addB (typename MyCB::SBMd  ss, typename MyCB::GBMd  gs, 
						   typename MyCB::SaBMd  sa=0, typename MyCB::GaBMd  ga=0) {
					_methodMask |= _helper.addB (ss,gs,sa,ga); }
				void addO (typename MyCB::SOMd  ss, typename MyCB::GOMd  gs, 
						   typename MyCB::SaOMd  sa=0, typename MyCB::GaOMd  ga=0) {
					_methodMask |= _helper.addO (ss,gs,sa,ga); }
				void addS (typename MyCB::SSMd  ss, typename MyCB::GSMd  gs,
						   typename MyCB::SaSMd  sa=0, typename MyCB::GaSMd  ga=0) {
					_methodMask |= _helper.addS (ss,gs,sa,ga); }
				void addBA(typename MyCB::SBAMd ss, typename MyCB::GBAMd gs, 
						   typename MyCB::SaBAMd sa=0, typename MyCB::GaBAMd ga=0) {
					_methodMask |= _helper.addBA(ss,gs,sa,ga); }
		private: // Disallow copies of any kind.
				ItaFactoryAnyCallback(const ItaFactoryAnyCallback &);
				ItaFactoryAnyCallback &operator=(const ItaFactoryAnyCallback &);
		};
	}
}
#endif //_CORE_ITA_FactoryCAPABILITY_HH_
