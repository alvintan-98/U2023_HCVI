#ifndef TC_DRIVER_COMM_HXX
#define TC_DRIVER_COMM_HXX
/**
 *  	tc_driver_comm.hxx
 *
 *  	This class provides the basic communication between TC and TPA
 *  
 *  	All communication is handshaked and synchronous between the processes
 *
 *
 *
 * 	This class is intended to serve as a base class for arbitrary communication
 * 	between these 2 processes.  The calling layer would be implemented as a sub-class
 * 	with appropriate API to support whatever communication is needed.
 *
 * 	The implementation is located in /vobs/src/rtus/tc_drivers
 *
 *  	12/7/2004 B Brune
 *
 */

#include <tr_typedefs.h>
#define TDC_BUFFER_SIZE	4096
#define TDC_MAX_BLOCKS  1

#define TDC_ERROR_SYNC	-3
#define TDC_ERROR_DONE	-4
#define TDC_ERROR_SIZE  -5
#define TDC_ERROR_MALLOC -6

 // this is a simple synchronous protocal.  Reads and writes are int32s.
class tc_comm_buffer {

	volatile int32 buffer[TDC_BUFFER_SIZE];

	volatile int32* read_ptr;
	volatile int32* write_ptr;

	volatile boolean read_enable;
	volatile boolean comm_done;

	volatile int32 read_size;


	public:

	tc_comm_buffer(){ init(); };

	int write( int32 count, int32* data);
	int read(int32& count, int32* data);
	void init();
	void ready() { comm_done = FALSE; }
	void quit() { comm_done = TRUE; }

	boolean read_enable_set() { return read_enable; }
	void set_read_enable() { read_enable = TRUE; }
	int get_read_size() { return read_size; }
};

class tc_driver_comm {



	public:

	enum comm_direction {
		TPA_2_TC,
		TC_2_TPA
	};

	enum comm_type {
		GTOM,
		OVI
	};

	tc_driver_comm(comm_direction d) { init(d); };

	int writeData(comm_direction d, int32 elem_count, int32 elem_size, int32* data );

	int readData( comm_direction d, int &size, int32*& data);

	void commReady(comm_direction d, comm_type t);
	void commQuit(comm_direction d);

	boolean dataWaiting( comm_direction d);

	comm_type getDriverType()
	{
		return driver_type;
	}

	private:

	// tc -> tpa buffer
	tc_comm_buffer tc2tpa_buffer;
	// tpa -> tc buffer
	tc_comm_buffer tpa2tc_buffer;

	// pointers to the multi-block output heap buffers
	int32 *tc2tpa_heap_buffer_ptr;
	int32 *tpa2tc_heap_buffer_ptr;
	
	// quit flag
	volatile boolean comm_done;
	volatile int32 num_blocks;
	comm_type driver_type;
	void init(comm_direction d);

	// copy constructor not supported
	tc_driver_comm( const tc_driver_comm *other );

	// default constructor not supported
	tc_driver_comm();

};

void tc_driver_quit();

#endif
