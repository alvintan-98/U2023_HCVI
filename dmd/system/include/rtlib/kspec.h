#ifndef _KSPEC_H
#define _KSPEC_H

/*
 *   Basic Information about the Kalos Test System
 */

#ifdef __cplusplus
extern "C" {
#endif

/*
 * System specifications
 */
#ifdef MATURITY_128
#define N_MODULES	 	  128	/* Maximum number of kalos modules        */
#else //MATURITY_128
#define N_MODULES	 	   32	/* Maximum number of kalos modules        */
#endif //MATURITY_128
#define N_SLOT_BPL          9   /* Number of slots per backplane          */
#define N_SLICE_BPL        18   /* Number of slices per backplane         */
#define N_BPL               4   /* Maximum number of backplanes           */
#define N_CHNL             3072 /* Number of normal channels per system   */
#define N_UTCHNL           128  /* Number of utility channels per system  */
#define N_ELCHNL	   36   /* Number of error logic channels         */
#define N_OMNI		   2    /* Number of omni asics per board         */
#define N_EMU              2    /* Number of EMU boards per board         */
#define N_VPINS          8192   /* Number of virtual pins                 */
#define START_USER_VPRAM  800   /* Start offset for user programmable broadcast pin groups */
#define END_USER_VPRAM   8000   /* End offset for user programmable broadcast pin groups */
#define N_O_IO_PINS        36   /* Output pins & IO pins */
#ifdef MATURITY_128
#define SYS_MON_SLOT      128   /* Slot number for the system monitor     */
#else //MATURITY_128
#define SYS_MON_SLOT       32   /* Slot number for the system monitor     */
#endif //MATURITY_128

/*
 * TG specifications
 */
#define N_TIMING_EDGES      4    /* Maximum number of timing edges     */
#define S_CVRNRAM         128    /* Size of TG CVRN Ram                */
#define S_FMTLOGIC         64    /* Size of Format Logic Ram           */
#define S_PERIOD          256    /* Size of Period Ram                 */
#define S_FSRAM           256    /* Size of Period Ram                 */
#define S_TSRAM           256    /* Size of Period Ram                 */
#define S_TGCALRAM        128    /* Size of TG Cal Ram                 */
#define S_TGHRAM           64    /* Size of Tg History ram             */
#define S_ESETMAP         256    /* Size of ESET MAP Ram               */
#define S_ESETRAM          64    /* Size of ESET Ram                   */
#define KMIN_PER        10e-9    /* Minimum allowed period             */
#define KMAX_PER       327.6e-6  /* Maximum allowed period             */

/*
 * PG specifications
 */
#define N_OMNI_CHNL      48   /* Number of channels on one omni asic    */
#define N_OMNI_UTCHNL     2   /* Number of utility channels per omni    */
#define S_PGURAM       2048   /* size of pg microram                    */
#define S_PGHRAM         64   /* size of pg history ram                 */
#define S_PGCRAM       1024   /* size of pg communication ram           */
#define S_PGSTACK        16   /* size of pg stack                       */
#define N_PGCNTGROUPS     6   /* number of counter groups               */
#define N_PGLOOPCNTRS     4   /* number of loop counters                */
#define N_DGEN            2   /* number of data generators              */
#define S_DGWIDTH        36   /* width of data generator (in bits)      */
#define S_DGRAM          64   /* size of data generator ram             */
#define S_SCRAM        1024   /* size of scramble ram                   */
#define S_TOPO          256   /* size of topo ram                       */
#define S_SSELRAM        64   /* size of source select ram              */

/*
 * ONYX specifications
 */
#define S_SCANFRAM     1024   /* size of RA scan fail log ram       */
#define N_SCANIO         36   /* number of IOs for RA scan          */

/*
 * Diamond DPIN96 board specifications
 */
#define N_BOARD_CHNL              96  /* Number of normal channels */
#define N_BOARD_UTCHNL            4   /* Number of utility channels */

/* 
 * Maximum number of DPIN96 boards in a Diamond system. 
 */
#define N_DPIN96_BOARDS         32

/*
 * Analog specifications
 */
#define KMAX_VIH      +7.5    /* maximum VIH                        */
#define KMIN_VIH      -1.0    /* minimum VIH                        */
#define KMAX_VIL      +7.5    /* maximum VIL                        */
#define KMIN_VIL      -1.0    /* minimum VIL                        */
#define KMAX_VOH      +7.5    /* maximum VOH                        */
#define KMIN_VOH      -1.0    /* minimum VOH                        */
#define KMAX_VOL      +7.5    /* maximum VOL                        */
#define KMIN_VOL      -1.0    /* minimum VOL                        */
#define KMAX_IOH     20e-3    /* maximum IOH                        */
#define KMIN_IOH      1e-6    /* minimum IOH                        */
#define KMAX_IOL     20e-3    /* maximum IOL                        */
#define KMIN_IOL      1e-6    /* minimum IOL                        */
#define KMAX_VTH      +6.0    /* maximum VT                         */
#define KMIN_VTH      -1.0    /* minumum VT                         */
#define KMAX_VHH     +13.5    /* maximum VIHH                       */
#define KMIN_VHH       0.0    /* minimum VIHH                       */
#define KDIF_VIH_VIL  +0.5    /* minimum delta between VIH and VIL  */
#define KMIN_PMU_V     -1.0   /* minimum force voltage on SPMU      */
#define KMIN_PMU_DPS   -5.0   /* minimum SPMU forcev through DPS    */
#define KMAX_PMU_V     13.5   /* maximum force voltage on SPMU      */
#define KMAX_PMU_DPS   15.0   /* maximum SPMU forcev through DPS    */
#define KMAX_PPMU_MIH_V 7.0   /* maximum PPMU forcev MIH mode       */
#define KMAX_PPMU_MIL_V 6.5   /* maximum PPMU forcev MIL mode       */
#define KMAX_PMU_I     25e-3  /* maximum current on SPMU            */
#define KMAX_VCC      7.5     /* maximum VCC                        */
#define KMIN_VCC      -1.0    /* minimum VCC                        */
#define KMAX_VPP      15.0    /* maximum VPP                        */
#define KMIN_VPP      -5.0    /* minimum VPP                        */
#define KMIN_VPP_02  -12.0    /* minimum VPP for Rev-02             */
#define KMAX_VCC_I    500e-3  /* max VCC current                    */
#define KMAX_VPP_I     50e-3  /* max VPP current                    */
#define N_PE_ASICS      12    /* Number of  PE asics                */
#define N_LVL_ASICS      7    /* Number of Level asics              */		
#define N_LVL_SETS       8    /* Number of Level Sets (per pin)     */
#define N_SW_SETS        8    /* Number of Switch Sets (per pin)    */
#define N_PEPSCHNL       8    /* Number of psuedo channels          */
#define N_EXCHNL		 5	  /* Number of extra channels per slice, including utility and channels for DPS */ 	
#define N_DPS			 4	  /* Number of DPS supplies				*/
#define S_LEVELS	   448    /* Number of Levels (pin + system)    */
#define S_ADCRAM      8192    /* Size of ADC Value Ram              */
#define S_SSETPRAM     256    /* Size of SSET Palette Ram           */
							  /* used in one lset map               */
#define S_SSETSLOT		16	  /* Size of 1 slot (addr) in sset map  */
							  /* ram (in UINT16)		            */
#define S_SSETUSED      10	  /* Number of registers actually       */
							  /* used in one sset map               */
#define S_ANCVPSLOT		 4	  /* Size of 1 slot (addr) in analog    */


/*
 * Device-Under-Test Characteristics
 */
#define KALOS_PINS N_CHNL	  /* max number Kalos pins              */
#define MAX_DUTS 4			  /* max number of DUTs per module      */
#define MAX_SITES 128		  /* max number of sites in a system    */
#define MAX_MODULE_SITES 4	  /* max sites per module               */
#define MAX_WAFERS 50		  /* max wafers in lot                  */

/*
 * Idrom characteristics
 */
#define S_KALOS_EEPROM    256 /* Maximum # bytes in X24C02 eeprom   */
#define S_I960_EEPROM    1024 /*Maximum # byes in X24C08 eeprom     */

/*
 * Shadow Simulation characteristics
 */
#define S_SIM_EMU_SRAM 16384  /* EMU SRAM size (x288bit) */
#define S_SIM_EMU_DRAM 32768  /* EMU DRAM size (x288bit) */

/*
 * Aliases and derived values
 */
#define MAX_CHANNELS N_CHNL
#define MAX_DPINS N_CHNL+20
#define MAX_MODULES N_MODULES
#define N_USER_VPRAM    END_USER_VPRAM-START_USER_VPRAM+1
#define S_VPRAM N_VPINS
#define S_URAM S_PGURAM
#define S_SRAM 0x800  /* In Diamond, SRAM is 2K deep in terms of 256-bit wide. */
#define S_DRAM 0x800000  /* In Diamond, DRAM is 8M deep in terms of 256-bit wide. */

/*
 * Declarations for run-time variables in the Diamond system.
 */
extern int n_chnl;            /* number of normal channels per system */
extern int n_utchnl;          /* number of utility channels per system */
extern int n_omni;            /* number of omni chips per board/DSIM */
extern int n_emu;             /* number of MCFPGA per board/DSIM */
extern int n_pschnl;          /* same as n_utchnl                      */
extern int n_elchnl;          /* number of error logic channels        */
extern int n_boards;          /* always 1 (for K1 compatibility)       */

/* Number of normal channels enabled at run-time per DPIN96 board.
 * For DSIM, n_board_chnl ranges from 1 to 96 since DSIM can simulate
 * only one DPIN96 board as of 7/16/2004.
 * For real hardware, n_board_chnl is always 96. */
extern int n_board_chnl;  
/* Number of utility channels enabled at run-time per DPIN96 board.
 * For DSIM, n_board_utchnl can be either 2 or 4 since DSIM can simulate
 * only one DPIN96 board as of 7/16/2004.
 * For real hardware, n_board_utchnl is always 4. */
extern int n_board_utchnl;

/*
 * For Range Checking
 */
#define OMNI_MAX (n_omni - 1)
#define MCFPGA_MAX  (MCFPGA0 + n_emu - 1)

/*
 * OBSOLETE - still referenced in old code - do not use in new code
 */
#define N_BOARDS 1   /* For K2 this should be 1 */
#define S_PERIODPLT        64    /* Size of Period Palette Ram         */
#define S_TGURAM         1024    /* Size of TG micro-Ram               */
#define S_FSETRAM          64    /* Size of FSET Ram                   */
#define S_FSETPRAM        256    /* Size of FSET Palette Ram           */
#define S_TSETRAM          32    /* Size of TSET Ram                   */
#define S_TSETPRAM        256    /* Size of TSET Palette Ram           */
#define TSET_PLT_MAX_ADDR (S_TSETPRAM-1)
#define	FSET_PLT_MAX_ADDR (S_FSETPRAM-1)
#define FSET_ECE_OFFSET	(S_FSETRAM>>1)
#define N_PSCHNL N_UTCHNL
#define N_BDTG_ASICS  N_TG_ASICS
#define N_BDCHNL N_OMNI_CHNL
#define N_BDPSCHNL  N_OMNI_UTCHNL
#define N_BDTTLCHNL N_BDCHNL+N_BDPSCHNL
#define KMIN_EDGE_EX    16e-9    /* minimum placement of t3/t4 edge    */
#define N_TG_ASICS        9
#define N_PGASICS		  3   /* number of PG asics                     */
#define N_SW_ASICS       6    /* Number of SW asics                 */
#define S_LSETPRAM     256    /* Size of LSET palette Ram           */
#define S_LSETSLOT		16	  /* Size of 1 slot (addr) in lset map  */
							  /* ram (in UINT16)		            */
#define S_LSETUSED      12	  /* Number of registers actually       */

#ifdef __cplusplus
}
#endif

#endif
