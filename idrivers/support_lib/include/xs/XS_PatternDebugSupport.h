#ifndef XS_PATTERN_DEBUG_SUPPORT_HXX
#define XS_PATTERN_DEBUG_SUPPORT_HXX

    
//  #include <etic/BaseEtic.hxx>
//  #include <etic/EVe_Utilities.hxx>
// #include <Multisite.hxx>
#include <Pgid.hxx>
#include <mtplib/mtp_endian.hxx>
#include <Vx6_Attr.hxx>

#ifndef EV_SEGMENT_HXX
#include <Segments.hxx>
#endif

#ifndef UTLMODELINTERFACE_H
#include "UTL_ModelInterface.h"
#endif

#ifndef PIN_SUPPORT_H
#include <dev/PinSupport.h>
#endif

enum ev_AliasMode {
    ev_NormalAlias       = 1,
    ev_DSPAliasNoInc     = 2,
    ev_DSPAliasInc       = 3,
    ev_RegSendAliasNoInv = 4,
    ev_RegSendAliasInv   = 5
};

/* ***************************************************************************** */
/* Commn structures used by tpa to send pattern log, timing and fail info to evtc*/
/* ***************************************************************************** */

#define EVe_MSD_DEBUG_MAX_BUFF_SIZE		32
#define EVe_MSD_DEBUG_BUFF_MASK			(EVe_MSD_DEBUG_MAX_BUFF_SIZE-1)


enum EVe_MsdDataType {
    EVE_MSD_INVALID             = 0x0,
    EVE_MSD_PERIOD_INFO		= 0x1,
    EVE_MSD_CYCLE_GLOBAL_INFO	= 0x2,
    EVE_MSD_CYCLE_PIN_INFO	= 0x4,
    EVE_MSD_TIMING_INFO		= 0x8,
    EVE_MSD_EXEC_INFO		= 0x10
};



/* ************************************************************** */

class XS_PatternDebugSupport {
 public:
    enum DebugStatus {
	NoErrors        = 0x0,
	SetupError	= 0x1
    };
    enum DebugCommand {
	DoNothing	= 0x0,
	ExecPattern	= 0x1,
	CollectData	= 0x2,
	ExecMsdiPat     = 0x8,
	DoMsdiAll       = (ExecMsdiPat | CollectData),
	DoAll		= (ExecPattern | CollectData)
    };

    // constructor for executing pattern used by pattern debug and capture
    XS_PatternDebugSupport (const utl_IPinML& pins,
			    int site,
			    int segid,
			    int start_cycle,
			    int stop_cycle,
			    int nfails,
			    int nexecs,
			    int ignore_count,
			    int stop_on_count,
			    int object_id,
			    int tool_type,
			    bool keep_alive,
			    DebugCommand comm,
			    UTL_PDFailsStruct *fail_rec,
			    boolean *abort_flag = NULL);

    // constructor for collecting fails
    XS_PatternDebugSupport (const utl_IPinML& pins,
			    int site,
			    int segid,
			    int nfails,
			    int object_id,
			    int tool_type,
			    bool keep_alive,
			    DebugCommand comm,
			    UTL_PDFailsStruct *fail_rec,
			    boolean *abort_flag = NULL);

    void CollectHWData() const;
    void ObtainLogInfo() const;
    void ProcessStatus();			/* generate the exec status strings */
    void Execute();



 private:
    /* User container variables */
    const utl_IPinML& Pins;
    int Site;
    int SegId;				/* Hardware SegId */
    bool KeepAlive;			/* true - indicates that the current pattern exec will end in KAP */
    boolean RunToEnd;			/* true indicates that the pattern should not stop on fail */
    unsigned32 StopOn;			/* Currently supports StopOnCount only */
    unsigned32 IgnoreFail;		/* Currently supports IgnoreFailCount only */
    DebugCommand Command;
    UTL_PDFailsStruct *FailRec;
    int ObjectId;
    int ToolType;
    boolean Abort;
    boolean Done;
    unsigned32 NFails;		/* number of fails to collect */
    unsigned32 NExecs;		/* pattern execution limit set by the user */
    DebugStatus Status;
    int32 StartLogPosition;		/* -1 means capture last 1k cycles */
    boolean StartLogPositionIsAddr;	/* TRUE - indicates that StartLogPosition is an addr */
    int StartCycle;
    int StopCycle;
       

    boolean *AbortFlag;	/* caller's abort flag */

    /* Internal variables, don't make these too big! */
    /* Communication variables */
    
    

    void SetupPatDebugExecute(int32 nexecs);
    void SetupCaptureExecute(int32 nexecs);
    boolean CollectLogInfo(const VIntArray &);
    
    void SetStatus (int bits);
    void ResetStatus (int bits);
};


boolean utl_msdi_debug_execution (int segid,
				  int site, 
				  int object_id,
				  int tool_type,
				  int start_cycle,
				  int stop_cycle,
				  int nfails,
				  int nexecs,
				  int ignore_count,
				  int stop_on_count,
				  const utl_IPinML& pins,
				  UTL_PDFailsStruct *fail_rec, 
				  boolean *abort_flag = NULL);

boolean utl_msdi_debug_collectdata (int segid,
				    int site, 
				    int object_id,
				    int tool_type,
				    int nfails,
				    const utl_IPinML& pins,
				    UTL_PDFailsStruct *fail_rec, 
				    boolean *abort_flag = NULL);


struct evD_register_seg_storage_t {
    reg_names reg;
    int32 value[ev_MaxSegment];
};


#endif /* XS_PATTERN_DEBUG_SUPPORT_HXX */




