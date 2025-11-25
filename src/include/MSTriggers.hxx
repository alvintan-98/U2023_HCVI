#ifndef MS_TRIGGERS_HXX
#define MS_TRIGGERS_HXX
/*******************************************************************************
      
	Copyright:	(C) LTX 2005. All rights reserved
	Filename:	MSTriggers.hxx
	Purpose:	Interface between the pattern executive and the
			mixed-signal source and measure drivers to implement
			pattern triggers for analog instruments. This is related
			with the generic mixed-signal programming model, in which
			the user is kept away from the instrument trigger buses -
			Action Bus (HF/HFi) and Sync Bus (EX, MX, CX).

        11/09/05   TKP  Created.
*******************************************************************************/

// Trigger line definitions:
enum EVM_TRIGGER_LINE
{
	EVM_TRIGGER_LINE_1, 	// Action/Sync Bus 1
	EVM_TRIGGER_LINE_2,	// Action/Sync Bus 2
	EVM_TRIGGER_LINE_3,	// Action/Sync Bus 3
	EVM_TRIGGER_LINE_4, 	// Action/Sync Bus 4
	EVM_TRIGGER_LINE_5,	// Action/Sync Bus 5
	EVM_TRIGGER_LINE_6,	// Action/Sync Bus 6
	EVM_TRIGGER_LINE_7, 	// Action/Sync Bus 7
	EVM_TRIGGER_LINE_8,	// Action/Sync Bus 8
	EVM_MAX_TRIGGER_LINE	// Max number of trigger lines
};


#endif
