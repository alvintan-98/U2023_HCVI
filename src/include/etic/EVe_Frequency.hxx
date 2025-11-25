//
//  Confidential and Proprietary.  Copyright (C) 1997-98 by LTX, San Jose, CA.      **
//  Unpublished - All Rights Reserved Under Copyright Laws Of The United States. **
//                         All Rights Reserved.                                  **
//                                                                               **
//  LTX reserves all rights, title and interest with respect to copying,         **
//  modification or the distribution of such software programs and associated    **
//  documentation.                                                               **
//
// Author: David Jung 
// Module: EVe_Frequency.hxx
// Created: Jun 3, 1997
//
// History:
//    12- 4-95  JFA  Combined the setup and reset with the other two ETICs.
//     9-03-98  vas  Added "expected result" support for 'test' ETICS (SPR LTXun00079).
//     6-23-99  vas  Fix for pins over 256 on Fusion HF (SPR LTXun05100).
//     7- 5-01  JFA  Added support to datalog message.
//     8-18-04  glm  Add validate functions

#ifndef EVE_FREQUENCY_HXX
#define EVE_FREQUENCY_HXX

#include <etic/BaseEtic.hxx>
#include <evc_ArrayId.hxx>


#if !TPA
extern tr_float_t EVt_simulated_user_result;
#endif

enum ev_RTLS_period_mode {
    NORMAL   = 0,
    EXTERNAL = 1
};

#define EVe_MAX_NUM_PHASES      4

struct ev_FSortT {
    unsigned int TPin	: 12;
    unsigned int Site	:  5;
};

struct ev_FreqPhaseT {
    ev_FSortT Arr[4][256];
    int Num[4];
    unsigned char Flags[256];
    int NPhases;
    
    void Init();
    void Add (int t_pin, int site);
    void ReSort();
};

class EVe_Frequency : public EVe_BaseEtic {
public:
    enum Action_E {
        MEASURE,
        TEST
    };
    EVe_Frequency (Action_E             action,
             const EV_Pgid&             pin_def,
             const int32                pattern_index,
             const boolean              override_fails,
             const float                interval,
             const int32                sample_size,
             const ev_RTLS_period_mode  period_mode,
             const ev_multi_float&      lo_lim,
             const ev_multi_float&      hi_lim,
                   ev_RTLS_expected     expected,
             const char*                log_msg,
             const ev_MinorId&          minor_id, 
                   const char*                file,
             const int32                line);

    ev_multi_float  GetMeasurement() const;
    ev_multi_int32  GetNumberOfPulses() const;
    float           GetGateTime() const;
    float           GetResolution() const;
      
    virtual ev_RTLS_types EticType() const;
    virtual void DataLog(FILE* file = stderr, int mode = 0) const;
    virtual void UpdateTestSummary() const;
    virtual void FormatBreakBefore(char *, int) const;
    virtual const ev_multi_boolean& i_GetResult() const;
    virtual boolean ParamCheck() const;
    virtual boolean AllSitesPassed() const;

    virtual float i_ResultFloat(EV_Pgid, ev_SiteNumber) const;
    virtual void i_ResultFloat(EV_Pgid, ev_multi_float&) const;
    virtual boolean i_ResultAttr(EV_Pgid, ev_SiteNumber) const;
    virtual void i_ResultAttr(EV_Pgid, ev_multi_boolean&) const;
    virtual void GetPulseData(ev_multi_evc_ArrayId& no_of_sample);
    virtual ev_RTLS_frequency_sample_size ChangeIntToEnum(int32 samplesize) const;
    
private:
    Action_E Action;
    EV_Pgid              PinDef;
    int32                PatternIndex;
    float                Interval;
    int32                SampleSize;
    ev_RTLS_period_mode  PeriodMode;
    int32                NumberOfPulses;
    float                GateTime;
    float                Resolution;
    boolean              OverrideFails;
    const ev_MinorId&    MinorId;
      
    ev_multi_float       Lo_Lim;
    ev_multi_float       Hi_Lim;
    ev_RTLS_expected     Expect;
    char LogMsg[128];
    ev_multi_boolean     Result;
    ev_multi_float       Measurement;
    float                SigDuration;

    tr_float_t           EVe_simulated_user_result;
    float                MeasVal[PINS_PER_TPA];
    int32                PulseData[PINS_PER_TPA];
    boolean              ResultAttr[PINS_PER_TPA];

    ev_tpa_num TpaIds;        // all TPAs for pgid
    ev_multi_int32 TPAsPerSite; // all TPAs for pgid by site


    ETIC_DECLARATIONS(EVe_Frequency);
};


#if !TPA

int32 ChangeEnumToInt( ev_RTLS_frequency_sample_size enum_sample_size );

boolean
validate_measure_frequency( const char *method_name,
                            boolean runtime,
                            evc_Pgid &pin_def,
                            const char *pattern_index_name,     const int32                         pattern_index,
                            const char *interval_name,          const float                         interval,
                            const char *enum_sample_size_name,  const ev_RTLS_frequency_sample_size enum_sample_size,
                            const char *period_mode_name,       const ev_RTLS_period_mode           period_mode,
                            const char *number_of_pulses_name,  ev_multi_int32&                     number_of_pulses,
                            const char *gate_time_name,         float&                              gate_time,		  
                            const char *resolution_name,        float&                              resolution,
                            const  ev_MinorId& minor_id = ev_MinorId::NIL, 
                            const char*  source_file = __FILE__,
                            unsigned32 line_num = __LINE__); 

boolean
validate_measure_frequency( const char *method_name,
                            boolean runtime,
                            evc_Pgid &pin_def,
                            const char *pattern_index_name,      const int32                        pattern_index,
                            const char *override_fails_name,     const boolean                      override_fails,
                            const char *interval_name,           const float                        interval,
                            const char *period_mode_name,        const ev_RTLS_period_mode          period_mode,
                            const char *number_of_pulses_name,   ev_multi_int32*                    number_of_pulses,
                            const  ev_MinorId&             minor_id = ev_MinorId::NIL,
                            const char*                          source_file = __FILE__,
                            unsigned32                     line_num = __LINE__); //moved to EVe_Frequency.cxx

boolean
validate_measure_frequency( const char *method_name,
                            boolean runtime,
                            evc_Pgid &pin_def,
                            const char *pattern_index_name,     const int32                         pattern_index,
                            const char *override_fails_name,    const boolean                       override_fails,
                            const char *interval_name,          const float                         interval,
                            const char *enum_sample_size_name,  const ev_RTLS_frequency_sample_size enum_sample_size,
                            const char *period_mode_name,       const ev_RTLS_period_mode           period_mode,
                            const char *number_of_pulses_name,  ev_multi_int32&                     number_of_pulses,
                            const char *gate_time_name,         float&                              gate_time,		  
                            const char *resolution_name,        float&                              resolution,
                            const  ev_MinorId&            minor_id = ev_MinorId::NIL, 
                            const char*                         source_file = __FILE__,
                            unsigned32                    line_num = __LINE__); //moved to EVe_Frequency.cxx

boolean
validate_test_frequency( const char *method_name,
                         boolean runtime,
                         evc_Pgid &pin_def,
                         const char *pattern_index_name,        const int32                         pattern_index,
                         const char *interval_name,             const float                         interval,
                         const char *period_mode_name,          const ev_RTLS_period_mode           period_mode,
                         const char *lo_lim_name,               const ev_multi_float&               lo_lim,
                         const char *hi_lim_name,               const ev_multi_float&               hi_lim,
                         const char *expected_name,             ev_RTLS_expected                    expect,
                         const ev_MinorId&                minor_id = ev_MinorId::NIL,
                         const char*                            source_file = __FILE__,
                         unsigned32                       line_num = __LINE__);

boolean
validate_test_frequency( const char *method_name,
                         boolean runtime,
                         evc_Pgid &pin_def,
                         const char *pattern_index_name,     const int32                         pattern_index,
                         const char *interval_name,          const float                         interval,
                         const char *enum_sample_size_name,  const ev_RTLS_frequency_sample_size enum_sample_size,
                         const char *period_mode_name,       const ev_RTLS_period_mode           period_mode,
                         const char *lo_lim_name,            const ev_multi_float&               lo_lim,
                         const char *hi_lim_name,            const ev_multi_float&               hi_lim,
                         const char *expected_name,          ev_RTLS_expected                    expect,
                         const char *number_of_pulses_name,  ev_multi_evc_ArrayId&               number_of_pulses,
                         const char *gate_time_name,         float&                              gate_time,
                         const char *resolution_name,        float&                              resolution,
                         const ev_MinorId&             minor_id = ev_MinorId::NIL, 
                         const char*                         source_file = __FILE__,
                         unsigned32                    line_num = __LINE__);

boolean
validate_test_frequency( const char *method_name,
                         boolean runtime,
                         evc_Pgid &pin_def,
                         const char *pattern_index_name,  const int32                pattern_index,
                         const char *override_fails_name, const boolean              override_fails,
                         const char *interval_name,       const float                interval,
                         const char *period_mode_name,    const ev_RTLS_period_mode  period_mode,
                         const char *lo_lim_name,         const ev_multi_float&      lo_lim,
                         const char *hi_lim_name,         const ev_multi_float&      hi_lim,
                         const char *expect_name,         ev_RTLS_expected           expect,
                         const ev_MinorId&          minor_id = ev_MinorId::NIL, 
                         const char*                      source_file = __FILE__,
                         unsigned32                 line_num = __LINE__); 

boolean
validate_test_frequency( const char *method_name,
                         boolean runtime,
                         evc_Pgid &pin_def,
                         const char *pattern_index_name,     const int32                         pattern_index,
                         const char *override_fails_name,    const boolean                       override_fails,
                         const char *interval_name,          const float                         interval,
                         const char *enum_sample_size_name,  const ev_RTLS_frequency_sample_size enum_sample_size,
                         const char *period_mode_name,       const ev_RTLS_period_mode           period_mode,
                         const char *lo_lim_name,            const ev_multi_float&               lo_lim,
                         const char *hi_lim_name,            const ev_multi_float&               hi_lim,
                         const char *expect_name,            ev_RTLS_expected                    expect,
                         const char *number_of_pulses_name,  ev_multi_int32&                     number_of_pulses,
                         const char *gate_time_name,         float&                              gate_time,
                         const char *resolution_name,        float&                              resolution,
                         const ev_MinorId&             minor_id = ev_MinorId::NIL, 
                         const char*                         source_file = __FILE__,
                         unsigned32                    line_num = __LINE__); 

boolean
validate_test_frequency( const char *method_name,
                         boolean runtime,
                         evc_Pgid &pin_def,
                         const char *pattern_index_name,     const int32                         pattern_index,
                         const char *override_fails_name,    const boolean                       override_fails,
                         const char *interval_name,          const float                         interval,
                         const char *enum_sample_size_name,  const ev_RTLS_frequency_sample_size enum_sample_size,
                         const char *period_mode_name,       const ev_RTLS_period_mode           period_mode,
                         const char *lo_lim_name,            const ev_multi_float&               lo_lim,
                         const char *hi_lim_name,            const ev_multi_float&               hi_lim,
                         const char *expect_name,            ev_RTLS_expected                    expect,
                         const char *number_of_pulses_name,  ev_multi_evc_ArrayId&               number_of_pulses,
                         const char *gate_time_name,         float&                              gate_time,
                         const char *resolution_name,        float&                              resolution,
                         const ev_MinorId&             minor_id = ev_MinorId::NIL, 
                         const char*                         source_file = __FILE__,
                         unsigned32                    line_num = __LINE__); 

boolean
validate_test_frequency( const char *method_name,
                         boolean runtime,
                         evc_Pgid &pin_def,
                         const char *pattern_index_name,  const int32                pattern_index,
                         const char *override_fails_name, const boolean              override_fails,
                         const char *interval_name,       const float                interval,
                         const char *period_mode_name,    const ev_RTLS_period_mode  period_mode,
                         const char *lo_lim_name,         const ev_multi_float&      lo_lim,
                         const char *hi_lim_name,         const ev_multi_float&      hi_lim,
                         const char *expect_name,         ev_RTLS_expected           expect,
                         const char *log_msg_name,        const char*                log_msg,
                         const ev_MinorId&          minor_id = ev_MinorId::NIL, 
                         const char*                      source_file = __FILE__,
                         unsigned32                 line_num = __LINE__); 

boolean
validate_test_frequency( const char *method_name,
                         boolean runtime,
                         evc_Pgid &pin_def,
                         const char *pattern_index_name,     const int32                         pattern_index,
                         const char *override_fails_name,    const boolean                       override_fails,
                         const char *interval_name,          const float                         interval,
                         const char *enum_sample_size_name,  const ev_RTLS_frequency_sample_size enum_sample_size,
                         const char *period_mode_name,       const ev_RTLS_period_mode           period_mode,
                         const char *lo_lim_name,            const ev_multi_float&               lo_lim,
                         const char *hi_lim_name,            const ev_multi_float&               hi_lim,
                         const char *expect_name,            ev_RTLS_expected                    expect,
                         const char *number_of_pulses_name,  ev_multi_int32&                     number_of_pulses,
                         const char *gate_time_name,         float&                              gate_time,
                         const char *resolution_name,        float&                              resolution,
                         const char *log_msg_name,           const char*                         log_msg,
                         const ev_MinorId&             minor_id = ev_MinorId::NIL, 
                         const char*                         source_file = __FILE__,
                         unsigned32                    line_num = __LINE__); 
boolean
validate_test_frequency( const char *method_name,
                         boolean runtime,
                         evc_Pgid &pin_def,
                         const char *pattern_index_name,     const int32                         pattern_index,
                         const char *override_fails_name,    const boolean                       override_fails,
                         const char *interval_name,          const float                         interval,
                         const char *enum_sample_size_name,  const ev_RTLS_frequency_sample_size enum_sample_size,
                         const char *period_mode_name,       const ev_RTLS_period_mode           period_mode,
                         const char *lo_lim_name,            const ev_multi_float&               lo_lim,
                         const char *hi_lim_name,            const ev_multi_float&               hi_lim,
                         const char *expect_name,            ev_RTLS_expected                    expect,
                         const char *number_of_pulses_name,  ev_multi_evc_ArrayId&               number_of_pulses,
                         const char *gate_time_name,         float&                              gate_time,
                         const char *resolution_name,        float&                              resolution,
                         const char *log_msg_name,           const char*                         log_msg,
                         const ev_MinorId&             minor_id = ev_MinorId::NIL, 
                         const char*                         source_file = __FILE__,
                         unsigned32                    line_num = __LINE__); 
#endif   // if !TPA

#endif
