#ifndef REG_HANDLER_HXX
#define REG_HANDLER_HXX
/* *****************************************************************************
	RegHandler.hxx
	Created: Mark Deome
	Purpose: Class definition for new register jump table that is
		 dynamically generated vs. the c-struct method that was
		 previously generated via RDBU.
	History:
		 6-11-97 .MED.	Original.
		 6-17-97 .vas.	Added GetWritePtr member function.
		10-12-99 .MED.	Added Generic callback and search support.

   ***************************************************************************** */
#if TPA

#include <register_names.h>

enum ev_RegReadControlSelect {
    EVr_NormalReadReg,			/* Normal read routines... */
    EVr_AllPinReadReg,			/* All pin read routines... */
    EVr_MaxReadRegControl
};

enum ev_RegControlSelect {
    EVr_NormalReg,			/* Normal write routines... */
    EVr_AllPinWriteReg,			/* All pin write routines... */
    EVr_StoredStateReg,			/* Stored state generation routines... */
    EVr_AllPinWriteSSReg,		/* Stored state generation during All Pin... */
    EVr_CustomCallback,			/* Generic callback mechanism for writes */
    EVr_MaxRegControl
};

enum ev_RegControlIntent {
    EVr_AllPinWriteOff,
    EVr_AllPinWriteOn,
    EVr_StoredStatedOff,
    EVr_StoredStatedOn,
    EVr_MaxRegIntent
};
const char *evR_GetRegIntentName (ev_RegControlIntent);

#define EV_REGFLAG_DIGSS 0x1

typedef void (*evRegWritePtr)(reg_names, int, int32);
typedef int (*evRegReadPtr)(reg_names, int);
typedef evRegWritePtr evRegWriteSet[EVr_MaxRegControl];
typedef evRegReadPtr  evRegReadSet[EVr_MaxReadRegControl];


class ev_RegHandler {
    public:
	ev_RegHandler ();
	~ev_RegHandler ();
	
	void Reset ();				/* Resets and rebuilds jump table */
	void BusReset ();				/* Resets HW bus for repower tester */
	void UpdateControl (ev_RegControlIntent);	/* Implied setting of control mode */
	void Configure (reg_names, evRegReadPtr, const evRegWriteSet &);/* Access to configure jump table */
 	void Configure (reg_names,const evRegReadSet &, const evRegWriteSet &);/* Access to configure jump table */
        evRegWritePtr GetWritePtr (reg_names reg);  /* returns currently selected write routine pointer */
	boolean CheckFlag (reg_names reg, char flag);

	void Write (reg_names reg, int t_pin, int32 value) const;
	int Read (reg_names reg, int t_pin) const;

	ev_RegReadControlSelect GetReadControl () const;

	boolean InAllPin () const;
	boolean InStoredStates () const;

    private:
	ev_RegControlSelect WriteControl;
        ev_RegReadControlSelect ReadControl;
	evRegWritePtr WriteArr[EVr_MaxRegControl][LAST_REG + 1];
	evRegReadPtr  ReadArr[EVr_MaxReadRegControl][LAST_REG + 1];
	char FlagArr[LAST_REG + 1];
	boolean TLBD2_installed;
	boolean set_TLBD2_installed;

	void ConfigureFlags (); /* Set appropriate flags in FlagArr for all registers */
	void ClearFlags ();     /* Reset all FlagArr values to 0 */

		/* The following are not supported */
	ev_RegHandler &operator = (const ev_RegHandler &);
	ev_RegHandler (const ev_RegHandler &);
};
inline boolean ev_RegHandler::InAllPin () const		
{ return ((WriteControl == EVr_AllPinWriteReg) || (WriteControl == EVr_AllPinWriteSSReg)) ? TRUE : FALSE; }
inline boolean ev_RegHandler::InStoredStates () const
{ return ((WriteControl == EVr_StoredStateReg) || (WriteControl == EVr_AllPinWriteSSReg)) ? TRUE : FALSE; }

extern ev_RegHandler &evReg;			/* Defined in $ms/tpa_lib/server/tpa_globals.cxx */

void ev_DefHWPConfig (reg_names);		/* Default HWP configuration routine */
void ev_Ex1HWPConfig (reg_names);		/* Exception one configuration routine */
void ev_Ex2HWPConfig (reg_names);		/* Exception two configuration routine */

#endif		/* #if TPA */
#endif		/* #ifndef REG_HANDLER_HXX */
