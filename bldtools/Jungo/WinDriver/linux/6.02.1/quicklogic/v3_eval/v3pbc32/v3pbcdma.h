/*********************************************************************
 **
 * Module: PBC_DMA
 **
 * File Name: v3pbcdma.h
 **
 * Authors: Vadim Moshinsky
 **
 * Copyright (c) 1997-1999 V3 Semiconductor. All rights reserved.
 *
 * V3 Semiconductor makes no warranties for the use of its products.  V3 does
 * not assume any liability for errors which may appear in these files or
 * documents, however, we will attempt to notify customers of such errors.
 *
 * V3 Semiconductor retains the right to make changes to components,
 * documentation or specifications without notice.
 *
 * Please verify with V3 Semiconductor to be sure you have the latest
 * specifications before finalizing a design.
 **
 * $NoKeywords: $
 **
 * Description:
 * This file consisting in prototypes and definitions for
 * DMA services using PBC based board
 **
 ********************************************************************/

#ifndef _V3PBCDMA_H_
#define _V3PBCDMA_H_

#ifdef __cplusplus
extern "C" {
#endif

/*
 * If the global variables are to be instantiated in a specific module
 * then GLOBAL_VARIABLES is define just prior to including this file.
 * The GLOBAL_VARIABLES variable is promptly undefined to prevent other
 * modules from instantiating their global variables.
 * The _GLOBAL_VARIABLES_PBC_DIAG_H_ define can then be used to istantiate
 * and global variables.
 * LOCAL_EXTERN is a macro for extern or nothing depending on how this include
 * file is called the variable will be accessible.
 */

#undef LOCAL_EXTERN
#ifdef GLOBAL_VARIABLES
        #undef GLOBAL_VARIABLES
        #define _GLOBAL_VARIABLES_PBC_DMA_H_
        #define LOCAL_EXTERN
#else /* GLOBAL VARIABLES */
        #define LOCAL_EXTERN extern
#endif /* GLOBAL_VARIABLES */

/*********************************************************************
 **
 * Include files that this include file depends on.
 **
 ********************************************************************/


/*********************************************************************
 **
 * Equates
 **
 ********************************************************************/
#define PBC_DMA_READ                            TRUE
#define PBC_DMA_WRITE                           FALSE
#define PBC_DMA_BLOCK                           TRUE

#define PCI_TO_LOCAL                            BIT4
#define LOCAL_TO_PCI                            0

// #define DMA_CHANNEL_0                                0
// #define DMA_CHANNEL_1                                1
#define DMA_EXPIRATION_TIME                     100 // 100 milliseconds

#define DMA_DSCR_FLAG_RESET                     0
#define DMA_DSCR_FLAG_SET                       ~(DMA_DSCR_FLAG_RESET)

#define PBC_DMA_STATUS_SUCCESS          TRUE

#define PBC_DMA_DSCR_SET_CTRL(p,v) (((PPBC_DMA_DSCR)p)->dclr.Ctrl = v)
#define PBC_DMA_DSCR_SET_LEN(p,v)  (((PPBC_DMA_DSCR)p)->dclr.Len = v)


typedef enum DmaBdMngMode_tag {

        SINGLE_BUFFER_MODE      = 0, // NO descriptors - single buffer mode
        SERIAL_LINEAR_MODE      = 1, // Simple linear mode BD's placed one by one, last.next = 0
        DYNAMIC_LINEAR_MODE     = 2, // Dynamic linear mode BD's allocated in LB_MEM, last.next = 0
        SERIAL_RING_MODE        = 3, // Simple ring mode BD's placed one by one, last.next = first
        DYNAMIC_RING_MODE       = 4      // Dinamic ring mode BD's BD's allocated in LB_MEM, last.next = first

} DMA_BD_MNG_MODE;

typedef enum DmaStatus_tag {
        SUCCESS                                 = 0,
        FAIL_TO_ALLOCATE_DSCR   = 1,
        FAIL_TO_SET_BD                  = 2,
        FAIL_NO_FREE_DSCR               = 3,
        FAIL_NOT_SUPPORT_DSCR   = 4,
        FAIL_DMA_TIME_OUT               = 5,
        NOT_IMPLEMENTED                 = 6

} DMA_RET_STATUS;


/*********************************************************************
 **
 * Data Structures
 **
 ********************************************************************/
typedef struct _dma_dscr                        // DMA descriptor structure
{
        DWORD dwDmaPciAddr;                             // Next DMA_PCI_ADDRx value
        DWORD dwDmaLocalAddr;                   // Next DMA_LOCAL_ADDRx value
        
        union _dma_ctrl {
                DWORD dwDmaCtrlLen;                     // Next DMA_CSRx Next DMA_LENGTHx value
                struct _bitfields {
                        int Len  : 24;                  // buffer length in bytes
                        int Ctrl : 8;                   // value to be loaded to DMA_SCR register
                } dclr;
        };
        
        DWORD dwDmaCtlbAddr;                    // Next DMA_CTLB_ADDRx value in local memory space
        
        DWORD dwDmaNextBd;                              // Next BD in virtual memory space
        DWORD dwPktOrder;                               // Number of the descriptor in the list

        union _dscr_flags {                             // flags of BD in the list
                DWORD  dwFlags;
                struct _flag_bits {
                        int fLast        : 1;                   
                        int fTail        : 1;
                        int fHead        : 1;
                        int reserved : 29;
                } flags;
        };
        DWORD dwReserved;
                
} PBC_DMA_DSCR, *PPBC_DMA_DSCR;


typedef struct _dma_ctx                         // DMA context structure
{
        BYTE                    bDmaChannelId;  // DMA channel in PBC chip
        BYTE                    bDmaDirection;  // Read or Write
        BOOL                    fBusy;                  // Descriptor chain is busy
        BOOL                    fBlocking;              // Poll DMA transfer complete
        DMA_BD_MNG_MODE dwType;                 // type of the DMA descriptor management
        DWORD                   dwBdNum;                // Number of BD's in the list
        PPBC_DMA_DSCR   DmaBdFist;              // First BD in list related to this DMA

} PBC_DMA_CTX, *PPBC_DMA_CTX;


/*********************************************************************
 **
 * Global Variables with scope of only the module that defined GLOBAL_VARIABLES
 **
 ********************************************************************/

#ifdef _GLOBAL_VARIABLES_V3PBCDMA_H_


#endif /* _GLOBAL_VARIABLES_V3PBCDMA_H_ */

/*********************************************************************
 **
 * Global Variables to be exported from this module 
 **
 ********************************************************************/


/*********************************************************************
 **
 * Function Prototypes
 **
 ********************************************************************/
DMA_RET_STATUS
V3PBC_DmaMngInit(                       
        V3PBCHANDLE             hV3,                    /* Handler of PBC card parameters structure              */
        PPBC_DMA_CTX    pDmaCtx,                /* Pointer to DMA context                                                */
        DWORD                   dwLocalAddr,    /* Actual address of local memory                                */
        DWORD                   dwVirtualAddr,  /* Address of local memory viewing from PCI side */
        DWORD                   dwDscrOffset,   /* Offset of the first descriptor in the memory  */
        DWORD                   dwType,                 /* type of the DMA descriptor management                 */
        DWORD                   dwBdNum                 /* Number of BD's to allocate                                    */
);

DMA_RET_STATUS
V3PBC_DmaSetDscr(
        PPBC_DMA_CTX    pDmaCtx,                /* Pointer to DMA context                                               */
        DWORD                   dwPhisAddr,             /* Phisical address of allocated buffer                 */
        DWORD                   dwLocalAddr,    /* Address of buffer in local bus space                 */
        DWORD                   dwBufLen,               /* Size in bytes in given buffer                                */
        BYTE                    bControl,               /* Contans of DMA_SCR register                                  */
        DWORD                   dwFlags                 /* Flags of this buffer                                                 */
                                                                        
);

DMA_RET_STATUS
V3PBC_DmaOperate(                       
        V3PBCHANDLE             hV3,                    /* Handler of PBC card parameters                               */
        PPBC_DMA_CTX    pDmaCtx                 /* Pointer to DMA context                                               */
);


#ifdef __cplusplus
}
#endif

#endif /* _V3PBCDMA_H_ */

