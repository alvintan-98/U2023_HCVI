#pragma once
/****************************************************************************\
* (c) Copyright xxxx-2018, LTX-Credence Corporation                          *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of LTX-Credence. Unless otherwise agreed to in writing *
*   by LTX-Credence, you have no license to use or exploit this program, and *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of LTX-Credence. All Rights Reserved.           *
\****************************************************************************/
/*! @file
 *
 * Defines the Stdf server interface for the UtlDatalogManager.
 *
*/
#include "PinVars.h" // For UTL::PinML definitions.
#include "cosmlib/managed_object/ManagedObjectContainers.h"
#include "cosmlib/thread_support/AtomicCounter.h"
#include <ostream>

namespace LTXC 
{
    namespace Datalog {

        class AdapterBrdInfo {
            AdapterBrdInfo(bool);  // Only constructable via Get interface.
            ~AdapterBrdInfo();
        public: 
            typedef Cosmos::ManagedObjectPointer<AdapterBrdInfo> Ptr;

            void incRefCount() { _refCount.inc(); }
            void destroy()     { if (_refCount.dec()) delete this; } 

            static Ptr Get(bool isCollector=false);

            struct PinInfo {
                std::string _pinName;
                std::vector<std::string> _resNames;
                PinInfo(int numSites);
            };

            struct GroupInfo {
                std::string _grpName;
                int         _pgid;
                UTL::PinML  _pinML;
                GroupInfo(const char*, int, const UTL::PinML&);
            };

            int numPins() const;
            const PinInfo &pin(int) const;

            int numGroups() const;
            const GroupInfo &grp(int) const;

            AdapterBrdInfo(const AdapterBrdInfo&) = delete;
            AdapterBrdInfo &operator=(const AdapterBrdInfo&) = delete;

        private:
            Cosmos::AtomicCounter  _refCount;
            std::vector<PinInfo>   _pinTable;
            std::vector<GroupInfo> _grpTable;
        };

        class StdfServer {
        public:
            static void Activate(int slot);
            static void SetOpen(int slot, bool is_open);
            static void ReportFileClose(int slot);
            static void ReportFileOpen(int slot, int fd);
            static void ReportFileOpen(int slot, std::ostream & strm);

            StdfServer() = delete;
            StdfServer(const StdfServer&) = delete;
        };

        enum class BinaryType
        {
            UNKNOWN,
            STDF,
            ASCII,
            RITdb
        };
        // Sets common datalog slot properties
        // Returns true if the slot exists, false otherwise
        bool SetDatalogFlags(int dlog_slot, bool lock_stream, BinaryType datalog_type, bool enabled = true);

        // Used by DoCollection for skipping locked datalogs
        bool IsSlotLocked(int dlog_slot);
    }
}
