
/*
 *        This source file is property of LTX Corporation
 *
 *           Copyright 1988, LTX Corporation
 *
 * file:      suntc_ebus_ck.c
 *
 * date:      02/09/12   Created (from service/bus_check.c) to support SunTC                               
 * author:    D. Ruhl
 *
 * function:  This program contains the functions to test the Fusion EBUS / TM 
 *            communication for Suntc based tester            
 *         
 *
 *  Revision History:
 *  
 */
#include    <stdio.h>
#include    <stdlib.h>
#include    <unistd.h>
#include    <sys/mman.h>
#include    <fcntl.h>
#include    <signal.h>
#include    <cstdint>


#include 	<sys/ioctl.h>





#include "include/tc_businit.h"
#include "include/busses.h" 















void set_tm_adr_ebus (uintptr_t base, unsigned int val); 
void checkout_ebus (int n);
void reset_all_tms ( void );
void reset_ebus ( void ) ;
int show_s_r (unsigned short stim, unsigned short resp);    
void reset_tm (uintptr_t base) ;
void ebus_check_suntc_main( int dataviewer );
void vme_power_ebus(void);
void glbif_config(void);
void us_delay (unsigned int );
 
#define YES 1
#define NO 0
#define	 FALSE 0
#define	 TRUE 1

int   details = YES;
   
#define PTIOC   ('P' << 8)
#define PTIOC_POWER_ON (PTIOC | 7)
#define	PVMEIOC	('p'<<8)
#define	PVME_POWERCHECK		(PVMEIOC | 0x10)

#define INT_TM_CMD  (0xC00006)          /* tm internal cmd address  */
#define INT_TM_STA  (0xC0000A)          /* tm internal sts address  */
#define INT_TM_HND  (0xC00004)          /* tm internal hs address   */

/*********/
#define CRATE_OFFSET  (0x2000)          /* crate offset  */
#define TM_OFFSET  (0x200)              /* tm offset  */

/************/
#define TM_DMA_CTR  (0x1A)              /* address counter offset  */
#define TM_RESET    (0x08)              /* reset address offset    */

#define NOT_NMI_BIT 0xFFFB              /* mask to ignore bit 2    */
#define GLBIF_IGNORE_BIT 0xFDFF         /* mask to ignore bit 9    */

uintptr_t lbif_regs[MAX_LBIF_REGS];

uintptr_t glbif_registers[MAX_LBIF_REGS] =
{
  0xc0dfc000,                    /*   LBIF_BASE          */
  0xc0dc0000,                    /*   CC_GLOBAL_BASE     */
  0xc0d80000,                    /*   MULTICAST_BASE     */
  0xc0d00000,                    /*   GLOBAL_BASE        */
  0xc0c80000,                    /*   CC_BASE            */
  0xc0c00000,                    /*   TM_BASE            */
  0xc0d00008,                    /*   CC_RESET           */
  0xc0dc0002,                    /*   TM_WAKE_UP         */
  0xc0dc000e,                    /*   CC_CLEAR_NMI       */
  0xc0de4018,                    /*   LBIF_CABLE_MASK    */
  0xc0de4024,                    /*   LBIF_GPIB_WRITE    */
  0xc0de4024,                    /*   LBIF_CL_BARB_ERR   */
  0xc0de4024,                    /*   LBIF_CL_TOUT_ERR   */
  0xc0dee042,                    /*   LBIF_SET_EBUS_CK   */
  0xc0dee046,                    /*   LBIF_CLR_EBUS_CK   */
  0xc0de4026,                    /*   LBIF_VCT_INT_POL   */
  0xc0de401a,                    /*   LBIF_VCT_INT_MSK   */
  0xc0de400c,                    /*   LBIF_EEP_ENA_CLK   */
  0xc0de402c,                    /*   LBIF_EEP_DATA      */
  0xc0dee03e,                    /*   LBIF_EBUS_CTL_CK   */
  0xc0dee03a,                    /*   LBIF_EBUS_DAT_CK   */
  0xc0de4024,                    /*   LBIF_TO_TC_HI      */
  0xc0de4024,                    /*   LBIF_TO_TC_LO      */
  0xc0de4024,                    /*   LBIF_TO_TC_CNT     */
  0xc0de402c,                    /*   LBIF_TO_TM_HI      */
  0xc0de4024,                    /*   LBIF_TO_TM_LO      */
  0xc0de4024,                    /*   LBIF_TO_TM_CNT     */
  0xc0de402c,                    /*   TC_EEPROM_READ     */
  0xc0de4024,                    /*   LBIF_DMA_WD_CNT    */
  0xc0de4024,                    /*   LBIF_STATUS        */
  0xc0de4032,                    /*   LBIF_EB_CABLE_ST   */
  0xc0dec010,                    /*   LBIF_EBIF1_U_CTL   */
  0xc0dec012,                    /*   LBIF_EBIF1_U_DAT   */
  0xc0dec014,                    /*   LBIF_EBIF1_L_CTL   */
  0xc0dec016,                    /*   LBIF_EBIF1_L_DAT   */
  0xc0de4024,                    /*   LBIF_EBIF2_U_CTL   */
  0xc0de4024,                    /*   LBIF_EBIF2_U_DAT   */
  0xc0de4024,                    /*   LBIF_EBIF2_L_CTL   */
  0xc0de4024,                    /*   LBIF_EBIF2_L_DAT   */
  0xc0de4024,                    /*   SGPIB              */
  0xc0de402c,                    /*   SGP_intR_BASE      */
  0xc0de4024,                    /*   SGP_CONTR_REG      */
  0xc0de4024,                    /*   SGP_EN_STB         */
  0xc0de4012,                    /*   GLBIF_GPIB         */
  0xc0de4014,                    /*   GLBIF_COUNTERS     */
  0xc0de4016,                    /*   GLBIF_PHIF         */
  0xc0de4018,                    /*   GLBIF_EBUS         */
  0xc0de401a,                    /*   GLBIF_LBUS         */
  0xc0de401c,                    /*   GLBIF_POWER        */
  0xc0de402a,                    /*   GLBIF_DMA          */
  0xc0de4000,                    /*   GLBIF_SA           */
  0xc0de4002                     /*   GLBIF_COOLER       */
};


int   vme_fd;    /* file handle to open the tcglbif or tclbif driver   */
char   *pVmeMap;         /* mmap pointer to mapped in VME space                     */
uintptr_t  pVmeOffset = 0;  /* offset to 'virtual' start of VME space, i.e. addr 0x0   */

unsigned short 	glbif_flag = LBIF_YES;	/*	assume LBIF		  */

unsigned int   failed_n = 0;
int    failed_t;
int    loop = 0;

int main (void)
    {
    int input;

	printf ("\nThis program checks the system EBUS and TM crates CBUS on a GLBIF based (sunTC) Fusion Tester:\n");
    printf ("The GLBIF must be INSTALLED!!\n");
    printf ("This is a diagnostic program that should only be run on an IDLE tester:(restart_tester <tname> -k)\n");
    printf ("Unpredictable (and perhaps disastrous) results will occur, otherwise:\n");
    printf ("\nEnter 0 to end, or 1 to continue: ");

    if (! scanf ("%d",&input) )
                {
                printf ("\nMissed it by that much!\n");
                printf ("Please enter numbers only!\n\n");
                exit(0);
                }
    if (input !=1 )
        exit(0);
	    
    sighold(SIGPOLL); /* Block Pollable Event  */

	vme_power_ebus();

	glbif_config();

	ebus_check_suntc_main(FALSE);
	close (vme_fd);	

	exit (0);

	}


/*-h-  VOID ebus_check_suntc_main(VOID)
*              
*/  
void ebus_check_suntc_main ( int data_input)
{
	unsigned short   *cc_nmi;
	unsigned short   cc_no;
	unsigned short   more_test;
	unsigned short   which_test;
	unsigned short   test_tm;
	unsigned short   tm_arr_ptr;
	unsigned short   *cc_test;
	char   chr;
	int    int_chr;
	int    failed;
	int    failed_u;
	unsigned short    i;
	unsigned short    j;
	unsigned short    k;
	unsigned short    old_cc_no;
	unsigned short    slot_resp;
	unsigned short    status;
	unsigned short    status_l;
	unsigned short    status_u;
	unsigned short    temp;
	unsigned short   *tm_data;
	unsigned short   tm_no;
	unsigned short   *tm_ptr;
	unsigned short   *tm_v_mode;
	unsigned short   *tm_v_select;
	unsigned short    tmp_wd;
	int     zero = 0;
	unsigned short    c;
	unsigned short    tm_count = 1;
	unsigned short    max_tms = 0;
	unsigned short    arr_count = 1;
	unsigned short    en;
	uintptr_t         C_TM_STS = 0x0;
	uintptr_t         CALC_TM_ADDR = 0x0;
	uintptr_t         CALC_SLP_ADDR = 0x0;
	int     tm_nums[1008];
	int    tm_is_entered = FALSE;


	/*  Ebus checkout */

	checkout_ebus (1);

	checkout_ebus (2);

	reset_all_tms (); 


	reset_ebus ();

	us_delay(6000);

	printf("\nLIST OF TM's FOUND IN SYSTEM\n\n");

	for ( c = 1; c <= 63; c++ )
		{
		for ( en = 0; en <= 15; en++ )
			{
			temp = 0x0;
			CALC_SLP_ADDR = lbif_regs[CC_BASE] + CRATE_OFFSET*c + TM_OFFSET*en + 0x2;	   /* address of sleep reg on crate cont */
			CALC_TM_ADDR = lbif_regs[TM_BASE] + CRATE_OFFSET*c + TM_OFFSET*en ;			   /* address of status/hs reg on tm */

			*(unsigned short *)CALC_SLP_ADDR = 0XFFFF;

			us_delay (6000);

			temp = *(unsigned short *)CALC_TM_ADDR;		/* read s/h and check for error codes */


			if ((( temp & 0xff ) == 0x89 ) || ((( temp & 0xff ) == 0xC9 )))
				{ 	
				printf("#%d\t\t\tCrate = %d Tm_en = %d\n",tm_count,c,en);
				tm_nums[arr_count] = c;
				arr_count++;
				tm_nums[arr_count] = en;
				arr_count++;
				tm_count++;
				}
	  
			}/* end enable test */
		}/* end crate test */

	if (tm_count == 1)
		{
		printf("\nNo TM's were found:\n"); 
        printf ("\tCrates may not be powered on:\n");
		printf("\tYou must reboot the tester to power on crates:\n");
		printf("\tor you can enter TM data below, and test specific TM's.\n");
		}

	/* End of EBUS check; now check out individual crates and TMs  */
	old_cc_no = 0;	/* illegal crate number for starters */

	for ( ; ; )	   /* forever */
		{
		cc_no = tm_no = 0;


		max_tms = (tm_count - 1);
		cc_no = (unsigned short) zero;
		tm_no = (unsigned short) zero;

		more_test = (unsigned short) zero;
		which_test = (unsigned short) zero;
		test_tm = (unsigned short) zero;

		printf ("\nEnter 0 to end or 1 for further testing: ");

        if (! scanf ("%d",&data_input) )
                {
                printf ("\nMissed it by that much!\n");
                printf ("Please enter numbers only!\n\n");
                exit(0);
                }

		more_test = data_input;

		if (more_test == 0)
			{
			if ( failed_n )
				printf ("\n    *** %u failures in bus checker ***\n\n", failed_n);
			else
				printf ("\n    bus checker passes\n\n");
			return;
			}

		else if (more_test == 1)
			{
			printf ("Enter 0 to run CBUS test on a TM, 1 to rerun ebus tests, or 2 to loop on ebus tests: ");

            if (! scanf ("%d",&data_input) )
                {
                printf ("\nMissed it by that much!\n");
                printf ("Please enter numbers only!\n\n");
                exit(0);
                }		
	 
            which_test = data_input;
		 
			if (which_test == 1)
				{
				checkout_ebus (1);
				checkout_ebus (2);
				continue;
				}

			if (which_test == 2)
				{  	   
				loop = 1;
				printf ("\n\n\n\t\t\tLooping ebus check .... \n");
				printf ("\n\n\t\t\tHit Ctrl-C to quit ...\n\n");

				while (loop)
					{
					checkout_ebus (1);
					checkout_ebus (2);
					}
				}

			printf ("Enter the TM number from FOUND list: (or 0 to test a TM that is not FOUND): ");
            if (! scanf ("%d",&data_input) )
                {
                printf ("\nMissed it by that much!\n");
                printf ("Please enter numbers only!\n\n");
                exit(0);
                }			
			test_tm=data_input;

			if (test_tm >= tm_count)
				{
				printf ("\n*** error - tm number not in list ****\n\n");
				continue;
				} 
			else if (test_tm == 0)
				{
				tm_is_entered = TRUE;
				printf ("Enter crate num to test: ");
                if (! scanf ("%d",&data_input) )
                    {
                    printf ("\nMissed it by that much!\n");
                    printf ("Please enter numbers only!\n\n");
                    exit(0);
                    }				 
				cc_no=data_input;   

				if (cc_no >= 63 || cc_no <= 0)
					{
					printf ("Invalid crate num: (Must be in range 1..63):\n");
					continue;
					}
				
				printf ("Enter TM num to test: ");
                if (! scanf ("%d",&data_input) )
                    {
                    printf ("\nMissed it by that much!\n");
                    printf ("Please enter numbers only!\n\n");
                    exit(0);
                    }				
                tm_no = data_input;

				if ( (tm_no >= 16) )
					{
					printf ("Invalid TM num: (Must be in range 0..15):\n");
					continue;
					}
				}

				else
					{
					tm_is_entered =FALSE;
					}
			}
		else
			continue;

		if (!tm_is_entered)
			{
			tm_arr_ptr = ( test_tm * 2 ) - 1;
			cc_no = tm_nums[tm_arr_ptr];
			tm_no = tm_nums[tm_arr_ptr+1];
			}

/**************************************TM Test Section **********************************/



		if ( cc_no != 0 )
			{
			printf("E-checker: crate num to test: %d\n", cc_no);
			printf("E-checker: tm    num to test: %d\n", tm_no);
			}

		if (cc_no == 0)
			{
			if ( failed_n )
					printf ("\n    *** %u failures in bus checker ***\n\n", failed_n); // 32_to_64_porting
			else
					printf ("\n    bus checker passes\n\n");
				
			printf("We're Done:\n");
			exit(0);
			}

		if (tm_no > 15)
			{
			printf ("Illegal tm number\n");
			continue;
			}

		slot_resp = tm_no + ( cc_no << 4 );

		if (cc_no != old_cc_no)
			{
			*(unsigned short *)lbif_regs[LBIF_SET_EBUS_CK] = zero;		/* set E-bus check */
			*(unsigned short *)lbif_regs[LBIF_EBUS_CTL_CK] = zero;
			cc_nmi = 
			(unsigned short *)(lbif_regs[CC_BASE] + CC_PWRUP_INT_STS + (cc_no << CC_NO_SHIFT));
			*cc_nmi = zero;     
				
			printf ("\nEBUS ctrl:\n");

 			reset_ebus ();

			printf ("\n*** cbus check");

			if ( details )
				{
				printf (" ***\n");
				}
			us_delay (3000);

			failed_t = NO;

			cc_test = 
			(unsigned short *)(lbif_regs[CC_BASE] + CC_CBUS_CK_LTCH + (cc_no << CC_NO_SHIFT));
			for (i=0; i<16; i++)				  /* walk a '1' */
				{
				tmp_wd   = (1 << i);
				*cc_test = tmp_wd;
				us_delay (20000);
				status = *cc_test;

				failed = ! ( show_s_r ( tmp_wd, status ) );

				if ( failed )
					failed_n++;
				}

			for (i=0; i<16; i++)				 /* walk a '0' */
				{
				tmp_wd   = (unsigned short) ~(1 << i);
				*cc_test = tmp_wd;
				us_delay (20000);
				status = *cc_test;

				failed = ! ( show_s_r ( tmp_wd, status ) );

				if ( failed )
					failed_n++;
				}
			old_cc_no = cc_no;

			if ( details || failed_t )
				printf ("\n");
			else
				printf (" ***               PASSED\n");
			}

		tm_ptr = (unsigned short *) (lbif_regs[TM_BASE] + (cc_no << CC_NO_SHIFT) 
						   + (tm_no << TM_NO_SHIFT));

		tm_data     = reinterpret_cast<unsigned short *>(reinterpret_cast<uintptr_t>(tm_ptr) + 0x1e);
		tm_v_mode   = reinterpret_cast<unsigned short *>(reinterpret_cast<uintptr_t>(tm_ptr) + TM_DMA_COUNT);
		tm_v_select = reinterpret_cast<unsigned short *>(reinterpret_cast<uintptr_t>(tm_ptr) + 0x04);

		printf ("*** tm command reg check");

		if ( details )
			printf(" ***\n");

		us_delay (3000);

		failed_t = NO;
		reset_tm (reinterpret_cast<uintptr_t>(tm_ptr));

		us_delay (300);

		for (i=0 ; i < 16; i++)
			{
			tmp_wd = (1<<i);
			*tm_ptr = tmp_wd;					/* set cmd reg */
			set_tm_adr_ebus (reinterpret_cast<uintptr_t>(tm_ptr), INT_TM_CMD);
			*(unsigned short *)lbif_regs[TM_BASE] = 0xffff;		   /* let cbus relax */
			us_delay (2000) ;    
			temp = *tm_data;					/* read cmd sent by tc */

			us_delay (300) ;    
			failed = ! ( show_s_r ( tmp_wd, temp ) );

			if ( failed )
				{
				failed_n++;
				failed_t = YES;
				}
			}

		if ( details || failed_t )
			printf ("\n");
		else
			printf(" ***     passes\n");
				
		printf("*** tm memory check");

		if ( details )
				printf (" ***\n");

		us_delay (3000);

		failed_t = NO;
		set_tm_adr_ebus (reinterpret_cast<uintptr_t>(tm_ptr), 0x00002000);	 /* set addr of tm memory */

		for (i=0 ; i < 16; i++)
			{
			*tm_data = (1<<i);
			us_delay(3000);
			}

		*tm_ptr = 0x08;					  /* release bus */
		set_tm_adr_ebus (reinterpret_cast<uintptr_t>(tm_ptr), 0x00002000);	 /* set addr of tm memory */

		for (i=0 ; i < 16; i++)
			{
			tmp_wd   = (1 << i);
			*(unsigned short *)lbif_regs[TM_BASE] = 0xffff;
			us_delay (3000);
			temp = *tm_data;

			failed = ! ( show_s_r ( tmp_wd, temp ) );

			if ( failed )
				{
				failed_n++;
				failed_t = YES;
				}
			}

		if ( details || failed_t )
			printf ("\n");
		else
			printf (" ***          passes\n");
				
		printf("\n*** tm vector read check");

		if ( details )
			printf(" ***\n");

		us_delay (3000);

		failed_u = NO;
		reset_tm (reinterpret_cast<uintptr_t>(tm_ptr));



		C_TM_STS = lbif_regs[TM_BASE] + (cc_no << CC_NO_SHIFT) 
				   + (tm_no << TM_NO_SHIFT)
				   + 0xa;


		for (i=0; i<16; i++)	 /* dlr debug */
			{
			tmp_wd   = (1 << i);
			set_tm_adr_ebus (reinterpret_cast<uintptr_t>(tm_ptr), INT_TM_HND);
			*tm_data = tmp_wd;					/* set handshake reg */
			set_tm_adr_ebus (reinterpret_cast<uintptr_t>(tm_ptr), INT_TM_STA);
			*tm_data = tmp_wd;					/* set status reg */

			status = zero;
			failed_t = NO;
			if ( details )
				printf ("s/h = %4x", tmp_wd);

			for (j=0 ; j < 16; j++)				/* read back every bit */
				{
				*tm_v_select = 0x0030 + j;		/* select each s/h bit, one at a time */
				*tm_v_mode   = zero;			/* latch in vector bit in static mode */
				k = *(unsigned short *)(lbif_regs[CC_GLOBAL_BASE] + CC_VECTOR_READ);	 /* vector read */
				if ( i != 8 )
					failed = ( ( i == j ) && ( k != slot_resp ) ) ||
							 ( ( i != j ) && ( k != 0 ) );
				else
					failed = ( k != 0 ) && ( k != slot_resp );

				if ( failed && ( ! details ) && ( ! failed_t ) )
						printf ("s/h = %4x", tmp_wd); 
				if ( failed || ( details && (k != zero) ) )
					{
					if (status == 1)
						printf ("          ");
							
					printf ("   sel.. %4x   response.. %4x", (1<<j), k);

					if ( failed )
						{
						printf ("    **FAIL** \n");
						failed_t = YES;
						failed_u = YES;
						failed_n++;
						} 
					else if ( details )
						printf ("    PASSED\n");

					us_delay (300);	 /* Was 6000 Fixed            *** tm vector read check ***
													s/h =  200   sel..  200   response..   19    PASSED
													sel.. 2000   response..   19    **FAIL** */  
					status = 1;                   
					}
				}
			if ( details && (status == zero) )
				printf ("                response..    0\n");

			}
		reset_tm (reinterpret_cast<uintptr_t>(tm_ptr));

		if ( details || failed_u )
			printf ("\n");
		else
			printf(" ***          passes\n");
		} 
			
		printf("We're Done:\n");

		exit(0);
}


/*-h-  VOID reset_ebus ( VOID )
 *
 */
  void reset_ebus ( void )

{

	unsigned short   zero;

	zero = 0;

	*(unsigned short *)lbif_regs[LBIF_EBUS_CTL_CK] = zero;					   /* clear lower E-bus check ctrl */
	*(unsigned short *)lbif_regs[LBIF_EBUS_DAT_CK] = zero;					   /* clear lower E-bus check data */
	*(unsigned short *)lbif_regs[LBIF_CL_TOUT_ERR] = zero;					   /* clear ebus timeout */                  
	*(unsigned short *)lbif_regs[LBIF_CLR_EBUS_CK] = zero;					   /* reset E-bus check */                  
	*(unsigned short *)lbif_regs[LBIF_CL_BARB_ERR] = zero;					   /* clear bus arb error */                
	*(unsigned short *)lbif_regs[LBIF_CL_TOUT_ERR] = zero;					   /* clear timeout error */
	*(unsigned short *)lbif_regs[LBIF_DMA_WD_CNT]     = zero;					   /* reset dma word count */
	*(unsigned short *)(lbif_regs[CC_GLOBAL_BASE] + CC_PWRUP_INT_CLR) = zero;	   /* clear all CBUS Non-maskable interrupts */
	*(unsigned short *)(lbif_regs[CC_GLOBAL_BASE] + CC_SLEEP_REG)     = 0xffff;  /* waken all TMs */
	*(unsigned short *)lbif_regs[LBIF_CABLE_MASK]  = 0xffff;					   /* mask all cable interrupts */

	reset_all_tms ();

	return;                                                       
}


/*-h-  VOID set_tm_adr_ebus (uintptr_t base, unsigned int val)                           
 *     unsigned int base;
 *     unsigned int val;
 *
 *     Set_tm_adr_ebus sets the internal address counter of the tm based 
 *     at 'base' to the value val, right shifted one bit.
 * 	   Broke up into words for Suntc 
 */ 
 void set_tm_adr_ebus (uintptr_t base,           unsigned int val)
{
	*(unsigned short *) (base + TM_DMA_CTR)  =  (val >> 17);
	*(unsigned short *) (base + TM_DMA_CTR+sizeof(unsigned short)) = (val >> 1);	
}



/*-h-    VOID reset_tm (uintptr_t base)
 *
 */
 void  reset_tm (uintptr_t base)
{                                
	unsigned short zero = 0;

	*(unsigned short *)(base + TM_RESET) = 0x0001;
	us_delay(3000);
	*(unsigned short *)(base + TM_RESET) = zero;
	us_delay(3000);
}
/*-h-   VOID reset_all_tms ( VOID )
 *
 */
  void reset_all_tms ( void )
{
	unsigned short zero = 0;

	*(unsigned short *)(lbif_regs[GLOBAL_BASE] + TM_RESET) = 0x0001;	 /* reset all tm's */
	us_delay (3000);
	*(unsigned short *)(lbif_regs[GLOBAL_BASE] + TM_RESET) = zero;  
	us_delay (3000);
}
               



/*  VOID checkout_ebus (int n)
 *
 *  int     n       which EBUS -- 1 or 2?
 */
 void  checkout_ebus (int n)
{
	int    anyone_home = NO;
	int    failed_l;
	int    failed_u;
	unsigned short    i;
	unsigned short    status_l;
	unsigned short    status_u;
	unsigned short    tmp_wd;
	unsigned int   ebif_sel_bit;
	int     zero = 0;

	reset_all_tms ();

//dlr#ifdef FOO
//dlr	ebif_sel_bit = n == 1 ? 0x00000008 : 0;
//dlr#else
	ebif_sel_bit = n == 2 ? 0x00000008 : 0;
//dlf#endif

	if ( ! loop )
		printf("\n\n*** Testing ebif %d ***", n);

	/* clear ALL CBUS Non-maskable interrupts */
	*(unsigned short *)(lbif_regs[CC_GLOBAL_BASE] + CC_PWRUP_INT_CLR) = zero;

	*(unsigned short *)lbif_regs[LBIF_SET_EBUS_CK] = zero;	   /* set E-bus check */

	for (i = 16; i; i--)
		{
		tmp_wd = (1 << (i-1));
		*(unsigned short *)lbif_regs[LBIF_EBUS_DAT_CK] = tmp_wd;

		status_u = *(unsigned short *)(lbif_regs[LBIF_EBIF1_U_DAT] | ebif_sel_bit); 
		status_l = *(unsigned short *)(lbif_regs[LBIF_EBIF1_L_DAT] | ebif_sel_bit);

		if (status_u || status_l)
			{
			anyone_home = YES;
			break;
			}

		us_delay (5000);  
		}

	if ( ! anyone_home )
		{
		if ( ! loop )
			{
			printf ("\n\n*** ebif %d not seen ***\n", n);
			}
		return;
		}
	if ( ! loop )
		{
			printf ("\n\n*** ebus(%d) check - data",n);
		}
	if ( details )
		{
		if ( ! loop )
			{
				printf (" ***\n");
			}
		}
	us_delay (3000);

	failed_t = NO;

	for (i = 16; i; i--)
		{
		tmp_wd = (1 << (i-1));
		*(unsigned short *)lbif_regs[LBIF_EBUS_DAT_CK] = tmp_wd; 


		status_u = *(unsigned short *)(lbif_regs[LBIF_EBIF1_U_DAT] | ebif_sel_bit); 
		status_l = *(unsigned short *)(lbif_regs[LBIF_EBIF1_L_DAT] | ebif_sel_bit);

		failed_u = (status_u && (status_u != tmp_wd));
		failed_l = (status_l && (status_l != tmp_wd));

		if ( (status_u == 0) && (status_l == 0) )
			failed_u = failed_l = YES;

		if ( ( ! details ) && ( ! failed_t ) && ( failed_u || failed_l ) )
			{
			if ( ! loop )
				{
					printf (" ***\n");
				}
			failed_t = YES;
			}

		if ( ( details || failed_u || failed_l ) && ( ! loop ) )
			{
				printf ("  S.. %4x  U.. %4x  L.. %4x", tmp_wd, status_u,  status_l);
			}
		if ( ( failed_u || failed_l ) && ( ! loop ) )
			printf ("    **FAIL** \n");

		else if ( ( details ) && ( ! loop ) )
			printf ("    PASSED\n");

		if ( failed_u )
			failed_n++;
		if ( failed_l )
			failed_n++;

		us_delay (3000);  
		}

	if ( ( details || failed_t ) && ( ! loop ) )
		printf ("\n");
	else if ( ! loop )
		printf (" ***        passes\n");

	if ( ! loop )
			printf ("*** ebus(%d) check - ctrl",n);

	if ( ( details ) && ( ! loop ) )
		printf (" ***\n");

	us_delay (3000);

	failed_t = NO;

	if (glbif_flag == GLBIF_YES)
		{
		for (i = 9; i; i--)
			{
			tmp_wd = (1 << (i-1));
			*(unsigned short *)lbif_regs[LBIF_EBUS_CTL_CK] = tmp_wd;

			status_u = (*(unsigned short *)(lbif_regs[LBIF_EBIF1_U_CTL]) & GLBIF_IGNORE_BIT);
			status_l = (*(unsigned short *)(lbif_regs[LBIF_EBIF1_L_CTL]) & GLBIF_IGNORE_BIT);     

			failed_u = (status_u && ((status_u & NOT_NMI_BIT) != (tmp_wd & NOT_NMI_BIT)));
			failed_l = (status_l && ((status_l & NOT_NMI_BIT) != (tmp_wd & NOT_NMI_BIT)));

			if ( (status_u == 0) && (status_l == 0) && ((tmp_wd & NOT_NMI_BIT) != 0) )
				failed_u = failed_l = YES;

			if ( ( ! failed_t ) && ( failed_u || failed_l ) )
				{
				if ( ! loop )
					printf (" ***\n");

				failed_t = YES;
				}

			if ( ( details || failed_u || failed_l ) && ( ! loop ) )
				printf ("  S.. %4x  U.. %4x  L.. %4x", tmp_wd, status_u,  status_l);

			if ( ( failed_u || failed_l ) && ( ! loop ) )
				printf ("    **FAIL** \n");

			else if ( ( details ) && ( ! loop ) )
				printf ("    PASSED\n");

			if ( failed_u )
				failed_n++;
			if ( failed_l )
				failed_n++;

			us_delay (3000);  
			}
		} else
		{
		for (i = 10; i; i--)
			{
			tmp_wd = (1 << (i-1));
			*(unsigned short *)lbif_regs[LBIF_EBUS_CTL_CK] = tmp_wd;

			status_u = *(unsigned short *)(lbif_regs[LBIF_EBIF1_U_CTL] | ebif_sel_bit);
			status_l = *(unsigned short *)(lbif_regs[LBIF_EBIF1_L_CTL] | ebif_sel_bit);

			failed_u = (status_u && ((status_u & NOT_NMI_BIT) != (tmp_wd & NOT_NMI_BIT)));
			failed_l = (status_l && ((status_l & NOT_NMI_BIT) != (tmp_wd & NOT_NMI_BIT)));

			if ( (status_u == 0) && (status_l == 0) && ((tmp_wd & NOT_NMI_BIT) != 0) )
				failed_u = failed_l = YES;

			if ( ( ! failed_t ) && ( failed_u || failed_l ) )
				{
				if ( ! loop )
					printf (" ***\n");

				failed_t = YES;
				}

			if ( ( details || failed_u || failed_l ) && ( ! loop ) )
				printf ("  S.. %4x  U.. %4x  L.. %4x", tmp_wd, status_u,  status_l);

			if ( ( failed_u || failed_l ) && ( ! loop ) )
				printf ("    **FAIL** \n");

			else if ( ( details ) && ( ! loop ) )
				printf ("    PASSED\n");

			if ( failed_u )
				failed_n++;
			if ( failed_l )
				failed_n++;

			us_delay (3000);  
			}
		}

	if ( ! loop ) 
		{
		if (!failed_t)
			printf ("\n*** Checkout of ebus(%d)        PASSED\n",n);
		else
			printf ("\n*** Checkout of ebus(%d)        FAILED\n",n);
 		}

}

/*-h-  int show_s_r (unsigned short stim, unsigned short resp)
 *
 */
 int show_s_r (unsigned short stim,unsigned short resp)
{
	int    match;

	match = ( stim == resp );

	if ( ! ( details || failed_t || match ) )
		{
		printf(" ***\n");
		failed_t = YES;
		}

	if ( details || ( ! match ) )
		printf("  S.. %4x   R.. %4x", stim, resp );

	if ( ! match )
		printf("    **FAIL** \n");

	else if ( details )
		printf ("    PASSED\n");

	return( match );
}



/*-h-  int vme_power_ebus()
**
**    Check memory locations to see if system has GLBIF or LBIF.
*/
 void  vme_power_ebus(void)
    {
    int ptvmefd = -1;
    char ptvmectl[20] = "/dev/ptvmectl/0";
    int sfvmefd = -1;
    char sfvmectl[20] = "/dev/pvme/nexctl";
    int sts, pwr = 0;

	printf( "Checking for tcglbif driver:\n" );
	if( (vme_fd = open( "/dev/tcglbif", O_RDWR )) == -1)
		{
		printf( "\tOpen of /dev/tcglbif failed: (FAIL)\n" );
		exit (0);
		}  

	if ( access( "/dev/tcglbif", R_OK | W_OK ) == 0 )  // is the device found ?
		{
		printf ("\tThe tcglbif driver is open and accessable:(OK)\n");
		glbif_flag = GLBIF_YES;
		}
	else
		{ 
		printf ("\tThe tcglbif_driver is NOT accessable (FAIL)\n");
        exit (0);
		}

	printf( "Checking presence of Bridge NIC:\n" );
    sfvmefd = open(sfvmectl,O_RDWR);   
    if(sfvmefd<0)    
        {
        ptvmefd = open(ptvmectl,O_RDWR);
        if(ptvmefd<0) 
			{
			printf ("\tNo Bridge can be opened:(FAIL)\n");
			exit (0);
			}
        else
			{
			printf ("\tSBUS Bridge is present(OK)\n");
			printf ("Checking Power on VME Crate (SBUS Bridge)\n");
/* temporaily for LINUX target, Dave Ruhl will verify if suntc_ebus_ck is needed for LINUX */                        
#ifndef __i386__
                        sts = ioctl(ptvmefd,PTIOC_POWER_ON) ;
#endif
			if (sts == -1)
                {
                 printf ("\tVME Power (SBUS) is OFF!(FAIL)\n");
				 close (ptvmefd);
				 exit (0);
                 }
			else
				{
				close (ptvmefd);
				printf ("\tVME Power (SBUS) is ON!(OK)\n");
				}
			}
        }
    else 
		{
		printf ("\tPCI Bridge is present(OK)\n");
		printf ("Checking Power on VME Crate (PCI Bridge)\n");
/* temporaily for LINUX target, Dave Ruhl will verify if suntc_ebus_ck is needed for LINUX */                        
#ifndef __i386__
        sts = ioctl(sfvmefd,PVME_POWERCHECK, &pwr); 
#endif
            {    
			if (sts == -1)
				{
				printf ("\tVME Power (PCI) is OFF!(FAIL)\n");
				close (sfvmefd);
				exit (0);
				}
			else
				{
				close (sfvmefd);
				printf ("\tVME Power (PCI) is ON!(OK)\n");
				}
            }
		}	

    return;
    } 

/*-h-  int glbif_config()
**
**    Check memory locations to see if system has GLBIF or LBIF.
*/
void glbif_config(void)
    {
    unsigned char  idx;

	pVmeMap = (char*) mmap( (caddr_t)0, 0x200000, PROT_WRITE | PROT_READ, MAP_SHARED, vme_fd, 0x000000 );
	if ( MAP_FAILED == pVmeMap )
        {
		printf( "pVmeMap failed.(FAIL)\n " );
		exit(0);
        }

    if(glbif_flag == GLBIF_YES)
        {
    	pVmeOffset = reinterpret_cast<uintptr_t>(pVmeMap) - (glbif_registers[TM_BASE] & 0x00ffffff);
        for (idx = 0; idx < MAX_LBIF_REGS; idx++)
	        {
		    lbif_regs[idx] = pVmeOffset + (glbif_registers[idx] & 0x00ffffff);
	        }
        }

	printf("VME space is mapped at %p\n", pVmeMap );
	printf("VME 0ffset set to      %tx\n", pVmeOffset );
  
    return;
    } 

    
/* Delay routine */

void us_delay(unsigned int us )   /* Sun US delay routine */
	{
		signed int	ns = (unsigned int)( us * 1000.0 );
	}
