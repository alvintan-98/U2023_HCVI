#include <UTL_OA_Plot.h>
#include <UTL_TracerExtensions.h>

namespace UTL
{
    // StringS Title;          // Plot title (Def: "")
    // StringS SubTitle;       // Plot sub-title (Def: "")
    // PLOT_BASIC_TYPE Type;   // Overall display type (Def: DEFAULT_BASIC_TYPE)
    // int BGColor;            // Alternative background (Def:-1)
    // int Persistence;        // Limited persistence number (Def: 1)
    // PLOT_LEGEND Legend;     // Legend setting (Def: PLOT_LEGEND_TOP)
    // bool EnableVertGrid;    // vertical grid at Axis majors (Def: true)
    // bool EnableHorizGrid;   // horizontal grid at Axis majors (Def: true)
    // bool SwapXandY;         // Display X data on Y axis and vice versa

    // Initialization
    PlotConfig::
    PlotConfig( const StringS &title,
                const StringS &subtitle,
                PLOT_BASIC_TYPE type)
    :
        Title(title),
        SubTitle(subtitle),
        Type(type),
        BGColor(0),
        Persistence(1),
        Legend(PLOT_LEGEND_TOP),
        EnableVertGrid(true),
        EnableHorizGrid(true),
        SwapXandY(false)
    { UTL_TRACE_OBJECTS_NONCONST();
    }

    // Waveform plot extra setups
    void PlotConfig::
    SetupWF( PLOT_LEGEND legend,
             bool ena_vert_grid,
             bool ena_horiz_grid)
    { UTL_TRACE_OBJECTS_NONCONST();
        Legend = legend;
        EnableVertGrid = ena_vert_grid;
        EnableHorizGrid = ena_horiz_grid;
    }

}
