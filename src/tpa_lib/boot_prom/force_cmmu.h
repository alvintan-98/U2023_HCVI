#ifndef FORCE_CMMU_H
static char *FORCE_CMMU_H_SCCS = "%Z% %G% %I% %M% Trillium";
#define FORCE_CMMU_H

#include "tpa_memory.h"

typedef struct cmmu_struct {
	unsigned long	id_reg;
	unsigned long	sys_command_reg;
	unsigned long	sys_status_reg;
	unsigned long	sys_address_reg;
	unsigned long	fill_1[0x3d];
	unsigned long	sys_control_reg;
	unsigned long	pbus_fault_stat;
	unsigned long	pbus_fault_addr;
	unsigned long	fill_2[0x3c];
	unsigned long	sup_area_ptr;
	unsigned long	usr_area_ptr;
	unsigned long	fill_3[0x7e];
	unsigned long	batc[8];
	unsigned long	fill_4[0xf8];
	unsigned long	diag_data[4];
	unsigned long	fill_5[0xc];
	unsigned long	diag_tag[4];
	unsigned long	fill_6[0xc];
	unsigned long	cssp;
} cmmu_reg;
	

typedef struct map_entry {
	unsigned long address;
	unsigned long map_address;
	unsigned long flags;
} map_entry;

#define INST_CMMU	((cmmu_reg *) (0xFFF7F000))
#define DATA_CMMU	((cmmu_reg *) (0xFFF7E000))
#define INST_PAT	((unsigned long *) (0x20000))
#define DATA_PAT	((unsigned long *) (0x30000))


#define PAT_ENTRY_CNT	((unsigned long) 0x400 )
#define PAT_TABLE_CNT	((unsigned long) 32)	/* number of entries in cache_enable_map per 4M */

#define BATC_SIZE	((unsigned long) 0x80000)
#define PAGE_SIZE	((unsigned long) 0x1000)
#define SEGM_SIZE	((unsigned long) 0x400000)

#define BAT_VALID_BIT		0x001
#define BAT_WP_BIT		0x002
#define BAT_CI_BIT		0x004
#define BAT_G_BIT		0x008
#define BAT_WT_BIT		0x010
#define BAT_S_BIT		0x020

#define V_BIT			0x001
#define WP_BIT			0x004
#define USED_BIT		0x008
#define MOD_BIT			0x010
#define CI_BIT			0x040
#define G_BIT			0x080
#define SP_BIT			0x100
#define WT_BIT			0x200


#define BATC_BITS(addr,  map, bits) (((addr) & 0xFFF80000) | \
				(((map) & 0xFFF80000) >> 13) | \
				(bits))

#define DESC_BITS(addr, bits) (((addr) & 0xFFFFF000) | (bits))

#define DPAT_BITS(page, addr, map, bits) *((unsigned long *) ((unsigned long) (page) + \
			(unsigned long) ((addr >> 10) & 0xFFC))) = (((map) & 0xFFFFF000) | (bits))

#endif
