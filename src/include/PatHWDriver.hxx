#ifndef PATHWDRIVER_HXX
#define PATHWDRIVER_HXX
/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: PatHWDriver.hxx

    Created:  Mark Deome,  Date 6-10-91

    Purpose: Shared memory package for ev_exec interpretation of Pattern
		HardWare Driver information.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:

   ***************************************************************************** */

#ifndef BSO_HXX
#include "BaseSharedObject.hxx"
#endif
#ifndef EXPR_HXX
#include "expr.hxx"
#endif
// #include "Pattern.hxx"
#ifndef PATTERN_LOAD_H
#include "pattern_load.h"
#endif
#ifndef RTUS_STUBS_H
#include "rtus_stubs.h"
#endif
#ifndef RTTS_STUBS_H
#include "rtts_stubs.h"
#endif
#include <array_typedefs.hxx>

/* ***************************************************************************** */

#define EVr_HWD_TIMEOUT 30			// amount of seconds for timeout on ev_exec

enum evR_HW_driver_modes {
  EVr_HW_MOVE,
  EVr_HW_REPLACE_VECS,
  EVr_HW_REPLACE_WID,
  EVr_HW_REPLACE_UCODE,
  EVr_HW_REPLACE_LABEL,
  EVr_HW_SET_WID,
  EVr_HW_CREATE_WID,
  EVr_HW_PATT_PINS,
  EVr_HW_INDIRECT_PINS
};

enum evR_HW_driver_dir {
  EVr_MOVE_UP,
  EVr_MOVE_DOWN
};

/* ***************************************************************************** */

class PatHWCell : public BaseSharedObject
{
    private:
       	evR_HW_driver_modes mode;		// mode of operation for execute method
       	int32 StartVec;				// starting vector offset from top of pattern
       	int32 VecCount;				// amount of vectors to operate on
	int32 WID;				// waveform ID if applicable
       	evR_HW_driver_dir direction;		// which direction on moves
       	int data_size;				// size in bytes of data area
       	BaseSymbolPtr data;				// data to be passed to ev_exec
	sm_chrptr token;			// pointer to string
    public:
						// used for move
       	PatHWCell(evR_HW_driver_dir dir, int32 start, int32 end, int32 vectors);
						// used for replace
	PatHWCell(evR_HW_driver_modes type, int32 start, int32 v_size, void *buff, int size);
						// used for create wid
	PatHWCell(int32 wid, char *wid_name, void *buff, int size);
						// used for wid set and replace
	PatHWCell(evR_HW_driver_modes type, int32 wid, int32 vec_num);
						// used for label replace
        PatHWCell(int label_num, char *label);
						// used to define a pin_group setup
	PatHWCell(int32 *pins, int NumOfPins);
       ~PatHWCell();
#if PHASE_EXEC_LIB || PHASE_TM || PHASE_EXEC_TOOLS
	void Exec(int32 pid, ev_PT_patt_types pt_type);	// method ev_exec uses to execute object
#endif
};


/* ***************************************************************************** */
/* The PatHWDriver class is used as a wrapper for the various steps taken to make
	a pattern edit. The HWDriver process recieves the edit action in steps over
	the RPC process. The steps are collected into into this class and issued to
	ev_exec to process as one. Shared memory is used to que the actions until the
	hardware is available to update. */

class PatHWDriver : public BaseSharedObject
{
    private:
        ev_PT_patt_types pt_type;		// type of pattern operation for drivers
       	int32 PID;				// pattern id for operation
       	BaseSymbolPtr SubPat;				// pattern we are operating on
       	int action_step;			// which step is current
       	PatHWCellArray actions;			// array of PatHWCell actions
	BaseSymbolPtr PG;				// array of pin numbers
	int NumOfPins;				// amount of pins
	boolean DeletePG;			// flag to tell whether to delete PG memory or not
    public:
						// used to open Super pattern edit operation
	PatHWDriver(char **Pins, int NumOfPins);
						// used to open Sub pattern with unique pin order
	PatHWDriver(BaseSymbolPtr SubPat, char **Pins, int NumOfPins);
						// used to open Sub pattern with same pin order
	PatHWDriver(BaseSymbolPtr SubPat, BaseSymbolPtr Pins, int NumPins);
						// used to clone pattern operation
	PatHWDriver(PatHWDriver *to_clone);

       	~PatHWDriver();				// destructor will be processed by ev_exec
    						// add a new cell to array
        int AddCell(PatHWCell *NewCell)
        {
            actions[action_step++] = *NewCell;
            return action_step - 1;
        }
    						// get cell out of array
       	PatHWCell *GetCell(int WhichOne)    { return actions[WhichOne].dref(); }

						// to get data out of this class
	ev_PT_patt_types GetPatType()		{ return pt_type; }
        int32 GetPID()				{ return PID; }
	
						// method HWDriver uses to cause ev_exec to execute object
	void TerminateCommand();
						// method to execute list of commands
       	void Exec();
};


#endif       			/* ifndef PATHWDRIVER_HXX */
