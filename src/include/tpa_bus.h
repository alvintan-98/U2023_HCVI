#ifndef TPA_BUS_H
#define TPA_BUS_H

/*******************************************************************************
        FILE    : tpa_bus.h
        CREATED : Oct 17, 1990

        AUTHOR  : Mei-Mei Su

	contain defines for the TPA-T and TPA-L registers
*******************************************************************************/

#include <tr_typedefs.h>


/* These bits are for the TTMODE and TLAMODE */
#define TPA_A_HEAD_1     0x00000001      /* test head 1 */
#define TPA_A_HEAD_2     0x00000002      /* test head 2 */
#define TPA_AM_HEAD    	 0x00000004      /* Write Protect test heads */
#define TPA_A_DATA_PTY   0x00000010      /* Invert data parity bit */
#define TPA_AM_DATA_PTY  0x00000020      /* Write Protect Invert data parity bit */
#define TPA_A_MUX_BIT    0x00000040      /* envision mux control bit */
#define TPA_AM_MUX_BIT   0x00000080      /* Write Protect envision mux control bit */
#define TPA_A_TRIL_IM    0x00000100      /* trillium interrupt mask */
#define TPA_AM_TRIL_IM   0x00000200      /* Write Protect trillium interrupt mask */
#define TPA_A_LTX_IM     0x00000400      /* LTX interrupt mask */
#define TPA_AM_LTX_IM    0x00000800      /* Write Protect LTX interrupt mask */
#define TPA_A_DIAG       0x00001000      /* Diagnostic read back */
#define TPA_AM_DIAG      0x00002000      /* Write Protect Diagnostic read back */

#define TPA_A_EXEC	 0x00000004	 /* CBALL auto increment bit */
#define TPA_AM_EXEC	 0x00000008	 /* CBALL auto increment Write Protect */

#define TPA_DMA_IDLE     0x00000000
#define TPA_DMA_BLK_WR   0x00040000
#define TPA_DMA_SCAT_WR  0x00080000
#define TPA_DMA_DLY_WR   0x000C0000
#define TPA_DMA_BLK_RD   0x00100000
#define TPA_DMA_PS_WR    0x00140000
#define TPA_DMA_PS_RD    0x00180000
#define TPA_DMA_DC_RD    0x001C0000
#define TPA_DMA_M        0x00200000	/* write protect for DMA section */
#define TPA_OVERLAY      0x00400000	/* overlay control for TLUT */
#define TPA_M_OVERLAY    0x00800000	/* write protect for overlay */
#define TPA_PAR_ENA      0x01000000	/* parity check enable */
#define TPA_PAR_FF       0x02000000  	/* parity force fail */
#define TPA_M_PAR        0x04000000	/* write protect for parity section */
#define TPA_CLK_MODE     0x08000000	/* clock mode bit */
#define TPA_M_CLK_MODE   0x10000000	/* write protect for clock mode bit */

#define TPA_A_EDIAG      0x00000001      /* Diagnostic enVision enable */
#define TPA_AM_EDIAG     0x00000002      /* Write Protect Diagnostic enVision enable */
#define TPA_A_DRBACK     0x00000004      /* Diagnostic Read Back */
#define TPA_AM_DRBACK    0x00000008      /* Write Protect Diagnostic Read Back */

/* These bits are for the TTMODE */
#define TPA_STATUS_WORD_MASK	0x000000FF	/* mask out the extra 1's built into the hardware */
#define TPA_T_HEAD_1    0x00000001      /* test head 1 */
#define TPA_T_HEAD_2    0x00000002      /* test head 2 */
#define TPA_T_DATA_PTY  0x00000004      /* Invert data parity bit */
#define TPA_T_MUX_BIT   0x00000008      /* envision mux control bit */
#define TPA_T_TRIL_IM   0x00000010      /* trillium interrupt mask */
#define TPA_T_LTX_IM    0x00000020      /* LTX interrupt mask */
#define TPA_T_DIAG      0x00000040      /* Diagnostic read back */
#define TPA_T_EXEC	0x00000080	/* Execute bit */

/* These bits are for the TTSTAT */
#define TPA_T_TINT	0x00000001	/* Trillium bus interrupt */
#define TPA_T_LINT	0x00000002	/* LTX bus interrupt */
#define TPA_T_TBUSY	0x00000004	/* Trillium bus busy */
#define TPA_T_LBUSY	0x00000008	/* LTX bus busy */
#define TPA_T_DBUSY	0x00000010	/* delay timer busy */
#define TPA_T_DMA_BUSY	0x00000020	/* DMA normal stop */
#define TPA_T_DMA_ERR	0x00000040	/* DMA stop due to parity error */
#define TPA_T_ENV_ENA	0x00000080	/* enVision enabled */
#define TPA_T_SS_DMA	0x00000100	/* Stored State DMA in progress */
#define TPA_T_PS_DMA	0x00000200	/* Pin Scrambler DMA in progress */
#define TPA_T_DC_BUSY	0x00000400	/* Decompress Busy */
#define TPA_T_CS	0x00000800	/* clock select */
#define TPA_T_PE	0x0000F000	/* Any Parity error */
#define TPA_T_PE_B1	0x00001000	/* Parity error byte 1 */
#define TPA_T_PE_B2	0x00002000	/* Parity error byte 2 */
#define TPA_T_PE_B3	0x00004000	/* Parity error byte 3 */
#define TPA_T_PE_B4	0x00008000	/* Parity error byte 4 */


/**** prototypes for the functions dealing with these registers ****/

int vsb_peek (unsigned32 *address);
unsigned32 ev_tpa_t_board_id ();
unsigned32 ev_tpa_l_board_id ();
unsigned32 ev_tpa_t_status ();
void ev_tpa_t_set_mux (boolean state);
void ev_tpa_t_set_exec (boolean state);
void ev_tpa_t_set_head (int32 head);
void ev_tpa_t_mask_ltx_interrupt (boolean state);
void ev_tpa_t_mask_trillium_interrupt (boolean state);
void ev_tpa_t_set_diag (boolean state);
unsigned32 ev_tpa_t_read_address ();
unsigned32 ev_tpa_t_read_data ();
void ev_tpa_t_set_address (unsigned32 value);
void ev_tpa_t_set_data (unsigned32 value);
void ev_tpa_t_reset ();
void ev_tpa_l_reset ();

#endif
