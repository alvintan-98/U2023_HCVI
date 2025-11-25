// Gpio_pins.cpp: implementation of the GpioPins class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "Gpio_pins.h"

// DX 0-15	16 - REG 0
// DX 15-31	16 - REG 1
// DX 31-35 4  - REG 0 - LATCH
// DX 255	14 - NONE
// note: not all pins are defined for J4 and DJ4

#define MAX_NUMBER_OF_MAPPINGS	8
#define MAX_AVAILABLE_PIN_TYPE	36		

USHORT pinmap[MAX_AVAILABLE_PIN_TYPE][MAX_NUMBER_OF_MAPPINGS + 1] =
{
//	DX		J2		DJ2		J3		DJ3		J4		DJ4		J5		DJ5	
	{0,		0,		0,		1,		1,		0,		0,		1,		1},
	{1,		0,		0,		2,		20,		0,		0,		2,		14},
	{2,		0,		0,		3,		2,		0,		0,		4,		15},
	{3,		0,		0,		4,		21,		0,		0,		5,		3},
	{4,		0,		0,		5,		3,		0,		0,		7,		4},
	{5,		0,		0,		6,		22,		0,		0,		8,		17},
	{6,		0,		0,		7,		4,		0,		0,		10,		18},
	{7,		0,		0,		8,		23,		0,		0,		11,		6},
	{8,		0,		0,		10,		24,		0,		0,		13,		7},
	{9,		2,		14,		11,		6,		0,		0,		14,		20},
	{10,	4,		15,		12,		25,		0,		0,		16,		21},
	{11,	0,		0,		13,		7,		0,		0,		17,		9},
	{12,	0,		0,		14,		26,		0,		0,		19,		10},
	{13,	0,		0,		15,		8,		0,		0,		21,		11},
	{14,	0,		0,		16,		27,		0,		0,		22,		24},
	{15,	0,		0,		17,		9,		0,		0,		23,		12},

	{16,	0,		0,		0,		0,		0,		0,		0,		0},
	{17,	0,		0,		0,		0,		0,		0,		0,		0},
	{18,	0,		0,		0,		0,		0,		0,		0,		0},
	{19,	0,		0,		0,		0,		0,		0,		0,		0},
	{20,	0,		0,		19,		10,		0,		0,		0,		0},
	{21,	24,		25,		20,		29,		0,		0,		0,		0},
	{22,	0,		0,		21,		11,		0,		0,		0,		0},
	{23,	0,		0,		22,		30,		0,		0,		0,		0},
	{24,	1,		1,		23,		12,		1,		1,		0,		0},
	{25,	3,		2,		24,		31,		3,		2,		0,		0},
	{26,	5,		3,		25,		13,		5,		3,		0,		0},
	{27,	7,		4,		26,		32,		7,		4,		0,		0},
	{28,	9,		5,		27,		14,		9,		5,		0,		0},
	{29,	11,		6,		28,		33,		11,		6,		0,		0},
	{30,	13,		7,		29,		15,		0,		0,		0,		0},
	{31,	15,		8,		30,		34,		0,		0,		0,		0},

	{32,	8,		17,		32,		35,		19,		10,		15,		8},
	{33,	20,		23,		33,		17,		21,		11,		0,		0},
	{34,	0,		0,		34,		36,		0,		0,		25,		13},
	{35,	0,		0,		35,		18,		0,		0,		20,		23},

/*	{255,	6,		16,		9,		5,		2,		14,		3,		2},
	{255,	10,		18,		18,		28,		4,		15,		6,		16},
	{255,	12,		19,		31,		16,		6,		16,		9,		5},
	{255,	14,		20,		36,		37,		8,		17,		12,		19},
	{255,	16,		21,		37,		19,		10,		18,		18,		22},
	{255,	18,		22,		38,		0,		12,		19,		24,		25},
	{255,	21,		11,		39,		0,		13,		7,		26,		0},
	{255,	22,		24,		40,		0,		14,		20,		0,		0},
	{255,	23,		12,		0,		0,		15,		8,		0,		0},
	{255,	25,		13,		0,		0,		16,		21,		0,		0},
	{255,	26,		0,		0,		0,		17,		9,		0,		0},
	{255,	0,		0,		0,		0,		18,		22,		0,		0},
	{255,	0,		0,		0,		0,		20,		23,		0,		0},
	{255,	0,		0,		0,		0,		22,		24,		0,		0},
	{255,	0,		0,		0,		0,		23,		12,		0,		0},
	{255,	0,		0,		0,		0,		24,		25,		0,		0},
	{255,	0,		0,		0,		0,		25,		13,		0,		0},
	{255,	0,		0,		0,		0,		26,		0,		0,		0},
*/
};

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

GpioPins::GpioPins()
{
	// initialize registers
	set_register(0,0);
	set_register(1,0);
	// initialize data arrays
	memset(m_sitePins, 0, sizeof(CPinDefElement*) * MAX_SITE_IN_GPIO_HANDLER);
	memset(binningDef, 0, sizeof(CBinningDef) * MAX_SITE_IN_GPIO_HANDLER);
}

GpioPins::~GpioPins()
{

}

USHORT GpioPins::get_register(USHORT reg_no)
{
	switch(reg_no)
	{
	case 0:
		return handler_op[1];
	case 1:
		return handler_op[2];
	}
	return -1;
}

void GpioPins::set_register(USHORT reg_no, USHORT val)
{
	switch(reg_no)
	{
	case 0:
		handler_op[1] = val;
		break;
	case 1:
		handler_op[1] = val;
		break;
	}
}

CPinDefElement* GpioPins::create_pin(char* name, USHORT site, USHORT type, BYTE pin)
{
	if(!find(name, site))
	{
		BYTE logic, latched;
		if((type & POSITIVE_LOGIC_OUTPUT) || (type & POSITIVE_LOGIC_LATCHED_INPUT) ||
			(type & POSITIVE_LOGIC_LEVEL_INPUT))
			logic = 0;	// pos logic
		else
			logic = 1;	// neg logic
		if((type & POSITIVE_LOGIC_LATCHED_INPUT) || (type & NEGATIVE_LOGIC_LATCHED_INPUT))
			latched = TRUE;
		else
			latched = FALSE;

		CPinDefElement* nPin = new CPinDefElement(name, logic, latched, pin);
		insert(nPin, site);
		return nPin;
	}
	return NULL;
}

short GpioPins::delete_pin(char* name, USHORT site)
{
	return remove(name, site);
}

short GpioPins::insert(CPinDefElement* pE, USHORT site)
{
	if(!find(pE->PinName, site))
	{
		pE->prev = NULL;
		pE->next = m_sitePins[site];
		if(m_sitePins[site])
			m_sitePins[site]->prev = pE;
		m_sitePins[site] = pE;
		return TRUE;
	}
	return FALSE;
}

short GpioPins::remove(char* name, USHORT site)
{
	CPinDefElement* ptr = find(name, site);
	if(ptr)
	{
		(ptr->prev)->next = ptr->next;
		delete ptr;
		return TRUE;
	}
	return FALSE;
}

CPinDefElement* GpioPins::find(char* name, USHORT site)
{
	if(site < MAX_SITE_IN_GPIO_HANDLER)
	{
		CPinDefElement* ptr = m_sitePins[site];
		while(ptr)
		{
			if(!strcmp(name, ptr->PinName))
				return ptr;
			ptr = ptr->next;
		}
	}
	return NULL;
}

USHORT GpioPins::map_pin(USHORT pin, USHORT mapping)
{
	short i = 0;
	if(mapping > MAX_NUMBER_OF_MAPPINGS)
		return FALSE;
	while(i <= MAX_AVAILABLE_PIN_TYPE)
	{
		if(pinmap[i][mapping + 1] == pin)
			return pinmap[i][0];
	}
	return FALSE;
}

USHORT GpioPins::unmap_pin(USHORT pin, USHORT mapping)
{
	short i = 0;
	if(mapping > MAX_NUMBER_OF_MAPPINGS)
		return FALSE;
	while(i <= MAX_AVAILABLE_PIN_TYPE)
	{
		if(pinmap[i][0] == pin)
			return pinmap[i][mapping + 1];
	}
	return FALSE;
}

