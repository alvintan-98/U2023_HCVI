#ifndef TMSTRANSPORT_HXX
#define TMSTRANSPORT_HXX

//**************************************************************************
//
//             Copyright (C) LTX Corp. 1999.  All Rights Reserved 
//
//**************************************************************************
//
//  Author:      Eric von Bayer
//  Description: Functions (and classes) for transporting data between the
//               TMSes.  This handles everything from link to packets.
//  History:     
//    04/06/99 EvB Created
//
//**************************************************************************


// TMS Packet Level
// -------------------------------------------------------------------------------------

#include <stdlib.h>
#include <stdio.h>
#include <errno.h>
#include <unistd.h>
#include <string.h>
#include <tms/TMSPacket.hxx>
#include <tms/TMSSocket.hxx>
#include <tms/TMSGlue.hxx>

#define MAX_CONNECTS 16

//  define some Packet Classes to use with 3GL+
//	these are defined in to keep better track as to what numbers have been used
//	and for what

const	int   MIN_3GLP_PKT_CLASS = 0x100;

enum PacketClass3Glp
{
	dspRcvPktClass = MIN_3GLP_PKT_CLASS,		// for use with DSP Receive
	dspSendPktClass 							// for use with DSP Send

};

// Define some relativeky simple action packets and structures to use in
// communicating between Ev_exec and the TMs

typedef struct
{
	short packetClass;	// assign from PacketClass3Glp enum above
	short function;		// supported by 3GL+ enums
	signed int  siteInfo;	    // specifies site(s) to operate on ( not always used )
	signed int  status;	    // contains the return status of the packet
	signed int  msgLength;	// length of the packet minus the length of the packer header

}  DataHeader3GLP;

const	int  DataHdr3GLPSz = sizeof( DataHeader3GLP );

class evt_TMSTransportCore {
	friend class evt_TMSTransport;
	private:
#if defined(TMS)
		evt_TCPSocket     conn_socket;
		int               head;
#else
		evt_TCPSocket     serv_socket;
		evt_TCPSocket    *conn_sockets[MAX_CONNECTS];
		evt_Select        serv_select;
#endif
	public:
#if defined(TMS)
		evt_TMSTransportCore() : head(0) { }
#else
		evt_TMSTransportCore() {
			memset(conn_sockets, 0, sizeof(conn_sockets));
		}
#endif

		~evt_TMSTransportCore();
};

class evt_TMSTransport {
	private:
		static evt_TMSTransportCore* instance;
		static int ref_count;

#if !defined(TMS)
		// Prototype for server side accept callback
		static evt_CallbackAction AcceptCallback(evt_TCPSocket &sock, evt_Select *sel);
#endif

	public:
		evt_TMSTransport();
		~evt_TMSTransport();

		int Open(int secs = 0);

#if !defined(TMS)
		// If we're a server, we must handle multiple connections.
		int IsOpen(int conn_num);
		int ValidateConnections(int conn_map);

		unsigned int ServerIP(void);
		int ServerPort(void);

		int Sync(int conn_num);
		void SetNonBlocking(int conn_num, int val);

		int Close(int conn_num);

		int WriteInt(int conn_num, int num);
		int ReadInt(int conn_num, int &num);

		int WriteAck(int conn_num);
		int ReadAck(int conn_num);

		int WriteData(int conn_num, void *ptr, int len);
		int ReadData(int conn_num, void *ptr, int len);
#else
		int IsOpen(void);

		int Sync(void);
		void SetNonBlocking(int val);

		int Head(void);
		void SetHead(int head);

		int Close(void);

		int WriteInt(int num);
		int ReadInt(int &num);

		int WriteAck(void);
		int ReadAck(void);

		int WriteData(void *ptr, int len);
		int ReadData(void *ptr, int len);
#endif
};


class evt_TMSActionPacket {
	private:
		evt_TMSFunctionPacket **pkts;
		int exec_off;
		int num;

		void  (*tmDispatch)( evt_TMSActionPacket &, evt_TMSFunctionPacket * );

		int AddReceived(evt_TMSFunctionPacket *pkt);
#if defined(TMS)		
		int internal_send(void);
		int internal_receive(void);
		int internal_ignore(void);
#else
		int internal_send(int destination);
		int internal_receive(int destination);
		int internal_ignore(int destination);
#endif

		// Find a match for a function packet pointer
		int internal_find(evt_TMSFunctionPacket *fpkt);
	public:
		// Default constructor
		evt_TMSActionPacket() : pkts(NULL), num(0), exec_off(0), tmDispatch( NULL ) { }
		
		// Constructor to use arbitrary tm dispatch routine
		evt_TMSActionPacket( void (*tmd)( evt_TMSActionPacket &, evt_TMSFunctionPacket * ) ) 
				: pkts(NULL), num(0), exec_off(0) 
		{ 
		   	tmDispatch = tmd;
		}
		
		// Default destructor 
		~evt_TMSActionPacket();


		// Add a packet and return it's placement
		int Add(evt_TMSFunctionPacket *pkt);
		int Add(DataHeader3GLP *pkt);

		// Add a packet and return it's placement
		inline int Add(const evt_TMSFunctionPacket &pkt) {
			return Add( (evt_TMSFunctionPacket*) &pkt );
		}
		inline int Add(const DataHeader3GLP &pkt) {
			return Add( (DataHeader3GLP*) &pkt );
		}

		// Get the number of packets
		inline int Number(void) {
			return num;
		}

		// Remove a packet from the list
		void Remove(int iter);

		// Get a packet based on it's placement
		inline evt_TMSFunctionPacket* operator[] (int iter) {
			if( iter >= num || num < 0 ) {
				return NULL;
			}
			return pkts[iter];
		}

#if defined(TMS)		
		// Execute the blocks
		void Execute(evt_TMSActionPacket *reply = NULL);

		// Send the whole shabang
		int Send(void);

		// Receive the whole shabang
		int Receive(void);

		// Ignore the whole shabang (it will only ignore is there is waiting data)
		int Ignore(void);
#else

		// Execute the blocks
		void Execute(int reply_id = 1);

		// Send the whole shabang
		int Send(int destination = 1);

		// Receive the whole shabang
		int Receive(int destination = 1);

		// Ignore the whole shabang (it will only ignore is there is waiting data)
		int Ignore(int destination = 1);
#endif
		
};

#endif /* TMSTRANSPORT_HXX */

