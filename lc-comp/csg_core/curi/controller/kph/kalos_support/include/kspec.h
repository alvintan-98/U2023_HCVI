#ifndef _KSPEC_H
#define _KSPEC_H

/*
 *   Basic Information about the Kalos Test System
 */

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Overall specifications for ONE kalos board
 */
#define N_BDCHNL           48   /* Number of normal channels              */
#define N_BDPSCHNL          6   /* Number of psuedo channels              */
#define N_BDTTLCHNL        N_BDCHNL+N_BDPSCHNL  /* Number of normal channels + Number of psuedo channels */
#define N_BDELCHNL		   18   /* Number of error logic channels         */
#define N_BDTG_ASICS        9   /* Number of TG asics                     */
#define N_BDTG_ASICSNORM    8   /* Number of normal TG asics              */
#define N_BDTG_ASICSPSUEDO  1   /* Number of Psuedo TG asics              */
#define N_VPINS           128   /* Number of virtual pins                 */
#define S_VPRAM      N_VPINS    /* Size of Virtual Pin Ram                */

/*
 * System specifications
 */
#define N_MODULES	 	   32	/* Maximum number of kalos modules        */
#define SYS_MON_SLOT       32   /* Slot number for the system monitor     */

/*
 * Kalos 48 specifications
 */
#ifdef KALOS48
#define N_BOARDS          1   /* Number of boards I960 controls         */
#define N_CHNL           48   /* Number of channels                     */
#define N_PSCHNL          6   /* Number of psuedo channels              */
#define N_ELCHNL		 18   /* Number of error logic channels         */
#define N_TG_ASICS        9   /* Number of TG asics                 */
#define N_TG_ASICSNORM    8   /* Number of TG asics for normal channels */
#define N_TG_ASICSPSUEDO  1   /* Number of TG asics for psuedo channels */
#define START_USER_VPRAM 54   /* Start offset for user programmable broadcast pin groups */
#define END_USER_VPRAM   86   /* End offset for user programmable broadcast pin groups */
#define N_O_IO_PINS      18   /* Output pins & IO pins */
#endif

/*
 * Kalos 96 specifications
 */
#ifdef KALOS96
#define N_BOARDS          2   /* Number of boards I960 controls         */
#define N_CHNL           96   /* Number of channels                     */
#define N_PSCHNL          6   /* Number of psuedo channels              */
#define N_ELCHNL		 36   /* Number of error logic channels         */
#define N_TG_ASICS       18   /* Number of TG asics                     */
#define N_TG_ASICSNORM   16   /* Number of TG asics for normal channels */
#define N_TG_ASICSPSUEDO  2   /* Number of TG asics for psuedo channels */
#define START_USER_VPRAM 102  /* Start offset for user programmable broadcast pin groups */
#define END_USER_VPRAM   119  /* End offset for user programmable broadcast pin groups */
#define N_O_IO_PINS      36   /* Output pins & IO pins */
#endif

/*
 * TG specifications
 */
#define N_TGCHNL		    6    /* Number of channels per TG asic     */
#define N_TIMING_EDGES      4    /* Maximum number of timing edges     */
#define S_CVRNRAM         128    /* Size of TG CVRN Ram                */
#define S_FMTLOGIC         16    /* Size of Format Logic Ram           */
#define S_FSETPRAM         64    /* Size of FSET Palette Ram           */
#define S_FSETRAM          16    /* Size of FSET Ram                   */
#define S_PERIOD           32    /* Size of Period Ram                 */
#define S_PERIODPLT        64    /* Size of Period Palette Ram         */
#define S_RANKEN           64    /* Size of Rank Enable Ram            */
#define S_SCFEN            24    /* Size of SCF Enable Ram             */
#define S_TGCALRAM         32    /* Size of TG Cal Ram                 */
#define S_TGURAM         1024    /* Size of TG micro-Ram               */
#define S_TSETPRAM         64    /* Size of TSET Palette Ram           */
#define S_TSETRAM          32    /* Size of TSET Ram                   */
#define KMIN_PER        20e-9    /* Minimum allowed period             */
#define KMAX_PER        65e-6    /* Maximum allowed period             */
#define KMIN_EDGE	      0.0    /* minimum placement of t1/t2 edge    */
#define KMAX_EDGE       65E-6    /* maximum placement of t1/t2 edge    */
#define KMIN_EDGE_EX    16e-9    /* minimum placement of t3/t4 edge    */

/*
 * PG specifications
 */
#define N_PGASICS		  3   /* number of PG asics                     */
#define S_PGURAM       1024   /* size of pg microram                    */
#define S_PGSTACK        16   /* size of pg stack                       */
#define N_PGCNTGROUPS     3   /* number of counter groups               */
#define N_PGLOOPCNTRS     4   /* number of loop counters                */
#define N_DGEN            2   /* number of data generators              */
#define S_DGWIDTH        18   /* width of data generator (in bits)      */
#define S_DGCOINWIDTH	 16   /* width of coincidence detect (in bits)  */
#define S_DGRAM          64   /* size of data generator ram             */
#define S_SCRAMA        256   /* size of scramble ram A                 */
#define AW_SCRAMA		  8   /* address width of scramble ram A        */
#define S_SCRAMB        256   /* size of scramble ram B                 */
#define AW_SCRAMB		  8   /* address width of scramble ram B        */
#define S_SCRAMC       1024   /* size of scramble ram C                 */
#define AW_SCRAMC		 10   /* address width of scramble ram C        */
#define S_TOPO          256   /* size of topo ram                       */
#define AW_TOPO			  8   /* address width of topo ram              */
#define S_SSELMAP        64   /* size of source select palette ram      */
#define S_SSELRAM        16   /* size of source select ram              */
#define N_SSELPORTS		  2   /* number or source select port (bits/ch) */
#define N_SSELRAMS		  2   /* number of source select rams           */
#define S_LVMFIFO        64   /* size of lvm fifo                       */
#define AW_SCRAMTOPO AW_SCRAMC   /* address width of largest scramble   */
                                 /* or topo ram. Used to size           */
								 /* arrays so they don't overflow       */
								 /* Should be one of the AW_xxxx macros */
#define S_PGSRAM    0x80000   /* size of PG sram (base address range)   */
#define S_FPFIFO		 16	  /* size of fail processor fifo            */
#define N_FPRCES   N_ELCHNL   /* number of PG fail processor resources  */
#define N_BDFPRCES N_BDELCHNL /* N_FPRCES for one kalos board           */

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
#define N_SW_ASICS       6    /* Number of SW asics                 */
#define N_LVL_ASICS      7    /* Number of Level asics              */		
#define N_LVL_SETS       8    /* Number of Level Sets (per pin)     */
#define N_SW_SETS        8    /* Number of Switch Sets (per pin)    */
#define N_PEPSCHNL       8    /* Number of psuedo channels          */
#define N_DPS			 4	  /* Number of DPS supplies				*/
#define S_LEVELS	   448    /* Number of Levels (pin + system)    */
#define S_ADCRAM       256    /* Size of ADC Value Ram              */
#define S_LSETPRAM     256    /* Size of LSET palette Ram           */
#define S_SSETPRAM     256    /* Size of SSET Palette Ram           */
#define S_LSETSLOT		16	  /* Size of 1 slot (addr) in lset map  */
							  /* ram (in UINT16)		            */
#define S_LSETUSED      12	  /* Number of registers actually       */
							  /* used in one lset map               */
#define S_SSETSLOT		16	  /* Size of 1 slot (addr) in sset map  */
							  /* ram (in UINT16)		            */
#define S_SSETUSED      12	  /* Number of registers actually       */
							  /* used in one sset map               */
#define S_ANCVPSLOT		 4	  /* Size of 1 slot (addr) in analog    */


/*
 * Device-Under-Test Characteristics
 */
#define KALOS_PINS 768		  /* max number Kalos pins              */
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
 * Aliases and derived values
 */
#define MAX_CHANNELS N_CHNL
#define MAX_DPINS N_CHNL+20
#define MAX_MODULES N_MODULES
#define FORMAT_SIZE S_FSETRAM
#define TSET_ENTRIES S_TSETRAM
#define TSET_VAL_MAX_ADDR (S_TSETRAM-1)
#define	FSET_VAL_MAX_ADDR (S_FSETRAM-1)
#define TSET_PLT_MAX_ADDR (S_TSETPRAM-1)
#define	FSET_PLT_MAX_ADDR (S_FSETPRAM-1)
#define TSET_ECE_OFFSET	(S_TSETRAM>>1)
#define FSET_ECE_OFFSET	(S_FSETRAM>>1)
#define N_USER_VPRAM    END_USER_VPRAM-START_USER_VPRAM+1

/*
 * Declarations for run-time bound specifications.
 * rt_spec_set_mode modifies these variables.
 */
extern int n_boards;          /* number of boards this i960 controls   */
extern int n_chnl;            /* number of normal channels             */
extern int n_pschnl;          /* number of psuedo channels             */
extern int n_elchnl;          /* number of error logic channels        */
extern int n_fprces;          /* number of PG fail processor resources */
extern int n_tg_asics;        /* number of tg asics (total)            */
extern int n_tg_asicsnorm;    /* number of normal tg asics             */
extern int n_tg_asicspsuedo;  /* number of psuedo tg asics             */

#ifdef __cplusplus
}
#endif

#endif
