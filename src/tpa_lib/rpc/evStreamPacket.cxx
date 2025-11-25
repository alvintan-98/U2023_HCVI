/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Module: /tmp_mnt/net/disk40/bl7/sar/tpa_lib/rpc/s.evStreamPacket.cxx

	Purpose: General interface to the FIFO that is data driven not RPC
	         specific.

 ***************************************************************************/

#include <stdlib.h>
#include <string.h>
#include <evStreamPacket.h>

evStreamPacket::
evStreamPacket() /* all data is initiallized in the operator new() */
{ 
	EV_ASSERT0(Magic == LocalMagic, "evStreamPacket:: not constructed with operator new!");
	int ret = ev_fifo_put( evFIFO, sizeof ( evStreamPacket ) );
	EV_ASSERT0(ret != -1, "evStreamPacket:: Fifo put operation failed!");
}

evStreamPacket::
~evStreamPacket()
{
	EV_ASSERT0(Magic == LocalMagic, "evStreamPacket:: not constructed with operator new!");
}


void *evStreamPacket::
operator new (size_t size, const char *ptr, int data_size, void *evFIFO) 
{ 
	evStreamPacket *Ptr = (evStreamPacket *) NULL;
	/* size should be set to never create a situation where ev_fifo_alloc () returns -1 */
	EV_ASSERT2(size >= (data_size + sizeof(int32) /* Magic */ +
				sizeof(int32) 	/* Size */ + sizeof(void *) 	/* FIFO */),
		"evStreamPacket:: Requested Data size too large %d > %d", size , 
			(data_size + sizeof(int32) /* Magic */ + sizeof(int32)   /* Size */ +
				sizeof(void *)  /* FIFO */ ));

	ev_fifo_alloc( evFIFO, -1 /* wait forever */, size, (void **) &Ptr);
	EV_ASSERT0(Ptr != (evStreamPacket *) NULL, " evStreamPacket::operator new cannot allocate space!");
	
	Ptr->evFIFO = evFIFO;
	Ptr->Size = data_size;
	Ptr->Magic = (int32) LocalMagic;
	if (ptr != (char *) NULL) {
		memcpy((char *) &(((evStreamPacket *) Ptr)->Data[0]), (char *) ptr, data_size);
	}
	return( (void *) Ptr );
}

void evStreamPacket ::
Send ( void *evFIFO, const char *ptr, int data_size)
{
	volatile evStreamPacket *Ptr = new ( ptr, data_size, evFIFO) evStreamPacket;
	EV_ASSERT0(Ptr != (evStreamPacket *) NULL, "evStreamPacket::Send() failed");
}

