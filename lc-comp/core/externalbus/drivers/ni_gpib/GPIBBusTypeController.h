#pragma once
/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/** @file
    @brief GPIBBusTypeController implementation
    @ingroup ExternalBus */
#include "externalbus/BusTypeController.h"
#include <map>
#include <memory>
namespace LTXC {
    namespace ExtItf {
        class GPIBInstanceController;
        /** Finds and manages all connected NI-GPIB card(s) creating
         * a GPIBInstanceController for each card. */
        class GPIBBusTypeController : public BusTypeController {
        public:
            /** Created by SiloFactoryInterface.
             *  Looks for GPIB boards using findInstances().*/
            GPIBBusTypeController();
            virtual ~GPIBBusTypeController() {}
            /** Uses probe() to find all NI-GPIB cards. */ 
            void findInstances(BusInstanceTable &busInstances);
            /** Looks for GPIB cards and creates
             * a GPIBBusInstanceController for each one found. */
            bool probe();
            typedef std::vector<std::string> TypeNames;
            /** Returns supported interface types (GPIB). */
            const TypeNames getNames() const;
            /** Returns the lowest allowed GPIB address. */
            const int minAddress() const;
            /** Returns the highest allowed GPIB address. */
            const int maxAddress() const;
            /** Returns true if the passed in address is
             * a valid GPIB address; false otherwise. */
            bool isValidAddress(const int) const;
        private:
            /** Once all GPIB cards have been searched for
             * this is set to true to indicate no more
             * searching for boards is required. */
            bool _probeDone;
            /** Returns true if instance has been found at probe time;
             * false otherwise. */
            /** Creates a new GPIBBusInstanceController for the GPIB board
             * with the passed in name, device handle and board number. */
            void addCard(const char *, const int deviceID, const int boardID);
            typedef std::map<std::string, std::shared_ptr<GPIBInstanceController>> InstanceTable;
            /** All GPIBBusInstanceControllers created (one per board). */
            InstanceTable _instanceTable;
 
            /** Copy constructor not allowed for GPIBBusTypeController. */
            GPIBBusTypeController(const GPIBBusTypeController&) = delete;
            /** Assignment operator not allowed for GPIBBusTypeController. */
            GPIBBusTypeController &operator=(const GPIBBusTypeController&) = delete;
        };
    }
}
