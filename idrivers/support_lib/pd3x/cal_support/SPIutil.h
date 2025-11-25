#pragma once
/*************************************************************************\
* (c) Copyright 2020-2020, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, have no license to use or exploit this               *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// The classes declared here provide access to the SPI registers on the Triton
// / Mt Evans PE ASIC.

#include <string>
#include "testerbus/hwaccess/HwStatus.h"

namespace LTXC {
namespace Core {
    class Resource;
    class Register;
}

namespace PHX_PD3x {

    enum PD3xPmuCmdOptions {
        PMU_WRITE                 = 0x1,
        PMU_READ                  = 0x0,
        PMU_PARALLEL              = 0x1,
        PMU_SEQUENTIAL            = 0x0,
        PMU_REGISTER              = 0x1,
        PMU_RAM                   = 0x0,
        PMU_CENTRAL               = 0x1,
        PMU_PERPIN                = 0x0,
    };

    // All methods are static, there is no per-instance member data.
    class SPIutil
    {
    public:
        // Check for any selected PMU busy on the global status register.
        static bool waitStatus(
                LTXC::Core::Register &reg,
                const std::string &statItem,
                LTXC::Core::HwStatus::Condition status,
                int timeout,
                int delay = 0); // additional delay if needed, default to 0us
        static bool checkBusyStatus(
                const LTXC::Core::Resource & rsrc,
                const std::string &statItem,
                int timeout,
                const std::string &dbgMsg);

        // Build a command word for the Triton / Mt Evans SPI interface.  See
        // PE_SPI_CMD in the PDIG functional spec, and also see table 40 (addr
        // space) in the ASIC data sheet, available in Agile as 165-3066-00.
        // Args:
        //   rw   - 0 = read, 1 = write
        //   parallel - parallel load (1 = true), used at FPGA level
        //   regBit   - register / RAM (1 / 0)
        //   central  - central / per-channel (1 / 0)
        //   chan     - channel 0-7, if applicable
        //   dacFunc  - see ASIC data sheet (e.g. 0 = DC levels)
        //   rsrcAddr - see ASIC data sheet (e.g. 0 = FV-0)
        static unsigned buildPmuCmd(int rw, int parallel, int regBit, int central,
                int chan, int dacFunc, int rsrcAddr);

        // Send a command (i.e. data) to the PMU ASIC for all selected pins.
        // Use buildPmuCmd to construct the pmuSPICmd argument.
        static void setPmuCmdWrite(const LTXC::Core::Resource& rsrc, const unsigned pmuSPICmd,
                const unsigned pmuSPIData);

        // Send a read command to the PMU ASIC for all selected pins.  Since
        // this is reading from hardware, rsrc should resolve to just one pin
        // (PMU channel).
        // Use buildPmuCmd to construct the pmuSPICmd argument.
        static unsigned setPmuCmdRead(const LTXC::Core::Resource& rsrc,
                const unsigned pmuSPICmd, unsigned simval=0);

    private:
        SPIutil();
        ~SPIutil();

        // Disallow copies of any kind.
        SPIutil(SPIutil const &);
        SPIutil &operator=(SPIutil const &);
    };
}
}
