/*

  History:
    09-25-00  ras  EEPOM Routines

*/

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <reg_exceptions.h>

//**************************************************************************************
/* X2444 signal line defines. */
#define EEP_DATA 	0x1
#define EEP_CLK  	0x2

#define EEP_EN      0x4  

#define EEP_WR      0x8  /* Read is this bit low */

#define DATA_MASK 	0xe
#define CLK_MASK	0xd

/* X2444 command instruction set. */
/* Instructions are sent LSB 1st. */

#define WRDS  0x01
#define WREN  0x21
#define SLEEP 0x41
#define STO   0x81
#define RCL   0xa1

int reg = 0;

/********************************************/
/**  X2444 EEPROM READ AND WRITE ROUTINES  **/
/********************************************/


