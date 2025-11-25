#ifndef   _XseriesRegisterBus_h_
#define   _XseriesRegisterBus_h_
/*************************************************************************\    
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
//
// Notes:
//   * "Addr1" refers to a StiTesterIo register number, which increments by 1
//   * The actual HSS bus uses "Addr2" addressing,
//     but that is not visible in this code.
//
// Address examples:
//                       Original IDriver Code        Converts to:         Sent to HSS as (Addr2)
//                        StiTesterIo (Addr1)       TesterBus (Addr1)       HSS Hardware (Addr2)  
//                    ---------------------------   -----------------     ------------------------
//   ID Register      ReadRegister(slot=1, reg=0)   Bus[1].write(0)       *(busOffset + 1*2*512 + 0)
//              (or)  ReadRegister(1*1*512+0)       Bus[1].write(0)       *(busOffset + 1*2*512 + 0)
//              (or)  ReadRegister(0x200)           Bus[1].write(0)       *(busOffset + 0x400)
//                                                                                                
//   Eeprom register  ReadRegister(slot=7, reg=1)   Bus[7].write(1)       *(busOffset + 7*2*512 + 2*1)
//              (or)  ReadRegister(7*1*512+1)       Bus[7].write(1)       *(busOffset + 7*2*512 + 2*1)
//              (or)  ReadRegister(0xE01)           Bus[7].write(4)       *(busOffset + 0x1C02)
//
// Note: "busOffset" is the memmap() address of the HSS
//
/*! @file
 *
 *  XseriesRegisterBus
 *
*/
#include "testerbus/hwaccess/RegisterBus.h"
#include "testerbus/instrument/InstrumentInfo.h"

namespace LTXC
{
	namespace Xseries {

        class StiRegIO;

		class XseriesRegisterBus : public Core::RegisterBus {
			const Core::InstrumentInfo *_iInfo;
			const Core::ResourceId     *_rsrcId;
			std::string                 _busName;
			unsigned int                _slotOffsetRegAddr1;
            bool                        _hasDmaRd;
			int                         _stepbusSlot;
            // Register info: Table of known registers on the segment.
			const XDB::RegisterTable   *_regTbl;

            void    burstReadSetup(unsigned int, unsigned int);

		protected:
            Core::RegisterBus          &_rawBus;
			unsigned int                _last16bitRegAddr1;

		public:
            // 
			enum { FuncMask = 0x0000FFFF }; // Addresses increment by 1 for big bus.

			//---------------------------------------------------------------
			XseriesRegisterBus(const Core::InstrumentInfo &iInfo, std::string bigHuge, int slot);
			~XseriesRegisterBus();

			std::string getName(bool fullPath=true) const;
			void updateInstrInfo(const Core::InstrumentInfo &iInfo);

			void setResource(const Core::Resource&, Core::Register&);
			int getBaseRsrc() const;
			const Core::ResourceId &getRsrcId() const;
			void assignRsrcId(const Core::ResourceId&);

            virtual void updateRegTable(const XDB::RegisterTable&);
			const XDB::RegisterTable &getRegisterTable();
			std::string determineRegisterName(unsigned int hwaddr);

			virtual void write(unsigned int regAddr1, unsigned int value);
			virtual unsigned int read(unsigned int regAddr1);

			// The array size controls the number of reads;
			// it also represents the number of 32-bit array elements.
			//
			// When reading 16-bit registers:
			// * 2 16-bit values are packed into each 32-bit array element.
			// * Before calling this method, the calling code should set
			//   the number of 32-bit elements to one-half the desired 16-bit reads.
			// * Caveat: reading an extra 16-bit word can cause FIFO underrun.
			//   If an odd number of 16-bit reads is needed, the caller should
			//   read one fewer element, and use read() for the last 16-bit word.
			virtual void dmaRead(unsigned int regAddr1, Cosmos::ArrayOfInt&);

		private:
			virtual Core::HwStatus::TagPtr getTag(unsigned int usDly);

		protected:
			//virtual unsigned int mapToHw(unsigned int funcC, RegException&, Core::Register&, bool vflg);
			virtual unsigned int mapToStiTesterIo(unsigned int regAddr1);

			//---------------------------------------------------------------
		private: // Disallow copying of any type.
			XseriesRegisterBus(const XseriesRegisterBus&);
			XseriesRegisterBus &operator=(const XseriesRegisterBus&);
		};

		class XseriesSB1Bus : public XseriesRegisterBus {
		public:
			// Constructor
			XseriesSB1Bus(const Core::InstrumentInfo &iInfo, std::string bigHuge, int slot);
			virtual ~XseriesSB1Bus();

			// SB1 registers need dual read and do not support dma.
			virtual unsigned int read(unsigned int regAddr1);
			virtual void dmaRead(unsigned int regAddr1, Cosmos::ArrayOfInt&);

		private: // Disallow copying of any type.
			XseriesSB1Bus(const XseriesSB1Bus&);
			XseriesSB1Bus &operator=(const XseriesSB1Bus&);
		};

		class XseriesSsbiBus : public XseriesSB1Bus {
		public:
			// Constructor
			XseriesSsbiBus(const Core::InstrumentInfo &iInfo);

			// Destructor
			~XseriesSsbiBus();

		private:
			// See XseriesSsbiBus comments in XseriesRegisterBus.cpp
			unsigned int mapToStiTesterIo(unsigned int regAddr2);

		private: // Disallow copying of any type.
			XseriesSsbiBus(const XseriesSsbiBus&);
			XseriesSsbiBus &operator=(const XseriesSsbiBus&);
		};

	}
}
#endif // _XseriesRegisterBus_h_
