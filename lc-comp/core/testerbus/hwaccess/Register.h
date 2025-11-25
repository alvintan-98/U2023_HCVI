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

/*!
 * @file
 * @brief Contains current context TesterBus access objects.
 *
 * @ingroup TesterBus
 *
 * @class LTXC::Core::Register
 *
 *  TesterItf
 *  +Register ----[BusManager]----> RegisterBus[Implementation]
 *   +DmaScatterBuff 
 *   +DmaAccessBuff 
 *   +HwAccess
 *
 *  This class provides a concrete object for runtime access to the systemHW.
 *   It is routed to the appropriate hardware via the TesterBus::Manager
 *   it contains a direct link to the RegisterBus for fast access.
 *   
 *   The register object is instanctiated as:
 *    HwAccess for direct access.
 *    For DMA buffer creation use:
 *      DmaScatterBuffer (WriteOnly support) for Hw setup caches.
 *      DmaAccessBuffer, supporting mixed write/reads (where reads are posted)
 *        includes support for DmaBlocks (Read/Write/Scatter)
 *
 * @sa LTXC::Core::HWContext, LTXC::Core::Resource
 * @{
 * @ingroup TesterBus
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/
#include "RegisterBus.h"
#include "testerbus/resource/Resource.h"

namespace LTXC
{
	namespace Core {

		class DmaScatterBuffer;
		class HWContext;

		//! Register base-class (pure virtual) interface for the system hardware.
		class Register : public TesterBus::TesterItf {
			// RegBus points to last established bus.
			// It is always valid. It is initialized to the NullBus.
			RegisterBus *_hwRegBus;
		protected:
			unsigned int _rsrcCode;
			unsigned int _funcOffs;

			unsigned int _calcHwAddr(unsigned int func, RegisterBus::RegException&);

			// Only instanciable by subclass objects.
			Register();

			Register(const Register &parent): //reference parent regBus.
				TesterItf(),
				_hwRegBus(parent._hwRegBus),
				_rsrcCode(parent._rsrcCode), 
				_funcOffs(parent._funcOffs) {}

			virtual RegisterBus &_regBus() const { return *_hwRegBus; }
			RegisterBus & doGetRegBus(Register &reg) const { return reg._regBus(); }
			bool _checkBus(const Resource&);
			void _setBus(RegisterBus &b);

		public:
			virtual ~Register() {}

			//! Set RegisterBus used to access global (non-resource based segments).
			virtual void setRegisterBus(RegisterBus&) =0;
			//! Set Resource, sets/checks the associated RegBus.
			virtual void setResource(const Resource&) =0;

			virtual void write(unsigned int func, unsigned int val) =0;
			virtual unsigned int read(unsigned int func) =0;

			virtual void write64(unsigned int func, Cosmos::ulong64) =0;
			virtual Cosmos::ulong64 read64(unsigned int func) =0;

			virtual void dmaWrite  (unsigned int func, const Cosmos::ConstArrayOfInt&) =0;
			virtual void dmaRead   (unsigned int func, Cosmos::ArrayOfInt&) =0;
			virtual void dmaScatter(const ConstDmaScatterArray&) =0;
			virtual void dmaScatter(const DmaScatterBuffer&);

			virtual HwStatus::TagPtr getTag(unsigned int usDly) =0;
			virtual HwStatus::ItemPtr getStatusItem(const std::string&);
			virtual void waitForTag(HwStatus::TagPtr) =0;

			virtual void postDmaWrite (unsigned int func, const Cosmos::ConstArrayOfInt&) =0;
			virtual void postDmaScatter(const ConstDmaScatterArray&) =0;
			virtual void postDmaScatter(const DmaScatterBuffer&) =0;

			virtual int  postRead(unsigned int func) =0; // Returns index used for retrieval
			virtual void postRead(unsigned int func, unsigned int &val) =0;
			virtual void postDmaRead  (unsigned int func, Cosmos::ArrayOfInt&) =0;

			/*! @brief Memory-Block Write/Read, uses incrementing address to for each array element.
			 *
			 * Useful for some old style hw interfaces as a DMA type access.
			 *  Implemented here for some old style hw interfaces as a DMA type access.
			 */
			virtual void memBlkWrite(unsigned int baseOffs, const Cosmos::ConstArrayOfInt&) =0;
			virtual void memBlkRead (unsigned int baseOffs, Cosmos::ArrayOfInt&) =0;
			virtual void postMemBlkWrite(unsigned int baseOffs, const Cosmos::ConstArrayOfInt&) =0;
			virtual void postMemBlkRead (unsigned int baseOffs, Cosmos::ArrayOfInt&) =0;

			virtual void initPostRead(int reservedWordCount=16) =0;
			virtual bool isProcessed() const =0;
			virtual unsigned int retrieveRead(int id) =0; // only legal to call once

			//----------------------------------------------------
			//! For interactive lookup, provide a fast link to current RegisterTable.
			const XDB::RegisterTable &getRegisterTable() { return _regBus().getRegisterTable(); }
			std::string getRegisterBusName() { return _regBus().getName(true); }

			//! @cond DoNotProcess
			//----------------------------------------------------
			//! offset is applied to all functions before Hw write.
			void setOffs(unsigned int offs) { _funcOffs = offs; }
			unsigned int getOffs() const    { return _funcOffs; }

			//----------------------------------------------------
			// For use by RegisterBus implementation to update the 
			//  RsrcCode used to construct the hwaddr field.
			void setRsrcCode(unsigned int code) { _rsrcCode = code; }
			unsigned int getRsrcCode() const { return _rsrcCode; }
			//! @endcond

			HwStatus::TagPtr getTag(int usDly) { 
				return getTag((unsigned int)usDly); } // Auto convert int to unsigned int.

			// Disallow auto conversion of float to int.
			// Auto convert does not account for value in 1us LSB.
			HwStatus::TagPtr getTag(double) = delete;

            static Core::RegisterBus *getRegBus(Register &reg) { return reg._hwRegBus; }
		private: //!< disallow copies of any kind.
			Register &operator=(const Register&);
		};

		//------------------------------------------------------------------
		//! Build a write only dma scatter buffer for transfer (later) to the HW.
		class DmaScatterBuffer : public Register {
			Cosmos::BasicArray<DmaScatterData> _tbl;
			RegisterBus *_ownerBus;
			int _used;

			void _checkSize(int needed);

		public:
			DmaScatterBuffer(Register &reg, unsigned int sz=64);
			virtual ~DmaScatterBuffer() {}

			//! Size management.
			void clear();
			void reserve(int rSize);
			int capacity()    const { return _tbl.size(); }
			int size()        const { return _used;       }

			//! Access to the raw table (capacity sized table).
			const Cosmos::BasicArray<DmaScatterData> &rawTable() const { return _tbl; }

			//! Table access, used by emulation playback.
			const DmaScatterData &elem(int i) const { return _tbl[i]; }

			void verifyBus(RegisterBus&) const;

			//! DMA buffers issue exception if Bus changes once established for buffer.
			void setRegisterBus(RegisterBus&);
			void setResource(const Resource&);

			//! Main usage interface.
			void    write (unsigned int func, unsigned int val);
			void  write64 (unsigned int func, Cosmos::ulong64);
			void dmaWrite (unsigned int func, const Cosmos::ConstArrayOfInt&);
			void dmaScatter(const ConstDmaScatterArray&);
			void dmaScatter(const DmaScatterBuffer&); // Accumulates, after recursion check.
			void memBlkWrite(unsigned int baseOffs, const Cosmos::ConstArrayOfInt&);

			//! Posted Dma data must live as long as DmaScatterBuffer.
			void postDmaWrite (unsigned int func, const Cosmos::ConstArrayOfInt&);
			void postDmaScatter(const ConstDmaScatterArray&);
			void postDmaScatter(const DmaScatterBuffer&);
			void postMemBlkWrite(unsigned int baseOffs, const Cosmos::ConstArrayOfInt&);

			//! Read and tag access issue an exception.
			unsigned int read(unsigned int func);
			Cosmos::ulong64 read64(unsigned int func);
			void dmaRead  (unsigned int func, Cosmos::ArrayOfInt&);
			void memBlkRead (unsigned int baseOffs, Cosmos::ArrayOfInt&);
			HwStatus::TagPtr getTag(unsigned int usDly);
			void waitForTag(HwStatus::TagPtr);
			int  postRead(unsigned int func);
			void postRead(unsigned int func, unsigned int &val);
			void postDmaRead  (unsigned int func, Cosmos::ArrayOfInt&);
			void postMemBlkRead (unsigned int baseOffs, Cosmos::ArrayOfInt&);
			void initPostRead(int reservedWordCount=16);
			bool isProcessed() const;
			unsigned int retrieveRead(int id);

		private: //!< disallow copies of any kind.
			DmaScatterBuffer(const DmaScatterBuffer&);
			DmaScatterBuffer &operator=(const DmaScatterBuffer&);
		};

		//------------------------------------------------------------------
		//! Supports posted reads using Dma engine descriptor table capability.
		class DmaAccessBuffer : public Register {
		public:
			DmaAccessBuffer(Register &reg, unsigned int sz=64);
			virtual ~DmaAccessBuffer() {}

			//! Size management.
			void clear();
			void reserve(int rSize);
			int capacity() const { return _tbl.size(); }

			//! DMA buffers issue exception if Bus changes once established for buffer.
			void setRegisterBus(RegisterBus&);
			void setResource(const Resource&);

			//! Write data accumulates / Dma expands into 'BufferedAccessData'_tbl.
			void    write (unsigned int func, unsigned int val);
			void  write64 (unsigned int func, Cosmos::ulong64);
			void dmaWrite (unsigned int func, const Cosmos::ConstArrayOfInt&);
			void dmaScatter(const ConstDmaScatterArray&);
			void memBlkWrite(unsigned int baseOffs, const Cosmos::ConstArrayOfInt&);

			//! Posted Dma data must live as long as DmaAccessBuffer.
			void postDmaWrite (unsigned int func, const Cosmos::ConstArrayOfInt&);
			void postDmaScatter(const ConstDmaScatterArray&);
			void postDmaScatter(const DmaScatterBuffer&);

			//! Reads post until block is processed.
			int  postRead(unsigned int func); // Returns index used for retrieval
			void postRead(unsigned int func, unsigned int &val);
			void postDmaRead  (unsigned int func, Cosmos::ArrayOfInt&);

			//! Memory-Block Write/Read, uses incrementing address to for each array element.
			void postMemBlkWrite(unsigned int baseOffs, const Cosmos::ConstArrayOfInt&);
			void postMemBlkRead (unsigned int baseOffs, Cosmos::ArrayOfInt&);

			//! Setups to control DMA timeout value
			void estDmaRate(unsigned int rate); // Sets estimated DMA transfer rate for calculating timeout

			//! Tags used for process validation.
			HwStatus::TagPtr getTag(unsigned int usDly);
			void waitForTag(HwStatus::TagPtr);

			//! Once processed read data can be retrieved.
			void initPostRead(int reservedWordCount=16);
			bool isProcessed() const { return _processed; }
			unsigned int retrieveRead(int id);

			//! Reads issue an exception, readPosting must be used.
			unsigned int read(unsigned int func);
			Cosmos::ulong64 read64(unsigned int func);
			void dmaRead  (unsigned int func, Cosmos::ArrayOfInt&);
			void memBlkRead (unsigned int baseOffs, Cosmos::ArrayOfInt&);
			void clrFastMode(); // Disables the DMA access buffer from compressing the descriptor tables
			//! Do the dma processing in a non-blocking mode if possible.
			//  The tag is used to determine when the DMA is complete.
			virtual HwStatus::TagPtr triggerDma();

			//! Do the dma without generating a tag, just like dmaRead/dmaWrite/dmaScatter.
			virtual void doDma();

			//! Access for playback / Dma object build up.
			const BufferedAccessArray &getBufferedAccessArray() const { return _tbl; }
			int                    size() const { return _used; }
			int            requestedRds() const { return _requestedRds; }
			int         requestedIndRds() const { return _requestedIndRds; }

			enum DmaOpFlags { DmaWrOp=0x1, DmaRdOp=0x2, RegWrOp=0x4, RegRdOp=0x8, 
					  WrOpMask=DmaWrOp|RegWrOp, RdOpMask=DmaRdOp|RegRdOp, 
					  DmaOpMask=DmaWrOp|DmaRdOp, RegOpMask=RegWrOp|RegRdOp,
					  AllOpMask=WrOpMask|RdOpMask, fastMode=0x100 };
            int containedOperations() const { return _opFlags; }

            void displayStructure(std::ostream&) const; // Dumps the buffer structure to the given ostream.

		private:
			BufferedAccessArray _tbl;
			Cosmos::ArrayOfInt _rdRslts; // Posted read results.
			RegisterBus *_ownerBus;
			int _requestedRds;
			int _requestedIndRds;
			int _used;
            int _opFlags;
			bool _processed;

			void _checkSize(int needed);

			//!< disallow copies of any kind.
			DmaAccessBuffer(const DmaAccessBuffer&);
			DmaAccessBuffer &operator=(const DmaAccessBuffer&);
		};

		//------------------------------------------------------------------
		//! Runtime HwAccess interface.
		class HwAccess : public Register {
			unsigned int _accessCnt;
			unsigned int _checkAccess(unsigned int func, RegisterBus::RegException&);

		public:
			//! Created with a null Register object.
			HwAccess();
			virtual ~HwAccess();

			void setRegisterBus(RegisterBus&);
			void setResource(const Resource&);

			void write(unsigned int, unsigned int);
			unsigned int read(unsigned int);
			void write64(unsigned int, Cosmos::ulong64);
			Cosmos::ulong64 read64(unsigned int);
			void dmaWrite(unsigned int, const Cosmos::ConstArrayOfInt&);
			void dmaRead (unsigned int, Cosmos::ArrayOfInt&);
			void memBlkWrite(unsigned int baseOffs, const Cosmos::ConstArrayOfInt&);
			void memBlkRead (unsigned int baseOffs, Cosmos::ArrayOfInt&);
			void dmaScatter(const ConstDmaScatterArray&);
			void dmaScatter(const DmaScatterBuffer&);
			HwStatus::TagPtr getTag(unsigned int usDly);
			void waitForTag(HwStatus::TagPtr);

			//! Posted Dma data must live as long as HwAccessBuffer.
			void postDmaWrite (unsigned int func, const Cosmos::ConstArrayOfInt&);
			void postDmaScatter(const ConstDmaScatterArray&);
			void postDmaScatter(const DmaScatterBuffer&);

			//! Reads post until block is processed.
			int  postRead(unsigned int func); // Returns index used for retrieval
			void postRead(unsigned int func, unsigned int &val);
			void postDmaRead  (unsigned int func, Cosmos::ArrayOfInt&);

			void postMemBlkWrite(unsigned int baseOffs, const Cosmos::ConstArrayOfInt&);
			void postMemBlkRead (unsigned int baseOffs, Cosmos::ArrayOfInt&);

			//! Once processed read data can be retrieved.
			void initPostRead(int reservedWordCount=16);
			bool isProcessed() const;
			unsigned int retrieveRead(int id);

		private: 
			std::vector<int> _rdRslts;
			bool _postReadEnabled;

			//!< disallow copies of any kind.
			HwAccess(const HwAccess&);
			HwAccess &operator=(const HwAccess&);
		};
		//------------------------------------------------------------------
	}
}
//! @}
