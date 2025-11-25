//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmInfo.h
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
// 2009-01-28 jvf   SPR 124314 - created
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifndef DCTMINFO_H
#define DCTMINFO_H


//---------------------------------------------------------------------------------------------------------------------
// INCLUDES
//---------------------------------------------------------------------------------------------------------------------
#include "GDctm.h"


//---------------------------------------------------------------------------------------------------------------------
// DEFINES
//---------------------------------------------------------------------------------------------------------------------
#define BIT(n)   (1<<n)
#define CLEAR(n) (BIT((n+1)))
#define SET(n)   (BIT((n+1))|BIT(n))


//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCREMENT OPERATORS for ENUMS
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// dc source
inline DCTM_DSRC_CONFIG       &operator++(DCTM_DSRC_CONFIG& c)        { return c = DCTM_DSRC_CONFIG(c + 1);       }
inline DCTM_DSRC_CONN         &operator++(DCTM_DSRC_CONN& c)          { return c = DCTM_DSRC_CONN(c + 1);         }
inline DCTM_DSRC_DIFF_MODE    &operator++(DCTM_DSRC_DIFF_MODE& c)     { return c = DCTM_DSRC_DIFF_MODE(c + 1);    }
inline DCTM_DSRC_OFFSET_MODE  &operator++(DCTM_DSRC_OFFSET_MODE& c)   { return c = DCTM_DSRC_OFFSET_MODE(c + 1);  }
inline DCTM_DSRC_RANGE        &operator++(DCTM_DSRC_RANGE& c)         { return c = DCTM_DSRC_RANGE(c + 1);        }
inline DCTM_DSRC_TRIGGER      &operator++(DCTM_DSRC_TRIGGER& c)       { return c = DCTM_DSRC_TRIGGER(c + 1);      }
inline DCTM_DSRC_WAVEFORM     &operator++(DCTM_DSRC_WAVEFORM& c)      { return c = DCTM_DSRC_WAVEFORM(c + 1);     }
// dc measure
inline DCTM_DMSR_CAPTURE_MODE &operator++(DCTM_DMSR_CAPTURE_MODE& c)  { return c = DCTM_DMSR_CAPTURE_MODE(c + 1); }
inline DCTM_DMSR_CONFIG       &operator++(DCTM_DMSR_CONFIG& c)        { return c = DCTM_DMSR_CONFIG(c + 1);       }
inline DCTM_DMSR_CONN         &operator++(DCTM_DMSR_CONN& c)          { return c = DCTM_DMSR_CONN(c + 1);         }
inline DCTM_DMSR_FILTER       &operator++(DCTM_DMSR_FILTER& c)        { return c = DCTM_DMSR_FILTER(c + 1);       }
inline DCTM_DMSR_MODE         &operator++(DCTM_DMSR_MODE& c)          { return c = DCTM_DMSR_MODE(c + 1);         }
inline DCTM_DMSR_RANGE        &operator++(DCTM_DMSR_RANGE& c)         { return c = DCTM_DMSR_RANGE(c + 1);        }
inline DCTM_DMSR_SIDE         &operator++(DCTM_DMSR_SIDE& c)          { return c = DCTM_DMSR_SIDE(c + 1);         }
inline DCTM_DMSR_TRIGGER      &operator++(DCTM_DMSR_TRIGGER& c)       { return c = DCTM_DMSR_TRIGGER(c + 1);      }
// ac source                                                                                                      
inline DCTM_ASRC_AMPLITUDE    &operator++(DCTM_ASRC_AMPLITUDE& c)     { return c = DCTM_ASRC_AMPLITUDE(c + 1);    }
inline DCTM_ASRC_CONFIG       &operator++(DCTM_ASRC_CONFIG& c)        { return c = DCTM_ASRC_CONFIG(c + 1);       }
inline DCTM_ASRC_CONN         &operator++(DCTM_ASRC_CONN& c)          { return c = DCTM_ASRC_CONN(c + 1);         }
inline DCTM_ASRC_CONN_OUT     &operator++(DCTM_ASRC_CONN_OUT& c)      { return c = DCTM_ASRC_CONN_OUT(c + 1);     }
inline DCTM_ASRC_DIRECTION    &operator++(DCTM_ASRC_DIRECTION& c)     { return c = DCTM_ASRC_DIRECTION(c + 1);    }
inline DCTM_ASRC_NOTCH        &operator++(DCTM_ASRC_NOTCH& c)         { return c = DCTM_ASRC_NOTCH(c + 1);        }
inline DCTM_ASRC_RANGE        &operator++(DCTM_ASRC_RANGE& c)         { return c = DCTM_ASRC_RANGE(c + 1);        }
inline DCTM_ASRC_TRIGGER      &operator++(DCTM_ASRC_TRIGGER& c)       { return c = DCTM_ASRC_TRIGGER(c + 1);      }
// ac measure                                                                                                     
inline DCTM_AMSR_CONFIG       &operator++(DCTM_AMSR_CONFIG& c)        { return c = DCTM_AMSR_CONFIG(c + 1);       }
inline DCTM_AMSR_CONN         &operator++(DCTM_AMSR_CONN& c)          { return c = DCTM_AMSR_CONN(c + 1);         }
inline DCTM_AMSR_CONN_DIRECT  &operator++(DCTM_AMSR_CONN_DIRECT& c)   { return c = DCTM_AMSR_CONN_DIRECT(c + 1);  }
inline DCTM_AMSR_CONN_NULL    &operator++(DCTM_AMSR_CONN_NULL& c)     { return c = DCTM_AMSR_CONN_NULL(c + 1);    }
inline DCTM_AMSR_CLOCK        &operator++(DCTM_AMSR_CLOCK& c)         { return c = DCTM_AMSR_CLOCK(c + 1);        }
inline DCTM_AMSR_FILTER       &operator++(DCTM_AMSR_FILTER& c)        { return c = DCTM_AMSR_FILTER(c + 1);       }
inline DCTM_AMSR_MODE         &operator++(DCTM_AMSR_MODE& c)          { return c = DCTM_AMSR_MODE(c + 1);         }
inline DCTM_AMSR_RANGE        &operator++(DCTM_AMSR_RANGE& c)         { return c = DCTM_AMSR_RANGE(c + 1);        }
inline DCTM_AMSR_TRIGGER      &operator++(DCTM_AMSR_TRIGGER& c)       { return c = DCTM_AMSR_TRIGGER(c + 1);      }


//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CLASS
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class iDctm
{
  public:

    // global
    unsigned int         GetMemorySize(DCTM_STAGE stage)                                   { return GetMemory(stage).size; }
    unsigned short        GetMemoryOffset(DCTM_STAGE stage)                                 { return GetMemory(stage).offset; }
                                                                                            
    // dc                                                                                   
    unsigned short        GetDCRelayAddress(DCTM_DC_RELAY relay)                            { return GetDCRelay(relay).address; }
    unsigned short        GetDCRelayChannels(DCTM_DC_RELAY relay)                           { return GetDCRelay(relay).channels; }
    unsigned long long    GetDCRelayClose(DCTM_DC_RELAY relay)                              { return GetDCRelay(relay).bits_close; }
    const char*           GetDCRelayLabel(DCTM_DC_RELAY relay)                              { return GetDCRelay(relay).label; }
    unsigned long long    GetDCRelayOpen(DCTM_DC_RELAY relay)                               { return GetDCRelay(relay).bits_open; }
    // dc source                                                                            
    DCTM_DSRC_DIFF_MODE   GetDCSrcConnectionDiffMode(DCTM_DSRC_CONN conn)                   { return GetDCSrcConnection(conn).diff_mode; }
    const char*           GetDCSrcConnectionLabel(DCTM_DSRC_CONN conn)                      { return GetDCSrcConnection(conn).label; }
    unsigned long long    GetDCSrcConnectionRelays(DCTM_DSRC_CONN conn)                     { return GetDCSrcConnection(conn).relays; }
    unsigned long long    GetDCSrcConnectionRelaysAB(DCTM_DSRC_CONN conn, short chan)       { return GetDCSrcConnection(conn).relays_ab[(chan-1)/2]; }
    const char*           GetDCSrcDiffModeLabel(DCTM_DSRC_DIFF_MODE mode)                   { return GetDCSrcDiffMode(mode); }
    const char*           GetDCSrcOffsetModeLabel(DCTM_DSRC_OFFSET_MODE offset)             { return GetDCSrcOffsetMode(offset); }
    unsigned short        GetDCSrcRangeBits(DCTM_DSRC_RANGE range)                          { return GetDCSrcRange(range).bits; } 
    const char*           GetDCSrcRangeLabel(DCTM_DSRC_RANGE range)                         { return GetDCSrcRange(range).label; }      
    double                GetDCSrcRangeVoltage(DCTM_DSRC_RANGE range)                       { return GetDCSrcRange(range).voltage; }    
    const char*           GetDCSrcTriggerLabel(DCTM_DSRC_TRIGGER trigger)                   { return GetDCTrigger(trigger); }
    const char*           GetDCSrcWaveformLabel(DCTM_DSRC_WAVEFORM wave)                    { return GetDCSrcWaveform(wave); }
    // dc measure                                                                           
    const char*           GetDCMsrCaptureModeLabel(DCTM_DMSR_CAPTURE_MODE mode)             { return GetDCMsrCaptureMode(mode); }
    DCTM_DMSR_MODE        GetDCMsrConfigMode(DCTM_DMSR_CONFIG config)                       { return GetDCMsrConfig(config).mode; }
    unsigned long long    GetDCMsrConfigRelays(DCTM_DMSR_CONFIG config)                     { return GetDCMsrConfig(config).relays; }
    DCTM_DMSR_CONFIG      GetDCMsrConnectionConfig(DCTM_DMSR_CONN conn)                     { return GetDCMsrConnection(conn).config; }
    DCTM_DSRC_DIFF_MODE   GetDCMsrConnectionDiffMode(DCTM_DMSR_CONN conn)                   { return GetDCMsrConnection(conn).diff_mode; }
    const char*           GetDCMsrConnectionLabel(DCTM_DMSR_CONN conn)                      { return GetDCMsrConnection(conn).label; }
    unsigned long long    GetDCMsrConnectionRelaysDirect(DCTM_DMSR_CONN conn)               { return GetDCMsrConnection(conn).relays_direct; }
    unsigned long long    GetDCMsrConnectionRelaysNull(DCTM_DMSR_CONN conn)                 { return GetDCMsrConnection(conn).relays_null; }
    unsigned long long    GetDCMsrConnectionRelaysAB(DCTM_DMSR_CONN conn, short chan)       { return GetDCMsrConnection(conn).relays_ab[(chan-1)/2]; }
    unsigned short        GetDCMsrFilterBits(DCTM_DMSR_FILTER filter)                       { return GetDCMsrFilter(filter).bits; }   
    double                GetDCMsrFilterFrequency(DCTM_DMSR_FILTER filter)                  { return GetDCMsrFilter(filter).frequency; }
    const char*           GetDCMsrFilterLabel(DCTM_DMSR_FILTER filter)                      { return GetDCMsrFilter(filter).label; }  
    const char*           GetDCMsrModeLabel(DCTM_DMSR_MODE mode)                            { return GetDCMsrMode(mode).label; }
    unsigned short        GetDCMsrRangeBits(DCTM_DMSR_RANGE range)                          { return GetDCMsrRange(range).bits; } 
    const char*           GetDCMsrRangeLabel(DCTM_DMSR_RANGE range)                         { return GetDCMsrRange(range).label; }      
    double                GetDCMsrRangeVoltage(DCTM_DMSR_RANGE range)                       { return GetDCMsrRange(range).voltage; }    
    const char*           GetDCMsrTriggerLabel(DCTM_DMSR_TRIGGER trigger)                   { return GetDCTrigger(trigger); }
                                                                                            
    // ac                                                                                   
    unsigned short        GetACRelayAddress(DCTM_AC_RELAY relay)                            { return GetACRelay(relay).address; }
    unsigned short        GetACRelayChannels(DCTM_AC_RELAY relay)                           { return GetACRelay(relay).channels; }
    unsigned long long    GetACRelayClose(DCTM_AC_RELAY relay)                              { return GetACRelay(relay).bits_close; }
    const char*           GetACRelayLabel(DCTM_AC_RELAY relay)                              { return GetACRelay(relay).label; }
    bool                  GetACRelayMute(DCTM_AC_RELAY relay)                               { return GetACRelay(relay).mute; }
    unsigned long long    GetACRelayOpen(DCTM_AC_RELAY relay)                               { return GetACRelay(relay).bits_open; }
    // ac source                                                                            
    DCTM_ASRC_CAL_CONN    GetACSrcConfigConnection(DCTM_ASRC_CONFIG config)                 { return GetACSrcConfig(config).conn; }
    unsigned long long    GetACSrcConfigRelays(DCTM_ASRC_CONFIG config)                     { return GetACSrcConfig(config).relays; }
    DCTM_ASRC_CAL_CONN    GetACSrcConnectionCal(DCTM_ASRC_CONN_OUT conn)                    { return GetACSrcConnection(conn).cal_conn; }
    const char*           GetACSrcConnectionLabel(DCTM_ASRC_CONN_OUT conn)                  { return GetACSrcConnection(conn).label; }
    unsigned long long    GetACSrcConnectionRelays(DCTM_ASRC_CONN_OUT conn)                 { return GetACSrcConnection(conn).relays; }
    unsigned long long    GetACSrcConnectionRelaysAB(DCTM_ASRC_CONN_OUT conn, short chan)   { return GetACSrcConnection(conn).relays_ab[(chan-1)/2]; }
    unsigned short        GetACSrcFilterBits(DCTM_ASRC_NOTCH filter)                        { return GetACSrcFilter(filter).bits; }   
    double                GetACSrcFilterFrequency(DCTM_ASRC_NOTCH filter)                   { return GetACSrcFilter(filter).frequency; }
    const char*           GetACSrcFilterLabel(DCTM_ASRC_NOTCH filter)                       { return GetACSrcFilter(filter).label; }  
    unsigned short        GetACSrcRangeBits(DCTM_ASRC_RANGE range)                          { return GetACSrcRange(range).bits; } 
    const char*           GetACSrcRangeLabel(DCTM_ASRC_RANGE range)                         { return GetACSrcRange(range).label; }      
    double                GetACSrcRangeVoltage(DCTM_ASRC_RANGE range)                       { return GetACSrcRange(range).voltage; }    
    const char*           GetACSrcTriggerLabel(DCTM_ASRC_TRIGGER trigger)                   { return GetACTrigger(trigger); }
    // ac measure                                                                           
    DCTM_AMSR_CONN_DIRECT GetACMsrConfigConnectionDirect(DCTM_AMSR_CONFIG config)           { return GetACMsrConfig(config).conn_direct; }
    DCTM_AMSR_CONN_NULL   GetACMsrConfigConnectionNull(DCTM_AMSR_CONFIG config)             { return GetACMsrConfig(config).conn_null; }
    unsigned long long    GetACMsrConfigRelays(DCTM_AMSR_CONFIG config)                     { return GetACMsrConfig(config).relays; }
    DCTM_AMSR_CONN_DIRECT GetACMsrConnectionCalDirect(DCTM_AMSR_CONN conn)                  { return GetACMsrConnection(conn).conn_direct; }
    DCTM_AMSR_CONN_NULL   GetACMsrConnectionCalNull(DCTM_AMSR_CONN conn)                    { return GetACMsrConnection(conn).conn_null; }
    const char*           GetACMsrConnectionLabel(DCTM_AMSR_CONN conn)                      { return GetACMsrConnection(conn).label; }
    unsigned long long    GetACMsrConnectionRelaysDirect(DCTM_AMSR_CONN conn)               { return GetACMsrConnection(conn).relays_direct; }
    unsigned long long    GetACMsrConnectionRelaysNull(DCTM_AMSR_CONN conn)                 { return GetACMsrConnection(conn).relays_null; }
    unsigned long long    GetACMsrConnectionRelaysAB(DCTM_AMSR_CONN conn, short chan)       { return GetACMsrConnection(conn).relays_ab[(chan-1)/2]; }
    unsigned short        GetACMsrClockBits(DCTM_AMSR_CLOCK clock)                          { return GetACMsrClock(clock).bits; }   
    const char*           GetACMsrClockLabel(DCTM_AMSR_CLOCK clock)                         { return GetACMsrClock(clock).label; }  
    unsigned short        GetACMsrFilterBits(DCTM_AMSR_FILTER filter)                       { return GetACMsrFilter(filter).bits; }   
    double                GetACMsrFilterFrequency(DCTM_AMSR_FILTER filter)                  { return GetACMsrFilter(filter).frequency; }
    const char*           GetACMsrFilterLabel(DCTM_AMSR_FILTER filter)                      { return GetACMsrFilter(filter).label; }  
    const char*           GetACMsrModeLabel(DCTM_AMSR_MODE mode)                            { return GetACMsrMode(mode).label; }
    unsigned short        GetACMsrRangeBits(DCTM_AMSR_RANGE range)                          { return GetACMsrRange(range).bits; } 
    double                GetACMsrRangeGain(DCTM_AMSR_RANGE range)                          { return GetACMsrRange(range).gain; }  
    const char*           GetACMsrRangeLabelDirect(DCTM_AMSR_RANGE range)                   { return GetACMsrRange(range).label_direct; }      
    const char*           GetACMsrRangeLabelNull(DCTM_AMSR_RANGE range)                     { return GetACMsrRange(range).label_null; }      
    double                GetACMsrRangeVoltage(DCTM_AMSR_RANGE range)                       { return GetACMsrRange(range).voltage; }    
    const char*           GetACMsrTriggerLabel(DCTM_AMSR_TRIGGER trigger)                   { return GetACTrigger(trigger); }


  private:

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // MEMORY
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    struct DCTM_MEMORY_INFO
    {
      unsigned int   size;       // memory size in 16 bit words
      unsigned short  offset;     // register address offset
    };                            

    DCTM_MEMORY_INFO GetMemory(DCTM_STAGE stage)
    {
      // same order as DCTM_STAGE in GDctm.h
      DCTM_MEMORY_INFO info[DCTM_STAGE_NUM] =
      {
        {  67108864,  0x000 },
        {  67108864,  0x100 },
      };

      return info[stage];
    }


    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // DC MEASURE CONFIGURATIONS
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    struct DCTM_DMSR_CONFIG_INFO
    {
      unsigned long long relays;  // relays to establish config
      DCTM_DMSR_MODE mode;        // mode (direct or null)
    };

    DCTM_DMSR_CONFIG_INFO GetDCMsrConfig(DCTM_DMSR_CONFIG config)
    {
      // same order as DCTM_DMSR_CONFIG in GDctm.h
      DCTM_DMSR_CONFIG_INFO info[DCTM_DMSR_CONFIG_NUM] = 
      {
        { DCTM_DC_CONN_CONFIG_MSR_OFFSET_NULL, DCTM_DMSR_MODE_DIRECT },
        { DCTM_DC_CONN_CONFIG_MSR_DUT_NULL,    DCTM_DMSR_MODE_NULL   },
        { DCTM_DC_CONN_CONFIG_MSR_DIFF_DUT,    DCTM_DMSR_MODE_DIRECT },
        { DCTM_DC_CONN_CONFIG_MSR_SE_POS_DUT,  DCTM_DMSR_MODE_DIRECT },
        { DCTM_DC_CONN_CONFIG_MSR_SE_NEG_DUT,  DCTM_DMSR_MODE_DIRECT },
      };

      return info[config];
    }


    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // AC SOURCE CONFIGURATIONS
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    struct DCTM_ASRC_CONFIG_INFO
    {
      unsigned long long relays;  // relays to establish config
      DCTM_ASRC_CAL_CONN conn;    // cal connection
    };

    DCTM_ASRC_CONFIG_INFO GetACSrcConfig(DCTM_ASRC_CONFIG config)
    {
      // same order as DCTM_ASRC_CONFIG in GDctm.h
      DCTM_ASRC_CONFIG_INFO info[DCTM_ASRC_CONFIG_NUM] = 
      {
        { DCTM_AC_CONN_CONFIG_SRC_RESET,       DCTM_ASRC_CAL_CONN_DIFF        },
        { DCTM_AC_CONN_CONFIG_SRC_DIFF,        DCTM_ASRC_CAL_CONN_DIFF        },
        { DCTM_AC_CONN_CONFIG_SRC_PSEUDO_DIFF, DCTM_ASRC_CAL_CONN_PSEUDO_DIFF },
      };

      return info[config];
    }


    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // AC MEASURE CONFIGURATIONS
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    struct DCTM_AMSR_CONFIG_INFO
    {
      unsigned long long    relays;       // relays to establish config
      DCTM_AMSR_CONN_DIRECT conn_direct;  // cal direct connection
      DCTM_AMSR_CONN_NULL   conn_null;    // cal null connection
    };

    DCTM_AMSR_CONFIG_INFO GetACMsrConfig(DCTM_AMSR_CONFIG config)
    {
      // same order as DCTM_AMSR_CONFIG in GDctm.h
      DCTM_AMSR_CONFIG_INFO info[DCTM_AMSR_CONFIG_NUM] = 
      {
        /* DCTM_AMSR_CONFIG_RESET        */ { DCTM_AC_CONN_CONFIG_MSR_RESET,        DCTM_AMSR_CONN_DIRECT_DIFF,         DCTM_AMSR_CONN_NULL_DIFF    },
        /* DCTM_AMSR_CONFIG_DIFF         */ { DCTM_AC_CONN_CONFIG_MSR_DIFF,         DCTM_AMSR_CONN_DIRECT_DIFF,         DCTM_AMSR_CONN_NULL_DIFF    },
        /* DCTM_AMSR_CONFIG_PSEUDO_DIFF  */ { DCTM_AC_CONN_CONFIG_MSR_PSEUDO_DIFF,  DCTM_AMSR_CONN_DIRECT_PSEUDO_DIFF,  DCTM_AMSR_CONN_NULL_DIFF    },
        /* DCTM_AMSR_CONFIG_SE_POS_LOCAL */ { DCTM_AC_CONN_CONFIG_MSR_SE_POS_LOCAL, DCTM_AMSR_CONN_DIRECT_SE_POS,       DCTM_AMSR_CONN_NULL_DIFF    },
        /* DCTM_AMSR_CONFIG_SE_NEG_LOCAL */ { DCTM_AC_CONN_CONFIG_MSR_SE_NEG_LOCAL, DCTM_AMSR_CONN_DIRECT_SE_NEG,       DCTM_AMSR_CONN_NULL_DIFF    },
        /* DCTM_AMSR_CONFIG_DIFF_NULL    */ { DCTM_AC_CONN_CONFIG_MSR_DIFF_NULL,    DCTM_AMSR_CONN_DIRECT_DIFF,         DCTM_AMSR_CONN_NULL_DIFF    },
        /* DCTM_AMSR_CONFIG_SE_POS_NULL  */ { DCTM_AC_CONN_CONFIG_MSR_SE_POS_NULL,  DCTM_AMSR_CONN_DIRECT_DIFF,         DCTM_AMSR_CONN_NULL_SE_POS  },
        /* DCTM_AMSR_CONFIG_SE_NEG_NULL  */ { DCTM_AC_CONN_CONFIG_MSR_SE_NEG_NULL,  DCTM_AMSR_CONN_DIRECT_DIFF,         DCTM_AMSR_CONN_NULL_SE_NEG  },
      };

      return info[config];
    }


    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // DC SOURCE CONNECTIONS
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    struct DCTM_DSRC_CONN_INFO
    {
      const char*         label;        // connection label
      unsigned long long  relays;       // relays to establish connection
      unsigned long long  relays_ab[2]; // analog bus relays to establish connection
      DCTM_DSRC_DIFF_MODE diff_mode;    // differential mode
    };

    DCTM_DSRC_CONN_INFO GetDCSrcConnection(DCTM_DSRC_CONN conn)
    {
      DCTM_DSRC_CONN_INFO info[DCTM_DSRC_CONN_NUM] =
      {
        /* DCTM_DSRC_CONN_NONE             */ { "DISCONNECTED",     DCTM_DC_CONN_SRC_NONE,       { 0LL,                    0LL                    }, DCTM_DSRC_DIFF_MODE_FULL   },
        /* DCTM_DSRC_CONN_DUT_DIFF         */ { "DUT DIFF",         DCTM_DC_CONN_SRC_DUT_DIFF,   { 0LL,                    0LL                    }, DCTM_DSRC_DIFF_MODE_FULL   },
        /* DCTM_DSRC_CONN_DUT_PSEUDO_DIFF  */ { "DUT PSEUDO DIFF",  DCTM_DC_CONN_SRC_DUT_DIFF,   { 0LL,                    0LL                    }, DCTM_DSRC_DIFF_MODE_PSEUDO },
        /* DCTM_DSRC_CONN_DUT_SE_POS       */ { "DUT SE+",          DCTM_DC_CONN_SRC_DUT_SE_POS, { 0LL,                    0LL                    }, DCTM_DSRC_DIFF_MODE_FULL   },
        /* DCTM_DSRC_CONN_DUT_SE_NEG       */ { "DUT SE-",          DCTM_DC_CONN_SRC_DUT_SE_NEG, { 0LL,                    0LL                    }, DCTM_DSRC_DIFF_MODE_FULL   },
        /* DCTM_DSRC_CONN_AB_DIFF          */ { "AB DIFF",          DCTM_DC_CONN_SRC_AB_DIFF,    { DCTM_DC_CONN_AB12,      DCTM_DC_CONN_AB34      }, DCTM_DSRC_DIFF_MODE_FULL   },
        /* DCTM_DSRC_CONN_AB_PSEUDO_DIFF   */ { "AB PSEUDO DIFF",   DCTM_DC_CONN_SRC_AB_DIFF,    { DCTM_DC_CONN_AB12,      DCTM_DC_CONN_AB34      }, DCTM_DSRC_DIFF_MODE_PSEUDO },
        /* DCTM_DSRC_CONN_AB_SE_POS        */ { "AB SE+",           DCTM_DC_CONN_SRC_AB_SE_POS,  { DCTM_DC_CONN_AB1,       DCTM_DC_CONN_AB3       }, DCTM_DSRC_DIFF_MODE_FULL   },
        /* DCTM_DSRC_CONN_AB_SE_POS_SHORT  */ { "AB SE+ SHORTED",   DCTM_DC_CONN_SRC_AB_SE_POS,  { DCTM_DC_CONN_AB1,       DCTM_DC_CONN_AB3       }, DCTM_DSRC_DIFF_MODE_FULL   },
        /* DCTM_DSRC_CONN_AB_SE_NEG        */ { "AB SE-",           DCTM_DC_CONN_SRC_AB_SE_NEG,  { DCTM_DC_CONN_AB2,       DCTM_DC_CONN_AB4       }, DCTM_DSRC_DIFF_MODE_FULL   },
        /* DCTM_DSRC_CONN_AB_SE_NEG_SHORT  */ { "AB SE- SHORTED",   DCTM_DC_CONN_SRC_AB_SE_NEG,  { DCTM_DC_CONN_AB2,       DCTM_DC_CONN_AB4       }, DCTM_DSRC_DIFF_MODE_FULL   },
        /* DCTM_DSRC_CONN_LOOP_DIFF        */ { "LOOP DIFF",        DCTM_DC_CONN_SRC_AB_DIFF,    { DCTM_DC_CONN_AB12_LOOP, DCTM_DC_CONN_AB34_LOOP }, DCTM_DSRC_DIFF_MODE_FULL   },
        /* DCTM_DSRC_CONN_LOOP_PSEUDO_DIFF */ { "LOOP PSEUDO DIFF", DCTM_DC_CONN_SRC_AB_DIFF,    { DCTM_DC_CONN_AB12_LOOP, DCTM_DC_CONN_AB34_LOOP }, DCTM_DSRC_DIFF_MODE_PSEUDO },
        /* DCTM_DSRC_CONN_LOOP_SE_POS      */ { "LOOP SE+",         DCTM_DC_CONN_SRC_AB_SE_POS,  { DCTM_DC_CONN_AB1_LOOP,  DCTM_DC_CONN_AB3_LOOP  }, DCTM_DSRC_DIFF_MODE_FULL   },
        /* DCTM_DSRC_CONN_LOOP_SE_NEG      */ { "LOOP SE-",         DCTM_DC_CONN_SRC_AB_SE_NEG,  { DCTM_DC_CONN_AB2_LOOP,  DCTM_DC_CONN_AB4_LOOP  }, DCTM_DSRC_DIFF_MODE_FULL   },
      };

      return info[conn];
    }


    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // DC MEASURE CONNECTIONS
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    struct DCTM_DMSR_CONN_INFO
    {
      const char*         label;          // connection label
      unsigned long long  relays_direct;  // relays to establish direct connection
      unsigned long long  relays_null;    // relays to establish null connection
      unsigned long long  relays_ab[2];   // relays to establish analog bus connection
      DCTM_DMSR_CONFIG    config;         // configuration
      DCTM_DSRC_DIFF_MODE diff_mode;      // source differential mode
    };

    DCTM_DMSR_CONN_INFO GetDCMsrConnection(DCTM_DMSR_CONN conn)
    {
      DCTM_DMSR_CONN_INFO info[DCTM_DMSR_CONN_NUM] =
      {
        /* DCTM_DMSR_CONN_NONE             */ { "DISCONNECTED",     DCTM_DC_CONN_MSR_NONE,       DCTM_DC_CONN_MSR_NONE_NULL,            { 0LL,                     0LL                     }, DCTM_DMSR_CONFIG_OFFSET_NULL, DCTM_DSRC_DIFF_MODE_FULL },
        /* DCTM_DMSR_CONN_DUT_DIFF         */ { "DUT DIFF",         DCTM_DC_CONN_MSR_DUT_DIFF,   DCTM_DC_CONN_MSR_DUT_NULL_DIFF,        { 0LL,                     0LL                     }, DCTM_DMSR_CONFIG_DIFF_DUT   , DCTM_DSRC_DIFF_MODE_FULL },
        /* DCTM_DMSR_CONN_DUT_PSEUDO_DIFF  */ { "DUT PSEUDO DIFF",  DCTM_DC_CONN_MSR_DUT_DIFF,   DCTM_DC_CONN_MSR_DUT_NULL_PSEUDO_DIFF, { 0LL,                     0LL                     }, DCTM_DMSR_CONFIG_DIFF_DUT   , DCTM_DSRC_DIFF_MODE_PSEUDO },
        /* DCTM_DMSR_CONN_DUT_SE_POS       */ { "DUT SE+",          DCTM_DC_CONN_MSR_DUT_SE_POS, DCTM_DC_CONN_MSR_DUT_NULL_SE_POS,      { 0LL,                     0LL                     }, DCTM_DMSR_CONFIG_SE_POS_DUT , DCTM_DSRC_DIFF_MODE_FULL },
        /* DCTM_DMSR_CONN_DUT_SE_NEG       */ { "DUT SE-",          DCTM_DC_CONN_MSR_DUT_SE_NEG, DCTM_DC_CONN_MSR_DUT_NULL_SE_NEG,      { 0LL,                     0LL                     }, DCTM_DMSR_CONFIG_SE_NEG_DUT , DCTM_DSRC_DIFF_MODE_FULL },
        /* DCTM_DMSR_CONN_AB_DIFF          */ { "AB DIFF",          DCTM_DC_CONN_MSR_AB_DIFF,    DCTM_DC_CONN_MSR_AB_NULL_DIFF,         { DCTM_DC_CONN_AB12,       DCTM_DC_CONN_AB34       }, DCTM_DMSR_CONFIG_DIFF_DUT   , DCTM_DSRC_DIFF_MODE_FULL },
        /* DCTM_DMSR_CONN_AB_PSEUDO_DIFF   */ { "AB PSEUDO DIFF",   DCTM_DC_CONN_MSR_AB_DIFF,    DCTM_DC_CONN_MSR_AB_NULL_PSEUDO_DIFF,  { DCTM_DC_CONN_AB12,       DCTM_DC_CONN_AB34       }, DCTM_DMSR_CONFIG_DIFF_DUT   , DCTM_DSRC_DIFF_MODE_PSEUDO },
        /* DCTM_DMSR_CONN_AB_SE_POS        */ { "AB SE+",           DCTM_DC_CONN_MSR_AB_SE_POS,  DCTM_DC_CONN_MSR_AB_NULL_SE_POS,       { DCTM_DC_CONN_AB2,        DCTM_DC_CONN_AB4        }, DCTM_DMSR_CONFIG_SE_POS_DUT , DCTM_DSRC_DIFF_MODE_FULL },
        /* DCTM_DMSR_CONN_AB_SE_POS_SHORT  */ { "AB SE+ SHORTED",   DCTM_DC_CONN_MSR_AB_SE_POS,  DCTM_DC_CONN_MSR_AB_NULL_SE_POS,       { DCTM_DC_CONN_AB12_SHORT, DCTM_DC_CONN_AB34_SHORT }, DCTM_DMSR_CONFIG_SE_POS_DUT , DCTM_DSRC_DIFF_MODE_FULL },
        /* DCTM_DMSR_CONN_AB_SE_NEG        */ { "AB SE-",           DCTM_DC_CONN_MSR_AB_SE_NEG,  DCTM_DC_CONN_MSR_AB_NULL_SE_NEG,       { DCTM_DC_CONN_AB1,        DCTM_DC_CONN_AB3        }, DCTM_DMSR_CONFIG_SE_NEG_DUT , DCTM_DSRC_DIFF_MODE_FULL },
        /* DCTM_DMSR_CONN_AB_SE_NEG_SHORT  */ { "AB SE- SHORTED",   DCTM_DC_CONN_MSR_AB_SE_NEG,  DCTM_DC_CONN_MSR_AB_NULL_SE_NEG,       { DCTM_DC_CONN_AB12_SHORT, DCTM_DC_CONN_AB34_SHORT }, DCTM_DMSR_CONFIG_SE_NEG_DUT , DCTM_DSRC_DIFF_MODE_FULL },
        /* DCTM_DMSR_CONN_LOOP_DIFF        */ { "LOOP DIFF",        DCTM_DC_CONN_MSR_AB_DIFF,    DCTM_DC_CONN_MSR_AB_NULL_DIFF,         { DCTM_DC_CONN_AB12_LOOP,  DCTM_DC_CONN_AB34_LOOP  }, DCTM_DMSR_CONFIG_DIFF_DUT   , DCTM_DSRC_DIFF_MODE_FULL },
        /* DCTM_DMSR_CONN_LOOP_PSEUDO_DIFF */ { "LOOP PSEUDO_DIFF", DCTM_DC_CONN_MSR_AB_DIFF,    DCTM_DC_CONN_MSR_AB_NULL_PSEUDO_DIFF,  { DCTM_DC_CONN_AB12_LOOP,  DCTM_DC_CONN_AB34_LOOP  }, DCTM_DMSR_CONFIG_DIFF_DUT   , DCTM_DSRC_DIFF_MODE_PSEUDO },
        /* DCTM_DMSR_CONN_LOOP_SE_POS      */ { "LOOP SE+",         DCTM_DC_CONN_MSR_AB_SE_POS,  DCTM_DC_CONN_MSR_AB_NULL_SE_POS,       { DCTM_DC_CONN_AB1_LOOP,   DCTM_DC_CONN_AB3_LOOP   }, DCTM_DMSR_CONFIG_SE_POS_DUT , DCTM_DSRC_DIFF_MODE_FULL },
        /* DCTM_DMSR_CONN_LOOP_SE_NEG      */ { "LOOP SE-",         DCTM_DC_CONN_MSR_AB_SE_NEG,  DCTM_DC_CONN_MSR_AB_NULL_SE_NEG,       { DCTM_DC_CONN_AB2_LOOP,   DCTM_DC_CONN_AB4_LOOP   }, DCTM_DMSR_CONFIG_SE_NEG_DUT , DCTM_DSRC_DIFF_MODE_FULL },
      };

      return info[conn];
    }


    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // AC SOURCE CONNECTIONS
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    struct DCTM_ASRC_CONN_INFO
    {
      const char*         label;        // connection label
      unsigned long long  relays;       // relays to establish connection
      unsigned long long  relays_ab[2]; // analog bus relays to establish connection
      DCTM_ASRC_CAL_CONN  cal_conn;     // cal connection
    };

    DCTM_ASRC_CONN_INFO GetACSrcConnection(DCTM_ASRC_CONN_OUT conn)
    {
      DCTM_ASRC_CONN_INFO info[DCTM_ASRC_CONN_OUT_NUM] =
      {
        /* DCTM_ASRC_CONN_NONE                  */ { "DISCONNECTED",       DCTM_AC_CONN_SRC_NONE,            { 0LL,                     0LL                     }, DCTM_ASRC_CAL_CONN_DIFF        },
        /* DCTM_ASRC_CONN_DUT_DIFF              */ { "DUT DIFF",           DCTM_AC_CONN_SRC_DUT_DIFF,        { 0LL,                     0LL                     }, DCTM_ASRC_CAL_CONN_DIFF        },
        /* DCTM_ASRC_CONN_DUT_PSEUDO_DIFF       */ { "DUT PSEUDO DIFF",    DCTM_AC_CONN_SRC_DUT_PSEUDO_DIFF, { 0LL,                     0LL                     }, DCTM_ASRC_CAL_CONN_PSEUDO_DIFF },
        /* DCTM_ASRC_CONN_DUT_SE_POS            */ { "DUT SE+",            DCTM_AC_CONN_SRC_DUT_SE_POS,      { 0LL,                     0LL                     }, DCTM_ASRC_CAL_CONN_PSEUDO_DIFF },
        /* DCTM_ASRC_CONN_ABUS_DIFF             */ { "AB DIFF",            DCTM_AC_CONN_SRC_AB_DIFF,         { DCTM_AC_CONN_AB12,       DCTM_AC_CONN_AB34       }, DCTM_ASRC_CAL_CONN_DIFF        },
        /* DCTM_ASRC_CONN_ABUS_PSEUDO_DIFF      */ { "AB PSEUDO DIFF",     DCTM_AC_CONN_SRC_AB_PSEUDO_DIFF,  { DCTM_AC_CONN_AB12,       DCTM_AC_CONN_AB34       }, DCTM_ASRC_CAL_CONN_PSEUDO_DIFF },
        /* DCTM_ASRC_CONN_ABUS_SE_POS           */ { "AB SE+",             DCTM_AC_CONN_SRC_AB_SE_POS,       { DCTM_AC_CONN_AB1,        DCTM_AC_CONN_AB3        }, DCTM_ASRC_CAL_CONN_PSEUDO_DIFF },
        /* DCTM_ASRC_CONN_ABUS_SE_POS_SHORT     */ { "AB SE+ SHORTED",     DCTM_AC_CONN_SRC_AB_SE_POS,       { DCTM_AC_CONN_AB12_SHORT, DCTM_AC_CONN_AB34_SHORT }, DCTM_ASRC_CAL_CONN_PSEUDO_DIFF },
        /* DCTM_ASRC_CONN_ABUS_DIFF_LOOP        */ { "LOOP DIFF",          DCTM_AC_CONN_SRC_AB_DIFF,         { DCTM_AC_CONN_AB12_LOOP,  DCTM_AC_CONN_AB34_LOOP  }, DCTM_ASRC_CAL_CONN_DIFF        },
        /* DCTM_ASRC_CONN_ABUS_PSEUDO_DIFF_LOOP */ { "LOOP PSEUDO DIFF",   DCTM_AC_CONN_SRC_AB_PSEUDO_DIFF,  { DCTM_AC_CONN_AB12_LOOP,  DCTM_AC_CONN_AB34_LOOP  }, DCTM_ASRC_CAL_CONN_PSEUDO_DIFF },
        /* DCTM_ASRC_CONN_ABUS_SE_POS_LOOP      */ { "LOOP SE+",           DCTM_AC_CONN_SRC_AB_SE_POS,       { DCTM_AC_CONN_AB1_LOOP,   DCTM_AC_CONN_AB3_LOOP   }, DCTM_ASRC_CAL_CONN_PSEUDO_DIFF },
        /* DCTM_ASRC_CONN_DUT_ABUS_DIFF         */ { "DUT AB DIFF",        DCTM_AC_CONN_SRC_DUT_AB_DIFF,     { DCTM_AC_CONN_AB12,       DCTM_AC_CONN_AB34       }, DCTM_ASRC_CAL_CONN_DIFF        },
        /* DCTM_ASRC_CONN_DUT_ABUS_SE_POS       */ { "DUT AB SE+",         DCTM_AC_CONN_SRC_DUT_AB_SE_POS,   { DCTM_AC_CONN_AB1,        DCTM_AC_CONN_AB3        }, DCTM_ASRC_CAL_CONN_PSEUDO_DIFF },
        /* DCTM_ASRC_CONN_DUT_ABUS_SE_POS_SHORT */ { "DUT AB SE+ SHORTED", DCTM_AC_CONN_SRC_DUT_AB_SE_POS,   { DCTM_AC_CONN_AB12_SHORT, DCTM_AC_CONN_AB34_SHORT }, DCTM_ASRC_CAL_CONN_PSEUDO_DIFF },
        /* DCTM_ASRC_CONN_DUT_ABUS_SE_NEG       */ { "DUT AB SE-",         DCTM_AC_CONN_SRC_DUT_AB_SE_NEG,   { DCTM_AC_CONN_AB1,        DCTM_AC_CONN_AB3        }, DCTM_ASRC_CAL_CONN_PSEUDO_DIFF },
        /* DCTM_ASRC_CONN_DUT_ABUS_SE_NEG_SHORT */ { "DUT AB SE- SHORTED", DCTM_AC_CONN_SRC_DUT_AB_SE_NEG,   { DCTM_AC_CONN_AB12_SHORT, DCTM_AC_CONN_AB34_SHORT }, DCTM_ASRC_CAL_CONN_PSEUDO_DIFF },
      };

      return info[conn];
    }

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // AC MEASURE CONNECTIONS
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    struct DCTM_AMSR_CONN_INFO
    {
      const char*           label;          // connection label
      unsigned long long    relays_direct;  // relays to establish connection in direct mode
      unsigned long long    relays_null;    // relays to establish connection in null mode
      unsigned long long    relays_ab[2];   // analog bus relays to establish connection
      DCTM_AMSR_CONN_DIRECT conn_direct;    // cal direct connection
      DCTM_AMSR_CONN_NULL   conn_null;      // cal null connection
    };

    DCTM_AMSR_CONN_INFO GetACMsrConnection(DCTM_AMSR_CONN conn)
    {
      DCTM_AMSR_CONN_INFO info[DCTM_AMSR_CONN_NUM] =
      {
        /* DCTM_AMSR_CONN_NONE                  */ { "DISCONNECTED",        DCTM_AC_CONN_MSR_NONE,           DCTM_AC_CONN_MSR_NONE_NULL,            { 0LL,                     0LL                     }, DCTM_AMSR_CONN_DIRECT_DIFF,   DCTM_AMSR_CONN_NULL_DIFF   },
        /* DCTM_AMSR_CONN_DUT_DIFF              */ { "DUT DIFF",            DCTM_AC_CONN_MSR_DUT_DIFF,       DCTM_AC_CONN_MSR_DUT_NULL_DIFF,        { 0LL,                     0LL                     }, DCTM_AMSR_CONN_DIRECT_DIFF,   DCTM_AMSR_CONN_NULL_DIFF   },
        /* DCTM_AMSR_CONN_DUT_PSEUDO_DIFF       */ { "DUT PSEUDO DIFF",     DCTM_AC_CONN_MSR_DUT_DIFF,       DCTM_AC_CONN_MSR_DUT_NULL_PSEUDO_DIFF, { 0LL,                     0LL                     }, DCTM_AMSR_CONN_DIRECT_DIFF,   DCTM_AMSR_CONN_NULL_DIFF   },
        /* DCTM_AMSR_CONN_DUT_SE_POS            */ { "DUT SE+",             DCTM_AC_CONN_MSR_DUT_SE_POS,     DCTM_AC_CONN_MSR_DUT_NULL_SE_POS,      { 0LL,                     0LL                     }, DCTM_AMSR_CONN_DIRECT_SE_POS, DCTM_AMSR_CONN_NULL_SE_POS },
        /* DCTM_AMSR_CONN_ABUS_DIFF             */ { "AB DIFF",             DCTM_AC_CONN_MSR_AB_DIFF,        DCTM_AC_CONN_MSR_AB_NULL_DIFF,         { DCTM_AC_CONN_AB12,       DCTM_AC_CONN_AB34       }, DCTM_AMSR_CONN_DIRECT_DIFF,   DCTM_AMSR_CONN_NULL_DIFF   },
        /* DCTM_AMSR_CONN_ABUS_PSEUDO_DIFF      */ { "AB PSEUDO DIFF",      DCTM_AC_CONN_MSR_AB_DIFF,        DCTM_AC_CONN_MSR_AB_NULL_PSEUDO_DIFF,  { DCTM_AC_CONN_AB12,       DCTM_AC_CONN_AB34       }, DCTM_AMSR_CONN_DIRECT_DIFF,   DCTM_AMSR_CONN_NULL_DIFF   },
        /* DCTM_AMSR_CONN_ABUS_SE_POS           */ { "AB SE+",              DCTM_AC_CONN_MSR_AB_SE_POS,      DCTM_AC_CONN_MSR_AB_NULL_SE_POS,       { DCTM_AC_CONN_AB1,        DCTM_AC_CONN_AB3        }, DCTM_AMSR_CONN_DIRECT_SE_POS, DCTM_AMSR_CONN_NULL_SE_POS },
        /* DCTM_AMSR_CONN_ABUS_SE_POS_SHORT     */ { "AB SE+ SHORTED",      DCTM_AC_CONN_MSR_AB_SE_POS,      DCTM_AC_CONN_MSR_AB_NULL_SE_POS,       { DCTM_AC_CONN_AB12_SHORT, DCTM_AC_CONN_AB34_SHORT }, DCTM_AMSR_CONN_DIRECT_SE_POS, DCTM_AMSR_CONN_NULL_SE_POS },
        /* DCTM_AMSR_CONN_ABUS_DIFF_LOOP        */ { "LOOP DIFF",           DCTM_AC_CONN_MSR_AB_DIFF,        DCTM_AC_CONN_MSR_AB_NULL_DIFF,         { DCTM_AC_CONN_AB12_LOOP,  DCTM_AC_CONN_AB34_LOOP  }, DCTM_AMSR_CONN_DIRECT_DIFF,   DCTM_AMSR_CONN_NULL_DIFF   },
        /* DCTM_AMSR_CONN_ABUS_PSEUDO_DIFF_LOOP */ { "LOOP PSEUDO DIFF",    DCTM_AC_CONN_MSR_AB_DIFF,        DCTM_AC_CONN_MSR_AB_NULL_PSEUDO_DIFF,  { DCTM_AC_CONN_AB12_LOOP,  DCTM_AC_CONN_AB34_LOOP  }, DCTM_AMSR_CONN_DIRECT_DIFF,   DCTM_AMSR_CONN_NULL_DIFF   },
        /* DCTM_AMSR_CONN_ABUS_SE_POS_LOOP      */ { "LOOP SE+",            DCTM_AC_CONN_MSR_AB_SE_POS,      DCTM_AC_CONN_MSR_AB_NULL_SE_POS,       { DCTM_AC_CONN_AB1_LOOP,   DCTM_AC_CONN_AB3_LOOP   }, DCTM_AMSR_CONN_DIRECT_SE_POS, DCTM_AMSR_CONN_NULL_SE_POS },
        /* DCTM_AMSR_CONN_DUT_ABUS_DIFF         */ { "DUT AB DIFF",         DCTM_AC_CONN_MSR_DUT_AB_DIFF,    DCTM_AC_CONN_MSR_DUT_AB_DIFF,          { DCTM_AC_CONN_AB12,       DCTM_AC_CONN_AB34       }, DCTM_AMSR_CONN_DIRECT_DIFF,   DCTM_AMSR_CONN_NULL_DIFF   },
        /* DCTM_AMSR_CONN_DUT_ABUS_SE_POS       */ { "DUT AB SE+",          DCTM_AC_CONN_MSR_DUT_AB_SE_POS,  DCTM_AC_CONN_MSR_DUT_AB_SE_POS,        { DCTM_AC_CONN_AB1,        DCTM_AC_CONN_AB3        }, DCTM_AMSR_CONN_DIRECT_SE_POS, DCTM_AMSR_CONN_NULL_SE_POS },
        /* DCTM_AMSR_CONN_DUT_ABUS_SE_POS_SHORT */ { "DUT AB SE+ SHORTED",  DCTM_AC_CONN_MSR_DUT_AB_SE_POS,  DCTM_AC_CONN_MSR_DUT_AB_SE_POS,        { DCTM_AC_CONN_AB12_SHORT, DCTM_AC_CONN_AB34_SHORT }, DCTM_AMSR_CONN_DIRECT_SE_POS, DCTM_AMSR_CONN_NULL_SE_POS },
        /* DCTM_AMSR_CONN_DUT_ABUS_SE_NEG       */ { "DUT AB SE-",          DCTM_AC_CONN_MSR_DUT_AB_SE_NEG,  DCTM_AC_CONN_MSR_DUT_AB_SE_NEG,        { DCTM_AC_CONN_AB1,        DCTM_AC_CONN_AB3        }, DCTM_AMSR_CONN_DIRECT_SE_POS, DCTM_AMSR_CONN_NULL_SE_POS },
        /* DCTM_AMSR_CONN_DUT_ABUS_SE_NEG_SHORT */ { "DUT AB SE- SHORTED",  DCTM_AC_CONN_MSR_DUT_AB_SE_NEG,  DCTM_AC_CONN_MSR_DUT_AB_SE_NEG,        { DCTM_AC_CONN_AB12_SHORT, DCTM_AC_CONN_AB34_SHORT }, DCTM_AMSR_CONN_DIRECT_SE_POS, DCTM_AMSR_CONN_NULL_SE_POS },
      };

      return info[conn];
    }


    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // DC SOURCE DIFF MODES
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // DC measure modes
    const char* GetDCSrcDiffMode(DCTM_DSRC_DIFF_MODE mode)
    {
      // dc source diff modes
      // same order as DCTM_DSRC_DIFF_MODE in GDctm.h
      const char* info[DCTM_DSRC_DIFF_MODE_NUM] = 
      {
        "PSEUDO",
        "FULL"
      };

      return info[mode];
    }


    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // DC MEASURE MODES
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    struct DCTM_MODE_INFO
    {
      const char*        label;   // mode label        
    };

    // DC measure modes
    DCTM_MODE_INFO GetDCMsrMode(DCTM_DMSR_MODE mode)
    {
      // ac measure modes
      // same order as DCTM_DMSR_MODE in GDctm.h
      DCTM_MODE_INFO info[DCTM_DMSR_MODE_NUM] = 
      {
        { "DIRECT" },
        { "NULL"   },
      };

      return info[mode];
    }


    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // AC MEASURE MODES
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // AC measure modes
    DCTM_MODE_INFO GetACMsrMode(DCTM_AMSR_MODE mode)
    {
      // ac measure modes
      // same order as DCTM_AMSR_MODE in GDctm.h
      DCTM_MODE_INFO info[DCTM_AMSR_MODE_NUM] = 
      {
        { "DIRECT" },
        { "NULL"   },
      };

      return info[mode];
    }


    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // DC RELAYS
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    struct DCTM_RELAY_INFO        
    {                             
      const char*     label;      // name to be used by GDT
      unsigned short  channels;   // applicable channels
      bool            mute;       // applicable channels
      unsigned short  address;    // write register address
      unsigned short  bits_close; // bits to close relay
      unsigned short  bits_open;  // bits to open relay
    };                            
                                  
    DCTM_RELAY_INFO GetDCRelay(DCTM_DC_RELAY relay)
    {
      // same order as DCTM_DC_RELAY in GDctm.h
      DCTM_RELAY_INFO info[DCTM_DC_RELAY_NUM] =
      {
        // channel based relays                                                                         
        { "BMH_DMHD",   0xF, false, 0x065, CLEAR(2),  SET(2)    }, //  1 C3_CHX_DMTR_O_BMH_DMHD_N
        { "BML_DMLD",   0xF, false, 0x065, CLEAR(0),  SET(0)    }, //  2 C3_CHX_DMTR_O_BML_DMLD_N
        { "DSHS_BHS",   0xF, false, 0x064, CLEAR(6),  SET(6)    }, //  3 C3_CHX_DSRC_O_DSHS_BHS_N
        { "DSHF_BHF",   0xF, false, 0x064, SET(2),    CLEAR(2)  }, //  4 C3_CHX_DSRC_R_DSHF_BHF
        { "DSLF_BLF",   0xF, false, 0x064, SET(0),    CLEAR(0)  }, //  5 C3_CHX_DSRC_R_DSLF_BLF
        { "DSLS_BLS",   0xF, false, 0x064, CLEAR(4),  SET(4)    }, //  6 C3_CHX_DSRC_O_DSLS_BLS_N
        { "DSDZ_BDZ",   0xF, false, 0x065, CLEAR(8),  SET(8)    }, //  7 C3_CHX_DSRC_O_DSDZ_BDZ_N
        { "AB_BML",     0xF, false, 0x065, SET(4),    CLEAR(4)  }, //  8 C3_CHX_DMTR_R_AB12_BML / C3_CHX_DMTR_R_AB34_BML
        { "AB_BHF",     0xF, false, 0x064, SET(10),   CLEAR(10) }, //  9 C3_CHX_DSRC_R_AB12_BHF / C3_CHX_DSRC_R_AB34_BHF
        { "AB_BMH",     0xF, false, 0x065, SET(6),    CLEAR(6)  }, // 10 C3_CHX_DMTR_R_AB12_BMH / C3_CHX_DMTR_R_AB34_BMH
        { "AB_BLF",     0xF, false, 0x064, SET(8),    CLEAR(8)  }, // 11 C3_CHX_DSRC_R_AB12_BLF / C3_CHX_DSRC_R_AB34_BLF
        { "DMHD_DMHP",  0xF, false, 0x0CA, CLEAR(14), SET(14)   }, // 12 C3_CHX_DMTR_O_DMHD_DMHP_N
        { "DMHP_DMLP",  0xF, false, 0x0C9, CLEAR(12), SET(12)   }, // 13 C3_CHX_DMTR_O_DMHP_DMLP_N
        { "DMLD_DMLP",  0xF, false, 0x0CA, CLEAR(12), SET(12)   }, // 14 C3_CHX_DMTR_O_DMLD_DMLP_N
        { "DMHD_DMLD",  0xF, false, 0x0C9, CLEAR(10), SET(10)   }, // 15 C3_CHX_DMTR_O_DMHD_DMLD_N
        { "DMLP_DSDZ",  0xF, false, 0x0C9, CLEAR(14), SET(14)   }, // 16 C3_CHX_DMTR_O_DMLP_GND_N
        { "DSLS_DMLP",  0xF, false, 0x0CA, CLEAR(4),  SET(4)    }, // 17 C3_CHX_DMTR_O_DSLS_DMLP_N
        { "DSHS_DMHP",  0xF, false, 0x0CA, CLEAR(6),  SET(6)    }, // 18 C3_CHX_DMTR_O_DSHS_DMHP_N
        { "DSHS_DMLD",  0xF, false, 0x0CA, CLEAR(0),  SET(0)    }, // 19 C3_CHX_DMTR_O_DSHS_DMLD_N
        { "DSLS_DMHD",  0xF, false, 0x0CA, CLEAR(2),  SET(2)    }, // 20 C3_CHX_DMTR_O_DSLS_DMHD_N
        { "DSCM_DMHD",  0xF, false, 0x0CA, CLEAR(10), SET(10)   }, // 21 C3_CHX_DMTR_O_DSCM_DMHD_N
        { "DSCM_DMLD",  0xF, false, 0x0CA, CLEAR(8),  SET(8)    }, // 22 C3_CHX_DMTR_O_DSCM_DMLD_N
        { "DSHF_DSHS",  0xF, false, 0x0C7, CLEAR(4),  SET(4)    }, // 23 C3_CHX_DSRC_O_DSHF_DSHS_N
        { "DSLF_DSLS",  0xF, false, 0x0C7, CLEAR(2),  SET(2)    }, // 24 C3_CHX_DSRC_O_DSLF_DSLS_N
        { "DSDZ_GND",   0xF, false, 0x0C7, CLEAR(0),  SET(0)    }, // 25 C3_CHX_DSRC_O_DSDZ_AGND_N
        { "DSHS_DMHD",  0xF, false, 0x06B, CLEAR(14), SET(14)   }, // 26 C3_GLB_O_DSHS2_DMHD1_N / C3_GLB_O_DSHS4_DMHD3_N
        { "DSLS_DMLD",  0xF, false, 0x06B, CLEAR(12), SET(12)   }, // 27 C3_GLB_O_DSLS2_DMLD1_N / C3_GLB_O_DSLS4_DMLD3_N
        { "HPMH_DSHS",  0xF, false, 0x06B, CLEAR(2),  SET(2)    }, // 28 C3_CHX_DMTR_O_HPMH_DSHS_N
        { "HPML_DSLS",  0xF, false, 0x06B, CLEAR(6),  SET(6)    }, // 29 C3_CHX_DMTR_O_HPML_DSLS_N
        { "HPMH_DMHD",  0xF, false, 0x06B, CLEAR(4),  SET(4)    }, // 30 C3_CHX_DMTR_O_HPMH_DMHD_N
        { "HPML_DMLD",  0xF, false, 0x06B, CLEAR(8),  SET(8)    }, // 31 C3_CHX_DMTR_O_HPML_DMLD_N
        { "HPMH_DSVM",  0xF, false, 0x06B, CLEAR(0),  SET(0)    }, // 32 C3_CHX_DMTR_O_HPMH_DSVM_N
        // board based relays                                                
        { "AB1_AB13",   0x3, false, 0x066, SET(0),    CLEAR(0)  }, // 33 C3_GLB_BKPL_R_AB1
        { "AB2_AB24",   0x3, false, 0x066, SET(2),    CLEAR(2)  }, // 34 C3_GLB_BKPL_R_AB2
        { "AB1_AB13",   0xC, false, 0x066, SET(4),    CLEAR(4)  }, // 35 C3_GLB_BKPL_R_AB3
        { "AB2_AB24",   0xC, false, 0x066, SET(6),    CLEAR(6)  }, // 36 C3_GLB_BKPL_R_AB4
        { "AB1_AB2",    0x3, false, 0x067, SET(4),    CLEAR(4)  }, // 37 C3_GLB_AB1_AB2
        { "AB1_AB2",    0xC, false, 0x067, SET(6),    CLEAR(6)  }, // 38 C3_GLB_AB3_AB4
        { "34401_HPMH", 0xF, false, 0x066, SET(10),   CLEAR(10) }, // 39 C3_GLB_BKPL_R_CAL_34401_FH_HPMH
        { "34401_HPML", 0xF, false, 0x066, SET(8),    CLEAR(8)  }, // 40 C3_GLB_BKPL_R_CAL_34401_FL_HPML
        { "3458A_HPMH", 0xF, false, 0x06C, CLEAR(4),  SET(4)    }, // 41 C3_GLB_CABL_O_CAL_3458A_FH_HPMH_N
        { "3458A_HPML", 0xF, false, 0x06C, CLEAR(2),  SET(2)    }, // 42 C3_GLB_CABL_O_CAL_3458A_FL_HPML_N
        { "HPML_GND",   0xF, false, 0x06C, CLEAR(0),  SET(0)    }, // 43 C3_GLB_CABL_O_HPML_GND_N
        { "AB1_HPMH",   0xF, false, 0x066, SET(12),   CLEAR(12) }, // 44 C3_GLB_R_AB1_HPMH
        { "AB2_HPML",   0xF, false, 0x066, SET(14),   CLEAR(14) }, // 45 C3_GLB_R_AB2_HPML
        { "AB3_HPMH",   0xF, false, 0x067, SET(0),    CLEAR(0)  }, // 46 C3_GLB_R_AB3_HPMH
        { "AB4_HPML",   0xF, false, 0x067, SET(2),    CLEAR(2)  }, // 47 C3_GLB_R_AB4_HPML
        { "CAL_HPMH",   0xF, false, 0x06C, CLEAR(8),  SET(8)    }, // 48 C3_GLB_CAL_HPMH_N
        { "CAL_HPML",   0xF, false, 0x06C, CLEAR(6),  SET(6)    }, // 49 C3_GLB_CAL_HPML_N
      };
      
      return info[relay];
    }


    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // AC RELAYS
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    DCTM_RELAY_INFO GetACRelay(DCTM_AC_RELAY relay)
    {
      // same order as DCTM_AC_RELAY in GDctm.h
      DCTM_RELAY_INFO info[DCTM_AC_RELAY_NUM] =
      {
        // channel based relays                                                                         
        { "AMH_MH",     0xF, false,  0x06E,  SET(14),          CLEAR(14) },  //  1 BKP_AMH_x
        { "AML_ML",     0xF, false,  0x06E,  SET(12),          CLEAR(12) },  //  2 BKP_AML_x
        { "AHF_HF",     0xF, true,   0x06E,  SET(6),           CLEAR(6)  },  //  3 BKP_AFH_x
        { "ALF_LF",     0xF, true,   0x06E,  SET(4),           CLEAR(4)  },  //  4 BKP_AFL_x
        { "ADZ_DZ",     0xF, false,  0x065,  CLEAR(8),         SET(8)    },  //  5 C3_CHX_DSRC_O_DSDZ_BDZ_N
        { "AMH_DUT",    0xF, false,  0x1C9,  SET(2),           CLEAR(2)  },  //  6 CHX_AMTR_DUT_H
        { "AML_DUT",    0xF, false,  0x1C9,  SET(0),           CLEAR(0)  },  //  7 CHX_AMTR_DUT_L
        { "AHF_DUT",    0xF, true,   0x1C7,  SET(10),          CLEAR(10) },  //  8 CHX_ASRC_OUT_H
        { "ALF_DUT",    0xF, true,   0x1C7,  SET(8),           CLEAR(8)  },  //  9 CHX_ASRC_OUT_L
        { "ACM_LF",     0xF, true,   0x1C6,  SET(14),          CLEAR(14) },  // 10 CHX_ASRC_CMOUT
        { "ANH_HF",     0xF, true,   0x1C7,  SET(2),           CLEAR(2)  },  // 11 CHX_ASRC_MTR_H
        { "ANL_LF",     0xF, true,   0x1C7,  SET(0),           CLEAR(0)  },  // 12 CHX_ASRC_MTR_L
        { "AMH_MX",     0xF, false,  0x1CA,  SET(10),          CLEAR(10) },  // 13 CHX_AMTR_HGND
        { "AML_MX",     0xF, false,  0x1CA,  SET(12),          CLEAR(12) },  // 14 CHX_AMTR_LGND
        { "AMH_AB",     0xF, false,  0x1C9,  SET(6),           CLEAR(6)  },  // 15 CHX_AMTR_ABUS_H
        { "AML_AB",     0xF, false,  0x1C9,  SET(4),           CLEAR(4)  },  // 16 CHX_AMTR_ABUS_L
        { "AHF_AB",     0xF, true,   0x1C7,  SET(6),           CLEAR(6)  },  // 17 CHX_ASRC_ABUS_H
        { "ALF_AB",     0xF, true,   0x1C7,  SET(4),           CLEAR(4)  },  // 18 CHX_ASRC_ABUS_L
        { "AMX_GND",    0xF, false,  0x1C7,  BIT(14),          BIT(14)   },  // 19 
        { "AMX_DZ",     0xF, false,  0x1C7,  BIT(14)|BIT(12),  BIT(14)   },  // 20 
        { "AMX_CM",     0xF, false,  0x1C7,  BIT(14)|BIT(13),  BIT(14)   },  // 21 
        { "ADZ_GND",    0xF, false,  0x0C7,  CLEAR(0),         SET(0)    },  // 22 C3_CHX_DSRC_O_DSDZ_AGND_N
        { "AMH_DIRECT", 0xF, false,  0x1C9,  SET(10),          CLEAR(10) },  // 23 CHX_AMTR_DIRECTH
        { "AML_DIRECT", 0xF, false,  0x1C9,  SET(8),           CLEAR(8)  },  // 24 CHX_AMTR_DIRECTL
        { "AMH_BTSTRP", 0xF, false,  0x1C9,  SET(14),          CLEAR(14) },  // 25 CHX_AMTR_BTSTRPH
        { "AML_BTSTRP", 0xF, false,  0x1C9,  SET(12),          CLEAR(12) },  // 26 CHX_AMTR_BTSTRPL
        // board based relays                                               
        { "AAB1_DAB1",  0x3, false,  0x144,  SET(0),           CLEAR(0)  },  // 27 ABUS1
        { "AAB2_DAB2",  0x3, false,  0x144,  SET(2),           CLEAR(2)  },  // 28 ABUS2
        { "AAB1_DAB1",  0xC, false,  0x144,  SET(4),           CLEAR(4)  },  // 29 ABUS3
        { "AAB2_DAB2",  0xC, false,  0x144,  SET(6),           CLEAR(6)  },  // 30 ABUS4
        { "AAB1_AB2",   0x3, false,  0x144,  SET(8),           CLEAR(8)  },  // 31 ABUS1_ABUS2
        { "AAB1_AB2",   0xC, false,  0x144,  SET(10),          CLEAR(10) },  // 32 ABUS3_ABUS4
        { "DAB1_AB1",   0x3, false,  0x066,  SET(0),           CLEAR(0)  },  // 33 C3_GLB_BKPL_R_AB1
        { "DAB2_AB2",   0x3, false,  0x066,  SET(2),           CLEAR(2)  },  // 34 C3_GLB_BKPL_R_AB2
        { "DAB1_AB1",   0xC, false,  0x066,  SET(4),           CLEAR(4)  },  // 35 C3_GLB_BKPL_R_AB3
        { "DAB2_AB2",   0xC, false,  0x066,  SET(6),           CLEAR(6)  },  // 36 C3_GLB_BKPL_R_AB4
      };
      
      return info[relay];
    }


    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // DC SOURCE RANGES
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    struct DCTM_RANGE_INFO        
    {                             
      const char*     label;      // range name
      double          voltage;    // range in V
      unsigned short  bits;       // bits to set range
    };                            

    DCTM_RANGE_INFO GetDCSrcRange(DCTM_DSRC_RANGE range)
    {
      // same order as DCTM_DSRC_RANGE in GDctm.h
      DCTM_RANGE_INFO info[DCTM_DSRC_RANGE_NUM] = 
      {
        { "1.375V",  1.375, BIT(10)                   },
        { "2.75V",   2.750, BIT(10) |          BIT(8) },
        { "5.5V",    5.500, BIT(10) | BIT(9)          },
        { "11V",    11.000, BIT(10) | BIT(9) | BIT(8) },
      };

      return info[range];
    }


    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // DC MEASURE RANGES
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    DCTM_RANGE_INFO GetDCMsrRange(DCTM_DMSR_RANGE range)
    {
      // same order as DCTM_DMSR_RANGE in GDctm.h
      DCTM_RANGE_INFO info[DCTM_DMSR_RANGE_NUM] = 
      {                                               
        { "20mV",   0.02, BIT(6) | BIT(5) | BIT(4) | SET(2)   | CLEAR(0) }, //  -0.02048V   +0.02047984375V   0.15625uV
        { "100mV",  0.10, BIT(6) | BIT(5) |          SET(2)   | CLEAR(0) }, //  -0.1024V    +0.10239921875V   0.78125uV
        { "200mV",  0.20, BIT(6) |                   SET(2)   | CLEAR(0) }, //  -0.2048V    +0.2047984375V    1.5625uV
        { "11V",   11.00, BIT(6) |                   CLEAR(2) | SET(0)   },  // -11.264V    +11.2639140625V   85.9375uV
      };

      return info[range];
    }


    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // AC SOURCE RANGES
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    DCTM_RANGE_INFO GetACSrcRange(DCTM_ASRC_RANGE range)
    {
      // same order as DCTM_ASRC_RANGE in GDctm.h
      DCTM_RANGE_INFO info[DCTM_ASRC_RANGE_NUM] = 
      {
        { "1.375V", 1.3750, SET(6) | CLEAR(4) | CLEAR(2) | CLEAR(0) },
        { "2.75V",  2.7500, SET(4) | CLEAR(6) | CLEAR(2) | CLEAR(0) },
        { "5.5V",   5.5000, SET(2) | CLEAR(6) | CLEAR(4) | CLEAR(0) },
        { "11V",    11.000, SET(0) | CLEAR(6) | CLEAR(4) | CLEAR(2) },
      };                   

      return info[range];
    }


    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // AC MEASURE RANGES
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    struct DCTM_AMSR_RANGE_INFO        
    {                             
      const char*     label_direct; // range name
      const char*     label_null;   // range name (null)
      double          voltage;      // range in V
      double          gain;         // actual range gain
      unsigned short  bits;         // bits to set range
    };                            

    DCTM_AMSR_RANGE_INFO GetACMsrRange(DCTM_AMSR_RANGE range)
    {
      // same order as DCTM_AMSR_RANGE in GDctm.h
      DCTM_AMSR_RANGE_INFO info[DCTM_AMSR_RANGE_NUM] = 
      {
        { "160mV", "16mV",   0.16, 0.92, SET(8) | CLEAR(6) | CLEAR(4) },
        { "1.6V",  "160mV",  1.6,  1.01, SET(6) | CLEAR(8) | CLEAR(4) },
        { "16.0V", "1.6V",  16.0,  1.0,  SET(4) | CLEAR(8) | CLEAR(6) },
      };                   

      return info[range];
    }


    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // DC MEASURE FILTER
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    struct DCTM_FILTER_INFO       
    {                             
      const char*     label;      // filter label
      double          frequency;  // cut off frequency in Hz
      unsigned short  bits;       // bits to select filter
    };
    
    DCTM_FILTER_INFO GetDCMsrFilter(DCTM_DMSR_FILTER filter)
    {
      // same order as DCTM_DMSR_FILTER in GDctm.h
      DCTM_FILTER_INFO info[DCTM_DMSR_FILTER_NUM] = 
      {
        { "200kHz", 200e3, CLEAR(8) },
        { "BYPASS", 1e100, SET(8)   },
      };

      return info[filter];
    }


    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // AC SOURCE FILTER
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    DCTM_FILTER_INFO GetACSrcFilter(DCTM_ASRC_NOTCH filter)
    {
      // same order as DCTM_ASRC_NOTCH in GDctm.h
      DCTM_FILTER_INFO info[DCTM_ASRC_NOTCH_NUM] = 
      {
        { "1kHz",    1000.0, BIT(14) | BIT(13)           },
        { "10kHz",  10000.0, BIT(14) | BIT(13) | BIT(12) },
        { "NONE",       0.0, BIT(14)                     },
        { "BYPASS",     0.0, BIT(14) | BIT(12)           },
      };

      return info[filter];
    }


    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // AC MEASURE FILTER
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    DCTM_FILTER_INFO GetACMsrFilter(DCTM_AMSR_FILTER filter)
    {
      // same order as DCTM_AMSR_FILTER in GDctm.h
      DCTM_FILTER_INFO info[DCTM_AMSR_FILTER_NUM] = 
      {
        { "200kHz", 200e3, SET(2) | CLEAR(0) },
        { "BYPASS", 1e100, SET(0) | CLEAR(2) },
      };

      return info[filter];
    }


    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // AC MEASURE CLOCK
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    struct DCTM_CLOCK_INFO
    {
      const char*    label;       // clock label        
      unsigned short bits;        // bits to select clock
    };

    DCTM_CLOCK_INFO GetACMsrClock(DCTM_AMSR_CLOCK clock)
    {
      // same order as DCTM_AMSR_CLOCK in GDctm.h
      DCTM_CLOCK_INFO info[DCTM_AMSR_CLOCK_NUM] = 
      {
        { "MSR",  CLEAR(6) },
        { "SRC",  SET(6)   },
      };

      return info[clock];
    }


    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // DC TRIGGER
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    const char* GetDCTrigger(short trigger)
    {
      // same order as DCTM_DSRC_TRIGGER/DCTM_DMSR_TRIGGER in GDctm.h
      const char* info[] =
      {
        "CPU",
        "SYNC1",
        "SYNC2",
        "SYNC3",
        "SYNC4",
        "SYNC5",
        "SYNC6",
        "SYNC7",
        "SYNC8",
        "SELF",
      };

      return info[trigger];
    }


    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // AC TRIGGER
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    const char* GetACTrigger(short trigger)
    {
      // same order as DCTM_ASRC_TRIGGER/DCTM_AMSR_TRIGGER in GDctm.h
      const char* info[] =
      {
        "CPU",
        "SYNC1",
        "SYNC2",
        "SYNC3",
        "SYNC4",
        "SYNC5",
        "SYNC6",
        "SYNC7",
        "SYNC8",
      };

      return info[trigger];
    }


    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // DC SOURCE WAVEFORM
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    const char* GetDCSrcWaveform(DCTM_DSRC_WAVEFORM wave)
    {
      // same order as DCTM_DSRC_WAVEFORM in GDctm.h
      const char* info[] =
      {
        "DC",
        "RAMP",
        "TRIANGLE",
      };

      return info[wave];
    }


    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // DC SOURCE OFFSET MODE
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    const char* GetDCSrcOffsetMode(DCTM_DSRC_OFFSET_MODE offset)
    {
      // same order as DCTM_DSRC_OFFSET_MODE in GDctm.h
      const char* info[] = 
      { 
        "DAC", 
        "GND", 
      };

      return info[offset];
    }


    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // DC MEASURE CAPTURE MODE
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    const char* GetDCMsrCaptureMode(DCTM_DMSR_CAPTURE_MODE mode)
    {
      // same order as DCTM_DMSR_CAPTURE_MODE in GDctm.h
      const char* info[] = 
      { 
        "AVG", 
        "ACQ", 
      };

      return info[mode];
    }
};

#endif
