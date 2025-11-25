
/*******************************************************************************
	FILE	: ev_sram.c
	CREATED	: July 17, 1990

	AUTHOR	: Mei-Mei Su
     
        History : 09/16/93 Modified to build under C++ -Neela
	
	Contained routines to handle the USER SRAM on the FORCE board.
 *******************************************************************************/

#include "stdio.h"
#include "sram.h"
#include "force_trap.h"
#include <stdarg.h>
#include "primitives.h"

static struct sram_config_struct {
	ev_tpa_config_t block;
	char table[EV_SB_MAX_CONFIG];
} sram_config;



/* 
 * ev_sram_rword
 *	read a word from the user SRAM area.
 */
int32
ev_sram_rword(int32 i_index)
{
	char data = '\x0';
	int32 word = 0;

        TR_DEBUG1(HWP_SOFTWARE, BIT_1, 0, "ev_sram_rword(index = %d)",i_index);
	i_index = i_index * sizeof(int32);
	tr_assert(i_index >= 0 && i_index < EV_SB_MAX_CONFIG);
 	if (tr_sp->hwp_to_hw == 0) {
		word = (sram_config.table[i_index++] & 0xFF);
		word |= ((sram_config.table[i_index++] & 0xFF) << 8);
		word |= ((sram_config.table[i_index++] & 0xFF) << 16);
		word |= ((sram_config.table[i_index] & 0xFF) << 24);
	}
	else
		word = 0;
        TR_DEBUG1(HWP_SOFTWARE, BIT_1, 0, "ev_sram_rword(return = 0x%08x)",word);
	return(word);
}

/* 
 * ev_sram_wword
 *	write a word to the user SRAM area.
 */
void
ev_sram_wword(int32 i_index,int32 data)
{
	char one_byte;

        TR_DEBUG2(HWP_SOFTWARE, BIT_1, 0, "ev_sram_wword(index = %d data = 0x%08x)",i_index,data);
	i_index = i_index * sizeof(int32);
	tr_assert(i_index >= 0 && i_index < EV_SB_MAX_CONFIG);
	if (tr_sp->hwp_to_hw == 0) {
		one_byte = data & 0xFF;
		sram_config.table[i_index++] = one_byte;
		one_byte = (data >> 8) & 0xFF;
		sram_config.table[i_index++] = one_byte;
		one_byte = (data >> 16) & 0xFF;
		sram_config.table[i_index++] = one_byte;
		one_byte = (data >> 24) & 0xFF;
		sram_config.table[i_index] = one_byte;
	}
	else {
		one_byte = data & 0xFF;
		ev_boot_routine(SRAM_WRITE, &i_index, &one_byte);

		i_index++;
		one_byte = (data >> 8) & 0xFF;
		ev_boot_routine(SRAM_WRITE, &i_index, &one_byte);

		i_index++;
		one_byte = (data >> 16) & 0xFF;
		ev_boot_routine(SRAM_WRITE, &i_index, &one_byte);
		i_index++;
		one_byte = (data >> 24) & 0xFF;
		ev_boot_routine(SRAM_WRITE, &i_index, &one_byte);
	}
}
