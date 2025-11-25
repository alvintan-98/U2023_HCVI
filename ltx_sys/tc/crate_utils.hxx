//////////////////////////////////////////////////////////////////////
//             Copyright 2004, LTX Corporation, Westwood, MA
//
// Author: Yufeng Xiong
// crate_utils.hxx  --  
// 
//////////////////////////////////////////////////////////////////////
#ifndef CRATE_UTILS_HXX
#define CRATE_UTILS_HXX


#define  MAX_NUM_BOARDS 1024
#define  IMMED   0x80000000
#define  OLD_TH_CRATE 16

#ifdef UNUSED_CADENCE
extern void get_eeprom_by_crate_slot ( DSP_HDR *msg );
#endif // UNUSED_CADENCE
#ifdef UNUSED_CADENCE
extern void call_get_socket_adapter ( DSP_HDR *msg );
#endif // UNUSED_CADENCE

//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

