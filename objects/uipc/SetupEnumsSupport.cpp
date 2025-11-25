#include "SetupEnumsSupport.h"
#include <stdexcept>

namespace LTXC
{
    namespace ObjectAccess
    {
        evWaveformFormatType ConvertType(WAVEFORM_FORMAT_TYPE type)
        {
            switch (type)
            {
                case WF_INVALID_FORMAT:
                    return evwft_InvalidFormat;
                case WF_DRIVE_FORMAT:
                    return evwft_DriveFormat;
                case WF_COMPARE_FORMAT:
                    return evwft_CompareFormat;

                default: break;
            }

            throw std::runtime_error("Unknown WAVEFORM_FORMAT_TYPE value");
        }

        EV_FormatFilter ConvertType(FORMAT_FILTER filter)
        {
            switch (filter)
            {
                case INVALID_FILTER:
                    return EV_INVALID_FILTER;
                case USED_FORMATS:
                    return EV_USED_FORMATS;
                case ALL_FORMATS:
                    return EV_ALL_FORMATS;

                default: break;
            }

            throw std::runtime_error("Unknown FORMAT_FILTER value");
        }
    }
}

