/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Module: %P%

	Purpose: General interface to the FIFO that is data driven not RPC
	         specific.

	Routine: evFRead  ( unsigned char *ptr, int size, int items , void *fifo );
		 evFWrite ( unsigned char *ptr, int size, int items , void *fifo );
		 evFPrint ( unsinged char *ptr, int size, void *fifo );

 ***************************************************************************/

#include <stdio.h>
#include <stdarg.h>
#include <tpa.h>
#include <string.h>


/*-------------------------------------------
	fifo stream data structures
  -------------------------------------------*/
class evFStream {
	void	*evFIFO;	/* FIFO to do the operations on */
	short 	EOF_Reached;
	short	WriteStream;	/* 1 if this is a write stream */

    public:
	evFStream(void *fifo);
	~evFStream();

	/* read from the FIFO "items" number of size "size" each */
	/* return number of bytes read */
	/* write to the FIFO "items" number of size "size" each */
	/* return number of bytes writen */
	int evFWrite(const unsigned char *ptr, const int size, const int items ); 

    private:
	void SendEOF(void *FIFO);

};
		

evFStream::
evFStream ( void *fifo ) : evFIFO(fifo) , EOF_Reached(0), WriteStream(0) /* default Read */
{
	TR_DEBUG1( FIFO ,  BIT_24 , 0, "evFStream::evFStream(%08x)", evFIFO );
}

evFStream::
~evFStream() 
{
	TR_DEBUG1( FIFO ,  BIT_24 , 0, "evFStream::~evFStream(%08x)", evFIFO );
	if (WriteStream) {
		evFStream::SendEOF(evFIFO);
	}
}
/* The evStreamPacket.h contains the class definition of evStreamPacket which contains */
/* a definition an overloaded new operator. oasys 88K C++ seems to use that operator   */
/* new for the next class. This was causing problems in the above class evFStream */
#include <evStreamPacket.h>
int evFStream::
evFWrite( const unsigned char *ptr, const int size, const int items )
{
	WriteStream = 1; /* Set the WriteStream flag to true */

	int TotalSize = (items * size);
	int PCnt = (items * size) / evStreamPacket::DataSize();
	
	TR_DEBUG4( FIFO ,  BIT_25 , 0, "evFStream::evFWrite(%08x, %d, %d) FIFO = %08x", ptr, size, items, evFIFO);

	while (
#if defined(TPA)
               !ev_tpa_pause_flag &&
#endif
               PCnt--) {
		evStreamPacket::Send(evFIFO, (const char *) ptr, evStreamPacket::DataSize());
		ptr = ptr + evStreamPacket::DataSize();
		TotalSize = TotalSize - evStreamPacket::DataSize();
	}
	if (
#if defined(TPA)
	    !ev_tpa_pause_flag &&
#endif
	    TotalSize) { /* still things to send */
		evStreamPacket::Send(evFIFO, (const char *) ptr, TotalSize); /* send a fragement */
		TotalSize = 0;
	}
	TR_DEBUG1( FIFO ,  BIT_25 , 0, "evFStream::evFWrite() return %d",(items * size) - TotalSize);
	return((items * size) - TotalSize);
}


void *evFOpen ( void *fifo )
{
	return( (void *) new evFStream( fifo ) );
}

void evFClose ( void * Ptr )
{
	
	evFStream *Stream = (evFStream *) Ptr;
	delete Stream;
}


static char Buffer[1024];

/* print from the TPA to the stderr of */
/* the TC. stderr is used because it is not buffered */

void evFPrint( void *Ptr, const char *format, ... )
{
	va_list ap;
	va_start(ap, format);

	char *ptr = &( Buffer [ 0 ] );
	vsprintf( ptr, format, ap );
	va_end ( ap );

	EV_ASSERT2 (strlen(ptr) < sizeof ( Buffer ), "evFPrint buffer overflow, %d > %d", strlen(ptr), sizeof(Buffer) );

	evFStream *Stream = (evFStream *) Ptr;
	if (Stream != ( evFStream *) NULL) {
		Stream->evFWrite( (unsigned char *) ptr, strlen((const char *) ptr), 1);
	} else {
		fprintf(stderr,"%s", EV_NS(ptr));
	}
}


void evFStream::
SendEOF(void *FIFO_FIFO)
{
	evStreamPacket::Send(FIFO_FIFO, (const char *) NULL, 0); /* EOF */
}
