/*************************************************************************\    
* (c) Copyright 2019      Cohu Inc,         unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Cohu.      All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Cohu.          All Rights Reserved.                                *
\*************************************************************************/    
#include "CpiRegisterBus.h"
#include "CpiDataSeq.h"
#include "testerbus/capconnect/TesterBusCap.h"
#include "testerbus/capconnect/RegisterCap.h"
#include "cap/worker/server/CapServer.h"
#include "cosmlib/exception/Abort.h"
#include "cosmlib/thread_support/ThreadTagger.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/hwaccess/SwRegister.h"
#include "testerbus/manager/InstanceTable.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "registers/CPIN_ONLY.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "cap/worker/driver/CapDriverCapability.h"
#include "cap/worker/driver/CapFactoryCapability.h"
#include "config/infrastructures/PhxInfrastruc/configurator/CpiDevTree.h"
#include <linux/ioctl.h>
#include "CPInModule.h"
#include "valgrind/memcheck.h"
#include <iomanip>

using namespace LTXC;
using Phoenix::CpiRegBus;

//------------------------------------------------------------------------------
namespace {
	bool _isChecked(false);
	std::string _getName(int id) {
		id &= 7;
		std::string str("Seg0");
		str[3]+=id;
		return str;
	}

    unsigned int _overRideMode(CpiRegBus::R64_OverRide);  // Default to no Read64 because a retry in the middle messes up hydrants
	int _dmaWrTune(20); // Default word write DMA tuning.
	int _dmaAccBufRdTune(25);  // Default read count for access buffer read tuning.
	int _dmaRdTune(8);  // Default word read  DMA tuning.
	int _dlyIwTune(10); // Default 10us min dly to interupt wait for.

	Cosmos::TokenCodeSet ovrCodes;	// CodeSet for OverRideModes
	const Cosmos::TokenCode _ovW64 ("W64",   CpiRegBus::W64_OverRide,   ovrCodes, "64bit writes");
	const Cosmos::TokenCode _ovR64 ("R64",   CpiRegBus::R64_OverRide,   ovrCodes, "64bit reads");
	const Cosmos::TokenCode _ovWDma("WDMA",  CpiRegBus::WDma_OverRide,  ovrCodes, "Dma hydrant writes");
	const Cosmos::TokenCode _ovRDma("RDMA",  CpiRegBus::RDma_OverRide,  ovrCodes, "Dma hydrant reads");
	const Cosmos::TokenCode _ovSDma("SDMA",  CpiRegBus::SDma_OverRide,  ovrCodes, "Dma Scatter");
	const Cosmos::TokenCode _ovADma("ADMA",  CpiRegBus::ADma_OverRide,  ovrCodes, "Dma r/w access");
	const Cosmos::TokenCode _ovPoll("SPOL",  CpiRegBus::Poll_OverRide,  ovrCodes, "StatusPoller");
	const Cosmos::TokenCode _ovIWat("IWAIT", CpiRegBus::IWait_OverRide, ovrCodes, "InteruptWait");
	const Cosmos::TokenCode _ovDSeq("DSEQ",  CpiRegBus::DSeq_OverRide,  ovrCodes, "DataSequencer");
	const Cosmos::TokenCode _ovDT64("RDmaTune32",CpiRegBus::RDmaTune32_OverRide,ovrCodes, "RdDma Tune to PIO32");
	const Cosmos::TokenCode _ovWDfa("DFA",  CpiRegBus::DFA_OverRide,  ovrCodes, "DFA hydrant writes");

	//------------------------------------------------------------------------------
	const Cosmos::Token _cpiRegCapPath ("CPI.RegBus");

	Cosmos::CapImpl::DriverDesc _cpiRegBusDescription("\
CPI::RegBus driver:  Provides debug access to the CpiRegisterBus in addition \
to the normal capabilities provided thru the TesterBus::RegisterBus interface.");

	Cosmos::CapImpl::CallbackToken tIsValid("IsValid",    "Validity test for CpiRegisterBus object.");
	Cosmos::CapImpl::CallbackToken tOvRide ("OverRide",   "RegisterBus disable control for", ovrCodes);
	Cosmos::CapImpl::CallbackToken tEnable ("Enable",     "RegisterBus enable control, clears OverRide");
	Cosmos::CapImpl::CallbackToken tMirStat("MirrorData", "Mirrored data for segment.");
	Cosmos::CapImpl::CallbackToken tCurrTag("CurrentTag", "TagId for segment.");
	Cosmos::CapImpl::CallbackToken tMirrTag("MirrorTag",  "Latest reflected TagId for segment.");
	Cosmos::CapImpl::CallbackToken tPollStt("PollerStat", "Status of the poller 0/1 for now.");    
	Cosmos::CapImpl::CallbackToken tDTuneWr("DmaTuneWr",  "RegisterBus tune point for writes.");
	Cosmos::CapImpl::CallbackToken tDTuneRd("DmaTuneRd",  "RegisterBus tune point for reads.");
	Cosmos::CapImpl::CallbackToken tDTuneAccBufRd("DmaTuneAccBufRd",  "RegisterBus tune point for access buffer reads.");
	Cosmos::CapImpl::CallbackToken tDTuneIw("DlyTuneIWait", "InteruptWait tune point for usDelay tags.");
	Cosmos::CapImpl::CallbackToken tKrnBuff("KernBuff",   "Access to a kernelBuffer.");

	//-----------------------------------------------------------------------
	enum { MirrorMapSize = 0x2000, DbugBlkBytes = 1024 };
	unsigned int *_userMappedBuff(0); // 1024 bytes mapped to kernel space.
	Cosmos::ulong64 _kernAddr(0);

	// CpiRegBus CAP driver
	class CpiRegCap : public Cosmos::CapDriver {
		~CpiRegCap() {} 

		// Dynamically access the current context bus so that we track with
		//  the given Register->RegisterBus cap area.
		CpiRegBus *getBus(Cosmos::CapContext &cxt) { // get register bus from context.
            Core::RegisterBus *rbus(Core::TesterBusCap::getHWC(cxt).getResource().currRegisterBus()); 
			if (rbus) return dynamic_cast<CpiRegBus*>(&rbus->wrappedBus());
			return 0;
		}

		CpiRegCap();

		void getMirroredData(const Cosmos::Token&, Cosmos::long64 &val, Cosmos::CapContext &cxt) {
			CpiRegBus *cpi(getBus(cxt));
			if (!cpi) val = 0;
			else      val = cpi->getMirroredStatus();
		}
		void getCurrentTagId(const Cosmos::Token&, int &val, Cosmos::CapContext &cxt) {
			CpiRegBus *cpi(getBus(cxt));
			if (!cpi) val = 0;
			else      val = cpi->getCurrentTagId();
		}
		void getMirrorTagId (const Cosmos::Token&, int &val, Cosmos::CapContext &cxt) {
			CpiRegBus *cpi(getBus(cxt));
			if (!cpi) val = 0;
			else      val = cpi->getMirroredTagId();
		}
		void getPollerStat (const Cosmos::Token&, int &val, Cosmos::CapContext &cxt) {
			CpiRegBus *cpi(getBus(cxt));
			if (!cpi) val = 0;
			else {
                val = CpiRegBus::getPollerSize(*cpi);
                if (!val)
                    if (CpiRegBus::getPollerAllocated(*cpi)) val = 2;
            }
        }
		void setOverRide(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool) {
			for(Cosmos::TokenParser parse(val.c_str(),","); !parse.atEnd(); parse.next())
				_overRideMode |= ovrCodes.find(parse, true)->code();
		}
		void getOverRide(const Cosmos::Token&, std::string &val, Cosmos::CapContext&) {
			val.clear();
			for(int bit(0x100); bit != 0; bit>>=1)
				if (bit & (CpiRegBus::Known_OvrRides & _overRideMode)) {
					if (!val.empty()) val += ",";
					val += ovrCodes.name(bit);
				}
		}
		void setEnabled(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool) {
			for(Cosmos::TokenParser parse(val.c_str(),","); !parse.atEnd(); parse.next())
				_overRideMode &= ~ovrCodes.find(parse, true)->code();
		}
		void getEnabled(const Cosmos::Token&, std::string &val, Cosmos::CapContext&) {
			val.clear();
			for(int bit(0x100); bit != 0; bit>>=1)
				if (bit & (CpiRegBus::Known_OvrRides & ~_overRideMode)) {
					if (!val.empty()) val += ",";
					val += ovrCodes.name(bit);
				}
		}

		void setDmaRdTune (const Cosmos::Token&, int val, Cosmos::CapContext&, bool) {
			_dmaRdTune = val;
		}
		void setDmaWrTune (const Cosmos::Token&, int val, Cosmos::CapContext&, bool) {
			_dmaWrTune = val;
		}
		void setDlyIwTune (const Cosmos::Token&, int val, Cosmos::CapContext&, bool) {
			_dlyIwTune = val;
		}
		void setDmaAccBufRdTune (const Cosmos::Token&, int val, Cosmos::CapContext&, bool) {
			_dmaAccBufRdTune = val;
		}
		void getDmaRdTune (const Cosmos::Token&, int &val, Cosmos::CapContext&) {
			val = _dmaRdTune;
		}
		void getDmaAccBufRdTune (const Cosmos::Token&, int &val, Cosmos::CapContext&) {
			val = _dmaAccBufRdTune;
		}
		void getDmaWrTune (const Cosmos::Token&, int &val, Cosmos::CapContext&) {
			val = _dmaWrTune;
		}
		void getDlyIwTune (const Cosmos::Token&, int &val, Cosmos::CapContext&) {
			val = _dlyIwTune;
		}

		void _getKBuf(Cosmos::CapContext &cxt) {
			if (_userMappedBuff) return;
			for(Core::SlotRsrcIter sItr(Core::TesterBusCap::getHWC(cxt).getResource()); !sItr.atEnd(); ++sItr) {
				Core::Instrument &instr(sItr.getInstrument());
				Phoenix::CPInModule *cpin(dynamic_cast<Phoenix::CPInModule*>(&instr.getBus()));
				if (cpin) {
					Cosmos::ulong64 blkBase((Cosmos::ulong64) Phoenix::CpiDevTree::Reference().getUserMappedMirrorBaseAddr());
					_userMappedBuff = (unsigned int*)(blkBase + MirrorMapSize - DbugBlkBytes);

					Cosmos::ulong64 mirOffs((Cosmos::ulong64) cpin->getPciFabric().getMirroredAddr(0));
					mirOffs -= blkBase;
					mirOffs &= ~0xff; // Mask to account for seg0 versus Instr base offset.

					Core::HwAccess reg;
					reg.setRegisterBus(instr.getRegisterBusByName("Seg0"));
					Cosmos::ulong64 physMir(reg.read(0x14c));
					physMir *= 0x100000000LL;
					physMir |= reg.read(0x148);
					physMir &= ~0xff; // Mask to account for seg0 versus Instr base offset.
					physMir -= mirOffs;

					_kernAddr = physMir + MirrorMapSize - DbugBlkBytes;
					break;
				}
			}
		}
		void getKBufSize(const Cosmos::Token&, int &val, Cosmos::CapContext &cxt) {
			_getKBuf(cxt);
			val = DbugBlkBytes / sizeof(int);
		}
		void getKBufAddr(const Cosmos::Token&, Cosmos::long64 &val, Cosmos::CapContext &cxt) {
			_getKBuf(cxt);
			val = _kernAddr;
		}
		void setKBufData(const Cosmos::Token&, const Cosmos::ConstArrayOfInt &arr, int,int, Cosmos::CapContext &cxt, bool) {
			_getKBuf(cxt);
			int sz(DbugBlkBytes / sizeof(int));
			if (sz > arr.size()) sz = arr.size();
			sz *= sizeof(int);
			memcpy(_userMappedBuff, arr.getBuffer(), sz);
		}
		void getKBufData(const Cosmos::Token&, Cosmos::ArrayOfInt &arr, int, int len, Cosmos::CapContext &cxt) {
			_getKBuf(cxt);
			int sz(DbugBlkBytes / sizeof(int));
			if (sz > len) sz = len;
			arr.resize(sz);
			sz *= sizeof(int);
			memcpy(arr.getBuffer(), _userMappedBuff, sz);
		}

	public:
		//----------------------------------------------------
		// All access is thru registered cap interface which is
		//  managed by our Factory which is only object with access.
		class Factory : public Cosmos::CapFactory {
		public:
			~Factory() {}

			//-----------------------------------------------------------------------
			Factory(): CapFactory(_cpiRegCapPath.c_str()) {
				// Register our callbacks.
				add(new Cosmos::CapFactoryBCallback<Factory>(tIsValid, this,0,&Factory::isValid));
				add(new Cosmos::CapDriverSCallback<CpiRegCap,Factory>
					(tOvRide, this,&CpiRegCap::setOverRide,&CpiRegCap::getOverRide));
				add(new Cosmos::CapDriverSCallback<CpiRegCap,Factory>
					(tEnable, this,&CpiRegCap::setEnabled,&CpiRegCap::getEnabled));
				add(new Cosmos::CapDriverLLCallback<CpiRegCap,Factory>
					(tMirStat,this,0,&CpiRegCap::getMirroredData));
				add(new Cosmos::CapDriverICallback<CpiRegCap,Factory>
					(tCurrTag,this,0,&CpiRegCap::getCurrentTagId));
				add(new Cosmos::CapDriverICallback<CpiRegCap,Factory>
					(tMirrTag,this,0,&CpiRegCap::getMirrorTagId));
				add(new Cosmos::CapDriverICallback<CpiRegCap,Factory>
					(tPollStt,this,0,&CpiRegCap::getPollerStat));
                add(new Cosmos::CapDriverICallback<CpiRegCap,Factory>
					(tDTuneWr,this,&CpiRegCap::setDmaWrTune,&CpiRegCap::getDmaWrTune));
				add(new Cosmos::CapDriverICallback<CpiRegCap,Factory>
					(tDTuneRd,this,&CpiRegCap::setDmaRdTune,&CpiRegCap::getDmaRdTune));
				add(new Cosmos::CapDriverICallback<CpiRegCap,Factory>
					(tDTuneAccBufRd,this,&CpiRegCap::setDmaAccBufRdTune,&CpiRegCap::getDmaAccBufRdTune));
				add(new Cosmos::CapDriverICallback<CpiRegCap,Factory>
					(tDTuneIw,this,&CpiRegCap::setDlyIwTune,&CpiRegCap::getDlyIwTune));

				Cosmos::CapDriverAnyCallback<CpiRegCap,Factory> *kernCb;
				add(kernCb = new Cosmos::CapDriverAnyCallback<CpiRegCap,Factory>(tKrnBuff,this));
				kernCb->addI(0,&CpiRegCap::getKBufSize,&CpiRegCap::setKBufData,&CpiRegCap::getKBufData);
				kernCb->addLL(0,&CpiRegCap::getKBufAddr);
			}

			void doInit(Cosmos::CapContext&) {}
			void doReset(Cosmos::CapContext&) {}
			const Cosmos::CapImpl::DriverDesc &getDescription() const { return _cpiRegBusDescription; }

			void isValid(const Cosmos::Token&, bool &val, Cosmos::CapContext &cxt) {
				Core::RegisterBus *rbus(Core::TesterBus::Cap::RegBusCap::Factory::find(cxt));
				if (!rbus) val = false;
				else 				// We are only valid if we are a real CpiRegBus object.
					val = (0 != dynamic_cast<CpiRegBus*>(&rbus->wrappedBus()));
			}

			Factory *factoryTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*) { 
				return this; 
			}
			CpiRegCap *driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*) {
				CpiRegCap *dvr(static_cast<CpiRegCap*>(cxt.getDriver(this)));
				if (!dvr) cxt.setDriver(this, dvr = new CpiRegCap());
				return dvr;
			}

		private: // Disallow any copies.
			Factory(const Factory&);
			Factory &operator=(const Factory&);
		};

	private: // Disallow copies of any kind.
		CpiRegCap(const CpiRegCap&);
		CpiRegCap &operator=(const CpiRegCap&);
	};
	CpiRegCap::Factory _cpiRegFac;

	CpiRegCap::CpiRegCap(): 
		CapDriver(_cpiRegFac) {
	}

	//----------------------------------------------------------------------------
	// Hw based routines to issue 64bit transactions on the PCIe bus.
	// When volatile was removed from the value parameter of this inline function, the almaLinux
	// compiler optimized this function out which broke much of the DMDx operation. I found that
	// chaning the value parameter from a stack variable to a reference fixed the compiler confusion.
	// I believe the problem is the asm code was probably not dealt with in the compiler rules for
	// optimization. I can't say for sure this behavior will continue so I left this comment. I also
	// found that there is a single caller of this inline function (below) and when I moved the asm
	// code into that caller, that also solved the compiler confusion. Just saying...  .MED.
	inline void Write64SSE2(uintptr_t hwaddr, const Cosmos::ulong64 &value) {
		asm volatile ("movsd (%1), %%xmm0\n\t"
					  "movsd %%xmm0, (%0)\n\t"
					  : /* No output */
					  : "r" (hwaddr), "r" (&value)
					  : /*"ebx"*/
					  );
	}

	inline Cosmos::ulong64 Read64SSE2(uintptr_t hwaddr) {
		volatile unsigned long long value(0);
		asm volatile ("movsd %%xmm0, (%1)\n\t"  // Dummy move (eliminates double read on PCIe bus)
					  "movsd (%0), %%xmm0\n\t"
					  "movsd %%xmm0, (%1)\n\t"
					  : /* No output */
					  : "r" (hwaddr), "r" (&value)
					  : /*"ebx"*/
					  );
		return value;
	}
	//-----------------------------------------------------------------------------
	class DfltCpiPrioritizer : public CpiRegBus::PollerPrioritizer {
	public: // Priority 0 is always polled, other levels can be disabled.
		DfltCpiPrioritizer(): PollerPrioritizer("DefaultCPI") {}
		~DfltCpiPrioritizer() {}
        static DfltCpiPrioritizer &get() {
            static DfltCpiPrioritizer *self(new DfltCpiPrioritizer); // Local heap so no issue at shutdown time
            return *self;
        }
		unsigned int getPriority(unsigned int segAddr) const {
			if (segAddr > 0xff) return 1; // Non-page0 is priority 1.
			return 0;			// Page0 access is priority 0.
		}
		DfltCpiPrioritizer(const DfltCpiPrioritizer&) = delete; // No copies
		DfltCpiPrioritizer &operator=(const DfltCpiPrioritizer&) = delete; // No assignment
	};

	//-----------------------------------------------------------------------------
	class DfltCpiRsrcWriter : public CpiRegBus::SegBusRsrcWriter {
	public: // Priority 0 is always polled, other levels can be disabled.
		DfltCpiRsrcWriter() {}
		~DfltCpiRsrcWriter() {}
        static DfltCpiRsrcWriter &get() {
            static DfltCpiRsrcWriter *self(new DfltCpiRsrcWriter); // Compiler assures one-time thread-safe instantiation.
            return *self;
        }
        void setResource(const Core::Resource&, Core::Register&, CpiRegBus&);
        void setForBroadcast(const Cosmos::BitMask&, Core::Register&, CpiRegBus&);
		DfltCpiRsrcWriter(const DfltCpiRsrcWriter&) = delete; // No copies
		DfltCpiRsrcWriter &operator=(const DfltCpiRsrcWriter&) = delete; // No assignment
	};
}

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
CpiRegBus::CpiRegBus(const Core::InstrumentInfo &iInfo, int id, 
					 Phoenix::InstrumentPciFabric &pci, const XDB::RegisterTable &regs):
	_iInfo(iInfo), _instrPci(pci), _segId(id), 
	_rsrcId(&Core::ResourceManager::Reference().getNullResourceGroup()),
    _memMap(0), _regTbl(&regs), _mergeTbl(0), 
    _segBusActive(true), _segEventActive(id>0), _segPollAllocated(0),
	_defaultEventTimeout(1.0), _activePollerSize(0), 
	_mirroredStatus(_instrPci.getMirroredAddr(_segId)),
	_hwMask(GlblOnly), _dlyEvent(0),
	_pollerPrioritizer(&DfltCpiPrioritizer::get()), _recievedTag(0), _allocatedTag(0),
	_segMutex((iInfo.getName()+_getName(id)+"Bus").c_str()),
	_cpiDataSeqManager(0), _rsrcWriter(&DfltCpiRsrcWriter::get())
{
	if ((id < 0) || (id > 5)) {
		std::stringstream detail;
		detail<< "SegId= "<<id;
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (_iInfo.getName()+":CpiRegBus Illegal segId"), detail.str());
	}

	_memMap = _instrPci.getCpiDevice().getBar(_segId);

	if (!_isChecked) {
		_isChecked = true;

		int overRide(Cosmos::EnvAccess::getInt("CPI_DEBUG_OVERRIDE")); 
		if (overRide) {
			_overRideMode = overRide;
			std::cout<<"  CPI_DEBUG_OVERRIDE set to : 0x"
					 <<std::hex<<_overRideMode<<std::dec<<std::endl; 
		}
	}
}

CpiRegBus::~CpiRegBus()
{
    if (_cpiDataSeqManager) delete _cpiDataSeqManager;
	if (_mergeTbl) delete _mergeTbl;
}

std::string CpiRegBus::getName(bool fullPath) const 
{
	if (fullPath) return _iInfo.getPathName()+"."+_getName(_segId);
	return _getName(_segId);
}

int CpiRegBus::devIoctl(int ioCmd, void *ioArgs)
{
  return _instrPci.getCpiDevice().devIoctl(ioCmd, _segId, ioArgs);
}


bool CpiRegBus::dmaEnabled(bool rdMode) const
{
	return (_overRideMode & (rdMode ? RDma_OverRide : WDma_OverRide)) == 0;
}

Cosmos::ulong64 CpiRegBus::getMirroredStatus()
{
	//return *_mirroredStatus;
	// Use an atomic 64bit transfer to assure thread safety.
	volatile unsigned long long value(0);
	asm volatile ("movsd (%0), %%xmm0\n\t"
				  "movsd %%xmm0, (%1)\n\t"
				  : /* No output */
				  : "r" (_mirroredStatus), "r" (&value)
				  : /*"ebx"*/
				  );
	return value;
}

//------------------------------------------------------------------------------
void CpiRegBus::setupBusInfo(const Cosmos::BitMask &bmask)
{
	_rsrcWriter->setupBusInfo(*this, bmask);

    // Enable/Disable statusPoller / Tagging mechanism for multi-process Instancing mode.
    //  The poller/tagging usage is isolated to the process owning the segment for Unison test-execution.
    //  All other users run in the 'old-school' register read / bit checking.
    Core::TesterBus::InstanceTable &instanceTbl(Core::TesterBus::InstanceTable::Reference());
    (void) instanceTbl;
    if (_overRideMode & Poll_OverRide) 
        _segPollAllocated = false; // Disable polling / tagging.
    else if (Cosmos::CapServer::getServerMode() == Cosmos::CapServer::ShrSysSrv)
        _segPollAllocated = false; // cmiServer cannot use StatusPoller / Tag mechanism
    else if (instanceTbl.isActive()) // With instancing, shared buss cannot tag.  Seg0 is always shared.
        _segPollAllocated = (!instanceTbl.isBusShared(_iInfo.getSlotId(), _segId)
                             && instanceTbl.isBusActive(_iInfo.getSlotId(), _segId));
    else
        _segPollAllocated = true;  // Non instancing / other process. Default to Poller/Tagging are usable.
}

//------------------------------------------------------------------------------
void CpiRegBus::SegBusRsrcWriter::setupBusInfo(CpiRegBus &rbus, const Cosmos::BitMask &bmask)
{
	setBaseMask(rbus, bmask);
    unsigned hmask(calcRsrcMask(getNeededHwRsrcs(bmask)));
    setHwMask(rbus, hmask);

	if (isSimMode()) {
        unsigned int barSize = (hmask | 0x7fff) +1;
        static_cast<ClaimablePciDevice&>(rbus._instrPci.getCpiDevice()).setBarSize(rbus._segId, barSize);
    }
	else { // Real mode, match to Barspace size.
		unsigned int barSize  = rbus._instrPci.getCpiDevice().getBarSize(rbus._segId);
		if (hmask > barSize) {
			std::stringstream detail;
			detail<<"ResourceSetup err: needed space="<<std::hex<<(hmask|FuncMask)
				  <<", BarSize="<<barSize-1;
			COSMOS_THROW(Cosmos::RuntimeError, 
						 (rbus.getName()+"CpiRegBus::setupBusInfo error"), detail.str());
		}
		unsigned int barMask(calcRsrcMask((barSize>>RsrcShft)-4));
		if (barMask > hmask)
			setHwMask(rbus, barMask);
	}
}

void CpiRegBus::assignRsrcId(const Core::ResourceId &newId)
{
	if (_rsrcId->getMask().any() && !_rsrcId->getMask().fullyContains(newId.getMask())) {
		std::stringstream detail;
		detail<<"NewId="<<newId<<", currId="<<*_rsrcId;
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (getName()+":CpiRegBus:assignRsrcId() Non-contained RsrcId detected"), detail.str());
	}
	_rsrcId = &newId;
}

//------------------------------------------------------------------------------
void CpiRegBus::setResource(const Core::Resource &rsrc, Core::Register &reg)
{
	if (!rsrc.any())
		reg.setRsrcCode(NoopRsrc & _hwMask);
	else if (_baseMsk.isSingle() || _baseMsk.empty()) // We are a global only select.
		reg.setRsrcCode(0);
	else 
        _rsrcWriter->setResource(rsrc,reg,*this);
}

CpiRegBus::SegBusRsrcWriter *CpiRegBus::SegBusRsrcWriter::setWriter(CpiRegBus &rbus) 
{
    Cosmos::Mutex::Lock lock(rbus._segMutex);
    SegBusRsrcWriter *prev(rbus._rsrcWriter);
    rbus._rsrcWriter = this; // Swap to use new writer.
    return (prev == this) ? 0 : prev; // If same as prev, do not return valid pointer.
}

CpiRegBus::SegBusRsrcWriter &CpiRegBus::SegBusRsrcWriter::getWriter(CpiRegBus &rbus) 
{
    return *rbus._rsrcWriter;
}

//------------------------------------------------------------------------------
CpiRegBus::SegBusRsrcWriter::SegBusRsrcWriter() {
}

CpiRegBus::SegBusRsrcWriter::~SegBusRsrcWriter() {
}

void CpiRegBus::SegBusRsrcWriter::setAllRsrcCode(CpiRegBus &bus, Core::Register &reg)
{
    reg.setRsrcCode(AllRsrc & bus._hwMask);
}

void CpiRegBus::SegBusRsrcWriter::setNoopRsrcCode(CpiRegBus &bus, Core::Register &reg)
{
    reg.setRsrcCode(NoopRsrc & bus._hwMask);
}

void CpiRegBus::SegBusRsrcWriter::setGrpRsrcCode(CpiRegBus &bus, Core::Register &reg)
{
    reg.setRsrcCode(RmskRsrc & bus._hwMask);
}

void CpiRegBus::SegBusRsrcWriter::shiftRsrcCode(CpiRegBus &bus, Core::Register &reg, unsigned int code)
{
    reg.setRsrcCode((code << RsrcShft) & bus._hwMask);
}

void CpiRegBus::SegBusRsrcWriter::setBaseMask(CpiRegBus &bus, const Cosmos::BitMask &msk) 
{
    bus._baseMsk = msk;
}

void CpiRegBus::SegBusRsrcWriter::setHwMask(CpiRegBus &bus, unsigned msk)
{
    bus._hwMask = msk;
}

int CpiRegBus::SegBusRsrcWriter::getNeededHwRsrcs(const Cosmos::BitMask &msk) 
{
    return msk.last() - msk.first() +1; 
}

unsigned CpiRegBus::SegBusRsrcWriter::calcRsrcMask(int need)
{
	if (need <=    1) return GlblOnly;
	if (need <=   28) return Grp28Cfg;
	if (need <=   60) return Grp60Cfg;
	if (need <=  124) return Gr124Cfg;
	if (need <=  252) return Gr252Cfg;
	if (need <=  508) return Gr508Cfg;
	if (need <= 1020) return G1020Cfg;
	if (need <= 2044) return G2044Cfg;
	return GlblOnly;
}
	
unsigned CpiRegBus::SegBusRsrcWriter::calcRsrcMemP(int idx, bool isWr)
{
    using namespace CPIN_ONLY::SEG1::CPIN; // Read SegIP RsrcMaskPointer RM_EXT bits.
    unsigned rval(((idx << (RSRC_MSK_P_RM_EXT_OFFSET - RSRC_MSK_P_ADR_WE_OFFSET)) & RSRC_MSK_P_RM_EXT)
                  | RSRC_MSK_P_ADR_WE | ((idx <<  RSRC_MSK_P_ADR_OFFSET) & RSRC_MSK_P_ADR)
                  | (isWr ? RSRC_MSK_P_RM_WR    // Load rsrcMem[index] from RsrcMask for all segments.
                     :      RSRC_MSK_P_RM_RD)); // Re-using loaded data. Put rsrcMem[idx] into RsrcMask for all segments.
    return rval;
}
	
unsigned int CpiRegBus::SegBusRsrcWriter::getBroadcastCapacity(CpiRegBus &bus, Core::Register &reg)
{
    if (bus._hwMask == GlblOnly) return 0; // Global only resources == No Broadcast
    if (isSimMode()) return 512; // 512 is the default.
    reg.setRegisterBus(bus);
    using namespace CPIN_ONLY::SEG1::CPIN; // Read SegIP RsrcMaskPointer RM_EXT bits.
    reg.write(RSRC_MSK_P, RSRC_MSK_P_ADR_WE | RSRC_MSK_P_RM_EXT); // Set to location 448, expect read of 64 minimum
    unsigned rval(reg.read(RSRC_MSK_P));
    rval &= RSRC_MSK_P_RM_EXT;
    if (!rval) return 0; // No readback of RsrcMem address extension bits, Broadcast not supported.
    rval >>= RSRC_MSK_P_RM_EXT_OFFSET;
    unsigned sz(128);
    while((rval>>=1) != 0) sz *= 2;
    return sz;
}

void CpiRegBus::SegBusRsrcWriter::writeResourceMemIndex(Core::Register &reg, unsigned idx, bool isWr) 
{
    using namespace CPIN_ONLY::SEG1::CPIN; // Read SegIP RsrcMaskPointer RM_EXT bits.
    reg.setRsrcCode(0);
    unsigned rmpVal(calcRsrcMemP(idx, isWr));
    reg.write(RSRC_MSK_P, rmpVal);
}

//------------------------------------------------------------------------------
void DfltCpiRsrcWriter::setResource(const Core::Resource &rsrc, Core::Register &reg, CpiRegBus &rbus)
{
    // Something selected to get here. IE. Nulls are handled at parent rbus.

    Cosmos::BitMask tmpRsrc(rbus.getBaseMask());	// Mask to our resources.
    rsrc.andToMask(tmpRsrc, false); // First access without siteMask.
    if (!tmpRsrc.isSingle())		
        tmpRsrc &= rsrc.getSiteRsrcs(); // Not single, mask to site resources.
	
    if (tmpRsrc.isSingle()) { // Directly use individual resource, siteless or sited.
        int rval(tmpRsrc.first() - rbus.getBaseRsrc());
        shiftRsrcCode(rbus, reg, rval);
    }
    else if (!tmpRsrc.any())
        setNoopRsrcCode(rbus, reg); // Nothing selected, use noop resource.
    else if (tmpRsrc.fullyContains(rbus.getBaseMask()))
        setAllRsrcCode(rbus, reg); // All rsrcs - hardwired selection.
    else { // We have rsrcMask, write it.
        using namespace CPIN_ONLY::SEG1::CPIN; // Reset pointer and clear RsrcMask.
        reg.setRsrcCode(0);
        reg.write(RSRC_MSK_P, RSRC_MSK_P_CLR | RSRC_MSK_P_ADR_WE);
        for(int r(rbus.getBaseRsrc()); (r <= tmpRsrc.last()); r+=64)
            reg.write64(RSRC_MSK, tmpRsrc.extract(r));
        setGrpRsrcCode(rbus, reg);
    }
}

void DfltCpiRsrcWriter::setForBroadcast(const Cosmos::BitMask &bcstMask, Core::Register &reg, CpiRegBus &rbus)
{
    Cosmos::BitMask tmpRsrc(rbus.getBaseMask()); // Focus to rBus resources.
    tmpRsrc &= bcstMask;
    using namespace CPIN_ONLY::SEG1::CPIN; // Reset pointer and clear RsrcMask.
    reg.setRsrcCode(0);
    reg.write(RSRC_MSK_P, RSRC_MSK_P_CLR | RSRC_MSK_P_ADR_WE);
    for(int r(rbus.getBaseRsrc()); (r <= tmpRsrc.last()); r+=64)
        reg.write64(RSRC_MSK, tmpRsrc.extract(r));
}



void CpiRegBus::init(Core::HWContext &hwc)
{
    if (_segId == 0) // no DataSequencer on SEG0
	return;

    if(_cpiDataSeqManager == NULL)
	COSMOS_THROW(Cosmos::RuntimeError, 
		     (getName()+"CpiRegBus::init called for uninitialized cpiDataSeq"), "");

    _cpiDataSeqManager->init(hwc);
}

void CpiRegBus::reset(Core::HWContext &hwc)
{
    if (_segId == 0) // no DataSequencer on SEG0
	return;

    if(_cpiDataSeqManager == NULL)
	COSMOS_THROW(Cosmos::RuntimeError, 
		     (getName()+"CpiRegBus::reset called for uninitialized cpiDataSeq"), "");

    _cpiDataSeqManager->reset(hwc);
}

const Core::ResourceId &CpiRegBus::getRsrcId() const
{
	return *_rsrcId;
}

int CpiRegBus::getBaseRsrc() const 
{
	if (_baseMsk.empty()) return _iInfo.getSlotId();
	return _baseMsk.first();
}

void CpiRegBus::write(unsigned int hwaddr, unsigned int value)
{
	*((volatile unsigned int *)(hwaddr + (unsigned char *)_memMap)) = value;
}

void CpiRegBus::write64(unsigned int hwaddr, Cosmos::ulong64 value)
{
  if ((_overRideMode & W64_OverRide) || (hwaddr & 0x4)) // Drop to individual 32 bit wreites if overriden or mis-aligned address
		RegisterBus::write64(hwaddr, value);
	else
		Write64SSE2(hwaddr + reinterpret_cast<uintptr_t>(_memMap), value);	// 32_to_64_porting
}

unsigned int CpiRegBus::read(unsigned int hwaddr)
{
        volatile unsigned int regData = *((volatile unsigned int *)(hwaddr + (unsigned char *)_memMap));
        VALGRIND_MAKE_MEM_DEFINED(&regData, sizeof(unsigned int));
        return regData;

        //	return *((volatile unsigned int *)(hwaddr + (unsigned char *)_memMap));
}

Cosmos::ulong64 CpiRegBus::read64(unsigned int hwaddr)
{
	if (_overRideMode & R64_OverRide)
		return RegisterBus::read64(hwaddr);
	// 32_to_64_porting
	return Read64SSE2(hwaddr + reinterpret_cast<uintptr_t>(_memMap));
}

//------------------------------------------------------------------------------
std::string CpiRegBus::getDmaExceptionDetail(unsigned int errCode)
{
	Core::HwAccess reg;
	using namespace CPIN_ONLY::SEG1::CPIN;
	reg.setRegisterBus(tracedSelf());
	unsigned int dstat(reg.read(DMA_CSR)); // read and clear error since we are throwing an exception at point of issue.
	reg.write(DMA_CSR, (DMA_CSR_MRX_ERR | DMA_CSR_RDR_ERR | DMA_CSR_SPF_ERR | DMA_CSR_CPL_ERR |	DMA_CSR_SEQ_ERR));
	std::stringstream detail;
	detail<<"DMA_CSR=0x"<<std::hex<<dstat<<std::dec;
	bool err(dstat & (DMA_CSR_MRX_ERR | DMA_CSR_RDR_ERR | DMA_CSR_SPF_ERR | DMA_CSR_CPL_ERR |	DMA_CSR_SEQ_ERR));
	if (!err && (errCode & 0x40000000)) 
		detail<<" DMA timeout but status reports success";
	else 
		detail<<", "<<Cosmos::ErrorData::getSysErrNumString(errCode & 0xffff);

	return detail.str();
}

unsigned int CpiRegBus::getOverRideMode() {
    return _overRideMode;
}

void CpiRegBus::dmaWrite(unsigned int hwaddr, const Cosmos::ConstArrayOfInt &arr)
{
	if (arr.size() == 0) return;

	if ((_segId == 0) || (_overRideMode & WDma_OverRide))
		RegisterBus::dmaWrite(hwaddr, arr);
	else if (arr.size() < _dmaWrTune) {
		const Cosmos::ConstArrayOfLongLong larr((const Cosmos::long64*)arr.getBuffer(), arr.size()/2, false);
		for(int i(0); i < larr.size(); ++i)
			write64(hwaddr, larr[i]);
		if (arr.size() > larr.size()*2) // For odd remainder use 32-but access
			write(hwaddr, arr[larr.size()*2]);
	}
	else {
		const int *buffer(arr.getBuffer());
		long long arrSize(arr.size());
		const int xferChunk(1<<28); // Limit to 1GByte at a time
		while (arrSize > 0) { // Loop in chunks until all done. Needed for WDSP large transfers
			int xferSize(arrSize < xferChunk ? arrSize : xferChunk);
			PHX_IOCTL_PARMS dmaBuf(hwaddr, const_cast<int *>(buffer), xferSize*sizeof(int));
			VALGRIND_MAKE_MEM_DEFINED(&dmaBuf, sizeof(dmaBuf));
		_instrPci.getCpiDevice().devIoctl(PHX_IOCTL_DMA_HYDRANT_WRITE, _segId, &dmaBuf);
		if (dmaBuf.count < 0) {	// An error occurred
                    if ((dmaBuf.count & 0xFFFF) == EINTR) {
			COSMOS_THROW(Cosmos::DmaInterrupt, (getName()+"CpiRegBus::dmaWrite interrupt"), "");
                    }
                    else {
			COSMOS_THROW(Cosmos::HwError, (getName()+"CpiRegBus::dmaWrite error"), 
                                     getDmaExceptionDetail(dmaBuf.count));
                    }
                }
			buffer += xferSize;
			arrSize -= xferSize;
		}
	}
}

void CpiRegBus::dmaRead(unsigned int hwaddr, Cosmos::ArrayOfInt &arr)
{
	if (arr.size() == 0) return;

	if ((_segId == 0) || (_overRideMode & RDma_OverRide))
		RegisterBus::dmaRead(hwaddr, arr);
	else if (arr.size() < _dmaRdTune) {
        if (_overRideMode & RDmaTune32_OverRide) {
            for(int i(0); i < arr.size(); ++i)
                arr[i] = read(hwaddr);
        }
        else { // RD DMA tune to 64 bit access where possible.  The split reads will inc correctly with 64bit OS.
            Cosmos::ArrayOfLongLong larr((Cosmos::long64*)arr.getBuffer(), arr.size()/2, false);
            for(int i(0); i < larr.size(); ++i)
                larr[i] = read64(hwaddr); // Allow override if set
                // TODO:  find a suitable replacement for Read64SSE2, see SPR178673
            if (arr.size() > larr.size()*2) // For odd remainder use 32-but access
                arr[larr.size()*2] = read(hwaddr);
        }
	}
	else {
		int *buffer(arr.getBuffer(false));
		long long arrSize(arr.size());
		const int xferChunk(1<<28); // Limit to 1GByte at a time
		while (arrSize > 0) { // Loop in chunks until all done. Needed for WDSP large transfers
			int xferSize(arrSize < xferChunk ? arrSize : xferChunk);
			PHX_IOCTL_PARMS dmaBuf(hwaddr, buffer, xferSize*sizeof(int));
			VALGRIND_MAKE_MEM_DEFINED(&dmaBuf, sizeof(dmaBuf));
		_instrPci.getCpiDevice().devIoctl(PHX_IOCTL_DMA_HYDRANT_READ, _segId, &dmaBuf);
                VALGRIND_MAKE_MEM_DEFINED(arr.getBuffer(), arr.size()*sizeof(int));
		if (dmaBuf.count < 0) {	// An error occurred
                    if ((dmaBuf.count & 0xFFFF) == EINTR) {
			COSMOS_THROW(Cosmos::DmaInterrupt, (getName()+"CpiRegBus::dmaRead interrupt"), "");
                    }
                    else {
			COSMOS_THROW(Cosmos::HwError, (getName()+"CpiRegBus::dmaRead error"), 
                                     getDmaExceptionDetail(dmaBuf.count));
                    }
                }
			buffer += xferSize;
			arrSize -= xferSize;
		}
	}
}

void CpiRegBus::dmaScatter(const Core::ConstDmaScatterArray &arr)
{
	if ((_segId == 0) || (_overRideMode & SDma_OverRide))
		RegisterBus::dmaScatter(arr);
	else {
		PHX_IOCTL_PARMS dmaBuf(0, const_cast<Core::DmaScatterData *>(arr.getBuffer()), arr.size()*sizeof(Core::DmaScatterData));
		_instrPci.getCpiDevice().devIoctl(PHX_IOCTL_DMA_SCATTER_WRITE, _segId, &dmaBuf);

		if (dmaBuf.count < 0) {	// An error occurred
                    if ((dmaBuf.count & 0xFFFF) == EINTR) {
			COSMOS_THROW(Cosmos::DmaInterrupt, (getName()+"CpiRegBus::dmaScatter interrupt"), "");
                    }
                    else {
                        
			COSMOS_THROW(Cosmos::HwError, (getName()+"CpiRegBus::dmaScatter error"), 
                                     getDmaExceptionDetail(dmaBuf.count));
                    }
                }
	}
}

void CpiRegBus::dmaAccess(const Core::DmaAccessBuffer &buf, Cosmos::ArrayOfInt &rarr) 
{
    if ((_segId == 0) || (_overRideMode & ADma_OverRide) || 
        (((buf.containedOperations() & Core::DmaAccessBuffer::AllOpMask) == Core::DmaAccessBuffer::RegRdOp) && 
         ((buf.requestedRds()+buf.requestedIndRds()) < _dmaAccBufRdTune)))
		RegisterBus::dmaAccess(buf, rarr);
	else {
	  PHX_IOCTL_PARMS dmaBuf(buf.containedOperations(),
		                       const_cast <Core::BufferedAccessData*> (buf.getBufferedAccessArray().getBuffer()), buf.size(), // The BufferedAccessArray is the list of DMA instructions
		                       rarr.getBuffer(false), rarr.size()); // The array to place any read results
		VALGRIND_MAKE_MEM_DEFINED(&dmaBuf, sizeof(dmaBuf));
		_instrPci.getCpiDevice().devIoctl(PHX_IOCTL_DMA_ACCESS_BUFFER, _segId, &dmaBuf);
                VALGRIND_MAKE_MEM_DEFINED(rarr.getBuffer(), rarr.size()*sizeof(int));

		if (dmaBuf.count < 0)  {	// An error occurred
                    if ((dmaBuf.count & 0xFFFF) == EINTR) {
			COSMOS_THROW(Cosmos::DmaInterrupt, (getName()+"CpiRegBus::dmaAccess interrupt"), "");
                    }
                    else {
			COSMOS_THROW(Cosmos::HwError, (getName()+"CpiRegBus::dmaAccess error"), 
                                     getDmaExceptionDetail(dmaBuf.count));
                    }
                }
	}
}

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
void CpiRegBus::createDataSeqManager(CpiRegBus &regBus0)
{
    if (_segId == 0)  // no DataSequencer on SEG0
	COSMOS_THROW(Cosmos::RuntimeError, 
		     (getName()+"CpiRegBus::createDataSeqManager illegal call for segment 0"), "");

    if(_cpiDataSeqManager != NULL)
	COSMOS_THROW(Cosmos::RuntimeError, 
		     (getName()+"CpiRegBus::createDataSeqManager called for already initialized _cpiDataSeqManager"), "");
    
    _cpiDataSeqManager = new CpiDataSeqManager(regBus0, *this);
}

int CpiRegBus::getDataSeqUid()
{
    if(_cpiDataSeqManager == NULL)
	COSMOS_THROW(Cosmos::RuntimeError, 
		     (getName()+"CpiRegBus::getDataSeqUid called for uninitialized _cpiDataSeqManager"), "");

    return _cpiDataSeqManager->getUid();
}

Core::DataSequencer* CpiRegBus::createDataSequencer()
{
    if (_segId == 0) // no DataSequencer on SEG0
	COSMOS_THROW(Cosmos::RuntimeError, 
		     (getName()+"CpiRegBus::createDataSequencer: illegal call for segment 0"), "");

    if(_cpiDataSeqManager == NULL)
	COSMOS_THROW(Cosmos::RuntimeError, 
		     (getName()+"CpiRegBus::createDataSequencer called for uninitialized _cpiDataSeqManager"), "");

    return _cpiDataSeqManager->createDataSequencer();
}

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
CpiRegBus::DataFlowTag::DataFlowTag(unsigned int id, unsigned int udly, CpiRegBus &bus):
	Tag(udly), _id(id), _parent(bus)
{
	accumTimeOut(10000); // Allow 10ms for the basic dataFlowTag.
}

CpiRegBus::DataFlowTag::~DataFlowTag()
{
}

bool CpiRegBus::DataFlowTag::canMerge(Cosmos::MicroSecDelay::DelayItem *itm)
{ 
	DataFlowTag *rhs(dynamic_cast<DataFlowTag*>(itm));
	if (!rhs) return false;
	if (getRefCount() > 1) return false; // If referenced by others, we cannot change our content.
	if (&rhs->_parent != &_parent) return false; // Different bus, we cannot merge with it.

	// By definition our delays can merge.
	if (rhs->_id > _id)
		_id = rhs->_id; // Update ID to later time.

	// Append any remaining active events, if tag has not occured all events must be active.
	bool idOccured(_parent.getMirroredTagId() >= rhs->_id);
	for(unsigned int i(0); i < rhs->_evTbl.size(); ++i)
		if (!idOccured || !rhs->_evTbl[i].hasOccured(false))
			append(rhs->_evTbl[i], rhs->maxTimeOut());

	return true;
}

int CpiRegBus::DataFlowTag::resolveDelay(bool okToSuspend)
{
	if (_parent.getMirroredTagId() < _id) {
		if (hasTimedOut()) 
			_parent.resyncMirroredTagId();
		else
			return 0;
	}
	// Dly Tag detected, now look for events.

	if (okToSuspend && !(_overRideMode & IWait_OverRide))
		while (!hasTimedOut()) { // If allowed, wait for HW interrupt on active events.
			Core::HwStatus::Event *ev(firstActiveEvent());
			if ((!ev) || (!ev->getItem().valid())) break;
			const MirrorBit *mbit(dynamic_cast<const MirrorBit*>(&ev->getItem().get()->wrappedSelf()));
			if (!mbit) break;
			if ((_parent._dlyEvent) && // Do not use interupts for delay waits less than tunepoint.
				((int) initialDelay() < _dlyIwTune) && 
				(_parent._dlyEvent->getItem() == ev->getItem())) break;

			COSMOS_ABORT_CHECK("CpiRegBus::DataFlowTag::resolveDelay","Wait for event");

			CpiRegBus &bus(mbit->cpiRegBus());
			if (!bus.pollerActive()) break; // Poller not active.

			Core::HwStatus::EventTbl evtTbl;
			evtTbl.push_back(*ev);
			bus.waitForEvent(evtTbl, maxTimeOut()); // Setup Driver interrupt.
			*ev = evtTbl[0]; // Make sure we copy back hasOccurred
			break;
		}

	if (firstActiveEvent()) 
		return 0;			 // Active events remaining delay unknown.

	if (hasTimedOut())
		for(unsigned int i(0); i < _evTbl.size(); ++i)
			if (_evTbl[i].hasTimedOut()) {
				_parent.accumError("CPI.EventTimeout"+_evTbl[i].getName());
				break;
			}
	return -1; 				// No active events exist.
}

bool CpiRegBus::waitForEvent(Core::HwStatus::EventTbl &evtTbl, int usTimeOut)
{
	Cosmos::ulong64 intrBits = 0ll; // Build up a mask of all bits we are interested in
	Cosmos::ulong64 intrPolarity = 0ll; // Build up a mask of all bits we are interested in
	const Core::HwStatus::EventTbl::const_iterator etr(evtTbl.end());
	for (Core::HwStatus::EventTbl::iterator itr(evtTbl.begin()); itr != etr; ++itr) {
        Core::HwStatus::Item *itm(itr->getItem().get());
        if (!itm) continue;
		const MirrorBit *mbit(dynamic_cast<const MirrorBit*>(&itm->wrappedSelf()));
		if (!mbit) continue; // If this item is not a mirror bit, then ignore it
		if (itr->hasOccured(false) || itr->hasTimedOut())
			continue; // Already satisfied, skip to next
		intrBits |= mbit -> getMirrorMask(); // Set bits to wait for and and polarity
		if (itr->getCondition() == Core::HwStatus::IsSet)
			intrPolarity |= mbit -> getMirrorMask();
	}
	if (!intrBits) 
		return true; // Already satisfied during procesing time.

	// Call driver ioctl to wait for interrupt. Interrupted bits in cmplMask
	PHX_IOCTL_INTR intrBuf(intrBits, intrPolarity, 0, usTimeOut);
	_instrPci.getCpiDevice().devIoctl(PHX_IOCTL_WAITINTR, _segId, &intrBuf);
	// Iterate back through all the events and set occurred for each bit completed
	for (Core::HwStatus::EventTbl::iterator itr(evtTbl.begin()); itr != etr; ++itr) {
		const MirrorBit *mbit(dynamic_cast<const MirrorBit*>(itr->getItem().get()));
		if (!mbit) continue; // If this item is not a mirror bit, then ignore it
		if (mbit -> getMirrorMask() & intrBuf.cmplMask)
			itr->hasTransitioned(); // Trigger query of status.
	}
	return true;
}

unsigned int CpiRegBus::_getRecievedTag() // Called within the local mutex lock.
{
	if (pollerActive()) {
		unsigned char readLsb(getMirroredStatus()>>56);
		unsigned char prevLsb(_recievedTag & 0xff);
		if (readLsb != prevLsb) {
			_recievedTag &= ~0xff;	// Mask out LSB
			if (readLsb < prevLsb) _recievedTag += 0x100; // Bump upper bits.
			_recievedTag |= readLsb; // Or in new LSB
		}
	}
	return _recievedTag;
}

void CpiRegBus::_resyncRecievedTag(unsigned int id) 
{
	using namespace CPIN_ONLY::SEG0; // TagDelay is same on all segments.
	read(CPIN::TAGDELAY); // Read hw forcing a resync.
	_recievedTag = id;
	accumError("CPI.DataFlow.TagResync");
}

void CpiRegBus::resyncMirroredTagId(bool clr)
{
	using namespace CPIN_ONLY::SEG0; // TagDelay is same on all segments.
	Cosmos::Mutex::Lock lock(_segMutex);
	unsigned int tag(++_allocatedTag);
	unsigned int hwval((tag & 0xff) << 24);
	if (!clr) hwval |= 1;		// Non-zero delay maintains current Delay accumulator value.
	if (_segPollAllocated) write(CPIN::TAGDELAY, hwval); // Write to HW for reflection through mirror data.
	_resyncRecievedTag(tag); // Force a tagId update.
}

unsigned int CpiRegBus::getCurrentTagId()
{
	Cosmos::Mutex::Lock lock(_segMutex);
	return _allocatedTag;
}

unsigned int CpiRegBus::getMirroredTagId()
{
	Cosmos::Mutex::Lock lock(_segMutex);
	return _getRecievedTag();
}

Core::HwStatus::TagPtr CpiRegBus::getTag(unsigned int usDly)
{
	using namespace CPIN_ONLY::SEG0; // TagDelay is same on all segments.
	// Must allocate and write the tag within the mutexLock.
	Cosmos::Mutex::Lock lock(_segMutex);

	unsigned int myTag(++_allocatedTag);
	unsigned int tagVal;
	tagVal  = usDly << 1;	 // Rem LSB of segment timer is 500ns.
	if      (tagVal >= 0x00ffffff) tagVal = 0x00ffffff;
	else if (tagVal ==          0) tagVal = 1; // Assure delay does not clear accumulated value.
	tagVal |= ((myTag & 0xff) << 24); // Lower 8bits is reflected tag part.
	if (_segPollAllocated) write(CPIN::TAGDELAY, tagVal);	// Write to HW for reflection through mirror data.

	if (!pollerActive() || (!_dlyEvent && usDly))	{ // Poller not active or Dly with DlyEvent not setup(Seg0).
		read(CPIN::TAGDELAY); //  Do a dummy read to flush the dataflow path.
		_recievedTag = myTag;
		return new Core::BasicDelayTag(usDly); // Then attach the requested delay.
	}

	unsigned int oldTag(_recievedTag);
	if ((((myTag - _getRecievedTag()) > 255) && ((myTag - oldTag) > 255)) 
		|| (myTag <= _recievedTag)) {
		// We've really got things backed up. 
		// Do a simple READ to flush everything.
		_resyncRecievedTag(myTag);
	}

	// Written to hw, return Tag object.
	DataFlowTag *tag(new DataFlowTag(myTag, usDly, *this));
	if (usDly) {
		unsigned int usTimeout = (usDly + 39999) / 20000;
		usTimeout *= 20000; // Make timeout a 20ms multiple, set to the next higher 20ms tick.
		tag->append(*_dlyEvent, usTimeout);
	}
	return tag;
}


//------------------------------------------------------------------------------
void CpiRegBus::setSegBusActive(bool state)
{
	_segBusActive = state;
	if (!state) {
		_segEventActive = false;
		using namespace CPIN_ONLY::SEG1; // FPGA_REV is same on all segments.
		read(CPIN::FPGA_REV);	// Do a dummy read to trigger segBus Off status.
		write(CPIN::SBUS_STAT, CPIN::SBUS_STAT_RD_TO); // Avoid spurious errors from unconnected segment
	}
}

void CpiRegBus::setSegEventActive(bool state)
{
	_segEventActive = state;
}

//------------------------------------------------------------------------------
void CpiRegBus::accumError(const std::string &ename)
{
	_errCounters[ename]++;
}

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
CpiRegBus::MirrorBit::MirrorBit(CpiRegBus &bus, const std::string &n, Core::HwStatus::BitType t, 
								unsigned int hadd, unsigned int msk, 
								unsigned int txor, bool nz, Cosmos::ulong64 bm):
    HwRegisterStatus(bus, hadd, msk, txor, nz, n, t), _mBit(bm)
{
}

CpiRegBus::MirrorBit::~MirrorBit()
{
}

bool CpiRegBus::MirrorBit::isSet() const 
{
	if (cpiRegBus().pollerActive()) return (cpiRegBus().getMirroredStatus() & _mBit) != 0;
    return HwRegisterStatus::isSet();
}

bool CpiRegBus::MirrorBit::operator==(const Item &itm) const
{
    if (&itm == this) return true; // If same object we are the same.
    return HwRegisterStatus::operator==(itm); // Let base class check.
}

int CpiRegBus::MirrorBit::getPBit() const
{
	int i(0);
	for(Cosmos::ulong64 m(0x10000); i<39; ++i, m*=2)
		if ((_mBit & m) != 0) break;
	if (i > 39) return -1;
	return i;
}

//------------------------------------------------------------------------------
Core::HwStatus::ItemPtr CpiRegBus::registerStatusItem(Core::HwRegisterStatus::Pointer hStat)
{
	if (!hStat.valid())
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (getName()+"CpiRegBus:registerStatusItem Null item given."), "");

	if (!this->isEquivRegBus(hStat->getRegisterBus())) 
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (getName()+":CpiRegBus:registerStatusItem() RegisterBus mis-match."), 
					 ("StatusItem: "+hStat->getName()+", Bus: "+hStat->getRegisterBus().getName()));

	unsigned int hwAddr(0);
	if (hStat->getResourceId().getMask().isMulti()) {
		if (!hStat->getResourceId().getMask().fullyContains(getRsrcId().getMask()))
			COSMOS_THROW(Cosmos::RuntimeError, 
						 (getName()+":CpiRegBus:registerStatusItem() Resource group access not supported."), 
						 ("StatusItem: "+hStat->getName()+", Rsrc: "+hStat->getResourceId().getName()));

		hwAddr = AllRsrc & _hwMask; // All rsrcs - hardwired selection.
	}
	else if (hStat->getResourceId().getMask().isSingle()) {
		int rval(hStat->getResourceId().getMask().first() - getBaseRsrc());
		hwAddr = rval << RsrcShft;
	}
	hwAddr |= hStat->getFunc();

	return registerStatusItem(hStat->getName(), hStat->getType(),
							  hwAddr, hStat->getMask(), hStat->getXor(), hStat->getNZero());
}

Core::HwStatus::ItemPtr CpiRegBus::registerStatusItem(const std::string &iname, Core::HwStatus::BitType bitT,
													  unsigned int hwAdd, unsigned int msk, unsigned int xr, bool nz)
{
	if (pollerActive())
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (getName()+"CpiRegBus:registerStatusItem poller active"),
					 ("Item= "+iname));

	Cosmos::BitMask bMask;
	bMask.insert(0,msk);
	if (_segId == 0) {
		if ((xr != 0) || !bMask.isSingle() ||
			((hwAdd != CPIN_ONLY::SEG0::CPIN::SEG0_STATL) &&
			 (hwAdd != CPIN_ONLY::SEG0::CPIN::SEG0_STATU))) {
			std::stringstream detail;
			detail<<"Item= "<<iname<<std::hex<<", Addr 0x"<<hwAdd
				  <<", Mask 0x"<<msk<<", Xor 0x"<<xr<<std::dec;
			COSMOS_THROW(Cosmos::RuntimeError, 
						 (getName()+"CpiRegBus:registerStatusItem illegal setup"), 
						 detail.str());
		}
		if (hwAdd == CPIN_ONLY::SEG0::CPIN::SEG0_STATU)
			bMask.shift(32);
	}
	else if (hwAdd == CPIN_ONLY::SEG1::CPIN::SEG_STATL) {
		if ((xr != 0) || (!bMask.isSingle()) || (bMask.last() > 15))
			COSMOS_THROW(Cosmos::RuntimeError, 
						 (getName()+"CpiRegBus:registerStatusItem illegal setup"),
						 ("Item= "+iname));
	}
	else { // Allocate a poller bit.
		Cosmos::ulong64 usedBits(0);
		for(PollerItemMap::const_iterator itr(_pollerTable.begin()), 
				etr(_pollerTable.end()); itr != etr; ++itr)
			usedBits |= itr->second->getMirrorMask();
		bMask.insert(0,usedBits);
		int abit(bMask.last());
		if (abit<16) abit = 16;	// Bit16 is first assignable bit.
		else ++abit;			// Allocate next bit.
		if (abit>55) 
			COSMOS_THROW(Cosmos::RuntimeError, 
						 (getName()+"CpiRegBus:registerStatusItem out of space"),
						 ("Item= "+iname));
		bMask  = 0;
		bMask += abit;
	}
	MirrorBit *curr(_pollerTable[iname].get());
	if (!curr) {
		_pollerTable[iname] = curr = new MirrorBit(*this, iname, bitT, hwAdd, 
												   msk, xr, nz, bMask.extract(0));
		if (iname == CpiSegX_Mirror::DAC_NZ)
			_dlyEvent = new Core::HwStatus::Event(curr, Core::HwStatus::IsClear);
	}
	else if ((curr->getType() != bitT) && (curr->getFunc()  != hwAdd) &&
			 (curr->getMask() != msk)  && (curr->getNZero() != nz) &&
			 (curr->getXor()  != xr))
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (getName()+"CpiRegBus:registerStatusItem duplicate name"),
					 ("Item= "+iname));
	return curr;
}

bool CpiRegBus::setupStatusPoller(bool enable, Core::Register &reg, Core::Register &seg0, bool extOk)
{
	resyncMirroredTagId(); // Before anything else resync the Tags.

    if (!_segPollAllocated) return false; // enable = false;
        
    using namespace CPIN_ONLY;
    if (_segId == 0) { // Seg0 simply enable/disable for registration.
		if (enable) { // If trying to enable first check that Mirroring is on.
			unsigned int ictl(reg.read(SEG0::CPIN::ITR_CTL));
			enable = ((ictl & SEG0::CPIN::ITR_CTL_MIR_EN) != 0);
		}
	}
	else { // Force poller off for possible reload.
		reg.write(SEG1::CPIN::STP_CSR, SEG1::CPIN::STP_CSR_EN_WE);
		reg.read(SEG1::CPIN::STP_CSR); // Do a read to assure poller is shutdown.
	}

	_activePollerSize = 0;
	_pollerPriTbl.clear();
	if (!enable) return false;	// Disable request, return.
	
    if (!_segPollAllocated || ((_segId != 0) && (_overRideMode & Poll_OverRide))) // Force poller to disable external access.
        extOk = false; // Cannot fully disable otherwise DMA and interupts quit working.

    // Otherwise, reprogram the Mir_Msk and Status poller (Seg1/2).
    union {
        unsigned int w[2];
        Cosmos::ulong64 q;
    } definedBits;
    definedBits.q=0;
    
	// First isolate the Bits by register/priority and also build up the definedBits.
	typedef std::map<unsigned int, std::vector<MBitPtr> > PollerRegs;
	PollerRegs regItems;
	for(PollerItemMap::const_iterator itr(_pollerTable.begin()), 
			etr(_pollerTable.end()); itr != etr; ++itr) {
		definedBits.q |= itr->second->getMirrorMask();
		if (itr->second->getFunc() != SEG1::CPIN::SEG_STATL) { // Do not poll on internal bits.
			unsigned int hwAddr(itr->second->getFunc());
			if (_pollerPrioritizer) // Priority is bits 24-31.
				hwAddr |= _pollerPrioritizer->getPriority(hwAddr) << 24;
			regItems[hwAddr].push_back(itr->second);
		}
	}
	// Mask-out the undefined bits.
	seg0.write(SEG0::CPIN::MIR_MSKL_S0+(_segId*0x400), ~definedBits.w[0]);
	seg0.write(SEG0::CPIN::MIR_MSKU_S0+(_segId*0x400), ~definedBits.w[1]);
	seg0.read(SEG0::CPIN::MIR_MSKU_S0);	// Assure mask is inplace before poller setup.

	if (_segId != 0) {
		// A Poller Priority zero entry is always needed to reflect the Tag value, 
		//  so create a dummy Priority zero entry if needed.
		//  Use a hard-wired bit for no activity to minimize bus traffic.
		if (regItems.empty() || ((regItems.begin()->first && 0xff000000) != 0)) {
			Cosmos::ulong64 msk(0); 
			if (definedBits.q != 0) {
				msk  =  (definedBits.q << 1) & 0x00ffffffffff0000LL;
				msk &= ~definedBits.q;
			}
			if (!msk) msk = 0x10000; // Default to bit16.
			regItems[SEG1::CPIN::SBUS_STAT].push_back(new MirrorBit(*this, "SEGX_DUMMY0", Core::HwStatus::Info,
																	SEG1::CPIN::SBUS_STAT, SEG1::CPIN::SBUS_STAT_RATE, 
																	0, true, msk));
		}
		unsigned int locs(0), tag(0), lastPri(0);
		reg.write(SEG1::CPIN::STP_INSTR_P, 0);	// Point to location 0.
		// Walk the status registers and load into the Poller instruction table.
		for(PollerRegs::iterator rItr(regItems.begin()), etr(regItems.end()); rItr != etr; ++rItr) {
			unsigned int hAdd((rItr->first&0x00ffffff));
			unsigned int nPri((rItr->first&0xff000000) >> 24);
			if (nPri != lastPri) {
				while(_pollerPriTbl.size() < nPri)
					_pollerPriTbl.push_back(locs);
				lastPri = nPri; // Move to next priority setup.
			}
			reg.write64(SEG1::CPIN::STP_INSTR, (0x100000000LL | (tag<<24) | hAdd)); // Read the register.
			++locs; //  Read each register once, the bits are processed from the one read.
			for(unsigned int i(0); i < rItr->second.size(); ++i, locs+=3) {
				reg.write64(SEG1::CPIN::STP_INSTR, (0x200000000LL | rItr->second[i]->getXor()));  // Xor data.
				reg.write64(SEG1::CPIN::STP_INSTR, (0x300000000LL | rItr->second[i]->getMask())); // Mask data.
				reg.write64(SEG1::CPIN::STP_INSTR, (0x400000000LL | rItr->second[i]->getPBit() |  // SetBit
													(rItr->second[i]->getNZero()? 0x100:0)));
			}
			if (tag < 7) tag++;		// Tag stops incrementing at 7.
		}
		if (locs >= 255) // Should not be able to happen with 40bit limit on assignment.
			COSMOS_THROW(Cosmos::RuntimeError,  // ( 40 bits * 4 loc = 160 size ) < 256.
						 (getName()+"CpiRegBus:setupStatusPoller table overrun"), "");
		_pollerPriTbl.push_back(locs); // Set last Priority to end of poller table.

		reg.read(SEG1::CPIN::STP_CSR);

		// Clear errors and start the status poller.
		int polladd(extOk?locs:_pollerPriTbl[0]); // If extern ok use full table, else use CPI internal.
		reg.write(SEG1::CPIN::STP_CSR, (SEG1::CPIN::STP_CSR_RD_ERR | 
										SEG1::CPIN::STP_CSR_P0_ERR | 
										SEG1::CPIN::STP_CSR_SQ_ERR | 
										SEG1::CPIN::STP_CSR_EN_WE  | SEG1::CPIN::STP_CSR_EN | 
										SEG1::CPIN::STP_CSR_TSZ_WE | 
										polladd << SEG1::CPIN::STP_CSR_TSZ_OFFSET));
		
		reg.write(SEG1::CPIN::SBUS_CTL, SEG1::CPIN::SBUS_CTL_ST_STP_WE); // Make sure status poller isn't stalled
		resyncMirroredTagId(); // Poller started, resync the mirror value.
		reg.read(SEG1::CPIN::STP_CSR); // Do several reads to assure poller has time 
		reg.read(SEG1::CPIN::STP_CSR); //   for a tag update back to CPU.
		unsigned int stat = reg.read(SEG1::CPIN::STP_CSR);
		resyncMirroredTagId(); // Do final resync before allowing normal system activity.
		if (((stat & SEG1::CPIN::STP_CSR_BSY) == 0) ||
			((stat & (SEG1::CPIN::STP_CSR_RD_ERR | 
					  SEG1::CPIN::STP_CSR_P0_ERR | 
					  SEG1::CPIN::STP_CSR_SQ_ERR)) != 0))
			std::cout<<"**** StatusPoller setup Error: "<<getName()<<" CSR=0x"<<std::hex<<stat<<std::dec<<std::endl;

		_activePollerSize = locs;
	}
	else
		_activePollerSize = 1;

	return true;
}

void CpiRegBus::definePollerPrioritizer(PollerPrioritizer &pri) 
{
	if (_pollerPrioritizer == &pri) return;

	if (_pollerPrioritizer != &DfltCpiPrioritizer::get()) 
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (getName()+"CpiRegBus:definePollerPrioritizer Poller already setup"), 
					 ("NewPrioritizer= "+pri.name()+", Current="+_pollerPrioritizer->name()));

	if (pollerActive())	// If already active it will not take effect so issue error.
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (getName()+"CpiRegBus:definePollerPrioritizer Poller already active"), 
					 ("Prioritizer= "+pri.name()));

	_pollerPrioritizer = &pri;
}

//------------------------------------------------------------------------------
CpiRegBus::PollerPriorityPusher::PollerPriorityPusher(Core::Register &reg, 
													  CpiRegBus &seg, unsigned int pri):
	_priorSize(seg._activePollerSize), _reg(reg), _seg(seg)
{
	Cosmos::Mutex::Lock lock(_seg._segMutex);
    if (!_seg._segPollAllocated) return; // Running without poller, priority setting have no impact.
	if (!_seg.pollerActive() || (pri >= _seg._pollerPriTbl.size())) {
		std::stringstream detail;
		detail<<"TableSize="<<_seg._pollerPriTbl.size()<<", priority="<<pri;
		if (_seg.pollerActive()) 
			COSMOS_THROW(Cosmos::RuntimeError, 
						 (_seg.getName()+"CpiRegBus:PollerPriorityPusher Invalid priority."), detail.str());

		// Poller not active is an error because if re-enabled while a priority 
		//  is supposed to be established, it will not be in effect properly.
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (_seg.getName()+"CpiRegBus:PollerPriorityPusher Poller not active"), detail.str());
	}
	unsigned int nsize(_seg._pollerPriTbl[pri]);
	if (nsize < _priorSize) { // Only shrink on set.
		using namespace CPIN_ONLY::SEG1::CPIN;
		_reg.setRegisterBus(_seg.tracedSelf());	// Repoint the stopping address.
		_reg.write(STP_CSR, STP_CSR_TSZ_WE | nsize << STP_CSR_TSZ_OFFSET);
		_seg._activePollerSize = nsize;
	}
}

CpiRegBus::PollerPriorityPusher::~PollerPriorityPusher()
{
	Cosmos::Mutex::Lock lock(_seg._segMutex);
    if (!_seg._segPollAllocated) return; // Running without poller, priority setting have no impact.
	if (_priorSize > _seg._activePollerSize) { // Only expand on restore.
		using namespace CPIN_ONLY::SEG1::CPIN;
		_reg.setRegisterBus(_seg.tracedSelf());	// Repoint the stopping address.
		_reg.write(STP_CSR, STP_CSR_TSZ_WE | _priorSize << STP_CSR_TSZ_OFFSET);
		_seg._activePollerSize = _priorSize;
	}
}

//------------------------------------------------------------------------------
bool CpiRegBus::statusItemExists(const std::string &iname) const
{
	PollerItemMap::const_iterator itr(_pollerTable.find(iname));
	return (itr != _pollerTable.end());
}

Core::HwStatus::ItemPtr CpiRegBus::getStatusItem(const std::string &iname)
{
	PollerItemMap::iterator itr(_pollerTable.find(iname));
	if (itr != _pollerTable.end()) return itr->second.get();

	Cosmos::ThreadTagger() <<"POLLERDEBGUG "<<this<<" "<<getName()<<" pollerTable="<<_pollerTable.size()<<" not found:"<<iname<<std::endl;
	
	COSMOS_THROW(Cosmos::RuntimeError, 
				 (getName()+"CpiRegBus:getStatusItem Item not available"), 
				 ("Item= "+iname));
}

void CpiRegBus::getStatusItems(Cosmos::ArrayOfString &names) const
{

	names.resize(_pollerTable.size());
	int i(0);
	for(PollerItemMap::const_iterator itr(_pollerTable.begin()), 
			etr(_pollerTable.end()); itr != etr; ++itr, ++i)
		names[i] = itr->first;
}

//------------------------------------------------------------------------------
void CpiRegBus::getPollerItemSet(std::set<Core::HwStatus::Item*> &statusTags) const
{
    // Save the addresses of the HwStatus::Items statusTags objects 
    // that DataSequencer is allowed to wait for.
    statusTags.clear();
    for(CpiRegBus::PollerItemMap::const_iterator itr(_pollerTable.begin()), 
	    etr(_pollerTable.end()); itr != etr; ++itr) {
        statusTags.insert(itr->second);
    }
}

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
void CpiRegBus::resetExternalInterface(Core::Register &reg)
{
	using namespace CPIN_ONLY::SEG1::CPIN; // Using common Seg1/Seg2 CPI registers.
	reg.setRegisterBus(tracedSelf());

	reg.write(SBUS_CTL, SBUS_CTL_ST_STP | SBUS_CTL_ST_STP_WE); // SPR 163207. Don't disable status poller, only stall it
	reg.write(SBUS_CTL, SBUS_CTL_RST); // Reset the segbus

	unsigned int dmyBusStat(reg.read(SBUS_STAT)); // Dmy read for delay.

	reg.write(SBUS_STAT, SBUS_STAT_SB_OFF | SBUS_STAT_RD_TO); // Reset the the off and read timeout status

	unsigned int fpgaRev(reg.read(FPGA_REV)); 
	unsigned int offBusStat(reg.read(SBUS_STAT)); // dmy read for debug support 

	reg.write(SBUS_CTL, SBUS_CTL_ST_STP_WE); // Unstall the status poller
    return;
    // Dummy test to elimnate unused varialble, maintaining debug visibility.
    if (!dmyBusStat || !fpgaRev || !offBusStat) {
    }
}
//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
void CpiRegBus::registerSwRegister(unsigned int addr, Core::SwRegister &swr)
{
	if (addr <= FuncMask) {
		std::stringstream detail;
		detail<<"Addr["<<std::hex<<addr<<std::dec<<"]: "<<swr.getName();
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (getName()+"CpiRegBus::SwRegister illegal address given."), detail.str());
	}

	SwRegMap::iterator itr(_swRegTable.find(addr));
	if (itr == _swRegTable.end())
		_swRegTable[addr] = &swr; // New entry, add SwRegister to table.
	else if (itr->second != &swr) {
		std::stringstream detail;
		detail<<"Addr["<<std::hex<<addr<<std::dec<<"] "<<itr->second->getName()
			  <<" colision with "<<swr.getName();
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (getName()+"CpiRegBus:SwRegister redefinition detected"), detail.str());
	}
}

unsigned int CpiRegBus::mapToHw(unsigned int funcC, Core::RegisterBus::RegException &regR, 
								Core::Register &reg, bool validateAccess)
{
	if (validateAccess) {
		// Periodically we are requested to verify the register / thread setup.
		// This is to look for one thread steping on another thread.
		// REMber the concept is that each CpiRegBus is used exclusively by a thread.
		// The HW can tollerate individual register writes/reads to atomic registers.
		// However accesses involving RsrcMask can get stepped in by another thread 
		//  doing RsrcMask access at the same time. Likewise two threads accessing
		//  the same Hydrand will affect one another.
		// *This code piece is to look for this type of crossover.
	}
	if (funcC <= FuncMask) // Or in rsrc code.
		return funcC | reg.getRsrcCode();

	if ((funcC & ~(_hwMask | FuncMask)) == 0) // Rsrc included (debug / hwStatus usage)
		return funcC;

	SwRegMap::iterator itr(_swRegTable.find(funcC));
	if (itr != _swRegTable.end()) {
		regR.setSwReg(itr->second); // Update the exception for this SwRegister.
		return NoopRsrc & _hwMask; // Return Noop Register address.
	}
	
	std::stringstream detail;
	detail<<"Addr["<<std::hex<<funcC<<std::dec<<"]";
	COSMOS_THROW(Cosmos::RuntimeError,
				 (getName()+"CpiRegBus non-existent SwRegister accessed"), detail.str());
}

std::string CpiRegBus::determineRegisterName(unsigned int hwaddr)
{
	std::string path;
	unsigned int rsrcCode(hwaddr & ~FuncMask);
	unsigned int funcCode(hwaddr &  FuncMask);
	const XDB::RegisterInfo *reg(getRegisterTable().findReg(funcCode, &path));
	if (reg) path+=reg->getName();
	else     path+=RegisterBus::determineRegisterName(funcCode);

	if (rsrcCode != 0) {
		if      (rsrcCode == (AllRsrc  & _hwMask)) path+="[All]";
		else if (rsrcCode == (RmskRsrc & _hwMask)) path+="[Grp]";
		else if (rsrcCode == (NoopRsrc & _hwMask)) path+="[Nop]";
		else {
			unsigned int rsrcId(rsrcCode >> RsrcShft);
			std::stringstream rname;
			if (rsrcCode <  (NoopRsrc & _hwMask)) rname<<"["<<rsrcId<<"]";
			else rname<<"[0x"<<std::hex<<rsrcId<<std::dec<<"]";
			path+=rname.str();
		}
	}
    std::stringstream rnameHex;
    rnameHex<<" 0x" <<std::hex<< hwaddr<<std::dec;
    path+=rnameHex.str();
    return path;
}

const XDB::RegisterTable &CpiRegBus::getRegisterTable()
{
	return *_regTbl;
}

void CpiRegBus::updateRegTable(const XDB::RegisterTable &tbl)
{
	_regTbl = &tbl;
}

void CpiRegBus::mergeRegTable(const XDB::RegisterTable &tbl) 
{
	if (tbl.empty() || (&tbl == _regTbl)) return;
	if (_regTbl->empty())
		updateRegTable(tbl);
	else if (!_mergeTbl) {
		_mergeTbl = new XDB::RegisterTable(tbl, *_regTbl);
		updateRegTable(*_mergeTbl);
	}
	else if (_mergeTbl->merge(tbl)) {
		_regTbl = &tbl;
		updateRegTable(*_mergeTbl); // Trigger simTable rebuild.
	}
}

//------------------------------------------------------------------------------
// Used to construct DmaScatterData table data to match HW needs.
void CpiRegBus::formatScatterData(Core::DmaScatterData &elem, unsigned int hwAddr, unsigned int val)
{	// at leaf level, format to CPI Dma format.
	elem.rev.addr = hwAddr;
	elem.rev.data = val;
}

void CpiRegBus::extractScatterData(const Core::DmaScatterData &elem, unsigned int &hwAddr, unsigned int &val)
{	// at leaf level, format to CPI Dma format.
	hwAddr = elem.rev.addr;
	val    = elem.rev.data;
}

//------------------------------------------------------------------------------
