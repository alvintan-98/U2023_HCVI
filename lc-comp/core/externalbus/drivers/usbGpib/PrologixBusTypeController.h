/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/** @file
 *  @brief PrologixBusTypeController implementation
 *  @ingroup ExternalBus */
#include "externalbus/BusTypeController.h"
#include <map>
#include <memory>
namespace LTXC {
    namespace ExtItf {
        class PrologixInstanceController;
        /** Finds all Prologix adapters connected and creates a PrologixInstanceController for each one. */
        class PrologixBusTypeController : public BusTypeController {
        public:
            /** Uses probe() to find all Prologix adapters. */
            PrologixBusTypeController();
            virtual ~PrologixBusTypeController();
            /** Walks the file-system looking for all Prologix Adapters using lookForDevices.
                Returns true if one or more adapters were found. */
            bool probe();
            /** Fills in busInstances with all PrologixInstanceControllers found by probe(). */
            void findInstances(BusInstanceTable &busInstances);
            typedef std::vector<std::string> TypeNames;
            /** Returns the names of supported interfaces. */
            const TypeNames getNames() const;
            /** Returns the lowest valid GPIB address. */
            const int minAddress() const;
            /** Returns the highest valid GPIB address. */
            const int maxAddress() const;
            /** Uses minAddress() and maxAddress() to determine
                if addr is a valid GPIB address. */
            bool isValidAddress(const int addr) const;
        private:
            /** Set to true once probe() has finished. */
            bool _probeDone;
            /** Returns true if instance is the name of a
                PrologixInstanceController that has already been found. */
            /** Constructs a unique instance name given the passed in fileDes. */
            std::string getNewInstanceName(int fileDes);
            std::vector<int> _usedFileDescriptors {};

            /** Creates a new PrologixInstanceController for each entry in files that has
                a device name matching findStr.
                Returns true if one or more PrologixInstanceControllers have been created. */
            bool lookForDevices(const std::vector<std::string> &files, const std::string &findStr);
            /** Initializes the serial terminal settings for the passed in port.
                Returns the file descriptor of the corresponding serial device. */
            int startSerialPort(const std::string & port);
            /** Parses the passed in string for the file descriptor of the
                serial device corresponding to the instance controller name. */
            typedef std::map<std::string, std::shared_ptr<PrologixInstanceController>> InstanceMap;
            InstanceMap _instanceTable;
            /** PrologixBusTypeController cannot be copy constructed. */
            PrologixBusTypeController(const PrologixBusTypeController&) = delete;
            /** PrologixBusTypeController cannot be assigned. */
            PrologixBusTypeController &operator=(const PrologixBusTypeController&) = delete;

        };
    }
}
