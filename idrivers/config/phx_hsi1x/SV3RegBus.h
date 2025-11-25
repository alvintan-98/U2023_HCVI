#pragma once
/*************************************************************************\    
* (c) Copyright 2013-2014 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  SV3MappedRegBus - A Spi based register bus object.
 *   Maps the Introspec SPI register interface to the Core::RegisterBus.
 *   Does not support data-sequencer using the underlying Cpi capabilities.
 *
*/

#include "cosmlib/time/CpuTickTime.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiSpi.h"
#include "testerbus/hwaccess/SimRegMirror.h"

namespace LTXC
{
  namespace Helios {

    class SV3RegBus : public Core::RegisterBus {
      class SpiPort : public Phoenix::CpiShadowSpi {
        Core::RegisterBus &_rbus;
        int _id;
      public:
        SpiPort(
          const Core::InstrumentInfo&,
          Core::RegisterBus&,
          Core::SPI_Bus&,
          int);
        ~SpiPort();
        bool isBusB() const { return _id != 0; }
        Core::RegisterBus &getBus() { return _rbus; }
        void init(Core::HWContext&, int speed=10, Core::SPI_Bus::SpiMode m=Core::SPI_Bus::SPIMode0);
        void disable(Core::HWContext&);
        void write(Core::HWContext&, const unsigned char data[], int, bool);
        void read (Core::HWContext&, unsigned char data[], int, bool);
      private: // Disallow copies of any kind.
        SpiPort(const SpiPort&);
        SpiPort &operator=(const SpiPort&);
      };
      SpiPort _spiBus; // Spi mutex used to lock dynamic self data.
      const Core::InstrumentInfo &_instInfo;
      Core::RegisterBus &_regBus;
      Core::HwStatus::ItemPtr    _busyFlg; // Busy link

      const std::string       _name; // SV3BusA(1-16) or SB3busB(
      const Core::ResourceId *_rsrcId;
      Cosmos::BitMask _hwMsk;   // Hw Resources for this bus.

      //-----------------------------------------
      // Register info: Table of known registers.
      const XDB::RegisterTable *_regTbl;

      //--------------------------------------------------
      class SimMirror : public Core::SimRegMirror {
        SV3RegBus &_parent;
        void defineRsrcRegs(const XDB::RegisterTable &,XDB::RegisterTable::FuncSet&);
        void insertRsrcRegs(const XDB::RegisterTable &);
        void determineIList(unsigned int, const Core::SimRegMirror::SimReg*, Cosmos::BitMask&);
        unsigned int calcRegIndex(unsigned int hwaddr);
      public:
        SimMirror(SV3RegBus&);
        ~SimMirror();
        void simDmaWrite(unsigned int hwaddr, const Cosmos::ConstArrayOfInt&);
        void simDmaRead (unsigned int hwaddr,            Cosmos::ArrayOfInt&);

      private: // Disallow copying of any type.
        SimMirror(const SimMirror&);
        SimMirror &operator=(const SimMirror&);
      };
      SimMirror *_simMirror;
      //--------------------------------------------------            
      unsigned int _latchedErrors; // Latched errors detected by sendHeader/checkAck methods.
      Cosmos::ulong64 _lastHeader; // Last header and time of transaction.
      Cosmos::CpuTickTime _lastHdrTime;
      Cosmos::CpuTickTime _lastDatTime;
      Cosmos::CpuTickTime _lastAckTime;

      Cosmos::ulong64 _sendHeader(Core::HWContext&, unsigned int, unsigned int, unsigned int, unsigned int);
      Core::HwStatus::TagPtr busyTag(Core::Register&, int);
      unsigned int _checkAck(Core::HWContext&, Cosmos::ulong64, unsigned int,const int* const,int);
      bool _needsWordByteSwap(unsigned int addr) const;

    public:
      SV3RegBus(
        const Core::InstrumentInfo&,
        Core::RegisterBus&,
        Core::SPI_Bus&,
        bool busA);
      ~SV3RegBus();

      void finalizeConstruction(Core::HwStatus::ItemPtr&);

      std::string getName(bool fullPath=true) const;
      const Core::InstrumentInfo &getInstrInfo() const;

      int getBaseRsrc() const;
      const Cosmos::BitMask &getBaseMask() const;
      const Core::ResourceId &getRsrcId() const;

      unsigned int mapToHw(unsigned int, Core::RegisterBus::RegException&, Core::Register&, bool);

      void setResource(const Core::Resource&, Core::Register&);

      void write  (unsigned int hwaddr, unsigned int value);
      void write64(unsigned int hwaddr, Cosmos::ulong64 value);
      unsigned int read(unsigned int hwaddr);
      Cosmos::ulong64 read64(unsigned int hwaddr);
      void dmaWrite  (unsigned int hwaddr, const Cosmos::ConstArrayOfInt&);
      void dmaRead   (unsigned int hwaddr,            Cosmos::ArrayOfInt&);
      void memBlkRead (unsigned int baseOffs, Cosmos::ArrayOfInt&);             // uaed to read 32 bit data in parallel  from pattern memory
      // Scatter / access use default emulator.

      // Tag & Status items access deligates to the parent Bus.
      Core::HwStatus::TagPtr getTag(unsigned int usDly);
      bool statusItemExists(const std::string&) const;
      Core::HwStatus::ItemPtr getStatusItem(const std::string&);
      void getStatusItems(Cosmos::ArrayOfString&) const; // Return list of names.

      // Throw exception. Status definition is not allowed, must be done on parent Bus.
      Core::HwStatus::ItemPtr registerStatusItem(Core::HwRegisterStatus::Pointer);

      std::string determineRegisterName(unsigned int hwaddr);
      const XDB::RegisterTable &getRegisterTable();

      void setupBusInfo(const Cosmos::BitMask &baseMask);
      void assignRsrcId(const Core::ResourceId&);

    private: // Disallow copying of any type.
      SV3RegBus(const SV3RegBus&);
      SV3RegBus &operator=(const SV3RegBus&);
    };
  }
}
