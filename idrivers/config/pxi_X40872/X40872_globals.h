#pragma once

namespace LTXC
{
///////////////////////////////////////////////////////////////////////////////
// X40872 - Quad 4 to 1 RF Multiplexer 3GHz 50 Ohm MCX
    int const MAX_RESOURCES_PER_X40872(4); // Each mux Channel is a resource.

    char const * const UTL_X40872_PIN_NAME_PREFIX = "MUX";
    char const * const UTL_X40872_HWTYPE = "PXI_X40872";
    char const * const UTL_X40872_NAME = "PXI_X40872";
    char const * const UTL_X40872_FULL_NAME = "PI_PXI_X40872";
}
