#ifndef VX6_ATTR_HXX
#define VX6_ATTR_HXX

/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

        Module: Vx6_Attr.hxx

        Created: Ravi Kant  12/8/2003

        Bugs:

        Limitations & Side effects:

        Coding and Maintenance Information:

	The same attribute is used for both SVM and DVM operations. There 
	are no difference waveform-wise between the two modes of operations.
	Within this Vx6 Attribute, there is a 1 bit field (Execution_mode) for 
	differentiating between whether this attribute is used in SVM or DVM
	context.

 ***************************************************************************/

#include <TS_Attr.hxx>
#include <stage_dependencies.h>
#include <byteswap.h>

#if defined(PHASE_EXEC_LIB) || defined(PHASE_EV_LIB) || defined(PHASE_TM) || defined(PHASE_EXEC_TOOLS) || defined(PHASE_EV_TOOLS) || defined(PHASE_BUILD_PREP)
 /* These are not available on TPA */
#include "include/Vx6_AttrTable.hxx"
#include <Vx6_TranslationTable.hxx>
#endif

/*******************************************************************************
		Vx6_Attr 
 *******************************************************************************/
class Vx6_Attr {
    public:
	enum Cmp_enable 	{ Con, MaskActive, MaskFloat, SS_Clk, DDSS_Clk, SS_DDR, DDSS_DDR, SS_SDR_Rise, SS_SDR_Fall, Coff };
	enum Drv_enable 	{ Doff, Don, DenableSpare, Aclock };
	enum Data_enable 	{ Drlow, Drhigh };
	enum Mux_mode 		{ Nonmuxed, Muxed, QuadMuxed };
   enum Load_mode 		{ Lnorm, Loff, Lon, Dlow, Pull_down, Dhigh, Pull_up, ZRTD_Pull_down, ZRTD_Pull_up, PDownNoLoad, PUpNoLoad, LVtt, LHVtt };
        enum Pat_sel            { Cpm, Dpm, Apg, PatId }; // used by wfcompiler as a status flag only
	enum Execution_mode	{ SVM, DVM };
        enum HighFreq_mode      { HFMNorm, DMM, TMM, QMM };
        enum Hiper_mode         { HNorm, DDiff, DLoV, DVLDiff };
	enum CmpDiff_mode       { CNoDiff, CDiff };
        enum Driver_mode        { HVMode, LVMode, LVHighSpeed, ReLatch_Clk, ReLatch_DDR };
        enum DnRn_mode          { D4R0, D3R1, D2R2, D3R1b };
        enum Timing_mode        { Norm, Ignore, Emr };

	enum DS_io_compatible	{ NO_IO, ANRZ, ARZ, FRZ, DROFF };
        enum Direction		{ DontCare = 0x0,
				  In       = 0x1,
				  Out      = 0x2,
				  InOut    = In | Out };  // used by wfcapture

	/* 
	 * Changing the following enums require corresponding changes in Vx6_AttrTable.cxx. In addition,
	 * 1) there is a conflict_check array in Vx6_TranslationTable.cxx which uses these enums as index,
	 * 2) there is an ExtendedWindow 2D array in Vx6_TranslationTable that uses the compare events.
	 * 3) There are 2D arrays in Vx6_WFCompiler.h that uses the following enums as index into the second dimension.
	 *    These arrays are used during dynamic marker generation for retrieving pseudo register (Vx6_WFCompilerLTS.cxx).
	 */

	/* 
	 * This forms the majors in the translation table, there are a total of 13X13X13X13 combinations
	 * for the 13 events for the 4 Drive markers.
	 */
	enum DrvEvents		{ NoAction, Low, High, Off, On, OnLow, OnHigh,
				  Data, OnData, DataNot, OnDataNot, HighIfOne, LowIfZero };
	/*
	 * Find a major slot for sync clocks. Utilize the holes in the DriveMajor. See Vx6_Attr::DriveMajor ()
	 * and class scoped enumeration in Vx6_TranslationTable.hxx.
	 */
	enum SyncClockMajor	{ SingleSyncMajor = LowIfZero + 1, DualSyncMajor = LowIfZero + 2 };
	/* 
	 * This forms the majors in the translation table, there are a total of 14X14X14X14 combinations
	 * for the 14 events for the 4 compare markers (although several are filtered out since only TG1/2 
         * can be used for CT1 and TG2/4 can be used for CT2). The TGENY uses a formated window open and
         * a generic window close; i.e. it matches the WFCell user model.
	 */

        /* A note here: In DPRO 3GL+ programming model, we need 4 more compare events, but we only have 5
         * bits for TG1/2/3/4, since they can all be used for drive/sync/compare. We already have 29 events,
         * so we can add at most 3 events, this is the same situation as in Vx500. In Vx500, we are forced
         * to use only two of them although we defined 4, which is ok because there can be only one capture
         * in a cycle and the 0/1 data in a capture waveform cell means opposite compare anyway. For Vx6,
         * we may have to adopt the same solution, but it is a little bit different because it can have upto
         * 4 captures in a cycle, which we can assign 'capture data/capture invert data/capture window/capture
         * invert window independently for the 4 markers. If we limited to 2 events, it's a limitation but is
         * not a big deal. Fortunately there's an ongoing project to expand the size of attribute(and
         * transmajorid/minorid too). We'll revisit this code when that is done. - yux 10/12/2001
         */
        /* Now DeNot and DwNot are not used, so we have totally 31 events, which can fit into 5 bits, and we have
         * total 16 compare events, which fits into 4 bits(4 x 4 markers = 16 bits, which is the size of
         * transmajorId)
         */
 	enum CmpEvents		{ CmpNoAction = 16,
				  Win, 					// close window
				  CwValid, CwFloat, CwLow, CwHigh, 	// open windows, for aiding in applying cal factors
				  CeFloat, CeLow, CeHigh, CeValid,	// edge strobes
				  CwData, CeData, CeDataNot, 
				  CeHighIfOne, CeLowIfZero,
                                  CeDataHold, CeLowHold, CeHighHold,    // used in translation table
                                  De, Dw, DeNot, DwNot,                 // note the last two are not used now
				  WinValid, WinFloat, WinLow, WinHigh}; // various close window states, used only for generating pseudo register in wfcompiler

	enum CmpIndex		{ FirstCompareEvent = CmpNoAction,
				  LastCompareEvent =  Dw,
                                  DproStart = De,
                                  DproEnd = DwNot,
                                  LargestDefinedCompareEvent = WinHigh };

	    struct _s_{
							/* Marker Events Attributes	 */
		BITFIELD5(
		    unsigned tgd1               : 5,    /* 13 drive, 2 sync, total = 15 events */
		    unsigned tgd2               : 5,
		    unsigned tgd3               : 5,
		    unsigned tgd4               : 5,
		    unsigned spare0             : 12
		)
		
		/* 32 bit boundary */
							/* Low Speed Attributes	 */
		BITFIELD16(
		    ev_AttrSyncMode sync_mode   : 2,
		    ev_AttrSyncType sync_type   : 2,
		    Mux_mode mux_mode           : 2,
		    Drv_enable drv_enable       : 2,
		    Cmp_enable cmp_enable       : 4,
		    unsigned int resp_state     : 1,	/* response state is transfered to the HILO
						           formatter for ES_LOW, ES_HIGH, OW_HIGH, OW_LOW */
		    CmpDiff_mode cmpdiff_mode	: 1,
    
						        /* High Speed Attributes */
		    Direction direction         : 2,	/* In, Out, InOut, DontCare */
		    Execution_mode exec_mode    : 1,  
		    HighFreq_mode hfm           : 2,  
		    unsigned int cal_mode       : 2,	/* Meaning of bits not defined yet */
		    Data_enable data_ena        : 1,
		    Load_mode ld_mode           : 4,
		    Driver_mode driver_mode     : 3,
		    unsigned int V_attr_type    : 1,   /* Must be 3rd bit of second word - for alignment. */
		    unsigned int attr_type      : 2    /* Must be 1st field in second word - needs to align
                                                          with same field in TS_Attr, DNT_Attr, and Vx500_Attr. */
		)

		/* 32 bit boundary */

		BITFIELD5(
		    unsigned tgr1               : 6,    /*  15 drive + 22 compare events */
		    unsigned tgr2               : 6,
		    unsigned tgr3               : 6,
		    unsigned tgr4               : 6,
		    unsigned int spare2         : 8
		)
		
		/* 32 bit boundary */
							/* Valid flags */
		BITFIELD29(
		    unsigned int V_tgd1         : 1,
		    unsigned int V_tgd2         : 1,
		    unsigned int V_tgd3         : 1,
		    unsigned int V_tgd4         : 1,
		    unsigned int V_sync_mode    : 1,
		    unsigned int V_sync_clock   : 1,
		    unsigned int V_mux_mode     : 1,
		    unsigned int V_drv_enable   : 1,
		    unsigned int V_cmp_enable   : 1,
		    unsigned int V_resp_state   : 1,
		    unsigned int V_cmpdiff_mode	: 1,
		    unsigned int V_direction    : 1,
		    unsigned int V_cal_mode	: 1,
		    unsigned int V_exec_mode    : 1,
		    unsigned int V_hfm          : 1,
		    unsigned int V_hiper_mode   : 1,
		    unsigned int V_ld_mode	: 1,
		    unsigned int V_data_ena	: 1,
		    unsigned int V_tgr1         : 1,
		    unsigned int V_tgr2         : 1,
		    unsigned int V_tgr3         : 1,
		    unsigned int V_tgr4         : 1,
		    unsigned int V_driver_mode  : 1,
		    unsigned int V_dnrn_mode    : 1,
		    unsigned int V_timing_mode  : 1,
		    Hiper_mode hiper_mode       : 2,
		    DnRn_mode dnrn_mode         : 2,
		    Timing_mode timing_mode     : 2,
		    unsigned int spare3         : 1
		)
		
	    } ;

	    struct _f_{
							/* Drive Event Attributes	 */
		BITFIELD2(
		    unsigned int drv_events     : 20,
		    unsigned int spare0	        : 12
		)
		
		/* 32 bit boundary */
							/* Low Speed Attributes	 */
		BITFIELD11(
		    unsigned int drv_ls		: 8,
		    unsigned int cmp_ls		: 6,
							    /* High Speed Attributes	 */
		    unsigned int direction      : 2,
		    unsigned int exec_mode      : 1,
		    unsigned int hfm            : 2,
		    unsigned int cal_mode       : 2,
		    unsigned int data_ena	: 1,
		    unsigned int ld_mode	: 4,
		    unsigned int driver_mode    : 3,
		    unsigned int V_attr_type	: 1,   /* Must be 3rd bit of second word - for alignment. */
		    unsigned int attr_type      : 2    /* Must be 1st field in second word - needs to align
                                                          with same field in TS_Attr, DNT_Attr, and Vx500_Attr. */
		)
		
		/* 32 bit boundary */
							/* Compare Event Attributes	 */
		BITFIELD2(
		    unsigned int cmp_events     : 24,
		    unsigned int spare2         : 8
		)
		
		/* 32 bit boundary */
							/* Valid flags */
		BITFIELD18(
		    unsigned int V_drv_events   : 4,
		    unsigned int V_drv_ls       : 4,
		    unsigned int V_cmp_ls       : 3,
		    unsigned int V_direction    : 1,
		    unsigned int V_cal_mode     : 1,
		    unsigned int V_exec_mode    : 1,
		    unsigned int V_hfm          : 1,
		    unsigned int V_hiper_mode   : 1,
		    unsigned int V_ld_mode      : 1,
		    unsigned int V_data_ena     : 1,
		    unsigned int V_cmp_events   : 4,
		    unsigned int V_driver_mode  : 1,
		    unsigned int V_dnrn_mode    : 1,
		    unsigned int V_timing_mode  : 1,
		    unsigned int hiper_mode     : 2,
		    unsigned int dnrn_mode      : 2,
		    unsigned int timing_mode    : 2,
		    unsigned int spare3         : 1
		)
	    } ;
   private:
	union {
	    unsigned32 word[4];
	    
// May17,04 When changing bit fields. Please make sure there are enough fields for all the elements in the enum.
	    _s_ s;

	    _f_ f;
	};

#if defined(PHASE_EXEC_LIB) || defined(PHASE_EV_LIB) || defined(PHASE_TM) || defined(PHASE_EXEC_TOOLS) || defined(PHASE_EV_TOOLS) || defined(PHASE_BUILD_PREP)
	/* These are not available on TPA */

	static Vx6_AttrTable AttributeTable;
#endif

	void SetType () 				{ s.attr_type = AttrNorm; s.V_attr_type = TRUE; }

    public: 

	Vx6_Attr () 					{ word[0] = 0; word[1] = 0; word[2] = 0; word[3] = 0; SetType ();};
	Vx6_Attr (const Vx6_Attr & other) ;
	Vx6_Attr (unsigned32 data[4]) 			{ word[0] = data[0]; word[1] = data[1]; word[2] = data[2]; word[3] = data[3];};
	Vx6_Attr (unsigned32 word0, unsigned32 word1, unsigned32 word2, unsigned32 word3) 	{ word[0] = word0; word[1] = word1; word[2] = word2; word[3] = word3;};

	unsigned32 Word (int index) const 
		{ EV_ASSERT0 (index >= 0 && index <= 3, "Invalid Index"); return (index >= 0 && index <= 3 ? word[index] : 0xFFFFFFFF); }
	Vx6_Attr & operator = (const Vx6_Attr & other);
	Vx6_Attr operator & (const Vx6_Attr & other) const { return Vx6_Attr (word[0] & other.Word (0), word[1] & other.Word (1), word[2] & other.Word (2), word[3] & other.Word (3));};
	Vx6_Attr operator | (const Vx6_Attr & other) const { return Vx6_Attr (word[0] | other.Word (0), word[1] | other.Word (1), word[2] | other.Word (2), word[3] | other.Word (3));};
	Vx6_Attr & operator &= (const Vx6_Attr & other);
	Vx6_Attr & operator |= (const Vx6_Attr & other);
	boolean operator == (const Vx6_Attr & other) const;
	boolean operator != (const Vx6_Attr & other) const;
	void Zap ();


    /* Ravi - Old style TG Events are here to avoid compilation errors in the tester specific files
     which are using these functions. Need to be removed when these files are ported for VX6.*/
    
	unsigned TG1Events () const			{ return s.tgd1; };
	unsigned TG2Events () const			{ return s.tgd2; };
	unsigned TG3Events () const			{ return s.tgd3; };
	unsigned TG4Events () const			{ return s.tgd4; };
	void TG1Events (unsigned); 			
	void TG2Events (unsigned);	
	void TG3Events (unsigned);
	void TG4Events (unsigned);

	unsigned Events () const			{ return (unsigned) f.drv_events; };
	void Events (unsigned x)			{ f.drv_events = x; };

    /* TGD Events */
    	unsigned TGD1Events () const			{ return s.tgd1; };
	unsigned TGD2Events () const			{ return s.tgd2; };
	unsigned TGD3Events () const			{ return s.tgd3; };
	unsigned TGD4Events () const			{ return s.tgd4; };
	void TGD1Events (unsigned); 			
	void TGD2Events (unsigned);	
	void TGD3Events (unsigned);
	void TGD4Events (unsigned);

    	unsigned DriveEvents () const			{ return (unsigned) f.drv_events; };
	void DriveEvents (unsigned x)			{ f.drv_events = x; };
	void SetAllDrvTGsNoAction();
	
	
    /* TGR Events */
    	unsigned TGR1Events () const			{ return s.tgr1; };
	unsigned TGR2Events () const			{ return s.tgr2; };
	unsigned TGR3Events () const			{ return s.tgr3; };
	unsigned TGR4Events () const			{ return s.tgr4; };
	void TGR1Events (unsigned); 			
	void TGR2Events (unsigned);	
	void TGR3Events (unsigned);
	void TGR4Events (unsigned);

    	unsigned CompareEvents () const			{ return (unsigned) f.cmp_events; };
	void CompareEvents (unsigned x)			{ f.cmp_events = x; };
	void SetAllCmpTGsNoAction();
    
						/* Drive LS */
	ev_AttrSyncMode GetSyncMode () const 		{ return (ev_AttrSyncMode) s.sync_mode; };
	void SetSyncMode (ev_AttrSyncMode x) 		{ s.sync_mode = x; };
        ev_AttrSyncType GetSyncType () const            { return (ev_AttrSyncType) s.sync_type; };
        void SetSyncType (ev_AttrSyncType x)            { s.sync_type = x; };

	Mux_mode MuxMode () const 			{ return (Mux_mode) s.mux_mode; };
	void MuxMode (Mux_mode x) 			{ s.mux_mode = x; };
	Drv_enable DrvEnable () const 			{ return (Drv_enable) s.drv_enable; };
	void DrvEnable (Drv_enable x) 			{ s.drv_enable = x; };
	Data_enable DataEnable () const 		{ return (Data_enable) s.data_ena; };
	void DataEnable (Data_enable x) 		{ s.data_ena = x; };

	int DrvLS () const 				{ return (int) f.drv_ls; };
	void DrvLS (int x) 				{ f.drv_ls = x; };

        void HiperMode (Hiper_mode x)			{ s.hiper_mode = x; };
        Hiper_mode HiperMode () const			{ return (Hiper_mode) s.hiper_mode; };
        void VHiperMode (boolean x)			{ s.V_hiper_mode = x; };
        boolean VHiperMode () const			{ return (boolean) s.V_hiper_mode; };

        void DriverMode (Driver_mode x)			{ s.driver_mode = x; };
        Driver_mode DriverMode () const			{ return (Driver_mode) s.driver_mode; };
        void VDriverMode (boolean x)			{ s.V_driver_mode = x; };
        boolean VDriverMode () const			{ return (boolean) s.V_driver_mode; };

						/* Compare LS */
	Cmp_enable CmpEnable () const			{ return (enum Cmp_enable) s.cmp_enable; };
	void CmpEnable (enum Cmp_enable ena)		{ s.cmp_enable = ena; };

	boolean RespState () const			{ return (boolean) s.resp_state; };
	void RespState (boolean resp_state)		{ s.resp_state = (int) resp_state; };

        void CmpDiffMode (CmpDiff_mode x)		{ s.cmpdiff_mode = x; };
        CmpDiff_mode CmpDiffMode () const		{ return (CmpDiff_mode) s.cmpdiff_mode; };
        void VCmpDiffMode (boolean x)			{ s.V_cmpdiff_mode = x; };
        boolean VCmpDiffMode () const			{ return (boolean) s.V_cmpdiff_mode; };

	int CmpLS () const 				{ return (int) f.cmp_ls; };
	void CmpLS (int x) 				{ f.cmp_ls = x; };

						/* Timset, Control, and Data */
	Direction WaveformDirection () const 		{ return (Direction)s.direction; };
	void WaveformDirection (Direction x) 		{ s.direction = x; };

	Load_mode LoadMode () const 			{ return (Load_mode) s.ld_mode; };
	void LoadMode (Load_mode x) 			{ s.ld_mode = x; };
        Execution_mode ExecMode () const                { return (Execution_mode) s.exec_mode; };
        void ExecMode (Execution_mode x)                { s.exec_mode = x; };

        HighFreq_mode HFMode () const                   { return (HighFreq_mode) s.hfm; };
        void HFMode (HighFreq_mode x)                   { s.hfm = x; };

        void DnRnMode (DnRn_mode x)			{ s.dnrn_mode = x; };
        DnRn_mode DnRnMode () const			{ return (DnRn_mode) s.dnrn_mode; };
        void VDnRnMode (boolean x)			{ s.V_dnrn_mode = x; };
        boolean VDnRnMode () const			{ return (boolean) s.V_dnrn_mode; };

        void TimingMode (Timing_mode x)			{ s.timing_mode = x; };
        Timing_mode TimingMode () const			{ return (Timing_mode) s.timing_mode; };
        void VTimingMode (boolean x)			{ s.V_timing_mode = x; };
        boolean VTimingMode () const			{ return (boolean) s.V_timing_mode; };

						/* Calibration */
	unsigned int CalMode () const 			{ return s.cal_mode; };
	void CalMode (unsigned int x) 			{ s.cal_mode = x; };

						/* Attribute intf */
	ev_AttrType AttrType () const 			{ return (ev_AttrType) s.attr_type; };
	void AttrType (ev_AttrType x) 			{ s.attr_type = x; };

    /* Ravi - Old Style Valid flags - are here to avoid compilation errors in the tester specific files
       which are using these functions. Need to be removed when these files are ported for VX6.*/
    
	boolean VTG1Events () const			{ return (boolean) s.V_tgd1; };
	void VTG1Events (boolean x)			{ s.V_tgd1 = x; };
	boolean VTG2Events () const			{ return (boolean) s.V_tgd2; };
	void VTG2Events (boolean x)			{ s.V_tgd2 = x; };
	boolean VTG3Events () const			{ return (boolean) s.V_tgd3; };
	void VTG3Events (boolean x)			{ s.V_tgd3 = x; };
	boolean VTG4Events () const			{ return (boolean) s.V_tgd4; };
	void VTG4Events (boolean x)			{ s.V_tgd4 = x; }; 

	int VEvents () const				{ return f.V_drv_events; };
	void VEvents (int x)				{ f.V_drv_events = x; };

    /* Valid TGD flags */
	boolean VTGD1Events () const			{ return (boolean) s.V_tgd1; };
	void VTGD1Events (boolean x)			{ s.V_tgd1 = x; };
	boolean VTGD2Events () const			{ return (boolean) s.V_tgd2; };
	void VTGD2Events (boolean x)			{ s.V_tgd2 = x; };
	boolean VTGD3Events () const			{ return (boolean) s.V_tgd3; };
	void VTGD3Events (boolean x)			{ s.V_tgd3 = x; };
	boolean VTGD4Events () const			{ return (boolean) s.V_tgd4; };
	void VTGD4Events (boolean x)			{ s.V_tgd4 = x; };

	int VDriveEvents () const				{ return f.V_drv_events; };
	void VDriveEvents (int x)				{ f.V_drv_events = x; };

    /* Valid TGR flags */
	boolean VTGR1Events () const			{ return (boolean) s.V_tgr1; };
	void VTGR1Events (boolean x)			{ s.V_tgr1 = x; };
	boolean VTGR2Events () const			{ return (boolean) s.V_tgr2; };
	void VTGR2Events (boolean x)			{ s.V_tgr2 = x; };
	boolean VTGR3Events () const			{ return (boolean) s.V_tgr3; };
	void VTGR3Events (boolean x)			{ s.V_tgr3 = x; };
	boolean VTGR4Events () const			{ return (boolean) s.V_tgr4; };
	void VTGR4Events (boolean x)			{ s.V_tgr4 = x; };

	int VCompareEvents () const				{ return f.V_cmp_events; };
	void VCompareEvents (int x)				{ f.V_cmp_events = x; };

    
	boolean VSyncMode () const			{ return (boolean) s.V_sync_mode; };
	void VSyncMode (boolean x)			{ s.V_sync_mode = x; };
        boolean VSyncClock () const                     { return boolean (s.V_sync_clock); };
        void VSyncClock (boolean x)                     { s.V_sync_clock = x; };

	boolean VMuxMode () const			{ return (boolean) s.V_mux_mode; };
	void VMuxMode (boolean x)			{ s.V_mux_mode = x; };
	boolean VDrvEnable () const			{ return (boolean) s.V_drv_enable; };
	void VDrvEnable (boolean x)			{ s.V_drv_enable = x; };
	boolean VDataEnable () const			{ return (boolean) s.V_data_ena; };
	void VDataEnable (boolean x)			{ s.V_data_ena = x; };

	int VDrvLS () const				{ return f.V_drv_ls; };
	void VDrvLS (int x)				{ f.V_drv_ls = x; };

	boolean VCmpEnable () const 			{ return (boolean) s.V_cmp_enable; };
	void VCmpEnable (boolean x) 			{ s.V_cmp_enable = x; };
	boolean VRespState () const			{ return (boolean) s.V_resp_state; };
	void VRespState (boolean x)			{ s.V_resp_state = x; };

	int VCmpLS () const				{ return f.V_cmp_ls; };
	void VCmpLS (int x)				{ f.V_cmp_ls = x; };

	boolean VWaveformDirection () const		{ return (boolean) s.V_direction; };
	void VWaveformDirection (boolean x)		{ s.V_direction = x; };
	boolean VCalMode () const			{ return (boolean) s.V_cal_mode; };
	void VCalMode (boolean x)			{ s.V_cal_mode = x; };
	boolean VLoadMode () const			{ return (boolean) s.V_ld_mode; };
	void VLoadMode (boolean x)			{ s.V_ld_mode = x; };
        boolean VExecMode () const                      { return (boolean) s.V_exec_mode; };
        void VExecMode (boolean x)                      { s.V_exec_mode = x; };

        boolean VHFMode () const                        { return (boolean) s.V_hfm; };
        void VHFMode (boolean x)                        { s.V_hfm = x; };

	boolean VAttrType () const 			{ return boolean (s.V_attr_type); };
	void VAttrType (boolean x) 			{ s.V_attr_type = x; };

/*									*/
/* The following are used to format information for the loader drivers 	*/
/*									*/
	unsigned Pemode () const;			// Load low speed attributes
	unsigned DclcrDiffWithCmpDiff (int t_pin, bool CmpDiffByPinModes) const;
	unsigned FafmtmdDrv () const;			// They are separated out so that they can be put
	unsigned FafmtmdCmp () const;			// in different ssids for drive and compare.
	unsigned Vxscmd (int) const;
	unsigned Pstmux (int) const;
#if defined (TPA)
	unsigned Tgmode (int t_pin) const;
#endif
	unsigned Pediff (int pin);
#if defined (TPA)
	unsigned Setup (int t_pin) const;
        unsigned Msfmm (int t_pin) const;
#endif
	unsigned GetSetupAttr () const;

	boolean Complete (ev_AttrSection) const;
	void SetComplete (ev_AttrSection);

	const char *id () const;

#if defined(PHASE_EXEC_LIB) || defined(PHASE_EV_LIB) || defined(PHASE_TM) || defined(PHASE_EXEC_TOOLS) || defined(PHASE_EV_TOOLS) || defined(PHASE_BUILD_PREP)
/* These are not available on TPA */

	operator const TS_Attr & () const 		{ return *((TS_Attr *) this); };
	Vx6_Attr (const TS_Attr & other);

/*									*/
/* The following methods return a quick lookup index for the 		*/
/* Vx6_TranslationTable index. The DriveMajor is ... */
/*									*/
	TransMajorId DriveMajor () const;
	TransMajorId CompareMajor () const;
	void Substitute (AttrFieldIndex field_index, AttrValueIndex value_index) 
					{ AttributeTable.Substitute (*this, field_index, value_index); };
	AttrValueIndex GetValue (AttrFieldIndex field_index) const 
					{ return AttributeTable.GetValue (*this, field_index); };
	/* 					*/
	/* Interface to AttrTable functions 	*/
	/* 					*/
	static AttrFieldIndex MaxFieldIndex () 
					{ return AttributeTable.MaxFieldIndex (); };
	static const char *FieldName (AttrFieldIndex field_index) 
					{ return AttributeTable.FieldName (field_index); };
	static AttrValueIndex MaxFieldValueIndex (AttrFieldIndex field_index) 
					{ return AttributeTable.MaxFieldValueIndex (field_index); };
	static const char *ValueName (AttrFieldIndex field_index, AttrValueIndex value_index) 
					{ return AttributeTable.ValueName (field_index, value_index); };
	static unsigned GetValue (AttrFieldIndex field_index, AttrValueIndex value_index) 
					{ return AttributeTable.GetValue (field_index, value_index); };
	static AttrUnaryIndex MaxUnaryIndex (AttrFieldIndex field_index) 
					{ return AttributeTable.MaxUnaryIndex (field_index); };
	static const char *UnaryOperatorName (AttrFieldIndex field_index, AttrUnaryIndex unary_index) 
					{ return AttributeTable.UnaryOperatorName (field_index, unary_index); };
	static AttrBinaryIndex MaxBinaryIndex (AttrFieldIndex field_index) 
					{ return AttributeTable.MaxBinaryIndex (field_index); };
	static const char *BinaryOperatorName (AttrFieldIndex field_index, AttrBinaryIndex binary_index) 
					{ return AttributeTable.BinaryOperatorName (field_index, binary_index); };
	static AttrFieldIndex FindFieldName (const char *field_name) 
					{ return AttributeTable.FindFieldName (field_name); };
	static AttrValueIndex FindValueName (AttrFieldIndex field_index, const char *value_name) 
					{ return AttributeTable.FindValueName (field_index, value_name); };
	static ev_AttrDestination AttrDestination (AttrFieldIndex field_index) 
					{ return AttributeTable.AttrDestination (field_index); };
	static int NumDestinationFields (ev_AttrDestination dest) 
					{ return AttributeTable.NumDestinationFields (dest); };
	static AttrFieldIndex GetDestinationField (ev_AttrDestination dest, int index) 
					{ return AttributeTable.GetDestinationField (dest, index); };

	static void TableDebugDump (FILE * fout = stderr, int indent = 0) 
					{AttributeTable.DebugDump (fout, indent); };
#endif /* PHASE_EXEC_LIB || PHASE_EV_LIB || PHASE_TM || PHASE_EXEC_TOOLS || PHASE_EV_TOOLS || PHASE_BUILD_PREP */
};				       /* class Vx6_Attr */

/* Ravi - Old style TG Events are here to avoid compilation errors in the tester specific files
   which are using these functions. Need to be removed when these files are ported for VX6.*/

inline void Vx6_Attr::TG1Events (unsigned int x) { s.tgd1 = x; }
inline void Vx6_Attr::TG2Events (unsigned int x) { s.tgd2 = x; }
inline void Vx6_Attr::TG3Events (unsigned int x) { s.tgd3 = x; }
inline void Vx6_Attr::TG4Events (unsigned int x) { s.tgd4 = x; }

inline void Vx6_Attr::TGD1Events (unsigned int x) { s.tgd1 = x; }
inline void Vx6_Attr::TGD2Events (unsigned int x) { s.tgd2 = x; }
inline void Vx6_Attr::TGD3Events (unsigned int x) { s.tgd3 = x; }
inline void Vx6_Attr::TGD4Events (unsigned int x) { s.tgd4 = x; }

inline void Vx6_Attr::TGR1Events (unsigned int x) { s.tgr1 = x; }
inline void Vx6_Attr::TGR2Events (unsigned int x) { s.tgr2 = x; }
inline void Vx6_Attr::TGR3Events (unsigned int x) { s.tgr3 = x; }
inline void Vx6_Attr::TGR4Events (unsigned int x) { s.tgr4 = x; }

inline void Vx6_Attr::SetAllDrvTGsNoAction () { s.tgd1 = s.tgd2 = s.tgd3 = s.tgd4 = NoAction; }
inline void Vx6_Attr::SetAllCmpTGsNoAction () { s.tgr1 = s.tgr2 = s.tgr3 = s.tgr4 = CmpNoAction; }

/*******************************************************************************
		Vx6_AttrArray()
 *******************************************************************************/

#if defined(PHASE_EXEC_LIB) || defined(PHASE_EV_LIB) || defined(PHASE_TM) || defined(PHASE_EXEC_TOOLS) || defined(PHASE_EV_TOOLS) || defined(PHASE_BUILD_PREP)

class Vx6_AttrArray {
    private:
    	IntArray int_array;
    public:
    	Vx6_AttrArray (const ev_ShmDebugInfo &debugInfo, int step_size = 1, int start_size = 0):int_array (debugInfo, -1, step_size * WORDS_PER_ATTR, start_size * WORDS_PER_ATTR) { };
	Vx6_Attr & operator[] (int i) 		{ return *(Vx6_Attr *) & int_array[WORDS_PER_ATTR * i]; };
	Vx6_Attr *GetArray () 			{ return (Vx6_Attr *) int_array.GetArray (); };
	int GetSize () 				{ return int_array.GetSize () / WORDS_PER_ATTR; };
	void Skootch (int i) 			{ int_array.Skootch (WORDS_PER_ATTR * i); };
	void Squeeze (int i) 			{ int_array.Squeeze (WORDS_PER_ATTR * i); };
	int LargestDefined () const 		{ int value = int_array.LargestDefined (); return (value == -1) ? 0xFFFFFFFF : value / WORDS_PER_ATTR; };
	void PreSize (int index) 		{ (void) (*this)[index]; }; 
};

class Vx6_Attr2dArray
{
    private:
	Int2dArray int2d_array;
    public:
	Vx6_Attr2dArray (const ev_ShmDebugInfo &debugInfo):int2d_array (debugInfo, 0, 1, 0) { };
	~Vx6_Attr2dArray () 			{ };
	Vx6_AttrArray & operator[] (int index) { return *(Vx6_AttrArray *) & int2d_array[index]; };
	int GetSize () 				{ return int2d_array.GetSize (); };
	int LargestDefined () 			{ return int2d_array.LargestDefined (); };
	int LongestRow () 			{ return int2d_array.LongestRow (); };
	void PreSize (int x, int y) 		{ int2d_array.PreSize (x, y * WORDS_PER_ATTR); };
	void Squeeze (int index) 		{ int2d_array.Squeeze (index); };
};

#endif /* PHASE_EXEC_LIB || PHASE_EV_LIB || PHASE_TM ||
          PHASE_EXEC_TOOLS || PHASE_EV_TOOLS || PHASE_BUILD_PREP */

/*******************************************************************************
		Flex file names for translation tables
 *******************************************************************************/

#if !defined(DRIVE_XTABLE)
extern char DRIVE_XTABLE[];
#endif

#if !defined(COMPARE_XTABLE)
extern char COMPARE_XTABLE[];
#endif

#endif
