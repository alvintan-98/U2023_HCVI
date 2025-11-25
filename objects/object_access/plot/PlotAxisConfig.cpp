#include <UTL_OA_Plot.h>
#include <UTL_TracerExtensions.h>

namespace UTL
{
    // PLOT_AXIS_TYPE Type;   // scale display type (Def: PLOT_AXIS_INDEX)
    // PLOT_AXIS_MODE Mode;   // Auto scaling (Def: PLOT_SCALE_ON_FIRST)
    // StringS Label;         // Label for axis (Def: "")
    // StringS Units;         // Unit string for axis (Def: "")
    // FloatS Multiplier;     // Used to scale (Def: 1.0)
    // FloatS Offset;         // Offset added to axis
    // int TotalTicks;        // Overall number of ticks (Def: 16)
    // int NumMajorTicks;     // Number of major steps along scale (Def: 8)
    // int Width;             // Value label width (Def: 0)
    // int Precision;         // Value label precision (Def: 2)
    // FloatS Min;            // Min value for non autoscale (Def: UTL_VOID)
    // FloatS Max;            // Max value for non autoscale (Def: UTL_VOID)
    // BoolS DisplayAsLog;    // Display axis logarithmically
    PlotAxisConfig::
    PlotAxisConfig( PLOT_AXIS_MODE mode,
                    const StringS &label,
                    const StringS &units,
                    const FloatS &multiplier )
    : 
        Mode(mode), 
        Label(label), 
        Units(units), 
        Multiplier(multiplier),
        Offset(0.0),
        TotalTicks(16),
        NumMajorTicks(8),
        Width(0),
        Precision(0),
        Min(UTL::UTL_VOID),
        Max(UTL::UTL_VOID),
        DisplayAsLog(false)
    { UTL_TRACE_OBJECTS_NONCONST();
    }

    void PlotAxisConfig::
    SetTicks(int number_ticks, int num_major_ticks)
    { UTL_TRACE_OBJECTS_NONCONST();
        TotalTicks = number_ticks;
        NumMajorTicks = num_major_ticks;
    }

    void PlotAxisConfig::
    SetScale(const FloatS &min, const FloatS &max)
    { UTL_TRACE_OBJECTS_NONCONST();
        Min = min;
        Max = max;
    }

}
