// This file is not used in PMOS, and so can be deleted
// The extm_rpc.c under tc_drivers provides the same functionalities using
// direct calls.

//******************************************************************************
//* Copyright 2002, LTX Corporation, Westwood, MA
//*
//* Author  : Todor Petrov
//* extm_rpc: RPC interface for extm drivers. A driver routine that implements
//*           a function packet according to the Open Platform concept can be
//*           called remotely using the stuff below. 
//*           This is enVision part of the code. The TC part is in 
//*           ltx_drivers/tc_drivers/extm_rpc.c. There is also a description
//*           on the exchanged messages there.
//*******************************************************************************

#include <TestProg.hxx>
#include "include/extm_rpc.h"
#include "include/tc_cmds.h"
#include "include/sock_ipc.hxx"
#include "include/ipc_msg.hxx"
#include "mtplib/mtp_client.hxx"

// Pointer to the read data:
static BYTE *ReadDataPtr = NULL;

// Pointer to the next read data block:
static BYTE *DataBlockPtr = NULL;      

static int extm_rpc_ipc_write_fault (STS& sts)
// Prints an error message and returns EXTM_FAULT.
{
    // Print something:
    fprintf (stderr, "IPC write error: %s (EXTM RPC)\n", sts.msg());
    
    return EXTM_FAULT;
}

static int extm_rpc_ipc_read_fault (IPC_MSG& msg, STS& sts)
// Prints an error message, cleans up and returns EXTM_FAULT.
{
    // Print something:
    fprintf (stderr, "IPC read error: %s (EXTM RPC)\n", sts.msg());
    
    // Clean up the read buffer:
    if (ReadDataPtr)
    {
        free (ReadDataPtr);
        ReadDataPtr = NULL;
    }

    // Gobble data:
    msg.close_read(sts);
    
    return EXTM_FAULT;
}

void * extm_rpc_data(unsigned *aligned_block_size)
// Returns a pointer to a block of read data. There should be a block of data 
// for each read clause of the function packet. In each block there should be a 
// value for each channel. If no more data is available, NULL is returned. If
// the <aligned_block_size> argument is not NULL and the data is not NULL, the 
// size of the data block plus the 8-byte-aligment padding is returned there.
{
    long long *current_block_ptr;      // pointer to the block we need to return 
    
    // Return NULL if not initialized:
    if (ReadDataPtr == NULL)
        return NULL;

    // Return NULL if the end of data is reached:
    if (*(long long *)DataBlockPtr == sizeof(long long))
        return NULL;
    
    // Save the current block's pointer:
    current_block_ptr = (long long *)DataBlockPtr;
    
    // Advance the data pointer with the aligned block size of the current block: 
    DataBlockPtr += *current_block_ptr;       
    
    // Return the block size:
    if (aligned_block_size)
        *aligned_block_size = (unsigned)*current_block_ptr - sizeof(long long);
    
    // Skip the aligned block size and return a pointer to the data:
    return current_block_ptr + 1;
}

void extm_rpc_free_data ()
// Frees the data buffer.
{
    if (ReadDataPtr)
    {
        free (ReadDataPtr);
        ReadDataPtr = NULL;
    }
}

static int extm_rpc_read_reply (IPC_MSG& msg)
// Reads the reply for the RPC, alignes and stores the read data (if any) and 
// returns the RPC result.
{
    STS           sts;                  // IPC status
    int           rpc_result;           // RPC result
    unsigned long block_size;           // size of the current data block
    unsigned long data_buf_len = 0;	// current data buffer length
    unsigned long data_len     = 0;	// collected data's length
    const int     buf_inc      = 16000; // buffer size increment
    long long     aligned_block_size;   // size the current data block takes
    unsigned long aligned_block_offset; // offset of the current block in the buffer
    
    // Read the reply message:
    msg.read_reply (TC_R_EXTM_RPC, sts);
    if (!sts.ok()) return extm_rpc_ipc_read_fault(msg, sts);

    // Read the RPC result:
    msg.read_data (&rpc_result, sizeof(rpc_result), sts);
    if (!sts.ok()) return extm_rpc_ipc_read_fault(msg, sts);

    // Free the last read data buffer:
    extm_rpc_free_data();
    	
    // Read the data block's size:
    msg.read_data (&block_size, sizeof(block_size), sts);
    if (!sts.ok()) return extm_rpc_ipc_read_fault(msg, sts);
    
    // Get the read data if any. We need to loop if there is at least one
    // block and we have to break after storing the aligned block size of
    // the last zero-length block. If the first block's size is zero we
    // don't want to read any further, because the extm_rpc_data is secure
    // even without the dummy block at the end since ReadDataPtr is NULL.
    while (block_size || ReadDataPtr)
    {
        // Set the offset of the new block in the buffer:	
	aligned_block_offset = data_len;

        // Compute the space the block will occupy in the buffer. It is
	// the size of the block itself, plus a long long field to hold
	// the aligned block size plus alignment extra bytes if any.
	// Every block should be aligned on a 8-byte boundary.
	aligned_block_size = block_size + sizeof(aligned_block_size) + 
	    ((block_size & 7) ? 8 - (block_size & 7) : 0);

        // Update the collected data's length. It's a bit premature, but...
        data_len += (unsigned long)aligned_block_size;
    
        // Check if the buffer is big enough to handle the data:
        if (data_buf_len < data_len || !ReadDataPtr)
        {
            ReadDataPtr = (BYTE*) realloc (ReadDataPtr, data_len + buf_inc);
	   
	    if (ReadDataPtr == NULL)
	    {	
                fprintf (stderr, "Memory reallocation error (EXTM RPC)\n");
    
		// Gobble data:
                msg.close_read (sts);
		
                return EXTM_FAULT;
	    }
	   else
	       // Update the buffer length tracking variable:
	       data_buf_len = data_len + buf_inc;
        }
       
        // Store the aligned block size:
	*(long long *)(ReadDataPtr + aligned_block_offset) = aligned_block_size;
	
        // Break if we have hit the end of data:
	if (!block_size) break;   
	
        // Read the data block:
        msg.read_data (ReadDataPtr + aligned_block_offset + 
	               sizeof(aligned_block_size), block_size, sts);
        if (!sts.ok()) return extm_rpc_ipc_read_fault(msg, sts);

        // Read the next data block's size:
        msg.read_data (&block_size, sizeof(block_size), sts);
        if (!sts.ok()) return extm_rpc_ipc_read_fault(msg, sts);
    }

    msg.close_read (sts);
    
    // Prepare for reading of the first block:
    DataBlockPtr = ReadDataPtr;

    return rpc_result;
}

int extm_rpc (EXTM_RPC_FP_ID fp_id, void * fp, unsigned long fp_size,
              boolean force_tcif)
// Performs an RPC to an extm driver's function packet routine that doesn't
// take any pin/chan arguments.
{
    STS            sts;
    int            test_head = EV_CURTP->GetHead() + 1;
    SOCK_IPC      *server = NULL;//MTP_Client::Connection(getEvExecTcSer(test_head));
    IPC_MSG        msg(getEvExecDev(test_head));
    unsigned long  aligned_fp_size; // fp_size + allignment byte

    // Try a direct connection to TC if it's allowed:
    if (!force_tcif)
        server = MTP_Client::Connection(getEvExecTcSer(test_head));

    // Try a connection through TCIF otherwise:
    if (!server)
        server = MTP_Client::GetSocket(eTcif); //getEvExecTcifSer(test_head));

    // Check if the socket is finally intact:
    if (!server)
    {
       fprintf (stderr, "Unable to get Tcif<-->Ev_Exec socket on head %d (0 - 1) "
                "for extm RPC\n", test_head);
       return EXTM_FAULT;
    }

    // Compose the message header:
    msg.write_msg  (server, DEV_TC, TC_EXTM_RPC, test_head, STS_OK, sts);
    if (!sts.ok()) return extm_rpc_ipc_write_fault(sts);

    // Write the fp_id:
    msg.write_data (&fp_id, sizeof(fp_id), sts);
    if (!sts.ok()) return extm_rpc_ipc_write_fault(sts);

    // Write the fp's size:
    msg.write_data (&fp_size, sizeof(fp_size), sts);
    if (!sts.ok()) return extm_rpc_ipc_write_fault(sts);

    // Write the fp itself:
    msg.write_data (fp, fp_size, sts);
    if (!sts.ok()) return extm_rpc_ipc_write_fault(sts);
        
    // Flush the buffer:
    msg.close_write(sts);
    if (!sts.ok()) return extm_rpc_ipc_write_fault(sts);
    
    // Get the RPC result and the read data:
    return extm_rpc_read_reply(msg);
}

int extm_rpc (EXTM_RPC_FP_ID fp_id, 
              unsigned short * chan1, unsigned short cnt1,
              void * fp, unsigned long fp_size, boolean force_tcif)
// Performs an RPC to an extm driver's function packet routine that 
// takes 1 pin/chan argument.
{
    STS            sts;
    int            test_head = EV_CURTP->GetHead() + 1;
    SOCK_IPC      *server = NULL; //MTP_Client::Connection(getEvExecTcSer(test_head));
    IPC_MSG        msg(getEvExecDev(test_head));
    unsigned long  aligned_fp_size; // fp_size + allignment byte

    // Try a direct connection to TC if it's allowed:
    if (!force_tcif)
        server = MTP_Client::Connection(getEvExecTcSer(test_head));

    // Try a connection through TCIF otherwise:
    if (!server)
        server = MTP_Client::GetSocket(eTcif); //getEvExecTcifSer(test_head));

    // Check if the socket is finally intact:
    if (!server)
    {
       fprintf (stderr, "Unable to get Tcif<-->Ev_Exec socket on head %d (0 - 1) "
                "for extm RPC\n", test_head);
       return EXTM_FAULT;
    }

    // Compose the message header:
    msg.write_msg  (server, DEV_TC, TC_EXTM_RPC, test_head, STS_OK, sts);
    if (!sts.ok()) return extm_rpc_ipc_write_fault(sts);

    // Write the fp_id:
    msg.write_data (&fp_id, sizeof(fp_id), sts);
    if (!sts.ok()) return extm_rpc_ipc_write_fault(sts);

    // Write the fp's aligned size (i.e. fp + align byte to align the 
    // next data on a two-byte boundary):
    aligned_fp_size = fp_size + (fp_size & 1);
    msg.write_data (&aligned_fp_size, sizeof(aligned_fp_size), sts);
    if (!sts.ok()) return extm_rpc_ipc_write_fault(sts);

    // Write the fp itself:
    msg.write_data (fp, fp_size, sts);
    if (!sts.ok()) return extm_rpc_ipc_write_fault(sts);
    
    // Write an alignment dummy byte if necessary:
    if (fp_size != aligned_fp_size)
    {
        msg.write_data (&aligned_fp_size, 1, sts);
        if (!sts.ok()) return extm_rpc_ipc_write_fault(sts);
    }

    // Write the channel stuff:
    msg.write_data (&cnt1, sizeof(cnt1), sts);
    if (!sts.ok()) return extm_rpc_ipc_write_fault(sts);
    msg.write_data (chan1, cnt1 * sizeof(*chan1), sts);
    if (!sts.ok()) return extm_rpc_ipc_write_fault(sts);

    // Flush the buffer:
    msg.close_write();
    if (!sts.ok()) return extm_rpc_ipc_write_fault(sts);
    
    // Get the RPC result and the read data:
    return extm_rpc_read_reply(msg);
}

int extm_rpc (EXTM_RPC_FP_ID fp_id, 
              unsigned short * chan1, unsigned short cnt1,
              unsigned short * chan2, unsigned short cnt2,
              void * fp, unsigned long fp_size, boolean force_tcif)
// Performs an RPC to an extm driver's function packet routine that 
// takes 2 pin/chan arguments.
{
    STS            sts;
    int            test_head = EV_CURTP->GetHead() + 1;
    SOCK_IPC      *server = NULL; //MTP_Client::Connection(getEvExecTcSer(test_head));
    IPC_MSG        msg(getEvExecDev(test_head));
    unsigned long  aligned_fp_size; // fp_size + allignment byte

    // Try a direct connection to TC if it's allowed:
    if (!force_tcif)
       server = MTP_Client::GetSocket(eTc); //getEvExecTcSer(test_head));

    // Try a connection through TCIF if a TC socket is not available:
    if (!server)
        server = MTP_Client::GetSocket(eTcif); //getEvExecTcifSer(test_head));

    // Check if the socket is finally intact:
    if (!server)
    {
       fprintf (stderr, "Unable to get Tcif<-->Ev_Exec socket on head %d (0 - 1) "
                "for extm RPC\n", test_head);
       return EXTM_FAULT;
    }

    // Compose the message header:
    msg.write_msg  (server, DEV_TC, TC_EXTM_RPC, test_head, STS_OK, sts);
    if (!sts.ok()) return extm_rpc_ipc_write_fault(sts);

    // Write the fp_id:
    msg.write_data (&fp_id, sizeof(fp_id), sts);
    if (!sts.ok()) return extm_rpc_ipc_write_fault(sts);

    // Write the fp's aligned size (i.e. fp + align byte to align the 
    // next data on a two-byte boundary):
    aligned_fp_size = fp_size + (fp_size & 1);
    msg.write_data (&aligned_fp_size, sizeof(aligned_fp_size), sts);
    if (!sts.ok()) return extm_rpc_ipc_write_fault(sts);

    // Write the fp itself:
    msg.write_data (fp, fp_size, sts);
    if (!sts.ok()) return extm_rpc_ipc_write_fault(sts);
    
    // Write an alignment dummy byte if necessary:
    if (fp_size != aligned_fp_size)
    {
        msg.write_data (&aligned_fp_size, 1, sts);
        if (!sts.ok()) return extm_rpc_ipc_write_fault(sts);
    }

    // Write the channel stuff:
    msg.write_data (&cnt1, sizeof(cnt1), sts);
    if (!sts.ok()) return extm_rpc_ipc_write_fault(sts);
    msg.write_data (chan1, cnt1 * sizeof(*chan1), sts);
    if (!sts.ok()) return extm_rpc_ipc_write_fault(sts);
    msg.write_data (&cnt2, sizeof(cnt2), sts);
    if (!sts.ok()) return extm_rpc_ipc_write_fault(sts);
    msg.write_data (chan2, cnt2 * sizeof(*chan2), sts);
    if (!sts.ok()) return extm_rpc_ipc_write_fault(sts);

    // Flush the buffer:
    msg.close_write();
    if (!sts.ok()) return extm_rpc_ipc_write_fault(sts);
    
    // Get the RPC result and the read data:
    return extm_rpc_read_reply(msg);
}
