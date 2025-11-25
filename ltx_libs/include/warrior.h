/*  header for Sky Warrior Array Processor
 *
 *  Revision History:
 *
 *  13-Dec-93 RJN   Changed accumulators to 800000 bytes. BOLT_CONFIG_START
 *                      needed to be changed as a result
 *  8-Dec-93 RJN    Changed accumulators to 786432 bytes. Bolt_config_start 
 *                      changed as a result. Also SKYWAR structure was changed
 *                      from 4mbytes of scratch space to 100k bytes
 *  7-Dec-93 RJN    Changed constants associated with size and location of
 *                  War III software due to revisions of SKY software
 *  11-Mar-93 tga    Added stuff for VP80 (Warrior III).
 *  12-03-91  WENDY  ANSI task force, added protection of WARRIOR_H
 *
 *   4-May-85 MSM
 *  10-Feb-86 DB    changed stsreg from WORD to COUNT for queue depth check
 *  26-Feb-86 DB    made SKY_CBK match Sky's "Template" structure
 *  18-Apr-86 DB    remove stuff that's in warequ.h 
 *
 *  
 */
#ifndef WARRIOR_H 
#define WARRIOR_H 

#include "include/ltx_std.h"

#ifdef _LTX_CXX
extern "C" 
    {
#endif

#define ONE_MEG          0x00100000
#define TWO_MEG          0x00200000
#define THREE_MEG        0x00300000
#define FOUR_MEG         0x00400000
#define VP80_MEM_SIZE	 0x00800000               
#define MEM_PAGE_SIZE    0x1000
#define HALF_PAGE        0x800
#define VMEBADD_REG_DATA 0x00000010

#define I960_EPROM_SIZE	 0x6000
#define I960_TAB_SIZE	 0x3000
#define I960_CODE_START	 (I960_EPROM_SIZE + 0x1000 + I960_TAB_SIZE)
#define I960_MON_ENTRY	 0x0000A0C0 /* from SPmonitor.exe aout header */
#define I960_MON_SIZE	 0xb000
#define I960_PART_TWO_START 0x100000
#define I960_MON2_START	 0x1000A000
#define I960_MON2_ENTRY	 0x1000A0C0
#define I960_START_OFFSET	(I960_EPROM_SIZE + 0x1000 + 0xff0)
#define I960_MEMMARK_OFFSET	(I960_EPROM_SIZE + 0x2000)
#define I960_BX_OP       0x84003000

#define I860_KERNEL_START	0xfffef000
#define I860_APP_START      0x0001f000
#define BOLT_CONFIG_START   0x0034b000

#define VP80_BOARD_RESET	0x00000001
#define I960_RESET	0x00000002
#define MAP_PROM    0x00000004
#define VP80_GO	    0x00000002
#define VP80_INTERRUPTS	0x00000004 /* host wants vme-int if set */
#define VP80_TO_GO		0x00000008 /* host to wait for i960 */
#define VP80_VME_MEM_BASE ((vp80_regs->vmebadd & 0x000000FF)<< 24)
#define VP80_CONFIG	(VP80_VME_MEM_BASE + 0x7FFC) /* reserved mem loc for SP config */
#define VP80_DIAG	(VP80_VME_MEM_BASE + 0x7FF8) /* reserved mem loc for Bolt test # */
#define VP80_IO_BASE_ADDR	0xFC0000 /* SkyBolt jumper setting*/

#define VME_SLAVE_ENA	    0x0001	/* enable VME slave mode */
#define VSB_SLAVE_ENA	    0x0001	/* enable VSB slave mode */
#define VME_CLR_TIMEOUT	    0x0008  /* clear VME timeout interrupt */
#define VME_BUS_REQ_L0		0x0000	/* set VME bus request level = 0 */
#define VME_BUS_REQ_L1		0x0001	/* set VME bus request level = 1 */
#define VME_BUS_REQ_L2		0x0002	/* set VME bus request level = 2 */
#define VME_BUS_REQ_L3		0x0003	/* set VME bus request level = 3 */
#define VME_INT_REQ_L1		0x0004	/* set VME int request level = 1 */
#define VME_INT_REQ_L2		0x0008	/* set VME int request level = 2 */
#define VME_INT_REQ_L3		0x000c	/* set VME int request level = 3 */
#define VME_INT_REQ_L4		0x0010	/* set VME int request level = 4 */
#define VME_INT_REQ_L5		0x0014	/* set VME int request level = 5 */
#define VME_INT_REQ_L6		0x0018	/* set VME int request level = 6 */
#define VME_INT_REQ_L7		0x001c	/* set VME int request level = 7 */
#define VME_ADDR_BIT31		0x0020	/* set i960 for high 2 Giga of VME */
#define VME_IO_BIT16 		0x0040	/* set A16 VME access */
#define VME_IO_BIT24 		0x0080	/* set A24 VME access */
#define ECACHE_DISABLE	    0x0004	/* disable external cache - SPCSR register */

#define IOMASK1	 0x00000001
#define IOMASK4  0x0000000F
#define IOMASK8  0x000000FF
#define IOMASK16 0x0000FFFF
/* could not find definition for ERROR type anywhere, so I added this typedef */
typedef WORD ERROR_T;
#define IOR_MBOX1(badr, num) (num) = (badr)->mbox & IOMASK16
#define IOW_MBOX1(badr, num) (badr)->mbox = (num)
#define IOR_COMCNT(badr, cnt) (cnt) = (badr)->comcnt & IOMASK8
#define IOW_COMCNT(badr, cnt) (badr)->comcnt = (cnt)
#define IOW_COMINC(badr) (badr)->cominc = 1

typedef struct
    {
    LWORD hcsr;     /* Host Control/Status Register */
    LWORD VOLATILE spcsr;    /* i960 Control/Status Register */
    LWORD timer;    /* Timer Counter */
    LWORD trdclr;   /* Timer Read and Clear */
    LWORD VOLATILE comcnt;   /* Command Counter */
    LWORD cominc;   /* Command Counter Increment */
    LWORD comdec;   /* Command Counter Decrement */
    LWORD VOLATILE mbtco;    /* Master Block Transfer Count 0 */
    LWORD dummy1;   /* offset 20 */
    LWORD VOLATILE mbox;     /* Mail Box */
    LWORD dummy2;   /* offset 28 */
    LWORD dummy3;   /* offset 2C */
    LWORD dummy4;   /* offset 30 */
    LWORD radd0;    /* RAM Address Register Port 0 */
    LWORD dummy5;   /* offset 38 */
    LWORD apcfg;    /* AP Configuration Register */
    LWORD dummy6;   /* offset 40 */
    LWORD vmebadd;  /* VME Base Address Register */
    LWORD vmevec;   /* VME Interrupt Vector */
    LWORD vmecntl1; /* VME Control Register */
    LWORD vmesp;    /* VME Interrupt & Address Space */
    LWORD vmeread;  /* VME Read Data Register */
    LWORD vmecntl2; /* VME Control Register */
    LWORD dummy7;   /* offset 5C */
    LWORD dummy8;   /* offset 60 */
    LWORD vsbbadd;  /* VSB Base Address Register */
    LWORD vsbvec;   /* VSB Interrupt Vector */
    LWORD vsbcntl1; /* VSB Control Register */
    LWORD dummy9;   /* offset 70 */
    LWORD vsbread;  /* VSB Read Data Register */
    LWORD vsbcntl2; /* VSB Control Register */
    } VP80_IOREGS;

typedef struct
    {
    char scratch[100000]; /* on-board vector space */
    char scal[8];    /* space to store scalar 1 on board */
    char scal2[8];   /* space to store scalar 2 on board */
    VOID *buffer[5]; /* for off-board addressing (see vabset) */
    char  accptr[1]; /* accumulator reference pointer */
    } SKYWAR;

typedef struct
    {
   /*
    * Trap Vector
    */
    LWORD kernel_startup[5];
   /*
    * Most Basic Size Info
    */
    LWORD mem_start;         /* start addr of mem (i860 view) */
    LWORD mem_size;          /* total memory on board */
    LWORD eprom_size;        /* size of 960 eprom */
   /*
    * Interrupt addresses (960)
    */
    LWORD int960;            /* read of int960 interrupts 960 */
    LWORD clrint960;         /* read of clrint960 clrs 960 int */
    FLOAT time_scale;        /* time scaling factor */
   /*
    * Basic Load info
    */
	LWORD load_flag;		 /* was last load completed ? */
	LWORD run_flags;		 /* set appl environment */
    LWORD init_stackp;       /* stack pointer after load */
	LWORD appl_load_start;	 /* start of user space */
	LWORD comm_area;		 /* virtual address of comm area */
   /*
    * Free Page info
    */
    LWORD free_page_list;    /* start of free pages */
    LWORD free_page_cnt;     /* free page count */
   /*
    * Monitor info
    */
    LWORD mon_ino;           /* inode number of loaded monitor */
    LWORD mon_mtime;         /* monitor mod time */
	LWORD mon_start;		 /* monitor start address */
	LWORD mon_entry;		 /* monitor entry point */
	LWORD mon_size;		     /* monitor size */
   /*
    * Kernel info
    */
    LWORD ker_ino;           /* inode number of loaded kernel */
    LWORD ker_mtime;         /* kernel mod time */
	LWORD ker_start;		 /* kernel start address */
	LWORD ker_entry;		 /* kernel entry point */
	LWORD ker_size;		     /* kernel size */
   /*
    * Info for partial loads
    */
    LWORD base_pages;        /* # of phys pages for ker/mon/misc */
    LWORD base_p_low;        /* lowest  available phys page */
    LWORD base_p_high; 	     /* highest available phys page */
    LWORD base_v_high;       /* highest available virt page */
   /*
    * Info about this bolt (some of the curbolt information)
    */
    LCOUNT prom_id;          /* prom id number */
    LCOUNT type;             /* Type (6U/9U) of board */
    LCOUNT procs;            /* Number of i860 on board */
    LCOUNT speed;            /* Speed of procs (33/40MHz) */
    LCOUNT sram_dram;        /* Type of procs (SRAM/DRAM) */
    LCOUNT has_ecache;       /* If the board has an external cache */
	LCOUNT int_support;	     /* If board supports interrupts */
	LCOUNT has_960_sram;     /* If 960 has private SRAM */
	LCOUNT has_cache_freeze; /* If board has cache-freeze support */
	LCOUNT has_holdholda;    /* If has HOLD/HOLDA fix for parity */
	LCOUNT has_vsb_slave;    /* Has support for VSB slave */
	LCOUNT has_vme_master;   /* Has support for VME master */
	LCOUNT has_vsb_master;   /* Has support for VSB master */
	LCOUNT has_vme_block;    /* Has support for VME block moves */
	LCOUNT has_vsb_block;    /* Has support for VSB block moves */
	LCOUNT has_parity;       /* Has support for parity */
	LCOUNT has_mp_support;	 /* If has support for MP */
   /*
    * Warrior information
    */
	LWORD p_war_area;        /* i860 phys addr of WarIII config */
	LWORD v_war_area;        /* i860 virt addr of WarIII config */
   /*
    * i860 comes here when "program" exits
    */
	LWORD brself[10];
    } KERNEL_INFO;


typedef struct
    {  /* in 2nd half of comm_area */
   /*
    * User info
    */
	unsigned int uid;
    unsigned int pid;           /* id of running task */
	unsigned int run_flags;		/* run flags for i860 */
   /*
    * Application info
    */
    unsigned int app_ino;       /* inode number of loaded appl */
    unsigned int app_mtime;     /* appl mod time */
	unsigned int app_start;		/* appl start address */
	unsigned int app_entry;		/* appl entry point */
	unsigned int app_size;		/* appl size */
    unsigned int app_bss_start;	/* used by crt0 to zero bss */
	unsigned int app_bss_size;	/* likewise ... */
   /*
    * Command-line / Environment info
    */
    unsigned int argc;              /* argc of application */
    unsigned int argv;              /* argv of application */
    unsigned int arge;              /* pointer to environment */
   /*
    * Comm Area / RD/WR Buff info
    */
    unsigned int comm_area;        /* virtual addr of comm area */
    unsigned int  comm_area_size;   /* size of comm area in bytes */
    unsigned int rdwr_buf;         /* virtual addr of read write buffer */
    unsigned int  rdwr_buf_size;    /* read write buffer size */
   /*
    * Stack and Heap and Page Table info
    */
	unsigned int p_dirbase;	 /* phys addr of dirbase (i860 style) */
	unsigned int v_dirbase;	 /* virt addr of dirbase (i860 style) */
    unsigned int page_tab_end;  /* boundary for page tabs */
    unsigned int page_tab_full; /* page tabs can be allocated here */
    unsigned int stackp;        /* current stack pointer */
    unsigned int stack_low;     /* Lowest stack pointer value */
    unsigned int  heap_max;      /* Highest heap pointer value */
    unsigned int  data_low;      /* Lowest available data address */

   /*
    * Misc User info
    */
	unsigned int v_userarea;	/* virt addr of user area (i860 style)*/
	unsigned int p_userarea;	/* phys addr of user area (i860 style)*/
	unsigned int  p_usersize;	/* isze of user area */
	signed int          time_usec;    /* gettimeofday stuff */
    signed int          time_sec;
    signed int          time_min;
    signed int          time_dst;
    } USER_INFO;


/*  The warrior registers
 */
#define SKY_WAR struct skywar_reg
SKY_WAR {
    LWORD   comreg;     /* the command register, write only   */
    COUNT   stsreg;     /* status register, read only         */
    WORD    ctlreg;     /* control register, write only       */
    WORD    vecreg;     /* interrupt register,read/write      */
    WORD    pad1;       /* unused                             */
    LWORD   dmareg;     /* DMA address, read only             */
    WORD    prgadr;     /* program memory address, write only */
    WORD    pad2;       /* unused                             */
    LWORD   prgmem;     /* program memory, read/write         */
    WORD    datadr;     /* data memory address, write only    */
    WORD    pad3;       /* unused                             */
    LWORD   datmem;     /* data memory, read/write            */
    };

#define SKY_MICROCODE struct sky_microcode
SKY_MICROCODE {
    WORD addr;
    LWORD data;
    };

#define SKY_TPH struct sky_template_header
SKY_TPH {
        LWORD   thead;
        LWORD   tsize;
        LWORD   ttotl;
        LWORD   tshf1;
        LWORD   tshf2;
        LWORD   tshf3;
        };

#define SKY_CBK struct sky_command_block
SKY_CBK {
        LWORD   topcnt;
        LWORD   tadr1;
        LWORD   tinc1;
        LWORD   tadr2;
        LWORD   tinc2;
        LWORD   tadr3;
        LWORD   tinc3;
        };

#define SKY_TPT struct sky_template
SKY_TPT {
        SKY_TPH tplh;
        SKY_CBK cmdb;
        };

#define SKY_TCH struct sky_template_chain
SKY_TCH {
        SKY_CBK cmd2;
        SKY_TCH *next;
        };

#ifdef _LTX_CXX
    }
#endif

#endif /* WARRIOR_H */

