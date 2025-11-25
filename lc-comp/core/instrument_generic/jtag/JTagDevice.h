/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * JTagDevice information.  (Works in conjunction with JTagMaster)
 *
 *   A JTag device, is any device that can be communicated to through a
 *   jTag communication port.  The JTagDevice object contains information
 *   the JTag(bus)Master uses to communicate to the JTag device.  It also
 *   contains JTag Programmable Device information interogated from the 
 *   devices themselves.
 *
 *   Typical Jtag devices are:  Fpga's and Fpga-ConfigEeproms
 *
 * ** NOT thread safe for modification across threads.
 *
 *   The JTagDevice object is a base level class with no dependencies on
 *   other JTag configuration objects.  This is required to break circular
 *   dependencies, since many of the other JTag objects depend on this object.
 * 
 *  Reference::  IEEE-xxxx.x - JTag communications spec.
 *               IEEE-xxxx.x - JTag progammable device spec.
 *
 */
/*
Acknowledgments: Copied from XTOS system SW.
*/

#pragma once

#include "JTagDevBase.h"
#include "JTagPort.h"

namespace LTXC
{
	namespace Core { 
		class JTagDevice;
		typedef std::vector<JTagDevice *> JTagChain;

		class JTagDevice : public JTagDevBase {
		public:
			//-------------------------------------------------
			// Helper class that defines the device control values.
			class DevControl {
				std::string  _devTypName; // Device family name.
				unsigned int _speed;      // JTag Speed supported by device family.
				unsigned int _instrLen;   // Instruction register length.
				unsigned int _idInstCode; // DeviceID Instruction code.
				unsigned int _ucInstCode; // UserCode Instruction code.
				unsigned int _iStatPMask; // Istatus Programmed mask.
				unsigned int _iStatPExp;  // Istatus Programmed expect value.

			public:
				DevControl(const std::string &dType, unsigned int speed, 
							  unsigned int iLen, unsigned int idCode, unsigned int ucCode,
							  unsigned int iPMask, unsigned int iPExp):
					_devTypName(dType), _speed(speed), _instrLen(iLen), 
					_idInstCode(idCode), _ucInstCode(ucCode), 
					_iStatPMask(iPMask), _iStatPExp(iPExp) {}
				~DevControl() {}

                // Support speed overload without need to know all detail.
                DevControl(const DevControl &rhs, unsigned int speed):
                    _devTypName(rhs._devTypName), _speed(speed), _instrLen(rhs._instrLen), 
					_idInstCode(rhs._idInstCode), _ucInstCode(rhs._ucInstCode), 
					_iStatPMask(rhs._iStatPMask), _iStatPExp(rhs._iStatPExp) {}

				const std::string &devType() const { return _devTypName; }
				unsigned int      devSpeed() const { return _speed; }
				unsigned int       instLen() const { return _instrLen; }
				unsigned int    iCodeDevId() const { return _idInstCode; }
				unsigned int iCodeUserCode() const { return _ucInstCode; }
				unsigned int     iStatMask() const { return _iStatPMask; }
				unsigned int  iStatProgExp() const { return _iStatPExp; }

			private: // Disallow copies of any kind.
				DevControl(const DevControl&);
				DevControl &operator=(const DevControl&);
			};
			//-------------------------------------------------

			JTagDevice(JTagPort&, const std::string&, int chainIndex, 
					   const DevControl&, bool isDangling = false);
			~JTagDevice();

			void updateInfo(HWContext&);

			bool isValid()      const;
			bool isProgrammed() const;
			bool isCompatible(const JTagDevBase*) const;

			JTagMaster              &master() const { return _port.master(); }
			JTagPort                  &port() const { return _port; }
			const std::string      &getName() const { return _name; }
			const DevControl &getDevControl() const { return _devCtrl; }

			unsigned int devId()         const { return _devId;      }
			unsigned int userCode()      const { return _userCode;   }
			unsigned int getInstLen()    const { return _devCtrl.instLen(); }
			unsigned int getPadHir()     const { return _padHir;     }
			unsigned int getPadHdr()     const { return _padHdr;     }
			unsigned int getPadTir()     const { return _padTir;     }
			unsigned int getPadTdr()     const { return _padTdr;     }
			int          getChainIndex() const { return _chainIndex; }
			bool         isDangling()    const { return _isDangling; }
			unsigned int iStatus()       const { return _iStatus;    }
			unsigned int getNumDev()     const { return 1; }
			JTagDevice  *getDevN(unsigned int);

			void setPadHir(unsigned int);
			void setPadHdr(unsigned int);
			void setPadTir(unsigned int);
			void setPadTdr(unsigned int);

			static const DevControl *findControl(const std::string &devType); // Returns NULL if dev is unknown.
			static const DevControl &getControl(const std::string &devType); // Will exception if dev type is unknown.

		private:
			void print(std::ostream &str)    const;

			// Our master has direct access, since most internal info is for it.
			friend class JTagMaster;

			JTagPort          &_port;   // Fike port ID of chain this device is in.
			const std::string  _name;       //  Name of device.
			const int          _chainIndex; //  Device index [1..n] in chain.
			const DevControl  &_devCtrl;    //  Device control structure.
			bool               _isDangling; //  Flag indicating device output can be read.

			// Pad bits calculated by master.
			unsigned int _padHir;	// # Inst register header  (leading  pad bits).
			unsigned int _padTir; // # Inst register trailer (trailing pad bits).
			unsigned int _padHdr; // # Data register header  (leading  pad bits).
			unsigned int _padTdr; // # Data register trailer (trailing pad bits).

			unsigned int _trailILen; // # Inst trailing bits for IStat scanning.
			bool         _validated; // Set true when device chain is validated.

			// Data interogated from device.
			unsigned int    _iStatus;   //  DeviceStatus, shifted out as instruction is shifted in.
			unsigned int    _devId;     //  DeviceID, identifies FPGA device type.
			unsigned int    _userCode;  //  UserCode, user defined (we use for down loaded code Id).

		private: //----Disallow copies of any kind
			JTagDevice(const JTagDevice&);
			JTagDevice &operator=(const JTagDevice&);
		};
	}
}

