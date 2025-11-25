//**************************************************************************
//
//             Copyright (C) LTX Corp. 1999.  All Rights Reserved 
//
//**************************************************************************
//
//  Author:      Eric von Bayer
//  Description: Basic functionality for transporting Function packets
//		         between the TMS and EXEC_LIB.
//  History:     
//    03/19/99 EvB Created
//
//**************************************************************************

#include <stdio.h>
#include <time.h>
#include <ctype.h>

#ifdef VXWORKS
#include <taskLib.h>
#include <taskVarLib.h>
#endif

#include <tms/TMSPacket.hxx>
#include <tms/TMSPacketExt.hxx>
#include <tms/TMSTransport.hxx>


#if defined(TMS)
#ifdef VXWORKS
extern void InitRegisters(void);
#endif
// use these to select whether to do a full CPM clear in resetPrepState()/resetCPM()
#define FULL_RESET   TRUE
#define FAST_RESET   FALSE
extern void resetPrepState(boolean full_reset);
extern void resetSelections(void);
#endif

//	define some macros for debugging
//	#define	DEBUG_SEND_PKTS
//	#define	DEBUG_ADD_PKT
//	#define	DEBUG_READ_PKTS
//	#define	DEBUG_EXEC_PKTS
//	#define	DEBUG_MSG

#if !defined(TMS)
// This shouldn't be done this way, this file shouldn't be this specialized
#include <tms/DPRO_FunctionPackets.hxx>
#include <tms/DPRO_Interface.hxx>
#endif

// All code that Unpacks FPackets needs this for SetVPtr()
#include <tms/TMSVPtrKludge.hxx>

// Properly define the LTX_TESTER define
#ifndef PHASE_TMS		
#ifdef TMS
		extern char tester_name[];
#define LTX_TESTER tester_name
#else
#include <shmem_struct.h>
#define LTX_TESTER tr_sp->tester_name
#endif
#else
// **NOTE**: This whole case shouldn't exist (temp hack)
#define LTX_TESTER "envtb"
#endif

// The socket file
#define SOCKET_FILE "/opt/ltx/testers/%s/ports/tms_d_%d"

// Debug for the whole file
const int debug_tms_transport = 1;

evt_TMSTransportCore* evt_TMSTransport::instance = NULL;
int  evt_TMSTransport::ref_count = 0;

evt_TMSTransportCore::
~evt_TMSTransportCore() {
#if !defined(TMS)
	// Close open sockets
	for(int iter=0;iter<MAX_CONNECTS;iter++) {
		if( conn_sockets[iter] != NULL ) {
			delete conn_sockets[iter];
		}
	}
#endif
}

#if !defined(TMS)

#endif

evt_TMSTransport::
evt_TMSTransport() {
	if( instance == NULL ) {
#ifdef VXWORKS
		// Make this variable track the thread instead of be truly global
		taskVarAdd(0, (int*) &instance);
#endif
		instance = new evt_TMSTransportCore;
	}
	ref_count++;
}

evt_TMSTransport::
~evt_TMSTransport() {
	ref_count--;
	if( ref_count <= 0 ) {
		ref_count = 0;
#if defined(TMS)
		Close();
#else
		for(int iter = 0;iter<MAX_CONNECTS;iter++) {
			Close(iter);
		}
#endif
	}
}

int evt_TMSTransport::
#if defined(TMS)
Open(int)
#else
Open(int secs)
#endif
{
    //removed the use of 'bad_count' in hardware mode: in the new process model, dpro driver is loaded
    //at restart_tester time by evtc; but the communication to evtc won't start until a program load,
    //so the time can be infinitely long before a connection is made.
#if defined(TMS)
	// Client side
	// We already are open
	if( instance->conn_socket.IsConnected() )
	{
		return 1;
	}

	// Loop till we connect
	while( 1 ) {

		// Build the filename
		char fn_buf[2048];
		
#ifdef VXWORKS
		// If there's a port published, go ahead and try to connect
		if( TMSServerHostPort( Head() ) ) {
            union {
				unsigned long L_ip;
				struct {
					unsigned char C_ip[4];
				} C_ip_s;
			} ip_num;
			char hostname[MAXHOSTNAMELEN+8];
			
			// Get the IP of the host
			ip_num.L_ip = TMSServerHostIP( Head() );

			// Make an "<ip name>:<port>"
			sprintf(hostname, "%d.%d.%d.%d:%d", ip_num.C_ip_s.C_ip[0],
				ip_num.C_ip_s.C_ip[1], ip_num.C_ip_s.C_ip[2], ip_num.C_ip_s.C_ip[3], TMSServerHostPort( Head() ) );

#else  // VXWORKS
		if( !LTX_TESTER )
			return 0;

		sprintf(fn_buf, SOCKET_FILE, LTX_TESTER, Head() );

		// Read the socket info out...
		FILE *FP = fopen(fn_buf, "r");
		if( FP != NULL ) {
			// Write out the file so the clients can connect to us
			char hostname[MAXHOSTNAMELEN+8];
			fgets(hostname, MAXHOSTNAMELEN, FP);
			int off = strlen(hostname);
			hostname[off - 1] = ':';
			fgets( &hostname[off], 8, FP);
			hostname[strlen(hostname)-1] = '\0';
			fclose(FP);

#endif  // VXWORKS
	
			// Create a socket
			instance->conn_socket.SetSendBufSize( 16 * 1460 );

			// Attempt to connect to the remote host
			instance->conn_socket.Connect(hostname);
			
			// If there's no error, get out of the loop
			if( !instance->conn_socket.Error() ) {
				printf("        Opened connection for Head %d on %s\n", 
						Head()+1, hostname );
#ifdef VXWORKS
				
				// Use the host number as the unique ID
				unsigned int conn_id = TMSBoardID();

#else  // VXWORKS
				// Use the PID as the unique ID
				unsigned int conn_id = getpid();
#endif // VXWORKS
				conn_id = htonl( conn_id );
				instance->conn_socket.WriteData( &conn_id, sizeof(unsigned int) );
				instance->conn_socket.Sync();

                // reset the dpro upon making a new ev_exec connection
                printf("        Initializing DPRO\n");
#ifdef VXWORKS
                // Initialize the board registers
                InitRegisters();
#endif // VXWORKS

                // Initialize the 3GL+ compiler
                ClearDproError();
                InitDproPinGroups(NULL);
                resetPrepState(FULL_RESET);  // clear CPM and state preparedness stuff
                resetSelections();           // clear out any selected captures
                break;
			} 
			
			// Clear out any errors we have and close the socket nicely
			instance->conn_socket.ClearError();
			instance->conn_socket.Close();
		}

#ifndef VXWORKS
       //for simulator mode: dpro simulator is a child process of evtc, check if evtc
       //has died already, if so, terminate itself
       if (getppid() == 1)
		   exit(1); //just terminate since the parent evtc died, won't make connection anyway
#endif
		// Sleep for 1/2 second
		struct timespec stime;
		stime.tv_nsec = 500000000;
		stime.tv_sec = 0;
		nanosleep( &stime, NULL );
	}
		
	return 1;
#else  // TMS
	// Server side
	// We already are open
	if( !( instance->serv_socket.IsListening() ) ) {
		// Setup the socket
		instance->serv_socket.SetSendBufSize( 16 * 1460 );
		instance->serv_socket.Bind();

		// Build the filename
		char fn_buf[2048];
		
		if( !LTX_TESTER)
			return 0;

		sprintf(fn_buf, SOCKET_FILE, LTX_TESTER, tr_sp->test_head );

		// Write a file with the socket info out...
		FILE *FP = fopen(fn_buf, "w");
		if( FP != NULL ) {
			char buf[MAXHOSTNAMELEN+1];
			if( gethostname( (char*) &buf, MAXHOSTNAMELEN) != -1 ) {
				fprintf(FP, "%s\n%d\n", buf, htons( instance->serv_socket.Local().Port() ) );

			} else {
				fprintf(FP, "%s\n%d\n", instance->serv_socket.Local().IPNumber(),
					instance->serv_socket.Local().Port() );
			}
			fclose(FP);
		} else {
			instance->serv_socket.Close();
			return 0;
		}

		// Make sure we opened all-right
		if( instance->serv_socket.Error() ) {
			instance->serv_socket.Close();
			return 0;
		}

		// Make an entry for our selection
		evt_SelectEntry *entry = instance->serv_select.Add( instance->serv_socket );

		// Insert a callback in the entry for a socket accept
		entry->InsertCallback( evt_ReadCallback, AcceptCallback );

		// Begin listening for connections
		instance->serv_socket.Listen();

	}

	// Only do a check if we have a timeout
	if( secs > 0 ) {
		// Make interrupts not cause errors in select
		instance->serv_select.SetIgnoreInterrupt(1);
		
		// Set the default selection timeout to be 3.0 seconds (3s, 0us)
		instance->serv_select.SetTimeout(secs,0);

		// Handle events till timeout
		instance->serv_select.Wait();
	}
	// If we encounter an error, we didn't get a good connect
	if( instance->serv_socket.Error() || instance->serv_select.Error() ) {
		// **NOTE**: We should probably close or something here.
		return 0;
	}
	
	return 1;
#endif  // TMS
}


#if !defined(TMS)
// Server side accept routines
evt_CallbackAction evt_TMSTransport::
AcceptCallback(evt_TCPSocket &sock, evt_Select *sel) {
	// Accept the socket
	evt_TCPSocket *new_sock = sock.Accept();

	// Get the connection ID
	int conn_id;
	new_sock->ReadData( &conn_id, sizeof(unsigned int) );
	conn_id = ntohl( conn_id );

	// NOTE: We need to do a lookup to match an IP with the dpro #
	ev_DPROIntf &dpro_info = ev_GetDPROInfo();
	int conn_num = dpro_info.LookupSocketInfo(conn_id);

	// We don't know who this is, so we close the socket
	if( conn_num == -1 ) {
		delete new_sock;
		return CBA_Stop;
	}

	// Delete the old entry if we have one
	if( instance->conn_sockets[conn_num] ) {
		// Remove it from the select
		instance->serv_select.Remove( *( instance->conn_sockets[conn_num] ) );

		// Delete it from the table
		delete instance->conn_sockets[conn_num];

		// Null out the entry
		instance->conn_sockets[conn_num] = NULL;
	}

	// Insert the socket in the selection and array
	instance->conn_sockets[conn_num] = new_sock;
	sel->Add(*new_sock);

	// Set the send buffer accordingly
	new_sock->SetSendBufSize( 16 * 1460 );

	return CBA_Stop;
}
#endif

#if !defined(TMS)
// Returns a connection map consisting of 1's in locations which were not connected
int evt_TMSTransport::
ValidateConnections(int conn_map) {
	int conn_num = 0, rval = 0;
	while( conn_map ) {
		if( conn_map & 0x1 && !IsOpen( conn_num ) ) {
			rval |= 1 << conn_num;
		}
		conn_map >>= 1;
		conn_num++;
	}
	return rval;
}
#endif

#if !defined(TMS)
// Server IP number
unsigned long evt_TMSTransport::
ServerIP(void) {
    return (unsigned long) instance->serv_socket.Local().IPValue();
}

// Server Port Number
int evt_TMSTransport::
ServerPort(void) {
    return (unsigned long) instance->serv_socket.Local().Port();

}
#endif

#if defined(TMS)
// Client open connection
int evt_TMSTransport::
IsOpen(void) {
	return instance->conn_socket.IsConnected();
}
#else
// Server open connection
int evt_TMSTransport::
IsOpen(int conn_num) {
	return instance->conn_sockets[conn_num] != NULL &&
		instance->conn_sockets[conn_num]->IsConnected();
}
#endif

#if defined(TMS)
void evt_TMSTransport::
SetNonBlocking(int val) {
	instance->conn_socket.SetNonBlocking(val);
}
#else
void evt_TMSTransport::
SetNonBlocking(int conn_num, int val) {
	instance->conn_sockets[conn_num]->SetNonBlocking(val);
}
#endif

#if defined(TMS)
// Client Synchronize With Stream
int evt_TMSTransport::
Sync(void) {
	instance->conn_socket.Sync();
	return instance->conn_socket.Error() != 0;
}
#else
// Server Synchronize With Stream
int evt_TMSTransport::
Sync(int conn_num) {
	instance->conn_sockets[conn_num]->Sync();
	return instance->conn_sockets[conn_num]->Error() != 0;
}
#endif

#if defined(TMS)
// Report which head we're on
int evt_TMSTransport::
Head(void) {
	return instance->head;
}

// Set which head this transport class exists on
void evt_TMSTransport::
SetHead(int head) {
	instance->head = head;
}
#endif

#if defined(TMS)
// Client Close
int evt_TMSTransport::
Close(void) {
	instance->conn_socket.Close();
	return 1;
}
#else
// Server Close
int evt_TMSTransport::
Close(int conn_num) {
	if( instance->conn_sockets[conn_num] ) {
		// Remove it from the select
		instance->serv_select.Remove( *( instance->conn_sockets[conn_num] ) );

		// Delete it from the table
		delete instance->conn_sockets[conn_num];

		// Null out the entry
		instance->conn_sockets[conn_num] = NULL;
	}
	return 1;
}
#endif

#if defined(TMS)
// Client Write Integer
int evt_TMSTransport::
WriteInt(int num) {
	return WriteData( (void*) &num, sizeof(int) );
}
#else
// Server Write Integer
int evt_TMSTransport::
WriteInt(int conn_num, int num) {
	return WriteData( conn_num, (void*) &num, sizeof(int) );
}
#endif

#if defined(TMS)
// Client Read Integer
int evt_TMSTransport::
ReadInt(int &num) { 
	return ReadData( (void*) &num, sizeof(int) );
}
#else
// Server Read Integer
int evt_TMSTransport::
ReadInt(int conn_num, int &num) { 
	return ReadData( conn_num, (void*) &num, sizeof(int) );
}
#endif

#if defined(TMS)
#else
#endif

#if defined(TMS)
// Client Read Acknowledgement
int evt_TMSTransport::
ReadAck(void) {
#else
// Server Read Acknowledgement
int evt_TMSTransport::
ReadAck(int conn_num) {
#endif
	int len = 0;
	char buf;

	do {
#if defined(TMS)
		if( !ReadData(&buf, 1) ) {
			Close();
#else
		if( !ReadData(conn_num, &buf, 1) ) {
			Close(conn_num);
#endif
			return 0;
		}
		if( (unsigned char) buf == 0xFF ) {
			len++;
		} else {
			len = 0;
		}
	} while( len < 4 );
	return 1;
}

#if defined(TMS)
// Client Write Data
int evt_TMSTransport::
WriteData(void *ptr, int len) {
	// Write the data to the socket
	instance->conn_socket.WriteData( (char*) ptr, len );
	return instance->conn_socket.Error() == 0;
}
#else
// Server Write Data
int evt_TMSTransport::
WriteData(int conn_num, void *ptr, int len) {
	// Write the data to the socket
	instance->conn_sockets[conn_num]->WriteData( (char*) ptr, len );
	return instance->conn_sockets[conn_num]->Error() == 0;
}
#endif

#if defined(TMS)
// Client Read Data
int evt_TMSTransport::
ReadData(void *ptr, int len) {
	// Write the data to the socket
	instance->conn_socket.ReadData( (char*) ptr, len );
	return instance->conn_socket.Error() == 0;
}
#else
// Server Read Data
int evt_TMSTransport::
ReadData(int conn_num, void *ptr, int len) {
	// Write the data to the socket
	instance->conn_sockets[conn_num]->ReadData( (char*) ptr, len );
	return instance->conn_sockets[conn_num]->Error() == 0;
}
#endif

// Find a match for a function packet pointer
int evt_TMSActionPacket::
internal_find(evt_TMSFunctionPacket *fpkt) {
	int iter;

	// If there's no packet, return a failure
	if( !fpkt )
		return -1;

	// Search the list for the packet
	for(iter=0;iter<num;iter++) {
		if( pkts[iter] == fpkt )
			return iter;
	}

	// No match
	return -1;
}

// Default destructor
evt_TMSActionPacket::
~evt_TMSActionPacket() {

#ifdef	DEBUG_MSG
	// printf( "     DEFAULT DESTRUCTOR %x : tmd %x\n", this, tmDispatch ); 
#endif

	if( pkts ) {
		// Free up all of the packets
		for(int iter=0;iter<num;iter++) {
			if( pkts[iter] != NULL ) {
				free (pkts[iter]);
                pkts[iter] = NULL;
            }
		}
		
		// Free the list
		free(pkts);
	}
}


// Add a packet and return it's placement
int evt_TMSActionPacket::
Add(DataHeader3GLP *pkt) {

	// Enlarge the list
	num++;
	if( pkts ) {
		pkts = (evt_TMSFunctionPacket**) realloc( pkts, num * sizeof( evt_TMSFunctionPacket* ) );
	} else {
		pkts = (evt_TMSFunctionPacket**) malloc( num * sizeof( evt_TMSFunctionPacket* ) ); 
	}

	if( pkt != NULL ) 
	{
		DataHeader3GLP *pDataHdr = (DataHeader3GLP *)pkt;
		int psize = DataHdr3GLPSz + pDataHdr->msgLength;
		evt_TMSFunctionPacket *ppkt = (evt_TMSFunctionPacket*) malloc( psize + sizeof(void*) );

		memcpy( ( ((char*) ppkt) + sizeof(void*) ), pkt, psize );

		//	translate the header here; rest of packet done previously
		DataHeader3GLP *pNewHdr = (DataHeader3GLP *)( ((char*) ppkt) + sizeof(void*) );
#if	0 	// defined(TMS_SIM)
		pNewHdr->packetClass = pDataHdr->packetClass;
		pNewHdr->function    = pDataHdr->function;
		pNewHdr->siteInfo    = pDataHdr->siteInfo;
		pNewHdr->status      = pDataHdr->status;
		pNewHdr->msgLength   = pDataHdr->msgLength;
#else
		pNewHdr->packetClass = htons( pDataHdr->packetClass );
		pNewHdr->function    = htons( pDataHdr->function );
		pNewHdr->siteInfo    = htonl( pDataHdr->siteInfo );
		pNewHdr->status      = htonl( pDataHdr->status );
		pNewHdr->msgLength   = htonl( pDataHdr->msgLength );
#endif

#ifdef	DEBUG_ADD_PKT
		printf ( "   Add packet : packet class = %d / %x  <%d>\n", 
												pDataHdr->packetClass, pDataHdr->packetClass, num );
		printf ( "              : function     = %d / %x\n", pDataHdr->function, pDataHdr->function );
		printf ( "              : site info    = %d / %x\n", pDataHdr->siteInfo, pDataHdr->siteInfo );
		printf ( "              : status       = %d / %x\n", pDataHdr->status, pDataHdr->status );
		printf ( "              : msgLength    = %u / %x\n\n", pDataHdr->msgLength, pDataHdr->msgLength );
		printf ( "    New packet : packet class = %d / %x  <%d>\n", 
												pNewHdr->packetClass, pNewHdr->packetClass, num );
		printf ( "              : function     = %d / %x\n", pNewHdr->function, pNewHdr->function );
		printf ( "              : site info    = %d / %x\n", pNewHdr->siteInfo, pNewHdr->siteInfo );
		printf ( "              : status       = %d / %x\n", pNewHdr->status, pNewHdr->status );
		printf ( "              : msgLength    = %u / %x\n\n", pNewHdr->msgLength, pNewHdr->msgLength );

		printf( "   size of new ppkt %d\n", psize );
		unsigned char *pHere = (unsigned char *)( ppkt + sizeof(void*) );
		int pktLgth  = ( psize > 50 ) ? 50 : psize;
		for ( int idx = 0; idx < pktLgth; idx++, pHere++ )
		{
			printf( "   idx %2d :  %3d  %3x  %c\n", 
			idx, *pHere, *pHere, isprint( *pHere ) ? *pHere : '-' );
		}
#endif
		pkts[num-1] = ppkt;	
	} else {
		// Add the packet to the list
		pkts[num-1] = NULL;
	}

	// Return the list location
	return num-1;
}

// Add a packet and return it's placement
int evt_TMSActionPacket::
Add(evt_TMSFunctionPacket *pkt) {

	// Enlarge the list
	num++;
	if( pkts ) {
		pkts = (evt_TMSFunctionPacket**) realloc( pkts, num * sizeof( evt_TMSFunctionPacket* ) );
	} else {
		pkts = (evt_TMSFunctionPacket**) malloc( num * sizeof( evt_TMSFunctionPacket* ) ); 
	}

	if( pkt != NULL )
	{

#ifdef DEBUG_ADD_PKT
		printf( "\n       ##### ADD ########  evt_TMSFunctionPacket pcid  %d   fpid  %d  size %d\n", 
					pkt->ClassID(), pkt->FunctionID(), pkt->Sizeof() );		
#endif

		// Pack the packet
		evt_TMSFunctionPacket *ppkt = pkt->Pack();
	
		// If it was packed in place, copy it
		if( ppkt == pkt ) {
			// Get it's size
			int size = pkt->Sizeof();
	
			// We need to copy this if we didn't get a copy
			ppkt = (evt_TMSFunctionPacket*) malloc( size );
			memcpy( ppkt, pkt, size );
		}
		// ppkt->SetIdHostToNet();
	
		// Add the packet to the list
		pkts[num-1] = ppkt;
	} else {
		// Add the packet to the list
		pkts[num-1] = NULL;
	}

	// Return the list location
	return num-1;
}

// Add a packet and return it's placement

int evt_TMSActionPacket::
AddReceived(evt_TMSFunctionPacket *pkt) {

	// Enlarge the list
	num++;
	if( pkts ) {
		pkts = (evt_TMSFunctionPacket**) realloc( pkts, num * sizeof( evt_TMSFunctionPacket* ) );
	} else {
		pkts = (evt_TMSFunctionPacket**) malloc( num * sizeof( evt_TMSFunctionPacket* ) ); 
	}

#ifdef DEBUG_ADD_PKT
	printf( "\n       ##### ADD RCVD ########  evt_TMSFunctionPacket pcid  %d   fpid  %d  size **\n", 
					pkt->ClassID(), pkt->FunctionID() );		
	printf( "                           pkts  %p : pkt %p <%d>\n", pkts, pkt, sizeof( evt_TMSFunctionPacket *) );		
#endif

	// Add the packet to the list
	pkts[num-1] = pkt;

	// Return the list location
	return num-1;
}


// Remove a packet from the list
void evt_TMSActionPacket::
Remove(int iter) {
	// Check the range
	if( iter >= num || num < 0 ) {
		return;
	}

	// Delete it if we have a packet
	if( pkts[iter] != NULL ) {
		free( pkts[iter] );
	    // Null out the pointer
	    pkts[iter] = NULL;
	}
}

// Send the whole shabang
#if defined(TMS)			
int evt_TMSActionPacket::
internal_send(void) 
#else			
int evt_TMSActionPacket::
internal_send(int destination) 
#endif
{
	int iter = 0, psize;
	int pktClass = 0;
	int plen;
		
#if !defined(TMS)
	int id = 0;

	while( destination ) {
		if( destination & 0x1 ) {
#endif			
			evt_TMSTransport transport;

#if defined(TMS)			
			// Make sure our channel is open
			if( !transport.IsOpen() ) {
				transport.Open();
				if( !transport.IsOpen() )
				    return -1;
			}
			// Send the number of packets
#ifdef	TMS_SIM
			if( !transport.WriteInt(htonl( num )) ) 
#else
			if( !transport.WriteInt(num) )
#endif
			{
				transport.Close();
				return -1;
			}
#else

			// Make sure our channel is open
			if( !transport.IsOpen(id) ) {
				transport.Open(1);
				if( !transport.IsOpen(id) )
				    return -1;
			}

			// Send the number of packets
			if( !transport.WriteInt(id, htonl( num )) ) 
			{
				transport.Close(id);
				return -1;
			}
#endif			

			// Send packets
			for(iter=0;iter<num;iter++) {

				DataHeader3GLP *pDataHdr = (DataHeader3GLP *) (((char*)(pkts[ iter ])) + sizeof(void*));
#if 0 //  defined(TMS_SIM)
				pktClass = pDataHdr->packetClass;
#else
				pktClass = ntohs( pDataHdr->packetClass );
#endif

#ifdef	DEBUG_SEND_PKTS
		printf ( "  Send packet : packet class = %d / %x  <%d>\n", pDataHdr->packetClass, pDataHdr->packetClass, num );
		printf ( "              : function     = %d / %x\n", pDataHdr->function, pDataHdr->function );
		printf ( "              : site info    = %d / %x\n", pDataHdr->siteInfo, pDataHdr->siteInfo );
		printf ( "              : status       = %d / %x\n", pDataHdr->status, pDataHdr->status );
		printf ( "              : msgLength    = %u / %x\n\n", pDataHdr->msgLength, pDataHdr->msgLength );
#endif

				if ( pktClass < MIN_3GLP_PKT_CLASS )
				{
					// Get the packed packet
					plen = pkts[iter]->Sizeof();
				}
				else
				{
#if 0 //  defined(TMS_SIM)
					plen = DataHdr3GLPSz + pDataHdr->msgLength + sizeof(void*);
#else
					plen = DataHdr3GLPSz + ntohl( pDataHdr->msgLength ) + sizeof(void*);
#endif
				}
#if 0 //  defined(TMS_SIM)
				psize = plen;
#else
				psize = htonl( plen );
#endif

#ifdef	DEBUG_SEND_PKTS
#if 0 //  defined(TMS_SIM)
				int funcNum = pDataHdr->function;
#else
				int funcNum = ntohs( pDataHdr->function );
#endif
				printf( "\n   %x <=== Send packet len %d : class %d  func %d  disp %x\n", 
						this, plen, pktClass, funcNum, tmDispatch );
#endif

#if defined(TMS)			
				// Packet Size
				if( !transport.WriteInt(psize) || !transport.WriteData(pkts[iter], plen) ) {
					transport.Close();
					return -1;
				}
#else

				// Packet Size
				if( !transport.WriteInt(id, psize) || !transport.WriteData(id, pkts[iter], plen) ) {
					transport.Close(id);
					return -1;
				}
#endif			
#ifdef	DEBUG_MSG
				printf( "   Packet sent out!!\n" );
#endif
			}

#if defined(TMS)			
			// Force a send
			transport.Sync();
#else
			// Force a send
			transport.Sync(id);
#endif			
#ifdef	DEBUG_MSG
			printf( "   Packet synced!!\n" );
#endif
		
			// If we sent any packets, wait for a reply
#if defined(TMS)			
			if ( pktClass < MIN_3GLP_PKT_CLASS )
			{
				if( num ) {
					evt_TMSActionPacket reply ( tmDispatch );
					reply.Receive();
				}
			}
#ifdef	DEBUG_MSG
			else
				printf( "    No Wait in 3GL+\n" );
#endif
#else
			if( num ) {
				evt_TMSActionPacket reply ( tmDispatch );
				// We only want to receive for this specific board
#ifdef	DEBUG_MSG
				printf( "\n  ============>>>>>>   Waiting to receive from %d\n", id );
#endif
				reply.Receive(1 << id);
#ifdef	DEBUG_MSG
				printf( "   Got it from %d\n", id );
#endif
			}
#endif			
#if !defined(TMS)
		}
		destination = destination >> 1;
		id++;
	}
#endif

	return num;
}

// Receive the whole shabang
#if defined(TMS)
int evt_TMSActionPacket::
internal_receive(void) {
#else
int evt_TMSActionPacket::
internal_receive(int destination) {
#endif
	evt_TMSTransport transport;
	evt_TMSFunctionPacket *tmsfp;
	int rnum, iter, psize, prev_num = num;
	int plen;
	
#if !defined(TMS)
	int id = 0;

	while( destination ) {
		if( destination & 0x1 ) {
#endif
#if defined(TMS)
			// Make sure our channel is open
			if( !transport.IsOpen() ) {
				transport.Open();
				if( !transport.IsOpen() )
				    return -1;
			}
			
			// Read the number of packets
			if( !transport.ReadInt(rnum) ) {
				transport.Close();
				return -1;
			}
#else
			// Make sure our channel is open
			if( !transport.IsOpen(id) ) {
				transport.Open(1);
				if( !transport.IsOpen(id) )
				    return -1;
			}

			// Read the number of packets
			if( !transport.ReadInt(id, rnum) ) {
				transport.Close(id);
				return -1;
			}
#endif
			
			rnum = ntohl( rnum );
			// Add packets
			for(iter=0;iter<rnum;iter++) {
#if defined(TMS)
				// Packet Size
				if( !transport.ReadInt(psize) ) {
#else
				// Packet Size
				if( !transport.ReadInt(id,psize) ) {
#endif
					// Error reading size, add a NULL slot
					AddReceived( NULL );
				} else {

#if 0 //  defined(TMS_SIM)
					plen = psize;
#else
					plen = ntohl( psize );
#endif

					// Allocate memory
					tmsfp = (evt_TMSFunctionPacket*) malloc( plen + 1 );
			
					memset( tmsfp, 0, sizeof( evt_TMSFunctionPacket ) ); // initialize

					// **NOTE**: because we're sending to more than one, we shouldn't
					//           bail till we're done, and we should do something so
					//           we don't resend the good packets.
#if defined(TMS)
					// Read the packet in
					if( !transport.ReadData(tmsfp, plen) ) {
						// Close the transport
						transport.Close();
#else
					// Read the packet in
					if( !transport.ReadData(id, tmsfp, plen) ) {
						// Close the transport
						transport.Close(id);
#endif
						
						// Free the bad packet
                        if (tmsfp) {
                            free (tmsfp);
                            tmsfp = NULL;
                        }
			
						// Clear out the garbage we got
						for(iter=iter + prev_num - 1;iter >= prev_num; iter--) {
							if( pkts[iter] ) {
				                free (pkts[iter]);
                                pkts[iter] = NULL;
                            }
						}
		
						// Add a NULL in its slot
						num = prev_num;
					} else {
						DataHeader3GLP *pDataHdr = (DataHeader3GLP *)(((char*) tmsfp) + sizeof(void*));
#if 0 //  defined(TMS_SIM)
						int pktClass = pDataHdr->packetClass;
						int function = pDataHdr->function;
#else
						int pktClass = ntohs( pDataHdr->packetClass );
						int function = ntohs( pDataHdr->function );
#endif

#ifdef	DEBUG_READ_PKTS
						printf( "  ################  Read packet class %d  <%d>", pktClass, pDataHdr->packetClass );
						printf( " : funct %d  <%d>\n", function );
#endif

						if ( !(pktClass < MIN_3GLP_PKT_CLASS ) )
						{
							//	translate the header
#if 0 //  defined(TMS_SIM)
							pDataHdr->packetClass = pDataHdr->packetClass;
							pDataHdr->function    = pDataHdr->function;
							pDataHdr->siteInfo    = pDataHdr->siteInfo;
							pDataHdr->status      = pDataHdr->status;
							pDataHdr->msgLength   = pDataHdr->msgLength;
#else
							pDataHdr->packetClass = ntohs( pDataHdr->packetClass );
							pDataHdr->function    = ntohs( pDataHdr->function );
							pDataHdr->siteInfo    = ntohl( pDataHdr->siteInfo );
							pDataHdr->status      = ntohl( pDataHdr->status );
							pDataHdr->msgLength   = ntohl( pDataHdr->msgLength );
#endif

#ifdef	DEBUG_READ_PKTS
							printf ( "              : packet class = %d / %x\n", pDataHdr->packetClass, pDataHdr->packetClass );
							printf ( "              : function     = %d / %x\n", pDataHdr->function, pDataHdr->function );
							printf ( "              : site info    = %d / %x\n", pDataHdr->siteInfo, pDataHdr->siteInfo );
							printf ( "              : status       = %d / %x\n", pDataHdr->status, pDataHdr->status );
							printf ( "              : msgLength    = %d / %x\n\n", pDataHdr->msgLength, pDataHdr->msgLength );
#endif
						}
			
						if ( pktClass < MIN_3GLP_PKT_CLASS )
						{
#ifdef	DEBUG_READ_PKTS
							printf( "  ################  Read packet less than MIN_3GLP_PKT_CLASS\n\n" );
#endif

							// Add the packet to the list
							evt_TMSFunctionPacket *ntmsfp = tmsfp->Unpack();
							ntmsfp->SetIdNetToHost();

						    // If unpack gives us a new address then blast the old one.
						    if( ntmsfp != tmsfp ) {
                                free (tmsfp);
                                tmsfp = NULL;
						    }
							tmsfp = ntmsfp;		// update
						}
						AddReceived( tmsfp );
					}
				}
			}

#if defined(TMS)
			// If we had any packets, execute them
			if( num ) {

#ifdef	DEBUG_EXEC_PKTS
			printf( "     $$$$$$$$$$$$$$$$$##############################\n" );
			printf( "     $$$$$$$$$$$$$$$$$  Execute packets : num %d\n", num );
#endif

				// Execute all the received packets	
				Execute();
			}
			//Ignore();
#else
			// If we had any packets, execute them
			if( num ) {

#ifdef	DEBUG_EXEC_PKTS
			printf( "     $$$$$$$$$$$$$$$$$##############################\n" );
			printf( "     $$$$$$$$$$$$$$$$$  Execute packets : num %d\n", num );
#endif

				Execute(id);
			}
			//Ignore(id);
#endif

#if !defined(TMS)
		}
		destination = destination >> 1;
		id++;
	}
#endif

	return num;
}

// Ignore the whole shabang
#if defined(TMS)
int evt_TMSActionPacket::
internal_ignore(void) {
#else
int evt_TMSActionPacket::
internal_ignore(int destination) {
#endif
	evt_TMSTransport transport;
	evt_TMSFunctionPacket *tmsfp;
	int rnum, iter, psize, prev_num = num;

#if !defined(TMS)
	int id = 0;

	while( destination ) {
		if( destination & 0x1 ) {
#endif
#if defined(TMS)
			transport.SetNonBlocking(1);
#else
			transport.SetNonBlocking(id, 1);
#endif
#if defined(TMS)
			// Make sure our channel is open
			if( !transport.IsOpen() ) {
				goto fix_blocking;
			}
			
			// Read the number of packets
			if( !transport.ReadInt(rnum) ) {
				goto fix_blocking;
			}
#else
			// Make sure our channel is open
			if( !transport.IsOpen(id) ) {
				goto fix_blocking;
			}
			
			// Read the number of packets
			if( !transport.ReadInt(id, rnum) ) {
				goto fix_blocking;
			}
#endif

#if defined(TMS)
//			transport.SetNonBlocking(0);
#else
//			transport.SetNonBlocking(id, 0);
#endif

			if( debug_tms_transport ) {
				printf("Dropping action packet.\n");
			}
			
			// Add packets
			for(iter=0;iter<rnum;iter++) {
#if defined(TMS)
				// Packet Size
				if( !transport.ReadInt(psize) ) {
#else
				// Packet Size
				if( !transport.ReadInt(id,psize) ) {
#endif
					// Do nothing
					if( debug_tms_transport ) {
						printf("\tDropped BAD Function packet\n");
					}

				} else {
					// Allocate memory
					tmsfp = (evt_TMSFunctionPacket*) malloc( psize );
			
					// **NOTE**: because we're sending to more than one, we shouldn't
					//           bail till we're done, and we should do something so
					//           we don't resend the good packets.
#if defined(TMS)
					// Read the packet in
					if( !transport.ReadData(tmsfp, psize) ) {
#else
					// Read the packet in
					if( !transport.ReadData(id, tmsfp, psize) ) {
#endif
						if( debug_tms_transport ) {
							printf("\t*** Encountered Error ***\n");
						}
						
						// Free the bad packet
                        if (tmsfp) {
                            free (tmsfp);
                            tmsfp = NULL;
                        }
			
						// Clear out the garbage we got
						for(iter=iter + prev_num - 1;iter >= prev_num; iter--) {
							if( pkts[iter] ) {
				                free (pkts[iter]);
                                pkts[iter] = NULL;
                            }
						}
		
						// Add a NULL in its slot
						num = prev_num;

						goto fix_blocking;
					} else {
						if( debug_tms_transport ) {
							printf("\tDropped Function packet (PCID: %d, FPID: %d).\n",
								tmsfp->ClassID(), tmsfp->FunctionID() );
						}
                        free (tmsfp);
                        tmsfp = NULL;
					}
				}
			}
			
#if defined(TMS)
			// Reply with 0 length action packet
			transport.WriteInt(0);
			transport.Sync();
#else
			// Reply with 0 length action packet
			transport.WriteInt(id, 0);
			transport.Sync(id);
#endif

#if !defined(TMS)
		}
		destination = destination >> 1;
		id++;
	}
#endif

fix_blocking:
	
#if defined(TMS)
	transport.SetNonBlocking(0);
#else
	transport.SetNonBlocking(id, 0);
#endif

	return 0;
}

#if !defined(TMS)
// Receive the whole shabang
void evt_TMSActionPacket::
Execute(int reply_id) {
	// Make a new action packet for a reply
	evt_TMSActionPacket	reply_packet ( tmDispatch );

	int pktClass = 0;

	// Execute all packets
	for(;exec_off<num;exec_off++) 
	{
		DataHeader3GLP *pDataHdr = (DataHeader3GLP *)( ((char*)pkts[ exec_off ]) + sizeof(void*));
		int l_pktClass = pDataHdr->packetClass;
		if ( l_pktClass < MIN_3GLP_PKT_CLASS )
		{
			pkts[exec_off]->Execute( reply_packet );
		}
		else
		{
#ifdef	DEBUG_EXEC_PKTS
			int funcNum  = pDataHdr->function;
			int msgLen   = pDataHdr->msgLength;

			printf( "     In execute for %d : %d\n", reply_id, exec_off + 1 );
			printf( "     %x ----> rcvd exec Receive cmd : class %d  func %d  len %d disp %x\n", 
					this, l_pktClass, funcNum, msgLen, tmDispatch );
#endif
			if ( tmDispatch )
			{
				tmDispatch( reply_packet, pkts[exec_off] );
			}
		}
	}
	
	// Send a cumulative reply
	reply_packet.Send( 1 << reply_id );
	
}
#endif

#if 0
// Receive the whole shabang
int evt_TMSActionPacket::
Ignore(void) {
	evt_TMSTransport transport;
	evt_TMSFunctionPacket *tmsfp;
	int rnum, iter, psize, rval = num;
	
	// Read the number of packets
	if( !transport.ReadInt(rnum) ) {
		return -1;
	}
	
	// Add packets
	for(iter=0;iter<rnum;iter++) {
		// Packet Size
		if( transport.ReadInt(psize) ) {
			// Allocate memory
			tmsfp = (evt_TMSFunctionPacket*) malloc(psize);

			// Get the packet
			transport.ReadData(tmsfp, psize);
				
			// Free the packet
			free( tmsfp );
		}
	}
	
	// Reply with 0 length action packet
	transport.WriteInt(0);
	transport.Sync();
}
#endif

// Send the whole shabang
#if defined(TMS)
int evt_TMSActionPacket::
Send(void) {
	int rv;

	while( ( rv = internal_send() ) == -1 )
	{
	}
	return rv;
}
#else
int evt_TMSActionPacket::
Send(int destination) {
	int rv;

	while( ( rv = internal_send(destination) ) == -1 )
	{
	}
	return rv;
}
#endif

// Receive the whole shabang
#if defined(TMS)
int evt_TMSActionPacket::
Receive(void) {
	int rv;
	while( ( rv = internal_receive() ) == -1 ) 
	{
	}
	return rv;
}
#else
int evt_TMSActionPacket::
Receive(int destination) {
	int rv;
	while( ( rv = internal_receive(destination) ) == -1 )
	{
	}
	return rv;
}
#endif


/*****************************************************************************
        Functions from TMSPacket.hxx
*****************************************************************************/

// -----------------------------------------------------------------------------------
// SetVPtr
// This function is a kludge used to set up the pointer to the virtual table correctly.
// This needs to be called before any virtual functions can be called on a FPacket.
// -----------------------------------------------------------------------------------

void evt_TMSFunctionPacket::
SetVPtr(void) {
   register unsigned long pcid = ClassID(), fpid = FunctionID();
   register void **class_table, *func_ptr;

   if( pcid < 1 || pcid > (int) evt_TMSFPacket_DerivedVtbls[0] || ( class_table =
         evt_TMSFPacket_DerivedVtbls[ClassID()] ) == NULL || fpid < 1 ||
         fpid > (int) class_table[0] || ( func_ptr = class_table[FunctionID()] ) ==
         NULL ) {
      *(void **)( (char *) this ) = EV_FPACKET_NULL;
   } else {
      *(void **)( (char *) this ) = func_ptr;
   }
}

