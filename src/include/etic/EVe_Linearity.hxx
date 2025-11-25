//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Jose' Avila 
// Module: EVe_Linearity.hxx
// Created: Sep 22, 1995
//
// History:
//    11- 6-95  vas  Revised for D100 multiple TPAs
//     2-13-96  JFA  Included support for ASPU-HR.
//     5-17-96  JFA  Included support for AD testing.
//     9-20-96  JFA  Modified AD testing routines and finished checkout.
//    04-08-97  RST  Added AutoProfiler.
//    09-03-98  vas  Added "expected result" support for 'test' ETICS (SPR LTXun00079).


#ifndef EVE_LINEARITY_HXX
#define EVE_LINEARITY_HXX

#include <etic/BaseEtic.hxx>
#include <etic/EVe_Utilities.hxx>

#include <Profiler/Region_Timer.hxx>

#define LIN_RAW_DATA_BUFFER_SIZE     256
#define MAX_DATA_BUFFER_SIZE     1048576
#define LIN_OFFS_MEAS                  0
#define LIN_GAIN_MEAS                  1
#define LIN_DIFF_MEAS                  2
#define LIN_INTG_MEAS                  3

class EVe_Linearity : public EVe_BaseEtic
{
public:
    enum Action_E {
      TEST,
      MEASURE
    };
    EVe_Linearity(Action_E          action,
            const EV_Pgid&          pin_def,
            const ev_multi_float&   offset_limit,
            const ev_multi_float&   gain_limit,
            const ev_multi_float&   differential_limit,
            const ev_multi_float&   integral_limit,
            float                   min_v_range,
            float                   max_v_range,
            int                     num_bits,
            int                     num_samples,
            boolean                 using_HR,
            int                     meas_type,
            ev_RTLS_expected        expected,
            const ev_MinorId&       minor_id,
            char*                   file,
            unsigned32              line,
            int16*                  int_data_ptr,
            float*                  float_data_ptr,
            boolean                 ADC_straight_binary_code);

    const ev_multi_float&  GetMeasurement() const;
    virtual ev_RTLS_types  EticType() const;
    virtual void           DataLog(FILE* file = stderr, int mode = 0) const;
    virtual void           FormatBreakBefore(char *,int) const;
    virtual const          ev_multi_boolean& i_GetResult() const;
    virtual boolean        ParamCheck() const; //JWY 6-26-95
    virtual void           TriggerAfterHook() const;
    virtual boolean        AllSitesPassed() const;

private:
    Action_E          Action;
    EV_Pgid           PinDef;
    ev_multi_float    OffLimit;
    ev_multi_float    GainLimit;
    ev_multi_float    DiffLimit;
    ev_multi_float    IntegLimit;
    float             MaxVRange;
    float             MinVRange;
    int               Bits;
    int               Samples;
    int               Meas_type;
    boolean           UseHR;
    ev_RTLS_expected  Expected;
    int16*            IntDataPtr;
    float*            FloatDataPtr;
    boolean           ADC_binary_code;

    int16             IntRawBuffer[LIN_RAW_DATA_BUFFER_SIZE];
    float             FloatRawBuffer[LIN_RAW_DATA_BUFFER_SIZE];
    int               Write_data_ptr;
    int               Read_data_ptr;
    int32             total_transfer_words;

    ev_multi_boolean  Result;
    ev_multi_float    Measurement;
    float             MeasVal[PINS_PER_TPA];
    float             MeasIVal[PINS_PER_TPA];
    float             MeasOVal[PINS_PER_TPA];
    float             MeasGVal[PINS_PER_TPA];
    char              ResultAttr[PINS_PER_TPA];
    char              ResultIAttr[PINS_PER_TPA];
    char              ResultOAttr[PINS_PER_TPA];
    char              ResultGAttr[PINS_PER_TPA];
    ev_tpa_num        TpaIds;        // all TPAs for pgid
    ev_multi_int32      TPAsPerSite;   // all TPAs for pgid by site
    virtual int       i_ResultSize() const;

// Differential:
    virtual float     i_ResultFloat(EV_Pgid, ev_SiteNumber) const;
    virtual boolean   i_ResultAttr(EV_Pgid, ev_SiteNumber) const;
    virtual void      i_ResultFloat(EV_Pgid, ev_multi_float&) const;
    virtual void      i_ResultAttr(EV_Pgid, ev_multi_boolean&) const;

#if !TPA
// Integral:
            float     Integ_ResultFloat(EV_Pgid, ev_SiteNumber) const;
            boolean   Integ_ResultAttr(EV_Pgid, ev_SiteNumber) const;
            void      Integ_ResultFloat(EV_Pgid, ev_multi_float&) const;
            void      Integ_ResultAttr(EV_Pgid, ev_multi_boolean&) const;

// Offset:
            float     Off_ResultFloat(EV_Pgid, ev_SiteNumber) const;
            boolean   Off_ResultAttr(EV_Pgid, ev_SiteNumber) const;
            void      Off_ResultFloat(EV_Pgid, ev_multi_float&) const;
            void      Off_ResultAttr(EV_Pgid, ev_multi_boolean&) const;

// Gain:
            float     Gain_ResultFloat(EV_Pgid, ev_SiteNumber) const;
            boolean   Gain_ResultAttr(EV_Pgid, ev_SiteNumber) const;
            void      Gain_ResultFloat(EV_Pgid, ev_multi_float&) const;
            void      Gain_ResultAttr(EV_Pgid, ev_multi_boolean&) const;

#endif
    ETIC_DECLARATIONS(EVe_Linearity);
};


#if !TPA

const ev_multi_float&
measure_linearity(const EV_Pgid&     pin_def,
                        int          meas_type,
                        float        min_v,
                        float        max_v,
                        int          number_bits,
                        int          number_samples,
                        boolean      use_HR,    
                        boolean      ADC_straight_binary,
                  const ev_MinorId&  minor_id = ev_MinorId::NIL,
                  const char*        source_file = __FILE__,
		  unsigned32   line_num = __LINE__) ; //moved to EVe_Linearity.cxx

const void
measure_linearity(const EV_Pgid&     pin_def,
                        int          meas_type,
                        float        min_v,
                        float        max_v,
                        int          number_bits,
                        int          number_samples,
                        boolean      use_HR,    
                        int16*       int_ptr,
                        float*       float_ptr,
                        boolean      ADC_straight_binary,
                  const ev_MinorId&  minor_id = ev_MinorId::NIL,
                  const char*        source_file = __FILE__,
                        unsigned32   line_num = __LINE__);

const ev_multi_boolean&
test_linearity(const EV_Pgid&          pin_def,
               const ev_multi_float&   offset_error_limit,
               const ev_multi_float&   gain_error_limit,
               const ev_multi_float&   diff_limit,
               const ev_multi_float&   integ_limit,
                     float             min_v,
                     float             max_v,
                     int               number_bits,
                     int               number_samples,
                     boolean           use_HR,
                     boolean           ADC_straight_binary,
                     ev_RTLS_expected  expect,
               const ev_MinorId&       minor_id = ev_MinorId::NIL,
               const char*             source_file = __FILE__,
	       unsigned32        line_num = __LINE__); //moved to EVe_Linearity.cxx

#endif

#endif
