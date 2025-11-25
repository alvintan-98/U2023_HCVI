#include <CSCDibuDiagI2C.h>
#include <vector>
#include <utility>
#include <math.h>
#include <iostream>
#include <string>
#include <sstream>
#include <map>


#include "testerbus/manager/TesterBusIf.h"

using namespace LTXC;
using namespace std;
using namespace csc;
using namespace CSC::DMD;

using namespace CSC::Diag;
using namespace CSC::Services::Dibu;
using namespace CSC::Diag::Dibu;

static unsigned int coreI2cAddrBase;
//static struct dibuRecordSt dibuRec[4];

//static char testTitleStr[]={"BUCKET#,EERPOM,TEMP#1,TEMP#2,3.3V,1.8V,1.5V,-12V,+12V,5.0V,GND"};
static char testTitleStr[]={"BUCKET#,EERPOM,TEMP#1,TEMP#2,V1,V2,V3,V4,V5,V6,GND"};
static char *resultBuf, *resultPtr;
static unsigned int bucketAdrArr[4]={ 
	CSC::Services::Dibu::c_BpmSpiBucket_A_BaseAdrs,	
	CSC::Services::Dibu::c_BpmSpiBucket_B_BaseAdrs,	
	CSC::Services::Dibu::c_BpmSpiBucket_C_BaseAdrs,	
	CSC::Services::Dibu::c_BpmSpiBucket_D_BaseAdrs
};	

/***************************************
 * Diag print manager constructor
 ***************************************/
#define MAX_TITLELEN 20
void
CSCDibuDiagI2C::diagPrintMgr(char *titleStr, unsigned char style){

	char *bufPtr, frameChr, *titleBuf, *tmpPtr;
	int len, offset, colSpace;
	char *p;
	char delimiter[]=","; //the title string can be separated by
                        //space or comma
	char tmpTitle[100];

	colSpace = fieldSize;
	/* generate the title text */
	if( style == PLAIN_TITLE ){
		frameChr = '-';
	}else{
		frameChr = '=';
	}
	/* determine title length include space */
	len=0;
	strcpy( tmpTitle, testTitleStr);
	tmpPtr = tmpTitle;
	char *lasts(0);
	while((p = strtok_r( tmpPtr, delimiter, &lasts ))!=NULL ){
		tmpPtr=NULL;
		len += colSpace;
	}
	/* there are 3 lines in the title */
	titleBuf = (char *)malloc( 3*(len+1)+1);
	bufPtr = (char*)malloc( len+1 );
	/* prepare each line of the title background character */
	memset(bufPtr, frameChr, len+1 );
	memset(bufPtr+len, '\n', 1);

	/* write all 3 line of the title buffer with the same content in bufPtr */
	memcpy(titleBuf, bufPtr, len+1 ); //first line
	memset(titleBuf+(len+1), 0x20, len+1);
	memset(titleBuf+2*len+1, '\n', 1);
	memcpy(titleBuf+(2*(len+1)), bufPtr, len+1 ); //last line
#if 0
	for(int loop=0; loop<3; loop++){
		memcpy((char *)((int)titleBuf+(loop*(len+1))),
			bufPtr, len+1 );
	}
#endif
	/* write the end of the string */
	memset(titleBuf+3*(len+1), 0, 1);
	/* now print the title entries into the title buffer */
	offset = 0; /* the title entry start at col 1 */
	strcpy( tmpTitle, testTitleStr );
	tmpPtr = tmpTitle;
	lasts = 0;
	while((p = strtok_r( tmpPtr, delimiter, &lasts )) != NULL ){
		tmpPtr = NULL;
		memcpy(titleBuf+(len+1)+offset,
			p, strlen(p));
		offset += colSpace;
	}
	sout<<titleBuf<<endl;
	LogMessage(sout, keDCLOG_ALL);
	free( titleBuf );
	free( bufPtr );
}
/*******************************************
 * This is the memory function for writing to 
 * the output buffer
 *******************************************/
void  CSCDibuDiagI2C::wrLnBuffer( char **lnBuffer, const char *lnStr, unsigned int lnLen ){
	memcpy( *lnBuffer, lnStr, lnLen);
	*lnBuffer+=fieldSize;
}
	
/*******************************************
 * Dibu SPI I2C device access function
 * This function should be in the service layer
 * rather than ending up here
 *******************************************/
int CSCDibuDiagI2C::isI2CDone(){
	UINT32 data;
	int timeout;
	
	timeout = I2C_TIMEOUT;

	while( timeout--){
		m_dibuCardImp->readReg( coreI2cAddrBase + CR, data );
		if((data & TX_IN_PROGRESS )== 0 ){
			break;
		}
		if(data & ARB_LOST){
			sout << "Arbitration is lost"<<endl;
			LogMessage(sout, keDCLOG_ALL);
			return I2C_FAILED;
		} 
	}	
	if (timeout < 0 ){
		// timeout 
		sout<<"transfer Timeout"<<hex<<data<<endl;
		LogMessage(sout, keDCLOG_ALL);
		return I2C_FAILED;
	}
	return I2C_OK;
}
int CSCDibuDiagI2C::isAckRecvd(){
	UINT32 data;
	int timeout;
	
	timeout = I2C_TIMEOUT;

	while( timeout--){
		m_dibuCardImp->readReg( coreI2cAddrBase + CR, data );
		if((data &  ACK_RCV )== 0 ){
			break;
		}
		if(data & ARB_LOST){
			sout << "Arbitration is lost"<<endl;
			LogMessage(sout, keDCLOG_ALL);
			return I2C_FAILED;
		} 
	}	
	if (timeout < 0 ){
		// timeout 
		sout<<"Ack Timeout"<<hex<<data<<endl;
		LogMessage(sout, keDCLOG_ALL);
		return I2C_FAILED;
	}
	return I2C_OK;
}
int CSCDibuDiagI2C::ackPoll(){
	UINT32  data, status;
	int timeout;

	timeout = I2C_TIMEOUT;
	
	data = I2CCTL_SIG | I2CDEV_NUM | I2CCTL_WR;
	while( timeout--){
		m_dibuCardImp->writeReg( coreI2cAddrBase + TXRX, data );
		setSpiI2CCmd( START_BIT | WR_SLAVE);
		m_dibuCardImp->readReg( coreI2cAddrBase + CR, status );
		if((status & ACK_RCV)==0){
			break;
		}
	}
	if (timeout < 0 ){
		// timeout 
		sout<<"Write Ack Timeout"<<hex<<data<<endl;
		LogMessage(sout, keDCLOG_ALL);
		return I2C_FAILED;
	}
	return I2C_OK;
}
	
	
/*********************************************
 * select the SPI bus component I2C core
 *********************************************/
int CSCDibuDiagI2C::setSpiI2CBpm( unsigned char component, unsigned int bucketAdr ){
	if( component == COMP_EEPROM ){
		coreI2cAddrBase = 0xa0;
	}else if( component == COMP_VOLT ){
		coreI2cAddrBase = 0xc0;
	}else if( component == COMP_TEMP ){
		coreI2cAddrBase = 0x80;
	}else{
	// invalid component type 
		return I2C_FAILED;
	}
	coreI2cAddrBase += bucketAdr;
	return I2C_OK;
} 


/*****************************
 * setSpiI2CClk
 * 
 * set the I2C core clock frequency
 ****************************/
void  CSCDibuDiagI2C::setSpiI2CClk( csc::UINT32 freq ){
	
	m_dibuCardImp->writeReg( coreI2cAddrBase + PREPLO, freq);
	m_dibuCardImp->writeReg( coreI2cAddrBase + PREPHI, 0 );
}

/****************************
 * write the control register 
 ****************************/
void CSCDibuDiagI2C::setSpiI2CCtrl(csc::UINT32  ctl){
	m_dibuCardImp->writeReg( coreI2cAddrBase + CTR, ctl );
}

/***************************
 * write the command register 
 ***************************/
int CSCDibuDiagI2C::setSpiI2CCmd( csc::UINT32 cmd ){
	m_dibuCardImp->writeReg( coreI2cAddrBase + CR, cmd );
	return(isI2CDone());
	
} 

/***************************
 * set the TX/RX register 
 ***************************/
int CSCDibuDiagI2C::setSpiI2CTRX( UINT32 &data, unsigned int mode ){
	if( mode & WR_MODE ){
		m_dibuCardImp->writeReg( coreI2cAddrBase + TXRX, data );
	}
	if( mode & ~WR_MODE ){
		//if there is a command code also 
		//send the command to the command register
		if( setSpiI2CCmd( mode & ~WR_MODE )){
			return I2C_FAILED;
		}
		if( mode & WR_MODE ){
			if(isAckRecvd()) return I2C_FAILED;
		}
	}
	if(!(mode & WR_MODE)){
		m_dibuCardImp->readReg( coreI2cAddrBase + TXRX, data );
	}
	return I2C_OK;
} 
/*****************************
 * read multiple byte from device 
 * assume that starting address has been set
 ******************************/
int CSCDibuDiagI2C::readSpiI2CBpmBuf( UINT32 *buf, unsigned int size,
	unsigned char Stop_NoAck ){
	unsigned int index;
	int result;

	result = I2C_OK;
	for(index=0; index<size; index++){
		if( index == size-1){
			if( Stop_NoAck ){
				result |= setSpiI2CTRX( buf[index], RD_SLAVE | NO_ACK | STOP_BIT );
			}else{
				result |= setSpiI2CTRX( buf[index], RD_SLAVE | STOP_BIT );
			}
		}else{
			result |= setSpiI2CTRX( buf[index], RD_SLAVE );
		}
	}
	return result;
}

/*****************************
 * write multiple byte from device 
 * assume that starting address has been set
 ******************************/
int CSCDibuDiagI2C::writeSpiI2CBpmBuf( csc::UINT32 *buf, unsigned int size ){
	unsigned int index;
	int result;

	result = I2C_OK;
	for(index=0; index<size; index++){
		if( index == size-1){
			// at the last byte read, we need to send a stop bit also 
			result |= setSpiI2CTRX( buf[index], WR_SLAVE | STOP_BIT | WR_MODE);
		}else{
			result |= setSpiI2CTRX( buf[index], WR_SLAVE | WR_MODE);
		}
	}
	return result;
}
 
 
CSCDibuDiagI2C::CSCDibuDiagI2C() 
{
	m_MsgIf = CSCMessageDriverInterface::getInstance();   
	if( m_dibuCardImp ){
		m_dibuCardImp = 0;
	}
	fieldSize = FIELD_SIZE;
}



CSCDibuDiagI2C::~CSCDibuDiagI2C ( )
{
	if (m_dibuCardImp) {
		delete m_dibuCardImp;
		m_dibuCardImp = 0;
	}
	if( dibuRec ){
		free(dibuRec);
	}
}


void 
CSCDibuDiagI2C::init()
{
	unsigned int nRec;

	/* we have to scan the test head for all the bucket with DIBU card */
	dibuRec = (struct dibuRecordSt*)malloc( 4 * sizeof(struct dibuRecordSt));
	for( nRec=0; nRec<4; nRec++){
		dibuRec[nRec].nSlot = 0xff;
	};
	Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
	CSCTHConfigMap *pTHConfig = CSCTHConfigMap::getInstance();
	CSCTHConfigMap::SlotConfigTable const &slotConfigMaps(pTHConfig->getConfigTable());
	for (CSCTHConfigMap::SlotConfigTable::const_iterator itr(slotConfigMaps.begin()), iEnd(slotConfigMaps.end()); itr != iEnd; ++itr) {
		CSCTHConfigMap::SlotConfigMap const &entry(itr->second);
		int slot(entry.get_m_slot()), module;
		int slotByModule(translator.systemSlot2physicalCageSlot(slot, module));
		if (entry.get_m_instrumentType() == csc::keInstrumentType_DIBU &&
			slotByModule == 9) {
			/* OK if there is a DIBU and at slot 9 */
			/* record it */
			if (module >= 0 && module < 4) {
				dibuRec[module].instInfoPtr = entry.get_m_instInfoPtr();
				dibuRec[module].nSlot =slot;
			}
		}else{
			if (module >= 0 && module < 4) {
				dibuRec[module].instInfoPtr = entry.get_m_instInfoPtr();
				dibuRec[module].nSlot = 0xff; //indicate no a dibu
			}
		}
	}
}

int
CSCDibuDiagI2C::eepromTask (unsigned int nBucket )
{
	csc::UINT32 localbuf[TESTSIZE]; 
	csc::UINT32 restorebuf[TESTSIZE];
	csc::UINT32 resultbuf[TESTSIZE];

	UINT32 data, index;

	// check if this is the star backplane	
   	//sout<< "******Testing I2C EEPROM******"  << endl;
  	//LogMessage(sout, keDCLOG_ALL);
	setSpiI2CBpm(COMP_EEPROM, bucketAdrArr[nBucket]);
	//disable the I2C core before setting the frequency
	setSpiI2CCtrl( I2CCORE_DISABLE );
	setSpiI2CClk( _100KHZ );
	//enable the I2C core for EEPROM
	setSpiI2CCtrl( I2CCORE_ENABLE );
	//write control byte to TX register
	data = I2CCTL_SIG | I2CDEV_NUM | I2CCTL_WR;
	setSpiI2CTRX( data, WR_MODE | START_BIT | WR_SLAVE );
	//write the address of EEPROM to be read 
	data = 0;
	setSpiI2CTRX( data, WR_MODE | WR_SLAVE );
	setSpiI2CTRX( data, WR_MODE | WR_SLAVE );
	//we store the 4 byte from address 0
	data = I2CCTL_SIG | I2CDEV_NUM | I2CCTL_RD;
	setSpiI2CTRX( data, WR_MODE |  START_BIT | WR_SLAVE );
	
	readSpiI2CBpmBuf( localbuf, TESTSIZE, 1 );
	for(index=0; index < TESTSIZE; index++){
		restorebuf[index]=localbuf[index];
	}

	//*** write a pattern to 4 location *****
	for( index=0; index< TESTSIZE; index++){
		localbuf[index]=0x99;
	}
	data = I2CCTL_SIG | I2CDEV_NUM;
	setSpiI2CTRX( data, WR_MODE | START_BIT | WR_SLAVE );
	//write the address of EEPROM to be read 
        data = 0;
        setSpiI2CTRX( data, WR_MODE | WR_SLAVE );
        setSpiI2CTRX( data, WR_MODE | WR_SLAVE );
	//we store the 4 byte from address 0
        writeSpiI2CBpmBuf( localbuf, TESTSIZE );
	ackPoll(); /* wait the wait to finish */


	/**** read the result ********/
        //write control byte to TX register
        data = I2CCTL_SIG | I2CDEV_NUM;
        setSpiI2CTRX( data, WR_MODE | START_BIT | WR_SLAVE );
        //write the address of EEPROM to be read 
        data = 0;
        setSpiI2CTRX( data, WR_MODE | WR_SLAVE );
        setSpiI2CTRX( data, WR_MODE | WR_SLAVE );
        //read  the 4 byte from address 0
	data = I2CCTL_SIG | I2CDEV_NUM | I2CCTL_RD;
	setSpiI2CTRX( data, WR_MODE |  START_BIT | WR_SLAVE );
        readSpiI2CBpmBuf( resultbuf, TESTSIZE ,1);

	//Restore the orginal data
        //write control byte to TX register
        data = I2CCTL_SIG | I2CDEV_NUM;
        setSpiI2CTRX( data, WR_MODE | START_BIT | WR_SLAVE );
        //write the address of EEPROM to be read 
        data = 0;
        setSpiI2CTRX( data, WR_MODE | WR_SLAVE );
        setSpiI2CTRX( data, WR_MODE | WR_SLAVE );
        //read  the TESTSIZE byte from address 0
        writeSpiI2CBpmBuf( restorebuf, TESTSIZE );
	setSpiI2CCtrl( I2CCORE_DISABLE );	
	for( index=0; index< TESTSIZE; index++){
		if( resultbuf[index]!= localbuf[index] ){
			//write to the line buffer 
			wrLnBuffer( &resultPtr, "*FAILED*", strlen("*FAILED*"));
			//sout<<"Compare Failed, expect"<<hex<<localbuf[index]<<
			//	" get"<<hex<<resultbuf[index]<<endl;
			//LogMessage(sout, keDCLOG_ALL);
			return I2C_FAILED;
		}
	}
	wrLnBuffer( &resultPtr, "PASSED", strlen("PASSED"));
	//sout<<"EEPROM memory access successfully"<<endl;
	//LogMessage(sout, keDCLOG_ALL);
	return I2C_OK;
}
/***************************************
 * Compare voltage 
 ***************************************/
#if 0  //remove since the compare reference is confusing
int CSCDibuDiagI2C::compVolt( float expected, float result, float  errperct){
	float error;

	if( expected == 0.0 ){
		return keTR_PASSED;
	}	
	error =  (fabsf(expected - result)/fabsf(expected)) * 100;
	sout<<"Error rate is "<<setprecision(3)<<error<<"%"<<endl;
	 LogMessage(sout, keDCLOG_ALL);
	if( error > errperct ){
		sout<<"****Error exceed tolerant rate of "<<setprecision(3)<<
			errperct<<"%"<<endl; 
		LogMessage(sout, keDCLOG_ALL);
		return keTR_FAILED;
	}
	return keTR_PASSED;
}
#endif
		
/**************************************r
 * testing the ADC voltage sensor
 ***************************************/
int
CSCDibuDiagI2C::adcdiagTask(unsigned int nBucket){
	UINT32  data;
	csc::UINT32 valuebuf[14];
	csc::UINT32 outputCode,index;
	float sensorVolt[7], ref_1_5v;
	char voltStr[10];
	int result(0);
	
	// check if this is the star backplane	
   	//sout<< "******Testing I2C ADC******"  << endl;
  	//LogMessage(sout, keDCLOG_ALL);
	result |= setSpiI2CBpm(COMP_VOLT, bucketAdrArr[nBucket]);
	//disable the I2C core before setting the frequency
	setSpiI2CCtrl( I2CCORE_DISABLE );
	setSpiI2CClk( _100KHZ );
	//enable the I2C core for ADC 
	setSpiI2CCtrl( I2CCORE_ENABLE );

	//select ADC and write to slave
	data = ADC_I2C_ADDR;
	result |= setSpiI2CTRX( data, WR_MODE |  START_BIT | WR_SLAVE);
	//setup register
	data = (1<<ADC_SETUP_BIT) | (REF_VOLT<<ADC_REF_VOLT_BIT) | (1<<ADC_RST_BIT);
	result |= setSpiI2CTRX( data, WR_MODE | WR_SLAVE);

	//configure register
	// scan form AIN0 to AIN5
	data = (0x6<<ADC_CSX_BIT)|(1<<ADC_SGL_DIF_BIT);
	result |= setSpiI2CTRX( data, WR_MODE | WR_SLAVE | STOP_BIT);

	//read the sensor ADC
	data = ADC_I2C_ADDR | ( 1<<RD_WR_BIT);
	result |= setSpiI2CTRX( data, WR_MODE | WR_SLAVE | START_BIT );

	//read all the sensor valves in an buffer 
	result |= readSpiI2CBpmBuf( valuebuf, 14, 1 );	
	setSpiI2CCtrl( I2CCORE_DISABLE );
	index=0;
	if( result == I2C_FAILED ){
		/* write failed in all voltages */
		for(int nVolt=0; nVolt<7;nVolt++){
			sprintf(voltStr, "*FAILED*" );
			wrLnBuffer( &resultPtr, voltStr, strlen(voltStr));
		}
		return result;
	}
	// now verify the voltage 
	// AIN0   3.3/2
 	outputCode = ((valuebuf[index] & 0x0f)<<8)| valuebuf[index+1];
	sensorVolt[index/2]= (float) outputCode * (float) 1/2048 * 2;	
	sprintf( voltStr, "%2.2f", sensorVolt[index/2]);
	wrLnBuffer( &resultPtr, voltStr, strlen(voltStr));
	//sout<<"Input signal AIN0, 5% error tolerate rate"<<endl;	
	//sout<<"expected 1.65V got "<<setprecision(3)<<sensorVolt[index/2]<<"V; ";
	//result=compVolt(1.65, sensorVolt[index/2], 5.0);
	//sout<<endl;
	//if( result == keTR_FAILED ) error = 1;
	index+=2;
	// AIN1   1.8V		
 	outputCode = ((valuebuf[index] & 0x0f)<<8)| valuebuf[index+1];
	sensorVolt[index/2]= (float) outputCode * (float) 1/2048;	
	sprintf( voltStr, "%2.2f", sensorVolt[index/2]);
	wrLnBuffer( &resultPtr, voltStr, strlen(voltStr));
	//sout<<"Input signal AIN1, 5% error tolerate rate"<<endl;	
	//sout<<"expected 1.80V got "<<setprecision(3)<<sensorVolt[index/2]<<"V; ";
	//result=compVolt(1.8, sensorVolt[index/2], 5.0);
	//sout<<endl;
	//if( result == keTR_FAILED ) error = 1;
	index+=2;
	// AIN2   1.5V
 	outputCode = ((valuebuf[index] & 0x0f)<<8)| valuebuf[index+1];
	sensorVolt[index/2]= (float) outputCode * (float) 1/2048;	
	sprintf( voltStr, "%2.2f", sensorVolt[index/2]);
	wrLnBuffer( &resultPtr, voltStr, strlen(voltStr));
	//sout<<"Input signal AIN2, 5% error tolerate rate"<<endl;	
	//sout<<"expected 1.50V got "<<setprecision(3)<<sensorVolt[index/2]<<"V; ";
	//result=compVolt(1.5, sensorVolt[index/2], 5.0);
	//sout<<endl;
	//if( result == keTR_FAILED ) error = 1;
	index+=2;
	// AIN3   -0.37V
	Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
	int module;
	int slotByModule(translator.systemSlot2physicalCageSlot(dibuRec[nBucket].nSlot, module));
	if (slotByModule == 9) {
		ref_1_5v = sensorVolt[(index-2)/2];
 		outputCode = ((valuebuf[index] & 0x0f)<<8)| valuebuf[index+1];
		sensorVolt[index/2]= (float) outputCode * (float) 1/2048;
		sensorVolt[index/2]= ref_1_5v - ( ref_1_5v - sensorVolt[index/2])*12;
		sprintf( voltStr, "%2.2f", sensorVolt[index/2]);
	}else{
		sprintf( voltStr, "N/A" );
	}
	wrLnBuffer( &resultPtr, voltStr, strlen(voltStr));
	//sout<<"Input signal AIN3, 5% error tolerate rate"<<endl;	
	//sout<<"expected -0.37V got "<<setprecision(3)<<sensorVolt[index/2]<<"V; ";
	//result=compVolt(-0.37, sensorVolt[index/2], 5.0);
	//sout<<endl;
	//if( result == keTR_FAILED ) error = 1;
	index+=2;

	// AIN4   1V
	if (slotByModule == 9) {
 		outputCode = ((valuebuf[index] & 0x0f)<<8)| valuebuf[index+1];
		sensorVolt[index/2]= (float) outputCode * (float) 1/2048 * 12;	
		sprintf( voltStr, "%2.2f", sensorVolt[index/2]);
	}else{
		sprintf( voltStr, "N/A" );
	}
	wrLnBuffer( &resultPtr, voltStr, strlen(voltStr));
	//sout<<"Input signal AIN4, 5% error tolerate rate"<<endl;	
	//sout<<"expected 1.00V got "<<setprecision(3)<<sensorVolt[index/2]<<"V; ";
	//result=compVolt(1.0, sensorVolt[index/2], 5.0);
	//sout<<endl;
	//if( result == keTR_FAILED ) error = 1;
	index+=2;

	// AIN5   5.0V/4
	if (slotByModule == 9) {
 		outputCode = ((valuebuf[index] & 0x0f)<<8)| valuebuf[index+1];
		sensorVolt[index/2]= (float) outputCode * (float) 1/2048 * 4;	
		sprintf( voltStr, "%2.2f", sensorVolt[index/2]);
	}else{
		sprintf( voltStr, "N/A" );
	}
	wrLnBuffer( &resultPtr, voltStr, strlen(voltStr));
	//sout<<"Input signal AIN5, 5% error tolerate rate"<<endl;	
	//sout<<"expected 1.25V got "<<setprecision(3)<<sensorVolt[index/2]<<"V; ";
	//result=compVolt(1.25, sensorVolt[index/2], 5.0);
	//sout<<endl;
	//if( result == keTR_FAILED ) error = 1;
	index+=2;

	// AIN6  GND
 	outputCode = ((valuebuf[index] & 0x0f)<<8)| valuebuf[index+1];
	sensorVolt[index/2]= (float) outputCode * (float) 1/2048;	
	sprintf( voltStr, "%2.2f", sensorVolt[index/2]);
	wrLnBuffer( &resultPtr, voltStr, strlen(voltStr));
	//sout<<"Input signal AIN6, 5% error tolerate rate"<<endl;	
	//sout<<"expected 0V got "<<setprecision(3)<<sensorVolt[index/2]<<"V"<<endl;
	//result=compVolt(0, sensorVolt[index/2], 5.0);
	//sout<<endl;
	//if( result == keTR_FAILED ) error = 1;
	//LogMessage(sout, keDCLOG_ALL);
	return I2C_OK;
}

/*******************************
 * temp sensor
 *******************************/
int
CSCDibuDiagI2C::tempdiagTask(unsigned int nBucket){
	UINT32  data;
	csc::UINT32 valuebuf[3];
	csc::UINT32 outputCode, result ;
	float sensorTemp[2];
	char tempStr[10];
	result = I2C_OK;	
	// check if this is the star backplane	
   	//sout<< "******Testing Star BackPlane I2C TEMP SENSOR******"  << endl;
  	//LogMessage(sout, keDCLOG_ALL);
	setSpiI2CBpm(COMP_TEMP, bucketAdrArr[nBucket]);
	//disable the I2C core before setting the frequency
	setSpiI2CCtrl( I2CCORE_DISABLE );
	setSpiI2CClk( _100KHZ );
	//enable the I2C core for temp 
	setSpiI2CCtrl( I2CCORE_ENABLE );

	//startPoll(); /* wait for BUS arbitration ready */
	//select TEMP1 sensor 
	data = TEMP1_SENSOR_ADDR;
	result |= setSpiI2CTRX( data, WR_MODE |  START_BIT | WR_SLAVE);

	//set the pointer to the temp register
	data = TEMP_REG_ADDR;
	result |= setSpiI2CTRX( data, WR_MODE | WR_SLAVE);

	data =  TEMP1_SENSOR_ADDR | (1<<RD_WR_BIT);
	result |= setSpiI2CTRX( data, WR_MODE |  START_BIT | WR_SLAVE);

	result |= readSpiI2CBpmBuf( valuebuf, 2, 1 );
	if( result == I2C_OK ){
		outputCode = valuebuf[0]<<1 | valuebuf[1]>>7;
		sensorTemp[0] = ((float)outputCode) * (float)1/2;
		sprintf( tempStr, "%2.2fC", sensorTemp[0]);
	}else{
		sprintf( tempStr, "*FAILED*" );
	}
	wrLnBuffer( &resultPtr, tempStr, strlen(tempStr));
	//sout<<"Sensor 1 temperature= "<<setprecision(2)<<sensorTemp[0];
	//sout<<"C; Must be between 10.0C and 50.0C"<<endl;
	//if(( sensorTemp[0] < 10.0) || (sensorTemp[0] > 50.0 )){
	//sout<<"****Error:Invalid temperature sensor 1 reading"<<endl;
	//result = 1;
	//}
	result = I2C_OK;	
	//select TEMP2 sensor 
	data = TEMP2_SENSOR_ADDR;
	result |= setSpiI2CTRX( data, WR_MODE |  START_BIT | WR_SLAVE);

	//set the pointer to the temp register
	data = TEMP_REG_ADDR;
	result |= setSpiI2CTRX( data, WR_MODE | WR_SLAVE);

	data =  TEMP2_SENSOR_ADDR | (1<<RD_WR_BIT);
	result |= setSpiI2CTRX( data, WR_MODE |  START_BIT | WR_SLAVE);

	result |= readSpiI2CBpmBuf( valuebuf, 2, 1 );
	setSpiI2CCtrl( I2CCORE_DISABLE );
	if( result == I2C_OK ){
		outputCode = valuebuf[0]<<1 | valuebuf[1]>>7;
		sensorTemp[1] = ((float)outputCode) * (float)1/2;
		sprintf( tempStr, "%2.2fC", sensorTemp[1]);
	}else{
		sprintf( tempStr, "*FAILED*");
	}
	wrLnBuffer( &resultPtr, tempStr, strlen(tempStr));
	//sout<<"Sensor 2 temperature= "<<setprecision(2)<<sensorTemp[1];
	//sout<<"C; Must be between 10.0C and 50.0C"<<endl;
	//if(( sensorTemp[1] < 10.0) || (sensorTemp[1] > 50.0 )){
	//	sout<<"****Error:Invalid temperature sensor 2 reading"<<endl;
	//	result = 1;
	//}
	//LogMessage(sout, keDCLOG_ALL);
	return result;
}		

		
	
int
CSCDibuDiagI2C::runTest ( )
{
	int traceFlag =  keDCTRACE_VERBOSE | keDCTRACE_EXPANDED | 
	    keDCTRACE_MODERATE | keDCTRACE_TERSE    ; 
	//csc::UINT32   dibuBI_Rev;
	//csc::UINT32   regData;
	int nBucket;

	UINT32 result;

	string   brdType;
	string   btype;
	//char     slot[5];

	// Find DIBU card to Loop through all boards
	Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
	int module;
	translator.systemSlot2physicalCageSlot(CSCTHConfigMap::getInstance()->getConfigTable().begin()->first, module);
	int slotByModule(translator.systemSlot2physicalCageSlot(dibuRec[module].nSlot, module));
	if (slotByModule != 9) {
		Trace("This Test Runs On A Dibu In Slot 9 Only!!!!!!!!!  \n", traceFlag);
		return keTR_NONE;
	}


  //dibuBI_Rev = 0x0;
	//regData = 0x0;
	result =0;
	
   	//btype = "    ";
   	//sprintf(slot,   "s%-3lu", p_slot);
   	//brdType = btype + slot;   //build name
	diagPrintMgr( testTitleStr, PLAIN_TITLE );
	resultBuf = (char *)malloc( 200 );
	/* access all the bucket from module 0 */
	m_dibuCardImp = new DIBUCardImp(dibuRec[module].instInfoPtr, dibuRec[module].nSlot, "");
	for( nBucket=0; nBucket<4; nBucket++){
		if( dibuRec[nBucket].nSlot != 0xff ){
			char buckStr[5];
			memset( resultBuf, 0x20, 200);
			resultPtr = resultBuf;
			/* create the dibu card object */
			sprintf(buckStr,"%d", nBucket+1);
			wrLnBuffer( &resultPtr, buckStr, strlen( buckStr )); 
			result |= eepromTask(nBucket);
			result |= tempdiagTask(nBucket);
			result |= adcdiagTask(nBucket);
		/* put in the NULL terminator on the output string  */
			memset( resultPtr, 0, 1);	
			sout<<resultBuf<<endl;
			LogMessage(sout, keDCLOG_ALL);
		}
	}
	if( m_dibuCardImp){
		delete m_dibuCardImp;
		m_dibuCardImp = 0;
	}
	if( result == I2C_FAILED ){
		return  keTR_FAILED;
	}else{
		return keTR_PASSED;
	}
}

void
CSCDibuDiagI2C::registerTask()
{
 	Register("BPM I2C and Component Test",
          keTSKTYPE_DIAGNOSTICS,
          ((std::string(__FILE__) + std::string(__func__)).c_str()),
          "REV000",
          // description:
          "Verify I2C bus and the I2C component interfaces on DIBU card, the I2C components include temperature sensor, EEPROM and ADC device. ");

          DeclareTargetType(csc::keInstrumentType_DIBU);

}

int 
CSCDibuDiagI2C::runTask()
{
   int result(keTR_NONE);

   // Get Slot of the board being tested
   int iSlot(0);
   if(!GetTargetLocation(&iSlot))
   {
       Trace("No slot information provided.\n", keDCTRACE_ALL);
       return keTR_ABORTED;
   }
   Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
   int module;
   translator.systemSlot2physicalCageSlot(CSCTHConfigMap::getInstance()->getConfigTable().begin()->first, module);
   if (translator.systemSlot2physicalCageSlot(iSlot, module) != 9) {
      Trace( "This test will only run on the dibu target on Slot 9\n",
        keDCTRACE_ALL);
      return keTR_NONE;
   }
   //check if this is the star back plane 
   CSCTHConfigMap *pTHConfig = CSCTHConfigMap::getInstance();
   if( !pTHConfig->isStarBPM()){
      Trace("This test is only for Star Backplane.\n", keDCTRACE_ALL);   
      return keTR_NONE;
   }


   try {
      this->init();
      result = this->runTest();
   }   // try
   catch (CSCErrorException  &e)  {
     cerr << e.getMessage().c_str();
     cerr << e.getInternalMessage().c_str();
   }
   catch (exception  &e)  {
     cerr << e.what() << endl;
   }

   return(result);

}

