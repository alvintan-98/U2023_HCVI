#ifndef _CPINDEF_H
#define _CPINDEF_H
//#include "handdefs.h"
#include <list>
using namespace std;

#define MAX_PIN_NAME_SIZE 32

// do not mofdify CPinDef
// exactly same as Aslhandler.cpp
// required for backward compatibility
class DEVICES_CLASS CPinDef
{
public:
	BYTE	logic;			// positive or negative
	BYTE	latched;		
	BYTE	pinNo;			// registerNo actually
	CPinDef()
	{ 
		logic = 0;			// pos logic 
		latched = FALSE; 
		pinNo = 0; 
	}
	CPinDef(BYTE param_logic, BYTE param_latched, BYTE param_pin)
	{
		logic = param_logic; 
		latched = param_latched; 
		pinNo = param_pin; 
	};
};

// do not mofdify CPinDef
// exactly same as Aslhandler.cpp
// required for backward compatibility
class DEVICES_CLASS CBinningDef
{
public:
	BYTE	type;			// BCD, PARALLEL, HEX
	BYTE	pinNo[8];		// different type has different pin def
	// improve it later
	CBinningDef(){type = 1;}	// BCD binning
};

class DEVICES_CLASS CPinDefElement : public CPinDef
{
public:
	char	PinName[MAX_PIN_NAME_SIZE];
	BOOL	latched;	// is currently latched ?
	BOOL	active;		// is pin active ?
	char	group;		// part of which group ?

	CPinDefElement*	next;
	CPinDefElement* prev;

	CPinDefElement() : CPinDef()
	{	
		strcpy(PinName, "none");
		latched = FALSE;
		active = FALSE;
		group = 0;
		next = NULL;
		prev = NULL;
	}
	CPinDefElement(char* name, BYTE param_logic, BYTE param_latched, BYTE param_pin) :
		CPinDef(param_logic, param_latched, param_pin)
	{
		if(strlen(name) < 32)
			strcpy(PinName, name);
		else
			strcpy(PinName, "none");
		latched = FALSE;
		active = FALSE;
		group = 0;
		next = NULL;
		prev = NULL;
	}
};

#endif CPINDEF_H
