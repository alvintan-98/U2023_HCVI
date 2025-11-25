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
    namespace HPRF_DI {

        //----------------------------------------------------------------------------
        class I2cBus : public Core::I2C_Bus
        {
            int _myId;
            Core::RegisterBus &_regBus;

        public:
            I2cBus(int id, const std::string &name, Core::RegisterBus&);
            ~I2cBus();

            static void establishBus(Core::I2C_Bus&);

            void init (Core::HWContext&, Core::I2C_Bus::Speed);
            void disable(Core::HWContext&);

            Cosmos::Mutex &getMutex();

            bool hasError(Core::HWContext&, std::string *s=0);
            bool hasCollision(Core::HWContext&);

            // Transactions return true if transmission is ok.
            //  Error or Nacks will terminate transmission.
            //  NACK errors (on writes) are cleared on next write.
            virtual bool write(Core::HWContext&, const unsigned char data[], int size,
                               bool issueStartBefore, bool issueStopAfter);
            virtual bool read (Core::HWContext&, unsigned char data[], int size, 
                               bool issueStartBefore, bool issueStopAfter);

            // Disallow copies of any kind.
            I2cBus(const I2cBus&)=delete;
            I2cBus &operator=(const I2cBus&)=delete;
        }; // end class I2cBus
    } // end namespace HPRF_DI
} // end namespace LTXC 
