#pragma once
/*************************************************************************\
* (c) Copyright 2016-2022, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//----------------------------------------------------------------------------------------------------------
// RSGenDetector:  A singleton manager that detects the Rohde&Schwarz RF generators attached to the system.
//
//  This is part of the RF configuration area.  This is a TesterBus / Config time object.
//   ** Nothing in this library can depend on any Unison header files or types,
//   See: projects/UTL/Worksheets/InstrConfigDriver.pdf -> Configuration Startup Process
//    or: UnisonHelp -> 3pdi Doc -> Overview -> TesterBus and Config Overview -> Configuration Startup Process
//
//  This code will be instantiated by the rackConfigurator on all testers.
//  Optimally this code should be located at: /vobs/idrivers/config/infrastructures/RfSupport
//
//   This object maintains knowledge of what generators are connected to the system.
//   This object support access to the R&S generators with USB,PCIe,TCIP-Socket access.
//   Upon first access, the PCIe and USB generators are scanned.
//    For every detectGenerators access, the USB generators are re-scanned.
//    Currently TCPIP access is only handled when an non-PCIe/USB serialNum is used in getHandle.
//
//    When getHandle is called with a serial number that is not detected on the PCIe/USB interface,
//     the mechanism will try to connect to the generator with a TCPIP socket.
//     If this works the socket is recorded as an available serialNumber on a TCPIP socket.
//
#include "testerbus/instrument/InstrumentId.h"
#include <set>

namespace LTXC {
    namespace RFSystem { 

        class RSGenDetector {
        public:
            static const std::set<int> &detect(int serNum); // Returns set of detected generator serialNumbers.
            static std::set<int> transientUsbList(); // Returns set of transient USB generators, possibly on loadboard.
            static int getHandle(int serNum, bool isSystemSgs=true); // -1 indicates no connection.
            static bool getConfigInfo(int handle, Core::InstrumentId&, bool closeHandle=false);
            static bool getExtensionInfo(int handle, Core::InstrumentId&, bool closeHandle=false);

            typedef enum{ Noop_Connection, PCIe_Connection, USB_Connection, TCPIP_Connection } ConnectionTypes;
            static ConnectionTypes getConnectionType(int serialNum);
            static const char *connectionTypeName(ConnectionTypes);

            RSGenDetector() = delete;
            RSGenDetector(const RSGenDetector&) = delete;
            RSGenDetector &operator=(const RSGenDetector&) = delete;
        };
    }
}

//-----------------------------------------------------------------------------------------------------------------
