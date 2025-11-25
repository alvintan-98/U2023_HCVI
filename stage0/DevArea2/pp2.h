#ifndef PP2_H
#define PP2_H

#include "pp.hxx"

enum ev_PP_enum_test_options {
    ev_PP_hb_chan2,                     /* HB 2 Channel mode */
    ev_PP_hb_chan4,                     /* HB 4 Channel mode */
    ev_PP_hb_chan8,                     /* HB 8 Channel mode */
    ev_PP_hb_250,                       /* HB low frequency */
    ev_PP_hb_400,                       /* HB high frequency */
    ev_PP_max_enum_options
};

enum utl_PP_board_licenses {
    utl_PP_memory_8M,                   /* 8M pattern memory */
    utl_PP_memory_16M,                  /* 16M pattern memory */
    utl_PP_memory_32M,                  /* 32M pattern memory */
    utl_PP_memory_64M,                  /* 64M pattern memory */
    utl_PP_memory_128M,                 /* 128M pattern memory */
    utl_PP_memory_256M,                 /* 256M pattern memory */
    utl_PP_memory_512M,                 /* 512M pattern memory */
    utl_PP_memory_1G,                   /* 1G pattern memory */
    utl_PP_memory_2G,                   /* 2G pattern memory */
    utl_PP_freq_25M,                    /* 25MHz max frequency */
    utl_PP_freq_50M,                    /* 50MHz max frequency */
    utl_PP_freq_100M,                   /* 100MHz max frequency */
    utl_PP_freq_200M,                   /* 200MHz max frequency */
    utl_PP_freq_400M,                   /* 400MHz max frequency */
    utl_PP_freq_800M,                   /* 800MHz max frequency */
    utl_PP_MaxBoardLicense
};

enum ev_PP_token_groups {
   ev_PP_options,
   ev_PP_enum_options,
   ev_PP_frequency,
   ev_PP_dig_type,
   ev_PP_floating,
   ev_PP_board_license,
   ev_PP_max_token_groups
};

enum ev_PP_flags {
    ev_PP_no_flag =                0x0,     // no flags (cleared condition)
    ev_PP_omit_freq_display =      0x1      // causes the Id method to skip the frequency keys
};

struct intPricePerfStruct : evPricePerfStruct {
    public:
        ev_PP_frequency_levels GetFreqLevel(int channel) const;
                        /* Interface for diagnostic checks */
        int GetNumFloatingBds() const;
        int GetNumFloatingBds(ev_PP_frequency_levels freq) const;
        ev_PP_frequency_levels GetMaxFloatingLevel() const;

        void DebugDump(FILE *, int) const;
    private:
};

int evFindDigital(const char *str);
const char *evGetDigitalName(int dig);
int evGetNumGroups(int dig);
int evGetNumChansPerGroup(int dig);
int evGetNumChansPerBoard(int dig);
int evNumTokens(int dig, ev_PP_token_groups type);
int evGetToken(int dig, ev_PP_token_groups type, int which);
int evFindToken(int dig, const char *str);
const char *evGetTokenInfo(int dig, int token, int &bits, ev_PP_token_groups &type);
int evGetNumEnumOptionGroups();
int evGetEnumOptionGroup(int bits);

#endif	/* PRICE_PERFORMANCE_HXX */
