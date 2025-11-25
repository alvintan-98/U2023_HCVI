#pragma once
//
// HsioDcvLibrary.hxx
// Kurt R. Bunce
// Oct 5, 2009
//
// A place for the small stuff to avoid adding to the clutter of soft links
//

#include <map>
#include "dcvTask.hxx"
#include "diags/x_series/common/test_methods/diagTestUtils.hxx"
#include "include/rtts_stubs.h"

#define HSIO_INST_LANE_QTY 8
#define HSIO_INST_PIN_QTY (HSIO_INST_LANE_QTY * 4)
#define MAX_SYS_HSIO_QTY HSIO_MAX_PHYSICAL_INSTRUMENTS_PER_SYSTEM
#define MAX_HSIO_SYS_LANE_QTY (HSIO_INST_LANE_QTY * MAX_SYS_HSIO_QTY)
#define MAX_TESTER_PINS_ARRAYSIZE_HSIO 2048 //on DMDx there is a possible of 40 slots*32Channels. 2048 should be good enough.

extern int UTL_GetFirstHsioResource ();
extern int UTL_GetLastHsioResource ();

typedef enum { RX_ONLY, TX_ONLY, RX_N_TX } SerDesIO ;

class HsioPinGroupFilter
{
    EV_Pgid m_pg;
    int m_mask;
    typedef std::map<int, EV_Pgid> pg_map;
    pg_map m_wire;
    static pg_map m_tch;
public:
    static EV_Pgid ToPin (int tcn);
	HsioPinGroupFilter(EV_Pgid source, int granularity);
	~HsioPinGroupFilter(void);
	EV_Pgid DlogGroup (void) {return m_pg;};
	EV_Pgid ForceWire(int wire);
};
int hsioTcn2wire (int tcn);
int hsioTcn2slot (int tcn);

bool HsioDcvPoll (reg_names reg, EV_Pgid pin, int mask, int expect, double timeout, const char *msg);

/* 	                                                    hsioCard#   hsioInstPin#    hsioChan#
	  P13  : TH_HSIO    	    974-1253-00-AA-? -opt -hsio    0      0..31			12045..12076
	  P21  : TH_HSIO    	    974-1253-00-AA-? -opt -hsio    1     32..63         12077..12108
	  P45  : TH_HSIO    	    974-1253-00-AA-? -opt -hsio    2     64..95         12109..12140
	  P53  : TH_HSIO    	    974-1253-00-AA-? -opt -hsio    3     96..127        12141..12172
	  P77  : TH_HSIO    	    974-1253-00-AA-? -opt -hsio    4    128..159        12169..12204
	  P85  : TH_HSIO    	    974-1253-00-AA-? -opt -hsio    5    160..191        12205..12236
	  P109 : TH_HSIO    	    974-1253-00-AA-? -opt -hsio    6    192..223        12237..12268
	  P117 : TH_HSIO    	    974-1253-00-AA-? -opt -hsio    7    224..255        12269..12300
*/

enum RegFormatType
{
   REGFMT02,
   REGFMT04,
   REGFMT08,
   REGFMT16,
   REGFMT32,
};

#define BPEST_ANY_BUSY                 0x80000000
#define BPEST_BI_CPU_FIFO_NOT_EMPTY    0x800
#define BPEST_BI_DUT_SITE_ON           0x400
#define BPEST_BI_PMU_BUSY              0x200
#define BPEST_RC_DDS_BUSY              0x80
#define BPEST_SD_BUSY                  0x20
#define BPEST_BI_ADC_MUX_BUSY          0x10
#define BPEST_BI_ADC_BUSY              0x8
#define BPEST_BI_DAC_BUSY              0x4
#define BPEST_BI_CAL_RLY_BUSY          0x2
#define BPEST_BI_DUT_RLY_BUSY          0x1


// return true if 0,1,4,5,8,9,..
bool isDriverChannel(int32 hsioChan);

// if the channel is the first channel in this fmt then return true
bool isFirstChannelFmt(int32 hsioChan, RegFormatType fmt);

// input: hsioChan (from 12045 to 12300)
// return: pin number on the Card (from 0-31)
int getPinNumberOnCard(int32 hsioChan);

// return Slot 0~8
int getHsioCardNum(int instance);


// return: the acual digital slot number. (13,21,45,53..117)
int getDigitalSlotNum(int32 hsioChan);

// return true if the reg is found.
// get the register name string and the mask.
boolean getReginfo(reg_names reg, char *regName_str, int32 *mask , int32 *wr_protect_bits);

// return 0..255
int getChanNum(int32 hsioChan);


// Input: Slot Number, (channel number, 0~31), pointer to data array, Start Index, length of data.
bool BurstReadSDRAM(unsigned int slot, unsigned int ch, STEPREG * burstData, unsigned int StartIndx, unsigned int dataLen, EV_Pgid currPinId);

//It does the polling for BPEST reg
// return true if not timeouts.
boolean waitForBpestBusy(EV_Pgid currPinId, int32 BusyMsk);

// Use this function for A/D readings whenever the A/D is not connected to a Pluto Measure pin.
double HsioAdcInputVoltage (EV_Pgid ch, int samples = 1000);

// given expected and actual 10 bits symbol and the symbol number.
// return a string of the list of the bits that does not mismatch.
boolean getBadBits( unsigned int expected, unsigned int actual, int symbolNum, int chan, char *dlogStr);


// this function sets up the trigger per line per receiveSelect.
// There is a total of 8 lines and 2 different receive select..The recvSel can be 1 or 2
// This function does only one line/ one path at a time.
boolean setHsioTrigger(int slot, int line, int recvSel, evPinIterator pinInfoBySD, SerDesIO dir );

//Enable/Disable trigger line from launching the SD
void toggleTriggerLine(int slot, int recvSel, evPinIterator pinInfoBySD, SerDesIO dir, bool enable);

// SPR168347
// Generate the SSBA trigger on the specific line
boolean GenerateTrig(int slot, int line, int recvSel, evPinIterator pinInfoBySD, SerDesIO dir, int BibbLine=-1);

boolean setDefaultCal(int tcn);
boolean isPhxTH(void);

boolean setDefaultCal(int tcn);
boolean isPhxTH(void);

// Get selected pins from SMC+. DiagSupportLib can't have any enVision/UTL
// code in it so GetTaskTestPins returns an int. We need to cast the returned
// int back into a Pgid
EV_Pgid dcvGetPinList(void);

//
// common stuff shared between different tasks from HsioKrbLibrary.hxx
//

class DlogIdCounter
{
    struct Item
    {
        UINT cur, inc;
        std::string sub;
    } stack[10], *ptr;
    UINT dl_inc, last_inc;
    // bool used;
    void LogTitle (const char *title);
    void GoodTop (void);
public:
    bool LogPass (void);
    // dlg is the amount the test ID increments for every data log
    // inc is the number of dlg units we step for calls to step title.
    DlogIdCounter (UINT inc, UINT dlg);
    void FirstTitle (const char *title);
    void StepTitle (const char *title);
    // Push title causes step title to generate subtitles.  inc is the number of dlog units to step
    void PushTitle (const char *title, UINT inc);
    void PopTitle (void);
    // void RestartTitle(void);
    // Tid returns a value to be used as a test ID.  The return value increments with each call.
    int Tid (void);
    // Inc and Current let us replace the int returned by Tid with a reference so that we can recover our subtitles
    DlogIdCounter &Inc(void);
    int Current (void);
    // Headings does nothing unless we are data logging fails only.
    // When it figures out that it needs to, it outputs the subtitles that have accumulated.
    void Headings (tr_float_t value, tr_float_t lim1, tr_float_t lim2);
};

// from_dcv_controller *fill_out
//     (const char *title, DcvRoutineTypes routine, int shift,
//      DiagRegistry reg[], int BPoint, evc_Pgid cpg);

class dcvTaskSetup: public from_dcv_controller
{
    void init (DiagRegistry reg[], evc_Pgid cpg);
public:
    iterList m_list;
    EV_Pgid m_pg;
    dcvTaskSetup
        (DiagRegistry reg[], evc_Pgid cpg, DcvRoutineTypes routine);
    dcvTaskSetup (DiagRegistry reg[], evc_Pgid cpg);
    virtual ~dcvTaskSetup(void);
    // stuff from constructors of derived classes
    dcvTaskSetup *finish(std::string title, DcvRoutineTypes routine);
    dcvTaskSetup *finish(std::string title);
    void set_TCN_list(EV_Pgid pg);
};
class DcvResultConverter: public DCV::DiagCriteriaInt
{
public:
    DcvStatus result(void);
    DcvResultConverter (void);
    virtual ~DcvResultConverter (void);
};
//
// Set or clear the cal inhibit bits.  Cal registers can be written when the bit is set
// without triggering updates.  When the bit is clear, this function polls the applicable busy
// bits.  The return value is false if a timeout occured.
//
bool HsioCalInhibit (EV_Pgid pg, bool inh);
int dcv_load_hsio_cal (bool defaultCal );  //true gets default cal...
void XS_N_EVe_VerifyPinGroup(EV_Pgid pg);

double measure_serdes_current_ppmuV2( const EV_Pgid       &pin_def,
													float                i_range,
													int32                 averages,
													ev_RTLS_on_off        state,
													ev_RTLS_meas_method   method,
													float            delay );