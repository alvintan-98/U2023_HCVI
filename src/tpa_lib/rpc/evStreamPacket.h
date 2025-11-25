#ifndef EVSTREAMPACKET_H
#define EVSTREAMPACKET_H

#include <stdio.h>
#include <stdlib.h>
#include <tpa.h>

#define evStreamSize	0x84	/* make sure the packet is aligned to double */

/*-------------------------------------------
	fifo data structures
  -------------------------------------------*/
class evStreamPacket {
	int32	Magic {0};	/* magic marker to double check the packet */
	/* using fixed packet size to make the allocation easier and insure   */
	/* we don't try to allocate anything large enough to lock up the FIFO */
	enum LocalEnum { 
		LocalMagic 	= 0x13822299
	};
	int32 Size;		/* size of data send through in the packet */
					/* Size == 0 means EOF */
	void *evFIFO;		/* pointer to the FIFO in which this packet lives */
	unsigned char Data[ evStreamSize ];	/* data, may not be totaly filled */


    protected:

	/* Packets must be created with new() and destructed with delete */
	evStreamPacket();
	~evStreamPacket();
	/* the new operator must be called as : */
	/* evStreamPacket *X = new(ptr, Size, evFIFO) evStreamPacket; */
	static void *operator new (size_t size);
	static void *operator new (size_t size, const char *ptr, int data_size, void *evFIFO);

    public:
	const int32 GetSize() const	{ return (Size); }
	static const int32 DataSize() 	{ return (evStreamSize); }

	/* The sender should use "Send" to create packets in the FIFO and the receiver */
	/* should use "Get" to retrieve the data from the FIFO */
	/* then delete the packet. */
        static void Send (void *evFIFO, const char *ptr, int data_size);

};

#endif /* EVSTREAMPACKET_H */
