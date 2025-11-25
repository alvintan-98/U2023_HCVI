#pragma once
/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/* object used to read from and write to a (simulated) GPIB device */
#include "externalbus/DataAccess.h"
#include <string>
#include <iostream>
#include <fstream>
namespace LTXC {
    namespace ExtItf {
        class GPIBInstanceController;
        class GPIBBusAccess;
        class GPIBDataAccess : public DataAccess {
        public:
            GPIBDataAccess(GPIBInstanceController &busInstance, GPIBBusAccess &busAccess);
            ~GPIBDataAccess() { }
            const std::string read(const SemaphoreHelper &semHelper = SemaphoreHelper::getNullSemaphoreHelper()) const;
            bool write(const std::string&, const SemaphoreHelper &semHelper = SemaphoreHelper::getNullSemaphoreHelper());
            int poll(char pollType, bool timeout = false, const SemaphoreHelper &semHelper = SemaphoreHelper::getNullSemaphoreHelper());
            unsigned int getError() { return 0; }
        private:
            bool devRead(std::string &);
            int serialPoll(const std::string &type, bool timeout);
            int _boardID;
            // no copies allowed
            GPIBDataAccess& operator=(const GPIBDataAccess &) = delete;
            GPIBDataAccess (const GPIBDataAccess &) = delete;
        };
    }
}
