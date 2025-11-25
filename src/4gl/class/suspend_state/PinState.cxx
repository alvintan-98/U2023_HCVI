/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1991. All rights reserved.

        Module:  PinState.cxx
        TASKDIR: 4gl/class/pinstate

        Purpose: Class definition for the pin state object used during suspend 
		 in Multi-Site test program

        Example:

        Performance:

        Bugs:

        Limitations & Side effects:

        Coding and Maintenance Information:

        History:
           04-07-97  RST  Added AutoProfiler.
           04-25-07  GLM  Added ProfilerTimers

 ***************************************************************************/

#include <hwp.h>
#include <PinState.hxx>
#include <evIterator.hxx>
#include <EV_Buf.hxx>

#include <Profiler/Region_Timer.hxx>
#include <contextStack.hxx>


/* ************************************************************************* */

EVO_PinState::
EVO_PinState (const char *name) : 
		BaseSymbol (EV_PIN_STATE, name), 
		mcl_up_to_date (FALSE),
		pin_state_mcl ()
{
	for (int ii = 0; ii < LAST_PIN_STATE_TYPE; ii++) {
		pin_expr[ii].FixType (EXPR_PIN);
		pin_expr[ii].Jam (ev_PG_Allocate (BASE_SYMBOL_SHMINFO));
	}
	(void) memset (pin_state, PIN_STATE_NC, EV_MAX_POSSIBLE_PINS);
    
	// D. Snitily, LTXtr11686 - If this object is overlaying an existing one,
	// then an EV_NULL_SYMBOL was created as a place holder for the original object.
	// This function tells the ancestors to replace that EV_NULL_SYMBOL with this.
	CheckNullReplace();
}

/* ************************************************************************* */

EVO_PinState::
EVO_PinState (const EVO_PinState &other) : 
		BaseSymbol (other), 
		mcl_up_to_date (FALSE), //ExecPrep will take care of updating the mcl
		pin_state_mcl ()
{
	for (int ii = 0; ii < LAST_PIN_STATE_TYPE; ii++) {
		pin_expr[ii] = other.pin_expr[ii];
	}
	(void) memcpy (pin_state, other.pin_state, EV_MAX_POSSIBLE_PINS);
}

/* ************************************************************************* */

EVO_PinState::
~EVO_PinState ()
{
}

/* ************************************************************************* */

void EVO_PinState::
SortOutPinGroup (const EV_Pgid &suspend_pin, char old_state, char new_state)
{
	switch (old_state) {
		case PIN_STATE_OFF:
			pin_expr[EVO_PinState::OFF].GetPgid ().DifferenceEquals (suspend_pin);
			break;
		case PIN_STATE_ON_LO:
			pin_expr[EVO_PinState::ON_LO].GetPgid ().DifferenceEquals (suspend_pin);
			break;
		case PIN_STATE_ON_HI:
			pin_expr[EVO_PinState::ON_HI].GetPgid ().DifferenceEquals (suspend_pin);
			break;
		case PIN_STATE_PAT:
			pin_expr[EVO_PinState::PAT].GetPgid ().DifferenceEquals (suspend_pin);
			break;
		case PIN_STATE_DISC:
			pin_expr[EVO_PinState::DISC].GetPgid ().DifferenceEquals (suspend_pin);
			break;
		default:
			break;
	}
	switch (new_state) {
		case PIN_STATE_OFF:
			pin_expr[EVO_PinState::OFF].GetPgid ().UnionEquals (suspend_pin);
			break;
		case PIN_STATE_ON_LO:
			pin_expr[EVO_PinState::ON_LO].GetPgid ().UnionEquals (suspend_pin);
			break;
		case PIN_STATE_ON_HI:
			pin_expr[EVO_PinState::ON_HI].GetPgid ().UnionEquals (suspend_pin);
			break;
		case PIN_STATE_PAT:
			pin_expr[EVO_PinState::PAT].GetPgid ().UnionEquals (suspend_pin);
			break;
		case PIN_STATE_DISC:
			pin_expr[EVO_PinState::DISC].GetPgid ().UnionEquals (suspend_pin);
			break;
		default:
			break;
	}
}

/* ************************************************************************* */

void EVO_PinState::
SetState (EV_Pgid pins, char state)
{
	EV_Pgid suspend_pin;
	if (pins.NumPins () <= 0)
		return;

	evPinIterator PinIter (pins);
	while ((suspend_pin = PinIter.Next ()) != EV_Pgid::NIL) {
		if (pin_state[(int)suspend_pin] != state) {
			SortOutPinGroup (suspend_pin, pin_state[(int)suspend_pin], state);
			pin_state[(int)suspend_pin] = state;
			mcl_up_to_date = FALSE;
		}
	}
}

/* ************************************************************************* */

char EVO_PinState::
GetState (EV_Pgid pin) const
{
	EV_Pgid suspend_pin;
	if (pin.NumPins () <= 0)
		return PIN_STATE_ERROR;

	evPinIterator PinIter (pin);
	if ((suspend_pin = PinIter.Next ()) != EV_Pgid::NIL) {
		return pin_state[(int)suspend_pin];
	}

	return PIN_STATE_ERROR;
}


/* ************************************************************************* */

void EVO_PinState::
PrintPgid (EV_Pgid pins, FILE *file, unsigned int indent) const
{
	EV_Pgid suspend_pin;
	int index = 0;
	if ((pins != EV_Pgid::NIL) && pins.Valid () && (pins.NumPins () > 0)) {
		evPinIterator PinIter (pins);
		(void) fprintf (file, "%s", EV_NS(Indent (indent)));
		while ((suspend_pin = PinIter.Next ()) != EV_Pgid::NIL) {
			(void) fprintf (file, " %d ", (int)suspend_pin);
			if ((++index % 10) == 0)
				(void) fprintf (file, "\n%s", EV_NS(Indent (indent)));
		}
	} else {
		(void) fprintf (file, "%sEmpty pin group.\n", EV_NS(Indent (indent)));
	}
}

/* ************************************************************************* */

const EV_Pgid EVO_PinState::
Pins (EVO_PinState::PinStateTypes type) const
{
    return pin_expr[type].GetPgid();
}

/* ************************************************************************* */

void EVO_PinState::
DebugDump__vtl(FILE *file, unsigned int indent, const char*) const
{
	BaseSymbol::DebugDump__vtl(file, indent);
	(void) fprintf (file, "%sDebugDump: %s\n", EV_NS(Indent (indent)), EV_NS(Id ()));

	(void) fprintf (file, "\n%sPins with driver off state during suspend:\n", EV_NS(Indent (indent)));
	PrintPgid (pin_expr[EVO_PinState::OFF].GetPgid (), file, indent + 1);
	(void) fprintf (file, "\n%sPins with driver state to on and drive low during suspend:\n", EV_NS(Indent (indent)));
	PrintPgid (pin_expr[EVO_PinState::ON_LO].GetPgid (), file, indent + 1);
	(void) fprintf (file, "\n%sPins with driver state to on and drive high during suspend:\n", EV_NS(Indent (indent)));
	PrintPgid (pin_expr[EVO_PinState::ON_HI].GetPgid (), file, indent + 1);
	(void) fprintf (file, "\n%sPins with driver state that follow the pattern during suspend:\n", EV_NS(Indent (indent)));
	PrintPgid (pin_expr[EVO_PinState::PAT].GetPgid (), file, indent + 1);
	(void) fprintf (file, "\n%sPins disconnected from the DUT during suspend:\n", EV_NS(Indent (indent)));
	PrintPgid (pin_expr[EVO_PinState::DISC].GetPgid (), file, indent + 1);

	pin_state_mcl.DebugDump (file, indent);
}

/* ************************************************************************* */
 
const char *EVO_PinState::
Id__vtl () const
{
	char buff[256];
	sprintf (buff, "EVO_PinState(%s) %s", EV_NS(((EVO_PinState*)this) -> GetName ()), EV_NS((*this).to_cmd_line ()));
	return EV_Buffer::Submit (buff);
}

/* ************************************************************************* */

#if PHASE_EXEC_LIB

boolean EVO_PinState::
ExecPrep__vtl ()
{
StackContext stkCtx(this);                          // Push BaseSymbol ptr onto stack

   Region_Timer rt( "EVO_PinState::ExecPrep__vtl", __FILE__, __LINE__, this );
	if (!mcl_up_to_date) {
		pin_state_mcl.Zap ();

		if (pin_expr[EVO_PinState::OFF].GetPgid ().NumPins () > 0)
			pin_state_mcl.AddHwCell (NULL, 
				(EVO_PinGroupExpr *)&pin_expr[EVO_PinState::OFF], EVp_SUSPEND, EVr_PIN_STATE_OFF);
		if (pin_expr[EVO_PinState::ON_LO].GetPgid ().NumPins () > 0)
			pin_state_mcl.AddHwCell (NULL, 
				(EVO_PinGroupExpr *)&pin_expr[EVO_PinState::ON_LO], EVp_SUSPEND, EVr_PIN_STATE_ON_LO);
		if (pin_expr[EVO_PinState::ON_HI].GetPgid ().NumPins () > 0)
			pin_state_mcl.AddHwCell (NULL, 
				(EVO_PinGroupExpr *)&pin_expr[EVO_PinState::ON_HI], EVp_SUSPEND, EVr_PIN_STATE_ON_HI);
		if (pin_expr[EVO_PinState::PAT].GetPgid ().NumPins () > 0)
			pin_state_mcl.AddHwCell (NULL, 
				(EVO_PinGroupExpr *)&pin_expr[EVO_PinState::PAT], EVp_SUSPEND, EVr_PIN_STATE_PAT);
		if (pin_expr[EVO_PinState::DISC].GetPgid ().NumPins () > 0)
			pin_state_mcl.AddHwCell (NULL, 
				(EVO_PinGroupExpr *)&pin_expr[EVO_PinState::DISC], EVp_SUSPEND, EVr_PIN_STATE_DISC);

		mcl_up_to_date = TRUE;
	}
	return TRUE;
}

/* ************************************************************************* */

boolean EVO_PinState::
Execute__vtl ()
{
StackContext stkCtx(this);                          // Push BaseSymbol ptr onto stack

   Region_Timer rt( "EVO_PinState::Execute__vtl", __FILE__, __LINE__, this );
   ProfilerTimer pt( "Execute", __FILE__, __LINE__, this );
	if ((this != NULL) && ExecPrep ()) {
		(void) pin_state_mcl.Execute ();
		return TRUE;
	}

	return FALSE;
}

#endif
