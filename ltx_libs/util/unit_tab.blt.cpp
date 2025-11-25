#include "include/ltx_std.h"
#include "include/token.h"
#include "include/units.h"
#include "include/unit_tab.h"

/*EXPORT*/ TOK_TAB unit_tok_tab[] = {
    {(TEXT *)"\01a", U_A},
    {(TEXT *)"\01f", U_F},
    {(TEXT *)"\01h", U_H},
    {(TEXT *)"\01j", U_J},
    {(TEXT *)"\01s", U_S},
    {(TEXT *)"\01v", U_V},
    {(TEXT *)"\01w", U_WATTS},
    {(TEXT *)"\02db", U_DB},
    {(TEXT *)"\02dg", U_DG},
    {(TEXT *)"\02fa", U_FA},
    {(TEXT *)"\02hz", U_HZ},
    {(TEXT *)"\02kv", U_KV},
    {(TEXT *)"\02ma", U_MA},
    {(TEXT *)"\02mf", U_MF},
    {(TEXT *)"\02mh", U_MH},
    {(TEXT *)"\02mj", U_MJ},
    {(TEXT *)"\02mm", U_MM},
    {(TEXT *)"\02ms", U_MS},
    {(TEXT *)"\02mv", U_MV},
    {(TEXT *)"\02mw", U_MW},
    {(TEXT *)"\02na", U_NA},
    {(TEXT *)"\02nf", U_NF},
    {(TEXT *)"\02nh", U_NH},
    {(TEXT *)"\02ns", U_NS},
    {(TEXT *)"\02nv", U_NV},
    {(TEXT *)"\02pa", U_PA},
    {(TEXT *)"\02pf", U_PF},
    {(TEXT *)"\02ps", U_PS},
    {(TEXT *)"\02ua", U_UA},
    {(TEXT *)"\02uf", U_UF},
    {(TEXT *)"\02uh", U_UH},
    {(TEXT *)"\02uj", U_UJ},
    {(TEXT *)"\02um", U_UM},
    {(TEXT *)"\02us", U_US},
    {(TEXT *)"\02uv", U_UV},
    {(TEXT *)"\02uw", U_UW},
    {(TEXT *)"\03amp", U_A},
    {(TEXT *)"\03dbc", U_DBC},
    {(TEXT *)"\03dbm", U_DBM},
    {(TEXT *)"\03deg", U_DG},
    {(TEXT *)"\03dgr", U_DG},
    {(TEXT *)"\03ghz", U_GHZ},
    {(TEXT *)"\03khz", U_KHZ},
    {(TEXT *)"\03lsb", U_LSB},
    {(TEXT *)"\03mhz", U_MHZ},
    {(TEXT *)"\03ohm", U_OHM},
    {(TEXT *)"\03pct", U_PCT},
    {(TEXT *)"\03ppm", U_PPM},
    {(TEXT *)"\03rad", U_RAD},
    {(TEXT *)"\03rpm", U_RPM},
    {(TEXT *)"\03sec", U_S},
    {(TEXT *)"\03v/s", U_V_SEC},
    {(TEXT *)"\03v/v", U_V_V},
    {(TEXT *)"\03v_v", U_V_V},
    {(TEXT *)"\04amps", U_A},
    {(TEXT *)"\04gohm", U_GOHM},
    {(TEXT *)"\04kohm", U_KOHM},
    {(TEXT *)"\04mdeg", U_MDGR},
    {(TEXT *)"\04mdgr", U_MDGR},
    {(TEXT *)"\04mm/s", U_MM_S},
    {(TEXT *)"\04mm_s", U_MM_S},
    {(TEXT *)"\04mohm", U_MOHM},
    {(TEXT *)"\04mrad", U_MRAD},
    {(TEXT *)"\04ohms", U_OHM},
    {(TEXT *)"\04secs", U_S},
    {(TEXT *)"\04tohm", U_TOHM},
    {(TEXT *)"\04um_s", U_UM_S},
    {(TEXT *)"\04v/ms", U_V_MS},
    {(TEXT *)"\04v/mv", U_V_MV},
    {(TEXT *)"\04v/ns", U_V_NS},
    {(TEXT *)"\04v/us", U_V_US},
    {(TEXT *)"\04v_ms", U_V_MS},
    {(TEXT *)"\04v_mv", U_V_MV},
    {(TEXT *)"\04v_ns", U_V_NS},
    {(TEXT *)"\04v_us", U_V_US},
    {(TEXT *)"\04volt", U_V},
    {(TEXT *)"\05gohms", U_GOHM},
    {(TEXT *)"\05kohms", U_KOHM},
    {(TEXT *)"\05mohms", U_MOHM},
    {(TEXT *)"\05tohms", U_TOHM},
    {(TEXT *)"\05v_sec", U_V_SEC},
    {(TEXT *)"\05volts", U_V},
    {(TEXT *)"\05watts", U_WATTS},
    {(TEXT *)"\06mm_sec", U_MM_S},
    {(TEXT *)"\06um_sec", U_UM_S},
    {(TEXT *)"\10milliohm", U_MILLIOHM},
    {(TEXT *)"\11milliohms", U_MILLIOHM},
};

/*EXPORT*/ INT nunits = sizeof(unit_tok_tab) / sizeof (TOK_TAB);

UNIT_INFO unit_info_tab[] = 
    {
        {(TEXT *)"A",   (TEXT *)"A",      (COUNT) 0,     (DOUBLE) 1.0}, /* U_A, 'a' */
        {(TEXT *)"F",   (TEXT *)"F",      (COUNT) 0,     (DOUBLE) 1.0}, /* U_F, 'f' */
        {(TEXT *)"H",   (TEXT *)"H",      (COUNT) 0,     (DOUBLE) 1.0}, /* U_H, 'h' */
        {(TEXT *)"s",   (TEXT *)"s",      (COUNT) 0,     (DOUBLE) 1.0}, /* U_S, 's' */
        {(TEXT *)"V",   (TEXT *)"V",      (COUNT) 0,     (DOUBLE) 1.0}, /* U_V, 'v' */
        {(TEXT *)"dB",   (TEXT *)"dB",    (COUNT) 0,     (DOUBLE) 1.0}, /* U_DB, 'db' */
        {(TEXT *)"deg",  (TEXT *)"deg",   (COUNT) 0,     (DOUBLE) 1.0}, /* U_DG, 'dg' */
        {(TEXT *)"fA",   (TEXT *)"A",     (COUNT)-15,    (DOUBLE) 1.0e-15}, /* U_FA, 'fa' */
        {(TEXT *)"Hz",   (TEXT *)"Hz",    (COUNT) 0,     (DOUBLE) 1.0}, /* U_HZ, 'hz' */
        {(TEXT *)"kV",   (TEXT *)"V",     (COUNT) 3,     (DOUBLE) 1.0e3}, /* U_KV, 'kv' */
        {(TEXT *)"mA",   (TEXT *)"A",     (COUNT)-3,     (DOUBLE) 1.0e-3}, /* U_MA, 'ma' */
        {(TEXT *)"mF",   (TEXT *)"F",     (COUNT)-3,     (DOUBLE) 1.0e-3}, /* U_MF, 'mf' */
        {(TEXT *)"mH",   (TEXT *)"H",     (COUNT)-3,     (DOUBLE) 1.0e-3}, /* U_MH, 'mh' */
        {(TEXT *)"mm",   (TEXT *)"m",     (COUNT)-3,     (DOUBLE) 1.0e-3}, /* U_MM, 'mm' */
        {(TEXT *)"ms",   (TEXT *)"s",     (COUNT)-3,     (DOUBLE) 1.0e-3}, /* U_MS, 'ms' */
        {(TEXT *)"mV",   (TEXT *)"V",     (COUNT)-3,     (DOUBLE) 1.0e-3}, /* U_MV, 'mv' */
        {(TEXT *)"mW",   (TEXT *)"W",     (COUNT)-3,     (DOUBLE) 1.0e-3}, /* U_MW, 'mw' */
        {(TEXT *)"nA",   (TEXT *)"A",     (COUNT)-9,     (DOUBLE) 1.0e-9}, /* U_NA, 'na' */
        {(TEXT *)"nF",   (TEXT *)"F",     (COUNT)-9,     (DOUBLE) 1.0e-9}, /* U_NF, 'nf' */
        {(TEXT *)"nH",   (TEXT *)"H",     (COUNT)-9,     (DOUBLE) 1.0e-9}, /* U_NH, 'nh' */
        {(TEXT *)"ns",   (TEXT *)"s",     (COUNT)-9,     (DOUBLE) 1.0e-9}, /* U_NS, 'ns' */
        {(TEXT *)"nV",   (TEXT *)"V",     (COUNT)-9,     (DOUBLE) 1.0e-9}, /* U_NV, 'nv' */
        {(TEXT *)"pA",   (TEXT *)"A",     (COUNT)-12,    (DOUBLE) 1.0e-12}, /* U_PA, 'pa' */
        {(TEXT *)"pF",   (TEXT *)"F",     (COUNT)-12,    (DOUBLE) 1.0e-12}, /* U_PF, 'pf' */
        {(TEXT *)"ps",   (TEXT *)"s",     (COUNT)-12,    (DOUBLE) 1.0e-12}, /* U_PS, 'ps' */
        {(TEXT *)"uA",   (TEXT *)"A",     (COUNT)-6,     (DOUBLE) 1.0e-6}, /* U_UA, 'ua' */
        {(TEXT *)"uF",   (TEXT *)"F",     (COUNT)-6,     (DOUBLE) 1.0e-6}, /* U_UF, 'uf' */
        {(TEXT *)"uH",   (TEXT *)"H",     (COUNT)-6,     (DOUBLE) 1.0e-6}, /* U_UH, 'uh' */
        {(TEXT *)"us",   (TEXT *)"s",     (COUNT)-6,     (DOUBLE) 1.0e-6}, /* U_US, 'us' */
        {(TEXT *)"uV",   (TEXT *)"V",     (COUNT)-6,     (DOUBLE) 1.0e-6}, /* U_UV, 'uv' */
        {(TEXT *)"uW",   (TEXT *)"W",     (COUNT)-6,     (DOUBLE) 1.0e-6}, /* U_UW, 'uw' */
        {(TEXT *)"GHz",  (TEXT *)"Hz",    (COUNT) 9,     (DOUBLE) 1.0e9}, /* U_GHZ, 'ghz' */
        {(TEXT *)"kHz",  (TEXT *)"Hz",    (COUNT) 3,     (DOUBLE) 1.0e3}, /* U_KHZ, 'khz' */
        {(TEXT *)"LSB",  (TEXT *)"LSB",   (COUNT) 0,     (DOUBLE) 1.0}, /* U_LSB, 'lsb' */
        {(TEXT *)"MHz",  (TEXT *)"Hz",    (COUNT) 6,     (DOUBLE) 1.0e6}, /* U_MHZ, 'mhz' */
        {(TEXT *)"ohm",  (TEXT *)"ohm",   (COUNT) 0,     (DOUBLE) 1.0}, /* U_OHM, 'ohm' */
        {(TEXT *)"ppm",  (TEXT *)"ppm",   (COUNT)-6,     (DOUBLE) 1.0e-6}, /* U_PPM, 'ppm' */
        {(TEXT *)"rad",  (TEXT *)"rad",   (COUNT) 0,     (DOUBLE) 1.0}, /* U_RAD, 'rad' */
        {(TEXT *)"rpm",  (TEXT *)"rpm",   (COUNT) 0,     (DOUBLE) 1.0}, /* U_RPM, 'rpm' */
        {(TEXT *)"V/V",  (TEXT *)"V/V",   (COUNT) 0,     (DOUBLE) 1.0}, /* U_V_V, 'v_v' */
        {(TEXT *)"Gohm", (TEXT *)"ohm",   (COUNT) 9,     (DOUBLE) 1.0e9}, /* U_GOHM, 'gohm' */
        {(TEXT *)"kohm", (TEXT *)"ohm",   (COUNT) 3,     (DOUBLE) 1.0e3}, /* U_KOHM, 'kohm' */
        {(TEXT *)"mdeg", (TEXT *)"deg",   (COUNT)-3,     (DOUBLE) 1.0e-3}, /* U_MDGR, 'mdgr' */
        {(TEXT *)"mm/s", (TEXT *)"m/s",   (COUNT)-3,     (DOUBLE) 1.0e-3}, /* U_MM_S, 'mm_s' */
        {(TEXT *)"Mohm", (TEXT *)"ohm",   (COUNT) 6,     (DOUBLE) 1.0e6}, /* U_MOHM, 'mohm' */
        {(TEXT *)"mrad", (TEXT *)"rad",   (COUNT)-3,     (DOUBLE) 1.0e-3}, /* U_MRAD, 'mrad' */
        {(TEXT *)"Tohm", (TEXT *)"ohm",   (COUNT) 12,    (DOUBLE) 1.0e12}, /* U_TOHM, 'tohm' */
        {(TEXT *)"V/ms", (TEXT *)"V/s",   (COUNT) 3,     (DOUBLE) 1.0e3}, /* U_V_MS, 'v_ms' */
        {(TEXT *)"V/mV", (TEXT *)"V/V",   (COUNT) 3,     (DOUBLE) 1.0e3}, /* U_V_MV, 'v_mv' */
        {(TEXT *)"V/ns", (TEXT *)"V/s",   (COUNT) 9,     (DOUBLE) 1.0e9}, /* U_V_NS, 'v_ns' */
        {(TEXT *)"V/us", (TEXT *)"V/s",   (COUNT) 6,     (DOUBLE) 1.0e6}, /* U_V_US, 'v_us' */
        {(TEXT *)"V/s",  (TEXT *)"V/s",   (COUNT) 0,     (DOUBLE) 1.0}, /* U_V_SEC, 'v_sec' */
        {(TEXT *)"W",    (TEXT *)"W",     (COUNT) 0,     (DOUBLE) 1.0}, /* U_WATTS, 'watts' */
        {(TEXT *)"um/s", (TEXT *)"m/s",   (COUNT)-6,     (DOUBLE) 1.0e-6}, /* U_UM_S, 'um_s' */
        {(TEXT *)"um",   (TEXT *)"m",    (COUNT)-6,     (DOUBLE) 1.0e-6}, /* U_UM, 'um' */
        {(TEXT *)"j",    (TEXT *)"j",     (COUNT) 0,     (DOUBLE) 1.0}, /* U_J, 'j' */
        {(TEXT *)"mj",   (TEXT *)"j",     (COUNT)-3,     (DOUBLE) 1.0e-3}, /* U_MJ, 'mj' */
        {(TEXT *)"uj",   (TEXT *)"j",     (COUNT)-9,     (DOUBLE) 1.0e-6}, /* U_UJ, 'uj' */
        {(TEXT *)"dBm",  (TEXT *)"dBm",   (COUNT) 0,     (DOUBLE) 1.0}, /* U_DBM, 'dbm' */
        {(TEXT *)"dBc",  (TEXT *)"dBc",   (COUNT) 0,     (DOUBLE) 1.0}, /* U_DBC, 'dbc' */
        {(TEXT *)"pct",  (TEXT *)"pct",   (COUNT)-2,     (DOUBLE) 1.0e-2}, /* U_PCT, 'pct' */
        {(TEXT *)"milliohm",   (TEXT *)"ohm",   (COUNT)-3,     (DOUBLE) 1.0e-3}, /* U_MILLIOHM, 'milliohm' */
    }; /* end of unit_info_tab */
