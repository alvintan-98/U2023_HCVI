/*
**  dpro4_emu_disp.hxx
**
**  Copyright 7/2002  LTX Corp
**
**  Created by Bryon Daly
**
*/

#ifndef DPRO4EMUDISP_HXX
#define DPRO4EMUDISP_HXX

#if defined(TMS) && !defined(TMS_SIM)
#include <semLib.h>
#endif
#include <tms/dpro_compiler.h>
#include <tms/DPRO_FunctionPackets.hxx>


#define NUM_DPRO4_CHANS     4
#define MAX_CAPTS          15

#define MAX_Q_DATA     262144


//typedef struct data_buffer
//    {
//    struct data_buffer *pNext;
//    struct data_buffer *pPrev;
//    LWORD size;  // size of buf in elements
//    WORD *buf;
//    } DATA_BUFFER;


typedef struct capture_queue
    {
    LWORD capt_start[MAX_CAPTS];
    LWORD capt_end[MAX_CAPTS];
    LWORD capt_size[MAX_CAPTS];
    LWORD capt_wrap_size[MAX_CAPTS];
    LWORD total_size;
#if defined(TMS) && !defined(TMS_SIM)
    SEM_ID semMutex;
#endif
    WORD end_ct;
    WORD idx_head;
    WORD idx_tail;
    WORD *data;
    } CAPTURE_QUEUE;


typedef struct dpro4_emu_chan_state
    {
    PtrDproPG pingroup;         // pointer to pingroup structure

    WORD *pinlist;              // which digital pins are connected to this channel
    WORD numPins;               // number of pins in pinlist

    WORD wordSize;              //  number of bits in a word for serial captures

    BOOL active_chan;           // is this channel connected to digital pins?

    BOOL histogram;             //  TRUE if histogram mode, else capture

    BOOL retry_connect;  // unable to find pg at conn time; retry connecting again at pattern exec time
    //WORD captbank;              // which dpro bank is this capture on?
    //WORD captchan;              // Is this capture site on chan A or B?
    //WORD captsetrng;            // are the pins for this capture in upper or lower group of 64?

    //BOOL        running;            //  TRUE if Capture is prepared else FALSE
    //BOOL        dataCollected;      //  flag = TRUE when data had been read into var

    //int         download_length;    // total number of samples in capture/histogram
    //int         read_size;          // set to be num samples read in download
    //int         cur_total_samples;  // running total of samples read for histograms
    //boolean    histogram_complete; // true if the histogram has completed its sampling
    //boolean    alt_bank;           // Do we expect data from alternate bank?
    ev_DPRO_CaptureMode captmode;    // Serial or parallel?
    ev_DPRO_CollectMode orientation; // LSB or MSB first?

    CAPTURE_QUEUE data_queue;
    } DPRO4_EMU_CHAN_STATE;


typedef struct dpro4_emu_chan_hw_info
    {
    WORD address_cont;       // 0 = A side, 2 = B side 
    WORD data_cont;          // 0 = DataC0, 1 = DataC1

    WORD instance;           // instance number used by hw setup routine

    WORD mempos;             // DPRO_LOWER_HALF_CMEM or DPRO_UPPER_HALF_CMEM
    LWORD memory_address[2]; // offset data in capture mems
    } DPRO4_EMU_CHAN_HW_INFO;


void dpro4_emu_dispatch(WORD cmd);
boolean dpro4_emu_retry_connect(evt_TMSActionPacket &rplyPkt);
int dpro4_emu_setup_hw(WORD hw_setup_flag);
// const char *dpro4_emu_command_name(LWORD cmd);
WORD chan2local_chan(WORD channel);
PtrDproPG findPinGroup(WORD num_pins, WORD *pinlist);
void dump_pins(WORD num_pins, WORD *pinlist);
boolean push_capture(WORD loc_chan, LWORD n_elems, WORD &capt_idx);
boolean pop_capture(WORD loc_chan, WORD &capt_idx);
void show_capture_queue(WORD loc_chan);
void init_capture_queue(CAPTURE_QUEUE *pCQ);


extern DPRO4_EMU_CHAN_STATE dpro4_emu_state[NUM_DPRO4_CHANS+1];      // loc_chans 1..4, ignore 0
extern DPRO4_EMU_CHAN_HW_INFO dpro4_emu_hw_info[NUM_DPRO4_CHANS+1];  // loc_chans 1..4, ignore 0
extern boolean need_connect_retry;  // do we need to retry to do any connections at pattern exec time?


#endif  /* DPRO4EMUDISP_HXX */
