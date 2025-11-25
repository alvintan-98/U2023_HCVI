//-------------------------------------------------------------------------------------------------------------------------------------------------------------
// extm_dsp_info.h
//-------------------------------------------------------------------------------------------------------------------------------------------------------------
// 
// 2005-10-18 jvf   SPR 104234 - created 
//-------------------------------------------------------------------------------------------------------------------------------------------------------------




//-------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------
#include <string.h>





//-------------------------------------------------------------------------------------------------------------------------------------------------------------
// DEFINES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------
#define DSP_INFO_MAX_WAVE_NAME_LEN 255
#define DSP_INFO_MAX_TRIG_NAME_LEN 255
#define DSP_INFO_MAX_PIN_NAME_LEN  255
#define DSP_INFO_MAX_SWITCHES_LEN  255

#define SMS_INTERNAL_WFM_NAME "LTXInternalUseWaveform"

enum DSP_CONN
{
  CONN_UNDEF,
  CONN_NONE,
  CONN_SE_P,
  CONN_SE_N,
  CONN_DIFF
};

enum WAVE_STATUS
{
  WAVE_UNKNOWN,
  WAVE_NOT_LOADED,
  WAVE_READY,
  WAVE_SELECTED,
  WAVE_STARTED
};





//-------------------------------------------------------------------------------------------------------------------------------------------------------------
// CLASS DEFINITIONS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------------------------------------------------
// ExtmDSPInfo
//-------------------------------------------------------------------------------------------------------------------------------------------------------------
class ExtmDSPInfo
{
  public:

    struct  t_wave
    {
      char          name[DSP_INFO_MAX_WAVE_NAME_LEN +1];
      unsigned int samples;
      double        sample_rate;
      bool          internal_clock;
      float         max_frequency;
      unsigned int address;
      WAVE_STATUS   status;
      unsigned int loops;
      float         load_impedance;
      char          trig_ref[DSP_INFO_MAX_TRIG_NAME_LEN +1];
      float         delay;
      float         peak;
      t_wave*       next;
    };

    struct  t_info
    {
      unsigned int channel;
      char          pin[DSP_INFO_MAX_PIN_NAME_LEN+1];
      bool          show;
      DSP_CONN      connection;
      float         dc_output;
      float         max_voltage;
      float         attenuation;
      float         offset;
      unsigned int new_address;
      int           site;
      t_wave*       wave;
      t_wave*       wave_current;
      t_wave*       wave_previous;
      t_wave*       wave_prepared;
      t_info*       next;
    };

    // constructors
                  ExtmDSPInfo             ();
                  ~ExtmDSPInfo            ();

    // global info
    void          Switches                (char*          switches)         { strcpy(m_switches, switches); }
    char*         Switches                (void)                            { return m_switches; }
    void          DisplaySite             (int            site)             { m_display_site = site; }
    int           DisplaySite             (void)                            { return m_display_site; }

    // channel info
    void          AddInfo                 (short          channel);
    int           First                   (bool           use_hide = true);
    void          SetInfo                 (short          channel);

    void          Attenuation             (short          channel,
                                           float          attenuation)      { SetInfo(channel); m_info_current->attenuation = attenuation;                                }
    float         Attenuation             (short          channel)          { SetInfo(channel); return m_info_current->attenuation;                                       }
    void          Connection              (short          channel,          
                                           DSP_CONN       connection)       { SetInfo(channel); m_info_current->connection = connection;                                  }
    DSP_CONN      Connection              (short          channel)          { SetInfo(channel); return m_info_current->connection;                                        }
    void          DCOutput                (short          channel,
                                           float          dc_output)        { SetInfo(channel); m_info_current->dc_output = dc_output;                                    }
    float         DCOutput                (short          channel)          { SetInfo(channel); return m_info_current->dc_output;                                         }
    void          MaxVoltage              (short          channel,
                                           float          max_voltage)      { SetInfo(channel); m_info_current->max_voltage = max_voltage;                                }
    float         MaxVoltage              (short          channel)          { SetInfo(channel); return m_info_current->max_voltage;                                       }
    void          Offset                  (short          channel,
                                           float          offset)           { SetInfo(channel); m_info_current->offset = offset;                                          }
    float         Offset                  (short          channel)          { SetInfo(channel); return m_info_current->offset;                                            }
    void          Pin                     (short          channel,
                                           char*          pin)              { SetInfo(channel); strcpy(m_info_current->pin, pin);                                         }
    char*         Pin                     (short          channel)          { SetInfo(channel); return m_info_current->pin;                                               }
    void          Site                    (short          channel,
                                           int            site)             { SetInfo(channel); m_info_current->site = site;                                              }
    int           Site                    (short          channel)          { SetInfo(channel); return m_info_current->site;                                              }
    void          Show                    (short          channel)          { SetInfo(channel); m_info_current->show = true;                                              }
    void          DeleteWaves             (short          channel);

    unsigned int Address                 (void)                            { return m_info_current->wave_current->address;                                               }
    void          ClearWavePrepared       (short          channel)          { SetInfo(channel); m_info_current->wave_prepared = NULL;                                     }
    float         Delay                   (void)                            { return m_info_current->wave_current->delay;                                                 }
    void          Delay                   (float          delay)            { m_info_current->wave_current->delay = delay;                                                }
    bool          FirstWave               (void)                            { return (m_info_current->wave_current = m_info_current->wave);                               }
    bool          InternalClock           (void)                            { return m_info_current->wave_current->internal_clock;                                        }
    bool          IsWavePrepared          (void)                            { return m_info_current->wave_prepared == m_info_current->wave_current;                       }
    float         LoadImpedance           (void)                            { return m_info_current->wave_current->load_impedance;                                        }
    unsigned int Loops                   (void)                            { return m_info_current->wave_current->loops;                                                 }
    float         MaxFrequency            (void)                            { return m_info_current->wave_current->max_frequency;                                         }
    void          MaxFrequency            (float          max_frequency)    { m_info_current->wave_current->max_frequency = max_frequency;                                }
    char*         Name                    (void)                            { return m_info_current->wave_current->name;                                                  }
    bool          NextWave                (void)                            { return (m_info_current->wave_current = m_info_current->wave_current->next);                 }
    float         Peak                    (void)                            { return m_info_current->wave_current->peak;                                                  }
    void          Peak                    (float          peak)             { m_info_current->wave_current->peak = peak;                                                  }
    double        SampleRate              (void)                            { return m_info_current->wave_current->sample_rate;                                           }
    void          SampleRate              (double         sample_rate)      { m_info_current->wave_current->sample_rate = sample_rate;                                    }
    unsigned int Samples                 (void)                            { return m_info_current->wave_current->samples;                                               }
    void          SetWavePrepared         (void)                            { m_info_current->wave_prepared = m_info_current->wave_current;                               }
    void          TriggerReference        (const char*    trig_ref)         { strcpy (m_info_current->wave_current->trig_ref, trig_ref);                                  }
    char *        TriggerReference        (void)                            { return m_info_current->wave_current->trig_ref;                                              }
    void          WaveStatus              (WAVE_STATUS    status)           { m_info_current->wave_current->status = status;                                              }
    WAVE_STATUS   WaveStatus              (void)                            { return m_info_current->wave_current ? m_info_current->wave_current->status : WAVE_UNKNOWN;  }

  private:

    t_info*       m_info;
    t_info*       m_info_current;
    char          m_switches[DSP_INFO_MAX_SWITCHES_LEN+1];
    int           m_display_site;
};

