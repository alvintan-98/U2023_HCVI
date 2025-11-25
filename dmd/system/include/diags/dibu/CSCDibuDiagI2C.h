#pragma once
#if !defined (_DIBUDIAGI2C_H_)
#define _DIBUDIAGI2C_H_

#include "DIBUCardImp.h"
#include <vector>
#include <map>
#include "dcTaskBase.h"


class CSCTHConfigMap;
class CSCMessageDriverInterface;

typedef struct dibuRecordSt{
	LTXC::Core::InstrumentInfo const * instInfoPtr;
	unsigned int nSlot;
}dibuRecord;


namespace CSC {
	namespace Diag {
		namespace Dibu {

	class CSCDibuDiagI2C : public CTaskBase 
	{

 	public:

    		CSCDibuDiagI2C ();
    		~CSCDibuDiagI2C( );

    		void registerTask();

    		int runTask();

	protected:
		int eepromTask( unsigned int nBucket);
		int adcdiagTask( unsigned int nBucket);
		int tempdiagTask( unsigned int nBucket);
 	protected:
		int runTest();
		int isI2CDone();
		int isAckRecvd();
		int startPoll();
		int stopPoll();
		//int compVolt(float, float, float);
		int ackPoll();
		int setSpiI2CBpm( unsigned char component, unsigned int bucketAdr);
		void setSpiI2CClk( csc::UINT32 freq );
		void setSpiI2CCtrl(csc::UINT32  ctl);
		int setSpiI2CCmd( csc::UINT32 cmd );
		int  setSpiI2CTRX( csc::UINT32 &data, unsigned int mode );
		int readSpiI2CBpmBuf( csc::UINT32 *buf, unsigned int size, unsigned char stop_noAck );
		int writeSpiI2CBpmBuf( csc::UINT32 *buf, unsigned int size );
		void diagPrintMgr(char *titleStr, unsigned char style);
		void wrLnBuffer( char **lnBuffer, const char *lnStr, unsigned int lnLen );

	protected:

   		CSCMessageDriverInterface * m_MsgIf ;
    		csc::UINT32	p_slot;
		std::stringstream	sout;
		csc::UINT32	fieldSize;
		struct dibuRecordSt *dibuRec;		   		
   
    		void init(void);

   	 	CSC::Services::Dibu::DIBUCardImp* m_dibuCardImp;

	};

	} // namespace dibu
    } // namespace Diags
} // namespace CSC

/********************************
 * constant definitions for I2C
 ********************************/
#define I2CCTL_SIG  0xa0
#define I2CDEV_NUM  0x0
#define I2CCTL_WR   0
#define I2CCTL_RD   1
#define I2C_TIMEOUT 0x100
#define TESTSIZE    4

#define WR_MODE  1<<1
#define _100KHZ  0x63

#define COMP_EEPROM 0
#define COMP_VOLT   1
#define COMP_TEMP   2

#define PREPLO    0
#define PREPHI    4
#define CTR       8
#define TXRX      0xc
#define CR        0x10
#define SR        0x10

/* control register */
#define I2CCORE_ENABLE   1<<7
#define I2CCORE_DISABLE  0<<7

#define I2CCORE_INT_ENABLE  1<<6


/* status register */
#define ACK_RCV         1<<7
#define TX_IN_PROGRESS  1<<1
#define I2C_BUSY        1<<6
#define ARB_LOST        1<<5

/* command register */
#define START_BIT        1<<7
#define STOP_BIT         1<<6
#define RD_SLAVE         1<<5
#define WR_SLAVE         1<<4
#define NO_ACK		 1<<3
#define IACK             1<<0

/*****************************
 * definition for ADC device 
 *****************************/
/** setup register *****/
#define ADC_SETUP_BIT	7
#define ADC_REF_VOLT_BIT	4
#define ADC_REF_CLK	3
#define ADC_RST_BIT	1
#define ADC_I2C_ADDR	0x6a
#define REF_VOLT	0x5

#define RD_WR_BIT	0

/***configure register *****/
#define ADC_SCAN_BIT   	5
#define ADC_CSX_BIT	1
#define ADC_SGL_DIF_BIT	0

/****************************
 * definitions for TEMP sensor
 ***************************/
#define TEMP1_SENSOR_ADDR 0x90
#define TEMP2_SENSOR_ADDR 0x92

#define TEMP_REG_ADDR 0

#define FIELD_SIZE 10
#define PLAIN_TITLE 1

#define I2C_FAILED 1
#define I2C_OK 0

#endif // 
