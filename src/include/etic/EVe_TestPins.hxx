//
// Copyright (C) LTX 1994-2001
//               ALL RIGHTS RESERVED
//
// Author:  Vincent A. Schommer
// Module:  EVe_TestPins.cxx
// Created: December 6, 1994
// Description: RTTS routine for test_pins and test_pins_seq RTLS (Multi-Site Version)
//
// History:
//    12-28-94  vas  Initial version
//     1-08-95  vas  RTLS parameter revisions
//     1-16-95  vas  Constructor parameter revisions
//     2-09-95  vas  Revised pin dimension of PinState[]
//     6- 1-95  JFA  Added Callback function declaration.
//     6-29-95  JWY  Added ParamCheck()
//    11-06-95  vas  Revised for D100 multiple TPAs
//     4-08-97  RST  Added AutoProfiler.
//     9-03-98  vas  Added "expected result" support for 'test' ETICS (SPR LTXun00079).
//     7- 5-01  JFA  Added support to datalog message.
//    11-19-03  GLM  Added validate functions.

#ifndef EVE_TEST_PINS_HXX
#define EVE_TEST_PINS_HXX

#include <etic/BaseEtic.hxx>

class EVe_TestPins : public EVe_BaseEtic {
  public:
    enum Action_E {
        TEST,
        TESTSEQ
    };

    EVe_TestPins(Action_E   action,
         const EV_Pgid&     pin_def,
         ev_RTLS_pin_states set_pin_state,
         ev_RTLS_pin_states test_pin_state,
	 float              delay,
	 boolean            dodelay,
         ev_RTLS_expected   expect,
         const char*              log_msg,
         const ev_MinorId&  minor_id,
         const char*              source_file,
         unsigned32         line);
    virtual ev_RTLS_types EticType() const;
    virtual void TriggerAfterHook() const;
    virtual void FormatBreakBefore(char *buf, int buflen) const;
    virtual void DataLog(FILE* file = stderr, int mode = 0) const;
    virtual void UpdateTestSummary() const;
    virtual const ev_multi_boolean& i_GetResult() const;
    virtual boolean ParamCheck() const;
    virtual boolean AllSitesPassed() const;
  private:
    Action_E Action;
    EV_Pgid PinDef;
    ev_RTLS_pin_states SetPinState;
    ev_RTLS_pin_states TestPinState;
    float Delay;
    ev_RTLS_expected Expected;
    char LogMsg[128];
    ev_multi_boolean Result;  // initialize to TRUE
    int32 PinState[EV_MAX_POSSIBLE_TESTER_PINS];
    ev_tpa_num TpaIds;        // all TPAs for pgid
    ev_multi_int32 TPAsPerSite; // all TPAs for pgid by site
    boolean wired_for_ACPMU; // Flag used to know how DWBFs are wired
    boolean DoDlog; // Flag used to determine if generate TESTSEQ or TEST datalog
    
    virtual int i_ResultInt(EV_Pgid, ev_SiteNumber) const;
    virtual void i_ResultInt(EV_Pgid pgid, ev_multi_int32& m_int) const;
    ETIC_DECLARATIONS(EVe_TestPins);
};

#if !TPA
extern const ev_multi_boolean&
test_pins(const EV_Pgid& pin_def,
      ev_RTLS_pin_states test_pin_state,
      ev_RTLS_expected expect,
      const ev_MinorId& minor_id = ev_MinorId::NIL,
      const char *source_file = __FILE__,
      unsigned32 line_num = __LINE__) ; //moved to EVe_TestPins.cxx

boolean 
test_pins(int32 pin_def, ev_RTLS_pin_states pin_state, 
    ev_RTLS_expected expect, 
    const char *source_file, unsigned32 line_num, boolean param_check);

boolean 
test_pins(int32 pin_def, ev_RTLS_pin_states pin_state, ev_RTLS_expected expect, 
    int /* minor_id */, const char *source_file, unsigned32 line_num, boolean /* param_check */);

const ev_multi_boolean&
test_pins_seq(const EV_Pgid& pin_def,
          ev_RTLS_pin_states set_pin_state,
          ev_RTLS_pin_states test_pin_state,
          ev_RTLS_expected expect,
          const ev_MinorId& minor_id = ev_MinorId::NIL,
          const char *source_file = __FILE__,
          unsigned32 line_num = __LINE__) ; //moved to EVe_TestPins.cxx

const ev_multi_boolean&
test_pins_seq(const EV_Pgid& pin_def,
          ev_RTLS_pin_states set_pin_state,
          ev_RTLS_pin_states test_pin_state,
	  float delay, // Added Sandeep
          ev_RTLS_expected expect,
          const ev_MinorId& minor_id = ev_MinorId::NIL,
          const char *source_file = __FILE__,
          unsigned32 line_num = __LINE__) ; //moved to EVe_TestPins.cxx

const ev_multi_boolean&
test_pins_seq(const EV_Pgid& pin_def,
          ev_RTLS_pin_states set_pin_state,
          ev_RTLS_pin_states test_pin_state,
          ev_RTLS_expected expect,
          const char* log_msg,
          const ev_MinorId& minor_id,
          const char *source_file = __FILE__,
          unsigned32 line_num = __LINE__) ; //moved to EVe_TestPins.cxx

const ev_multi_boolean&
test_pins_seq(const EV_Pgid& pin_def,
	      ev_RTLS_pin_states set_pin_state,
	      ev_RTLS_pin_states test_pin_state,
	      float delay, // Added Sandeep
	      ev_RTLS_expected expect,
	      const char *log_msg,
	      const ev_MinorId& minor_id,
	      const char *source_file,
	      unsigned32 line_num); 

const ev_multi_boolean&
test_pins_seq(const EV_Pgid& pin_def,
          ev_RTLS_pin_states set_pin_state,
          ev_RTLS_pin_states test_pin_state,
          ev_RTLS_expected expect,
	  boolean dodlog,  // skip or do datalog
          const ev_MinorId& minor_id = ev_MinorId::NIL,
          const char *source_file = __FILE__,
          unsigned32 line_num = __LINE__) ; 

const ev_multi_boolean&
test_pins_seq(const EV_Pgid& pin_def,
          ev_RTLS_pin_states set_pin_state,
          ev_RTLS_pin_states test_pin_state,
          ev_RTLS_expected expect,
          const char* log_msg,
	  boolean dodlog,  // skip or do datalog
          const ev_MinorId& minor_id = ev_MinorId::NIL,
          const char *source_file = __FILE__,
          unsigned32 line_num = __LINE__) ; 

const ev_multi_boolean&
test_pins(const EV_Pgid& pin_def,
          ev_RTLS_pin_states test_pin_state,
          ev_RTLS_expected expect,
          const char* log_msg,
	  boolean dodlog,  // skip or do datalog
          const ev_MinorId& minor_id = ev_MinorId::NIL,
          const char *source_file = __FILE__,
          unsigned32 line_num = __LINE__) ; //moved to EVe_TestPins.cxx

boolean 
test_pins_seq(int32 pin_def, ev_RTLS_pin_states set_pin_state, 
    ev_RTLS_pin_states test_pin_state, ev_RTLS_expected expect, 
    const char *source_file, unsigned32 line_num, boolean /* param_check */);

boolean 
test_pins_seq(int32 pin_def, ev_RTLS_pin_states set_pin_state, 
    ev_RTLS_pin_states test_pin_state, ev_RTLS_expected expect, 
    int /* minor_id */, const char *source_file, unsigned32 line_num, boolean /* param_check */);

boolean
test_pins_seq(int32 pin_def, ev_RTLS_pin_states set_pin_state,
   ev_RTLS_pin_states test_pin_state, ev_RTLS_expected expect,
   const char* /* minor_id */, const char* source_file, unsigned32 line_num, boolean /* param_check */);

boolean
validate_test_pins_seq( const char *method_name,
                        boolean runtime,
                        const EV_Pgid& pin_def,
                        const char *set_pin_state_name,    ev_RTLS_pin_states set_pin_state,
                        const char *test_pin_state_name,   ev_RTLS_pin_states test_pin_state,
                        const char *delay_name,            float delay,
                        const char *expect_name,           ev_RTLS_expected expect,
                        const char *log_msg_name,          const char* log_msg,
                        const ev_MinorId& minor_id = ev_MinorId::NIL,
                        const char *source_file = __FILE__,
                        unsigned32 line_num = __LINE__);

boolean
validate_test_pins_seq( const char *method_name,
                        boolean runtime,
                        const EV_Pgid& pin_def,
                        const char *set_pin_state_name,    ev_RTLS_pin_states set_pin_state,
                        const char *test_pin_state_name,   ev_RTLS_pin_states test_pin_state,
                        const char *expect_name,           ev_RTLS_expected expect,
                        const char *log_msg_name,          const char* log_msg,
                        const ev_MinorId& minor_id = ev_MinorId::NIL,
                        const char *source_file = __FILE__,
                        unsigned32 line_num = __LINE__);

boolean
validate_test_pins_seq( const char *method_name,
                        boolean runtime,
                        const EV_Pgid& pin_def,
                        const char *set_pin_state_name,    ev_RTLS_pin_states set_pin_state,
                        const char *test_pin_state_name,   ev_RTLS_pin_states test_pin_state,
                        const char *expect_name,           ev_RTLS_expected expect,
                        const ev_MinorId& minor_id = ev_MinorId::NIL,
                        const char *source_file = __FILE__,
                        unsigned32 line_num = __LINE__);

#endif
#endif
