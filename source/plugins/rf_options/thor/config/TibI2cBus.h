#pragma once
/*************************************************************************\
 * (c) Copyright 2019-2020, Cohu Inc.                                      *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
 *   by Cohu, you have no license to use or exploit this program, and all  *
 *   use, disclosure, and/or reproduction is prohibited unless authorized  *
 *   in writing by an officer of Cohu.                                     *
 *   All Rights Reserved.                                                  *
\*************************************************************************/

#include "instrument_generic/i2c/I2cBus.h"
#include "config/infrastructures/InfrastrucSupport/loadboard/LoadBoard.h"

namespace LTXC {
    namespace TIB {

        //----------------------------------------------------------------------------
        class TibI2cBus : public Core::I2C_Bus
        {
            Core::I2C_Bus &_mainI2c;
            int _myId;
            Core::RegisterBus &_regBus;

        public:
            TibI2cBus(CommonSys::LoadBoard::HwInterface &hwIf, int id, const std::string &name, Core::RegisterBus&);
            ~TibI2cBus();

            void init (Core::HWContext&, Core::I2C_Bus::Speed);
            void disable(Core::HWContext&);

            Cosmos::Mutex &getMutex() { return _mainI2c.getMutex(); }

            bool hasError(Core::HWContext &hwc, std::string *str) { return _mainI2c.hasError(hwc, str); }
            bool hasCollision(Core::HWContext &hwc) {  return _mainI2c.hasCollision(hwc); }

            // Transactions return true if transmission is ok.
            //  Error or Nacks will terminate transmission.
            //  NACK errors (on writes) are cleared on next write.
            virtual bool write(Core::HWContext &hwc, const unsigned char data[], int size,
                               bool issueStartBefore, bool issueStopAfter)
            { return _mainI2c.write(hwc, data, size,issueStartBefore, issueStopAfter); }

            virtual bool read (Core::HWContext &hwc, unsigned char data[], int size, 
                               bool issueStartBefore, bool issueStopAfter)
            { return _mainI2c.read(hwc, data, size,issueStartBefore, issueStopAfter); }

            TibI2cBus(const TibI2cBus&)=delete; // no copies
            TibI2cBus &operator=(const TibI2cBus&)=delete; // no assignemnt
        }; // end class TibI2cBus
    } // end namespace TIB
} // end namespace LTXC 
