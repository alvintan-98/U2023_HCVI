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
 *  Simulation register mirror 
 *   providing a simple register memory save/recall model of the 
 *   instrument registers for a register bus.  Hydrant defined memories 
 *   are supported to the defined simulator max limit which can be
 *   globally controlled at startup time.
 *
*/
#include "cosmlib/array/ArrayDefinitions.h"
#include "testerbus/xdb/RegTypes.h"

namespace LTXC
{
	namespace Core {

		//---------------------------------------------------------
		class SimRegMirror {
		public:
			SimRegMirror();
			virtual ~SimRegMirror();

			void write  (unsigned int hwaddr, unsigned int value);
			void write64(unsigned int hwaddr, Cosmos::ulong64 value);
			unsigned int read(unsigned int hwaddr);
			Cosmos::ulong64 read64(unsigned int hwaddr);

			void dmaWrite  (unsigned int hwaddr, const Cosmos::ConstArrayOfInt&);
			void dmaRead   (unsigned int hwaddr,            Cosmos::ArrayOfInt&);

			void buildSimTable(const XDB::RegisterTable &, unsigned int);
			void setRsrcFuncMsk(const Cosmos::BitMask&, unsigned int);
			void displayTable(std::ostream&);

			//------------------------------------------------------------------
			//------------------------------------------------------------------
			// Support objects::
			//------------------
			// WriteData handler to handle field writeEnables.
			class WriteData {
				const XDB::RegisterInfo &_info;
			public:
				WriteData(const XDB::RegisterInfo &r): _info(r) {}
				virtual ~WriteData() {}
				virtual const XDB::RegisterInfo &info() const { return _info; }
				virtual bool       directWrite() const { return true; }
				// Array only used if direct write.
				virtual const Cosmos::ConstArrayOfInt &arr() const;
				// Mask defines writable bits and excludes Rd-only bits
				virtual unsigned int    mask32() const { return ~0; }
				virtual unsigned int    data32() const { return  0; }
				virtual unsigned int     raw32() const { return  0; }
				virtual Cosmos::ulong64 mask64() const { return ~0; }
				virtual Cosmos::ulong64 data64() const { return  0; }
				virtual Cosmos::ulong64  raw64() const { return  0; }
			private:
				WriteData(const WriteData&);
				WriteData &operator=(const WriteData&);
			};

			//------------------
			// Simulation Register:
			//   Provides specialized access methods (EG: hydrant auto-inc)
			//    containing the data per instance(resource)
			class SimReg {
				const XDB::RegisterInfo &_regInfo;
			public:
				typedef std::vector<SimReg*> Table;
				class Data {
				public:
					Data();
					virtual ~Data();

					// Update any needed references.
					virtual void xRefUpdate(const XDB::RegisterInfo&, const Table&, int rsrcNum, SimRegMirror&) {}

					// Set / get are direct access with no data massaging.
					virtual void set(unsigned int) =0;
					virtual unsigned int get() =0;

					// Register access simulation interfaces.
					virtual void write  (const WriteData&) =0;
					virtual void write64(const WriteData&);
					virtual void writeArr(const WriteData&);
					virtual unsigned int read() =0;
					virtual Cosmos::ulong64 read64();
					virtual void readArr(Cosmos::ArrayOfInt&);

				private: // Disallow copies of any kind
					Data(const Data&);
					Data &operator=(const Data&);
				};

				SimReg(const XDB::RegisterInfo&);
				virtual ~SimReg();
				virtual void xRefUpdate(const Table&, SimRegMirror&) {}
				const XDB::RegisterInfo &regInfo() const { return _regInfo; }
				virtual unsigned int calcIndex(unsigned int rsrc) const { return 0; }
				virtual unsigned int calcRsrc (unsigned int idx)  const { return 0; }
				virtual void fillIndexList(const Cosmos::BitMask&, Cosmos::BitMask&) const =0;
				// REM: Index is not resource offset, it is an instance index.
				virtual Data &operator[](unsigned int index) =0;
				virtual void display(std::ostream&, std::string offs="") const =0;

			private: // Disallow copies of any kind
				SimReg(const SimReg&);
				SimReg &operator=(const SimReg&);
			};

			//------------------
			// Simulation Handler: Provides an engine to access the currently selected register object.
			class SimHandler {
			public:
				SimHandler() {}
				virtual ~SimHandler() {}
				virtual void write  (const SimRegMirror&, const WriteData&) const =0;
				virtual void write64(const SimRegMirror&, const WriteData&) const;
				virtual void writeArr(const SimRegMirror&, const WriteData&) const;
				virtual unsigned int      read(const SimRegMirror&) const =0;
				virtual Cosmos::ulong64 read64(const SimRegMirror&) const =0;
				virtual void readArr(const SimRegMirror&, Cosmos::ArrayOfInt&) const =0;

			protected: // RsrcAccessor sub-class use handle to get to the SimReg::Data.
				SimReg::Data &getData(const SimRegMirror &p)                 const { return (*p._simReg)[p._itmIdx]; }
				SimReg::Data &getData(const SimRegMirror &p, unsigned int i) const { return (*p._simReg)[i]; }
				const Cosmos::BitMask &itmList(const SimRegMirror &p) const { return p._itmList; }
				SimReg *getReg(const SimRegMirror &p) const { return p._simReg; }
					
			private: // Disallow copies of any kind.
				SimHandler(const SimHandler&);
				SimHandler &operator=(const SimHandler&);
			};
			//------------------------------------------------------------------
			virtual unsigned int calcRegIndex(unsigned int hwaddr) { return (hwaddr & _funcMask) / 4; }

		protected:
			unsigned int _funcMask;
			SimReg::Table _simTable;

			Cosmos::BitMask _simRsrcMsk; // Sim Rsrc Mask (stuffed by register write).
			Cosmos::BitMask _nrmBaseMsk; // Normalized (0 justified) base mask.

            virtual void defineRsrcRegs(const XDB::RegisterTable &, XDB::RegisterTable::FuncSet&) { } // Default is no resource support.
            virtual void insertRsrcRegs(const XDB::RegisterTable &) { }
            virtual void determineIList(unsigned int hwAddr, const SimReg*, Cosmos::BitMask &iList) { iList=1; } 

			//----------------------
			// Access to the getHandler and affected data is protected within the _segMutext.
			const SimHandler &_getHandler(unsigned int hwaddr);
			SimReg          *_simReg;   // The selected simulation register.
			Cosmos::BitMask  _itmList;  // Current GroupRsrc  itmList to be accessed.
			unsigned int     _itmIdx;   // Current SingleRsrc itmIdx.
			//----------------------

        private: // Disallow copying of any type.
			SimRegMirror(const SimRegMirror&);
			SimRegMirror &operator=(const SimRegMirror&);
		};
	}
}
