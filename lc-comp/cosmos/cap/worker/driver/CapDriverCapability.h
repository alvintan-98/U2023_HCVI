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
Acknowledgments: Derived from the XTOS ITA::ContextCapability implementation.
*/

#pragma once

#include "BaseCapability.h"

namespace LTXC
{
	namespace Cosmos {

		//- Int (32bit) callback registration. ----------------------------
		template<class DRIVER, class FACTORY>
			class CapDriverICallback : public CapImpl::BaseICallback {
			typedef CapImpl::CbHelper<DRIVER,FACTORY, int,int,int&> MyCB; MyCB _helper;
			CbBase &helper(CapContext&) { return _helper; }
		protected:
			virtual ~CapDriverICallback() {}; // Only deletable by baseclass destroy method.
		public:
			CapDriverICallback(const CapImpl::CallbackToken &n, FACTORY *f, 
							   typename MyCB::SetMd sm, typename MyCB::GetMd gm, 
							   typename MyCB::SetArrMd sam=0, typename MyCB::GetArrMd gam=0)
				: BaseICallback(n,f), _helper(f, &FACTORY::driverTokenHandler, sm, gm, sam, gam) {
				_methodMask |= _helper.setCB(this, IType); }
		private: // Disallow any copies.
			CapDriverICallback(const CapDriverICallback&);
			CapDriverICallback &operator=(const CapDriverICallback&);
		};

		//- LongLong (64bit) callback registration. ------------------------
		template<class DRIVER, class FACTORY>
			class CapDriverLLCallback : public CapImpl::BaseLLCallback {
			typedef CapImpl::CbHelper<DRIVER,FACTORY, long64,long64,long64&> MyCB; MyCB _helper;
			CbBase &helper(CapContext&) { return _helper; }
		protected:
			virtual ~CapDriverLLCallback() {}; // Only deletable by baseclass destroy method.
		public:
			CapDriverLLCallback(const CapImpl::CallbackToken &n, FACTORY *f,
								typename MyCB::SetMd sm, typename MyCB::GetMd gm, 
								typename MyCB::SetArrMd sam=0, typename MyCB::GetArrMd gam=0)
				: BaseLLCallback(n,f), _helper(f, &FACTORY::driverTokenHandler, sm, gm, sam, gam) {
				_methodMask |= _helper.setCB(this, LLType); }
		private: // Disallow any copies.
			CapDriverLLCallback(const CapDriverLLCallback&);
			CapDriverLLCallback &operator=(const CapDriverLLCallback&);
		};

		//- Double callback registration. ----------------------------------
		template<class DRIVER, class FACTORY>
			class CapDriverDCallback : public CapImpl::BaseDCallback {
			typedef CapImpl::CbHelper<DRIVER,FACTORY, double,double,double&> MyCB; MyCB _helper;
			CbBase &helper(CapContext&) { return _helper; }
		protected:
			virtual ~CapDriverDCallback() {}; // Only deletable by baseclass destroy method.
		public:
			CapDriverDCallback(const CapImpl::CallbackToken &n, FACTORY *f,
							   typename MyCB::SetMd sm, typename MyCB::GetMd gm,
							   typename MyCB::SetArrMd sam=0, typename MyCB::GetArrMd gam=0)
				: BaseDCallback(n,f), _helper(f, &FACTORY::driverTokenHandler, sm, gm, sam, gam) {
				_methodMask |= _helper.setCB(this, DType); }
		private: // Disallow any copies.
			CapDriverDCallback(const CapDriverDCallback&);
			CapDriverDCallback &operator=(const CapDriverDCallback&);
		};

		//- Bool (1bit) callback registration. -----------------------------
		template<class DRIVER, class FACTORY>
			class CapDriverBCallback : public CapImpl::BaseBCallback {
			typedef CapImpl::CbHelper<DRIVER,FACTORY, bool,bool,bool&> MyCB; MyCB _helper;
			CbBase &helper(CapContext&) { return _helper; }
		protected:
			virtual ~CapDriverBCallback() {}; // Only deletable by baseclass destroy method.
		public:
			CapDriverBCallback(const CapImpl::CallbackToken &n, FACTORY *f,
							   typename MyCB::SetMd sm, typename MyCB::GetMd gm,
							   typename MyCB::SetArrMd sam=0, typename MyCB::GetArrMd gam=0)
				: BaseBCallback(n,f), _helper(f, &FACTORY::driverTokenHandler, sm, gm, sam, gam) {
				_methodMask |= _helper.setCB(this, BType); }
		private: // Disallow any copies.
			CapDriverBCallback(const CapDriverBCallback&);
			CapDriverBCallback &operator=(const CapDriverBCallback&);
		};

		//- Octet (8bit) callback registration. ----------------------------
		template<class DRIVER, class FACTORY>
			class CapDriverOCallback : public CapImpl::BaseOCallback {
			typedef CapImpl::CbHelper<DRIVER,FACTORY, unsigned char, unsigned char, unsigned char &> MyCB; MyCB _helper;
			CbBase &helper(CapContext&) { return _helper; }
		protected:
			virtual ~CapDriverOCallback() {}; // Only deletable by baseclass destroy method.
		public:
			CapDriverOCallback(const CapImpl::CallbackToken &n, FACTORY *f,
							   typename MyCB::SetMd sm, typename MyCB::GetMd gm,
							   typename MyCB::SetArrMd sam=0, typename MyCB::GetArrMd gam=0)
				: BaseOCallback(n,f), _helper(f, &FACTORY::driverTokenHandler, sm, gm, sam, gam) {
				_methodMask |= _helper.setCB(this, OType); }
		private: // Disallow any copies.
			CapDriverOCallback(const CapDriverOCallback&);
			CapDriverOCallback &operator=(const CapDriverOCallback&);
		};

		//- String callback registration. ----------------------------------
		template<class DRIVER, class FACTORY>
			class CapDriverSCallback : public CapImpl::BaseSCallback {
			typedef CapImpl::CbHelper<DRIVER,FACTORY, std::string> MyCB; MyCB _helper;
			CbBase &helper(CapContext&) { return _helper; }
		protected:
			virtual ~CapDriverSCallback() {}; // Only deletable by baseclass destroy method.
		public:
			CapDriverSCallback(const CapImpl::CallbackToken &n, FACTORY *f, 
							   typename MyCB::SetMd sm, typename MyCB::GetMd gm, 
							   typename MyCB::SetArrMd sam=0, typename MyCB::GetArrMd gam=0)
				: BaseSCallback(n,f), _helper(f, &FACTORY::driverTokenHandler, sm, gm, sam, gam) {
				_methodMask |= _helper.setCB(this, SType); }
		private: // Disallow any copies.
			CapDriverSCallback(const CapDriverSCallback&);
			CapDriverSCallback &operator=(const CapDriverSCallback&);
		};

		//- BitArray callback registration. --------------------------------
		template<class DRIVER, class FACTORY>
			class CapDriverBACallback : public CapImpl::BaseBACallback {
			typedef CapImpl::CbHelper<DRIVER,FACTORY, BitArray, const ConstBitArray&, 
				BitArray&, const ConstArrayOfBitArray&, ArrayOfBitArray&> MyCB;
			MyCB _helper;
			CbBase &helper(CapContext&) { return _helper; }
		protected:
			virtual ~CapDriverBACallback() {}; // Only deletable by baseclass destroy method.
		public:
			CapDriverBACallback(const CapImpl::CallbackToken &n, FACTORY *f,
								typename MyCB::SetMd sm, typename MyCB::GetMd gm,
								typename MyCB::SetArrMd sam=0, typename MyCB::GetArrMd gam=0)
				: BaseBACallback(n,f), _helper(f, &FACTORY::driverTokenHandler, sm, gm, sam, gam) {
				_methodMask |= _helper.setCB(this, BAType); }
		private: // Disallow any copies.
			CapDriverBACallback(const CapDriverBACallback&);
			CapDriverBACallback &operator=(const CapDriverBACallback&);
		};

		//- Invoke callback. -----------------------------------------------
		template<class DRIVER, class FACTORY>
			class CapDriverInvokeCallback : public CapImpl::BaseInvokeCallback<DRIVER, FACTORY> {
			typedef CapImpl::BaseInvokeCallback<DRIVER, FACTORY> MyBase;
		protected:
			virtual ~CapDriverInvokeCallback() {}; // Only deletable by baseclass destroy method.
		public:
			CapDriverInvokeCallback(const CapImpl::CallbackToken &n, FACTORY *f, typename MyBase::InvkMd in)
				: MyBase (n, f, &FACTORY::driverTokenHandler, in) {}
		private: // Disallow any copies.
			CapDriverInvokeCallback(const CapDriverInvokeCallback&);
			CapDriverInvokeCallback &operator=(const CapDriverInvokeCallback&);
		};

		//- Set/GetArea callback. -----------------------------------------------
		template<class DRIVER, class FACTORY>
			class CapDriverAreaCallback : public CapImpl::BaseAreaCallback<DRIVER, FACTORY> {
			typedef CapImpl::BaseAreaCallback<DRIVER, FACTORY> MyBase;
		protected:
			virtual ~CapDriverAreaCallback() {}; // Only deletable by baseclass destroy method.
		public:
			CapDriverAreaCallback(const CapImpl::CallbackToken &n, FACTORY *f, 
								  typename MyBase::SAreaMd sa, typename MyBase::GAreaMd ga)
			    : MyBase (n, f, &FACTORY::driverTokenHandler, sa, ga) {}
		private: // Disallow any copies.
			CapDriverAreaCallback(const CapDriverAreaCallback&);
			CapDriverAreaCallback &operator=(const CapDriverAreaCallback&);
		};

		//- Any type handler callback. -------------------------------------
		template<class DRIVER, class FACTORY>
			class CapDriverAnyCallback : public CapImpl::BaseAnyCallback {
			typedef CapImpl::AnyCbHelper<DRIVER,FACTORY> MyCB; MyCB _helper;
			CapImpl::AnyCbHelperItf &helper(CapContext&) { return _helper; }
		protected:
			virtual ~CapDriverAnyCallback() {} // Only deletable by baseclass destroy method.
		public:
			CapDriverAnyCallback(const CapImpl::CallbackToken &n, FACTORY *f): 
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
				CapDriverAnyCallback(const CapDriverAnyCallback &);
				CapDriverAnyCallback &operator=(const CapDriverAnyCallback &);
		};
	}
}
