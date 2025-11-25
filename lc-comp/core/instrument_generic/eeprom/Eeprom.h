/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  Generic Eeprom interface and 2 primary subclasses:
 *
 *    Eeprom  : BaseClass.  Defines read/write/size methods
 *      This is the type all user-level access interfaces should return.
 *
 *     ** Implementers should not subclass this, but should
 *        subclass one of the following two devices.
 *
 *     -HwEeprom : Construction object representing the HW Eeprom device.
 *        This should be sub-classed by physical implementation devices.
 *        This class provides simulation support for eeprom data in a file.
 *
 *     -EepromSection : Construction object.
 *        Provides a sectioning (and naming) of the HwEeprom data space.
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

#pragma once  // does not to work with 3rd party for nighthawk - compile has multiple definition errors  
#ifndef EEPROM_H
#define EEPROM_H

#include "cosmlib/array/ArrayDefinitions.h"
#include <string>
#include <iostream>

namespace LTXC
{
	namespace Core {
		class HWContext;
		class InstrumentInfo;

		class Eeprom {
			friend std::ostream &operator<<(std::ostream&, const Eeprom&);

			int _maxSize; // Force access throught getSize method.

		public:
			Eeprom(int size);
			virtual ~Eeprom();

			static Eeprom &getNullEeprom();	// Returns a null object.

			virtual int getSize() const { return _maxSize; }

			// Returns read size.
			virtual int read (HWContext&, int addr, unsigned char data[], int size) =0;
			int readArr (HWContext &hwc, int addr, Cosmos::ArrayOfOctet &arr) {
				return read(hwc, addr, arr.getBuffer(), arr.size()); }

			// Write performs a clear operation and data write (append), returns writtensize.
			//  byPage mode will write 1 page (hw dependent) returning num bytes written.
			//   User needs to repeat write advancing the buffer pointer / remaining size.
			//  byPage == False the routine will write all possible data to the HW.
			virtual int write(HWContext&, int addr, const unsigned char data[], 
							  int size, bool preClear=true, bool byPage=false) =0;
			int writeArr(HWContext &hwc, int addr, 
						 const Cosmos::ConstArrayOfOctet &arr, bool preClear=true, bool byPage=false) {
				return write(hwc, addr, arr.getBuffer(), arr.size(), preClear, byPage); }

			// For flash type devices, clear is needed prior to writes.
			//  Returns last address cleared by call, which is based on eeprom capabilities.
			//   For flash devices it is typically 64kbytes sections which may be more than requested.
			//   User needs to call until value is greater than the requested size.
			virtual int clear(HWContext&, int addr, int size) {
				return addr+size;
			}

			virtual const std::string &getName() const =0;

		protected:
			virtual void print(std::ostream &str) const =0;

			// Only allow specialization access to resize, as this implies the object design knows
			//  how to properly handle eeprom device size changes, which is not typical for eeproms.
			virtual void resize(int sz) { _maxSize = sz; }

		private: // Disallow copies of any kind.
			Eeprom(const Eeprom&);
			Eeprom &operator=(const Eeprom&);
		};

		//-------------------------------
		class HwEeprom : public Eeprom {
		public:
			HwEeprom(const InstrumentInfo &iInfo, const std::string &name, int size);
			virtual ~HwEeprom();

			int read (HWContext&, int addr, unsigned char data[], int size);
			int write(HWContext&, int addr, const unsigned char data[], int size,
					  bool preClear=true, bool byPage=false);

			const std::string         &getName() const { return _name; }
			const InstrumentInfo &getInstrInfo() const { return *_iInfo; }

			void updateInstrInfo(const InstrumentInfo&, const std::string &nname="");

		protected:
			virtual int eRead  (HWContext&, int addr, unsigned char data[], int size) =0;
			virtual int eWrite (HWContext&, int addr, const unsigned char data[],
								   int size, bool preClear, bool byPage) =0;

			void print(std::ostream &str) const;

		private:
			bool buildSimFName(int id, const std::string &myName, std::string &pname);
			bool getSimData();

			const InstrumentInfo *_iInfo;
			std::string    _name;

			bool           _simMode;
			std::string    _simFPath;
			unsigned char *_simBuff;

			// Disallow copies of any kind.
			HwEeprom(const HwEeprom&);
			HwEeprom &operator=(const HwEeprom&);
		};

		//-------------------------------
		class EepromSection : public Eeprom {
		public:
			EepromSection(Core::HwEeprom&, const std::string &name, int baseAddr, int size);

			// Version that acts as shadow if given no extra info.
			EepromSection(Core::Eeprom&, const std::string &name="", int baseAddr=0, int size=0);
			virtual ~EepromSection();

		protected: // Interfaces accessed via Eeprom base class definition.
			virtual Core::Eeprom &getBaseEeprom() const { return _eep; }
			virtual int             getBaseAddr() const { return _baseAddr; }

			virtual int clear(HWContext&, int addr, int size);
			virtual int read (Core::HWContext&, int addr,       unsigned char[], int size);
			virtual int write(Core::HWContext&, int addr, const unsigned char[], int size, bool, bool);
			virtual const std::string &getName() const { return _name; }
			virtual void print(std::ostream &str) const;

		private:
			Core::Eeprom &_eep;
			Core::HwEeprom *_hwEep;
			const std::string _name;
			int _baseAddr;
			
			// Disallow copies of any kind.
			EepromSection(const EepromSection&);
			EepromSection &operator=(const EepromSection&);
		};
	}
}

#endif //EEPROM_H

