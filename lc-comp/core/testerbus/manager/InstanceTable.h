/*************************************************************************\    
* (c) Copyright 2011-2023, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
/*! @file
 *
 *  <Singleton> InstanceTable for this process. 
 *    This is a guide file for the process startup and configuration 
 *    to select only a given set of slots and PCI Bus's
 *
 *   This object is lives on all systems types, via its access in the configuration process.
 *
*/
#pragma once
#include "cosmlib/bitmask/BitMask.h"
#include <vector>

namespace LTXC
{
	namespace Core {
		namespace TesterBus {
            const static char * const CurrInstanceResources = "CurrInstanceResources";
            const static char * const AllInstancesResource  = "AllInstancesResource"; // Only set on server.

            class InstanceTable {
                InstanceTable();  // A singleton object, throws exception if created otherwise.
                ~InstanceTable();
            public:
                static InstanceTable &Reference(); // Access to singleton object.

                typedef std::vector<unsigned char> SlotBusTable; // SlotBusTable[slot]= 8bit mask
                // This table is used during config to limit the active PCI bus's by this process. 
                // 8bit mask supports 6 possible PCI bus ID's.
                //
                // For multi-instance setups this is used to trim the System map for this instance (linux process).
                // Vector contains: Slot[#] = bit mask of which PCI bus actively use in the process.
                // Shared list are the slots / bus's that are shared by instances. 
                // *** Must be called prior to BusManager.probe.
                void defineSetup(int id, const SlotBusTable &active, const SlotBusTable &shared); 

                bool                      isActive() const { return _isInstancing; }
                int                  getInstanceId() const { return _instanceId; }
                const SlotBusTable &getActiveTable() const { return _activeTbl; }
                const SlotBusTable &getSharedTable() const { return _sharedTbl; }

                // Active slots / buss's are intended to exclusive access by this process.
                bool isSlotActive(unsigned slot)                 const; // Slot shared indicates any bus is shared.
                bool  isBusActive(unsigned slot, unsigned busId) const; //Bus Id =0..5 for 6 possible PCI busId's.
                // Shared slots / buss's are shared by more than one instance.
                bool isSlotShared(unsigned slot)                 const; //Slot shared indicates usage across instances.
                bool  isBusShared(unsigned slot, unsigned busId) const; //Bus Id =0..5 for 6 possible PCI busId's.

                unsigned getBusMask(unsigned slot) const; // Active bus's for slot (Shared | Active)

                void displayConfig(std::ostream&) const;

                InstanceTable(const InstanceTable&) = delete; // No copies
                InstanceTable &operator=(const InstanceTable&) = delete; // No assignment

            private:

                bool _isInstancing; // True if defineSlotBusTable was called and activeTable is has selected data.
                int  _instanceId;   // 
                SlotBusTable _activeTbl;
                SlotBusTable _sharedTbl;
            };
        }
    }
}
