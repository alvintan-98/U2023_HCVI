#ifndef PIN_STATE_HXX
#define PIN_STATE_HXX

#include <symtab.hxx>
#include <MasterCellList.hxx>

#define PIN_STATE_ERROR	'^'
#define PIN_STATE_NC	'.'
#define PIN_STATE_OFF	'x'
#define PIN_STATE_ON_LO	'0'
#define PIN_STATE_ON_HI	'1'
#define PIN_STATE_PAT	'P'
#define PIN_STATE_DISC	'z'

class EVO_PinState : public BaseSymbol {

public:
	enum PinStateTypes {
		OFF,
		ON_LO,
		ON_HI,
		PAT,
		DISC,
		LAST_PIN_STATE_TYPE
	}; 

private:
	Expr	pin_expr[LAST_PIN_STATE_TYPE];
	EV_Mcl	pin_state_mcl;
	int	mcl_up_to_date;
	char	pin_state[EV_MAX_POSSIBLE_PINS];

	void SortOutPinGroup (const EV_Pgid &suspend_pin, char old_state, char new_state);
	void PrintPgid (EV_Pgid pins, FILE *file, unsigned int indent) const;

public:
	EVO_PinState (const char *name = NULL);
	EVO_PinState (const EVO_PinState &other);
	~EVO_PinState ();

	void SetState (EV_Pgid pins, char state); 	//set the given pins to the given state
	char GetState (EV_Pgid pin) const; 		//get the state of one pin
	int GetState (EV_Pgid pins, char *states) const;//get the states of the given pins, 
							//number of states is returned via the function return

	const EV_Pgid OffPins () const;	//pins with driver off state during suspend 
	const EV_Pgid OnLoPins () const;	//pins with driver state to on and drive low during suspend
	const EV_Pgid OnHiPins () const;	//pins with driver state to on and drive high during suspend
	const EV_Pgid PatPins () const;	//pins with driver state that follow the pattern during suspend
	const EV_Pgid DiscPins () const;	//disconnect these pins from DUT during suspend

	int NumOffPins () const;	//number of pins in various catagories
	int NumOnLoPins () const;
	int NumOnHiPins () const;
	int NumPatPins () const;
	int NumDiscPins () const;

	EV_Mcl &GetMcl ();

	const EV_Pgid Pins (EVO_PinState::PinStateTypes type) const;
	int NumPins (EVO_PinState::PinStateTypes type) const;

	virtual void DebugDump__vtl(FILE *file = stderr, unsigned int indent = 0, const char* selector = NULL) const;
	virtual const char *Id__vtl () const;

#if PHASE_EXEC_LIB || PHASE_EXEC_TOOLS || PHASE_TM
	virtual boolean ExecPrep__vtl();
	virtual boolean Execute__vtl();
#endif
};
inline EV_Mcl &EVO_PinState::GetMcl () { return pin_state_mcl; }

#endif
