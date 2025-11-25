#if !defined(__FIFO_SERVER_H)
#define __FIFO_SERVER_H

#include <stdio.h>
#include <assert.h>
#include <fifo.h>
#include <packet.h>

#include <unistd.h>


extern int tr_dispatch_rpc_func ( 
			statement_id id, 
			void *param_area, 
			fifo_ptr return_fifo);

extern void light_sleep( int seconds );
extern int send_signal(int pid);
extern int ev_usleep_to_nanosleep (int usecs); /* found in ev_GetTime.cxx */


#define FIFO_CONT		0	/* continue processing the fifo */

void evDumpPacketList(char *output = NULL);


#endif /* !__FIFO_SERVER_H */
