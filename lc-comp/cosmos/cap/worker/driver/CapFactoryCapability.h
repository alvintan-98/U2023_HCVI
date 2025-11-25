/*************************************************************************\    
* (c) Copyright 2002-2009 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * Cosmos::CapDriverCapability callback registration helper interface.
 *  Used to register Cap callbacks which are on the CapDriver object.
*/
/*
Acknowledgments: Derived from the XTOS ITA::FactoryCapability implementation.
*/

#pragma once

#include "BaseCapability.h"

namespace LTXC
{
	namespace Cosmos {

		//- Int (32bit) callback registration. ----------------------------
		template<class FACTORY>
			class CapFactoryICallback : public CapImpl::BaseICallback {
			typedef CapImpl::CbHelper<FACTORY,FACTORY, int,int,int&> MyCB; MyCB _helper;
			CbBase &helper(CapContext&) { return _helper; }
		protected:
			virtual ~CapFactoryICallback() {}; // Only deletable by baseclass destroy method.
		public:
			CapFactoryICallback(const CapImpl::CallbackToken &n, FACTORY *f,
								typename MyCB::SetMd sm, typename MyCB::GetMd gm, 
								typename MyCB::SetArrMd sam=0, typename MyCB::GetArrMd gam=0)
				: BaseICallback(n,f), _helper(f, &FACTORY::factoryTokenHandler, sm, gm, sam, gam) { 
				_methodMask |= _helper.setCB(this, IType); }
		private: // Disallow any copies.
			CapFactoryICallback(const CapFactoryICallback&);
			CapFactoryICallback &operator=(const CapFactoryICallback&);
		};

		//- LongLong (64bit) callback registration. ------------------------
		template<class FACTORY>
			class CapFactoryLLCallback : public CapImpl::BaseLLCallback {
			typedef CapImpl::CbHelper<FACTORY,FACTORY, long64,long64,long64&> MyCB; MyCB _helper;
			CbBase &helper(CapContext&) { return _helper; }
		protected:
			virtual ~CapFactoryLLCallback() {}; // Only deletable by baseclass destroy method.
		public:
			CapFactoryLLCallback(const CapImpl::CallbackToken &n, FACTORY *f,
								 typename MyCB::SetMd sm, typename MyCB::GetMd gm, 
								 typename MyCB::SetArrMd sam=0, typename MyCB::GetArrMd gam=0)
				: BaseLLCallback(n,f), _helper(f, &FACTORY::factoryTokenHandler, sm, gm, sam, gam) {
				_methodMask |= _helper.setCB(this, LLType); }
		private: // Disallow any copies.
			CapFactoryLLCallback(const CapFactoryLLCallback&);
			CapFactoryLLCallback &operator=(const CapFactoryLLCallback&);
		};

		//- Double callback registration. ----------------------------------
		template<class FACTORY>
			class CapFactoryDCallback : public CapImpl::BaseDCallback {
			typedef CapImpl::CbHelper<FACTORY,FACTORY, double,double,double&> MyCB; MyCB _helper;
			CbBase &helper(CapContext&) { return _helper; }
		protected:
			virtual ~CapFactoryDCallback() {}; // Only deletable by baseclass destroy method.
		public:
			CapFactoryDCallback(const CapImpl::CallbackToken &n, FACTORY *f, 
								typename MyCB::SetMd sm, typename MyCB::GetMd gm,
								typename MyCB::SetArrMd sam=0, typename MyCB::GetArrMd gam=0)
				: BaseDCallback(n,f), _helper(f, &FACTORY::factoryTokenHandler, sm, gm, sam, gam) {
				_methodMask |= _helper.setCB(this, DType); }
		private: // Disallow any copies.
			CapFactoryDCallback(const CapFactoryDCallback&);
			CapFactoryDCallback &operator=(const CapFactoryDCallback&);
		};

		//- Bool (1bit) callback registration. -----------------------------
		template<class FACTORY>
			class CapFactoryBCallback : public CapImpl::BaseBCallback {
			typedef CapImpl::CbHelper<FACTORY,FACTORY, bool,bool,bool&> MyCB; MyCB _helper;
			CbBase &helper(CapContext&) { return _helper; }
		protected:
			virtual ~CapFactoryBCallback() {}; // Only deletable by baseclass destroy method.
		public:
			CapFactoryBCallback(const CapImpl::CallbackToken &n, FACTORY *f, 
								typename MyCB::SetMd sm, typename MyCB::GetMd gm, 
								typename MyCB::SetArrMd sam=0, typename MyCB::GetArrMd gam=0)
				: BaseBCallback(n,f), _helper(f, &FACTORY::factoryTokenHandler, sm, gm, sam, gam) {
				_methodMask |= _helper.setCB(this, BType); }
		private: // Disallow any copies.
			CapFactoryBCallback(const CapFactoryBCallback&);
			CapFactoryBCallback &operator=(const CapFactoryBCallback&);
		};

		//- Octet (8bit) callback registration. ----------------------------
		template<class FACTORY>
			class CapFactoryOCallback : public CapImpl::BaseOCallback {
			typedef CapImpl::CbHelper<FACTORY,FACTORY, unsigned char, unsigned char, unsigned char &> MyCB; MyCB _helper;
			CbBase &helper(CapContext&) { return _helper; }
		protected:
			virtual ~CapFactoryOCallback() {}; // Only deletable by baseclass destroy method.
		public:
			CapFactoryOCallback(const CapImpl::CallbackToken &n, FACTORY *f, 
								typename MyCB::SetMd sm, typename MyCB::GetMd gm, 
								typename MyCB::SetArrMd sam=0, typename MyCB::GetArrMd gam=0)
				: BaseOCallback(n,f), _helper(f, &FACTORY::factoryTokenHandler, sm, gm, sam, gam) {
				_methodMask |= _helper.setCB(this, OType); }
		private: // Disallow any copies.
			CapFactoryOCallback(const CapFactoryOCallback&);
			CapFactoryOCallback &operator=(const CapFactoryOCallback&);
		};

		//- String callback registration. ----------------------------------
		template<class FACTORY>
			class CapFactorySCallback : public CapImpl::BaseSCallback {
			typedef CapImpl::CbHelper<FACTORY,FACTORY, std::string> MyCB; MyCB _helper;
			CbBase &helper(CapContext&) { return _helper; }
		protected:
			virtual ~CapFactorySCallback() {}; // Only deletable by baseclass destroy method.
		public:
			CapFactorySCallback(const CapImpl::CallbackToken &n, FACTORY *f, 
								typename MyCB::SetMd sm, typename MyCB::GetMd gm, 
								typename MyCB::SetArrMd sam=0, typename MyCB::GetArrMd gam=0)
				: BaseSCallback(n,f), _helper(f, &FACTORY::factoryTokenHandler, sm, gm, sam, gam) {
				_methodMask |= _helper.setCB(this, SType); }
		private: // Disallow any copies.
			CapFactorySCallback(const CapFactorySCallback&);
			CapFactorySCallback &operator=(const CapFactorySCallback&);
		};

		//- BitArray callback registration. --------------------------------
		template<class FACTORY>
			class CapFactoryBACallback : public CapImpl::BaseBACallback {
			typedef CapImpl::CbHelper<FACTORY,FACTORY, BitArray, const ConstBitArray&, 
				BitArray&, const ConstArrayOfBitArray&, ArrayOfBitArray&> MyCB;
			MyCB _helper;
			CbBase &helper(CapContext&) { return _helper; }
		protected:
			virtual ~CapFactoryBACallback() {}; // Only deletable by baseclass destroy method.
		public:
			CapFactoryBACallback(const CapImpl::CallbackToken &n, FACTORY *f,
								 typename MyCB::SetMd sm, typename MyCB::GetMd gm, 
								 typename MyCB::SetArrMd sam=0, typename MyCB::GetArrMd gam=0)
				: BaseBACallback(n,f), _helper(f, &FACTORY::factoryTokenHandler, sm, gm, sam, gam) {
				_methodMask |= _helper.setCB(this, BAType); }
		private: // Disallow any copies.
			CapFactoryBACallback(const CapFactoryBACallback&);
			CapFactoryBACallback &operator=(const CapFactoryBACallback&);
		};

		//- Invoke callback. -----------------------------------------------
		template<class FACTORY>
			class CapFactoryInvokeCallback : public CapImpl::BaseInvokeCallback<FACTORY, FACTORY> {
			typedef CapImpl::BaseInvokeCallback<FACTORY,FACTORY> MyBase;
		protected:
			virtual ~CapFactoryInvokeCallback() {}; // Only deletable by baseclass destroy method.
		public:
			CapFactoryInvokeCallback(const CapImpl::CallbackToken &n, FACTORY *c, typename MyBase::InvkMd in)
				: MyBase (n, c, &FACTORY::factoryTokenHandler, in) {}
		private: // Disallow any copies.
			CapFactoryInvokeCallback(const CapFactoryInvokeCallback&);
			CapFactoryInvokeCallback &operator=(const CapFactoryInvokeCallback&);
		};

		//- Set/GetArea callback. -----------------------------------------------
		template<class FACTORY>
			class CapFactoryAreaCallback : public CapImpl::BaseAreaCallback<FACTORY, FACTORY> {
			typedef CapImpl::BaseAreaCallback<FACTORY,FACTORY> MyBase;
		protected:
			virtual ~CapFactoryAreaCallback() {}; // Only deletable by baseclass destroy method.
		public:
			CapFactoryAreaCallback(const CapImpl::CallbackToken &n, FACTORY *c, 
								   typename MyBase::SAreaMd sa, typename MyBase::GAreaMd ga)
				: MyBase (n, c, &FACTORY::factoryTokenHandler, sa, ga) {}
		private: // Disallow any copies.
			CapFactoryAreaCallback(const CapFactoryAreaCallback&);
			CapFactoryAreaCallback &operator=(const CapFactoryAreaCallback&);
		};

		//- Any type handler callback. -------------------------------------
		template<class FACTORY>
			class CapFactoryAnyCallback : public CapImpl::BaseAnyCallback {
			typedef CapImpl::AnyCbHelper<FACTORY,FACTORY> MyCB; MyCB _helper;
			CapImpl::AnyCbHelperItf &helper(CapContext&) { return _helper; }
		protected:
			virtual ~CapFactoryAnyCallback() {} // Only deletable by baseclass destroy method.
		public:
			CapFactoryAnyCallback(const CapImpl::CallbackToken &n, FACTORY *f): 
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
				CapFactoryAnyCallback(const CapFactoryAnyCallback &);
				CapFactoryAnyCallback &operator=(const CapFactoryAnyCallback &);
		};
	}
}
