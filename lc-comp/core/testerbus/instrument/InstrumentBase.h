#ifndef _CORE_TESTERBUS_INSTRUMENTBASE_H_
#define _CORE_TESTERBUS_INSTRUMENTBASE_H_
/*************************************************************************\    
* (c) Copyright 2002-2009 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * Instrument baseClass interface:
 *  This provides the minimalistic set of interfaces needed by 
 *   the testerBus area on an Instrument to get it configured.
 *
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/
#include "InstrumentConfig.h"
#include "testerbus/resource/ResourceItem.h" // For ResourceItemList

namespace LTXC
{
	namespace Core {
		namespace TesterBus { class ErrorStatus; }

		class InstrumentBase : public InstrumentConfig {
		public:
			InstrumentBase() { }
			virtual ~InstrumentBase() { }

			virtual Instrument &getInstrument() =0;
			virtual const std::string &getFactoryName() const =0;
			virtual const std::string &getInstallDir() const =0;
			virtual const std::string &getTypeName() const { return getFactoryName(); }

			// non-const interface for usage by Config objects for initial setup.
			virtual InstrumentInfo &accessInstrInfo() = 0;

			//-------------------------------------------------------------------
			// Instantiate any instrument related dependencies (prior to resource assignment).
			virtual void instantiateDependencies(ConfigMode, InstrumentIDMap const &simInstrIDs = InstrumentIDMap()) {}
			// Resource assignment (Cpu visible) by the TesterBus.
			virtual int getResourceSpaceSize() const =0;
			//------------------------------------------------------------------
			// ResourceManager setup,
			virtual const ResourceItemList &getResourceItemList() =0;
			virtual std::string getPogoId(const ResourceItem &rItem) =0;
			virtual void createSpecialGroups() {}
			//------------------------------------------------------------------
			// HwStateTable setup,
			typedef std::vector<Cosmos::BitMask> ThreadableRsrcTable;
			virtual void getThreadableRsrcTable(ThreadableRsrcTable &threadRsrcs) =0;
			//------------------------------------------------------------------
			// System level setup, registering the user level drivers.
			virtual bool registerDrivers() =0;
			virtual void initialize(HWContext&) = 0;
			virtual void fullReset (HWContext&) = 0;

			virtual bool checkAndClearStatus(TesterBus::ErrorStatus&) =0;

		private: // Disallow copies of any kind.
			InstrumentBase(const InstrumentBase&);
			InstrumentBase &operator=(const InstrumentBase&);
		};
	}
}
#endif //_CORE_TESTERBUS_INSTRUMENTBASE_H_
