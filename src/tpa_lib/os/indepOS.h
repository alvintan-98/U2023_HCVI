#ifndef INDEPOS_H
static char *INDEPOS_H_SCCS = "%Z% %G% %I% %M%";
#define INDEPOS_H
/*******************************************************************************
 *  Copyright (C) LTX 1989.  All rights reserved.
 *
 *  Created: Mei-Mei Su
 * 
 *
 *******************************************************************************/

#ifdef __STDC__
extern int _putch(char ch);
#else
extern int _putch();
#endif
extern int _have_getch();
extern int _getch();

#include "tpa_memory.h"
#include "vme_mail.h"

#ifdef FORCE
#include "force_sram.h"
#include "force_reg.h"
#define INTERRUPT_JUMP_TABLE 0x1000
#define TRAP_TABLE 0x400

#elif defined TADPOLE
#include "tp880v.h"

/******************************************************************
 *
 * 	IOS communication with the 68k
 *
 * Much of the data structures came from the tadpole monitor because
 * they are defined in the 68k.
 ******************************************************************/


/*
 * FROM MEM.H
 */

/*
 * Definitions of message types that the mem driver uses
 */
#define	MEM_READ	0x0500	/* Read from IOS memory	*/
#define MEM_RACK	0x0501	/* ACK for MEM_READ	*/
#define MEM_WRITE	0x0502	/* Write to IOS memory	*/
#define MEM_WACK	0x0503	/* ACK for MEM_WRITE	*/


/*
 * Memory read and write operations use this structure to specify
 * the operands.
 */
struct rwmem {
	unsigned char	*haddr;		/* Start of host ram	*/
	unsigned char	*iaddr;		/* Start of IOS sram	*/
	unsigned int	count;		/* Bytes to copy	*/
	int		type;		/* Type of IOS memory	*/
};


/*
 * Meanings of the bits in the type field above
 */
#define M_RAM		0x00		/* Normal memory	*/
#define M_NVRAM		0x01		/* Non Volatile memory	*/
#define M_EEPROM	0x02		/* EEPROM		*/

/*
 * FROM IOSCOM.H
 */

/*
 * The madr defines the source or destination of a message in terms of a
 * server number, and a value that is interpreted by the server itself.
 * This is analogous to the major and minor device numbers used by a UNIX
 * device driver.
 */
typedef struct m_addr {
        int     server;         /* 'major' device no */
        int     service;        /* 'minor' device no */
} m_addr;

/*
 *
 * The message structure is used for sending requests and
 * responses to handlers and the message dispatcher.
 */
typedef struct message {
        struct  message *next;          /* Next message on the queue    */
        struct  message *prev;          /* Previous message on the queue*/
        struct  m_addr  source;         /* Source of this message       */
        struct  m_addr  dest;           /* Destination of this message  */
                int     type;           /* Type of the message          */
                int     status;         /* Status of the message        */
                short   *body;          /* Pointer to the message body  */
} message;

/*
 * Definitions for the status field
 */
#define MSG_NOERR       0       /* No error     */
#define MSG_ERR         1       /* Fatal error  */

/*
 * Indices of servers in devicetbl.  These are also the
 * values for the dest.server field in a host message.
 * They tell the 68k what server to wake up for this message.
 */
#define SERV_HOST       0       /* Host (88000) `server'*/
#define SERV_CONTROL    1       /* Control server       */
#define SERV_SERIAL     2       /* Serial server        */
#define SERV_SCSI       3       /* Scsi server          */
#define SERV_RTC        4       /* Rtc server           */
#define SERV_MEM        5       /* Memory server        */



/*
 * The interface structure contains all the variables that must be at a fixed
 * address in shared DRAM. It should start at the bottom of the top 16k of
 * DRAM.
 */
typedef struct interface {
        message *request_list;  /* Pointer to list of request messages  */
        message *reply_list;    /* Pointer to list of message replies   */
} interface;

/*
 * FROM CON.H
 */
/*
 * Definitions of message types that the control driver uses
 */
#define CON_EXIT        0x0102  /* Exit to monitor              */

/*
 * FROM SERIAL.H
 */
/*
 * Definitions of message types that the serial driver uses
 */
#define SER_TXBLK       0x0200  /* Block of characters to be received   */
#define SER_TXACK       0x0201  /* Ack for SER_TXACK                    */
#define SER_RXBLK       0x0202  /* Block of characters received         */
#define SER_RXACK       0x0203  /* Ack for SER_RXBLK                    */
#define SER_CONTROL     0x0204  /* Control message                      */
#define SER_STATUS      0x0205  /* Response to SER_CONTROL              */
/*
 * Structure of a ccblock as used to send transmit characters to the serial
 * driver.
 */
struct ccblock {
    char        *c_ptr;         /* Buffer address       */
    short       c_count;        /* Character count      */
    short       c_size;         /* Buffer size          */
};

#endif 

#ifdef TPA
typedef long unsigned ino_t;
typedef short dev_t;
typedef long off_t;

struct stat {
    dev_t	st_dev;
    ino_t	st_ino;
    off_t	st_size;
    long	dummy[16];
};

/* UNIX Structure representing time since epoch*/
struct timeval {
    long tv_sec;		/* seconds */
    long tv_usec;		/* fractional microseconds */
};

/* Only needed to compile */
struct timezone {
    int tz_minuteswest;
    int tz_dsttime;
};


struct tms {
    clock_t tms_utime;		/* user time */
    clock_t tms_stime;		/* system time */
    clock_t tms_cutime;		/* user time of all children */
    clock_t tms_cstime;		/* system time of all children */
};
#endif
#endif
