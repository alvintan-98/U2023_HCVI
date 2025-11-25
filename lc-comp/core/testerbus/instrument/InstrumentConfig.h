#pragma once
/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
/*! @file
 *
 * InstrumentConfiguration baseClass interface:
 *  This provides the minimalistic set of interfaces needed by 
 *   the testerBus area on an Instrument to get it configured.
 *
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

#include "InstrumentInfo.h"
#include <vector>

namespace LTXC
{
	namespace Core {
		namespace TesterBus { class ErrorStatus; }
		class HWContext;

		class InstrumentConfig {
			friend std::ostream &operator<<(std::ostream &str, const InstrumentConfig&);
		public:
			InstrumentConfig();
			virtual ~InstrumentConfig();

			// ***********************************************************
			// ** All public methods are const data-access methods ONLY.
			// ***********************************************************
			virtual const InstrumentInfo         &getInstrInfo() const = 0;
			virtual const InstrumentTypeInfo &getInstrTypeInfo() const { return getInstrInfo().getTypeInfo(); }

			// Default Id is the instrument Id.  Sub-modules overload if they have separate ID.
			virtual const InstrumentId       &getId() const { return getInstrInfo().getId(); }
			virtual const std::string      &getName() const { return getId().getName();  }
			virtual const std::string      &getVRev() const { return getId().getFullVRev(); }

			virtual int                   getSlotId() const { return getInstrInfo().getSlotId(); }
			virtual int              getInstrItemId() const { return getInstrInfo().getInstrItemId(); }
			virtual const std::string  &getUniqueId() const { return getInstrInfo().getUniqueId(); }
			virtual const std::string &getIndexName() const { return getInstrInfo().getIndexName(); }
			virtual const std::string &getInstrName() const { return getInstrInfo().getName(); }

			virtual const ResourceId        &getRsrcId() const { return getInstrInfo().getRsrcId(); }
			virtual int                    getBaseRsrc() const { return getInstrInfo().getBaseRsrc(); }
			virtual const Cosmos::BitMask &getRsrcList() const { return getInstrInfo().getRsrcList(); }

			virtual int getInstrTypeId() const { return getInstrInfo().getInstrTypeId(); }

			virtual bool isConfigured() const { return (_state >= Configured);  } 
			virtual bool needsFpga() const { return (_state < Configured || _errState > NoErr);  } 
			virtual bool doesExist()    const { return (_state != NonExistent); } 
			virtual std::string getStateString(bool hwAccessOk) const;

			virtual void displayConfig(HWContext&, std::ostream &str, 
									   ConfigDisplay::Flags flags = ConfigDisplay::Normal, 
									   const std::string &offs = "") const {};

			// Simple attribute table of token = value. Tokens are case-less.
			// Used to carry various instrument config information as needed by an instrument.
			typedef std::map<std::string, std::string, Cosmos::KeyToken::caseLessStrComp> Attributes;
			const Attributes  &getAttributes() const { return _attributes; }
			const std::string &getAttributeValue(const std::string &token) const; // Empty string if not found.

			//------------------------------------------------------------------
			// Instrument/Module configuration Modes::  
			//     UpdateSerial = Updates configuration serially across slots rather than by resource
			//     Update= Only updates configuration information from instrument.
			//     Full  = Performs needed HW calibration / testing.
			//     Load  = Loads Fpgas/programmable HW setups. 
			//  NOTE:: Load includes Full,  Full includes Update.
			typedef enum { UpdateSerial = -1, Update = 0, Full = 1, Load = 2, Reload = 3 } ConfigMode;

			//------------------------------------------------------------------
			// Instrument/Module state validation.
			typedef enum { ColdOff  = 0, // = no power
						   WarmOn   = 1, // = state after CPU boot
						   HotOn    = 2, // = state after System PCycle
						   LdbdSafe = 3, // = ok to change loadboard (all power disconnected from lbrd)
						   DutSafe  = 4, // = OK to remove / insert DUT. (DUT power 0V, ESD charge absorbtion = MAX)
						   DutReady = 5, // = DUT ready for testing. DUT connected to pins, power kelvins engaged.
						   DontCare = 6, // = Don't care what state (for SM message decoding)
						   Invalid  = -1} SystemState;

            // Used in FpgaLoader
			typedef enum { 
				NonExistent  = 0,
				Instanciated = 1,
				ConfigError  = 2,
				NeedsFpga    = 3,
				Configured   = 4,
				IsAlive      = 5
			} ConfigState;
	    // Indicates whether there is a module error (eg FPGA rev) separate from state
			typedef enum { 
				NoErr  = 0,
				RevErr = 1
			} ErrorState;
		protected:
			//------------------------------------------------------------------
			// The print routine allows sub-class members to easily create 
			//  a printing interface which this baseClass has wired with 
			//  our friend std::ostream << operator.
			virtual void print(std::ostream &str) const =0;
			//------------------------------------------------------------------
			// A display extra Config information from within the parent
			//  display context.  This is important for Xml printing of 
			//  sub element data all within the parent Instrument/Module section.
			virtual void displayExtra(HWContext&, std::ostream &str, 
									  ConfigDisplay::Flags flags, const std::string &offs) const {};

			//------------------------------------------------------------------
			// Instrument probe for Hw configuration sub-units::
			//  Allows higher level instruments/areas to probe
			//  in subAreas for relavent objects to instanciate.
			virtual void hwProbe     (HWContext&) {}
			virtual void probeWrapup (HWContext&) {}

			//------------------------------------------------------------------
			// Instrument/Module configuration::
			//   configInit,  prior to any Fpga loading. 
			//   configFinal, after all Fpga's are loaded. 
			virtual void initializePowerConfig(HWContext&, ConfigMode cmode) {};
			virtual void powerConfigInitialize(HWContext&, ConfigMode cmode) {};
			virtual void configInitialize(HWContext&, ConfigMode cmode);
			virtual void configFinalize  (HWContext&, ConfigMode cmode);
			virtual void linkFinalize    (HWContext&, ConfigMode cmode);

			// These occur after Instrument is fully programmed.
			//  Self (per Instrument), 
			//   SW initialization / resetting of instruments / modules 
			//    SW structures.  May include HW setup if needed.
			//   Initialize:: Destroy/re-init all associated structures.
			//   Reset::      SW structures maintain persistence if applicable.
			virtual void selfInit     (HWContext &cxt) { selfReset(cxt); }
			virtual void selfReset    (HWContext&) {}

			//------------------------------------------------------------------
			// **** The following routines are called 
			// ****  Per Instrument Type / current Rsrc context.
			// These occur after Instrument is fully programmed.
			//  Parallel, HW setup instruments of same type & sub-modules.
			//   PowerOn initialize, destroy/re-init all associated structures.
			//   Board full reset. SW structures maintain persistence if applicable.
			//   Board fast reset. No SW structures updates, essential HW resetting only.
			virtual void paraInit     (HWContext &cxt) { paraFullReset(cxt); }
			virtual void paraFullReset(HWContext &cxt) { paraFastReset(cxt); }
			virtual void paraFastReset(HWContext&) {}

			// State validation used to validate overall instrument status.
			virtual void proValidateState(HWContext&, SystemState state) {}
			//This method is used indirectly to store state values.
			virtual void proStoreStateValues(HWContext&, SystemState state) {}

			//------------------------------------------------------------------
			// Object family crossing interface, so Instrument config methods
			//  can call their sub-modules config interfaces maintaining the 
			//  protected status of the interfaces.
			void doHwProbe      (InstrumentConfig &obj, HWContext &cxt) { 
				obj.hwProbe(cxt);
			}
			void doProbeWrapup  (InstrumentConfig &obj, HWContext &cxt) { 
				obj.probeWrapup(cxt);
			}
			void doPowerConfigInit (InstrumentConfig &obj, HWContext &cxt, ConfigMode cmode) {
				if (obj.doesExist()) 
					obj.powerConfigInitialize(cxt, cmode);
			}
			void doConfigInit   (InstrumentConfig &obj, HWContext &cxt, ConfigMode cmode) {
				if (obj.doesExist()) 
					obj.configInitialize(cxt, cmode);
			}
			void doConfigFinal  (InstrumentConfig &obj, HWContext &cxt, ConfigMode cmode) {
				if (obj.isConfigured())
					obj.configFinalize  (cxt, cmode);
			}
			void doLinkFinal   (InstrumentConfig &obj, HWContext &cxt, ConfigMode cmode) {
				if (obj.isConfigured())
					obj.linkFinalize (cxt, cmode);
			}
			void doSelfInit     (InstrumentConfig &obj, HWContext &cxt) {
				if (obj.isConfigured())
					obj.selfInit(cxt);
			}
			void doSelfReset    (InstrumentConfig &obj, HWContext &cxt) {
				if (obj.isConfigured()) 
					obj.selfReset(cxt);
			}
			void doParaInit     (InstrumentConfig &obj, HWContext &cxt, bool force = false) {
				if (obj.isConfigured() || force) 
					obj.paraInit(cxt);
			}
			void doParaFullReset(InstrumentConfig &obj, HWContext &cxt, bool force = false) { 
				if (obj.isConfigured() || force) 
					obj.paraFullReset(cxt);
			}
			void doParaFastReset(InstrumentConfig &obj, HWContext &cxt, bool force = false) {
				if (obj.isConfigured() || force)
					obj.paraFastReset(cxt);
			}
			void doValidateState(InstrumentConfig &obj, HWContext &cxt, SystemState state) { 
				obj.proValidateState(cxt, state);
			}
			void doStoreStateValues(InstrumentConfig &obj, HWContext &cxt, SystemState state) {
				obj.proStoreStateValues(cxt, state);
			}
			//------------------------------------------------------------------
			// **** The following is used from parent config area to sub-area for state.
			void setState(InstrumentConfig &obj, ConfigState state) { obj._state = state; }
			ConfigState getState(InstrumentConfig &obj)             { return obj._state;  }

			ConfigState      _maxState;
			ConfigState      _state;
			ErrorState       _errState;
			std::string      _statMsg;

			void doSetAttribute(InstrumentConfig &obj, const std::string &tok, const std::string &val) {
				obj.setAttribute(tok, val);
			}
			void setAttribute(const std::string &tok, const std::string &val);
			Attributes  _attributes;

		private: // Disallow copies of any kind.
			InstrumentConfig(const InstrumentConfig&);
			InstrumentConfig &operator=(const InstrumentConfig&);
		};
	}
}

/*****************************************************************************/
