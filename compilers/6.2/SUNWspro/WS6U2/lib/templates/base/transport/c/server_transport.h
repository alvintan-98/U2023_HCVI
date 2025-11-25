`#ifndef _HTTP_TRANSPORT
`#define _HTTP_TRANSPORT

`#include "sc_types.h"

typedef struct server_transport_s
{
	void_f    delete;
	int_f     open;
	int_f     close;
	sc_data_f receive;
	void_f    send;
} server_transport;


`#endif
