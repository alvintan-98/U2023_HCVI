#pragma once

namespace UTL
{
    namespace APPS
    {
        enum class MeasurePower { SPECTRUM, ENVELOPE };

        enum class RfSourceMode { CW, MODULATED };

        enum class MeasureTriggerMode{TRIGGER_SOFTWARE, TRIGGER_BUS, TRIGGER_ENVELOPE};

        enum class SourceTriggerMode{TRIGGER_SOFTWARE, TRIGGER_BUS};

        namespace RfModulation {
            enum class InfoType { BASIC, WLAN, NR5G, LTE, BLUETOOTH, CDMA, EDGE, UNKNOWN };
        }
        enum class ResamplingMode{DOWNSAMPLE_ONLY, RESAMPLE_REFERENCE, NO_RESAMPLING};
    }
}
