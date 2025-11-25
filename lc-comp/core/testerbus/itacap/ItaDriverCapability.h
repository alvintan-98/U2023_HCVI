#ifndef _CORE_ITA_DriverCAPABILITY_HH_
#define _CORE_ITA_DriverCAPABILITY_HH_
/*************************************************************************\    
* (c) Copyright 2011-2011 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * Core::ItaDriverCapability callback registration helper interface.
 *  Used to register ITA callbacks which are on the ItaDriver object.
*/
#include "ItaBaseCapability.h"

namespace LTXC
{
	namespace Core {

		//- Int (32bit) callback registration. ----------------------------
		template<class DRIVER, class FACTORY>
			class ItaDriverICallback : public TesterBus::BaseICallback {
			typedef TesterBus::CbHelper<DRIVER,FACTORY, int,int,int&> MyCB; MyCB _helper;
			CbBase &helper(ItaContext&) { return _helper; }
		protected:
			virtual ~ItaDriverICallback() {}; // Only deletable by baseclass destroy method.
		public:
			ItaDriverICallback(const Cosmos::CapImpl::CallbackToken &n, FACTORY *f, 
							   typename MyCB::SetMd sm, typename MyCB::GetMd gm, 
							   typename MyCB::SetArrMd sam=0, typename MyCB::GetArrMd gam=0)
				: BaseICallback(n,f), _helper(f, &FACTORY::driverTokenHandler, sm, gm, sam, gam) {
				_methodMask |= _helper.setCB(this, Cosmos::CapImpl::CallBack::IType); }
		private: // Disallow any copies.
			ItaDriverICallback(const ItaDriverICallback&);
			ItaDriverICallback &operator=(const ItaDriverICallback&);
		};

		//- LongLong (64bit) callback registration. ------------------------
		template<class DRIVER, class FACTORY>
			class ItaDriverLLCallback : public TesterBus::BaseLLCallback {
			typedef TesterBus::CbHelper<DRIVER,FACTORY, Cosmos::long64,Cosmos::long64,Cosmos::long64&> MyCB; MyCB _helper;
			CbBase &helper(ItaContext&) { return _helper; }
		protected:
			virtual ~ItaDriverLLCallback() {}; // Only deletable by baseclass destroy method.
		public:
			ItaDriverLLCallback(const Cosmos::CapImpl::CallbackToken &n, FACTORY *f,
								typename MyCB::SetMd sm, typename MyCB::GetMd gm, 
								typename MyCB::SetArrMd sam=0, typename MyCB::GetArrMd gam=0)
				: BaseLLCallback(n,f), _helper(f, &FACTORY::driverTokenHandler, sm, gm, sam, gam) {
				_methodMask |= _helper.setCB(this, Cosmos::CapImpl::CallBack::LLType); }
		private: // Disallow any copies.
			ItaDriverLLCallback(const ItaDriverLLCallback&);
			ItaDriverLLCallback &operator=(const ItaDriverLLCallback&);
		};

		//- Double callback registration. ----------------------------------
		template<class DRIVER, class FACTORY>
			class ItaDriverDCallback : public TesterBus::BaseDCallback {
			typedef TesterBus::CbHelper<DRIVER,FACTORY, double,double,double&> MyCB; MyCB _helper;
			CbBase &helper(ItaContext&) { return _helper; }
		protected:
			virtual ~ItaDriverDCallback() {}; // Only deletable by baseclass destroy method.
		public:
			ItaDriverDCallback(const Cosmos::CapImpl::CallbackToken &n, FACTORY *f,
							   typename MyCB::SetMd sm, typename MyCB::GetMd gm,
							   typename MyCB::SetArrMd sam=0, typename MyCB::GetArrMd gam=0)
				: BaseDCallback(n,f), _helper(f, &FACTORY::driverTokenHandler, sm, gm, sam, gam) {
				_methodMask |= _helper.setCB(this, Cosmos::CapImpl::CallBack::DType); }
		private: // Disallow any copies.
			ItaDriverDCallback(const ItaDriverDCallback&);
			ItaDriverDCallback &operator=(const ItaDriverDCallback&);
		};

		//- Bool (1bit) callback registration. -----------------------------
		template<class DRIVER, class FACTORY>
			class ItaDriverBCallback : public TesterBus::BaseBCallback {
			typedef TesterBus::CbHelper<DRIVER,FACTORY, bool,bool,bool&> MyCB; MyCB _helper;
			CbBase &helper(ItaContext&) { return _helper; }
		protected:
			virtual ~ItaDriverBCallback() {}; // Only deletable by baseclass destroy method.
		public:
			ItaDriverBCallback(const Cosmos::CapImpl::CallbackToken &n, FACTORY *f,
							   typename MyCB::SetMd sm, typename MyCB::GetMd gm,
							   typename MyCB::SetArrMd sam=0, typename MyCB::GetArrMd gam=0)
				: BaseBCallback(n,f), _helper(f, &FACTORY::driverTokenHandler, sm, gm, sam, gam) {
				_methodMask |= _helper.setCB(this, Cosmos::CapImpl::CallBack::BType); }
		private: // Disallow any copies.
			ItaDriverBCallback(const ItaDriverBCallback&);
			ItaDriverBCallback &operator=(const ItaDriverBCallback&);
		};

		//- Octet (8bit) callback registration. ----------------------------
		template<class DRIVER, class FACTORY>
			class ItaDriverOCallback : public TesterBus::BaseOCallback {
			typedef TesterBus::CbHelper<DRIVER,FACTORY, unsigned char, unsigned char, unsigned char &> MyCB; MyCB _helper;
			CbBase &helper(ItaContext&) { return _helper; }
		protected:
			virtual ~ItaDriverOCallback() {}; // Only deletable by baseclass destroy method.
		public:
			ItaDriverOCallback(const Cosmos::CapImpl::CallbackToken &n, FACTORY *f,
							   typename MyCB::SetMd sm, typename MyCB::GetMd gm,
							   typename MyCB::SetArrMd sam=0, typename MyCB::GetArrMd gam=0)
				: BaseOCallback(n,f), _helper(f, &FACTORY::driverTokenHandler, sm, gm, sam, gam) {
				_methodMask |= _helper.setCB(this, Cosmos::CapImpl::CallBack::OType); }
		private: // Disallow any copies.
			ItaDriverOCallback(const ItaDriverOCallback&);
			ItaDriverOCallback &operator=(const ItaDriverOCallback&);
		};

		//- String callback registration. ----------------------------------
		template<class DRIVER, class FACTORY>
			class ItaDriverSCallback : public TesterBus::BaseSCallback {
			typedef TesterBus::CbHelper<DRIVER,FACTORY, std::string> MyCB; MyCB _helper;
			CbBase &helper(ItaContext&) { return _helper; }
		protected:
			virtual ~ItaDriverSCallback() {}; // Only deletable by baseclass destroy method.
		public:
			ItaDriverSCallback(const Cosmos::CapImpl::CallbackToken &n, FACTORY *f, 
							   typename MyCB::SetMd sm, typename MyCB::GetMd gm, 
							   typename MyCB::SetArrMd sam=0, typename MyCB::GetArrMd gam=0)
				: BaseSCallback(n,f), _helper(f, &FACTORY::driverTokenHandler, sm, gm, sam, gam) {
				_methodMask |= _helper.setCB(this, Cosmos::CapImpl::CallBack::SType); }
		private: // Disallow any copies.
			ItaDriverSCallback(const ItaDriverSCallback&);
			ItaDriverSCallback &operator=(const ItaDriverSCallback&);
		};

		//- BitArray callback registration. --------------------------------
		template<class DRIVER, class FACTORY>
			class ItaDriverBACallback : public TesterBus::BaseBACallback {
			typedef TesterBus::CbHelper<DRIVER,FACTORY, Cosmos::BitArray, const Cosmos::ConstBitArray&, 
				Cosmos::BitArray&, const Cosmos::ConstArrayOfBitArray&, Cosmos::ArrayOfBitArray&> MyCB;
			MyCB _helper;
			CbBase &helper(ItaContext&) { return _helper; }
		protected:
			virtual ~ItaDriverBACallback() {}; // Only deletable by baseclass destroy method.
		public:
			ItaDriverBACallback(const Cosmos::CapImpl::CallbackToken &n, FACTORY *f,
								typename MyCB::SetMd sm, typename MyCB::GetMd gm,
								typename MyCB::SetArrMd sam=0, typename MyCB::GetArrMd gam=0)
				: BaseBACallback(n,f), _helper(f, &FACTORY::driverTokenHandler, sm, gm, sam, gam) {
				_methodMask |= _helper.setCB(this, Cosmos::CapImpl::CallBack::BAType); }
		private: // Disallow any copies.
			ItaDriverBACallback(const ItaDriverBACallback&);
			ItaDriverBACallback &operator=(const ItaDriverBACallback&);
		};

		//- Invoke callback. -----------------------------------------------
		template<class DRIVER, class FACTORY>
			class ItaDriverInvokeCallback : public TesterBus::BaseInvokeCallback<DRIVER, FACTORY> {
			typedef TesterBus::BaseInvokeCallback<DRIVER, FACTORY> MyBase;
		protected:
			virtual ~ItaDriverInvokeCallback() {}; // Only deletable by baseclass destroy method.
		public:
			ItaDriverInvokeCallback(const Cosmos::CapImpl::CallbackToken &n, FACTORY *f, typename MyBase::InvkMd in)
				: MyBase (n, f, &FACTORY::driverTokenHandler, in) {}
		private: // Disallow any copies.
			ItaDriverInvokeCallback(const ItaDriverInvokeCallback&);
			ItaDriverInvokeCallback &operator=(const ItaDriverInvokeCallback&);
		};

		//- Set/GetArea callback. -----------------------------------------------
		template<class DRIVER, class FACTORY>
			class ItaDriverAreaCallback : public TesterBus::BaseAreaCallback<DRIVER, FACTORY> {
			typedef TesterBus::BaseAreaCallback<DRIVER, FACTORY> MyBase;
		protected:
			virtual ~ItaDriverAreaCallback() {}; // Only deletable by baseclass destroy method.
		public:
			ItaDriverAreaCallback(const Cosmos::CapImpl::CallbackToken &n, FACTORY *f, 
								  typename MyBase::SAreaMd sa, typename MyBase::GAreaMd ga)
			    : MyBase (n, f, &FACTORY::driverTokenHandler, sa, ga) {}
		private: // Disallow any copies.
			ItaDriverAreaCallback(const ItaDriverAreaCallback&);
			ItaDriverAreaCallback &operator=(const ItaDriverAreaCallback&);
		};

		//- Any type handler callback. -------------------------------------
		template<class DRIVER, class FACTORY>
			class ItaDriverAnyCallback : public TesterBus::BaseAnyCallback {
			typedef TesterBus::AnyCbHelper<DRIVER,FACTORY> MyCB; MyCB _helper;
			TesterBus::AnyCbHelperItf &helper(ItaContext&) { return _helper; }
		protected:
			virtual ~ItaDriverAnyCallback() {} // Only deletable by baseclass destroy method.
		public:
			ItaDriverAnyCallback(const Cosmos::CapImpl::CallbackToken &n, FACTORY *f): 
				BaseAnyCallback(n,f), _helper(f, &FACTORY::driverTokenHandler) {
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
				ItaDriverAnyCallback(const ItaDriverAnyCallback &);
				ItaDriverAnyCallback &operator=(const ItaDriverAnyCallback &);
		};
	}
}
#endif //_CORE_ITA_DriverCAPABILITY_HH_
