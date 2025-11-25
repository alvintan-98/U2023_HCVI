// Gpio_pins.h: interface for the GpioPins class.
//
//////////////////////////////////////////////////////////////////////

#include "comdevice.h"
#include "pindef.h"

#ifndef _GPIO_PINS_H
#define _GPIO_PINS_H

#define MAX_SITE_IN_GPIO_HANDLER 4

enum
{
	POSITIVE_LOGIC_OUTPUT,
	NEGATIVE_LOGIC_OUTPUT,
	POSITIVE_LOGIC_LATCHED_INPUT,
	NEGATIVE_LOGIC_LATCHED_INPUT,
	POSITIVE_LOGIC_LEVEL_INPUT,
	NEGATIVE_LOGIC_LEVEL_INPUT,
};	// type in create_pin(..) etc.

enum
{
	J2_CONNECTOR_IF_CARD,
	DB25_ON_J2,
	J3_CONNECTOR_IF_CARD,
	DB25_ON_J3,
	J4_CONNECTOR_IF_CARD,
	DB25_ON_J4,
	J5_CONNECTOR_IF_CARD,
	DB37_ON_J3,
};	// mapping in configure_pin(..) etc.

//typedef list <CPinDefElement *> Pinlist;

class DEVICES_CLASS GpioPins : public CommDevice  
{
private:
	USHORT  handler_op[2];
public:
	GpioPins();
	virtual ~GpioPins();

	// linked list helper functions
	// should be private???
	short insert(CPinDefElement* pE, USHORT site);
	short remove(char* name, USHORT site);
	CPinDefElement* find(char* name, USHORT site);

	void initialize();
	unsigned short get_register(USHORT reg_no);
	void set_register(USHORT reg_no, USHORT val);

	CPinDefElement* create_pin(char* name, USHORT site, USHORT type, BYTE reg_pin);
	short delete_pin(char* name, USHORT site);
	USHORT map_pin(USHORT pin, USHORT mapping);
	USHORT unmap_pin(USHORT pin, USHORT mapping);

	short reset_latched_pin(char* name, USHORT site);
	short reset_all_latches();

	short scan_input_pin(char* name, USHORT site);
	short scan_all_inputs();

	void gather(BOOL start);
	short update_ports();
	short clear_output_pin(char* name, USHORT site);
	short clear_all_outputs();
	short set_output_pin(char* name, USHORT site);
	short set_all_outputs();

	CPinDefElement*	m_sitePins[MAX_SITE_IN_GPIO_HANDLER];
	CBinningDef		binningDef[MAX_SITE_IN_GPIO_HANDLER];
	UINT			m_j_conn[MAX_SITE_IN_GPIO_HANDLER];
//	CPinDef			m_syncPin;
};

#endif _GPIO_PINS_H