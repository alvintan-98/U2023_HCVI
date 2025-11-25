#ifndef _CORE_TESTERBUS_ITACALLBACK_H_
#define _CORE_TESTERBUS_ITACALLBACK_H_
/*************************************************************************\    
* (c) Copyright 2011-2011 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * Core TesterBus::ItaCallBack
 *   Provides a parallel CapImpl::CallBack capability for all
 *   Instrument specific (type) ITA registered capabilities.
 *   
*/
/*
Acknowledgments: Derived from the XTOS ITA::HwCallback implementation.
*/
#include "cap/worker/driver/CallBack.h"
#include "ItaContext.h"

namespace LTXC
{
	namespace Core {
		class ItaFactory;

		namespace TesterBus {

			class ItaCallBack {
				friend std::ostream &operator<<(std::ostream&, const ItaCallBack&);

				mutable Cosmos::AtomicCounter _refCount;
				const Cosmos::CapImpl::CallbackToken &_myToken;
				const Cosmos::KeyToken &_myId;
				ItaFactory *_myFactory;

			protected:
				unsigned int _methodMask; // Uses Cosmos::CapImpl::CallBack::MethodMask coding.

				ItaCallBack(const Cosmos::CapImpl::CallbackToken &n, ItaFactory *fac);
				virtual ~ItaCallBack() {}; // Only deletable by destroy method.
				
				// Extension to the bool <--> string decoding is modified by overloading these methods.
				virtual const Cosmos::TokenCodeSet &getBoolTranslateSet() const; // used for Str->Bool 

			public:
				int  getRefCount() const { return _refCount.get(); }
				void incRefCount() const { _refCount.inc(); }
				void destroy()           { if (_refCount.dec()) delete this; }
				
				//--------------------------------------------------------
				const Cosmos::KeyToken    &getId() const { return  _myId; }
				const Cosmos::LeafToken &getLeaf() const { return  getCBToken(); }
				const Cosmos::CapImpl::CallbackToken &getCBToken() const { return _myToken; }
				const Cosmos::CapImpl::TokenSpec &getSpec() const { return  getCBToken().getSpec(); }
				const Cosmos::CapImpl::TokenDesc &getDesc() const { return  getCBToken().getDesc(); }
				ItaFactory  &getFactory() const { return *_myFactory; }
				unsigned int methodType() const { return _methodMask; }

				void accessErr(int aType, unsigned int aMask, ItaContext&, bool validate =false);
				
				bool isMultiValue(unsigned int m= 0) const;
				std::string getTypeName() const;
				std::string getTokenName() const;
				std::string getFullPath() const;

				virtual bool translateStoB(const std::string&, ItaContext&) const;
				virtual const char *translateBtoS(bool, ItaContext&) const;

				void describe(Cosmos::CapImpl::CallBack::CDescFlags, std::ostream&, const std::string &offs, ItaContext&);

				//-----------------------------------------------------------------------------------------
				// The area relation methods.
				virtual void setArea(ItaContext &value, ItaContext&); // Extract area info from the value context.
				virtual const Cosmos::CapRoute::Node *getArea(ItaContext &value, ItaContext&); // Stuff area information into value context.
				//---------------------------------------
				// The callBack actionable methods.
				virtual void invoke(ItaContext&);
				//---------------------------------------
				// The callBack set methods.
				virtual void setI (    int, ItaContext&, bool);
				virtual void setLL(Cosmos::long64, ItaContext&, bool);
				virtual void setD ( double, ItaContext&, bool);
				virtual void setB (   bool, ItaContext&, bool);
				virtual void setO (unsigned char, ItaContext&, bool);
				virtual void setS (const std::string&, ItaContext&, bool);
				virtual void setBA(const Cosmos::ConstBitArray&, ItaContext&, bool);
				virtual void setIarray (const Cosmos::ConstArrayOfInt     &, int idx, int len, ItaContext&, bool);
				virtual void setLLarray(const Cosmos::ConstArrayOfLongLong&, int idx, int len, ItaContext&, bool);
				virtual void setDarray (const Cosmos::ConstArrayOfDouble  &, int idx, int len, ItaContext&, bool);
				virtual void setBarray (const Cosmos::ConstArrayOfBool    &, int idx, int len, ItaContext&, bool);
				virtual void setOarray (const Cosmos::ConstArrayOfOctet   &, int idx, int len, ItaContext&, bool);
				virtual void setSarray (const Cosmos::ConstArrayOfString  &, int idx, int len, ItaContext&, bool);
				virtual void setBAarray(const Cosmos::ConstArrayOfBitArray&, int idx, int len, ItaContext&, bool);
				//-----------------------------------------------------------------------------------------
				// The callBack get methods.
				virtual void getI (    int&, ItaContext&);
				virtual void getLL(Cosmos::long64&, ItaContext&);
				virtual void getD ( double&, ItaContext&);
				virtual void getB (   bool&, ItaContext&);
				virtual void getO (unsigned char&, ItaContext&);
				virtual void getS (  std::string&, ItaContext&);
				virtual void getBA(Cosmos::BitArray&, ItaContext&);
				virtual void getIarray (Cosmos::ArrayOfInt     &, int idx, int len, ItaContext&);
				virtual void getLLarray(Cosmos::ArrayOfLongLong&, int idx, int len, ItaContext&);
				virtual void getDarray (Cosmos::ArrayOfDouble  &, int idx, int len, ItaContext&);
				virtual void getBarray (Cosmos::ArrayOfBool    &, int idx, int len, ItaContext&);
				virtual void getOarray (Cosmos::ArrayOfOctet   &, int idx, int len, ItaContext&);
				virtual void getSarray (Cosmos::ArrayOfString  &, int idx, int len, ItaContext&);
				virtual void getBAarray(Cosmos::ArrayOfBitArray&, int idx, int len, ItaContext&);
				//-----------------------------------------------------------------------------------------
				
			private: // Disallow copies of any kind.
				ItaCallBack(const ItaCallBack &);
				ItaCallBack &operator=(const ItaCallBack &);
			};
		}
	}
}
#endif //_CORE_TESTERBUS_ITACALLBACK_H_
