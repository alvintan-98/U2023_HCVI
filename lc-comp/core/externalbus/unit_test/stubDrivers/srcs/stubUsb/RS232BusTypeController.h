/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/* finds and creates an RS232InstanceController for each (simulated) serial device */
#include "externalbus/BusTypeController.h"
#include <map>
#include <memory>
namespace LTXC {
    namespace ExtItf {
        class RS232InstanceController;
        class RS232BusTypeController : public BusTypeController {
        public:
            RS232BusTypeController();
            virtual ~RS232BusTypeController();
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
            void findAllPorts(std::vector<int> &, std::vector<int> &, std::vector<int> &);
            void findAllSerialPorts(std::vector<int> &fileDescriptors);
            void findAllUSBSerialPorts(std::vector<int> &fileDescriptors);
            void findAllUSBTmcSerialPorts(std::vector<int> &fileDescriptors);
            int startSerialPort(const std::string &);
            int getFileDes(const std::string &);
            void addCard(const int fileDescriptor, const std::string& type);
            std::map<std::string, std::shared_ptr<RS232InstanceController>> _instanceTable;
        
            // no copies
            RS232BusTypeController(const RS232BusTypeController&) = delete;
            RS232BusTypeController &operator=(const RS232BusTypeController&) = delete;
        };
    }
}
