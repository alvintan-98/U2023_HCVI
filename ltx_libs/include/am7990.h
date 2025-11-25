/* 
 * am7990.h -- header file for the LANCE driver code for the VME47 
 */
/*
 *   This source file is the property of LTX Corporation.
 *             Copyright 1986, LTX Corporation
 */
/*
 *  Revision History:
 *  
 *  11-22-91    FLB     Added multiple inclusion protection.
 *  04-17-90    FLB     Deleted definition of ONE_SECOND which was 700000 since this
 *                          is not really a constant but will vary as the TC processor
 *                          changes.
 */
#ifndef AM7990_H
#define AM7990_H

/* Special 'C++' define not needed */
/* #ifdef _LTX_CXX
 * extern "C"
 *     {
 * #endif 
 */
 
#define CSR0        0           /* Identifies LANCE's CSR0 */
#define CSR0_ERR    0x8000      /* High bit set if error */
#define CSR0_BABL   0X4000      /* transmitter timeout */
#define CSR0_CERR   0X2000      /* Collision error (when LANCE fucks up collision recovery) */
#define CSR0_MISS   0X1000      /* Receiver missed a packet because of no receive buffer */
#define CSR0_MERR   0X080       /* Memory error */
#define CSR0_RINT   0X400       /* packet received */
#define CSR0_TINT   0X200       /* transmit complete */
#define CSR0_IDON   0X100       /* Initialization done */
#define CSR0_INTR   0X80        /* Interrupt */
#define CSR0_INEA   0X40        /* Interrupt enable */
#define CSR0_RXON   0X20        /* Receive enabled */
#define CSR0_TXON   0X10        /* Transmit enabled */
#define CSR0_TDMD   0X8         /* Transmit demand */
#define CSR0_STOP   0X4         /* Stop LANCE */
#define CSR0_STRT   0X2         /* Start LANCE */
#define CSR0_INIT   0X1         /* Initialize LANCE */

#define CSR1        1           /* Identifies LANCE's CSR1 (low 16 bits of init block addr) */
#define CSR2        2           /* Identifies LANCE's CSR2 (low 8 bits of init block addr) */

#define CSR3        3           /* Identifies LANCE's CSR3 */    
#define CSR3_BSWP   0x4         /* Perform byte swapping (must be set for 680x0) */
#define CSR3_ACON   0x2         /* Don't know, don't set, and don't care */
#define CSR3_BCON   0x1         /* defines bus acquisition method, must be set for 680x0 */

/*********************************************************************************************************/

/* Receive message descriptor one bit settings */
#define RMD1_OWN    0X8000      /* LANCE owns the message descriptor */
#define RMD1_ERR    0X4000      /* error in reception */
#define RMD1_FRAM   0X2000      /* framing error */
#define RMD1_OFLO   0X1000      /* overflow */
#define RMD1_CRC    0X800       /* CRC error */
#define RMD1_BUFF   0X400       /* LANCE does not own the next buffer but it needs to */
#define RMD1_STP    0X200       /* Start of packet */
#define RMD1_ENP    0X100       /* end of packet */

/* Transmit message descriptor one bit settings */
#define TMD1_OWN    0X8000      /* LANCE owns the message descriptor */
#define TMD1_ERR    0X4000      /* error in transmission */
#define TMD1_RES0   0X2000      /* reserved (call 1-800-123-4567 for reservations) */
#define TMD1_MORE   0X1000      /* more than one retry needed to complete transmission */
#define TMD1_ONE    0X800       /* one retry needed */
#define TMD1_DEF    0X400       /* LANCE had to defer transmission for a moment */
#define TMD1_STP    0X200       /* start of packet */
#define TMD1_ENP    0X100       /* end of packet */

/* Transmit message descriptor three bit settings */
#define TMD3_BUF    0X8000      /* Buffer error - ENP not set and LANCE does not own the next */
#define TMD3_RES0   0X4000      /* reserved (call 1-800-123-4567 for reservations) */
#define TMD3_LCOL   0X2000      /* Late collision */
#define TMD3_LCAR   0X1000      /* Loss of carrier */
#define TMD3_RTRY   0X800       /* 16 retries and LANCE still failed */

#define RRNG_SIZE   128         /* size of receive ring (as big as it gets at 128) */
#define TRNG_SIZE   128         /* size of receive ring (as big as it gets at 128) */

#define RRNG_MASK   0xE000      /* Top three bits on means 128 (2**7) - must match RRNG_SIZE */
#define TRNG_MASK   0xE000      /* Top three bits on means 128 (2**7) - must match TRNG_SIZE */

typedef struct {                /* Message descriptor structure (used for both xmit and rcv) */
    WORD    Md0,                /* low 16 bits of buffer address */
            Md1,                /* second word (see RMD1_* and TMD1_* constants above) */
                                /* also contains high 8 bits of buffer address */
            Md2,                /* negative of buffer length */
            Md3;                /* receive - true length of received data */
                                /* transmit - see TMD3_* constants above */
} mdesc;

/* initialization mode bit settings */
#define IM_PROM     0X8000      /* NO, Promiscuous mode - receive everything */
#define IM_INTL     0X40        /* NO, Internal loopback */
#define IM_DRTY     0X20        /* NO, Disable retry */
#define IM_COLL     0X10        /* NO, Force collision */
#define IM_DTCR     0X8         /* NO, Disable transmit CRC */
#define IM_LOOP     0X4         /* NO, Loopback (internal or external depending on IM_INTL) */
#define IM_DTX      0X2         /* NO, Disable transmitter */
#define IM_DRX      0X1         /* NO, disable receiver */

typedef struct {                /* Initialization block structure */
    WORD    Mode;               /* mode of operation (see IM_* constants above) */
    WORD    Padr[3];            /* physical address the LANCE should use for reception */
    WORD    LadRf[4];           /* Logical address filter (not used) */
    WORD    RdRa1,              /* Receive descriptor ring address */
            RdRa2;
    WORD    TmRa1,              /* Transmit descriptor ring address */
            TmRa2;
} init_blk;

#define     RDP     0xFFFE1800  /* Address of LANCE's data port register */
#define     RAP     0xFFFE1802  /* Address of LANCE's register address port */


typedef struct {                /* structure of IEEE 802.3 portion of packet that we deal with */
    WORD    DstAdr[3],          /* 48 bit destination address */
            SrcAdr[3];          /* 48 bit source address */
    WORD    Proto;              /* 16 bit protocol type */
} enet_head;

typedef struct {     /* Our own proprietary header - must be 86 bytes in size */
    WORD    Bs;         /* Block Size - size of this struct plus data size */
    WORD    mType;      /* type of packet */
    WORD    SlOffset;   /* data offset within sub-block */
    INT     TotSize;    /* total size of transmission (only useful when OPEN bit set in mType) */
    BYTE    PacketID;   /* ID/Sequence number of this packet */
    BYTE    NumAcks;    /* Number of IDs in the following array (only useful when SYNCH bit set */
                        /* in mType */
    BYTE    Acks[72];   /* IDs of all the packets that are being/requesting ACKs */
    WORD    SpclCmd;    /* special command word */
} head;

typedef struct {    /* Structure of packet as it appears to LANCE */
    enet_head   eh;     /* IEEE 802.3 portion */
    head        mh;     /* Our proprietary portion */
                        /* data follows */
} msg_head;

#define     CRC_SIZE    4       /* size of four byte CRC generated at the end of all packets */

#define     LOCAL_PADDR     0x2222  /* Hard wired local physical address (0x222222222222) */
#define     REMOTE_PADDR    0x4444  /* Hard wired remote physical address (0x444444444444) */

#define     MAX_DATA_LEN    1400    /* maximum data length of packet (restricted by */
                                    /* APOLLO's 1K DMA size) */
#define     MIN_PKT_LEN     sizeof (msg_head)  /* Minimum packet length */
                                    /* restricted by LANCE's 100 byte requirement on rcv bufs */
#define     MAX_SLIDE       (65536 / (MAX_DATA_LEN + MIN_PKT_LEN) * MAX_DATA_LEN) /* most we can send without acknowledgement */

/* Packet type bit settings - these go into .mType in the head structure */
#define     PKT_OPEN        0x1     /* Packet signals the beginning of a block transmission */
#define     PKT_ACK         0x2     /* packet requires Acknowledgement */
#define     PKT_DATA        0x4     /* packet contains data */
#define     PKT_SYNCH       0x8     /* packet requires synchronization */
#define     PKT_ACKED       0x10    /* packet is an ACK for a packet requesting an ACK */

#ifndef     TRUE                    /* make sure TRUE and FALSE are defined */
#define     TRUE    (1 == 1)
#define     FALSE   (1 == 0)
#endif

/* Special 'C++' define not needed */
/* #ifdef _LTX_CXX
 *     }
 * #endif
 */
 
#endif /* AM7990_H */


















