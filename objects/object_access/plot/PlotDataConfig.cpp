#include <UTL_OA_Plot.h>
#include <UTL_TracerExtensions.h>

namespace UTL
{
    // PLOT_DISPLAY_TYPE Type;  // Data stream type (Def: DEFAULT_PLOT_TYPE)
    // int Color;               // Color number or -1 for auto select (Def: -1)
    // int Width;               // Fixed width value or 0 for auto (Def: 0)
    // int Precision;           // precision if applicable (Def: 3)
    // int XAxisIndex;          // index into X axis array (Def: 0)
    // int YAxisIndex;          // index into Y axis array (Def: 0)
    // int ZAxisIndex;          // index into Z axis array (Def: 0)
    // int HistogramBinCount;   // Number of bins to use for Histogram plot
    PlotDataConfig::
    PlotDataConfig( PLOT_DISPLAY_TYPE type,
                    int color,
                    int precision,
                    int x_axis,
                    int y_axis,
                    int z_axis)
    :
        Type(type),
        Color(color),
        Width(0),
        Precision(precision),
        XAxisIndex(x_axis),
        YAxisIndex(y_axis),
        ZAxisIndex(z_axis),
        HistogramBinCount(16)
    { UTL_TRACE_OBJECTS_NONCONST();
    }
}
