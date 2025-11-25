#if !defined(FORCE_TRAP_H)
#define FORCE_TRAP_H

#if defined(PHASE_TPA)

enum boot_test {
	test1,
	test2
};

enum boot_routine_order  {
	READ_CLOCK,	/* read the system clock */
	CLK1_SET,	/* set/start a count down timer */
	CLK1_STOP,	/* stop the count down timer */
	CLK1_READ,	/* read the current state of the count down timer */
	SRAM_READ,	/* read a location in the SRAM(NVRAM) */
	SRAM_WRITE,	/* write a location in the SRAM(NVRAM) It is checksum protected */
	TPA_CONFIG,	/* return a data structure with information about the TPA CPU */
	CACHE_ENABLE,
	CACHE_DISABLE,
	VSB_PEEK,	/* be careful with this command */
	SET_PAT,	/* not used on the 68K board */
	CKSUM_BLK,	/* checksum a block of memory */
	READ_CHAR,	/* read a character from the console of the TPA CPU */
	WRITE_CHAR,	/* write a character to the console of the TPA CPU */
	VME_INTER,	/* generate a VME interrupt arg is a char * with arg[0] = level and arg[1] = vector */
        CLKD_READ      /* 64 bit clock */
};

int boot_routine(signed int call_number, void *arg, void *ret);


#if defined(__cplusplus)
extern int (*ev_boot_routine)(...);
#else
extern int (*ev_boot_routine)();
#endif


typedef struct {
	signed int slot;			/* the slot number of the TPA CPU TPA#0 or TPA#1 */
	float bootprom_revision;	/* the BootProm revision level like 8.7 */
	char Message[0x30];		/* ASCII message from the Bootprom */
	char Filler[0x28];		/* filler for future expansion. structure  occupies 0x60 bytes */
} ev_tpacpu_config;

#endif /* PHASE_TPA */
#endif

