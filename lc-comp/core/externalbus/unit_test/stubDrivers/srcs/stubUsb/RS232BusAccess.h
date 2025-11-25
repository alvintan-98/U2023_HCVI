#pragma once
/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/* object used to configure one (simulated) serial connected device */
#include <string>
#include <vector>
#include <iostream>
#include "externalbus/BusAccess.h"
namespace LTXC {
    namespace ExtItf {
        class RS232InstanceController;
        class RS232BusAccess : public BusAccess {
        private:
            int _fileDes;
        public:
            RS232BusAccess(RS232InstanceController &busInstance, const int fileDescriptor);
            ~RS232BusAccess() {}
            bool hasPort(const int port);
        private:
            bool writeConfig(const configItem &, bool verify = true);
            bool isValid(const BusConfigList &);
            bool isValidItem(const configItem &);
            // no copies
            RS232BusAccess& operator=(const RS232BusAccess &) = delete;
            RS232BusAccess (const RS232BusAccess&) = delete;
        };
    }
}
