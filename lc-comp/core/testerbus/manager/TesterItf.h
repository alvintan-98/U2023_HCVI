/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

/*! @file
 *
 *  TesterInterface base class.  
 *    The sole reason for the base-class is to provide isolation of the 
 *    interface manager from external sources.  All family members can
 *    get access to the manager.
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

#include <string>
#include <map>
#include "cosmlib/bitmask/BitMask.h"
#include "cosmlib/time/MicroSecDelay.h"

namespace LTXC
{
	namespace Core {
		namespace TesterBus {
			class BusManager;
			class ThreadInfo;
			class InstrumentTable;

			//------------------------------------------------------------------------
			// Thread-ProcessingModes:
			//   ThreadDisabled= Hardware multisite/thread is disabled,
			//                    this special mode is reserved for resource
			//                    validation and patterns loading on hardware.
			//   SingleThread  = This mode is used by Single Thread (single site or
			//                    multisite) flow execution, including the Install flow.
			//   MultiThread   = This mode is used by Multi Thread (single site per
			//                    thread or multisite per thread) flow execution,
			//                    including the Init flow.
			enum ProcessingMode { ThreadDisabled, SingleThread, MultiThread };
			//------------------------------------------------------------------------
			// TesterBus state: 
			//   BitMask of current testerBus state. 
			//   Primarily intended for startup handshaking.
			enum TesterBusState { 
				// *** Additions need to match with TokenCodeSet &BusManager::getTBusStateTCodes();
				BusDetect     =  0x00000001, // Sticky: Bus detect done, includes Cap::Startup.
				BusInit       =  0x00000008, // Sticky: Bus initialized on all instruments.
				RsrcInit      =  0x00000010, // Sticky: ResourceManager initialized.
				IDrvReg       =  0x00000020, // Sticky: Instrument drivers registered.
				CapSysInit    =  0x00000040, // Sticky: Cap/TesterBus initialized.
                BootTpComplete=  0x00000080, // Sticky: System fpgas loaded (via cmiServ..)
				SiteMapFrozen =  0x00000100, // Sticky: TestProgram sitemapping frozen.
				TestSysActive =  0x00000200, // Last setting.
				CapSysReset   =  0x00000400, // Latched but clearable.
				TStateClrMask =  0x00000600, // Only bits that are clearable.
				TestProgUnload=  0x00000800  // set by Unison (UTLModelInterface) during test program unload.
			};
			//------------------------------------------------------------------------
			// Debug error checking and message control.
			enum DebugFlags { ThreadOwnershipPrint = 0x1,
			                  HwAreaThreadCheck    = 0x2,
			                  HwRegThreadCheck     = 0x4,
			                  ExceptionOnError     = 0x8 };

			namespace ThreadTag {
				enum Codes { NoTag = 0,
							 //Coding fields:
							 CategoryMask = 0x7000,
							 ModifierMask = 0x0f00,
							 CodeTypeMask = 0x000f,

							 //Category types:
							 Misc         = 0x0000,
							 Cap          = 0x1000,
							 Ita          = 0x2000,
							 TBus         = 0x3000,

							 //Cap modifiers:
							 //GBlock       = 0x0100,
							 //EEngine      = 0x0200,
							 //Xpress       = 0x0300,

							 //Ita modifiers:
							 Register     = 0x0100,
							 Resource     = 0x0200,
							 EventBus     = 0x0300,

							 //Common Code types:
							 Access       = 0x0000,
							 Set          = 0x0001,
							 Get          = 0x0002,
							 Validate     = 0x0003,
							 Create       = 0x0004,
							 Cleanup      = 0x0005,
							 Open         = 0x0006,
							 Close        = 0x0007,
							 Invoke       = 0x0008,
							 Delay        = 0x0009,
							 Iter         = 0x000a,
							 Help         = 0x000b,

							 // TBus category has special coding of lower bits.
							 NewCxt       = 0x3000,
							 PushDly      = 0x3001,
							 Activate     = 0x3002,
							 Deactivate   = 0x3003,
							 HwAssign     = 0x3007,
							 SetSites     = 0x3008
				};
			}
			//------------------------------------------------------------------------
			// Error status structure;
			//  Simple list of error messages. No messages == no errors.
			//  List is by InstrItemId, so if Instr has error it has a msg.
			//  readTime (in Seconds) is time when status was read, since the start
			//  of the process. Duration is how long it was from prior read.
			//  Fine resolution of readTime / duration is on order of 1ms.
			class ErrorStatus {
			public:
				~ErrorStatus();
				ErrorStatus();
				ErrorStatus(const ErrorStatus&); // Allow all copies.
				ErrorStatus &operator=(const ErrorStatus&);

				enum Codes { 
					SeverityMsk   = 0xF0000000, // Upper bits used define severity.
					AnyErr        = 0xC0000000, //  AnyError = Fatal | Warn
					FatalErr      = 0x80000000, //  Fatal error of some type.
					WarnErr       = 0x40000000, //  Warning error of some type.
					UndefErr      = 0x20000000,
					InfoMsg       = 0x10000000, //  Basic info message.
					CommErrMsk    = 0x0000003f, //Communication error codes
					PowerErrMsk   = 0x00000fc0, //Power error codes
					ConfigErrMsk  = 0x0003f000, //Config error codes
					GeneralErrMsk = 0x0ffc0000  //General error codes
				};
				// ErrorStatus::Codes, messageString.
				typedef std::pair<unsigned int, std::string> ErrMsg;
				typedef std::vector<ErrMsg> ErrList;
				// Instrument::getSlotId is the msg index.
				typedef std::map<int,ErrList> MsgMap;
				const MsgMap &msgMap() const { return _errs; }

				double         readTime() const { return _readTime; }
				double         duration() const { return _duration; }
				bool           hasError() const { return (_errAccum & AnyErr) != 0; }
				unsigned int  accumCode() const { return _errAccum; }

				bool        hasSysError() const;

				// -1 for slot indicates a system type error.
				const ErrList &errMessages(int slotId) const;
				void insertError(int slotId, unsigned int code, const std::string &msg);

				// Clear errors and set time mark.
				void updateInit(double cTime);

			private:
				double _readTime, _duration;
				unsigned int _errAccum; // Or'd ErrorStatus::Codes from each msg.
				MsgMap _errs;
			};
			//-----------------------------------------------------------------------
			// Unison user space to TesterBus system space translator Base class.
			//  user     space = Unison.
			//  system   space = TesterBus (0 based).
			//  physical space = tester hardware (0 based).
			//  Physical Slots = tester hardware physical user slots (0 based).
			//  Logical  Slots = software testerbus slots (0 based).
			//  Physical Cage  = tester hardware physical cage/bucket/module/ima (0 based).
			class UserSystemTranslator {
			public:
				virtual ~UserSystemTranslator() {}

				virtual int user2systemSlot(int slotu) const = 0;
				virtual int system2userSlot(int slots, bool allowLoadBoard = false) const = 0;
				virtual int systemSlot2physicalCageSlot(int slots, int &cage) const = 0;
				virtual int physicalCageSlot2systemSlot(int cage, int slotp) const = 0;
				virtual int getMaxPhysicalCages() const = 0;
				virtual int getMaxPhysicalSlots() const = 0;
				virtual int getMaxPhysicalSlotsPerCage() const = 0;
				virtual int getMaxLogicalSlotsPerCage() const = 0;
			};

			//------------------------------------------------------------------------
			//------------------------------------------------------------------------
			class TesterItf {
			public:
				// Global singleton TesterBus access methods ** ALL STATIC **
				static bool isSimMode();

				static ThreadInfo &getThreadInfo(ThreadTag::Codes cd=ThreadTag::NoTag, int tagVal=0);

				static unsigned int getTesterBusState(); // See enum TesterBusState above.
				static unsigned int getDebugFlags();

				static void enableLog();
				static void disableLog();
				static bool isLoggingOn();
				static bool isLoggingAllowed();

				static void  enableTracing(int eMsk); // lib::AutoLog level.
				static void disableTracing(int eMsk); // lib::AutoLog level.
				static int     isTracingOn(int eMsk); // lib::AutoLog level.

				//-------------------------------------------------------
				// Thread related direct access methods.
				static const Cosmos::BitMask &getSites();
				static const Cosmos::BitMask &getSiteRsrcs();
				static unsigned int           getSiteUpdCnt();
				static Cosmos::MicroSecDelay &getHwDelay();

				//-------------------------------------------------------
				static bool isThreadEnabled();
				static ProcessingMode getProcessingMode();

			protected:
				TesterItf() {} // Only instantiable by sub-classing objects.
				virtual ~TesterItf() {}

			private:
				TesterItf(TesterItf const &); //!< disallow copy constructor
				TesterItf &operator=(TesterItf const &);//!< disallow assignment operator
			};
		}
	}
}
