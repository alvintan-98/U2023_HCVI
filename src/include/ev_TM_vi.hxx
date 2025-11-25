// File Name:  ev_TM_vi.hxx
// Author   : Son Tran
// Date     : 08/01/2004

#ifndef EV_TM_VI_HXX
#define EV_TM_VI_HXX

#include <stdio.h>
#include <evPin.hxx>

#define MAX_OVI_CHAN   640
#define MAX_VI16_CHAN  1216
#define MAX_VI16B_CHAN 1216
#define MAX_HCOVI_CHAN 640

#define ev_FIRST_VI    FIRST_OVI

#define SEQ_TARGET_V_VALID             1
#define SEQ_TARGET_STEP_SIZE_VALID     2
#define SEQ_TARGET_STEP_DELAY_VALID    4

#define SEQ_SETUP_VALID                3   

#define ev_VI_SeqExecAbort 0x00000001   
#define ev_VI_Seq          0x00000002   

//put these constants here for now, move to tester_config later on - NEED_REPLACE
const int FX1_PINS_PER_QUAD   = 128;
const int MAX_CPMU            = 4;
const int MAX_SSBA_SOLT       = 4;
const int MAX_VI              = 1024;

////////////////////////////////////

/*
*  Structures for supporting software power sequence operation.
*/

struct VI_POWER_TARGET{
        int          slot;               /* cage slot */
        int          chan;               /* instrument chan */
        float32      val;                /* the target voltage we are stepping to */
        float32      step_size;          /* step size (positive number) for each step */
        float32      step_delay;         /* delay in seconds to be applied after every step */
};

struct VI_POWER_SEQ{
        VI_POWER_TARGET    target;
        unsigned32         valid;        /* valid flags for current_v, step_size, and step_delay */
        int                pin;          /* this variable is to keep track of channels that belong
                                          * to the same pin.
                                          */
        evTestCh   ev_chan;              /* envision enum  channel */
        BOOL       done;
};

typedef struct {
        //this is used to keep pin/pingroup for each column.
        int pins[MAX_VI]; 
        int count;                                    
}EXEC_ORDER; 

enum ev_VIAction
{
    VI_SET,
    VI_SET_AND_MEASURE,
    VI_MULTI_SET,
    VI_MULTI_SET_AND_MEASURE,
    VI_GET_SETTINGS
};

struct ev_VISettings{

    enum ev_VIMode {
        VOLTAGE,
        CURRENT
    }ForceMode, MeasMode; // Force mode, Measure mode - current or voltage

    float    ForceValue;  // Voltage or current to force
    float    ForceRange;  // Force voltage or current range
    float    ClampMin;    // Minimum current or voltage clamp
    float    ClampMax;    // Maximum current or voltage clamp
    float    ClampRange;  // Clamp range, if applicable
    float    MeasRange;   // Measurement range
    int      MeasAverage; // Number of samples to average  

    //delays
    float    MeasDelay;   // Delay before the measurement
    float    MeasPeriod;  // Measure between consecutive samples

    // compensation
    float    CapValue;
    float    CompIRange;
    float    Gain;
    float    TimeConst;

    // parallel power supplies
    enum ev_VIParallelMode{ 
        CONNECT_PARALLEL, 
        DISCONNECT_PARALLEL 
    }ParallelMode; 

    struct ev_VIParallelData{ 
        unsigned int SlaveChans[32];   // instrument channels, should be the same slot as the master 
        unsigned short ChanNum;        // number of slave channels 
    }ParallelData; 

    enum ev_VIGate {
        GATE_OFF,
        GATE_ON
    }Gate;

    enum ev_VIConnectMode {
        LOCAL,
        REMOTE,
        VOLTMETER,
        REMOTE_HIZ,
        DISCONNECTED
    }ConnectMode;

    enum ev_VIAbusMode {
        ABUS_OFF,           // Disconnect from the Analog Bus
        ABUS_ON             // Connect force/sence to Abus 1/2 for
                            // board channel 1 and to Abus 3/4 for 
                            // board channel 2
    }AbusMode;

    enum ev_VISwitchMode {
        GATE_SWITCH,
        HOT_SWITCH
    }SwitchMode;

    
    enum ev_VIBandwidth {
        LOW_BANDWIDTH,
        HIGH_BANDWIDTH
    }Bandwidth;

    void Init();
    ev_VISettings();
};



class ev_VI_TM
{

public:
    ev_VI_TM();
    static boolean ValidVI(int chan){return (ValidOVI(chan) || ValidVI16(chan) || ValidVI16B(chan)|| ValidHCOVI(chan));}
    static boolean ValidOVI(int chan);
    static boolean ValidVI16(int chan);
    static boolean ValidVI16B(int chan);
    static boolean ValidHCOVI(int chan);
    static unsigned short GetOVIChan(int chan);
    static unsigned short GetVI16Chan(int chan);
    static unsigned short GetVI16BChan(int chan);
    static unsigned short GetHCOVIChan(int chan);
    static int GetFirstOVIChan();
    static void SetupVIChannels(int pinGroup);
    static void ResetPowerSupplies(int pins);
    //power sequencing methods
    void ForceSeqVoltage(evTestCh ev_chan, float value,int32 instance);
    void SeqStepSize(evTestCh ev_chan,float value,int32 instance);
    void SeqStepDelay(evTestCh ev_chan,float value,int32 instance);
    void SeqTrigger();
    void SetFlag (unsigned int bits) { Flags |= bits; }


private:
    static VI_POWER_SEQ ViSeq[MAX_VI]; 
    static int chan_num;
    static EXEC_ORDER   ViExecOrder; //Columns execution order
    void InitSWSequence();
    unsigned32 Flags;
};

int ev_vi_action_execute(evTestCh *chan_list, unsigned short chan_num, ev_VIAction action, 
                         ev_VISettings *settings, float *measurement, boolean wait = TRUE);
int32 ev_get_testheadtype( );
#endif


