#ifdef UNUSED_CADENCE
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

#include <vme/VMEBridge.hxx>
#include <vme/vme_api.h>
#include <mtplib/evx_typedefs.hxx>
#include <string.h>
#include <memory.h>

// ****************************************************************************
// *                                                                          *
// *                                VMEBridgeCore                             *
// *                                                                          *
// ****************************************************************************

#define MAX_VME_INTERRUPTS 10

class VMEBridgeCore {
    public:
	vme_bus_handle_t        bus_handle;
	VMEWindow              *windows;
	uint32_t                bus_active;
	vme_interrupt_handle_t  interrupt_hdls[MAX_VME_INTERRUPTS];
	uint32_t		interrupt_vecs[MAX_VME_INTERRUPTS];
	uint8_t			interrupt_lvls[MAX_VME_INTERRUPTS];
    private:
	bool activate();
    public:
	VMEBridgeCore();
	~VMEBridgeCore();

	bool SetByteSwap( bool DoByteSwap );

	bool Probe( uint32_t VMEAddr, vme_addr_mod_t AddrMode = VME_A32SD );
	VMEWindow *OpenWindow( uint32_t vme_addr, uint32_t size,
			       vme_addr_mod_t addr_mode = VME_A32SD,
			       vme_master_ctl_flags_t Flags = (vme_master_ctl_flags_t) 0 );
};

bool VMEBridgeCore::
activate() {
    if( !bus_active ) {
	// Initialize the bus handle
	if( vme_init(&bus_handle) ) {
	    return false;
	}

	// Mark the bus as active
	bus_active = 1;

	// Make the window objects
	windows = new VMEWindow[VME_MAX_WINDOWS];    
    }
    return bus_active;
}

VMEBridgeCore::
VMEBridgeCore() : bus_handle(0), bus_active(0), windows(NULL) {
}

VMEBridgeCore::
~VMEBridgeCore() {

    // Close and delete all windows
    delete [] windows;

    // If the bus is active, terminate it
    if( bus_active )
	vme_term(bus_handle);
}

bool VMEBridgeCore::
SetByteSwap( bool DoByteSwap ) {

    // Make sure the
    VMEWindow *bs_win = OpenWindow( 0xFF00, 0x10, VME_A16U );

    // Make sure the window opened
    if( bs_win == NULL )
	return false;

    // Map the memory
    volatile int16 *bs_mem = (int16*) bs_win->Map();

    // Default the return value to false
    bool rv = false;

    // Make sure we have the mapped memory segment
    if( bs_mem ) {
    
	// Clear/read the bus error status
	vme_check_bus_error( bus_handle );

	// Set the byteswap accordingly
	bs_mem[0] = DoByteSwap ? 0x01FF : 0x08FF;

	// Make sure there wasn't a bus error and the value really got set
	if( !vme_check_bus_error( bus_handle ) &&
		bs_mem[0] == ( DoByteSwap ? 0x01FF : 0x08FF ) ) {
	    rv = true;
	}    
    }

    // Close the window
    bs_win->Close();

    // Return our status
    return rv;
}

bool VMEBridgeCore::
Probe( uint32_t vme_addr, vme_addr_mod_t addr_mode ) {

    // Open the window
    VMEWindow *img = OpenWindow( vme_addr, 4, addr_mode );

    // Make sure the window opened
    if( img == NULL || !img->IsOpen() )
	return false;

    // Map the window
    volatile void *addr = img->Map();

    // Make sure we mapped okay
    if( addr == NULL || addr == ((void*) -1) ) {
	img->Close();
    	return false;
    }

    // Clear any outstanding vme bus errors
    vme_check_bus_error( bus_handle );

    // Read back a byte
    volatile int32_t tmp = *( (volatile const int32_t*) addr );
    //memcpy( &tmp, (const void*) addr, sizeof(tmp) );

    // Get the status
    bool berr = vme_check_bus_error( bus_handle );

    // Close the window
    img->Close();

    return !berr;
}

VMEWindow *VMEBridgeCore::
OpenWindow( uint32_t vme_addr, uint32_t size,
	    vme_addr_mod_t addr_mode,
	    vme_master_ctl_flags_t flags ) {

    vme_master_handle_t mhandle = NULL;
    void *phys_addr = NULL;
    int rval;

    // Activate the subsystem if it hasn't already been done
    if( !activate() ) return NULL;

    // Create the window
    if( vme_master_window_create( bus_handle, &mhandle, vme_addr, addr_mode,
				  size, flags, phys_addr ) ) {
	return NULL;
    }

    // Make sure the handle is valid
    if( mhandle == NULL ) {
	return NULL;
    }

    // Find the matching handle or the first open location
    int iter, loc = -1;
    for( iter = VME_MAX_WINDOWS-1; iter >= 0; iter-- ) {

	// If we have a match, set the location and bail
	if( windows[iter].Handle() == mhandle ) {
	    loc = iter;
	    break;
	}

	// If we have an empty slot set the location and keep looking
	if( windows[iter].Handle() == NULL ) {
	    loc = iter;
	}
    }

    // No more locations, exit with a NULL
    if( loc == -1 ) {
	return NULL;
    }

    // Setup the object
    windows[loc].SetOpen( mhandle, vme_addr, size, addr_mode, flags );

    // Return the object
    return &windows[loc];
}
static VMEBridgeCore vme_core;

// ****************************************************************************
// *                                                                          *
// *                                 VMEWindow                                *
// *                                                                          *
// ****************************************************************************

VMEWindow::
VMEWindow() : id(NULL), is_open(false), vptr(NULL), refs(0), vme_addr(0),
    size(0), addr_mode(VME_A32SD), flags((vme_master_ctl_flags_t) 0) {
    // Nothing to do
}

VMEWindow::
~VMEWindow() {

    // If it is mapped, unmap it
    if( vptr ) {
	vme_master_window_unmap( vme_core.bus_handle, id );
    }

    // Release the window if we are attached
    vme_master_window_release( vme_core.bus_handle, id );
}

void VMEWindow::
Close() {

    // Make sure we're the last reference
    if( is_open && --refs <= 0 ) {

	// If it is mapped, unmap it
	if( vptr ) {
	    if( !vme_master_window_unmap( vme_core.bus_handle, id ) ) {
		vptr = NULL;
	    }
	}
    
	// Release the window if we are attached
	if( !vme_master_window_release( vme_core.bus_handle, id ) ) {
	    id = NULL;
	    is_open = false;
	    refs = 0;
	    vme_addr = 0;
	    size = 0;
	    addr_mode = VME_A32SD;
	    flags = (vme_master_ctl_flags_t) 0;
	}
    }
}

bool VMEWindow::
SetOpen( vme_master_handle_t handle, uint32_t VMEAddr, uint32_t Size,
	 vme_addr_mod_t AddrMode, vme_master_ctl_flags_t Flags ) {

    if( !is_open ) {
	id        = handle;
	vme_addr  = VMEAddr;
	size      = Size;
	addr_mode = AddrMode;
	flags     = Flags;
	is_open   = true;
	refs       = 0;
    }

    refs++;

    return true;	// Fix For Compiler Warning: "warning: control reaches end of non-void function"
}

volatile void *VMEWindow::
Map() {
    if( vptr == NULL || vptr == (void*) 0xFFFFFFFF ) {
	vptr = vme_master_window_map( vme_core.bus_handle, id, 0 );
    }
    return vptr;
}

// ****************************************************************************
// *                                                                          *
// *                                 VMEBridge                                *
// *                                                                          *
// ****************************************************************************

VMEBridge::
VMEBridge() {
    // Nothing to do
}

VMEBridge::
~VMEBridge() {
    // Nothing to do
}

bool VMEBridge::
Probe( uint32_t VMEAddr, vme_addr_mod_t AddrMode ) {
    return vme_core.Probe( VMEAddr, AddrMode );
}

volatile void *VMEBridge::
MapWindow( uint32_t VMEAddr, uint32_t Size, vme_addr_mod_t AddrMode,
	    vme_master_ctl_flags_t Flags ) {
    VMEWindow *win = vme_core.OpenWindow( VMEAddr, Size, AddrMode, Flags );
    return win ? win->Map() : NULL;
}

#endif // UNUSED_CADENCE
