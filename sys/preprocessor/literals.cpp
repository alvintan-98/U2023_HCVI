#include "llvm/ADT/StringMap.h"

namespace
{
    struct Units
    {
       const char *from;
       const char *to;
    };

    llvm::StringMap<const char *> units_to_scale {
        // Amps

        {"EA", "e+18"},
        {"PA", "e+15"},
        {"TA", "e+12"},
        {"GA", "e+9"},
        {"MA", "e+6"},
        {"KA", "e+3",},
        {"kA", "e+3",},
        {"A",  "e+0"},
        {"mA", "e-3",},
        {"uA", "e-6",},
        {"nA", "e-9",},
        {"pA", "e-12",},
        {"fA", "e-15",},
        {"aA", "e-18",},

        // Volts

        {"EV", "e+18"},
        {"PV", "e+15"},
        {"TV", "e+12"},
        {"GV", "e+9"},
        {"MV", "e+6"},
        {"KV", "e+3",},
        {"kV", "e+3",},
        {"V",  "e+0"},
        {"mV", "e-3",},
        {"uV", "e-6",},
        {"nV", "e-9",},
        {"pV", "e-12",},
        {"fV", "e-15",},
        {"aV", "e-18",},

        // Watts

        {"EW", "e+18"},
        {"PW", "e+15"},
        {"TW", "e+12"},
        {"GW", "e+9"},
        {"MW", "e+6"},
        {"KW", "e+3"},
        {"kW", "e+3"},
        {"W",  "e+0"},
        {"mW", "e-3",},
        {"uW", "e-6",},
        {"nW", "e-9"},
        {"pW", "e-12"},
        {"fW", "e-15"},
        {"aW", "e-18"},

        // Seconds

        {"Esec", "e+18"},
        {"Psec", "e+15"},
        {"Tsec", "e+12"},
        {"Gsec", "e+9"},
        {"Msec", "e+6"},
        {"Ksec", "e+3"},
        {"ksec", "e+3"},
        {"sec",  "e+0"},
        {"msec", "e-3"},
        {"usec", "e-6"},
        {"nsec", "e-9"},
        {"psec", "e-12"},
        {"fsec", "e-15"},
        {"asec", "e-18"},

        {"Es", "e+18"},
        {"Ps", "e+15"},
        {"Ts", "e+12"},
        {"Gs", "e+9"},
        {"Ms", "e+6"},
        {"Ks", "e+3"},
        {"ks", "e+3"},
        {"s",  "e+0"},
        {"ms", "e-3"},
        {"us", "e-6"},
        {"ns", "e-9"},
        {"ps", "e-12"},
        {"fs", "e-15"},
        {"as", "e-18"},

        // Hertz

        {"EHz", "e+18"},
        {"PHz", "e+15"},
        {"THz", "e+12"},
        {"GHz", "e+9"},
        {"MHz", "e+6"},
        {"KHz", "e+3"},
        {"kHz", "e+3"},
        {"Hz",  "e+0"},
        {"mHz", "e-3"},
        {"uHz", "e-6"},
        {"nHz", "e-9"},
        {"pHz", "e-12"},
        {"fHz", "e-15"},
        {"aHz", "e-18"},

        // Decibels

        {"dBm", ""},
        {"dB",  ""},

        // Ohms

        {"EOhm", "e+18"},
        {"POhm", "e+15"},
        {"TOhm", "e+12"},
        {"GOhm", "e+9"},
        {"MOhm", "e+6"},
        {"KOhm", "e+3"},
        {"kOhm", "e+3"},
        {"Ohm",  "e+0"},
        {"mOhm", "e-3"},
        {"uOhm", "e-6"},
        {"nOhm", "e-9"},
        {"pOhm", "e-12"},
        {"fOhm", "e-15"},
        {"aOhm", "e-18"},

        // Farads

        {"EF", "e+18"},
        {"PF", "e+15"},
        {"TF", "e+12"},
        {"GF", "e+9"},
        {"MF", "e+6"},
        {"KF", "e+3"},
        {"kF", "e+3"},
        {"F",  "e+0"},
        {"mF", "e-3",},
        {"uF", "e-6",},
        {"nF", "e-9",},
        {"pF", "e-12"},
        {"fF", "e-15"},
        {"aF", "e-18"},

        // Henries

        {"EH", "e+18"},
        {"PH", "e+15"},
        {"TH", "e+12"},
        {"GH", "e+9"},
        {"MH", "e+6"},
        {"KH", "e+3"},
        {"kH", "e+3"},
        {"H",  "e+0"},
        {"mH", "e-3"},
        {"uH", "e-6"},
        {"nH", "e-9"},
        {"pH", "e-12"},
        {"fH", "e-15"},
        {"aH", "e-18"},

        // Degrees

        {"Edeg", "e+18"},
        {"Pdeg", "e+15"},
        {"Tdeg", "e+12"},
        {"Gdeg", "e+9"},
        {"Mdeg", "e+6"},
        {"Kdeg", "e+3"},
        {"kdeg", "e+3"},
        {"deg",  "e+0"},
        {"mdeg", "e-3"},
        {"udeg", "e-6"},
        {"ndeg", "e-9"},
        {"pdeg", "e-12"},
        {"fdeg", "e-15"},
        {"adeg", "e-18"},

        // Radians

        {"Erad", "e+18"},
        {"Prad", "e+15"},
        {"Trad", "e+12"},
        {"Grad", "e+9"},
        {"Mrad", "e+6"},
        {"Krad", "e+3"},
        {"krad", "e+3"},
        {"rad",  "e+0"},
        {"mrad", "e-3"},
        {"urad", "e-6"},
        {"nrad", "e-9"},
        {"prad", "e-12"},
        {"frad", "e-15"},
        {"arad", "e-18"},

        // Misc

        {"ppm", "e-6"},
        {"rpm", "e+0"},
        {"UI", "e+0"}
    };

}
namespace LTXC
{
    const char * GetUnitReplacement(const char * str)
    {
        auto it = units_to_scale.find(str);
        if (it != units_to_scale.end())
            return it->second;
        return NULL;
    }
}
