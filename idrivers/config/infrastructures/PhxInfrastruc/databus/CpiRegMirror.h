#pragma once
/*************************************************************************\    
* (c) Copyright 2010-2014 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  CPI RegisterBus mirror simulator, 
 *   providing a simple register memory save/recall model of the 
 *   instrument registers for a segment.  Hydrant defined memories 
 *   are supported to the defined simulator max limit which can be
 *   globally controlled at startup time.
 *
*/
#include "CpiRegisterBus.h"
#include "testerbus/hwaccess/SimRegMirror.h"

namespace LTXC
{
	namespace Phoenix {

		//---------------------------------------------------------
		class CpiRegMirror : public CpiRegBus {
		public:
			CpiRegMirror(const Core::InstrumentInfo&, int id, 
						 InstrumentPciFabric&, const XDB::RegisterTable &);
			~CpiRegMirror();

			void write  (unsigned int hwaddr, unsigned int value);
			void write64(unsigned int hwaddr, Cosmos::ulong64 value);
			unsigned int read(unsigned int hwaddr);
			Cosmos::ulong64 read64(unsigned int hwaddr);

			void dmaWrite  (unsigned int hwaddr, const Cosmos::ConstArrayOfInt&);
			void dmaRead   (unsigned int hwaddr,            Cosmos::ArrayOfInt&);
			void dmaScatter(const Core::ConstDmaScatterArray&);
			void dmaAccess (const Core::DmaAccessBuffer&, Cosmos::ArrayOfInt&);

			void resyncMirroredTagId(bool);
			unsigned int getMirroredTagId(); // Returns the reflected tag value.
			Core::HwStatus::TagPtr  getTag(unsigned int usDly);
			Core::HwStatus::ItemPtr getStatusItem(const std::string&);

			void updateRegTable(const XDB::RegisterTable &);
			void setupBusInfo(const Cosmos::BitMask&);
			void displaySimTable(std::ostream&);

		private:
            //--------------------------------------------------
            class SegMirror : public Core::SimRegMirror {
                unsigned int _rsrcHwMask;
                void defineRsrcRegs(const XDB::RegisterTable &,XDB::RegisterTable::FuncSet&);
                void insertRsrcRegs(const XDB::RegisterTable &);
                void determineIList(unsigned int, const Core::SimRegMirror::SimReg*, Cosmos::BitMask&);
            public:
                SegMirror(const XDB::RegisterTable &rtbl, bool seg0);
                ~SegMirror();
                void setupBusInfo(const CpiRegMirror&);
            private: // Disallow copying of any type.
                SegMirror(const SegMirror&);
                SegMirror &operator=(const SegMirror&);
            };
			SegMirror _segMirror;

			// Disallow copying of any type.
			CpiRegMirror(const CpiRegMirror&);
			CpiRegMirror &operator=(const CpiRegMirror&);
		};
	}
}
