#ifndef DPRO_FUNCTION_PACKETS_HXX
#define DPRO_FUNCTION_PACKETS_HXX

//**************************************************************************
//
//             Copyright (C) LTX Corp. 1999.  All Rights Reserved 
//
//**************************************************************************
//
//  Author:      Eric von Bayer
//  Description: DPRO Specific Function Packets
//  History:     
//    03/10/99 EvB Created
//
//**************************************************************************
#ifndef TMS_IGNORE_INCLUDES
#include <tms/TMSPacket.hxx>
#include <tms/TMSPacketExt.hxx>
#include <tms/TMSTransport.hxx>
#include <tms/TMSRegisters.hxx>
#include <tms/DPRO_PacketTypes.hxx>
#include <tms/dpro_compiler.h>

#include <Pgid.hxx>
#endif

    //  The following are defined for DPRO 3GL+ use

const int ev_DSP_Rcv_ALL_ACTIVE_SITES = -1;
const int ev_DSP_Rcv_ALL_PGIDS        = -1;

    // following enum defines what the status returns are
    // if value is added here, add entry into ev_DSP_Rcv_status_msg in DPROInterface.cxx as well

enum ev_DSP_Rcv_status 
{
	EV_DSP_RCV_SUCCESS = 0,
	EV_DSP_RCV_NEW_CAPTURE,
	EV_DSP_RCV_BAD_PGID,
	EV_DSP_RCV_BAD_MODULE,
	EV_DSP_RCV_BAD_CAPTURE,
	EV_DSP_RCV_BAD_VAR,
	EV_DSP_RCV_BAD_CALC,
        EV_DSP_RCV_BAD_CALC_CAPT,
	EV_DSP_RCV_BAD_SITE,
	EV_DSP_RCV_BAD_LOC,
	EV_DSP_RCV_BAD_THREAD,
	EV_DSP_RCV_BAD_HEAD,
	EV_DSP_RCV_INV_SAMPLE,
	EV_DSP_RCV_INV_WORD_SIZE,
	EV_DSP_RCV_INV_ORIENT,
	EV_DSP_RCV_TYPE_MISMATCH,
	EV_DSP_RCV_NOT_SERIAL,
	EV_DSP_RCV_FILE_NOT_FOUND,
	EV_DSP_RCV_READ_ERROR,
	EV_DSP_RCV_DATA_ERROR,
	EV_DSP_RCV_COMPILE_ERROR,
	EV_DSP_RCV_BAD_TIMEOUT,
	EV_DSP_RCV_BAD_MEMORY,
	EV_DSP_RCV_BAD_SELECTION,
	EV_DSP_RCV_EMPTY_SELECTION,
	EV_DSP_RCV_NO_SEQUENCE,
	EV_DSP_RCV_TIMED_OUT,
	EV_DSP_RCV_CAPTURE_NOT_DONE,
	EV_DSP_RCV_CALC_NOT_DONE,
	EV_DSP_RCV_INTERNAL_ERR,
    EV_DSP_RCV_OVERCONSTRAINED,
	EV_DSP_RCV_CAPTURE_NOT_ACTIVE,
	EV_DSP_RCV_CALC_NOT_ACTIVE,
	EV_DSP_RCV_NO_DVM_MUX_MODE,
    EV_DSP_RCV_INV_SETUP_REQ,
    EV_DSP_RCV_IN_DPRO4_MODE,
    EV_DSP_RCV_NO_CPM_FOUND
};

// Define an enum which lets us know what types of things 
// the DPRO Lite and DSP Receive can do in 3GL+ land

enum DSP_RCV_ACTION
{
	DSP_Rcv_noop = 0,				// no operation specified
	DSP_Rcv_clear_errors,			// clear out the error buffer
	DSP_Rcv_set_loaded_sites,		// set the mask for loaded sites
	DSP_Rcv_get_loaded_sites,		// get the mask for loaded sites
	DSP_Rcv_set_active_sites,		// set the mask for active sites
	DSP_Rcv_get_active_sites,		// get the mask for active sites

	DSP_Rcv_set_thread,				// set the current sequence pattern thread
	DSP_Rcv_get_thread,				// get the current sequence pattern thread
	DSP_Rcv_prepare_thread,			// prepare the specified thread for the user
	DSP_Rcv_run_seq_thread,			// run the specified sequence pattern thread
	DSP_Rcv_init_pin_group,			// initialize all pin groups or specified pin group

	DSP_Rcv_set_pin_group_pins,		// set the pins for a pin group
	DSP_Rcv_pin_groups,				// return a list of all pin groups
	DSP_Rcv_pin_group_captures,		// return a list of all captures for a pin group
	DSP_Rcv_set_capture,			// set capture parameters, create if necessary
	DSP_Rcv_module_load,			// load and compile the specifed module

	DSP_Rcv_set_int_variable,		// set the specified integer variable
	DSP_Rcv_read_int_variable,		// read the specified integer variable
	DSP_Rcv_set_flt_variable,		// set the specified float variable
	DSP_Rcv_read_flt_variable,		// read the specified float variable
	DSP_Rcv_set_dbl_variable,		// set the specified double variable

	DSP_Rcv_read_dbl_variable,		// read the specified double variable
	DSP_Rcv_execute_calc,			// execute the specified calc
	DSP_Rcv_wait_for_calc,			// wait for the calc to finish
	DSP_Rcv_wait_for_capture,		// wait for the capture to finish
	DSP_Rcv_set_samples,			// specified the number of samples for the capture

	DSP_Rcv_get_samples,			// return number of samples for a capture
	DSP_Rcv_set_word_size,			// specified the word size for the serial capture
	DSP_Rcv_get_word_size,			// return word size for a capture
	DSP_Rcv_set_orientation,		// specified the orientation for the serial capture
	DSP_Rcv_get_orientation,		// return orientation for a capture

	DSP_Rcv_set_calc,				// specified the calc for the capture
	DSP_Rcv_get_calc,				// return calc for a capture
	DSP_Rcv_add_capture_event,		// add physical addresses for capture
	DSP_Rcv_get_capture_event,		// return physical addresses for capture
	DSP_Rcv_add_bank_sw_event,		// add physical addresses for bank switch

	DSP_Rcv_get_bank_sw_event,		// return physical addresses for bank switch
	DSP_Rcv_add_end_capture,		// add physical addresses for end capture
	DSP_Rcv_get_end_capture,		// return physical addresses for end capture
	DSP_Rcv_delete_all_locations		// delete all addresses for strobes, bank switch and end capture

};


//a little note about this structure: the pgid and pinGroup members are
//overlapping, which is a waste of space and not necessary. It does not have
//'pgid' before, but it should have pgid instead of pinGroup, the problem is due
//to some misunderstanding. Now I find I need the actual pgid, so I added it
//here. Hopefully it's not too much waste. Another note is that this restrict
//the pin group name length to 32, which we did not specify before. - yux
typedef struct 
{
    int         pgid; //the pgid for the pin group
    ev_DPRO_MeasureMode measMode; // whether to use DVM/Mux mode or not
    char	pinGroup[ 33 ];	// name of the pin group for the capture
    char	captName[ 33 ];	// name of the capture

} PinGroupCapture;
const	signed int  pinGrpCaptSz = sizeof( PinGroupCapture );

typedef struct 
{
	signed int	seq_id;		// optional seq_id
	signed int	thrd_id;	// id of thread to prepare for
	signed int 	numCaptures;	// how many captures follow
	PinGroupCapture  pinGrpCapt[ 1 ]; // start of list of pin group / captures

} ThreadPinGroupCapt;
const	signed int  thrdPinGrpCaptSz = sizeof( ThreadPinGroupCapt );

// DPRO Base Packet Level
// -------------------------------------------------------------------------------------

class evt_DPRO_FunctionPacket : public evt_TMSFunctionPacket {
	private:
		evt_DPRO_FunctionPacket();
	protected:
		evt_DPRO_FunctionPacket(evt_DPRO_FunctionPacketID fpid) :
			evt_TMSFunctionPacket(PCID_DPRO, fpid) { }
	public:
		~evt_DPRO_FunctionPacket() { };

};

// DRPO Function Packet Level
// -------------------------------------------------------------------------------------

// DPRO CMP Control commands

// NOTE: THIS is NOT current.
enum ev_DPRO_CPMControl {
	NoChange =              -1,
	NoAction =      0x00000000,
	StrobeEnableA = 0x00000001,
	ShiftA0 =       0x00000003,
	ShiftA1 =       0x00000005,
	ShiftA2 =       0x00000009,
	ShiftA3 =       0x00000011,
	ZAddr0A =       0x00000000,
	ZAddr1A =       0x00000020,
	ZAddr2A =       0x00000040,
	ZAddr3A =       0x00000060,
	CompleteA =     0x00000080,
	CompareA =      0x00000100,
	StrobeEnableB = 0x00000200,
	ShiftB0 =       0x00000600,
	ShiftB1 =       0x00000A00,
	ShiftB2 =       0x00001200,
	ShiftB3 =       0x00002200,
	ZAddr0B =       0x00000000,
	ZAddr1B =       0x00004000,
	ZAddr2B =       0x00008000,
	ZAddr3B =       0x0000C000,
	CompleteB =     0x00010000,
	CompareB =      0x00020000,
	StrobePPC =     0x00040000
};

//
// PLEASE NOTE: This class must be the first class defined in this file
// to maintain compatibility with previous and future DPRO software versions.
//
// Query the DPRO for it's build ID string
//
class evt_DPRO_BuildStringFPacket : public evt_DPRO_FunctionPacket {
	public:
		evt_DPRO_BuildStringFPacket();

		// Parts of these macros chance the access level, so make sure to put them
		// at the end of each access scope or else you may get some suprises.
		EXT_DEFINE0( evt_DPRO_BuildStringFPacket );
		EXT_INTERFACE();
	public:
		~evt_DPRO_BuildStringFPacket() { }

		void Execute(evt_TMSActionPacket &reply_packet);
};

//
// PLEASE NOTE: This class must be the second class defined in this file
// to maintain compatibility with previous and future DPRO software versions.
//
// Compare the DPRO build ID string with enVision's and report any mismatch
// to the user through the ErrorTool.
class evt_DPRO_BuildStringReplyFPacket : public evt_DPRO_FunctionPacket {
	public:
		evt_DPRO_BuildStringReplyFPacket(const char *build_id);

		// Parts of these macros chance the access level, so make sure to put them
		// at the end of each access scope or else you may get some suprises.
		EXT_DEFINE1( evt_DPRO_BuildStringReplyFPacket,
			evt_StringExt,      BuildId	// Target name in which DPRO was built
		);
		EXT_INTERFACE();
	public:
		~evt_DPRO_BuildStringReplyFPacket() { }

		void Execute(evt_TMSActionPacket &reply_packet);
};

// evt_DPRO_FillPatternFPacket:
//   Used to request the DPRO to fill a block of CPM memory.

class evt_DPRO_FillPatternFPacket : public evt_DPRO_FunctionPacket {
	private:
		evt_DPRO_FillPatternFPacket();
	public:
		unsigned int           FillStart;     // The location of the start of the fill
		unsigned int           FillLen;	   // The length of the block you wish to fill
		ev_DPRO_CPMControl      FillControl;   // What you want Control set to
		int                     FillData;	   // What you want Data set to (-1 = No change)

		// Extensions are only required for variable sized data so we use the null extension.
		EXT_DEFINE0( evt_DPRO_FillPatternFPacket );
		EXT_INTERFACE();
	public:
		evt_DPRO_FillPatternFPacket( unsigned int fill_start, unsigned int fill_len,
			ev_DPRO_CPMControl fill_control, int fill_data );
		~evt_DPRO_FillPatternFPacket() { }

		void Execute(evt_TMSActionPacket &reply_packet);
};

// evt_DPRO_StuffPatternFPacket:
//   Used to request the DPRO to populate CPM memory.

class evt_DPRO_StuffPatternFPacket : public evt_DPRO_FunctionPacket {
	private:
		evt_DPRO_StuffPatternFPacket();
	public:
		unsigned int           StuffLen;      // The length of the stuff list

		// Parts of these macros chance the access level, so make sure to put them
		// at the end of each access scope or else you may get some suprises.
		EXT_DEFINE3( evt_DPRO_StuffPatternFPacket,
			evt_ArrayExt<unsigned int>,        StuffAddrs,	   // Addresses to be stuffed
			evt_ArrayExt<ev_DPRO_CPMControl>,   StuffCtrls,	   // Corresponding control to be stuffed per addr
			evt_ArrayExt<int>,                  StuffDatas     // Corresponding data to be stuffed per addr
		);
		EXT_INTERFACE();
	public:
		evt_DPRO_StuffPatternFPacket(unsigned int *stuff_addrs, unsigned int stuff_len,
			ev_DPRO_CPMControl *stuff_ctrls, int *stuff_datas );
		~evt_DPRO_StuffPatternFPacket() { }

		void Execute(evt_TMSActionPacket &reply_packet);
};

class evt_DPRO_ReadPatternFPacket : public evt_DPRO_FunctionPacket {
	private:
		evt_DPRO_ReadPatternFPacket();
	public:
		int              *ReadBlock;   // Pointer in memory for reply block
		unsigned int     ReadStart;   // Start of read block in CPM
		unsigned int     ReadLen;     // Length of read block in CPM
		boolean           ReadIsCtrl;  // Switch for retrieving CPM Control or Data

		EXT_DEFINE0( evt_DPRO_ReadPatternFPacket );
		EXT_INTERFACE();
	public:
		evt_DPRO_ReadPatternFPacket(int *block, unsigned int start, 
			unsigned int len, boolean is_control);
		~evt_DPRO_ReadPatternFPacket() { }

		void Execute(evt_TMSActionPacket &reply_packet);
};

class evt_DPRO_ReadReplyPatternFPacket : public evt_DPRO_FunctionPacket {
	private:
		evt_DPRO_ReadReplyPatternFPacket();
	public:
		int              *ReadBlock;   // Pointer in memory for reply block

		// Parts of these macros chance the access level, so make sure to put them
		// at the end of each access scope or else you may get some suprises.
		EXT_DEFINE1( evt_DPRO_ReadReplyPatternFPacket,
			evt_ArrayExt<int>,                  ReadReply     // Data block from TMS
		);
		EXT_INTERFACE();
	public:
		evt_DPRO_ReadReplyPatternFPacket(int *block, int *reply, unsigned int len);
		~evt_DPRO_ReadReplyPatternFPacket() { }

		void Execute(evt_TMSActionPacket &reply_packet);
};


class evt_DPRO_SetupFPacket : public evt_DPRO_FunctionPacket {
	private:
		evt_DPRO_SetupFPacket();
	public:
		int                     SetupRelHandle; // Reload handle ID
		int                     SetupSite;      // Site Number
		ev_DPRO_CollectMode     SetupColMode;   // Collection Mode
		ev_DPRO_CaptureMode     SetupCapMode;   // Capture Mode
		ev_DPRO_CaptureSpeed    SetupCapSpeed;  // Capture Speed
		int                     SetupStrInst;   // Stream Instance (0-15 [32-64])
        int                     SetupSamples;   // Number of expected samples
        boolean                 SetupHistogram; // is this a capture or histogram?
		int                     SetupWordSize;  // Word size
		int                     SetupELHandle;  // end loc value that represents this setup
		int                     SetupBSHandle;  // bank switch value that represents this setup

		// Parts of these macros chance the access level, so make sure to put them
		// at the end of each access scope or else you may get some suprises.
		EXT_DEFINE3( evt_DPRO_SetupFPacket,
			evt_ArrayExt<int>,  SetupChannels,  // Array of channels (LSB first)
			evt_StringExt,      SetupMeasure,   // Name of the measure/return variable
			evt_StringExt,      CalcReference   // Name of the Calc to fire on download
		);
		EXT_INTERFACE();
	public:
		evt_DPRO_SetupFPacket(int RelHandle, char *Measure, int Site,
			ev_DPRO_CollectMode ColMode, ev_DPRO_CaptureMode CapMode,
			ev_DPRO_CaptureSpeed CapSpeed, int StrInst, int Samples, boolean Histogram,
            int WordSize, int ELHandle, int BSHandle, int *Channels, int NumChannels, char *Calc);
		~evt_DPRO_SetupFPacket() { }

		void Execute(evt_TMSActionPacket &reply_packet);
};


class evt_DPRO_ReloadSetupFPacket : public evt_DPRO_FunctionPacket {
	private:
		evt_DPRO_ReloadSetupFPacket();
	public:
		int                     SetupRelHandle; // Reload handle ID

		// Parts of these macros chance the access level, so make sure to put them
		// at the end of each access scope or else you may get some suprises.
		EXT_DEFINE0( evt_DPRO_ReloadSetupFPacket );
		EXT_INTERFACE();
	public:
		evt_DPRO_ReloadSetupFPacket(int RelHandle);
		~evt_DPRO_ReloadSetupFPacket() { }

		void Execute(evt_TMSActionPacket &reply_packet);
};

// evt_DPRO_CreateReloadFPacket
//   Used to request the DPRO to create a reload data structure

class evt_DPRO_CreateReloadFPacket : public evt_DPRO_FunctionPacket {
	private:
		evt_DPRO_CreateReloadFPacket();
	public:
		int 			ReloadId;
		int 			Start;
		int 			NumVecs;
		boolean			InternalLogic;

		// Extensions are only required for variable sized data so we use the null extension.
		EXT_DEFINE0( evt_DPRO_CreateReloadFPacket );
		EXT_INTERFACE();
	public:
		evt_DPRO_CreateReloadFPacket( int reload_id, int start_loc, int num_vecs, 
					boolean internal = FALSE );
		~evt_DPRO_CreateReloadFPacket() { }

		void Execute(evt_TMSActionPacket &reply_packet);
};

// evt_DPRO_DeleteReloadFPacket
//   Used to request the DPRO to delete a reload data structure

class evt_DPRO_DeleteReloadFPacket : public evt_DPRO_FunctionPacket {
	private:
		evt_DPRO_DeleteReloadFPacket();
	public:
		int 			ReloadId;

		// Extensions are only required for variable sized data so we use the null extension.
		EXT_DEFINE0( evt_DPRO_DeleteReloadFPacket );
		EXT_INTERFACE();
	public:
		evt_DPRO_DeleteReloadFPacket( int reload_id );
		~evt_DPRO_DeleteReloadFPacket() { }

		void Execute(evt_TMSActionPacket &reply_packet);
};

// evt_DPRO_UpdateReloadFPacket
//   Used to request the DPRO to recreate a reload cache

class evt_DPRO_UpdateReloadFPacket : public evt_DPRO_FunctionPacket {
	private:
		evt_DPRO_UpdateReloadFPacket();
	public:
		int 			ReloadId;

		// Extensions are only required for variable sized data so we use the null extension.
		EXT_DEFINE0( evt_DPRO_UpdateReloadFPacket );
		EXT_INTERFACE();
	public:
		evt_DPRO_UpdateReloadFPacket( int reload_id );
		~evt_DPRO_UpdateReloadFPacket() { }

		void Execute(evt_TMSActionPacket &reply_packet);
};

// evt_DPRO_ActivateReloadFPacket
//   Used to request the DPRO to load a reload cache into HW memory

class evt_DPRO_ActivateReloadFPacket : public evt_DPRO_FunctionPacket {
	private:
		evt_DPRO_ActivateReloadFPacket();
	public:
		int 			ReloadId;

		// Extensions are only required for variable sized data so we use the null extension.
		EXT_DEFINE0( evt_DPRO_ActivateReloadFPacket );
		EXT_INTERFACE();
	public:
		evt_DPRO_ActivateReloadFPacket( int reload_id );
		~evt_DPRO_ActivateReloadFPacket() { }

		void Execute(evt_TMSActionPacket &reply_packet);
};

#endif
