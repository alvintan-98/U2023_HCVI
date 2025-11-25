//
// Copyright (C) LTX-Credence 2010
//               ALL RIGHTS RESERVED
//
// Author: Ted Johns
// Module: EVe_SerdesSequencer.hxx
//
// History:
//    10/05/09  MED  Initial version
//    1/24/10   TNJ  Syntax updates

#ifndef EVE_SERDESSEQUENCER_HXX
#define EVE_SERDESSEQUENCER_HXX

#include <etic/BaseEtic.hxx>


class EVe_SerdesSequencer : public EVe_BaseEtic {
public:
    enum Action_Code
    {
        START_TX,       // Start a TX sequence
        START_RX,       // Start a RX sequence
        STOP,           // Stop TX/RX or ALL sequence
	GET_STATE,      // get the sequence execution state for pins
	ANY_UKA         // is there any TX/RX lane in User Keep Alive Mode
    };

    // Constructor (TX Start)
    EVe_SerdesSequencer (const EV_Pgid& pin_def,
                         int32 start_address,
                         int32 sdram_start_address,
                         bool  triggered,
                         int32 sub_rate,
                         ev_RTLS_serdes_disparity disparity,
                         const ev_MinorId& minor_id = ev_MinorId::NIL,
                         const char *file = __FILE__,
                         unsigned32 line = __LINE__);

    // Constructor (RX Start)
    EVe_SerdesSequencer (const EV_Pgid& pin_def,
                         int32 start_address,
                         bool  triggered,
                         int32 sub_rate,
                         ev_RTLS_serdes_disparity disparity,
                         int32 acq_start_address,
                         int32 acq_size,
                         int32 num_match_keys,
                         unsigned32 match_key_lower[4],
                         unsigned32 match_key_upper[4],
                         unsigned32 match_mask_lower[4],
                         unsigned32 match_mask_upper[4],
                         const ev_MinorId& minor_id = ev_MinorId::NIL,
                         const char *file = __FILE__,
                         unsigned32 line = __LINE__);

    // Constructor (Stop Sequence) and Get_State)
    EVe_SerdesSequencer (const EV_Pgid& pin_def,
			 Action_Code actionCode,
                         const ev_MinorId& minor_id = ev_MinorId::NIL,
                         const char *file = __FILE__,
                         unsigned32 line = __LINE__);
    int32 status;
    int32 currentAddress;
    ev_multi_int state;
    char err_msg[512];

    virtual boolean ParamCheck() const;

private:
    Action_Code Action;
    EV_Pgid PinDef;
    unsigned int symbolLength;
    int32 StartAddress;
    bool  Triggered;
    int32 SubRate;
    ev_RTLS_serdes_disparity Disparity;
    int32 AcqStartAddress;
    int32 AcqSize;
    int32 NumMatchKeys;
    unsigned32 MatchKeyDataLower[4];
    unsigned32 MatchKeyDataUpper[4];
    unsigned32 MatchKeyMaskLower[4];
    unsigned32 MatchKeyMaskUpper[4];
    ev_tpa_num TpaIds;           // all TPAs for pgid
    ev_multi_int32 TPAsPerSite;  // all TPAs for pgid by site
    ETIC_DECLARATIONS(EVe_SerdesSequencer);
};

// these status bits are for internal use only
#define HSIO_WAIT_SEQ_STATUS_SIGNAL_NOT_DETECTED        0x00000001 // signal not detected
#define HSIO_WAIT_SEQ_STATUS_CDR_NOT_LOCKED             0x00000002 // clock data recovery failed
#define HSIO_WAIT_SEQ_STATUS_SYNC_NOT_FOUND             0x00000004 // symbol not locked
#define HSIO_WAIT_SEQ_STATUS_MATCH_NOT_FOUND            0x00000008 // match key not found
#define HSIO_WAIT_SEQ_STATUS_MATCH_NOT_KNOW             0x00000010 // don't know if the match key was found
#define HSIO_WAIT_SEQ_STATUS_ACQUIRE_UNDERFLOW          0x00000020 // acquire FIFO underflowed
#define HSIO_WAIT_SEQ_STATUS_ACQUIRE_COUNT_TOO_SMALL    0x00000040 // acquire count is smaller than what user asked for
#define HSIO_WAIT_SEQ_STATUS_TIMED_OUT                  0x00000080 // play list execution not done

#define HSIO_WAIT_SEQ_STATUS_LODI_ANY_FAULT 		0x00100000 // Lodi protection fault detected, BFAULT, ANY_FAULT
#define HSIO_WAIT_SEQ_STATUS_SDRAM_CPU_FAULT            0x00200000 // write attempted while SDRAM is busy
#define HSIO_WAIT_SEQ_STATUS_TRACK_ERROR                0x00400000 // tracking changes too fast for Lapis
#define HSIO_WAIT_SEQ_STATUS_LAPIS_LOCK_FAILURE	        0x00800000 // Lapis period/frequency lock failure detected, from evHsioTiming onject

// these error code are published to users
#define HSIO_WAIT_SEQ_ERRCODE_SIGNAL_NOT_DETECTED	1   // signal detect error, SERRORST, SD_LAPIS_SIGDET
#define HSIO_WAIT_SEQ_ERRCODE_CDR_NOT_LOCKED		2   // clock data recovery failed, SERRORST, SD_LAPIS_CDRLOCK
#define HSIO_WAIT_SEQ_ERRCODE_SYNC_NOT_FOUND		3   // sync not found, SSYNCFND, SD_SYNC_FOUND
#define HSIO_WAIT_SEQ_ERRCODE_MATCH_NOT_FOUND           4   // match key not found
#define HSIO_WAIT_SEQ_ERRCODE_ACQUIRE_UNDERFLOW		5   // acquire FIFO underflowed
#define HSIO_WAIT_SEQ_ERRCODE_ACQUIRE_COUNT_TOO_SMALL   6   // acquire count is smaller than what user asked for
#define HSIO_WAIT_SEQ_ERRCODE_TIMED_OUT                 7   // play list execution not done

#define HSIO_WAIT_SEQ_ERRCODE_LODI_ANY_FAULT 		20   // Lodi protection fault detected, BFAULT, ANY_FAULT
#define HSIO_WAIT_SEQ_ERRCODE_SD_SDRAM_CPU_FAULT	21   // write attempted while SDRAM is busy, SERRORST, SD_SDRAM_CPU_FAULT
#define HSIO_WAIT_SEQ_ERRCODE_SD_TRACK_ERROR		22   // tracking changes too fast for Lapis, SERRORST, SD_TRACK_ERROR
#define HSIO_WAIT_SEQ_ERRCODE_LAPIS_LOCK_FAILURE	23   // Lapis period/frequency lock failure detected, from evHsioTiming onject

#define HSIO_WAIT_SEQ_ERRCODE_MIXED			99   // combination of different error code detected across sites

class EVe_SerdesSequenceWait : public EVe_BaseEtic {
public:
   
    // Constructor
    EVe_SerdesSequenceWait (const EV_Pgid& pgid,
                            int seg_addr,
                            tr_float_t time_out,
                            bool track,
                            bool sync,
                            bool match,
                            bool acquire,
                            unsigned int acquireLastSymbol,
                            const ev_MinorId& minor_id = ev_MinorId::NIL,
                            const char *file = __FILE__, 
                            unsigned32 line = __LINE__);
    ev_multi_int32 _status;

    virtual boolean ParamCheck() const;

private:
    
    EV_Pgid _pgid; 
    int _segAddr;
    tr_float_t _timeout;
    bool _track;
    bool _sync;
    bool _match;
    bool _acquire;
    unsigned int _acquireLastSymbol;

    ev_tpa_num TpaIds;           // all TPAs for pgid
    ev_multi_int32 TPAsPerSite;  // all TPAs for pgid by site

    ETIC_DECLARATIONS(EVe_SerdesSequenceWait);
};

class EVe_SerdesJitterSet : public EVe_BaseEtic {
public:	
   
    // Constructor
    EVe_SerdesJitterSet( const EV_Pgid& _pgid,
			    ev_RTLS_serdes_jitter_type _jitterType,
			    const ev_multi_int32 & _amplitude,
			    const ev_multi_float & _frequency,
			    const ev_MinorId& minor_id = ev_MinorId::NIL,
			    const char *file = __FILE__, 
			    unsigned32 line = __LINE__); 
    virtual boolean ParamCheck() const;

private:
    
    EV_Pgid _pgid; 
    ev_RTLS_serdes_jitter_type _jitterType;
    ev_multi_int32 _amplitude;
    ev_multi_float _frequency;

    ev_tpa_num TpaIds;           // all TPAs for pgid
    ev_multi_int32 TPAsPerSite;  // all TPAs for pgid by site

    ETIC_DECLARATIONS(EVe_SerdesJitterSet);
};

#if !TPA

bool serdes_sequencer_init (boolean init_sequence,
                            boolean init_waveform,
                            const char *source_file=NULL,
                            unsigned32 line_num=0,
                            boolean param_check = FALSE);


// TX sequencer, Returns true for success
bool ev_start_serdes_sequencer (int32 pgid,
                                int32 start_addr,
                                int32 sdram_start_addr,
                                bool triggered,
                                int32 sub_rate,
                                ev_RTLS_serdes_disparity disparity);

// RX sequencer, Returns true for success
bool ev_start_serdes_sequencer (int32 pgid,
                                int32 start_addr,
                                bool triggered,
                                int32 sub_rate,
                                ev_RTLS_serdes_disparity disparity,
                                int32 acq_start_address,
                                int32 acq_size,
                                int32 num_match_keys,
                                unsigned32 MatchKeyDataLower[4],
                                unsigned32 MatchKeyDataUpper[4],
                                unsigned32 MatchKeyMaskLower[4],
                                unsigned32 MatchKeyMaskUpper[4]);


bool ev_get_serdes_sequence_state(const EV_Pgid &pgid,
                                  char *seq_name,
                                  ev_multi_int &state);

// this function calls the etic
bool ev_wait_serdes_sequence (const EV_Pgid& pgid,
                              int seg_addr,
                              tr_float_t time_out,
                              bool track,
                              bool sync,
                              bool match,
                              bool acquire,
                              unsigned int acquireLastSymbol,
                              ev_multi_int32 &fail_status,
                              const char *source_file = NULL,
                              unsigned32 line_num = 0,
                              boolean param_check = false);
#endif // #if !TPA

#endif          // #ifndef EVE_SERDESSEQUENCER_HXX
