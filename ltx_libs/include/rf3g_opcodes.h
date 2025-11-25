#ifndef RF3G_OPCODES_H
#define RF3G_OPCODES_H

/*  rf3g_opcodes.h
 *
 *  Revision:
 *
 *	98-02-13	pk	change bit definitions for 'flags' since flags is now an LWORD
 *	98-02-03	pk	move RESBW_VALS to rf3g.h
 *	98-01-24	pk	change definitions of RESBW_* from bits to enum
 *  	97-09-02    	pk      move 'additional constants' definitions in rf3g_fcttab.h to this file
 *  	97-07-30    	rice    Created.
 */

/*   FUNCTION OPERANDS  */ 

/***********************************************************************************************************/

#define RF3G_FLAG_HIGH                     0x0001    /* set rf3g flag high */
#define RF3G_FLAG_LOW                      0x0002    /* set rf3g flag low  */

/***********************************************************************************************************/

#define RF3G_NOMINAL_CALS                  0x0001    /* load rf3g nominal cal factors */
#define RF3G_ACTUAL_CALS                   0x0002    /* load rf3g cal factors */

/***********************************************************************************************************/

#define RF3G_NO_DATA_VAL                   0x0000
#define RF3G_BYTE_VAL                      0x0001
#define RF3G_BYTE_ARRAY_VAL                0x0002
#define RF3G_WORD_VAL                      0x0003
#define RF3G_WORD_ARRAY_VAL                0x0004
#define RF3G_LWORD_VAL                     0x0005
#define RF3G_LWORD_ARRAY_VAL               0x0006
#define RF3G_FLOAT_VAL                     0x0007
#define RF3G_FLOAT_ARRAY_VAL               0x0008
#define RF3G_DBLE_VAL                      0x0009
#define RF3G_DBLE_ARRAY_VAL                0x000A

/***********************************************************************************************************/

#define FREQ_ARRAY      	0x000001
#define GEN_LEVEL_CAL_VAL       0x000001
#define LEVEL_ARRAY     	0x000002
#define GEN_LEVEL_VAL           0x000002
#define LEVEL_OPT       	0x000004
#define DBMLEVEL_OPT    	0x000008
#define MAXLEVEL_ARRAY  	0x000010
#define MAXLEVEL_OPT    	0x000020
#define MAXDBMLEVEL_OPT		0x000040
#define TWOTONE_OPT     	0x000080
#define AT_EVENT_OPT    	0x000100
#define POINTS_OPT      	0x000200
#define WORD_VAL        	0x000400
#define PORT_WORD       	0x000800
#define LWORD_VAL       	0x001000
#define PORT_SET        	0x002000
#define FLOAT_VAL       	0x004000
#define PORT_CLIST      	0x008000
#define DOUBLE_VAL     		0x010000 
#define PORT_VLIST      	0x020000
#define NOMINAL_OPT     	0x040000
#define GAIN_OPT        	0x080000
#define MASK_OPT		0x100000
#define RANGE_SPECIFIED         0x200000
/***********************************************************************************************************/

#define TESTHEAD_IF      1<<0 
#define DIGITIZER_IF     1<<1 
#define BYPASS_IF        1<<2 

/***********************************************************************************************************/

#define REFERENCE_PM     1<<0 
#define CLOCK_PM         1<<1 
#define FLAG1_PM         1<<2 
#define FLAG2_PM         1<<3 

#define RF_MAX_PORTS     4

#endif  /* RF3G_OPCODES_H */
