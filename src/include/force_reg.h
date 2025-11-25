#ifndef FORCE_REG_H
#define FORCE_REG_H

typedef struct reg_word_struct {
	char fill[3];
	char data;
} reg_word;

typedef struct duscc_struct {
	reg_word	cmr1;	
	reg_word	cmr2;
	reg_word	s1r;
	reg_word	s2r;
	reg_word	tpr;
	reg_word	ttr;
	reg_word	rpr;
	reg_word	rtr;
	reg_word	ctprh;
	reg_word	ctprl;
	reg_word	ctcr;
	reg_word	omr;
	reg_word	cth;
	reg_word	ctl;
	reg_word	pcr;
	reg_word	ccr;
	reg_word	txfifo[4];
	reg_word	rxfifo[4];
	reg_word	rsr;
	reg_word	trsr;
	reg_word	ictsr;
	reg_word	gsr;
	reg_word	ier;
	reg_word	spare1;
	reg_word	ivr;	
	reg_word	icr;
} duscc_reg;
	
typedef struct mc68155_struct {
	reg_word	r0;	/* 00011 	03	*/
	reg_word	r1;	/* 00111 	07	*/
	reg_word	r2;	/* 01011 	0B	*/
	reg_word	r3;	/* 01111 	0F	*/
	reg_word	r4;	/* 10011 	13 	*/
	reg_word	r5;	/* 10111	17	*/
	reg_word	r6;	/* 11011	1B	*/
	reg_word	r7;	/* 11111	1F	*/
} mc68155_reg;

typedef struct mc68230_struct {
	reg_word	port_control;			/* 0x00 */
	reg_word	service_request;		/* 0x04 */
	reg_word	port_a_direction;		/* 0x08 */
	reg_word	port_b_direction;		/* 0x0C */
	reg_word	port_c_direction;		/* 0x10 */
	reg_word	interrupt_vector;		/* 0x14 */
	reg_word	port_a_control;			/* 0x18 */
	reg_word	port_b_control;			/* 0x1C */
	reg_word	port_a_data;			/* 0x20 */
	reg_word	port_b_data;			/* 0x24 */
	reg_word	port_a_alt;			/* 0x28 */
	reg_word	port_b_alt;			/* 0x2C */
	reg_word	port_c_data;			/* 0x30 */
	reg_word	port_status;			/* 0x34 */
	reg_word	spare1[2];			/* 0x38 */
	reg_word	timer_control;			/* 0x3C */
	reg_word	timer_intr_vector;		/* 0x40 */
	reg_word	spare2;				/* 0x44 */
	reg_word	counter_pre_1;			/* 0x48 */
	reg_word	counter_pre_2;			/* 0x4C */
	reg_word	counter_pre_3;			/* 0x50 */
	reg_word	spare3;				/* 0x54 */
	reg_word	counter_1;			/* 0x58 */
	reg_word	counter_2;			/* 0x5C */
	reg_word	counter_3;			/* 0x60 */
	reg_word	timer_status;			/* 0x64 */
	reg_word	spare4[5];			/* 0x68 */
} mc68230_reg;

#define VME_ARB_PRI	0x00	/* VME bus arbitration by priority */
#define VME_ARB_PRR	0x10	/* VME bus arbitration by priority round-robin */
#define VME_ARB_RRS	0x20	/* VME bus arbitration by round-robin select */
#define VME_ARB_DIS	0x30	/* VME bus arbitration disabled */
#define VME_ADDR_SP	0x0E	/* supervisory program access */
#define VME_ADDR_SD	0x0D	/* supervisory data access */
#define VME_ADDR_NP	0x0A	/* non-privileged program access */
#define VME_ADDR_ND	0x09	/* non-privileged data access */
#define VME_REL_REC	0x00	/* bus release every cycle */
#define VME_REL_BCLR	0x01	/* bus release on bus clear */
#define VME_REL_RAT	0x02	/* bus release on timeout */
#define VME_REL_TB	0x03	/* bus release on timeout or bus clear */
#define VSB_SC_IACK	0x00	/* VSB is interrupt acknowledge space */
#define VSB_SC_ALT	0x40	/* VSB is alternate address space */
#define VSB_SC_IO	0x80	/* VSB is I/O address space */
#define VSB_SC_SYS	0xC0	/* VSB is system address space */
#define CS_DPR_MASK16	0x00	/* shared 16 Mb */
#define CS_DPR_MASK8	0x01	/* shared 8 Mb */
#define CS_DPR_MASK4	0x03	/* shared 4 Mb */
#define CS_DPR_MASK2	0x07	/* shared 2 Mb */
#define CS_DPR_MASK1	0x0F	/* shared 1 Mb */

#define	INTR_PIT_ON	0x02	/* local vector 1 PI/T PIRQ */
#define INTR_MBUS_ON	0x04	/* local vector 2 M-bus connector */
#define INTR_VSB_ON	0x08	/* local vector 3 VSB on */
#define INTR_FMB_ON 	0x10	/* local vector 4 FMB */
#define INTR_DUSCC_ON	0x20	/* local vector 5 DUSCC */
#define INTR_TIMER_ON	0x40	/* local vector 6 PI/T timer */

#endif
