#pragma once

namespace LTXC
{
///////////////////////////////////////////////////////////////////////////////
// M9336A - I/Q Arbitrary Waveform Generator 500 MHz BW 16 bit 3 channels
    int const MAX_RESOURCES_PER_M9336A(6);

    char const * const UTL_M9336A_PIN_NAME_PREFIX = "AWG";
    char const * const UTL_M9336A_HWTYPE = "AWGKS";
    char const * const UTL_M9336A_NAME = "PXI_M9336A";
    char const * const UTL_M9336A_FULL_NAME = "KS_PXI_M9336A";
}
