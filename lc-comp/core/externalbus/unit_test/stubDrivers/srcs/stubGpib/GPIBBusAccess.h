#pragma once
/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/* object used to manage the settings on a (simulated) GPIB device */
#include <string>
#include <vector>
#include <iostream>
#include "externalbus/BusAccess.h"
namespace LTXC {
    namespace ExtItf {
        class GPIBInstanceController;
        class GPIBBusAccess : public BusAccess {
        private:
            int _boardID;
        public:
            GPIBBusAccess(GPIBInstanceController &busInstance);
            ~GPIBBusAccess() {}
        private:
            bool writeConfig(const configItem &, bool verify = true);
            bool isValid(const BusConfigList &);
            bool isValidItem(const configItem &);
            // no copies
            GPIBBusAccess& operator=(const GPIBBusAccess &) = delete;
            GPIBBusAccess (const GPIBBusAccess&) = delete;
        };
    }
}
