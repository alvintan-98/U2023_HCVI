#ifndef __ExtMicroCode_h__
#define __ExtMicroCode_h__

#include "TsetReference.h"
#include "DataSendControl.h"
#include "DataAcquireControl.h"
#include "AsyncronousSendControl.h"
#include "ControlFlags.h"
#include "InstTriggerCommand.h"
#include "SyncBusCommand.h"
#include "ModeState.h"
#include "FlagState.h"
#include "WaveTypeControl.h"
#include "WaveFormControl.h"
#include "DSPSendControl.h"

#include "VectorLabelList.h"
#include "PatternDll.h"
#include "DDTypes.h"

#include <cstring>


typedef enum
{
    XMC_NONE = 0,
    XMC_TSET,         // TSET Selection;             STEPTECH_DD1
    XMC_DSC,          // Digital Send Control;       STEPTECH_DD1
    XMC_DAC,          // Digital Acquire Control;    STEPTECH_DD1 | MTEST_DUTIO_DD1
    XMC_CFLAG,        // Control Flag;               STEPTECH_DD1 | MTEST_DUTIO_DD1
    XMC_ASRM,         // Asynchronous Receive memory STEPTECH_DD1
    XMC_PDMARM,       //                                            MTEST_DUTIO_DD1
    XMC_INSTR_TRIG,   // Instrument trigger          LTXFX_DD1
    XMC_SYNCBUS_SYNC, 
    XMC_MODE,         // MODE=                       LTXFX_DD1
    XMC_FLAG,         // FLAG=                       LTXFX_DD1
    XMC_WTC,          // <wavetypename>=             LTXFX_DD1
    XMC_WFC,          // laddr|lcntr                 LTXFX_DD1
    XMC_DSPC,           // INIT - dsp send support    LTXFX_DD1
    XMC_MAXTYPE       // Leave Last
} XMCType;

typedef union {
    TsetReference          *tset;
    DataAcquireControl     *dac;
    DataSendControl        *dsc;
    ControlFlags           *control;
    AsyncronousSendControl *asrm;
    InstTriggerCommand     *itc;
    SyncBusCommand         *sbc;
    ModeState              *ms;
    FlagState              *fs;
    WaveTypeControl        *wtc;
    WaveFormControl        *wfc;
    DSPSendControl         *dspc;
} XMCOption;

class PatternExport ExtMicroCode : public Dlink
{
public:

    // copy;
    ExtMicroCode(const ExtMicroCode &xm);
    // XMC_CFLAG;
    // XMC_MODE;
    // XMC_FLAG;
    ExtMicroCode(XMCType type, unsigned int bits);

    // XMC_INSTR_TRIG;
    // XMC_SYNCBUS_SYNC
    ExtMicroCode(XMCType type, const ChannelMapList *cml);

    ExtMicroCode(const WaveTypeControl &wtc);

    ExtMicroCode(const WaveFormControl &wfc);

    // XMC_DSPC;
    ExtMicroCode(unsigned int dspSegmentID);


    // Load from binary file;
    ExtMicroCode(istream *in,
		 MsgList *ml);

    // parse from ascii;
    ExtMicroCode(char                 **line,
		 MsgList               *ml,
		 const PatternHeader   *ph,
		 const SourceFile      *sf = (const SourceFile *)0,
		 const SourceLine      *sl = (const SourceLine *)0);

    ~ExtMicroCode();

    XMCType      Type       (void) const;

    unsigned int GetControlBits(void) const; // if Type == XMC_CFLAG;

    const char   *GetTsetName   (void) const; // if Type == XMC_TSET;

    WaveTypeOpcode  GetWaveTypeOpcode (void) const; // if Type == WMC_WTC;


    bool          SameExtMicroCode(const ExtMicroCode &xmc) const;

    bool          operator==      (const ExtMicroCode &xmc) const;
    bool          operator!=      (const ExtMicroCode &xmc) const;

    ExtMicroCode &operator=      (const ExtMicroCode &xmc);

private:

    void Init(void) 
	{ 
	    m_type       = XMC_NONE; 
	    memset(&m_option, 0, sizeof(m_option));
	}

    XMCType       m_type;
    XMCOption     m_option;

};

#endif


/** EMACS **
 * Local variables:
 * mode: c++
 * c-basic-offset: 4
 * End:
 */
