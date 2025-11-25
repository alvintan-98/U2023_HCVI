#ifdef UNUSED_CADENCE
#ifndef VMEBRIDGE_HXX
#define VMEBRIDGE_HXX

//
// Copyright (C) LTX 2005
//               ALL RIGHTS RESERVED
//
// Author: Eric von Bayer
// Module: VMEBridge.hxx
// Created: Dec 07, 2005
// Description: This is the definition for a C++ object to handle a
// lot of the interface to the VME driver code. 
//

#include <vme/vme.h>
#include <vme/vme_api.h>

const uint32_t VME_MAX_WINDOWS = 8;


class VMEWindow {
    private:
	vme_master_handle_t id;
	bool is_open:1;
	volatile void *vptr;
	int refs;
	uint32_t vme_addr;
	uint32_t size;
	vme_addr_mod_t addr_mode;
	vme_dwidth_t data_max_width;
	vme_master_ctl_flags_t flags;

    private:
	friend class VMEBridgeCore;

	VMEWindow();
	~VMEWindow();

	bool SetOpen( vme_master_handle_t handle, uint32_t VMEAddr, uint32_t Size,
		      vme_addr_mod_t AddrMode, vme_master_ctl_flags_t Flags );
    public:

	bool IsOpen() { return is_open; }
	vme_master_handle_t Handle() { return id; }
	uint32_t Size() { return size; }
	uint32_t Addr() { return vme_addr; }
	vme_addr_mod_t AddrMode() { return addr_mode; }

	void Close();
	volatile void *Map();

};

class VMEBridge {
    public:
	VMEBridge();
	~VMEBridge();

	// Utility functions

	// Detection functions
	bool Probe( uint32_t VMEAddr, vme_addr_mod_t AddrMode = VME_A32UD );

	volatile void *MapWindow( uint32_t VMEAddr, uint32_t Size,
			 vme_addr_mod_t AddrMode = VME_A32UD,
			 vme_master_ctl_flags_t Flags = (vme_master_ctl_flags_t) VME_CTL_PWEN );

	// Interrupt functions
	bool AttachInterrupt( int vector, int level );
};

#endif /* VMEBRIDGE_HXX */
#endif // UNUSED_CADENCE
