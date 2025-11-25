#ifndef STREAMS_HXX
#define STREAMS_HXX

#include "X11/Intrinsic.h"
#include <evxa/TestheadConnection.hxx>
#include <include/evxio.hxx>

#define HOST_NAME_LEN 96 
#define TESTER_NAME_LEN 96 
extern void end_streams();
extern void invoke_client(char* name, EV_IO_TYPE type );
extern void kill_client(char* name, EV_IO_TYPE type);
extern void restore_client_streams();
extern void set_stream_for_clients(unsigned int stream_mask,
                                   EVXA::ON_OFF_TYPE mode);
extern void show_io_streams_box();
extern Boolean start_default_dataviewer(Boolean raise_if_exist);
extern void unload_streams( void );
extern void update_client_streams(char *name, EV_IO_TYPE type,
                                  unsigned int stream_mask);

//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

