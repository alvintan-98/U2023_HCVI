/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/* finds all (simulated) NI-GPIB cards and creates a GPIBInstanceController for each one */
#include "externalbus/BusTypeController.h"
#include <map>
#include <memory>
namespace LTXC {
    namespace ExtItf {
        class GPIBInstanceController;
        class GPIBBusTypeController : public BusTypeController {
        public:
            GPIBBusTypeController();
            virtual ~GPIBBusTypeController();
            void findInstances(BusInstanceTable &busInstances);
            bool probe();
            const std::vector<std::string> getNames() const;
            const int minAddress() const;
            const int maxAddress() const;
            bool isValidAddress(const int) const;
        private:
            bool _probeDone;
            void hwInit();
            bool isValid(const std::string &instance);
            std::string getNewInstanceName(int fileDes);
            bool lookForDevices(const std::vector<std::string> &files, const std::string &findStr);
            int startSerialPort(const std::string &);
            int getFileDes(const std::string &);
            void addCard(const int boardID);
            std::map<std::string, std::shared_ptr<GPIBInstanceController>> _instanceTable;
 
            // no copies
            GPIBBusTypeController(const GPIBBusTypeController&) = delete;
            GPIBBusTypeController &operator=(const GPIBBusTypeController&) = delete;
        };
    }
}
