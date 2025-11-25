#ifndef SRAM_H
#define SRAM_H


/**************************************************************************
 *	TPA SRAM configuration data
 **************************************************************************/

				/* remember to change the SB_MAX_CONFIG in force_sram.h */
#define EV_SB_MAX_CONFIG   1758            /* maximum configuration memory location */

typedef struct ev_tpa_config_struct {
        char     board_type;	/* type of TPA board */
        char     prom_release;	/* the release number of the prom firmware */
        char     prom_level;	/* the level number of the prom firmware */
        char     tpa_number;	/* the slot number of the board - 1 */

        char     dual_port_size; /* size of the dual port memory in Megabytes */

        char     VME_base[2];	/* upper 16 bits of the VME base address */

        char     host_ether[6];	/* ether address of the host TC */ /* 14 */
        char     fill[2];	/* to make the structure size a mod 4 bytes */
        char     checksum;	/* checksum for the above block */
	char	 config[EV_SB_MAX_CONFIG]; /* the configuration stuff */
} ev_tpa_config_t;

#ifndef TPA_BOOT_PROM
/**************************************************************************
 *	Routines involved in reading and writing SRAM data.
 **************************************************************************/
#include <tr_typedefs.h>
void ev_sram_wbyte (int32 b_index, char data);	/* write a byte to SRAM */
int32 ev_sram_rword (int32 i_index);			/* read a word (int32) from SRAM */
void ev_sram_wword (int32 i_index, int32 data);	/* write a word (int32) from SRAM */

#endif

#endif
