//
// Copyright (C) LTX 1995-2001
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: EVe_TestInt.hxx
// Created: Jan 16, 1995
// Description:
//
//     5-30-95  JFA  Added Callback function declaration.
//     1-31-97  JFA  Added log_msg name option.
//     9- 3-98  vas  Added "expected result" support for 'test' ETICS (SPR LTXun00079).
//    09-20-04  glm  Add validate functions

#ifndef EVE_TestInt_HXX
#define EVE_TestInt_HXX

#include <etic/BaseEtic.hxx>

class EVe_TestInt : public EVe_BaseEtic {
  public:
    EVe_TestInt(const EV_Pgid& pin_def,
          const ev_multi_int32&  value,
          const ev_multi_int32&  min,
          const ev_multi_int32&  max,
          ev_RTLS_expected     expect,
          const char*          unit,
          const char*          log_msg,
          const ev_MinorId&    minor_id,
          const char*          file,
          unsigned32           line);

#if !TPA
    void Process();
#endif
    virtual void FormatBreakBefore(char *,int) const;
    virtual ev_RTLS_types EticType() const;
    virtual boolean RecordAsLastTest() const;
    virtual const ev_multi_boolean& i_GetResult() const;
    virtual boolean AllSitesPassed() const;
  private:
    EV_Pgid PinDef;
    ev_multi_int32 Value;
    ev_multi_int32 Min;
    ev_multi_int32 Max;
    ev_RTLS_expected Expected;
    char Unit[128];
    char LogMsg[128];
    ev_multi_boolean Result;
#if !TPA
    boolean ProcessResult(boolean value);
#endif
    virtual void DataLog(FILE* file = stderr, int mode = 0) const;
    virtual void UpdateTestSummary() const;
    
    ETIC_DECLARATIONS(EVe_TestInt);
};


#if !TPA


// validate function prototypes
boolean
validate_test_int( const char *method_name,
                   boolean runtime,
                   evc_Pgid &pin_def,
                   const char *value_name,     const ev_multi_int32& value,
                   const char *min_name,       const ev_multi_int32& min,
                   const char *max_name,       const ev_multi_int32& max,
                   const char *unit_name,      const char* unit,
                   const char *expect_name,    ev_RTLS_expected expect,
                   const ev_MinorId& minor_id = ev_MinorId::NIL,
                   const char *source_file          = __FILE__,
                   unsigned32 line_num        = __LINE__);

boolean
validate_test_int( const char *method_name,
                   boolean runtime,
                   const char *value_name,     const ev_multi_int32& value,
                   const char *min_name,       const ev_multi_int32& min,
                   const char *max_name,       const ev_multi_int32& max,
                   const char *unit_name,      const char* unit,
                   const char *expect_name,    ev_RTLS_expected expect,
                   const ev_MinorId& minor_id = ev_MinorId::NIL,
                   const char *source_file          = __FILE__,
                   unsigned32 line_num        = __LINE__);

boolean
validate_test_int( const char *method_name,
                   boolean runtime,
                   evc_Pgid &pin_def,
                   const char *value_name,     const ev_multi_int32& value,
                   const char *min_name,       const ev_multi_int32& min,
                   const char *max_name,       const ev_multi_int32& max,
                   const char *unit_name,      const char* unit,
                   const char *log_msg_name,   const char* log_msg,
                   const char *expect_name,    ev_RTLS_expected expect,
                   const ev_MinorId& minor_id = ev_MinorId::NIL,
                   const char *source_file          = __FILE__,
                   unsigned32 line_num        = __LINE__);

boolean
validate_test_int( const char *method_name,
                   boolean runtime,
                   const char *value_name,     const ev_multi_int32& value,
                   const char *min_name,       const ev_multi_int32& min,
                   const char *max_name,       const ev_multi_int32& max,
                   const char *unit_name,      const char* unit,
                   const char *log_msg_name,   const char* log_msg,
                   const char *expect_name,    ev_RTLS_expected expect,
                   const ev_MinorId& minor_id = ev_MinorId::NIL,
                   const char *source_file          = __FILE__,
                   unsigned32 line_num        = __LINE__);


#endif
#endif
