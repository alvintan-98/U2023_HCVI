/**
 *  	tc_driver_comm.hxx
 *
 *  	This class provides the basic communication between TC and TPA
 *  
 *  	All communication is handshaked and synchronous between the processes
 *
 * 	It goes something like this:
 *
 * 	tpa: get pointer to top of TPA_2_TC buffer
 * 	tpa: set the number of int32's we are going to write
 * 	tpa: set the number of blocks needed (1 handshake per block) 
 * 	tpa: write the data
 * 	tpa: set read_size to number of int32's written
 * 	tpa: set read_enable TRUE
 * 	tpa: enter wait loop on read_enable waiting for it to go FALSE
 *
 * 	tc:  in wait loop on read_enable / comm_done
 * 	tc:  check comm_done, if TRUE then return to caller
 * 	tc:  get pointer to top of TPA_2_TC buffer
 * 	tc:  read read_size bytes 
 * 	tc:  set read_enable FALSE
 * 	tc:  pass data up call stack
 *
 * 	tpa: if communication is complete, set comm_done to TRUE
 *
 *
 * 	This class is intended to serve as a base class for arbitrary communication
 * 	between these 2 processes.  The calling layer would be implemented as a sub-class
 * 	with appropriate API to support whatever communication is needed.
 *
 *
 *  	12/7/2004 B Brune
 *
 */

#include <tpa_stage3.h>
#include <unistd.h>
#include <string.h>


extern int ev_usleep_to_nanosleep (int usecs); // found in ev_GetTime.cxx

// this is microseconds
#define TDC_SNOOZE	200

// multi block size output buffer 
static int32 heap_buffer[TDC_BUFFER_SIZE * TDC_MAX_BLOCKS];

// ****************
// public methods *
// ****************

 // write count int32s
int
tc_comm_buffer::write( int32 count, int32* data )
{
	int32* data_ptr = data;
	// this is a synchronus protocol, so wait for read_enable to clear (other side still reading)
	while(( read_enable ) && (!comm_done))  ev_usleep_to_nanosleep(TDC_SNOOZE);

	write_ptr = buffer;
	int jj;
	for( jj = 0; (jj < count) && !comm_done; jj++ )
	{
		*write_ptr++ = *data_ptr++;
	}
	read_size = jj;
	read_enable = TRUE;

	return comm_done;
}

// read count int32s
int
tc_comm_buffer::read( int32& count, int32* data )
{
	int32* data_ptr = data;
	// wait for read_enable
	while(( read_enable == 0 ) && !comm_done)  ev_usleep_to_nanosleep(TDC_SNOOZE);

	read_ptr = buffer;
	int ii;
	int r_size = get_read_size();
	for( ii = 0; (ii < r_size & !comm_done); ii++ )
	{
		*data_ptr++ = *read_ptr++;
	}

	count = ii;
	read_enable = FALSE;

	return comm_done;
}

// note:  arrays of elem_size_bytes must be on int32 boundaries
int
tc_driver_comm::writeData(comm_direction direction, int32 elem_count, int32 elem_size_bytes, int32 *ptr)
{
	tc_comm_buffer *buffer = NULL;
	//int32 *data_ptr;
	switch ( direction )
	{
	    case TPA_2_TC:

		buffer = &tpa2tc_buffer;

	    break;

	    case TC_2_TPA:

		buffer = &tc2tpa_buffer;

	    break;
	}

	int elem_size_ints = (elem_size_bytes +3) / 4;  

	// does it all fit?
	if ( elem_count * elem_size_ints < TDC_BUFFER_SIZE )
	{
		// great, jam it
		num_blocks = 1;
		buffer->write(elem_count * elem_size_ints, (int32*)ptr);
	}
	// well does just one fit ??
	//
	//else if ( elem_size_ints < TDC_BUFFER_SIZE )
	//{
	//	num_blocks = elem_count;
	//	data_ptr = (int32*)ptr;
	//	for (int32 ii = 0; (ii < elem_count) && !comm_done; ii++ )
	//	{
	//		buffer->write( elem_size_ints, data_ptr );
	//		data_ptr += elem_size_ints;
	//
	//	}
	//}
	else
	{
		return TDC_ERROR_SIZE;

	}
	
	return comm_done;
}


int
tc_driver_comm::readData(comm_direction direction, int32 &size, int32*& ptr)
{
	tc_comm_buffer* buffer;
	int32 **heap_buffer_ptr;
	size = 0;  // start off with no bytes read
	switch ( direction )
	{
	    case TPA_2_TC:

		buffer = &tpa2tc_buffer;
		// recover the current buffer pointer address
		heap_buffer_ptr = &tpa2tc_heap_buffer_ptr;

	    break;

	    case TC_2_TPA:

		buffer = &tc2tpa_buffer;
		// recover the current buffer pointer address
		heap_buffer_ptr = &tc2tpa_heap_buffer_ptr;

	    break;
	}
	// if our pointer is NULL, then reset to the top of our heap buffer
	if( *heap_buffer_ptr == NULL ) 
	{
		*heap_buffer_ptr = heap_buffer;
	}

	// wait for read_enable before trusting any of the data
	while(( buffer->read_enable_set() == 0 ) && !comm_done )  ev_usleep_to_nanosleep( TDC_SNOOZE );


	// set our caller's ptr to the current buffer address where we start writing
	ptr = *heap_buffer_ptr;
	int size_read, total_size = 0;

	if(num_blocks > TDC_MAX_BLOCKS) return (TDC_ERROR_SIZE);
	
	for (int ii = 0; (ii < num_blocks) && !comm_done; ii++ )
	{
		buffer->read( size_read, *heap_buffer_ptr );
		total_size += size_read;

	}
	// now save the current buffer location
	*heap_buffer_ptr += total_size;
	size = total_size;

	return comm_done;
}

void
tc_driver_comm::commReady(comm_direction direction, comm_type type )
{
	driver_type = type;
	switch ( direction )
	{
	    case TPA_2_TC:

		tpa2tc_buffer.ready();
		// tell the other side to start at the top
		tpa2tc_heap_buffer_ptr = NULL;

	    break;

	    case TC_2_TPA:

		tc2tpa_buffer.ready();
		// tell the other side to start at the top
		tc2tpa_heap_buffer_ptr = NULL;

	    break;
	}
}

void
tc_driver_comm::commQuit(comm_direction direction )
{
	switch ( direction )
	{
	    case TPA_2_TC:

		tpa2tc_buffer.quit();

	    break;

	    case TC_2_TPA:

		tc2tpa_buffer.quit();

	    break;
	}
}


boolean
tc_driver_comm::dataWaiting(comm_direction direction )
{
	switch ( direction )
	{
	    case TPA_2_TC:

		return tpa2tc_buffer.read_enable_set();


	    case TC_2_TPA:

		return tc2tpa_buffer.read_enable_set();

	}
	return false;
}



// *****************
// private methods *
// *****************

void
tc_comm_buffer::init()
{
	memset((void *)buffer,0, sizeof(buffer));
	read_size = 0;
	read_enable = FALSE;
	comm_done = TRUE;
}

void
tc_driver_comm::init( comm_direction direction )
{
	switch ( direction )
	{
	    case TPA_2_TC:
		tpa2tc_buffer.init();
	    break;
	    case TC_2_TPA:
	    	tc2tpa_buffer.init();

	    break;
	}

	comm_done = FALSE;
	num_blocks = 0;


}

void tc_driver_quit()
{
	tc_driver_comm *tdc = (tc_driver_comm *)&tr_tpa[0].tpa_dpr->tc_comm;
	return tdc->commQuit(tc_driver_comm::TC_2_TPA);
}

