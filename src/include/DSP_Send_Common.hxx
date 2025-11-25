//////////////////////////////////////////////////////////////////////
//             Copyright 2001, LTX Corporation, Westwood, MA
//
// DSP_Send_Common.hxx  --  
//
// This file defines some common constants used by DSP Send 3GL+
//////////////////////////////////////////////////////////////////////
#ifndef DSP_SEND_COMMON_HXX
#define DSP_SEND_COMMON_HXX


#define DSP_SEND_NONE       0    //no DSP Send usage
#define DSP_SEND_STRB_HOLD  1    //has DSP Send strobe / hold
#define DSP_SEND_STRB_INCR  2    //has DSP Send strobe / incr
//#define DSP_SEND_SELECT     3    //has DSP Send select

//enum type of DSP Send 3GL+ data pattern compile error
typedef enum DSP_Send_Comp_Error
{
    NO_DSP_PIN = 0,   	//pin is not presented
    NO_DSP_SEND,      	//pin has no DSP Send usage
    NOT_DSP_STRB_HLD,   //should be strobe and hold, not strobe and increment
    NOT_DSP_STRB_INC, 	//should be strobe and increment, not strobe and hold
    DIFF_DSP_PGID,    	//pin group(include order) different
    NEED_MORE_DSP_PINS, //pins are not complete
    STRB_SEL_SAME_VEC,  // strobe and select on same vector not allowed
    STRB_PREV_VEC_SEL,  // strobe on previous vector from select not allowed
    SEL_PREV_VEC_STRB,  // select on previous vector from strobe not allowed
    DVM_DSP_MODE_ERROR, //DVM mode error
    SEG_LOOKUP_ERROR,   // Error looking up the number of cycles between the init and strobe.
    LAST_DSP_SEND_ERROR
} DSP_SEND_COMP_ERROR;

//the error recording stuff can take a lot of memory(if there are a lot of
//errors) because we want to make it user friendly(i.e. give user as much
//information as possible)

//this is a simple struct that record an error
typedef struct DSP_Send_error
{
    int vector;  //which vector
    int check_pin; //the pin I'm checking now(pin group id)
    int error_pin; //the pin that has error while checking against 'check_pin'
} DSP_Send_Error;

//Pattern DSP Send 3GL+ data compile error reporting mechanism
class DspSendCompilerErrMgr
{
private:
    //record number of errors for each type
    int NumErrors[LAST_DSP_SEND_ERROR];
    //memory allocated for each error type
    int NumErrMem[LAST_DSP_SEND_ERROR];
    //the errors, indexed by error type
    DSP_Send_Error *DspSendErrors[LAST_DSP_SEND_ERROR];
    int ReallocSize;
    static int PipelineSize;
public:
    DspSendCompilerErrMgr(int resize = 10);
    ~DspSendCompilerErrMgr();
    int GetNumErrors(DSP_SEND_COMP_ERROR type) const;
    void ResetError();
    static void SetPipelineSize (int pipeline_size) { PipelineSize = pipeline_size; }
    static int GetPipelineSize () { return PipelineSize; }

};


inline int DspSendCompilerErrMgr::
GetNumErrors(DSP_SEND_COMP_ERROR type) const
    {
    return NumErrors[type];
    }

//
// Local Variables:
// c-file-style: "ltx"
// End:
//
#endif

