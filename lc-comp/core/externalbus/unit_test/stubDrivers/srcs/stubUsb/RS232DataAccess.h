#pragma once
/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/* object used to read from and write to a simulated serial serial device */
#include "externalbus/DataAccess.h"
#include <string>
namespace LTXC {
    namespace ExtItf {
        class RS232InstanceController;
        class RS232BusAccess;
        class RS232DataAccess : public DataAccess {
        public:
            RS232DataAccess(RS232InstanceController &busInstance, RS232BusAccess &busAccess);
            const std::string read(const SemaphoreHelper &semHelper = SemaphoreHelper::getNullSemaphoreHelper()) const;
            const std::string read(int32_t timeout) const;
            bool write(const std::string&, const SemaphoreHelper &semHelper = SemaphoreHelper::getNullSemaphoreHelper());
            int poll(char pollType, bool timeout = false, const SemaphoreHelper &semHelper = SemaphoreHelper::getNullSemaphoreHelper());
            unsigned int getError() { return 0; }
        private:
            bool devRead(std::string &, const int32_t);
            int serialPoll(const std::string &type, bool timeout);
            int _fileDes;
            // no copies allowed
            RS232DataAccess& operator=(const RS232DataAccess &) = delete;
            RS232DataAccess (const RS232DataAccess &) = delete;
        };
    }
}
