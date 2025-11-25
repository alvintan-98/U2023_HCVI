#include <iostream>
#include <sstream>
#include <string>
#include <stdlib.h>
#include <cmath>

#include <taskMultiWaveDiag.h>
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"

#include "TestIDRegistry_chk.h"
#include "PhxUtils.h"

static int autoIncr_mw = -10;
static int idStep_mw = -autoIncr_mw;
static double extra_wait = 0.002;

using namespace LTXC;
using namespace std;
using namespace csc;
using namespace CSC::DMD;

using namespace multiwave;
using namespace multiwave::alarm;
using namespace multiwave::cal;
using namespace multiwave::eeprom;


#if __SPI_BUS_TEST_
//Used only for SPI bus I/O testing which is currently not supported.


#include "registers/SDU.h"  //for SDU XDB info
using namespace LTXC::SDU::SEG1::SDU;

static const unsigned int I2C_CSR_NACKBITS = I2C_CSR_COL_ERR | I2C_CSR_NAK_ERR | I2C_CSR_NSI_ERR | I2C_CSR_RD_ERR | I2C_CSR_WR_ERR;
static const unsigned int I2C_CSR_SETUP_USR = I2C_CSR_SDA_DLY_WE | I2C_CSR_PORT_WE | 0x10 | I2C_CSR_SPEED_WE;
static const unsigned int I2C_INIT_USR = I2C_CSR_NACKBITS | I2C_CSR_SETUP_USR;  //Select user I2C bus.
static const unsigned int I2C_CTL_BITS = I2C_WR_RD_RST | I2C_WR_START | I2C_WR_STOP | I2C_WR_MODE | (1 << I2C_WR_SHFT_CNT_OFFSET);
#endif

/******************************************************************************
 *    Public wrapper functions
 *****************************************************************************/

void MultiWaveTestVersion::registerTask()
{
}

bool MultiWaveTestVersion::test()
{
//        signed int addOffset;
//	UINT32 data;
//	int hdr = 0, hdr2 = 0;

//	UINT32 boadVersion = inst()->getBoardVersion(sig());

//	cout << "Boadversion = " <<  boadVersion << endl;





	
	return result();
}





//////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////





void MultiWaveTestSupply::registerTask()
{
}

double calcLim( csc::UINT32  value, signed int sensor)
   {
        double factor;

	switch(sensor)
	{
		case   0:       factor = 0.33;	break;

		case   7:	factor = 0.33;	break;
		case   8:	factor = 0.33;	break;
		case   9:	factor = 0.33;	break;

		case   12:	factor = 0.33;	break;
		case   13:	factor = 0.5;	break;

		case   16:	factor = 0.33;	break;
		case   17:	factor = 0.33;	break;
		case   18:	factor = 0.33;	break;
		case   19:	factor = 0.33;	break;
		case   20:	factor = 0.33;	break;

		case   23:	factor = 0.33;	break;
		case   24:	factor = 0.5;	break;
		case   25:	factor = 0.5;	break;

		case   28:	factor = 0.33;	break;
		case   29:	factor = 0.5;	break;

		case   40:	factor = 0.33;	break;
		case   41:	factor = 0.5;	break;
		case   42:	factor = 0.33;	break;

		case   44:	factor = 0.33;	break;
		case   45:	factor = 0.33;	break;
		case   46:	factor = 0.33;	break;
		case   47:	factor = 0.33;	break;

		default:	factor = 1.0;
					break;
	};

	// ext b -> l

	signed int valueSigned = value << (32-12);
	valueSigned  = valueSigned >> (32-12);

	return ((double)valueSigned) / (factor * 204.8);
}




bool MultiWaveTestSupply::test()
{
	double voltage[48];
        UINT32 boardVersion = inst()->getBoardVersion(sig());
  	double limlow[48],limHigh[48], mid[48];
        csc::UINT32 data;
	signed int  addOffset=0;
	signed int fpgaVer;

	const char *testName = "Test Supply";
	if (!m_title)
	{
    	m_dlog->useRegistry(localRegistryMW);
    	m_dlog->DLogTestTitle(testName); 
	}
	setTestName(testName);
    int testId = 0;
    string strName = "supply voltage";
        if(boardVersion >=3 )
		addOffset=0x1000;

	inst()->writeReg(slot(), 0x34+addOffset, 0 ,0.0);
   	inst()->readReg(slot(), 0x34+addOffset, data, 0.0);
        fpgaVer=data&0xFF;

   signed int localSlot = DiagSupportLib::GetSlotNumber();

  if( boardVersion <=1 )
   {
      for(int i=0;i<32;i++)
   {

      voltage[i] = inst()->getSupplyMeas(sig(),i);
   }

      displayDcDataOSI(++testId,0,strName,"P5V0        ",U_V, 5.0 V,voltage[ 0 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P3V3_A      ",U_V, 3.3 V,voltage[ 1 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P3V3        ",U_V, 3.3 V,voltage[ 2 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P2V5        ",U_V, 2.5 V,voltage[ 3 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P1V8        ",U_V, 1.8 V,voltage[ 4 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P1V5        ",U_V, 1.5 V,voltage[ 5 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P1V2        ",U_V, 1.2 V,voltage[ 6 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N15V0 CH3   ",U_V, -15 V,voltage[ 8 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N15V0 CH4   ",U_V, -15 V,voltage[ 9 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N5V0 CH3    ",U_V, -5 V,voltage[ 10],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N5V0 CH4    ",U_V, -5 V,voltage[ 11],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N12V0 CH34  ",U_V, -12 V,voltage[ 12],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P15V0 CH34  ",U_V, 15 V,voltage[ 13],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P1V1 CH3    ",U_V, 1.1 V,voltage[ 14],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P1V1 CH4    ",U_V, 1.1 V,voltage[ 15],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P18V0       ",U_V, 18 V,voltage[ 16],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P15V5       ",U_V, 15.5 V,voltage[ 17],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N15V5       ",U_V, -15.5 V,voltage[ 18],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P12V0       ",U_V, 12 V,voltage[ 19],100,100,0,5 ,0,0,0,0,localSlot);
	  int tID__12V = testId;
          displayDcDataOSI(++testId,0,strName,"N9V6        ",U_V, -9.6 V,voltage[ 20],100,100,0,5 ,0,0,0,0,localSlot);
          displayDcDataOSI(++testId,0,strName,"P5V5        ",U_V, 5.5 V,voltage[ 21],100,100,0,5 ,0,0,0,0,localSlot);
          displayDcDataOSI(++testId,0,strName,"N5V5        ",U_V, -5.5 V,voltage[ 22],100,100,0,5 ,0,0,0,0,localSlot);
          displayDcDataOSI(tID__12V,0,strName,"P12V0       ",U_V, 12 V,voltage[ 23],100,100,0,5 ,0,0,0,0,localSlot);
          displayDcDataOSI(++testId,0,strName,"N15V0 CH1   ",U_V, -15 V,voltage[ 24],100,100,0,5 ,0,0,0,0,localSlot);
          displayDcDataOSI(++testId,0,strName,"N15V0 CH2   ",U_V, -15 V,voltage[ 25],100,100,0,5 ,0,0,0,0,localSlot);
          displayDcDataOSI(++testId,0,strName,"N5V0 CH1    ",U_V, -5 V,voltage[ 26],100,100,0,5 ,0,0,0,0,localSlot);
          displayDcDataOSI(++testId,0,strName,"N5V0 CH2    ",U_V, -5 V,voltage[ 27],100,100,0,5 ,0,0,0,0,localSlot);
          displayDcDataOSI(++testId,0,strName,"N12V0 CH12  ",U_V, -12 V,voltage[ 28],100,100,0,5 ,0,0,0,0,localSlot);
          displayDcDataOSI(++testId,0,strName,"P15V0 CH12  ",U_V, 15 V,voltage[ 29],100,100,0,5 ,0,0,0,0,localSlot);
          displayDcDataOSI(++testId,0,strName,"P1V1 CH1    ",U_V, 1.1 V,voltage[ 30],100,100,0,5 ,0,0,0,0,localSlot);
          displayDcDataOSI(++testId,0,strName,"P1V1 CH2    ",U_V, 1.1 V,voltage[ 31],100,100,0,5 ,0,0,0,0,localSlot);

   }


   else  if( boardVersion >=2 &&  boardVersion <=3)
   {
      for(int i=0;i<48;i++)
   {

      voltage[i] = inst()->getSupplyMeas(sig(),i);
   }
     if( fpgaVer <3)
     {
      testId = 100;
      displayDcDataOSI(++testId,0,strName,"P15V0 CH3   ",U_V, 15.0 V,voltage[ 0 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P4V0        ",U_V,  4.0 V,voltage[ 1 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P3V3        ",U_V,  3.3 V,voltage[ 2 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P2V5        ",U_V,  2.5 V,voltage[ 3 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P1V8        ",U_V,  1.8 V,voltage[ 4 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P1V5        ",U_V,  1.5 V,voltage[ 5 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P1V2        ",U_V, 1.25 V,voltage[ 6 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P18V0 CH34  ",U_V, 18.0 V,voltage[ 7 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N15V0 CH2   ",U_V,-15.0 V,voltage[ 8 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N15V0 CH3   ",U_V,-15.0 V,voltage[ 9 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N5V0 CH3    ",U_V, -5.0 V,voltage[ 10],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N5V0 CH4    ",U_V, -5.0 V,voltage[ 11],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N12V0 CH34  ",U_V,-12.0 V,voltage[ 12],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P15V0 CH34  ",U_V, 15.0 V,voltage[ 13],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P1V2 CH3    ",U_V,  1.2 V,voltage[ 14],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P1V2 CH4    ",U_V,  1.2 V,voltage[ 15],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P18V0 CH12  ",U_V, 18.0 V,voltage[ 16],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P15V0 CH4   ",U_V, 15.0 V,voltage[ 17],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N15V0 CH1   ",U_V,-15.0 V,voltage[ 18],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P15V0 CH1   ",U_V, 15.0 V,voltage[ 19],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P15V0 CH2   ",U_V, 15.0 V,voltage[ 20],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P5V0  CH12  ",U_V,  5.0 V,voltage[ 21],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P5V0  CH34  ",U_V,  5.0 V,voltage[ 22],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N15V0 CH4   ",U_V,-15.0 V,voltage[ 23],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N15V0 CH12  ",U_V,-15.0 V,voltage[ 24],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N15V0 CH34  ",U_V,-15.0 V,voltage[ 25],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N5V0 CH1    ",U_V, -5.0 V,voltage[ 26],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N5V0 CH2    ",U_V, -5.0 V,voltage[ 27],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N12V0 CH12  ",U_V,-12.0 V,voltage[ 28],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P15V0 CH12  ",U_V, 15.0 V,voltage[ 29],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P1V2 CH1    ",U_V,  1.2 V,voltage[ 30],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P1V2 CH2    ",U_V,  1.2 V,voltage[ 31],100,100,0,8 ,0,0,0,0,localSlot);

      displayDcDataOSI(++testId,0,strName,"P3V5 CH12    ",U_V,  3.5 V,voltage[ 32],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P3V5 CH34    ",U_V,  3.5 V,voltage[ 33],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P2V5A        ",U_V,  2.5 V,voltage[ 34],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N1V5 CH12    ",U_V, -1.5 V,voltage[ 35],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N1V5 CH34    ",U_V, -1.5 V,voltage[ 36],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P1V8RF DDS1  ",U_V,  1.8 V,voltage[ 37],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P1V8RF DDS2  ",U_V,  1.8 V,voltage[ 38],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P5V5         ",U_V,  5.5 V,voltage[ 39],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P15V5        ",U_V, 15.5 V,voltage[ 40],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(  testId,0,strName,"P15V5        ",U_V, 15.5 V,voltage[ 41],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P18V5        ",U_V, 18.5 V,voltage[ 42],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N5V5         ",U_V, -5.5 V,voltage[ 43],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N15V5 CH12   ",U_V,-15.5 V,voltage[ 44],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N15V5 CH34   ",U_V,-15.5 V,voltage[ 45],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N12V5        ",U_V,-12.5 V,voltage[ 46],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N15V5        ",U_V,-15.5 V,voltage[ 47],100,100,0,8 ,0,0,0,0,localSlot);
     }

   else
   {
      testId = 200;
      displayDcDataOSI(++testId,0,strName,"P12V0 CH3   ",U_V, 12.0 V,voltage[ 0 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P4V0        ",U_V,  4.0 V,voltage[ 1 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P3V3        ",U_V,  3.3 V,voltage[ 2 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P2V5        ",U_V,  2.5 V,voltage[ 3 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P1V8        ",U_V,  1.8 V,voltage[ 4 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P1V5        ",U_V,  1.5 V,voltage[ 5 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P1V2        ",U_V, 1.25 V,voltage[ 6 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P18V0 CH34  ",U_V, 18.0 V,voltage[ 7 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N12V0 CH2   ",U_V,-12.0 V,voltage[ 8 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N12V0 CH3   ",U_V,-12.0 V,voltage[ 9 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N5V0 CH3    ",U_V, -5.0 V,voltage[ 10],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N5V0 CH4    ",U_V, -5.0 V,voltage[ 11],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N12V0 CH34  ",U_V,-12.0 V,voltage[ 12],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P15V0 CH34  ",U_V, 15.0 V,voltage[ 13],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P1V2 CH3    ",U_V,  1.2 V,voltage[ 14],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P1V2 CH4    ",U_V,  1.2 V,voltage[ 15],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P18V0 CH12  ",U_V, 18.0 V,voltage[ 16],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P12V0 CH4   ",U_V, 12.0 V,voltage[ 17],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N12V0 CH1   ",U_V,-12.0 V,voltage[ 18],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P12V0 CH1   ",U_V, 12.0 V,voltage[ 19],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P12V0 CH2   ",U_V, 12.0 V,voltage[ 20],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P5V0  CH12  ",U_V,  5.0 V,voltage[ 21],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P5V0  CH34  ",U_V,  5.0 V,voltage[ 22],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N12V0 CH4   ",U_V,-12.0 V,voltage[ 23],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N15V0 CH12  ",U_V,-15.0 V,voltage[ 24],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N15V0 CH34  ",U_V,-15.0 V,voltage[ 25],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N5V0 CH1    ",U_V, -5.0 V,voltage[ 26],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N5V0 CH2    ",U_V, -5.0 V,voltage[ 27],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N12V0 CH12  ",U_V,-12.0 V,voltage[ 28],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P15V0 CH12  ",U_V, 15.0 V,voltage[ 29],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P1V2 CH1    ",U_V,  1.2 V,voltage[ 30],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P1V2 CH2    ",U_V,  1.2 V,voltage[ 31],100,100,0,8 ,0,0,0,0,localSlot);

      displayDcDataOSI(++testId,0,strName,"P3V5 CH12    ",U_V,  3.5 V,voltage[ 32],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P3V5 CH34    ",U_V,  3.5 V,voltage[ 33],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P2V5A        ",U_V,  2.5 V,voltage[ 34],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N1V5 CH12    ",U_V, -1.5 V,voltage[ 35],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N1V5 CH34    ",U_V, -1.5 V,voltage[ 36],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P1V8RF DDS1  ",U_V,  1.8 V,voltage[ 37],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P1V8RF DDS2  ",U_V,  1.8 V,voltage[ 38],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P5V5         ",U_V,  5.5 V,voltage[ 39],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P12V5        ",U_V, 12.5 V,voltage[ 40],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P15V5        ",U_V, 15.5 V,voltage[ 41],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P18V5        ",U_V, 18.5 V,voltage[ 42],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N5V5         ",U_V, -5.5 V,voltage[ 43],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N12V5 CH12   ",U_V,-12.5 V,voltage[ 44],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N12V5 CH34   ",U_V,-12.5 V,voltage[ 45],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N12V5        ",U_V,-12.5 V,voltage[ 46],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N15V5        ",U_V,-15.5 V,voltage[ 47],100,100,0,8 ,0,0,0,0,localSlot);

   }




   }

   else  if( boardVersion >=4)
   {
      for(int i=0;i<48;i++)
      {
         voltage[i] = inst()->getSupplyMeas(sig(),i);

         if( i<32)
         {
            inst()->readReg(slot(),0x1800+4*i,data,0.0);
            limlow[i]=    calcLim( data&0xFFF, i);
            limHigh[i]=    calcLim( (data>>12)&0xFFF, i);
	    mid[i]=(limHigh[i] + limlow[i])/2.0;
	 }
         else
         {
	   inst()->readReg(slot(),0x1600+4*(i-32),data,0.0);
           limlow[i]=    calcLim( data&0xFFF, i);
           limHigh[i]=    calcLim( (data>>12)&0xFFF, i);
	   mid[i]=(limHigh[i] + limlow[i])/2.0;
         }
       }
      testId = 300;
      int i=0;
      displayDcDataOSI(++testId,0,strName,"P12V0 CH3   ",U_V,  mid[i] ,voltage[ 0 ],100,100,0, ( mid[i]-limlow[i])/ mid[i]*100    ,0,0,0,0,localSlot); i++;
      displayDcDataOSI(++testId,0,strName,"P4V0        ",U_V,  mid[i],voltage[ 1 ],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"P3V3        ",U_V,  mid[i],voltage[ 2 ],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"P2V5        ",U_V,  mid[i],voltage[ 3 ],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"P1V8        ",U_V,  mid[i],voltage[ 4 ],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"P1V5        ",U_V,  mid[i],voltage[ 5 ],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"P1V2        ",U_V, mid[i],voltage[ 6 ],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"P18V0 CH34  ",U_V, mid[i],voltage[ 7 ],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"N12V0 CH2   ",U_V,-mid[i],voltage[ 8 ],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"N12V0 CH3   ",U_V,-mid[i]V,voltage[ 9 ],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"N5V0 CH3    ",U_V, -mid[i],voltage[ 10],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"N5V0 CH4    ",U_V, -mid[i],voltage[ 11],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"N12V0 CH34  ",U_V,-mid[i],voltage[ 12],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"P15V0 CH34  ",U_V, mid[i],voltage[ 13],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"P1V1 CH3    ",U_V,  mid[i],voltage[ 14],100,100,0,( mid[i]-limlow[i])/ mid[i]*100,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"P1V1 CH4    ",U_V,  mid[i],voltage[ 15],100,100,0,( mid[i]-limlow[i])/ mid[i]*100,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"P18V0 CH12  ",U_V, mid[i],voltage[ 16],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"P12V0 CH4   ",U_V, mid[i],voltage[ 17],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"N12V0 CH1   ",U_V,-mid[i],voltage[ 18],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"P12V0 CH1   ",U_V, mid[i],voltage[ 19],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"P12V0 CH2   ",U_V, mid[i],voltage[ 20],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"P5V0  CH12  ",U_V,  mid[i],voltage[ 21],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"P5V0  CH34  ",U_V,  mid[i],voltage[ 22],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"N12V0 CH4   ",U_V,-mid[i],voltage[ 23],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"N15V0 CH12  ",U_V,-mid[i],voltage[ 24],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"N15V0 CH34  ",U_V,-mid[i],voltage[ 25],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"N5V0 CH1    ",U_V, -mid[i],voltage[ 26],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"N5V0 CH2    ",U_V, -mid[i],voltage[ 27],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"N12V0 CH12  ",U_V,-mid[i],voltage[ 28],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"P15V0 CH12  ",U_V, mid[i],voltage[ 29],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"P1V1 CH1    ",U_V,  mid[i],voltage[ 30],100,100,0,( mid[i]-limlow[i])/ mid[i]*100,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"P1V1 CH2    ",U_V,  mid[i],voltage[ 31],100,100,0,( mid[i]-limlow[i])/ mid[i]*100,0,0,0,0,localSlot);i++;

      displayDcDataOSI(++testId,0,strName,"P3V5 CH12    ",U_V,  mid[i],voltage[ 32],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"P3V5 CH34    ",U_V,  mid[i],voltage[ 33],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"P2V5A        ",U_V,  mid[i],voltage[ 34],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"N1V5 CH12    ",U_V, -mid[i],voltage[ 35],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"N1V5 CH34    ",U_V, -mid[i],voltage[ 36],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"P1V8RF DDS1  ",U_V,  mid[i],voltage[ 37],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"P1V8RF DDS2  ",U_V,  mid[i],voltage[ 38],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"P5V5         ",U_V,  mid[i],voltage[ 39],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"P13V5        ",U_V, mid[i],voltage[ 40],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"P15V5        ",U_V, mid[i],voltage[ 41],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"P18V5        ",U_V, mid[i],voltage[ 42],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"N5V5         ",U_V, -mid[i],voltage[ 43],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"N12V5 CH12   ",U_V,-mid[i],voltage[ 44],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"N12V5 CH34   ",U_V,-mid[i],voltage[ 45],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"N12V5        ",U_V,-mid[i],voltage[ 46],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"N15V5        ",U_V,-mid[i],voltage[ 47],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;

   }
	return result();
}



//////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////





void MultiWaveTestFaultSupply::registerTask()
{
}


bool MultiWaveTestFaultSupply::test()
{
	const char *testName = "Fault Supply";
	if (!m_title)
	{
    	m_dlog->useRegistry(localRegistryMW);
    	m_dlog->DLogTestTitle(testName); 
	}
	setTestName(testName);
    int testId = 0;
	string strName = "supply voltage";
	double voltage[48];
        UINT32 boardVersion = inst()->getBoardVersion(sig());
  	double limlow[48],limHigh[48], mid[48];
        csc::UINT32 data;
	signed int  addOffset=0;
	signed int fpgaVer;
        signed int localSlot = DiagSupportLib::GetSlotNumber();


        if(boardVersion >=3 )
		addOffset=0x1000;

	inst()->writeReg(slot(),    0x34+addOffset,   0   ,0.0);
   	inst()->readReg(slot(),0x34+addOffset,data,0.0);
        fpgaVer=data&0xFF;




  if( boardVersion <=1 )
   {
      for(int i=0;i<32;i++)
   {

      voltage[i] = inst()->getSupplyStored(sig(),i);
   }

      displayDcDataOSI(++testId,0,strName,"P5V0        ",U_V, 5.0 V,voltage[ 0 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P3V3_A      ",U_V, 3.3 V,voltage[ 1 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P3V3        ",U_V, 3.3 V,voltage[ 2 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P2V5        ",U_V, 2.5 V,voltage[ 3 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P1V8        ",U_V, 1.8 V,voltage[ 4 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P1V5        ",U_V, 1.5 V,voltage[ 5 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P1V2        ",U_V, 1.2 V,voltage[ 6 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N15V0 CH3   ",U_V, -15 V,voltage[ 8 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N15V0 CH4   ",U_V, -15 V,voltage[ 9 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N5V0 CH3    ",U_V, -5 V,voltage[ 10],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N5V0 CH4    ",U_V, -5 V,voltage[ 11],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N12V0 CH34  ",U_V, -12 V,voltage[ 12],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P15V0 CH34  ",U_V, 15 V,voltage[ 13],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P1V1 CH3    ",U_V, 1.1 V,voltage[ 14],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P1V1 CH4    ",U_V, 1.1 V,voltage[ 15],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P18V0       ",U_V, 18 V,voltage[ 16],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P15V5       ",U_V, 15.5 V,voltage[ 17],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N15V5       ",U_V, -15.5 V,voltage[ 18],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P12V0       ",U_V, 12 V,voltage[ 19],100,100,0,5 ,0,0,0,0,localSlot);
      int tIDP12V0 = testId;
      displayDcDataOSI(++testId,0,strName,"N9V6        ",U_V, -9.6 V,voltage[ 20],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P5V5        ",U_V, 5.5 V,voltage[ 21],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N5V5        ",U_V, -5.5 V,voltage[ 22],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(tIDP12V0,0,strName,"P12V0       ",U_V, 12 V,voltage[ 23],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N15V0 CH1   ",U_V, -15 V,voltage[ 24],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N15V0 CH2   ",U_V, -15 V,voltage[ 25],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N5V0 CH1    ",U_V, -5 V,voltage[ 26],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N5V0 CH2    ",U_V, -5 V,voltage[ 27],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N12V0 CH12  ",U_V, -12 V,voltage[ 28],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P15V0 CH12  ",U_V, 15 V,voltage[ 29],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P1V1 CH1    ",U_V, 1.1 V,voltage[ 30],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P1V1 CH2    ",U_V, 1.1 V,voltage[ 31],100,100,0,5 ,0,0,0,0,localSlot);

   }


   else  if( boardVersion >=2 &&  boardVersion <=3)
   {
      for(int i=0;i<48;i++)
   {

      voltage[i] = inst()->getSupplyStored(sig(),i);
   }
     if( fpgaVer <3)
     {
      testId = 100;

      displayDcDataOSI(++testId,0,strName,"P15V0 CH3   ",U_V, 15.0 V,voltage[ 0 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P4V0        ",U_V,  4.0 V,voltage[ 1 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P3V3        ",U_V,  3.3 V,voltage[ 2 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P2V5        ",U_V,  2.5 V,voltage[ 3 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P1V8        ",U_V,  1.8 V,voltage[ 4 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P1V5        ",U_V,  1.5 V,voltage[ 5 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P1V2        ",U_V, 1.25 V,voltage[ 6 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P18V0 CH34  ",U_V, 18.0 V,voltage[ 7 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N15V0 CH2   ",U_V,-15.0 V,voltage[ 8 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N15V0 CH3   ",U_V,-15.0 V,voltage[ 9 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N5V0 CH3    ",U_V, -5.0 V,voltage[ 10],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N5V0 CH4    ",U_V, -5.0 V,voltage[ 11],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N12V0 CH34  ",U_V,-12.0 V,voltage[ 12],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P15V0 CH34  ",U_V, 15.0 V,voltage[ 13],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P1V2 CH3    ",U_V,  1.2 V,voltage[ 14],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P1V2 CH4    ",U_V,  1.2 V,voltage[ 15],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P18V0 CH12  ",U_V, 18.0 V,voltage[ 16],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P15V0 CH4   ",U_V, 15.0 V,voltage[ 17],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N15V0 CH1   ",U_V,-15.0 V,voltage[ 18],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P15V0 CH1   ",U_V, 15.0 V,voltage[ 19],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P15V0 CH2   ",U_V, 15.0 V,voltage[ 20],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P5V0  CH12  ",U_V,  5.0 V,voltage[ 21],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P5V0  CH34  ",U_V,  5.0 V,voltage[ 22],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N15V0 CH4   ",U_V,-15.0 V,voltage[ 23],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N15V0 CH12  ",U_V,-15.0 V,voltage[ 24],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N15V0 CH34  ",U_V,-15.0 V,voltage[ 25],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N5V0 CH1    ",U_V, -5.0 V,voltage[ 26],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N5V0 CH2    ",U_V, -5.0 V,voltage[ 27],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N12V0 CH12  ",U_V,-12.0 V,voltage[ 28],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P15V0 CH12  ",U_V, 15.0 V,voltage[ 29],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P1V2 CH1    ",U_V,  1.2 V,voltage[ 30],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P1V2 CH2    ",U_V,  1.2 V,voltage[ 31],100,100,0,8 ,0,0,0,0,localSlot);

      displayDcDataOSI(++testId,0,strName,"P3V5 CH12    ",U_V,  3.5 V,voltage[ 32],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P3V5 CH34    ",U_V,  3.5 V,voltage[ 33],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P2V5A        ",U_V,  2.5 V,voltage[ 34],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N1V5 CH12    ",U_V, -1.5 V,voltage[ 35],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N1V5 CH34    ",U_V, -1.5 V,voltage[ 36],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P1V8RF DDS1  ",U_V,  1.8 V,voltage[ 37],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P1V8RF DDS2  ",U_V,  1.8 V,voltage[ 38],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P5V5         ",U_V,  5.5 V,voltage[ 39],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P15V5        ",U_V, 15.5 V,voltage[ 40],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(  testId,0,strName,"P15V5        ",U_V, 15.5 V,voltage[ 41],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P18V5        ",U_V, 18.5 V,voltage[ 42],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N5V5         ",U_V, -5.5 V,voltage[ 43],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N15V5 CH12   ",U_V,-15.5 V,voltage[ 44],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N15V5 CH34   ",U_V,-15.5 V,voltage[ 45],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N12V5        ",U_V,-12.5 V,voltage[ 46],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N15V5        ",U_V,-15.5 V,voltage[ 47],100,100,0,8 ,0,0,0,0,localSlot);
     }

   else
   {
      testId = 200;
      displayDcDataOSI(++testId,0,strName,"P15V0 CH3   ",U_V, 12.0 V,voltage[ 0 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P4V0        ",U_V,  4.0 V,voltage[ 1 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P3V3        ",U_V,  3.3 V,voltage[ 2 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P2V5        ",U_V,  2.5 V,voltage[ 3 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P1V8        ",U_V,  1.8 V,voltage[ 4 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P1V5        ",U_V,  1.5 V,voltage[ 5 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P1V2        ",U_V, 1.25 V,voltage[ 6 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P18V0 CH34  ",U_V, 18.0 V,voltage[ 7 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N15V0 CH2   ",U_V,-12.0 V,voltage[ 8 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N15V0 CH3   ",U_V,-12.0 V,voltage[ 9 ],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N5V0 CH3    ",U_V, -5.0 V,voltage[ 10],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N5V0 CH4    ",U_V, -5.0 V,voltage[ 11],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N12V0 CH34  ",U_V,-12.0 V,voltage[ 12],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P15V0 CH34  ",U_V, 15.0 V,voltage[ 13],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P1V2 CH3    ",U_V,  1.2 V,voltage[ 14],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P1V2 CH4    ",U_V,  1.2 V,voltage[ 15],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P18V0 CH12  ",U_V, 18.0 V,voltage[ 16],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P15V0 CH4   ",U_V, 12.0 V,voltage[ 17],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N15V0 CH1   ",U_V,-12.0 V,voltage[ 18],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P15V0 CH1   ",U_V, 12.0 V,voltage[ 19],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P15V0 CH2   ",U_V, 12.0 V,voltage[ 20],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P5V0  CH12  ",U_V,  5.0 V,voltage[ 21],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P5V0  CH34  ",U_V,  5.0 V,voltage[ 22],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N15V0 CH4   ",U_V,-12.0 V,voltage[ 23],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N15V0 CH12  ",U_V,-15.0 V,voltage[ 24],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N15V0 CH34  ",U_V,-15.0 V,voltage[ 25],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N5V0 CH1    ",U_V, -5.0 V,voltage[ 26],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N5V0 CH2    ",U_V, -5.0 V,voltage[ 27],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N12V0 CH12  ",U_V,-12.0 V,voltage[ 28],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P15V0 CH12  ",U_V, 15.0 V,voltage[ 29],100,100,0,5 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P1V2 CH1    ",U_V,  1.2 V,voltage[ 30],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P1V2 CH2    ",U_V,  1.2 V,voltage[ 31],100,100,0,8 ,0,0,0,0,localSlot);

      displayDcDataOSI(++testId,0,strName,"P3V5 CH12    ",U_V,  3.5 V,voltage[ 32],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P3V5 CH34    ",U_V,  3.5 V,voltage[ 33],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P2V5A        ",U_V,  2.5 V,voltage[ 34],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N1V5 CH12    ",U_V, -1.5 V,voltage[ 35],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N1V5 CH34    ",U_V, -1.5 V,voltage[ 36],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P1V8RF DDS1  ",U_V,  1.8 V,voltage[ 37],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P1V8RF DDS2  ",U_V,  1.8 V,voltage[ 38],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P5V5         ",U_V,  5.5 V,voltage[ 39],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P12V5        ",U_V, 12.5 V,voltage[ 40],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P15V5        ",U_V, 15.5 V,voltage[ 41],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"P18V5        ",U_V, 18.5 V,voltage[ 42],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N5V5         ",U_V, -5.5 V,voltage[ 43],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N12V5 CH12   ",U_V,-12.5 V,voltage[ 44],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N12V5 CH34   ",U_V,-12.5 V,voltage[ 45],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N12V5        ",U_V,-12.5 V,voltage[ 46],100,100,0,8 ,0,0,0,0,localSlot);
      displayDcDataOSI(++testId,0,strName,"N15V5        ",U_V,-15.5 V,voltage[ 47],100,100,0,8 ,0,0,0,0,localSlot);

   }




   }

   else  if( boardVersion >=4)
   {
      for(int i=0;i<48;i++)
      {
         voltage[i] = inst()->getSupplyStored(sig(),i);

         if( i<32)
         {
            inst()->readReg(slot(),0x1800+4*i,data,0.0);
            limlow[i]=    calcLim( data&0xFFF, i);
            limHigh[i]=    calcLim( (data>>12)&0xFFF, i);
	    mid[i]=(limHigh[i] + limlow[i])/2.0;
	 }
         else
         {
	   inst()->readReg(slot(),0x1600+4*(i-32),data,0.0);
           limlow[i]=    calcLim( data&0xFFF, i);
           limHigh[i]=    calcLim( (data>>12)&0xFFF, i);
	   mid[i]=(limHigh[i] + limlow[i])/2.0;
         }
       }

     int i=0;
      testId = 300;
      displayDcDataOSI(++testId,0,strName,"P15V0 CH3   ",U_V,  mid[i] ,voltage[ 0 ],100,100,0, ( mid[i]-limlow[i])/ mid[i]*100    ,0,0,0,0,localSlot); i++;
      displayDcDataOSI(++testId,0,strName,"P4V0        ",U_V,  mid[i],voltage[ 1 ],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"P3V3        ",U_V,  mid[i],voltage[ 2 ],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"P2V5        ",U_V,  mid[i],voltage[ 3 ],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"P1V8        ",U_V,  mid[i],voltage[ 4 ],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"P1V5        ",U_V,  mid[i],voltage[ 5 ],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"P1V2        ",U_V, mid[i],voltage[ 6 ],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"P18V0 CH34  ",U_V, mid[i],voltage[ 7 ],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"N15V0 CH2   ",U_V,-mid[i],voltage[ 8 ],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"N15V0 CH3   ",U_V,-mid[i]V,voltage[ 9 ],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"N5V0 CH3    ",U_V, -mid[i],voltage[ 10],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"N5V0 CH4    ",U_V, -mid[i],voltage[ 11],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"N12V0 CH34  ",U_V,-mid[i],voltage[ 12],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"P15V0 CH34  ",U_V, mid[i],voltage[ 13],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"P1V2 CH3    ",U_V,  mid[i],voltage[ 14],100,100,0,( mid[i]-limlow[i])/ mid[i]*100,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"P1V2 CH4    ",U_V,  mid[i],voltage[ 15],100,100,0,( mid[i]-limlow[i])/ mid[i]*100,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"P18V0 CH12  ",U_V, mid[i],voltage[ 16],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"P15V0 CH4   ",U_V, mid[i],voltage[ 17],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"N15V0 CH1   ",U_V,-mid[i],voltage[ 18],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"P15V0 CH1   ",U_V, mid[i],voltage[ 19],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"P15V0 CH2   ",U_V, mid[i],voltage[ 20],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"P5V0  CH12  ",U_V,  mid[i],voltage[ 21],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"P5V0  CH34  ",U_V,  mid[i],voltage[ 22],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"N15V0 CH4   ",U_V,-mid[i],voltage[ 23],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"N15V0 CH12  ",U_V,-mid[i],voltage[ 24],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"N15V0 CH34  ",U_V,-mid[i],voltage[ 25],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"N5V0 CH1    ",U_V, -mid[i],voltage[ 26],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"N5V0 CH2    ",U_V, -mid[i],voltage[ 27],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"N12V0 CH12  ",U_V,-mid[i],voltage[ 28],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"P15V0 CH12  ",U_V, mid[i],voltage[ 29],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"P1V2 CH1    ",U_V,  mid[i],voltage[ 30],100,100,0,( mid[i]-limlow[i])/ mid[i]*100,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"P1V2 CH2    ",U_V,  mid[i],voltage[ 31],100,100,0,( mid[i]-limlow[i])/ mid[i]*100,0,0,0,0,localSlot);i++;

      displayDcDataOSI(++testId,0,strName,"P3V5 CH12    ",U_V,  mid[i],voltage[ 32],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"P3V5 CH34    ",U_V,  mid[i],voltage[ 33],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"P2V5A        ",U_V,  mid[i],voltage[ 34],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"N1V5 CH12    ",U_V, -mid[i],voltage[ 35],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"N1V5 CH34    ",U_V, -mid[i],voltage[ 36],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"P1V8RF DDS1  ",U_V,  mid[i],voltage[ 37],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"P1V8RF DDS2  ",U_V,  mid[i],voltage[ 38],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"P5V5         ",U_V,  mid[i],voltage[ 39],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"P15V5        ",U_V, mid[i],voltage[ 40],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"P15V5        ",U_V, mid[i],voltage[ 41],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"P18V5        ",U_V, mid[i],voltage[ 42],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"N5V5         ",U_V, -mid[i],voltage[ 43],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"N15V5 CH12   ",U_V,-mid[i],voltage[ 44],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"N15V5 CH34   ",U_V,-mid[i],voltage[ 45],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"N12V5        ",U_V,-mid[i],voltage[ 46],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;
      displayDcDataOSI(++testId,0,strName,"N15V5        ",U_V,-mid[i],voltage[ 47],100,100,0,( mid[i]-limlow[i])/ mid[i]*100 ,0,0,0,0,localSlot);i++;

      }
	return result();
}


//////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////






void MultiWaveSRAMTest::registerTask()
{
}

bool MultiWaveSRAMTest::test()
{

	// make randWave Vector

	// in this test testId is not changed.
	const char *testName = "Test SRAM";
	if (!m_title)
	{
    	m_dlog->useRegistry(localRegistryMW);
    	m_dlog->DLogTestTitle(testName); 
	}
	setTestName(testName);
    int testId = 0;
	unsigned int memSize = 0x100000; // 1024 * 1024
	double const m15Bit = 0x8000; // 1 << 15

	std::vector<double> randWaveVector;

	randWaveVector.resize(memSize);

	// fill with data

	time_t currTime;
	time(&currTime);
	struct tm gmtimeBuf;
	struct tm *time_data = gmtime_r(&currTime, &gmtimeBuf);
	unsigned int seed = time_data->tm_year * 200 + (time_data->tm_mon + 1) * 100 + time_data->tm_mday;

	for(unsigned int n = 0; n < memSize; n++)
	{
		randWaveVector[n]= ( 2.0 * rand_r(&seed) ) / (double)RAND_MAX -1.0;
	}

	randWaveVector[0]=1.0;
	randWaveVector[1]=-1.0;
	
	//
	
	DspWaveform *sramRandWave1 = new DspWaveform(memSize ,DspWaveform::wftRRect,"sramRandWave",&randWaveVector[0],NULL);

	// 
		
	//sramRandWave1->writeAwavFile("./sramRandWave.awav");
	
	CSCMultiWaveArbitraryWave  sramWave1("sramWave1_1M");
	sramWave1.setDspWaveform(sramRandWave1);
	sramWave1.setPath(HIGH_FREQUENCY);
	
	CSCMultiWaveArbitraryWave  sramWave2("sramWave2_1M");
	sramWave2.setDspWaveform(sramRandWave1);
	sramWave2.setPath(HIGH_FREQUENCY);
	
	// get memorysize for this channel
	
	unsigned int maxMemorySize  = inst()->memory()->getSizeOfMemory(sig());
		 
	displayDcDataOSI(testId,sig(),"SRAM test","mem size ",U_INT,1024*1024 ,maxMemorySize,100,0,0,100,0,0,0,0,DiagSupportLib::GetSlotNumber());
	
	// to multiwave memory
		
	inst()->memory()->loadWaveform(sig(),&sramWave1);
	inst()->memory()->loadWaveform(sig(),&sramWave2);
	
    // get per channel
	
	CH_LOOP;

		// from multiwave memory
	
		inst()->memory()->getWaveform(loopSignal,&sramWave1);
		inst()->memory()->getWaveform(loopSignal,&sramWave2);
		
		// check
		
		DspWaveform *uploadDspWaveForm = sramWave1.getDspWaveform();
		
		if(!uploadDspWaveForm)
		{
                   m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(),mw_chIdx,testId + 20 * idStep_mw,testName,"SRAMTest::test(): Error, get NULL from sramWave1.getDspWaveform();");
			return false;
		}
		
		double *upload = uploadDspWaveForm->getDoubleDataPtr();		
		signed int   fails = 0;
		for(unsigned int n=0;n<memSize;n++)
		{
			if( (fabs( upload[n] - randWaveVector[n]) > (1.0/m15Bit))  )
			{
				if(fails < 10)
				{
					std::stringstream	buff;
					buff << "SRAM fail @" << n << "   down : " <<  randWaveVector[n] << " up : " <<   upload[n] << endl;
					m_dlog->DLogTestMessage(0,buff.str().c_str());
				}
				fails++;
			}
		}
		
		displayDcDataOSI(testId + idStep_mw,mw_chIdx,"SRAM test","w/r wave1 data 1M W",U_INT,0 ,fails,0,0,0,1.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
		
		delete uploadDspWaveForm;
		
        // check
		
		uploadDspWaveForm = sramWave2.getDspWaveform();
		
		if(!uploadDspWaveForm)
		{
                   m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(),mw_chIdx,testId + 21 * idStep_mw,testName,"SRAMTest::test(): Error, get NULL from sramWave2.getDspWaveform();");
			return false;
		}
		
		upload = uploadDspWaveForm->getDoubleDataPtr();
		fails = 0;
		for(unsigned int n=0;n<memSize;n++)
		{
			if( (fabs( upload[n] - randWaveVector[n]) > (1.0/m15Bit))  )
			{
				if(fails < 10)
				{
					std::stringstream	buff;
					buff << "SRAM fail @" << n << "   down : " <<  randWaveVector[n] << " up : " <<   upload[n] << endl;
					m_dlog->DLogTestMessage(0,buff.str().c_str());
				}
				fails++;
			}
		}
		
		displayDcDataOSI(testId+2*idStep_mw,mw_chIdx,"SRAM test","w/r wave2 data 1M W",U_INT,0 ,fails,0,0,0,1.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
	
		delete uploadDspWaveForm;
		
	LOOP_END;
	
	inst()->memory()->removeWaveform(sig(),&sramWave1);
	inst()->memory()->removeWaveform(sig(),&sramWave2);
	
	delete sramRandWave1;
		
	return result();	
}









void MultiWaveTempSensor::registerTask()
{
}

bool MultiWaveTempSensor::test()
{
	double temp;
	const char *testName = "Test Temperatur Sensor";
	if (!m_title)
	{
   	 	m_dlog->useRegistry(localRegistryMW);
    	m_dlog->DLogTestTitle(testName); 
	}
	setTestName(testName);
    int testId = 0;
	
	temp=inst()->getTemperature(sig(),TEMPERATURE_SENSOR_1) ;
	displayDcDataOSI(testId,channel(),"Board temp","Temp @ CH4 HF DAC",U_deg_C,25.0 ,temp,100,0,55,0,0,0,0,1,DiagSupportLib::GetSlotNumber());

	temp=inst()->getTemperature(sig(),TEMPERATURE_SENSOR_2) ;
	displayDcDataOSI(testId + idStep_mw,channel(),"Board temp","Temp @ CH1/CH2 FPGA",U_deg_C,25.0 ,temp,100,0,65,0,0,0,0,1,DiagSupportLib::GetSlotNumber());

	temp=inst()->getTemperature(sig(),TEMPERATURE_SENSOR_3) ;
	displayDcDataOSI(testId + 2 * idStep_mw,channel(),"Board temp","Temp @ DC/DC conv",U_deg_C,25.0 ,temp,100,0,70,0,0,0,0,1,DiagSupportLib::GetSlotNumber());

	temp=inst()->getTemperature(sig(),TEMPERATURE_SENSOR_4) ;
	displayDcDataOSI(testId + 3 * idStep_mw,channel(),"Board temp","Temp @CH1 HF DAC",U_deg_C,25.0 ,temp,100,0,75,0,0,0,0,1,DiagSupportLib::GetSlotNumber());

	return( result() );

}




void MultiWaveEEPROMTest::registerTask()
{
}

bool MultiWaveEEPROMTest::test()
{
   signed int fail=0;
//   int hdr=0,hdr2=0;
   csc::UINT32 storeData[2048*4];
	const char *testName = "Test EEPROM";
	if (!m_title)
	{
    	m_dlog->useRegistry(localRegistryMW);
    	m_dlog->DLogTestTitle(testName); 
	}
	setTestName(testName);
    int testId = 0;

   for(unsigned int i=0; i < 2048;i++)   // store
   {
      inst()->eeprom()->read(sig(),i,storeData[i]);
   }

   csc::UINT32 adr    = 0;
   csc::UINT32 data   = 0;
   csc::UINT32 offset = 0;


   csc::UINT32 linearCount = 2048;

//   cout << "-- EEPROM linear test --" << endl;
   fail=0;
   for(adr = 0;adr < linearCount;adr++)
   {
      inst()->eeprom()->writeBufferd(sig(),adr + offset,adr + offset); 
   }

   inst()->eeprom()->flushBuffer(sig());

   for(adr = 0;adr < linearCount;adr++)
   {
      inst()->eeprom()->read(sig(),adr + offset,data);
      if( data != ( adr + offset ) ) fail++;

            
//          cout << "adr " << adr + offset << " = " << data << endl;
   }
   
   displayDcDataOSI(testId,channel(),"EEPROM test ","w/r eeprom linear",U_INT,0 ,fail,0,0,0,1.0,0,0,0,0,DiagSupportLib::GetSlotNumber());

   
   
   


//   cout << "-- EEPROM random test --" << endl;

   csc::UINT32	randomCount = 2048;
   csc::UINT32	randomAdr[randomCount];
   fail=0;

   time_t currTime;
   time(&currTime);
   struct tm gmtimeBuf;
   struct tm *time_data = gmtime_r(&currTime, &gmtimeBuf);
   unsigned int seed = time_data->tm_year * 200 + (time_data->tm_mon + 1) * 100 + time_data->tm_mday;

   for(csc::UINT32 i = 0;i < randomCount;i++)
   {
      randomAdr[i] = rand_r(&seed) & 0x7ff;				// fill with rands
   }

   for(csc::UINT32 i = 0;i < randomCount;i++)
   {
      inst()->eeprom()->writeBufferd(sig(),randomAdr[i],randomAdr[i]);	// write bufferd 
   }

   inst()->eeprom()->flushBuffer(sig());	// to eeprom

   for(csc::UINT32 i = 0;i < randomCount;i++)
   {
      inst()->eeprom()->read(sig(),randomAdr[i],data);					// read back 
      if( data != randomAdr[i] )
	 fail++;
   }
  
   displayDcDataOSI(testId + idStep_mw,channel(),"EEPROM test ","w/r eeprom random",U_INT,0 ,fail,0,0,0,1.0,0,0,0,0,DiagSupportLib::GetSlotNumber());

   
    
   // restore
   
   for(unsigned int i=0; i < 2048;i++)   // store
   {
      inst()->eeprom()->writeBufferd(sig(),i,storeData[i]);
   }
   
   inst()->eeprom()->flushBuffer(sig());	// to eeprom


   return( result());	
}

void MultiWaveClockLockingTest::registerTask()
{
}

bool MultiWaveClockLockingTest::test()
{
	 signed int mgtMult=4;
//	 signed int addOffset;
	 csc::UINT32 data;
	 signed int icVersion;

	const char *testName = "Test Clock locking";
	if (!m_title)
	{
    	m_dlog->useRegistry(localRegistryMW);
    	m_dlog->DLogTestTitle(testName); 
	}
	setTestName(testName);
    int testId = 0;
	
   csc::UINT32	boardVers = inst()->getBoardVersion(sig());



        inst()->writeReg(slot(),    0x40034,   0   ,0.0001);
        inst()->readReg( slot() ,   0x40034,   data,   0.0);
	icVersion =(data&0xFF);





      
   channelAlarmBits_t   alarmBits,alarmBitsGetStored,alarmBitsGetCurrent ;

   alarmBits.set(CLAMP_4P);
   alarmBits.set(CLAMP_4N);
   alarmBits.set(CLAMP_11P);
   alarmBits.set(CLAMP_11N);
   alarmBits.set(CLAMP_15P);
   alarmBits.set(CLAMP_15N);
   alarmBits.set(RAM_CLK_LSYNC);
   alarmBits.set(DDS_LSYNC);
   alarmBits.set(ADC_CLK_LSYNC);
   alarmBits.set(DAC_CLK_LSYNC);
   alarmBits.set(TRIGGER_STATUS_0);
   alarmBits.set(TRIGGER_STATUS_1);
   alarmBits.set(DATA_STATUS_0);
   alarmBits.set(DATA_STATUS_1);
   alarmBits.set(DAC_CLK_INT_LSYNC);
   
   // enable
   
    setChannel( allChannels() );	// enable all channels
   
   inst()->alarm()->clear(sig(),alarmBits);
   inst()->alarm()->enableStored(sig(),alarmBits);
   

   //
   
   inst()->alarm()->getStored(sig(),alarmBitsGetStored);
   
   /*if(alarmBits[DAC_CLK_INT_LSYNC])
     {
     }
   */
   
//   cout << CSCMultiWaveTypeAlarm::alarmBitsToString(alarmBitsGetStored) << endl;
   

   double frequ, frequMult;
   double maxFrequ, minFrequ, midFrequ;
   double    dfreq;
   string maxStr, minStr;
   double adcRamClk;
   double dacRamClk;
   
   bool localFail;
   
///////////////////////////////////////////////////////////////////////////////////
/////                         DDS lock test                       //////////////////////
///////////////////////////////////////////////////////////////////////////////////
      /*
      csc::UINT32 ch1Signal = (sig() & 0xff000000 ) |  0x1;
      csc::UINT32 ch2Signal = (sig() & 0xff000000 ) | 0x80;
                                                                */
      if( boardVers >=4)
      {
	 minFrequ = 350E6;
	 maxFrequ =390E6;
	 maxStr="390 MHz";
	 minStr="350 MHz";
	 frequMult = 10.0;
	 mgtMult = 10;
	 adcRamClk=175E6;
         dacRamClk = 250E6;
      }
      else if( boardVers >=3)
      {
	 minFrequ = 350E6;
	 maxFrequ =390E6;
	 maxStr="390 MHz";
	 minStr="350 MHz";
	 frequMult = 10.0;
	 mgtMult = 10;
	 if(icVersion >=3)
	 {
	   adcRamClk=175E6;
           dacRamClk = 250E6;
	   }
	   else
	   {
	   adcRamClk=150E6;
           dacRamClk = 225E6;
	   }
      }
      else if( boardVers >=2)
      {
	 minFrequ = 350E6;
	 maxFrequ =390E6;
	 maxStr="390 MHz";
	 minStr="350 MHz";
	 frequMult = 10.0;
	 mgtMult = 10;
	 adcRamClk=150E6;
         dacRamClk = 225E6;
      }
      else
      {
	 minFrequ = 500E6;
	 maxFrequ = 640E6;
	 maxStr="620 MHz";
	 minStr="540 MHz";
	 frequMult = 16.0;
	 mgtMult = 4;
	 adcRamClk=150E6;
         dacRamClk = 225E6;
      }

      dfreq = ( maxFrequ - minFrequ );
      frequ = minFrequ;
      midFrequ = 0.5*( maxFrequ + minFrequ );
         
      //------------------------------------------------------------------------------------      
      //--------------------------------- DDS setup ----------------------------------------
      //------------------------------------------------------------------------------------  

      inst()->dds()->powerUpRefClock(sig(),CLOCK_1,true);
      inst()->dds()->setRefFrequency(sig(),CLOCK_1,midFrequ);

      inst()->dds()->powerUpRefClock(sig(),CLOCK_2,true);
      inst()->dds()->setRefFrequency(sig(),CLOCK_2,midFrequ);


      //------------------------------------------------------------------------------------      
      //--------------------------------- check DDS1 lock range   ---------------------------
      //------------------------------------------------------------------------------------  

 
      // check max lock
      ML_BEGIN;
      inst()->dds()->setRefFrequency(sig(),CLOCK_1,maxFrequ);
      PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 100 ms );  
      inst()->alarm()->getCurrent(sig(),alarmBitsGetCurrent);
      localFail = displayDcDataOSI(testId,0,"DDS lock test ","DDS1 lock err @"+ maxStr,U_INT, 0 ,alarmBitsGetCurrent[DDS_LSYNC],0,0,0,20 ,0,0,0,0,DiagSupportLib::GetSlotNumber());
      ML_END(localFail);
      
	  testId += idStep_mw;;
      // check min lock
      ML_BEGIN;
      inst()->dds()->setRefFrequency(sig(),CLOCK_1,minFrequ);
      PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 100 ms );  
      inst()->alarm()->getCurrent(sig(),alarmBitsGetCurrent);
      localFail = displayDcDataOSI(testId,0,"DDS lock test ","DDS1 lock err @"+minStr,U_INT, 0 ,alarmBitsGetCurrent[DDS_LSYNC],0,0,0,20 ,0,0,0,0,DiagSupportLib::GetSlotNumber());
      ML_END(localFail);
 
      testId += idStep_mw;;
      ML_BEGIN;
      frequ = maxFrequ; 
      dfreq = ( 40E6* frequMult - maxFrequ );
 
      // search upper lock frequency 
      while ( dfreq > 0.1E6 && frequ <= maxFrequ )
      {
    
	 inst()->dds()->setRefFrequency(sig(),CLOCK_1,frequ);
	 PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 100 ms );  
	 inst()->alarm()->getCurrent(sig(),alarmBitsGetCurrent);

	 dfreq =     dfreq/2.0;

	 if ( alarmBitsGetCurrent[DDS_LSYNC] )
	    frequ -= dfreq;
	 else
	    frequ += dfreq;
      }
      inst()->dds()->setRefFrequency(sig(),CLOCK_1,midFrequ);
	  // spr141116 : max freq = 390MHz, but expected value is set to 370MHz to meet the Cpk value requirement.
	  //             The request in spr is UL=468MHz, LL=370MHz, the implementation is UL=468.5Mz, LL=370MHz
      localFail = displayDcDataOSI(testId,0,"DDS lock test ","DDS1 lock max frequ",U_MHz, 370E6 ,frequ,100,0,0,26.5 ,0,0,0,0,DiagSupportLib::GetSlotNumber());
      ML_END(localFail);


      testId += idStep_mw;;
      ML_BEGIN;
      frequ = minFrequ;        
      dfreq = ( midFrequ - minFrequ);
 
      // search upper lock frequency 
      while ( dfreq > 0.1E6 && frequ >= 315)
      {
	 inst()->dds()->setRefFrequency(sig(),CLOCK_1,frequ);
	 PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 100 ms );  
	 inst()->alarm()->getCurrent(sig(),alarmBitsGetCurrent);

	 dfreq =     dfreq/2.0;

	 if ( alarmBitsGetCurrent[DDS_LSYNC] )
	    frequ += dfreq;
	 else
	    frequ -= dfreq;
      }
      inst()->dds()->setRefFrequency(sig(),CLOCK_1,midFrequ);
	  // spr141116 : max freq = 350MHz, but expected value is set to 370MHz to meet the Cpk value requirement.
	  //             The request in spr is UL=350MHz, LL=280MHz, the implementation is UL=370MHz,  LL=280.016MHz
      localFail = displayDcDataOSI(testId,0,"DDS lock test ","DDS1 lock min frequ",U_MHz, 370E6 ,frequ,0,100,0,24.32 ,0,0,0,0,DiagSupportLib::GetSlotNumber());
      ML_END(localFail);

  
      //------------------------------------------------------------------------------------
      //--------------------------------- check DDS2 lock range   ---------------------------
      //------------------------------------------------------------------------------------


      // check max lock
      testId += idStep_mw;;
      ML_BEGIN;
       inst()->dds()->setRefFrequency(sig(),CLOCK_2,maxFrequ);
      PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 100 ms );  
      inst()->alarm()->getCurrent(sig(),alarmBitsGetCurrent);
      localFail = displayDcDataOSI(testId,3,"DDS lock test ","DDS2 lock err @"+ maxStr,U_INT, 0 ,alarmBitsGetCurrent[DDS_LSYNC],0,0,0,20 ,0,0,0,0,DiagSupportLib::GetSlotNumber());
      ML_END(localFail);

      testId += idStep_mw;;
      ML_BEGIN;
      inst()->dds()->setRefFrequency(sig(),CLOCK_2,minFrequ);
      PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 100 ms );  
      inst()->alarm()->getCurrent(sig(),alarmBitsGetCurrent);
      localFail = displayDcDataOSI(testId,3,"DDS lock test ","DDS2 lock err @"+minStr,U_INT, 0 ,alarmBitsGetCurrent[DDS_LSYNC],0,0,0,20 ,0,0,0,0,DiagSupportLib::GetSlotNumber());
      ML_END(localFail);


      testId += idStep_mw;;
      ML_BEGIN; 
      frequ = maxFrequ; 
      dfreq = ( 40E6* frequMult - maxFrequ );
 
      // search upper lock frequency 
      while ( dfreq > 0.1E6 && frequ <= maxFrequ )
      {
    
	 inst()->dds()->setRefFrequency(sig(),CLOCK_2,frequ);
	 PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 100 ms );  
	 inst()->alarm()->getCurrent(sig(),alarmBitsGetCurrent);

	 dfreq =     dfreq/2.0;

	 if ( alarmBitsGetCurrent[DDS_LSYNC] )
	    frequ -= dfreq;
	 else
	    frequ += dfreq;
      }
      inst()->dds()->setRefFrequency(sig(),CLOCK_2,midFrequ);
	  // spr141116 : max freq = 390MHz, but expected value is set to 370MHz to meet the Cpk value requirement.
	  //             The request in spr is UL=468MHz, LL=370MHz, the implementation is UL=468.5Mz, LL=370MHz
      localFail = displayDcDataOSI(testId,3,"DDS lock test ","DDS2 lock max frequ",U_MHz, 370E6 ,frequ,100,0,0,26.5 ,0,0,0,0,DiagSupportLib::GetSlotNumber());
      ML_END(localFail);


	testId += idStep_mw;;  
      ML_BEGIN;
      frequ = minFrequ; 
      dfreq = ( midFrequ - minFrequ);
 
      // search upper lock frequency 
      while ( dfreq > 0.1E6 && frequ >= 315)
      {
	 inst()->dds()->setRefFrequency(sig(),CLOCK_2,frequ);
	 PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 100 ms );  
	 inst()->alarm()->getCurrent(sig(),alarmBitsGetCurrent);

	 dfreq =     dfreq/2.0;

	 if ( alarmBitsGetCurrent[DDS_LSYNC] )
	    frequ += dfreq;
	 else
	    frequ -= dfreq;
      }
      inst()->dds()->setRefFrequency(sig(),CLOCK_2,midFrequ);
	  // spr141116 : max freq = 350MHz, but expected value is set to 370MHz to meet the Cpk value requirement.
	  //             The request in spr is UL=350MHz, LL=280MHz, the implementation is UL=370MHz,  LL=280.016MHz
      localFail = displayDcDataOSI(testId,3,"DDS lock test ","DDS2 lock min frequ",U_MHz, 370E6 ,frequ,0,100,0,24.32 ,0,0,0,0,DiagSupportLib::GetSlotNumber());
      ML_END(localFail);
   
///////////////////////////////////////////////////////////////////////////////////
/////                         MGT test                       //////////////////////
///////////////////////////////////////////////////////////////////////////////////
	 double dacFrequ, dacParFrequ, dacRamFrequ;
	 double measWindow;
   
	 measWindow = 0.1;  // 0.1 s 
   
	  setChannel( allAwgChannels() );	// enable awg channels
	 
	 inst()->setMeasDacClk(sig(),measWindow );
	 inst()->setMeasDacParClk(sig(),measWindow );
	 inst()->memory()->setMeasRamDataClk(sig(),measWindow );

	 setChannel( allAcpChannels() );	// enable acp channels
	 
	 inst()->setMeasAdcClk(sig(),measWindow );
	 inst()->setMeasAdcParClk(sig(),measWindow );
	 inst()->memory()->setMeasRamDataClk(sig(),measWindow );

         setChannel( allChannels() );	// enable all channels
	 testId += idStep_mw;;
	 int testID2 = testId + idStep_mw;
	 ML_BEGIN;
	 localFail = false;	 
	 inst()->dds()->setRefFrequency(sig(),CLOCK_2,midFrequ);
	 inst()->dds()->setRefFrequency(sig(),CLOCK_1,maxFrequ);
	 inst()->awg()->clock()->setClockDivider(sig(),CLOCK_1,50 );    ////   527 MHz *4 = 2.108 GB  / 20 = 105.4 MHz Fs  
	 inst()->awg()->clock()->setClockEnable(sig(),true);  		

	 PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), measWindow*2 );  

	 AWG_LOOP
	    inst()->measDacParClk(loopSignal,dacParFrequ );
         localFail += displayDcDataOSI(testId,mw_chIdx,"PCLK @"+maxStr,"DAC clk      @DDS1="+maxStr,U_MHz, maxFrequ*mgtMult /32.0  ,(double)dacParFrequ/measWindow   ,100,100,0,0.001 ,0,0,0,0,DiagSupportLib::GetSlotNumber());
	 LOOP_END
 
	 ACP_LOOP//( sig())
	    inst()->measAdcParClk(loopSignal,dacParFrequ );
         localFail += displayDcDataOSI(testID2,mw_chIdx,"PCLK @"+maxStr,"ADC clk      @DDS1="+maxStr,U_MHz, maxFrequ*mgtMult /32.0  ,(double)dacParFrequ/measWindow   ,100,100,0,0.001 ,0,0,0,0,DiagSupportLib::GetSlotNumber());
	 LOOP_END
	 ML_END(localFail);
   
	 testId = testID2 + idStep_mw;;
	 testID2 = testId + idStep_mw;;
	 ML_BEGIN;	 
	 localFail = false;	 
	 inst()->dds()->setRefFrequency(sig(),CLOCK_1,minFrequ);

	 PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), measWindow*2 );  

	 AWG_LOOP
	    inst()->measDacParClk(loopSignal,dacParFrequ );
         localFail += displayDcDataOSI(testId,mw_chIdx,"PCLK @"+minStr,"DAC clk      @DDS1="+minStr,U_MHz, minFrequ*mgtMult /32.0  ,(double)dacParFrequ/measWindow   ,100,100,0,0.001 ,0,0,0,0,DiagSupportLib::GetSlotNumber());
	 LOOP_END
 
   
	 ACP_LOOP//( sig())
	    inst()->measAdcParClk(loopSignal,dacParFrequ );
         localFail += displayDcDataOSI(testID2,mw_chIdx,"PCLK @"+minStr,"ADC clk      @DDS1="+minStr,U_MHz, minFrequ*mgtMult /32.0  ,(double)dacParFrequ/measWindow   ,100,100,0,0.001 ,0,0,0,0,DiagSupportLib::GetSlotNumber());
	 LOOP_END
 	 ML_END(localFail);
 
  

   
///////////////////////////////////////////////////////////////////////////////////
/////                         RAM clock                      //////////////////////
///////////////////////////////////////////////////////////////////////////////////


	 testId = testID2 + idStep_mw;;
	 testID2 = testId + idStep_mw;;
	 ML_BEGIN;	 
	 localFail = false;	 
	 
	 inst()->awg()->clock()->setClockDivider(sig(),CLOCK_1,50);    ////   527 MHz *4 = 2.108 GB  / 20 = 105.4 MHz Fs  
	 inst()->awg()->clock()->setClockEnable(sig(),true);

	 PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), measWindow*2 );

	 AWG_LOOP
	    inst()->memory()->measRamDataClk(loopSignal,dacRamFrequ );
         localFail += displayDcDataOSI(testId,mw_chIdx,"SRAM clock","DAC Ram frequ       ",U_MHz,dacRamClk ,(double)dacRamFrequ/measWindow,100,100,0,0.001 ,0,0,0,0,DiagSupportLib::GetSlotNumber());
	 LOOP_END

	 ACP_LOOP//( sig())
	    inst()->memory()->measRamDataClk(loopSignal,dacRamFrequ );
         localFail += displayDcDataOSI(testID2,mw_chIdx,"SRAM clock","ADC Ram frequ       ",U_MHz, adcRamClk ,(double)dacRamFrequ/measWindow,100,100,0,0.001 ,0,0,0,0,DiagSupportLib::GetSlotNumber());
	 LOOP_END
 	 ML_END(localFail);


          

///////////////////////////////////////////////////////////////////////////////////
/////                         DAC clock   DDS1=maxclock      //////////////////////
///////////////////////////////////////////////////////////////////////////////////
   
	 testId = testID2 + idStep_mw;;
	 testID2 = testId + idStep_mw;;
	 ML_BEGIN;	 
	 localFail = false;	 
	 
	 inst()->dds()->setRefFrequency(sig(),CLOCK_2,midFrequ);
	 inst()->dds()->setRefFrequency(sig(),CLOCK_1,maxFrequ);
	 inst()->clock()->setClockDivider(sig(),CLOCK_1,50);    ////   527 MHz *4 = 2.108 GB  / 20 = 105.4 MHz Fs  
	 inst()->clock()->setClockEnable(sig(),true);  		
  
	 PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), measWindow*2 );  
   
	 AWG_LOOP
	    inst()->measDacClk(loopSignal,dacFrequ );
         localFail += displayDcDataOSI(testId,mw_chIdx,"CLK @"+maxStr,"DAC clk      @DDS1="+maxStr,U_MHz, maxFrequ*mgtMult /50.0  ,(double)dacFrequ/measWindow   ,100,100,0,0.001 ,0,0,0,0,DiagSupportLib::GetSlotNumber());
	 LOOP_END

      	 ACP_LOOP//( sig())
	    inst()->measAdcClk(loopSignal,dacFrequ );
         localFail += displayDcDataOSI(testID2,mw_chIdx,"ADC @"+maxStr,"ADC clk      @DDS1="+maxStr,U_MHz, maxFrequ*mgtMult /50.0     ,(double)dacFrequ/measWindow   ,100,100,0,0.001 ,0,0,0,0,DiagSupportLib::GetSlotNumber());
	 LOOP_END
 	 ML_END(localFail);
  
         
         
///////////////////////////////////////////////////////////////////////////////////
/////                         DAC clock   DDS2=maxclock      //////////////////////
///////////////////////////////////////////////////////////////////////////////////
    
      	 inst()->dds()->setRefFrequency(sig(),CLOCK_2,maxFrequ);
	 inst()->dds()->setRefFrequency(sig(),CLOCK_1,midFrequ);
	 inst()->clock()->setClockDivider(sig(),CLOCK_2,50);    ////   527 MHz *4 = 2.108 GB  / 20 = 105.4 MHz Fs  
	 inst()->clock()->setClockEnable(sig(),true);  		
         
	 PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), measWindow*2 );  
   
	 testId = testID2 + idStep_mw;;
	 testID2 = testId + idStep_mw;;
	 ML_BEGIN;	 
	 localFail = false;	 
   
	 AWG_LOOP
	    inst()->measDacClk(loopSignal,dacFrequ );
         localFail += displayDcDataOSI(testId,mw_chIdx,"DAC @"+maxStr,"DAC clk      @DDS2="+maxStr,U_MHz, maxFrequ*mgtMult /50.0  ,(double)dacFrequ/measWindow   ,100,100,0,0.001 ,0,0,0,0,DiagSupportLib::GetSlotNumber());
	 LOOP_END
        
      	 ACP_LOOP//( sig())
	    inst()->measAdcClk(loopSignal,dacFrequ );
         localFail += displayDcDataOSI(testID2,mw_chIdx,"ADC @"+maxStr,"ADC clk      @DDS2="+maxStr,U_MHz, maxFrequ*mgtMult /50.0     ,(double)dacFrequ/measWindow   ,100,100,0,0.001 ,0,0,0,0,DiagSupportLib::GetSlotNumber());
	 LOOP_END
 	 ML_END(localFail);

         
           
         
///////////////////////////////////////////////////////////////////////////////////
/////                         DAC clock   DDS1=minclock      //////////////////////
///////////////////////////////////////////////////////////////////////////////////
    
	 testId = testID2 + idStep_mw;;
	 testID2 = testId + idStep_mw;;
	 ML_BEGIN;	 
	 localFail = false;	 
	 
	 inst()->dds()->setRefFrequency(sig(),CLOCK_1,minFrequ);
	 inst()->dds()->setRefFrequency(sig(),CLOCK_2,midFrequ);
	 inst()->clock()->setClockDivider(sig(),CLOCK_1,50);    ////   527 MHz *4 = 2.108 GB  / 20 = 105.4 MHz Fs  
	 inst()->clock()->setClockEnable(sig(),true);  		

	 PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), measWindow*2 );  
   
	 AWG_LOOP
	    inst()->measDacClk(loopSignal,dacFrequ );
         localFail += displayDcDataOSI(testId,mw_chIdx,"CLK @"+minStr,"DAC clk      @DDS1="+minStr,U_MHz, minFrequ*mgtMult /50.0  ,(double)dacFrequ/measWindow   ,100,100,0,0.001 ,0,0,0,0,DiagSupportLib::GetSlotNumber());
	 LOOP_END
   
	    ACP_LOOP//( sig())
	    inst()->measAdcClk(loopSignal,dacFrequ );
         localFail += displayDcDataOSI(testID2,mw_chIdx,"ADC @"+minStr,"ADC clk      @DDS1="+minStr,U_MHz, minFrequ*mgtMult /50.0  ,(double)dacFrequ/measWindow   ,100,100,0,0.001 ,0,0,0,0,DiagSupportLib::GetSlotNumber());
	 LOOP_END
 	 ML_END(localFail);
 

///////////////////////////////////////////////////////////////////////////////////
/////                         DAC clock   DDS2=minclock      //////////////////////
///////////////////////////////////////////////////////////////////////////////////
    
	 testId = testID2 + idStep_mw;;
	 testID2 = testId + idStep_mw;;
	 ML_BEGIN;	 
	 localFail = false;	 

	 inst()->dds()->setRefFrequency(sig(),CLOCK_1,midFrequ);
	 inst()->dds()->setRefFrequency(sig(),CLOCK_2,minFrequ);
	 inst()->clock()->setClockDivider(sig(),CLOCK_2,50);    ////   527 MHz *4 = 2.108 GB  / 20 = 105.4 MHz Fs  
	 inst()->clock()->setClockEnable(sig(),true);  		
  	 PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), measWindow*2 );  
   
	 AWG_LOOP
	    inst()->measDacClk(loopSignal,dacFrequ );
         localFail += displayDcDataOSI(testId,mw_chIdx,"DAC @"+minStr,"DAC clk      @DDS2="+minStr,U_MHz, minFrequ*mgtMult /50.0  ,(double)dacFrequ/measWindow   ,100,100,0,0.001 ,0,0,0,0,DiagSupportLib::GetSlotNumber());
	 LOOP_END
   
	    ACP_LOOP//( sig())
	    inst()->measAdcClk(loopSignal,dacFrequ );
         localFail += displayDcDataOSI(testID2,mw_chIdx,"ADC @"+minStr,"ADC clk      @DDS2="+minStr,U_MHz, minFrequ*mgtMult /50.0  ,(double)dacFrequ/measWindow   ,100,100,0,0.001 ,0,0,0,0,DiagSupportLib::GetSlotNumber());
	 LOOP_END
 	 ML_END(localFail);
       
      return( result() );	
}	






////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////           MultiWavePMUNormalTest           ////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


void MultiWavePMUNormalTest::registerTask()
{
}


void MultiWavePMUNormalTest::UpdateCharParams()
{
   DiagSupportLib::GetCharParameter("BREAK", m_breakEnablePar);
}

bool MultiWavePMUNormalTest::test()
{
	const char *testName = "Test PMU Diag";
	if (!m_title)
	{
    	m_dlog->useRegistry(localRegistryMW);
    	m_dlog->DLogTestTitle(testName); 
	}
	setTestName(testName);
    int testId = 0;
    int main_testId = 0;
    int ml_testId = 0;
    int chan_testId = 0;

//   double   pFSvoltage,nFSvoltage, current, pmuMeas;
   double   currRanges[]={25.0 mA , 2.0 mA , 200.0 uA,20 uA,2 uA};
//   signed int     calMuxReg[]={0x8, 0x9, 0xA,0xB,0xC};
   signed int  n,mult;
   double   fset,pClamp,nClamp;
   //UINT32 boadVersion = inst()->getBoardVersion(sig());
   
   
   multiwave::cal::sense_t calSense[]={multiwave::cal::CAL_PMU_DAC1_SENSE, multiwave::cal::CAL_PMU_ADC1_SENSE,
				       multiwave::cal::CAL_PMU_DAC2_SENSE, multiwave::cal::CAL_PMU_ADC2_SENSE,
				       multiwave::cal::CAL_PMU_DAC3_SENSE,multiwave::cal::CAL_PMU_ADC3_SENSE, 
				       multiwave::cal::CAL_PMU_DAC4_SENSE, multiwave::cal::CAL_PMU_ADC4_SENSE,
				       multiwave::cal::CAL_OPEN};  

   bool breakEnable = false;
   char breakMessageSrt[2000];
   char breakMessageTest[2000];
   char breakMessageLine[2000];
   char breakMessageSetup[2000];
   char breakMessageResults[2000];
   char breakMessageConnection[2000];
	
   DiagSupportLib::GetCharParameter("BREAK", m_breakEnablePar);

   if(m_breakEnablePar)
   {
	  breakEnable =true;
   }

// disconnect everything
   
 
   CSCMultiWaveTypePmu *pmu;
   CSCMultiWaveTypeMux *mux;

//   bool  useDMM=false;
//   double dmmVal;
   double min,max,mean;

   pmu = inst()->pmu();
   mux = inst()->mux();
   mux->connect(sig()  , CAL_BUS , MUX_DISCONNECT);
   mux->connect(sig()  , PMU_PATH , MUX_DISCONNECT);

   mult = 100;
   pClamp=15.0 V;
   nClamp = -5.0 V;

   n=0;
   pmu->setVForce(sig(),0 V,14 V);
   pmu->setIForce(sig(),0 mA,currRanges[n] );  // dummy to setup current ranges
   pmu->setForceMode(sig(),VFVM );
   //pmu->setMeasModeV(sig(),15 V);
    pmu->setMultiple(sig(), 100 );
//   pmu->setVClamp(sig(),15, -5) ;
   pmu->setVClampPositive(sig(),15 V) ;
   pmu->setVClampNegative(sig(),- 5 V) ;
   pmu->setVMeasRange(sig(),11,-4);


//////////////////////////////////////////////////////////////////////////////////////////////////////////
   mux->connect(sig()  , GND_SENSE , MUX_INTERN);
   mux->connect(sig()  , PMU_PATH , MUX_SINGLE_P);

   pmu->linkFS(sig(),  true );
   pmu->turnOn(sig());

   double results[8];
 
   double offsetError, rangeError ;
   bool localFail;
   

   sprintf(breakMessageConnection,"Connection: PMU -> SINGLE_P, GNDsense -> AGND\n");
   sprintf(breakMessageLine,      "________________________________________________________________________________\n");

   ml_testId = main_testId;
   ML_BEGIN;	 
   localFail = false;	 
   offsetError = 5 mV;
   rangeError  = 0.1;
   fset = -4;
   sprintf(breakMessageTest,"PMU R=15V meas@-4V\n");
   pmu->setVForce(sig(),fset,14 V);
   //if( useDMM){usbVm()->setVoltRng(5 );}
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );
   pmu->trigger(sig());
   chan_testId = ml_testId;
   CH_LOOP;
   testId = chan_testId;
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   localFail += displayDcDataOSI(testId,mw_chIdx,"PMU FV/MV","R=15V meas@-4V",U_V,fset,results[mw_chIdx],100,100,offsetError,rangeError,0,0,0,0,DiagSupportLib::GetSlotNumber());
  // if( useDMM){usbVm()->readMeter(dmmVal);}
   LOOP_END;
   if( breakEnable )
   {
     sprintf(breakMessageSetup,  "Setup     :\tPMU:FV -4V , MV\n");
     sprintf(breakMessageResults,"Results   :\t%f,%f,%f,%f,%f,%f,%f,%f",results[0],results[1],results[2],results[3],results[4],results[5],results[6],results[7]);
     snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
     if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
   }
   ML_END(localFail);
	 
   ml_testId = main_testId + (2 * idStep_mw);	
   ML_BEGIN;	 
   localFail = false;	 
   fset = 0;
   sprintf(breakMessageTest,"PMU R=15V meas@0V\n");
   pmu->setVForce(sig(),fset,14 V);
   //if( useDMM){usbVm()->setVoltRng( 1 );}
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );
   pmu->trigger(sig());
   chan_testId = ml_testId;
   CH_LOOP;
   testId = chan_testId;
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   localFail += displayDcDataOSI(testId,mw_chIdx,"PMU FV/MV","R=15V meas@ 0V",U_V,fset,results[mw_chIdx],100,100,offsetError,rangeError,0,0,0,0,DiagSupportLib::GetSlotNumber());
    // if( useDMM){usbVm()->readMeter(dmmVal);}
   LOOP_END;
   if( breakEnable )
   {
     sprintf(breakMessageSetup,  "Setup     :\tPMU:FV 0V , MV\n");
     sprintf(breakMessageResults,"Results   :\t%f,%f,%f,%f,%f,%f,%f,%f",results[0],results[1],results[2],results[3],results[4],results[5],results[6],results[7]);
     snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
     if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
   }
   ML_END(localFail);

   ml_testId = main_testId + (4 * idStep_mw);	
   ML_BEGIN;	 
   localFail = false;	 
   fset = 5;
   //if( useDMM){usbVm()->setVoltRng( 6 );}
   pmu->setVForce(sig(),fset,14 V);
   sprintf(breakMessageTest,"PMU R=15V meas@5V\n");
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );
   pmu->trigger(sig());
   chan_testId = ml_testId;
   CH_LOOP;
   testId = chan_testId;
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   localFail += displayDcDataOSI(testId,mw_chIdx,"PMU FV/MV","R=15V meas@ 5V",U_V,fset,results[mw_chIdx],100,100,offsetError,rangeError,0,0,0,0,DiagSupportLib::GetSlotNumber());
//   if( useDMM){usbVm()->readMeter(dmmVal);}
   LOOP_END;
   if( breakEnable )
   {
     sprintf(breakMessageSetup,  "Setup     :\tPMU:FV 5V , MV\n");
     sprintf(breakMessageResults,"Results   :\t%f,%f,%f,%f,%f,%f,%f,%f",results[0],results[1],results[2],results[3],results[4],results[5],results[6],results[7]);
     snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
     if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
   }
   ML_END(localFail);

   ml_testId = main_testId + (6 * idStep_mw);	
   ML_BEGIN;	 
   localFail = false;	 
   fset = 10;
   //if( useDMM){usbVm()->setVoltRng(11 );}
   sprintf(breakMessageTest,"PMU R=15V meas@10V\n");
   pmu->setVForce(sig(),fset,14 V);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );
   pmu->trigger(sig());
   chan_testId = ml_testId;
   CH_LOOP;
   testId = chan_testId;
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   localFail += displayDcDataOSI(testId,mw_chIdx,"PMU FV/MV","R=15V meas@10V",U_V,fset,results[mw_chIdx],100,100,offsetError,rangeError,0,0,0,0,DiagSupportLib::GetSlotNumber());
   //  if( useDMM){usbVm()->readMeter(dmmVal);}
   LOOP_END;
   if( breakEnable )
   {
     sprintf(breakMessageSetup,  "Setup     :\tPMU:FV 10V , MV\n");
     sprintf(breakMessageResults,"Results   :\t%f,%f,%f,%f,%f,%f,%f,%f",results[0],results[1],results[2],results[3],results[4],results[5],results[6],results[7]);
     snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
     if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
   }
   ML_END(localFail);

   ml_testId = main_testId + (8 * idStep_mw);	
   ML_BEGIN;	 
   localFail = false;	 
   fset = 14;
   //if( useDMM){usbVm()->setVoltRng(15);}
   sprintf(breakMessageTest,"PMU R=15V meas@14V\n");
   pmu->setVForce(sig(),fset,14 V);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );
   pmu->trigger(sig());
   chan_testId = ml_testId;
   CH_LOOP;
   testId = chan_testId;
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   localFail += displayDcDataOSI(testId,mw_chIdx,"PMU FV/MV","R=15V meas@14V",U_V,fset,results[mw_chIdx],100,100,offsetError,rangeError,0,0,0,0,DiagSupportLib::GetSlotNumber());
   //  if( useDMM){usbVm()->readMeter(dmmVal);}
   LOOP_END;
   if( breakEnable )
   {
     sprintf(breakMessageSetup,  "Setup     :\tPMU:FV 14V , MV\n");
     sprintf(breakMessageResults,"Results   :\t%f,%f,%f,%f,%f,%f,%f,%f",results[0],results[1],results[2],results[3],results[4],results[5],results[6],results[7]);
     snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
     if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
   }
   ML_END(localFail);

   //if( cal)
   if(localFail)
   {
      pmu->writeCalDataToEeprom(sig());
   }

   //////////////////////////////////////////    clamp test     /////////////////////////////////////

   double clampP, clampN;
   sprintf(breakMessageTest,"PMU Pclamp @14V\n");
   sprintf(breakMessageConnection,"Connection: PMU -> SINGLE_P, GNDsense -> AGND\n");

   clampP=14;
   clampN=-4;

   pmu->setIForce(sig(),2 mA,2 mA );  // dummy to setup current ranges
   pmu->setForceMode(sig(),IFVM );
   pmu->setVClampPositive(sig(),15 V) ;
   pmu->setVClampNegative(sig(),-5 V) ;


   ml_testId = main_testId + (10 * idStep_mw);	
   ML_BEGIN;	 
   localFail = false;	 
   clampP=14;
   pmu->setVClampPositive(sig(),clampP) ;
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );
   pmu->trigger(sig());
   chan_testId = ml_testId;
   CH_LOOP;
   testId = chan_testId;
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   localFail += displayDcDataOSI(testId,mw_chIdx,"PMU clamp","Pclamp @14V",U_V,clampP,results[mw_chIdx],100,100,offsetError+20 mV,rangeError*10,0,0,0,0,DiagSupportLib::GetSlotNumber());
   LOOP_END;
   if( breakEnable )
   {
    sprintf(breakMessageSetup,  "Setup     :\tPMU:IF 2mA , MV\n");
     sprintf(breakMessageResults,"Results   :\t%f,%f,%f,%f,%f,%f,%f,%f",results[0],results[1],results[2],results[3],results[4],results[5],results[6],results[7]);
     snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
     if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
   }
   ML_END(localFail);


   ml_testId = main_testId + (12 * idStep_mw);	
   ML_BEGIN;	 
   localFail = false;	 
   clampP=10;
   sprintf(breakMessageTest,"PMU Pclamp @10V\n");
   pmu->setVClampPositive(sig(),clampP) ;
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );
   pmu->trigger(sig());
   chan_testId = ml_testId;
   CH_LOOP;
   testId = chan_testId;
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   localFail += displayDcDataOSI(testId,mw_chIdx,"PMU clamp","Pclamp @10V",U_V,clampP,results[mw_chIdx],100,100,offsetError+20 mV,rangeError*10,0,0,0,0,DiagSupportLib::GetSlotNumber());
   LOOP_END;
   if( breakEnable )
   {
     sprintf(breakMessageSetup,  "Setup     :\tPMU:IF 2mA , MV\n");
     sprintf(breakMessageResults,"Results   :\t%f,%f,%f,%f,%f,%f,%f,%f",results[0],results[1],results[2],results[3],results[4],results[5],results[6],results[7]);
     snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
     if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
   }
   ML_END(localFail);


   testId += idStep_mw;;
   ml_testId = main_testId + (14 * idStep_mw);	
   ML_BEGIN;	 
   localFail = false;	 
   clampP=5;
   sprintf(breakMessageTest,"PMU Pclamp @5V\n");
   pmu->setVClampPositive(sig(),clampP) ;
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );
   pmu->trigger(sig());
   chan_testId = ml_testId;
   CH_LOOP;
   testId = chan_testId;
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   localFail += displayDcDataOSI(testId,mw_chIdx,"PMU clamp","Pclamp @5V",U_V,clampP,results[mw_chIdx],100,100,offsetError+20 mV,rangeError*10,0,0,0,0,DiagSupportLib::GetSlotNumber());
   LOOP_END;
   if( breakEnable )
   {
     sprintf(breakMessageSetup,  "Setup     :\tPMU:IF 2mA , MV\n");
     sprintf(breakMessageResults,"Results   :\t%f,%f,%f,%f,%f,%f,%f,%f",results[0],results[1],results[2],results[3],results[4],results[5],results[6],results[7]);
     snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
     if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
   }
   ML_END(localFail);

   ml_testId = main_testId + (16 * idStep_mw);	
   ML_BEGIN;	 
   localFail = false;	 
   clampP=0.5;
   sprintf(breakMessageTest,"PMU Pclamp @0.5V\n");
   pmu->setVClampPositive(sig(),clampP) ;
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );
   pmu->trigger(sig());
   chan_testId = ml_testId;
   CH_LOOP;
   testId = chan_testId;
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   localFail += displayDcDataOSI(testId,mw_chIdx,"PMU clamp","Pclamp @0.5V",U_V,clampP,results[mw_chIdx],100,100,offsetError+20 mV,rangeError*10,0,0,0,0,DiagSupportLib::GetSlotNumber());
   LOOP_END;
   if( breakEnable )
   {
     sprintf(breakMessageSetup,  "Setup     :\tPMU:IF 2mA , MV\n");
     sprintf(breakMessageResults,"Results   :\t%f,%f,%f,%f,%f,%f,%f,%f",results[0],results[1],results[2],results[3],results[4],results[5],results[6],results[7]);
     snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
     if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
   }
   ML_END(localFail);


   pmu->setVClampPositive(sig(),15 V) ;
   pmu->setIForce(sig(),-2 mA,2 mA );  // dummy to setup current ranges
   
   ml_testId = main_testId + (18 * idStep_mw);	
   ML_BEGIN;	 
   localFail = false;	 
   clampN=-4 V;
   sprintf(breakMessageTest,"PMU Nclamp @-4V\n");
   pmu->setVClampNegative(sig(),clampN) ;
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );
   pmu->trigger(sig());
   chan_testId = ml_testId;
   CH_LOOP;
   testId = chan_testId;
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   localFail += displayDcDataOSI(testId,mw_chIdx,"PMU clamp","Nclamp @-4V",U_V,clampN,results[mw_chIdx],100,100,offsetError+20 mV,rangeError*10,0,0,0,0,DiagSupportLib::GetSlotNumber());
   LOOP_END;
   if( breakEnable )
   {
     sprintf(breakMessageSetup,  "Setup     :\tPMU:IF -2mA , MV\n");
     sprintf(breakMessageResults,"Results   :\t%f,%f,%f,%f,%f,%f,%f,%f",results[0],results[1],results[2],results[3],results[4],results[5],results[6],results[7]);
     snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
     if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
   }
   ML_END(localFail);


   ml_testId = main_testId + (20 * idStep_mw);	
   ML_BEGIN;	 
   localFail = false;	 
   clampN=-1 V;
   sprintf(breakMessageTest,"PMU Nclamp @-1V\n");
   pmu->setVClampNegative(sig(),clampN) ;
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );
   pmu->trigger(sig());
   chan_testId = ml_testId;
   CH_LOOP;
   testId = chan_testId;
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   localFail += displayDcDataOSI(testId,mw_chIdx,"PMU clamp","Nclamp @-1V",U_V,clampN,results[mw_chIdx],100,100,offsetError+20 mV,rangeError*10,0,0,0,0,DiagSupportLib::GetSlotNumber());
   LOOP_END;
   if( breakEnable )
   {
     sprintf(breakMessageSetup,  "Setup     :\tPMU:IF -2mA , MV\n");
     sprintf(breakMessageResults,"Results   :\t%f,%f,%f,%f,%f,%f,%f,%f",results[0],results[1],results[2],results[3],results[4],results[5],results[6],results[7]);
     snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
     if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
   }
   ML_END(localFail);


   ml_testId = main_testId + (22 * idStep_mw);	
   ML_BEGIN;	 
   localFail = false;	 
   clampN=-0.5 V;
   sprintf(breakMessageTest,"PMU Nclamp @-0.5\n");
   pmu->setVClampNegative(sig(),clampN) ;
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );
   pmu->trigger(sig());
   chan_testId = ml_testId;
   CH_LOOP;
   testId = chan_testId;
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   localFail += displayDcDataOSI(testId,mw_chIdx,"PMU clamp","Nclamp @-0.5V",U_V,clampN,results[mw_chIdx],100,100,offsetError+20 mV,rangeError*10,0,0,0,0,DiagSupportLib::GetSlotNumber());
   LOOP_END;
   if( breakEnable )
   {
     sprintf(breakMessageSetup,  "Setup     :\tPMU:IF -2mA , MV\n");
     sprintf(breakMessageResults,"Results   :\t%f,%f,%f,%f,%f,%f,%f,%f",results[0],results[1],results[2],results[3],results[4],results[5],results[6],results[7]);
     snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
     if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
   }
   ML_END(localFail);


   pmu->setIForce(sig(),0 mA,2 mA );  // dummy to setup current ranges
   pmu->setVClampNegative(sig(),clampN) ;
   pmu->setVClampPositive(sig(),clampP) ;

          
   //////////////////////////////////////////////////////////////////////////////////////////////////////////

    
// return(-1);   
    
   pmu->setIForce(sig(),0 mA,25 mA );  // dummy to setup current ranges
   pmu->setForceMode(sig(),IFIM );
   pmu->setMultiple(sig(), 100 );
   pmu->setVClampPositive(sig(),15 V) ;
   pmu->setVClampNegative(sig(),- 5 V) ;

   chan_testId = main_testId + 24 * idStep_mw;
   CH_LOOP;
   mux->connect(loopSignal  , PMU_PATH , MUX_LOOP_BACK_P);
   mux->connect(loopSignal  , CAL_BUS , MUX_SINGLE_P);

   inst()->connectCALSense(slot(), calSense[mw_chIdx]); // ????

   ////////////////////////  25 mA range - 500R //////////////////////////////////////// 

   offsetError = 10 uA;

   inst()->connectCALRes(slot(),multiwave::cal::R500R);
   pmu->turnOn(loopSignal);  
   ml_testId = chan_testId;
   ML_BEGIN;	 
   testId = ml_testId;
   localFail = false;	 
   fset = 20 mA;
   pmu->setIForce(loopSignal,fset,25 mA );  // dummy to setup current ranges
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );
   pmu->trigger(sig());
   pmu->getMeasValueI(loopSignal,results[mw_chIdx]);
   localFail += displayDcDataOSI(testId,mw_chIdx,"PMU FI/MI","R=25 mA meas@  20mA",U_mA,fset,results[mw_chIdx],100,100,offsetError,rangeError,0,0,0,0,DiagSupportLib::GetSlotNumber());
   if( breakEnable )
   {
      sprintf(breakMessageTest,"PMU FI/MI -> R=25 mA meas@  20mA\n");
      sprintf(breakMessageLine,      "________________________________________________________________________________\n");
      sprintf(breakMessageConnection,"Connection: PMU CH%u -> SINGLE_P -> CAL_BUS -> 500R, GNDsense -> AGND\n",mw_chIdx);
      sprintf(breakMessageSetup,     "Setup     :\tPMU: FI=20mA, MI Range=25mA\n");
      sprintf(breakMessageResults,   "Results   :\t%f",results[mw_chIdx]);
      snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
      if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
   }
   ML_END(localFail);
  
   ml_testId = chan_testId + idStep_mw;
   ML_BEGIN;	 
   testId = ml_testId;
   localFail = false;	 
   fset = 0 mA;
   pmu->setIForce(sig(),fset,25 mA );  // dummy to setup current ranges
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );
   pmu->trigger(sig());
   pmu->getMeasValueI(loopSignal,results[mw_chIdx]);
   localFail += displayDcDataOSI(testId,mw_chIdx,"PMU FI/MI","R=25 mA meas@   0mA",U_mA,fset,results[mw_chIdx],100,100,offsetError,rangeError,0,0,0,0,DiagSupportLib::GetSlotNumber());
   if( breakEnable )
   {
      sprintf(breakMessageTest,"PMU FI/MI -> R=25 mA meas@   0mA\n");
      sprintf(breakMessageLine,      "________________________________________________________________________________\n");
      sprintf(breakMessageConnection,"Connection: PMU CH%u -> SINGLE_P -> CAL_BUS -> 500R, GNDsense -> AGND\n",mw_chIdx);
      sprintf(breakMessageSetup,     "Setup     :\tPMU: FI=0mA, MI Range=25mA\n");
      sprintf(breakMessageResults,   "Results   :\t%f",results[mw_chIdx]);
      snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
      if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
   }
   ML_END(localFail);
  
   ml_testId = chan_testId + 2 * idStep_mw;
   ML_BEGIN;	 
   testId = ml_testId;
   localFail = false;	 
   fset = -8 mA;
   pmu->setIForce(sig(),fset,25 mA );  // dummy to setup current ranges
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );
   pmu->trigger(sig());
   pmu->getMeasValueI(loopSignal,results[mw_chIdx]);
   localFail += displayDcDataOSI(testId,mw_chIdx,"PMU FI/MI","R=25 mA meas@  -8mA",U_mA,fset,results[mw_chIdx],100,100,offsetError,rangeError,0,0,0,0,DiagSupportLib::GetSlotNumber());
   if( breakEnable )
   {
      sprintf(breakMessageTest,"PMU FI/MI -> R=25 mA meas@  -8mA\n");
      sprintf(breakMessageLine,      "________________________________________________________________________________\n");
      sprintf(breakMessageConnection,"Connection: PMU CH%u -> SINGLE_P -> CAL_BUS -> 500R, GNDsense -> AGND\n",mw_chIdx);
      sprintf(breakMessageSetup,     "Setup     :\tPMU: FI=-8mA, MI Range=25mA\n");
      sprintf(breakMessageResults,   "Results   :\t%f",results[mw_chIdx]);
      snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
      if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
   }
   ML_END(localFail);
  
   pmu->setIForce(sig(),0,25 mA );  // dummy to setup current ranges
   pmu->turnOff(loopSignal);  
  
   
   ////////////////////////  2 mA range - 5k //////////////////////////////////////// 
   inst()->connectCALRes(slot(),multiwave::cal::R5k);
   pmu->turnOn(loopSignal);  

   ml_testId = chan_testId + 3 * idStep_mw;
   ML_BEGIN;	 
   testId = ml_testId;
   localFail = false;	 
   fset = 2 mA;
   pmu->setIForce(loopSignal,fset,2 mA );  // dummy to setup current ranges
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );
   pmu->trigger(sig());
   pmu->getMeasValueI(loopSignal,results[mw_chIdx]);
   localFail += displayDcDataOSI(testId,mw_chIdx,"PMU FI/MI","R=2 mA meas@  2mA",U_mA,fset,results[mw_chIdx],100,100,2 uA,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   if( breakEnable )
   {
      sprintf(breakMessageTest,"PMU FI/MI -> R=2 mA meas@  2mA\n");
      sprintf(breakMessageLine,      "________________________________________________________________________________\n");
      sprintf(breakMessageConnection,"Connection: PMU CH%u -> SINGLE_P -> CAL_BUS -> 5k, GNDsense -> AGND\n",mw_chIdx);
      sprintf(breakMessageSetup,     "Setup     :\tPMU: FI=2mA, MI Range=2mA\n");
      sprintf(breakMessageResults,   "Results   :\t%f",results[mw_chIdx]);
      snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
      if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
   }
   ML_END(localFail);
  
   ml_testId = chan_testId + 4 * idStep_mw;
   ML_BEGIN;	 
   testId = ml_testId;
   localFail = false;	 
   fset = 0 mA;
   pmu->setIForce(sig(),fset,2 mA );  // dummy to setup current ranges
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );
   pmu->trigger(sig());
   pmu->getMeasValueI(loopSignal,results[mw_chIdx]);
   localFail += displayDcDataOSI(testId,mw_chIdx,"PMU FI/MI","R=2 mA meas@   0mA",U_mA,fset,results[mw_chIdx],100,100,2 uA,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   if( breakEnable )
   {
      sprintf(breakMessageTest,"PMU FI/MI -> R=2 mA meas@  0mA\n");
      sprintf(breakMessageLine,      "________________________________________________________________________________\n");
      sprintf(breakMessageConnection,"Connection: PMU CH%u -> SINGLE_P -> CAL_BUS -> 5k, GNDsense -> AGND\n",mw_chIdx);
      sprintf(breakMessageSetup,     "Setup     :\tPMU: FI=0mA, MI Range=2mA\n");
      sprintf(breakMessageResults,   "Results   :\t%f",results[mw_chIdx]);
      snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
      if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
   }
   ML_END(localFail);
  
   ml_testId = chan_testId + 5 * idStep_mw;
   ML_BEGIN;	 
   testId = ml_testId;
   localFail = false;	 
   fset = -0.4 mA;
   pmu->setIForce(sig(),fset,2 mA );  // dummy to setup current ranges
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );
   pmu->trigger(sig());
   pmu->getMeasValueI(loopSignal,results[mw_chIdx]);
   localFail += displayDcDataOSI(testId ,mw_chIdx,"PMU FI/MI","R=2 mA meas@ -0.4mA",U_mA,fset,results[mw_chIdx],100,100,2 uA,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   if( breakEnable )
   {
      sprintf(breakMessageTest,"PMU FI/MI -> R=2 mA meas@ -0.4mA\n");
      sprintf(breakMessageLine,      "________________________________________________________________________________\n");
      sprintf(breakMessageConnection,"Connection: PMU CH%u -> SINGLE_P -> CAL_BUS -> 5k, GNDsense -> AGND\n",mw_chIdx);
      sprintf(breakMessageSetup,     "Setup     :\tPMU: FI=-0.4mA, MI Range=2mA\n");
      sprintf(breakMessageResults,   "Results   :\t%f",results[mw_chIdx]);
      snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
      if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
   }
   ML_END(localFail);
  
   pmu->setIForce(sig(),0,2 mA );  // dummy to setup current ranges
   pmu->turnOff(loopSignal);  
   
   
   ////////////////////////  200 uA range - 50k //////////////////////////////////////// 
   inst()->connectCALRes(slot(),multiwave::cal::R50k);
   pmu->turnOn(loopSignal);  

   ml_testId = chan_testId + 6 * idStep_mw;
   ML_BEGIN;	 
   testId = ml_testId;
   localFail = false;	 
   fset = 200 uA;
   pmu->setIForce(loopSignal,fset,200 uA );  // dummy to setup current ranges
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );
   pmu->trigger(sig());
   pmu->getMeasValueI(loopSignal,results[mw_chIdx]);
   localFail += displayDcDataOSI(testId,mw_chIdx,"PMU FI/MI","R=200 uA meas@  200uA",U_uA,fset,results[mw_chIdx],100,100,2 uA,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   if( breakEnable )
   {
      sprintf(breakMessageTest,"PMU FI/MI -> R=200 uA meas@  200uA\n");
      sprintf(breakMessageLine,      "________________________________________________________________________________\n");
      sprintf(breakMessageConnection,"Connection: PMU CH%u -> SINGLE_P -> CAL_BUS -> 50k, GNDsense -> AGND\n",mw_chIdx);
      sprintf(breakMessageSetup,     "Setup     :\tPMU: FI=200uA, MI Range=200uA\n");
      sprintf(breakMessageResults,   "Results   :\t%f",results[mw_chIdx]);
      snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
      if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
   }
   ML_END(localFail);
  
   ml_testId = chan_testId + 7 * idStep_mw;
   ML_BEGIN;	 
   testId = ml_testId;
   localFail = false;	 
   fset = 0 mA;
   pmu->setIForce(sig(),fset,200 uA );  // dummy to setup current ranges
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );
   pmu->trigger(sig());
   pmu->getMeasValueI(loopSignal,results[mw_chIdx]);
   localFail += displayDcDataOSI(testId,mw_chIdx,"PMU FI/MI","R=200uA meas@   0uA",U_uA,fset,results[mw_chIdx],100,100,2 uA,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   if( breakEnable )
   {
      sprintf(breakMessageTest,"PMU FI/MI -> R=200 uA meas@   0uA\n");
      sprintf(breakMessageLine,      "________________________________________________________________________________\n");
      sprintf(breakMessageConnection,"Connection: PMU CH%u -> SINGLE_P -> CAL_BUS -> 50k, GNDsense -> AGND\n",mw_chIdx);
      sprintf(breakMessageSetup,     "Setup     :\tPMU: FI=0uA, MI Range=200uA\n");
      sprintf(breakMessageResults,   "Results   :\t%f",results[mw_chIdx]);
      snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
      if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
   }
   ML_END(localFail);
  
   ml_testId = chan_testId + 8 * idStep_mw;
   ML_BEGIN;	 
   testId = ml_testId;
   localFail = false;	 
   fset = -0.04 mA;
   pmu->setIForce(sig(),fset,200 uA );  // dummy to setup current ranges
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );
   pmu->trigger(sig());
   pmu->getMeasValueI(loopSignal,results[mw_chIdx]);
   localFail += displayDcDataOSI(testId,mw_chIdx,"PMU FI/MI","R=200 uA meas@ -40uA",U_uA,fset,results[mw_chIdx],100,100,2 uA,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   if( breakEnable )
   {
      sprintf(breakMessageTest,"PMU FI/MI -> R=200 uA meas@ -40uA\n");
      sprintf(breakMessageLine,      "________________________________________________________________________________\n");
      sprintf(breakMessageConnection,"Connection: PMU CH%u -> SINGLE_P -> CAL_BUS -> 50k, GNDsense -> AGND\n",mw_chIdx);
      sprintf(breakMessageSetup,     "Setup     :\tPMU: FI=-40uA, MI Range=200uA\n");
      sprintf(breakMessageResults,   "Results   :\t%f",results[mw_chIdx]);
      snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
      if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
   }
   ML_END(localFail);
 
   pmu->setIForce(sig(),0,200 uA );  // dummy to setup current ranges
   pmu->turnOff(loopSignal);  
   
   ////////////////////////  20 uA range - 500k //////////////////////////////////////// 
   inst()->connectCALRes(slot(),multiwave::cal::R500k);
   pmu->turnOn(loopSignal);  

   ml_testId = chan_testId + 9 * idStep_mw;
   ML_BEGIN;	 
   testId = ml_testId;
   localFail = false;	 
   fset = 20 uA;
   pmu->setIForce(loopSignal,fset,20 uA );  // dummy to setup current ranges
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );
   pmu->trigger(sig());
   pmu->getMeasValueI(loopSignal,results[mw_chIdx]);
   localFail += displayDcDataOSI(testId,mw_chIdx,"PMU FI/MI","R=20 uA meas@  20uA",U_uA,fset,results[mw_chIdx],100,100,2 uA,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   if( breakEnable )
   {
      sprintf(breakMessageTest,"PMU FI/MI -> R=20 uA meas@  20uA\n");
      sprintf(breakMessageLine,      "________________________________________________________________________________\n");
      sprintf(breakMessageConnection,"Connection: PMU CH%u -> SINGLE_P -> CAL_BUS -> 500k, GNDsense -> AGND\n",mw_chIdx);
      sprintf(breakMessageSetup,     "Setup     :\tPMU: FI=20uA, MI Range=20uA\n");
      sprintf(breakMessageResults,   "Results   :\t%f",results[mw_chIdx]);
      snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
      if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
   }
   ML_END(localFail);
  
   ml_testId = chan_testId + 10 * idStep_mw;
   ML_BEGIN;	 
   testId = ml_testId;
   localFail = false;	 
   fset = 0 mA;
   pmu->setIForce(sig(),fset,20 uA );  // dummy to setup current ranges
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );
   pmu->trigger(sig());
   pmu->getMeasValueI(loopSignal,results[mw_chIdx]);
   localFail += displayDcDataOSI(testId,mw_chIdx,"PMU FI/MI","R=20uA meas@   0uA",U_uA,fset,results[mw_chIdx],100,100,2 uA,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   if( breakEnable )
   {
      sprintf(breakMessageTest,"PMU FI/MI -> R=20 uA meas@   0uA\n");
      sprintf(breakMessageLine,      "________________________________________________________________________________\n");
      sprintf(breakMessageConnection,"Connection: PMU CH%u -> SINGLE_P -> CAL_BUS -> 500k, GNDsense -> AGND\n",mw_chIdx);
      sprintf(breakMessageSetup,     "Setup     :\tPMU: FI=0uA, MI Range=20uA\n");
      sprintf(breakMessageResults,   "Results   :\t%f",results[mw_chIdx]);
      snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
      if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
   }
   ML_END(localFail);
  
   ml_testId = chan_testId + 11 * idStep_mw;
   ML_BEGIN;	 
   testId = ml_testId;
   localFail = false;	 
   fset = -4 uA;
   pmu->setIForce(sig(),fset,20 uA );  // dummy to setup current ranges
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );
   pmu->trigger(sig());
   pmu->getMeasValueI(loopSignal,results[mw_chIdx]);
   localFail += displayDcDataOSI(testId,mw_chIdx,"PMU FI/MI","R=20 uA meas@ -4uA",U_uA,fset,results[mw_chIdx],100,100,2 uA,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   if( breakEnable )
   {
      sprintf(breakMessageTest,"PMU FI/MI -> R=20 uA meas@ -4uA\n");
      sprintf(breakMessageLine,      "________________________________________________________________________________\n");
      sprintf(breakMessageConnection,"Connection: PMU CH%u -> SINGLE_P -> CAL_BUS -> 500k, GNDsense -> AGND\n",mw_chIdx);
      sprintf(breakMessageSetup,     "Setup     :\tPMU: FI=-4uA, MI Range=20uA\n");
      sprintf(breakMessageResults,   "Results   :\t%f",results[mw_chIdx]);
      snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
      if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
   }
   ML_END(localFail);
  
   pmu->setIForce(sig(),0,20 uA );  // dummy to setup current ranges
   pmu->turnOff(loopSignal);  
   
   
   ////////////////////////  2 uA range - 1M //////////////////////////////////////// 
   inst()->connectCALRes(slot(),multiwave::cal::R1M);
   pmu->turnOn(loopSignal);  

   ml_testId = chan_testId + 12 * idStep_mw;
   ML_BEGIN;	 
   testId = ml_testId;
   localFail = false;	 
   fset = 2 uA;
   pmu->setIForce(loopSignal,fset,2 uA );  // dummy to setup current ranges
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );
   pmu->trigger(sig());
   pmu->getMeasValueI(loopSignal,results[mw_chIdx]);
   localFail += displayDcDataOSI(testId,mw_chIdx,"PMU FI/MI","R=2 uA meas@  2uA",U_uA,fset,results[mw_chIdx],100,100,2 uA,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   if( breakEnable )
   {
      sprintf(breakMessageTest,"PMU FI/MI -> R=2 uA meas@  2uA\n");
      sprintf(breakMessageLine,      "________________________________________________________________________________\n");
      sprintf(breakMessageConnection,"Connection: PMU CH%u -> SINGLE_P -> CAL_BUS -> 1Meg, GNDsense -> AGND\n",mw_chIdx);
      sprintf(breakMessageSetup,     "Setup     :\tPMU: FI=2uA, MI Range=2uA\n");
      sprintf(breakMessageResults,   "Results   :\t%f",results[mw_chIdx]);
      snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
      if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
   }
   ML_END(localFail);
  
   ml_testId = chan_testId + 13 * idStep_mw;
   ML_BEGIN;	 
   testId = ml_testId;
   localFail = false;	 
   fset = 0 mA;
   pmu->setIForce(sig(),fset,2 uA );  // dummy to setup current ranges
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );
   pmu->trigger(sig());
   pmu->getMeasValueI(loopSignal,results[mw_chIdx]);
   localFail += displayDcDataOSI(testId,mw_chIdx,"PMU FI/MI","R=2uA meas@   0uA",U_uA,fset,results[mw_chIdx],100,100,2 uA,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   if( breakEnable )
   {
      sprintf(breakMessageTest,"PMU FI/MI -> R=2 uA meas@   0uA\n");
      sprintf(breakMessageLine,      "________________________________________________________________________________\n");
      sprintf(breakMessageConnection,"Connection: PMU CH%u -> SINGLE_P -> CAL_BUS -> 1Meg, GNDsense -> AGND\n",mw_chIdx);
      sprintf(breakMessageSetup,     "Setup     :\tPMU: FI=0uA, MI Range=2uA\n");
      sprintf(breakMessageResults,   "Results   :\t%f",results[mw_chIdx]);
      snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
      if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
   }
   ML_END(localFail);
  
   ml_testId = chan_testId + 14 * idStep_mw;
   ML_BEGIN;	 
   testId = ml_testId;
   localFail = false;	 
   fset = -2 uA;
   pmu->setIForce(sig(),fset,2 uA );  // dummy to setup current ranges
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );
   pmu->trigger(sig());
   pmu->getMeasValueI(loopSignal,results[mw_chIdx]);
   localFail += displayDcDataOSI(testId,mw_chIdx,"PMU FI/MI","R=2 uA meas@ -2uA",U_uA,fset,results[mw_chIdx],100,100,2 uA,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   if( breakEnable )
   {
      sprintf(breakMessageTest,"PMU FI/MI -> R=2 uA meas@ -2uA\n");
      sprintf(breakMessageLine,      "________________________________________________________________________________\n");
      sprintf(breakMessageConnection,"Connection: PMU CH%u -> SINGLE_P -> CAL_BUS -> 1Meg, GNDsense -> AGND\n",mw_chIdx);
      sprintf(breakMessageSetup,     "Setup     :\tPMU: FI=-2uA, MI Range=2uA\n");
      sprintf(breakMessageResults,   "Results   :\t%f",results[mw_chIdx]);
      snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
      if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
   }
   ML_END(localFail);
  
   pmu->setIForce(sig(),0,200 uA );  // dummy to setup current ranges
   pmu->turnOff(loopSignal);  
   
   
   ////////////////////////  disconnect //////////////////////////////////////// 
   
   inst()->connectCALSense(slot(), multiwave::cal::CAL_OPEN); // ????
   inst()->connectCALRes(slot(),multiwave::cal::ROPEN);
   mux->connect(loopSignal  , PMU_PATH , MUX_LOOP_BACK_P);
   mux->connect(loopSignal  , CAL_BUS , MUX_DISCONNECT);
        
   LOOP_END;
   ////////////////////////  disconnect //////////////////////////////////////// 
          
   chan_testId = main_testId + 40 * idStep_mw;
   CH_LOOP;
  
   inst()->connectCALSense(slot(), calSense[mw_chIdx]); 
   inst()->connectCALRes(slot(),multiwave::cal::R1M);
   mux->connect(loopSignal  , PMU_PATH , MUX_LOOP_BACK_P);
   mux->connect(loopSignal  , CAL_BUS , MUX_SINGLE_P);
      
   pmu->setForceMode(loopSignal,IFIM );
   pmu->setIForce(loopSignal,0,2 uA );   
   pmu->setMultiple(loopSignal, 1 );
   pmu->turnOn(loopSignal);  
   ml_testId = chan_testId;
   ML_BEGIN;	 
   testId = ml_testId;
   localFail = false;	 
   fset = 2 uA; 
   pmu->setIForce(loopSignal,fset,2 uA );  // dummy to setup current ranges
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );
    
   min=1E20;
   max=-1E20;
   mean =0;      
          
   for( n=0;n<200;n++)
   {
      pmu->trigger(loopSignal);
      pmu->getMeasValueI(loopSignal,results[mw_chIdx]);
        
      mean +=results[mw_chIdx];
      if( max < results[mw_chIdx])  max = results[mw_chIdx];
      if( min > results[mw_chIdx])  min = results[mw_chIdx];
   }
   mean /=200.0;
    
   localFail += displayDcDataOSI(testId,mw_chIdx,"meas stability","IFIM 200      mean",U_uA,0.00 ,mean    ,100,100,10 uA,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   localFail += displayDcDataOSI(testId+idStep_mw,mw_chIdx,"meas stability","IFIM 200 max delta",U_nA,0.00 ,max-mean,100,100,10 nA,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   localFail += displayDcDataOSI(testId+2*idStep_mw,mw_chIdx,"meas stability","IFIM 200 min delta",U_nA,0.00 ,mean-min,100,100,10 nA,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   ML_END(localFail);
     
   pmu->turnOff(loopSignal);  
 
             
   //////////////////////////////////// V-meas stability IFVM mode  ///////////////////////////////////////////////////        
   pmu->setForceMode(loopSignal,IFVM );
   pmu->setVMeasRange(loopSignal,11,-4);
   pmu->setMultiple(loopSignal, 1 );
   pmu->turnOn(loopSignal);  
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );
     
   ml_testId = chan_testId + 5 * idStep_mw;
   ML_BEGIN;	 
   testId = ml_testId;
   localFail = false;	 
   min=1E20;
   max=-1E20;
   mean =0;      
          
   for( n=0;n<200;n++)
   {
      pmu->trigger(loopSignal);
      pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
        
      mean +=results[mw_chIdx];
      if( max < results[mw_chIdx])  max = results[mw_chIdx];
      if( min > results[mw_chIdx])  min = results[mw_chIdx];
   }
   mean /=200.0;
    
   localFail += displayDcDataOSI(testId,mw_chIdx,"meas stability","IFVM 200      mean", U_V,0.00 ,mean    ,100,100,10  V,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   localFail += displayDcDataOSI(testId+idStep_mw,mw_chIdx,"meas stability","IFVM 200 max delta",U_mV,0.00 ,max-mean,100,100,10 mV,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   localFail += displayDcDataOSI(testId+2*idStep_mw,mw_chIdx,"meas stability","IFVM 200 min delta",U_mV,0.00 ,mean-min,100,100,10 mV,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   ML_END(localFail);
       
   pmu->turnOff(loopSignal);  

 

          
   //////////////////////////////////// I-meas stability  FVMI mode ///////////////////////////////////////////////////        
    
   pmu->setForceMode(loopSignal,VFIM );
   pmu->setVForce(loopSignal,0,14 V );       // dummy to setup current ranges
   pmu->setIForce(loopSignal,0 uA,2 uA );    // dummy to setup current ranges
   pmu->setMultiple(loopSignal, 1 );

   pmu->turnOn(loopSignal);  
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),1 ms );
   
   ml_testId = chan_testId + 10 * idStep_mw;
   ML_BEGIN;	 
   testId = ml_testId;
   localFail = false;	 
   pmu->setVForce(loopSignal,2,14 V );       // dummy to setup current ranges
 
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );
    
   min=1E20;
   max=-1E20;
   mean =0;      
          
   for( n=0;n<200;n++)
   {
      pmu->trigger(loopSignal);
      pmu->getMeasValueI(loopSignal,results[mw_chIdx]);
        
      mean +=results[mw_chIdx];
      if( max < results[mw_chIdx])  max = results[mw_chIdx];
      if( min > results[mw_chIdx])  min = results[mw_chIdx];
   }
   mean /=200.0;
    
   localFail += displayDcDataOSI(testId,mw_chIdx,"meas stability","VFIM 200      mean",U_uA,0.00 ,mean    ,100,100,10 uA,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   localFail += displayDcDataOSI(testId+idStep_mw,mw_chIdx,"meas stability","VFIM 200 max delta",U_nA,0.00 ,max-mean,100,100,10 nA,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   localFail += displayDcDataOSI(testId+2*idStep_mw,mw_chIdx,"meas stability","VFIM 200 min delta",U_nA,0.00 ,mean-min,100,100,10 nA,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   ML_END(localFail);
       
   pmu->turnOff(loopSignal);  
  
    
    
   //////////////////////////////////// V-meas stability  VFVM mode ///////////////////////////////////////////////////        
    
   pmu->setForceMode(loopSignal,VFVM );
   pmu->setVForce(loopSignal,0,14 V );       // dummy to setup current ranges
   pmu->setIForce(loopSignal,0 uA,2 uA );    // dummy to setup current ranges
   pmu->setMultiple(loopSignal, 1 );

   pmu->turnOn(loopSignal);  
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),1 ms );
   
   ml_testId = chan_testId + 15 * idStep_mw;
   ML_BEGIN;	 
   testId = ml_testId;
   localFail = false;	 
   pmu->setVForce(loopSignal,1.9,14 V );       // dummy to setup current ranges
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );
    
   min=1E20;
   max=-1E20;
   mean =0;      
          
   for( n=0;n<200;n++)
   {
      pmu->trigger(loopSignal);
      pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
        
      mean +=results[mw_chIdx];
      if( max < results[mw_chIdx])  max = results[mw_chIdx];
      if( min > results[mw_chIdx])  min = results[mw_chIdx];
   }
   mean /=200.0;
    
   localFail += displayDcDataOSI(testId,mw_chIdx,"meas stability","VFVM 200      mean",U_V,0.00 ,mean    ,100,100,10  V,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   localFail += displayDcDataOSI(testId+idStep_mw,mw_chIdx,"meas stability","VFVM 200 max delta",U_mV,0.00 ,max-mean,100,100,10 mV,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   localFail += displayDcDataOSI(testId+2*idStep_mw,mw_chIdx,"meas stability","VFVM 200 min delta",U_mV,0.00 ,mean-min,100,100,10 mV,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   ML_END(localFail);
       
   pmu->turnOff(loopSignal);  

                   
   inst()->connectCALSense(slot(), cal::CAL_OPEN); // ????
   inst()->connectCALRes(slot(),cal::ROPEN);
   mux->connect(sig()  , PMU_PATH , MUX_DISCONNECT);
   mux->connect(loopSignal  , CAL_BUS , MUX_DISCONNECT);

   LOOP_END
   
   return( result() );
      
}

void MultiWaveReadKGrade::registerTask()
{
}

bool MultiWaveReadKGrade::test()
{
	const char *testName = "Read K-Grade";
	if (!m_title)
	{
    	m_dlog->useRegistry(localRegistryMW);
    	m_dlog->DLogTestTitle(testName); 
	}
	setTestName(testName);
    int testId = 0;
	multiwave::eeprom::boardInformations_t bInfo;
	
	inst()->eeprom()->getBoardInformation(sig(),bInfo);
		
	int grade = (bInfo&multiwave::eeprom::K_GRADE)?1:0; 
	
	displayDcDataOSI(testId,channel(),"Read K-Grade","",U_INT,0 ,grade,100,0,1.0,0,0,0,0,1,DiagSupportLib::GetSlotNumber());

	return true;
}

void MultiWaveSetKGrade::registerTask()
{
}

bool MultiWaveSetKGrade::test()
{
	const char *testName = "Set K-Grade";
	if (!m_title)
	{
    	m_dlog->useRegistry(localRegistryMW);
    	m_dlog->DLogTestTitle(testName); 
	}
	setTestName(testName);
    int testId = 0;
	multiwave::eeprom::boardInformations_t bInfo;
	
	inst()->eeprom()->getBoardInformation(sig(),bInfo);

	bInfo = (multiwave::eeprom::boardInformations_t) ((unsigned int) bInfo | (unsigned int)multiwave::eeprom::K_GRADE);
	
	inst()->eeprom()->setBoardInformation(sig(),bInfo); 
	

	displayDcDataOSI(testId,channel(),"Set K-Grade","",U_INT,0 ,1,100,0,1.0,0,0,0,0,1,DiagSupportLib::GetSlotNumber());

	return true;
}




//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void MultiWaveClearKGrade::registerTask()
{
}

bool MultiWaveClearKGrade::test()
{
	const char *testName = "Clear K-Grade";
	if (!m_title)
	{
    	m_dlog->useRegistry(localRegistryMW);
    	m_dlog->DLogTestTitle(testName); 
	}
	setTestName(testName);
    int testId = 0;
	multiwave::eeprom::boardInformations_t bInfo;

	inst()->eeprom()->getBoardInformation(sig(),bInfo);

	bInfo = (multiwave::eeprom::boardInformations_t) ((unsigned int) bInfo &~ (unsigned int)multiwave::eeprom::K_GRADE);

	inst()->eeprom()->setBoardInformation(sig(),bInfo);


	displayDcDataOSI(testId,channel(),"Clear K-Grade","",U_INT,0 ,1,100,0,1.0,0,0,0,0,1,DiagSupportLib::GetSlotNumber());

	return true;
}



//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

unsigned int maskToChannel(unsigned int mask)
{
	mask = mask&0x7;
	return mask+1;
}


void MultiWaveLF_AWG_triggerTest::registerTask()
{
}





  void MultiWaveLF_AWG_triggerTest::enableLineDriver( signed int line ,bool mode)
   {
      signed int data;
      if (mode==true)
         data=0x1;
	 else
        data=0x10000;


      inst()->writeReg(slot(),    0x1540+(line*4),  data   ,0);
   }

   void MultiWaveLF_AWG_triggerTest::setLineDriver( signed int line ,bool mode)
   {
      signed int data;
      if (mode==true)
         data=0x017C0082;
       else
         data=0x017E0080;
      inst()->writeReg(slot(),    0x1540+(line*4),  data   ,0);
   }
   void MultiWaveLF_AWG_triggerTest::linePulse( signed int line , double pw , bool logic)
   {
      if( logic == true)
      {
       setLineDriver( line ,true);
       PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), pw );
       setLineDriver( line ,false);
       PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), pw );
      }
     else
      {
       setLineDriver( line ,false);
       PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), pw );
       setLineDriver( line ,true);
       PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), pw );
      }
  }


void MultiWaveLF_AWG_triggerTest::setAwgClk( csc::UINT32 signals ,CSC::DMD::CSCSignalPath  sigPath, double freq,CSC::DMD::CSCClockSelection dds ,bool onOff)
 {
	csc::UINT32	brdVersion = inst()->getBoardVersion(sig());


	double midDDS = 570E6;
	double maxDDS= 600E6;
	double minDDS= 550E6;
	double mgtMultiplier=4;
	signed int divider;
	double ddivider;
	double ddsFreq;

	if(brdVersion >=2)
	{
		maxDDS= 390E6;
		minDDS= 350E6;
		mgtMultiplier=10;
		midDDS = 356E6;
	}

	ddivider = (maxDDS*(double)mgtMultiplier)  /freq;
	divider = (signed int)floor(ddivider );
	ddsFreq = freq*divider / ( double)mgtMultiplier ;                        // mgt freq

	inst()->clock()->setClockEnable(signals,false);
	inst()->dds()->setRefFrequency(signals,dds, ddsFreq);
	inst()->clock()->setClockDivider(signals,dds,divider);
	inst()->clock()->setClockEnable(signals,true);


	if( sigPath == HIGH_FREQUENCY )
	{
		inst()->setAwgHfClock(signals,onOff);
	}
	else if ( sigPath == LOW_FREQUENCY )
	{
		inst()->setAwgLfClock(signals,onOff);
	}
}






bool MultiWaveLF_AWG_triggerTest::test()
{

   double freq;
   double amplitude;
   string wname;
   signed int n;
   signed int loopCnt;
   double voltage;

	const char *testName = "LF AWG trigger test";
	if (!m_title)
	{
    	m_dlog->useRegistry(localRegistryMW);
		m_dlog->DLogTestTitle(testName); 
	}
	setTestName(testName);
	int testId = 0;

   setChannel( allAwgChannels() );	// enable acp channels

   //------------------------------------------------------------------------------------
   //--------------------------------- LF AWG setup ----------------------------------------
   //------------------------------------------------------------------------------------

   freq = 64E3 *32.0 ; // bit clk freq


  setAwgClk( sig() ,LOW_FREQUENCY ,  freq, CLOCK_1 ,true);
//   setClk( awgCh ,LOW_FREQUENCY ,  freq, CLOCK_1 ,true);

   double range;
   range = 5.0;
   inst()->awg()->setAwgLfFilter(sig(), CSC::DMD::BYPASS);     // F_1_KHZ,BYPASS
   inst()->awg()->setAwgLfRange(sig(),range);  // 10 V for optimum THD,
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait );

   inst()->mux()->connect(sig()  , SIGNAL_PATH_LF , MUX_SINGLE_P);


   inst()->pmu()->linkFS(sig(),  true );
   inst()->pmu()->turnOff(sig());
   inst()->pmu()->setForceMode(sig(),IFVM );
   inst()->pmu()->setMultiple(sig(), 10 );
   inst()->pmu()->setVClampPositive(sig(),15 V) ;
   inst()->pmu()->setVClampNegative(sig(),-5 V) ;
   inst()->pmu()->setVMeasRange(sig(),11,-4);
   inst()->mux()->connect(sig()  , GND_SENSE , MUX_INTERN);
   inst()->mux()->connect(sig()  , PMU_PATH , MUX_SINGLE_P);





/////////////////  wave setup ////////////////////////////


   amplitude = 7.5 V;
   CSCMultiWaveSineWave sinWave("sin_wave");
   sinWave.setPath(LOW_FREQUENCY);	// set Path
   sinWave.setPhaseOffset( M_PI / 2.0);			// set Pahse Offset (setOffset is obsolete)
   sinWave.setPhaseOffset(0);			// set Pahse Offset (setOffset is obsolete)
   sinWave.setIncrement(2);					// set Increment
   sinWave.setLoop(LOOP_FOREVER);	// loop forever
   sinWave.setAmplitude(1 V);				// set Amplitude



   CSCMultiWaveRampWave rampWave("ramp_wave");
   rampWave.setPath(LOW_FREQUENCY);  	 // set Path
   rampWave.setMin(-3);
   rampWave.setMax( 4);
   rampWave.setStartDirection( CSCMultiWaveRampWave::DIRECTION_POSITIVE );
   rampWave.setSlewRatePositive( 7.0 / 1025.0);

   rampWave.setSlewRateNegative( 100 mV);
   rampWave.setStartOffset(-1 );
   rampWave.setLoop(LOOP_FOREVER);


   DspWaveform *wf_td;
   wf_td    = new DspWaveform(320, DspWaveform::wftRRect, "arb_wave", true);	    //create time domain real wf
   for(n=  0; n< 64;n++)  	wf_td->setData(n, DspWaveform::wfcValue, -5.0);	//set signal in polar wf
   for(n= 64; n<128;n++)  	wf_td->setData(n, DspWaveform::wfcValue, -2.5);	//set signal in polar wf
   for(n=128; n<192;n++)  	wf_td->setData(n, DspWaveform::wfcValue, +0.0);	//set signal in polar wf
   for(n=192; n<256;n++)  	wf_td->setData(n, DspWaveform::wfcValue, +2.5);	//set signal in polar wf
   for(n=256; n<320;n++)  	wf_td->setData(n, DspWaveform::wfcValue, +5.0);	//set signal in polar wf
   wf_td->writeAwavFile((string) "./arb_wave");

    CSCMultiWaveArbitraryWave  awgWave("arb_wave");
    awgWave.setDspWaveform(wf_td);
    awgWave.setPath( LOW_FREQUENCY);  	 // set Path
    awgWave.setIncrement(1);	// 0 is 1 word
    awgWave.setLoop( LOOP_FOREVER);	// loop forever
    awgWave.setAmplitude( 4 V);				// set Amplitude
    inst()->awg()->memory()->loadWaveform(sig(),&awgWave);









   //------------------------------------------------------------------------------------
   //--------------------------------- start LF AWG by SW   -----------------------------
   //------------------------------------------------------------------------------------
   inst()->selectStartInput( sig() , TQ_SOFTWARE );
   inst()->selectStepTrigger( sig(), TQ_DISABLE );

    awgWave.setLoop( 0.75 );	// loop forever

   inst()->armAwg(sig(),&awgWave);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );
   AWG_LOOP
   inst()->pmu()->trigger(loopSignal);
   inst()->pmu()->getMeasValueV(loopSignal,voltage);
   displayDcDataOSI(testId,mw_chIdx,"LF AWG trigger","SW start arm val",U_V,  -4 V , voltage,100,100,0 ,  1.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   LOOP_END

   testId += idStep_mw;;
   inst()->awg()->startAwg( sig() );
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );
   AWG_LOOP
   inst()->pmu()->trigger(loopSignal);
   inst()->pmu()->getMeasValueV(loopSignal,voltage);
   displayDcDataOSI(testId,mw_chIdx,"LF AWG trigger","SW start stop val",U_V,  2 V , voltage,100,100,0 ,  1.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   LOOP_END

   inst()->awg()->stopAwg( sig());






   //------------------------------------------------------------------------------------
   //--------------------------------- start LF AWG by trigger event   ------------------
   //------------------------------------------------------------------------------------




    enableLineDriver(0  ,true);

   AWG_LOOP
     inst()->awg()->setEventDestination( slot() , maskToChannel(loopSignal & 0xFF) , 0 /*line*/ ,EVTTYPE_MW_AWG_START )  ;
   LOOP_END

   inst()->selectStartInput( sig() ,TQ_RISING_EDGE_BP  );  //TQ_RISING_EDGE_BP TQ_RISING_EDGE_LB




   testId += idStep_mw;;
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );
   linePulse( 0 , 1 ms , true);// dummy to check if awg still not running when not armed
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );
   AWG_LOOP
   inst()->pmu()->trigger(loopSignal);
   inst()->pmu()->getMeasValueV(loopSignal,voltage);
   displayDcDataOSI(testId,mw_chIdx,"LF AWG trigger","HW start edge unarmed val",U_V,  2 V , voltage,100,100,0 ,  1.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   LOOP_END

   awgWave.setLoop( 0.22 );	// loop forever
   inst()->armAwg(sig(),&awgWave);

   testId += idStep_mw;
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );
   AWG_LOOP
   inst()->pmu()->trigger(loopSignal);
   inst()->pmu()->getMeasValueV(loopSignal,voltage);
   displayDcDataOSI(testId,mw_chIdx,"LF AWG trigger","HW start edge arm val",U_V,  -4 V , voltage,100,100,0 ,  1.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   LOOP_END
   
   testId += idStep_mw;;
   linePulse( 0 , 1 ms , true);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );
   AWG_LOOP
   inst()->pmu()->trigger(loopSignal);
   inst()->pmu()->getMeasValueV(loopSignal,voltage);
   displayDcDataOSI(testId,mw_chIdx,"LF AWG trigger","HW start edge stop val",U_V,  -2 V , voltage,100,100,0 ,  1.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   LOOP_END


   inst()->awg()->stopAwg( sig());



   //------------------------------------------------------------------------------------
   //--------------------------------- start LF AWG by gate event   ------------------
   //------------------------------------------------------------------------------------


   AWG_LOOP
     inst()->awg()->setEventDestination( slot() ,  maskToChannel(loopSignal & 0xFF) , 0 /*line*/ ,EVTTYPE_MW_AWG_START )  ;
   LOOP_END

   testId += idStep_mw;;
   inst()->selectStartInput( sig() , TQ_GATE_BP );
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );
   linePulse( 0 , 1 ms , true);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );
   AWG_LOOP
   inst()->pmu()->trigger(loopSignal);
   inst()->pmu()->getMeasValueV(loopSignal,voltage);
   displayDcDataOSI(testId,mw_chIdx,"LF AWG trigger","HW start gate unarmed val",U_V,  -2 V , voltage,100,100,0 ,  1.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   LOOP_END


   testId += idStep_mw;;
   awgWave.setLoop( 0.0 );	// loop forever
   inst()->armAwg(sig(),&awgWave);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );
   AWG_LOOP
   inst()->pmu()->trigger(loopSignal);
   inst()->pmu()->getMeasValueV(loopSignal,voltage);
   displayDcDataOSI(testId,mw_chIdx,"LF AWG trigger","HW start gate arm val",U_V,  -4 V , voltage,100,100,0 ,  1.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   LOOP_END

   testId += idStep_mw;;
   linePulse( 0 , 8.5 ms , true);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );
   AWG_LOOP
   inst()->pmu()->trigger(loopSignal);
   inst()->pmu()->getMeasValueV(loopSignal,voltage);
   displayDcDataOSI(testId,mw_chIdx,"LF AWG trigger","HW start gate stop val",U_V,  2 V , voltage,100,100,0 ,  1.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   LOOP_END


    inst()->awg()->stopAwg( sig());



   //------------------------------------------------------------------------------------
   //--------------------------------- start LF AWG by SW step on trigger event   ------------------
   //------------------------------------------------------------------------------------


    enableLineDriver(1  ,true);



   AWG_LOOP
     inst()->awg()->setEventDestination(slot() , maskToChannel(loopSignal & 0xFF)  , 1 /*line*/ ,EVTTYPE_MW_AWG_TRIG )  ;
   LOOP_END

   inst()->selectStartInput( sig() , TQ_SOFTWARE );
   inst()->selectStepTrigger( sig(), TQ_RISING_EDGE_BP );

   testId += idStep_mw;;
   linePulse( 1 , 0.1 ms , true);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );
   AWG_LOOP
   inst()->pmu()->trigger(loopSignal);
   inst()->pmu()->getMeasValueV(loopSignal,voltage);
   displayDcDataOSI(testId,mw_chIdx,"LF AWG trigger","HW step unarmed val",U_V,  2 V , voltage,100,100,0 ,  1.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   LOOP_END

   testId += idStep_mw;;
   inst()->armAwg(sig(),&awgWave);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );
   AWG_LOOP
   inst()->pmu()->trigger(loopSignal);
   inst()->pmu()->getMeasValueV(loopSignal,voltage);
   displayDcDataOSI(testId,mw_chIdx,"LF AWG trigger","HW step arm val",U_V,  -4 V , voltage,100,100,0 ,  1.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   LOOP_END


   inst()->awg()->startAwg( sig() );



  for(loopCnt=0;loopCnt<128;loopCnt++)
  {
     linePulse( 1 , 0.1 ms , true);
  }
    PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );
    
   testId += idStep_mw;;
   AWG_LOOP
   inst()->pmu()->trigger(loopSignal);
   inst()->pmu()->getMeasValueV(loopSignal,voltage);
   displayDcDataOSI(testId,mw_chIdx,"LF AWG trigger","HW step 128 val",U_V,  -2 V , voltage,100,100,0 ,  1.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   LOOP_END


    linePulse( 1 , 0.1 ms , true);
    PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );

   testId += idStep_mw;;
   AWG_LOOP
   inst()->pmu()->trigger(loopSignal);
   inst()->pmu()->getMeasValueV(loopSignal,voltage);
   displayDcDataOSI(testId,mw_chIdx,"LF AWG trigger","HW step 129 val",U_V,  0 V , voltage,100,100,40 mV ,  1.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   LOOP_END




  for(loopCnt=0;loopCnt<(320-64);loopCnt++)
  {
     linePulse( 1 , 0.1 ms , true);
  }
    PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );

   testId += idStep_mw;;
  AWG_LOOP
   inst()->pmu()->trigger(loopSignal);
   inst()->pmu()->getMeasValueV(loopSignal,voltage);
   displayDcDataOSI(testId,mw_chIdx,"LF AWG trigger","HW step 385 val",U_V,  -2 V , voltage,100,100,0 ,  1.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   LOOP_END




   inst()->awg()->stopAwg( sig());
   inst()->pmu()->turnOff(sig());


     //------------------------------------------------------------------------------------
      //----------------------------------  set back ------------------------------------------
      //------------------------------------------------------------------------------------


   inst()->selectStartInput( sig() , TQ_SOFTWARE );
   inst()->selectStepTrigger( sig(), TQ_DISABLE );


    inst()->mux()->connect(sig()  , SIGNAL_PATH_LF , MUX_DISCONNECT);
   inst()->awg()->setAwgLfClock(sig(),false);
    inst()->mux()->connect(sig()  , PMU_PATH , MUX_DISCONNECT);

    delete wf_td;

 	return true;
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////






  void MultiWaveHF_AWG_triggerTest::enableLineDriver( signed int line ,bool mode)
   {
      signed int data;
      if (mode==true)
         data=0x1;
	 else
        data=0x10000;


      inst()->writeReg(slot(),    0x1540+(line*4),  data   ,0);
   }

   void MultiWaveHF_AWG_triggerTest::setLineDriver( signed int line ,bool mode)
   {
      signed int data;
      if (mode==true)
         data=0x017C0082;
       else
         data=0x017E0080;
      inst()->writeReg(slot(),    0x1540+(line*4),  data   ,0);
   }
   void MultiWaveHF_AWG_triggerTest::linePulse( signed int line , double pw , bool logic)
   {
      if( logic == true)
      {
       setLineDriver( line ,true);
       PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), pw );
       setLineDriver( line ,false);
       PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), pw );
      }
     else
      {
       setLineDriver( line ,false);
       PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), pw );
       setLineDriver( line ,true);
       PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), pw );
      }
  }


void MultiWaveHF_AWG_triggerTest::setAwgClk( csc::UINT32 signals ,CSC::DMD::CSCSignalPath  sigPath, double freq,CSC::DMD::CSCClockSelection dds ,bool onOff)
 {
	csc::UINT32	brdVersion = inst()->getBoardVersion(sig());


	double midDDS = 570E6;
	double maxDDS= 600E6;
	double minDDS= 550E6;
	double mgtMultiplier=4;
	signed int divider;
	double ddivider;
	double ddsFreq;

	if(brdVersion >=2)
	{
		maxDDS= 390E6;
		minDDS= 350E6;
		mgtMultiplier=10;
		midDDS = 356E6;
	}

	ddivider = (maxDDS*(double)mgtMultiplier)  /freq;
	divider = (signed int)floor(ddivider );
	ddsFreq = freq*divider / ( double)mgtMultiplier ;                        // mgt freq

	inst()->clock()->setClockEnable(signals,false);
	inst()->dds()->setRefFrequency(signals,dds, ddsFreq);
	inst()->clock()->setClockDivider(signals,dds,divider);
	inst()->clock()->setClockEnable(signals,true);


	if( sigPath == HIGH_FREQUENCY )
	{
		inst()->setAwgHfClock(signals,onOff);
	}
	else if ( sigPath == LOW_FREQUENCY )
	{
		inst()->setAwgLfClock(signals,onOff);
	}
}




void MultiWaveHF_AWG_triggerTest::registerTask()
{
}

bool MultiWaveHF_AWG_triggerTest::test()
{

   double freq;
   double amplitude;
   string wname;
   signed int n;
   signed int loopCnt;
   double voltage;
	const char *testName = "HF AWG trigger test";
	if (!m_title)
	{
    	m_dlog->useRegistry(localRegistryMW);
		m_dlog->DLogTestTitle(testName); 
	}
	setTestName(testName);
	int testId = 0;


   setChannel( allAwgChannels() );	// enable acp channels

   //------------------------------------------------------------------------------------
   //--------------------------------- LF AWG setup ----------------------------------------
   //------------------------------------------------------------------------------------

   freq = 64E3 ; // bit clk freq


  setAwgClk( sig() ,HIGH_FREQUENCY ,  freq, CLOCK_1 ,true);

   double range;
   range = 2.0;
   inst()->awg()->setAwgHfFilter(sig(), CSC::DMD::BYPASS);     // F_1_KHZ,BYPASS
   inst()->awg()->setAwgHfRange(sig(),range);  // 10 V for optimum THD,

   inst()->mux()->connect(sig()  , SIGNAL_PATH_HF , MUX_SINGLE_P);


   inst()->pmu()->linkFS(sig(),  true );
   inst()->pmu()->turnOff(sig());
   inst()->pmu()->setForceMode(sig(),IFVM );
   inst()->pmu()->setMultiple(sig(), 10 );
   inst()->pmu()->setVClampPositive(sig(),15 V) ;
   inst()->pmu()->setVClampNegative(sig(),-5 V) ;
   inst()->pmu()->setVMeasRange(sig(),11,-4);
   inst()->mux()->connect(sig()  , GND_SENSE , MUX_INTERN);
   inst()->mux()->connect(sig()  , PMU_PATH , MUX_SINGLE_P);





/////////////////  wave setup ////////////////////////////


   amplitude = 1.5 V;
   CSCMultiWaveSineWave sinWave("sin_wave");
   sinWave.setPath(HIGH_FREQUENCY);	// set Path
   sinWave.setPhaseOffset( M_PI / 2.0);			// set Pahse Offset (setOffset is obsolete)
   sinWave.setPhaseOffset(0);			// set Pahse Offset (setOffset is obsolete)
   sinWave.setIncrement(2);					// set Increment
   sinWave.setLoop(LOOP_FOREVER);	// loop forever
   sinWave.setAmplitude(1 V);				// set Amplitude



   CSCMultiWaveRampWave rampWave("ramp_wave");
   rampWave.setPath(HIGH_FREQUENCY);  	 // set Path
   rampWave.setMin(-1);
   rampWave.setMax( 2);
   rampWave.setStartDirection( CSCMultiWaveRampWave::DIRECTION_POSITIVE );
   rampWave.setSlewRatePositive( 7.0 / 1025.0);

   rampWave.setSlewRateNegative( 100 mV);
   rampWave.setStartOffset(-1 );
   rampWave.setLoop(LOOP_FOREVER);


   DspWaveform *wf_td;
   wf_td    = new DspWaveform(320, DspWaveform::wftRRect, "arb_wave", true);	    //create time domain real wf
   for(n=  0; n< 64;n++)  	wf_td->setData(n, DspWaveform::wfcValue, -5.0);	//set signal in polar wf
   for(n= 64; n<128;n++)  	wf_td->setData(n, DspWaveform::wfcValue, -2.5);	//set signal in polar wf
   for(n=128; n<192;n++)  	wf_td->setData(n, DspWaveform::wfcValue, +0.0);	//set signal in polar wf
   for(n=192; n<256;n++)  	wf_td->setData(n, DspWaveform::wfcValue, +2.5);	//set signal in polar wf
   for(n=256; n<320;n++)  	wf_td->setData(n, DspWaveform::wfcValue, +5.0);	//set signal in polar wf
   wf_td->writeAwavFile((string) "./arb_wave");

    CSCMultiWaveArbitraryWave  awgWave("arb_wave");
    awgWave.setDspWaveform(wf_td);
    awgWave.setPath( HIGH_FREQUENCY);  	 // set Path
    awgWave.setIncrement(1);	// 0 is 1 word
    awgWave.setLoop( LOOP_FOREVER);	// loop forever
    awgWave.setAmplitude( 2 V);				// set Amplitude
    inst()->awg()->memory()->loadWaveform(sig(),&awgWave);









   //------------------------------------------------------------------------------------
   //--------------------------------- start LF AWG by SW   -----------------------------
   //------------------------------------------------------------------------------------
   inst()->selectStartInput( sig() , TQ_SOFTWARE );
   inst()->selectStepTrigger( sig(), TQ_DISABLE );

    awgWave.setLoop( 0.75 );	// loop forever

   inst()->armAwg(sig(),&awgWave);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );
   AWG_LOOP
   inst()->pmu()->trigger(loopSignal);
   inst()->pmu()->getMeasValueV(loopSignal,voltage);
   displayDcDataOSI(testId,mw_chIdx,"HF AWG trigger","SW start arm val",U_V,  -2 V , voltage,100,100,0 ,  1.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   LOOP_END

	testId += idStep_mw;;
   inst()->awg()->startAwg( sig() );
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );
   AWG_LOOP
   inst()->pmu()->trigger(loopSignal);
   inst()->pmu()->getMeasValueV(loopSignal,voltage);
   displayDcDataOSI(testId,mw_chIdx,"HF AWG trigger","SW start stop val",U_V,  1 V , voltage,100,100,0 ,  1.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   LOOP_END

   inst()->awg()->stopAwg( sig());






   //------------------------------------------------------------------------------------
   //--------------------------------- start LF AWG by trigger event   ------------------
   //------------------------------------------------------------------------------------




    enableLineDriver(0  ,true);

   AWG_LOOP
     inst()->awg()->setEventDestination(slot() , maskToChannel(loopSignal & 0xFF) , 0 /*line*/ ,EVTTYPE_MW_AWG_START )  ;
   LOOP_END

   inst()->selectStartInput( sig() ,TQ_RISING_EDGE_BP  );  //TQ_RISING_EDGE_BP TQ_RISING_EDGE_LB




	testId += idStep_mw;;
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );
   linePulse( 0 , 1 ms , true);// dummy to check if awg still not running when not armed
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );
   AWG_LOOP
   inst()->pmu()->trigger(loopSignal);
   inst()->pmu()->getMeasValueV(loopSignal,voltage);
   displayDcDataOSI(testId,mw_chIdx,"HF AWG trigger","HW start edge unarmed val",U_V,  1 V , voltage,100,100,0 ,  1.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   LOOP_END

   awgWave.setLoop( 0.22 );	// loop forever
   inst()->armAwg(sig(),&awgWave);

	testId += idStep_mw;;
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );
   AWG_LOOP
   inst()->pmu()->trigger(loopSignal);
   inst()->pmu()->getMeasValueV(loopSignal,voltage);
   displayDcDataOSI(testId,mw_chIdx,"HF AWG trigger","HW start edge arm val",U_V,  -2 V , voltage,100,100,0 ,  1.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   LOOP_END

	testId += idStep_mw;;
   linePulse( 0 , 1 ms , true);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );
   AWG_LOOP
   inst()->pmu()->trigger(loopSignal);
   inst()->pmu()->getMeasValueV(loopSignal,voltage);
   displayDcDataOSI(testId,mw_chIdx,"HF AWG trigger","HW start edge stop val",U_V,  -1 V , voltage,100,100,0 ,  1.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   LOOP_END


   inst()->awg()->stopAwg( sig());



   //------------------------------------------------------------------------------------
   //--------------------------------- start LF AWG by gate event   ------------------
   //------------------------------------------------------------------------------------


   AWG_LOOP
     inst()->awg()->setEventDestination(slot() ,  maskToChannel(loopSignal & 0xFF) , 0 /*line*/ ,EVTTYPE_MW_AWG_START )  ;
   LOOP_END

	testId += idStep_mw;;
   inst()->selectStartInput( sig() , TQ_GATE_BP );
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );
   linePulse( 0 , 1 ms , true);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );
   AWG_LOOP
   inst()->pmu()->trigger(loopSignal);
   inst()->pmu()->getMeasValueV(loopSignal,voltage);
   displayDcDataOSI(testId,mw_chIdx,"HF AWG trigger","HW start gate unarmed val",U_V,  -1 V , voltage,100,100,0 ,  1.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   LOOP_END


	testId += idStep_mw;;
   awgWave.setLoop( 0.0 );	// loop forever
   inst()->armAwg(sig(),&awgWave);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );
   AWG_LOOP
   inst()->pmu()->trigger(loopSignal);
   inst()->pmu()->getMeasValueV(loopSignal,voltage);
   displayDcDataOSI(testId,mw_chIdx,"HF AWG trigger","HW start gate arm val",U_V,  -2 V , voltage,100,100,0 ,  1.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   LOOP_END

	testId += idStep_mw;;
   linePulse( 0 , 8.5 ms , true);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );
   AWG_LOOP
   inst()->pmu()->trigger(loopSignal);
   inst()->pmu()->getMeasValueV(loopSignal,voltage);
   displayDcDataOSI(testId,mw_chIdx,"HF AWG trigger","HW start gate stop val",U_V,  1 V , voltage,100,100,0 ,  1.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   LOOP_END


    inst()->awg()->stopAwg( sig());



   //------------------------------------------------------------------------------------
   //--------------------------------- start LF AWG by SW step on trigger event   ------------------
   //------------------------------------------------------------------------------------


    enableLineDriver(1  ,true);



   AWG_LOOP
     inst()->awg()->setEventDestination(slot() , maskToChannel(loopSignal & 0xFF)  , 1 /*line*/ ,EVTTYPE_MW_AWG_TRIG )  ;
   LOOP_END

   inst()->selectStartInput( sig() , TQ_SOFTWARE );
   inst()->selectStepTrigger( sig(), TQ_RISING_EDGE_BP );

	testId += idStep_mw;;
   linePulse( 1 , 0.1 ms , true);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );
   AWG_LOOP
   inst()->pmu()->trigger(loopSignal);
   inst()->pmu()->getMeasValueV(loopSignal,voltage);
   displayDcDataOSI(testId,mw_chIdx,"HF AWG trigger","HW step unarmed val",U_V,  1 V , voltage,100,100,0 ,  1.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   LOOP_END

	testId += idStep_mw;
   inst()->armAwg(sig(),&awgWave);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );
   AWG_LOOP
   inst()->pmu()->trigger(loopSignal);
   inst()->pmu()->getMeasValueV(loopSignal,voltage);
   displayDcDataOSI(testId,mw_chIdx,"HF AWG trigger","HW step arm val",U_V,  -2 V , voltage,100,100,0 ,  1.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   LOOP_END


   inst()->awg()->startAwg( sig() );



  for(loopCnt=0;loopCnt<128;loopCnt++)
  {
     linePulse( 1 , 0.1 ms , true);
  }
    PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );

	testId += idStep_mw;;
   AWG_LOOP
   inst()->pmu()->trigger(loopSignal);
   inst()->pmu()->getMeasValueV(loopSignal,voltage);
   displayDcDataOSI(testId,mw_chIdx,"HF AWG trigger","HW step 128 val",U_V,  -1 V , voltage,100,100,0 ,  1.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   LOOP_END


    linePulse( 1 , 0.1 ms , true);
    PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );

	testId += idStep_mw;;
   AWG_LOOP
   inst()->pmu()->trigger(loopSignal);
   inst()->pmu()->getMeasValueV(loopSignal,voltage);
   displayDcDataOSI(testId,mw_chIdx,"HF AWG trigger","HW step 129 val",U_V,  0 V , voltage,100,100,40 mV ,  1.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   LOOP_END




  for(loopCnt=0;loopCnt<(320-64);loopCnt++)
  {
     linePulse( 1 , 0.1 ms , true);
  }
    PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );

	testId += idStep_mw;
   AWG_LOOP
   inst()->pmu()->trigger(loopSignal);
   inst()->pmu()->getMeasValueV(loopSignal,voltage);
   displayDcDataOSI(testId,mw_chIdx,"HF AWG trigger","HW step 385 val",U_V,  -1 V , voltage,100,100,0 ,  1.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   LOOP_END




   inst()->awg()->stopAwg( sig());
   inst()->pmu()->turnOff(sig());


     //------------------------------------------------------------------------------------
      //----------------------------------  set back ------------------------------------------
      //------------------------------------------------------------------------------------


   inst()->selectStartInput( sig() , TQ_SOFTWARE );
   inst()->selectStepTrigger( sig(), TQ_DISABLE );


    inst()->mux()->connect(sig()  , SIGNAL_PATH_HF , MUX_DISCONNECT);
   inst()->awg()->setAwgHfClock(sig(),false);
    inst()->mux()->connect(sig()  , PMU_PATH , MUX_DISCONNECT);

   delete wf_td;

 	return true;
}

















//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////















void MultiWaveLF_ADC_triggerTest::registerTask()
{
}




  void MultiWaveLF_ADC_triggerTest::enableLineDriver( signed int line ,bool mode)
   {
      signed int data;
      if (mode==true)
         data=0x1;
	 else
        data=0x10000;


      inst()->writeReg(slot(),    0x1540+(line*4),  data   ,0);
   }

   void MultiWaveLF_ADC_triggerTest::setLineDriver( signed int line ,bool mode)
   {
      signed int data;
      if (mode==true)
         data=0x017C0082;
       else
         data=0x017E0080;
      inst()->writeReg(slot(),    0x1540+(line*4),  data   ,0);
   }
   void MultiWaveLF_ADC_triggerTest::linePulse( signed int line , double pw , bool logic)
   {
      if( logic == true)
      {
       setLineDriver( line ,true);
       PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), pw );
       setLineDriver( line ,false);
       PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), pw );
      }
     else
      {
       setLineDriver( line ,false);
       PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), pw );
       setLineDriver( line ,true);
       PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), pw );
      }
  }








void MultiWaveLF_ADC_triggerTest::setClk( csc::UINT32 signals ,CSC::DMD::CSCSignalPath  sigPath, double freq,CSC::DMD::CSCClockSelection dds ,bool onOff)
 {
	csc::UINT32	brdVersion = inst()->getBoardVersion(sig());


	double midDDS = 570E6;
	double maxDDS= 600E6;
	double minDDS= 550E6;
	double mgtMultiplier=4;
	signed int divider;
	double ddsFreq;

	if(brdVersion >=2)
	{
		maxDDS= 400E6;
		minDDS= 350E6;
		mgtMultiplier=10;
		midDDS = 356E6;
	}

	divider = (signed int)(  ( midDDS *mgtMultiplier)  /freq +0.5 );
	ddsFreq = freq*divider / ( double)mgtMultiplier ;                        // mgt freq

	inst()->clock()->setClockEnable(signals,false);
	inst()->dds()->setRefFrequency(signals,dds, ddsFreq);
	inst()->clock()->setClockDivider(signals,dds,divider);
	inst()->clock()->setClockEnable(signals,true);


	if( sigPath == HIGH_FREQUENCY )
	{
		//inst()->setAwgHfClock(signals,onOff);
		inst()->setAcpHfClock(signals,onOff);
	}
	else if ( sigPath == LOW_FREQUENCY )
	{
		//inst()->setAwgLfClock(signals,onOff);
		inst()->setAcpLfClock(signals,onOff);
	}
}

unsigned int adcMaskToChannel(unsigned int mask)
{
	mask = mask&0x7;
	return mask;
}


bool MultiWaveLF_ADC_triggerTest::test()
{
#if 0
	double freq;
	char str[200];
#endif
	signed int fail,n;
	string wname;
	double dcOffset;
	signed int timeout;
	const char *testName = "LF ADC trigger test";
	if (!m_title)
	{
    	m_dlog->useRegistry(localRegistryMW);
		m_dlog->DLogTestTitle(testName); 
	}
	setTestName(testName);
	int testId = 0;



	setChannel( allAcpChannels() );	// enable acp channels


	//------------------------------------------------------------------------------------
	//--------------------------------- LF ACP setup ----------------------------------------
	//------------------------------------------------------------------------------------



	setClk( sig() ,LOW_FREQUENCY ,  20E6 , CLOCK_1 ,true);
	PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),50 ms );  // new FX


		// wave setup
	CSCMultiWaveArbitraryWave  acpWave("acp_wave");



	inst()->startAcp( sig());

	acpWave.setPath(LOW_FREQUENCY);  	 // set Path
	acpWave.setLength(  128 );
	acpWave.setIncrement(1);	// 0 is 1 word
	inst()->memory()->createWaveform(sig(),&acpWave);
	inst()->setAcpLfOSRMode(sig(), 64,  FULLY_FILTERED );

	PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),50 ms );  // new FX

	inst()->armAcp(sig(),&acpWave);		// dummy capture to flush pipe
	PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),5 ms );
	inst()->startAcp( sig());
	PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),5 ms );
	inst()->waitForAcpCaptureFinish(sig());
	inst()->stopAcp(sig());


	//------------------------------------------------------------------------------------
	//--------------------------------- PMU setup ----------------------------------------
	//------------------------------------------------------------------------------------
	inst()->pmu()->turnOff(sig());
	inst()->pmu()->linkFS(sig(),  true );
	inst()->pmu()->setForceMode(sig(),VFIM );
	inst()->pmu()->setMultiple(sig(), 100 );
	inst()->pmu()->setVClampPositive(sig(),15 V) ;
	inst()->pmu()->setVClampNegative(sig(),-5 V) ;
	inst()->pmu()->setVMeasRange(sig(),11,-4);
	inst()->pmu()->setIMeasRange(sig(),0.02 );
	inst()->pmu()->setVForce(sig(), 0 V ,14 V);
	inst()->mux()->connect(sig()  , GND_SENSE , MUX_INTERN);
        inst()->mux()->connect(sig()  , PMU_PATH , MUX_SINGLE_P);


	//////////////////////////////////////////////////////////////////////////////////////////////////////////

        inst()->mux()->connect(sig(),SIGNAL_PATH_LF,MUX_SINGLE_P);
	inst()->setAcpLfLowPassFilter(sig(), F_25_KHZ );     //FILTER_1P2MHZ  FILTEDIG_HF_TERMINATION_50MHZ FILTER_BYPASS
	inst()->setAcpLfRange(sig(), 10 V , SINGLE_ENDED);

	PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );
	inst()->pmu()->turnOn(sig());
	PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),40 ms );

	//////////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////   SW start and SW trigger                              //////////////////////////
	//////////////////////////////////////////////////////////////////////////////////////////////////////////

        inst()->selectStartInput( sig() , TQ_SOFTWARE );
//        inst()->selectStepTrigger( sig(), TQ_DISABLE );

	inst()->pmu()->setVForce(sig(), -0.4 V ,14 V);
	PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),5 ms );
	inst()->armAcp(sig(),&acpWave);
	PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),5 ms );
	inst()->pmu()->setVForce(sig(), +0.0 V ,14 V);
	PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),5 ms );
	inst()->startAcp( sig());
	timeout=inst()->waitForAcpCaptureFinish(sig());
	if(!timeout)
	{
	   m_dlog->DLogTestMessage(0,"timeout1  !!!!");
	}
	inst()->stopAcp(sig());

	ACP_LOOP
	inst()->memory()->getWaveform(loopSignal,&acpWave);
	DspWaveform *acpDspWave = acpWave.getDspWaveform();
        acpDspWave->meanStdMeas(DspWaveform::wfcValue,&dcOffset, NULL, NULL, NULL );
	fail=displayDcDataOSI(testId,mw_chIdx,"LF ACP DC sPos","pmu meas"   ,U_V, 0 V ,dcOffset,100,100,100 mV,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
        acpDspWave->writeAwavFile("./dcInpPos1.awav");
	LOOP_END

	//////////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////   HW start and SW trigger                              //////////////////////////
	//////////////////////////////////////////////////////////////////////////////////////////////////////////

        inst()->selectStartInput( sig() ,TQ_RISING_EDGE_BP  );  //TQ_RISING_EDGE_BP TQ_RISING_EDGE_LB
//        inst()->selectStepTrigger( sig(), TQ_DISABLE );

        enableLineDriver(0  ,true);

        ACP_LOOP
        inst()->acp()->setEventDestination(slot() , adcMaskToChannel(loopSignal & 0xFF) , 0 /*line*/ ,EVTTYPE_MW_DIG_START )  ;
        LOOP_END

	inst()->pmu()->setVForce(sig(), 1 V ,14 V);
        PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );
        linePulse( 0 , 1 ms , true);// dummy to check if awg still not running when not armed
        PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );

	inst()->pmu()->setVForce(sig(), -1 V ,14 V);
	inst()->armAcp(sig(),&acpWave);
	PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),20 ms );

	inst()->pmu()->setVForce(sig(), 2 V ,14 V);
	PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),20 ms );
        linePulse( 0 , 1 ms , true);
//	inst()->startAcp(sig());
	PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),20 ms );
	timeout=inst()->waitForAcpCaptureFinish(sig());
	if(!timeout)
	{
	   m_dlog->DLogTestMessage(0,"timeout2  !!!!");
	}
	inst()->stopAcp(sig());
    testId += idStep_mw;
	ACP_LOOP
	inst()->memory()->getWaveform(loopSignal,&acpWave);
	DspWaveform *acpDspWave = acpWave.getDspWaveform();
        acpDspWave->meanStdMeas(DspWaveform::wfcValue,&dcOffset, NULL, NULL, NULL );
	fail=displayDcDataOSI(testId,mw_chIdx,"LF ACP DC sPos","pmu meas: HW start-SW trig"   ,U_V, 2.0 V ,dcOffset,100,100,100 mV,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
        acpDspWave->writeAwavFile("./dcInpPos2.awav");
	LOOP_END


	//////////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////   SW start and HW trigger                              //////////////////////////
	//////////////////////////////////////////////////////////////////////////////////////////////////////////

        inst()->selectStartInput( sig() ,TQ_SOFTWARE   );  //TQ_RISING_EDGE_BP TQ_RISING_EDGE_LB
        inst()->selectStepTrigger( sig(), TQ_RISING_EDGE_BP );
	
        enableLineDriver(1  ,true);

        ACP_LOOP
        inst()->acp()->setEventDestination(slot() , adcMaskToChannel(loopSignal & 0xFF) , 1 /*line*/ ,EVTTYPE_MW_DIG_TRIG )  ;
        LOOP_END

	inst()->pmu()->setVForce(sig(), 3 V ,14 V);
        PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );
        linePulse( 0 , 1 ms , true);// dummy to check if awg still not running when not armed
        linePulse( 1 , 1 ms , true);// dummy to check if awg still not running when not armed
        PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );

	inst()->pmu()->setVForce(sig(), -2 V ,14 V);
	inst()->armAcp(sig(),&acpWave);
	PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),20 ms );

	inst()->pmu()->setVForce(sig(), 4 V ,14 V);
	PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),20 ms );
        linePulse( 1 , 1 ms , true);
        inst()->startAcp(sig());
	PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),20 ms );
        for( n=0;n<128;n++)
	{
	   inst()->pmu()->setVForce(sig(),-0.01*n +5 V ,14 V);
	   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),2 ms );
           linePulse( 1 , 1 ms , true);
	}

        
	timeout=inst()->waitForAcpCaptureFinish(sig());
	if(!timeout)
	{
	m_dlog->DLogTestMessage(0,"timeout3  !!!!");
	}
	inst()->stopAcp(sig());
    testId += idStep_mw;
	ACP_LOOP
	inst()->memory()->getWaveform(loopSignal,&acpWave);
	DspWaveform *acpDspWave = acpWave.getDspWaveform();
        acpDspWave->meanStdMeas(DspWaveform::wfcValue,&dcOffset, NULL, NULL, NULL );
	fail=displayDcDataOSI(testId,mw_chIdx,"LF ACP DC sPos","pmu meas: SW start-HW trig"   ,U_V, 2.0 V ,dcOffset,100,100,100 mV,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
        acpDspWave->writeAwavFile("./dctriggRamp.awav");
	LOOP_END












	inst()->pmu()->turnOff(sig());

	inst()->mux()->connect(sig()  , PMU_PATH    , MUX_DISCONNECT);
	inst()->mux()->connect(sig()  , SIGNAL_PATH_LF , MUX_DISCONNECT);
        inst()->selectStartInput( sig() , TQ_SOFTWARE );
        inst()->selectStepTrigger( sig(), TQ_DISABLE );

	return( result());
}

void MultiWaveTestBlockXfer::registerTask()
{
}

bool MultiWaveTestBlockXfer::test()
{
	const char *testName = "Multiwave Blocktransfer Test";
	if (!m_title)
	{
    	m_dlog->useRegistry(localRegistryMW);
		m_dlog->DLogTestTitle(testName); 
	}
	setTestName(testName);
	int testId = 0;

	 // enable
   
	setChannel( allChannels() );	// enable all channels
	
	unsigned int memoryCount = 1024*1024;
	//unsigned int memorySize  = memoryCount * sizeof(signed int);
	
	std::vector<csc::UINT32> dataVector;
	std::vector<unsigned int> expVector;

	std::vector<unsigned char> syncVector;
	
	dataVector.resize( memoryCount );
	syncVector.resize( memoryCount );
	expVector.resize(memoryCount);

#if 0
	time_t currTime;
	time(&currTime);
	struct tm gmtimeBuf;
	struct tm *time_data = gmtime_r(&currTime, &gmtimeBuf);
	unsigned int seed = time_data->tm_year * 200 + (time_data->tm_mon + 1) * 100 + time_data->tm_mday;
#endif
	
#if 0
	unsigned int seed = 1;
#endif
	CH_LOOP;
	
		// fill with datas
	
	for(unsigned int i = 0; i < memoryCount; i++)
	{
#if 1
			dataVector[i] = i + mw_chIdx;
#else
			dataVector[i] =  rand_r(&seed);
			expVector[i] = dataVector[i];
#endif
	}

		// Download
	
	inst()->memory()->blockDownload(loopSignal,&dataVector[0],&syncVector[0],memoryCount,0);
	
#if 1
	LOOP_END;
	CH_LOOP;
#endif

	// clear datas

	for (int loopcnt=0; loopcnt<2; loopcnt++)
	{		
		
		for(unsigned int i = 0; i < memoryCount; i++)
		{
			dataVector[i] = 0;
			syncVector[i] = 0;
		}
		
			// download
		unsigned int failCount = 0;
		ostringstream resultTextStream;
		resultTextStream << "Testblock with Size " << memoryCount/1048576 << " MWord";	
	
		inst()->memory()->blockUpload(loopSignal,&dataVector[0],&syncVector[0],memoryCount,0);
		
		for(unsigned int j = 0; j < memoryCount; j++)
		{
		#if 1
					if(dataVector[j] != j + mw_chIdx)
		{
			//if (failCount<25)
			//	printf("FailVectorNr: %lu ReadData: %lx Data: %lx\n",j,dataVector[j], j + mw_chIdx);
			failCount++;
		}
		#else
					if(dataVector[j] != expVector[j])
		{
			//if (failCount<25)
			//	printf("FailVectorNr: %lu ReadData: %lx Data: %lx\n",j,dataVector[j], expVector[j]);
			failCount++;
		}
		#endif
		}
			
		displayDcDataOSI(testId,mw_chIdx,"Block test",resultTextStream.str(),U_INT,0 ,failCount,0,0,0,1.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
	}
		
	LOOP_END;
	
	return( result());
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////       MultiWaveTestDutIO                   ////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#if __SPI_BUS_TEST_
//Used only for SPI bus I/O testing which is currently not supported.
static signed int ReadTestGPIO(signed int testSlot, signed int rdMask)
{
   int modNum = (testSlot < 32) ? 0 : 1;
   PhxUtils::PhxWriteReg(I2C_CSR, modNum, testSlot, 1, I2C_INIT_USR);

   unsigned int wrVal = I2C_WR_START | I2C_WR_MODE | 0x47;
   //START, WR_SHFT, 1 byte shifted, read addr 0x47
   PhxUtils::PhxWriteReg(I2C_WR, modNum, testSlot, 1, wrVal);  //0x14000047
   wrVal = I2C_WR_RD_RST | I2C_WR_STOP;
   //RD_RST, STOP, RD_SHIFT, 1 byte shifted
   PhxUtils::PhxWriteReg(I2C_WR, modNum, testSlot, 1, wrVal);  //0x28000000
      
   signed int regBits = PhxUtils::PhxReadReg(I2C_RD, modNum, testSlot, 1);
   regBits &= rdMask;

   return(regBits);
}
#endif

static void getChanStr(int chanNum, std::string& chanStr, std::string& chanType)
{
   if (chanNum & 0x1)
      chanType = "ADC";
   else
      chanType = "DAC";

   switch(chanNum)
   {
      case 0:
      case 1:
         chanStr = "CH1";
         break;
      case 2:
      case 3:
         chanStr = "CH2";
         break;
      case 4:
      case 5:
         chanStr = "CH3";
         break;
      case 6:
      case 7:
         chanStr = "CH4";
         break;
      default:
         chanStr = "NO_CHAN";
   }
}

void MultiWaveTestDutIO::registerTask()
{
}

//MultiWaveTestDutIO test.  
//
//Test all DUT I/O connections using the multiwave finger board.
//NOTE: This is currently a Phoenix ONLY test.
//
//The pins are looped through in the following order that is pre-defined
//in file ???????
//1) CH1 DAC
//2) CH1 ADC
//3) CH2 DAC
//4) CH2 ADC
//5) CH3 DAC
//6) CH3 ADC
//7) CH4 DAC
//8) CH4 ADC
//
//NOTE: The channel looping is done by the macro CH_LOOP
//

bool MultiWaveTestDutIO::test()
{
   int testId = 0;
   int main_testId = 0;
   int ml_testId = 0;
   int chan_testId = 0;
   signed int localSlot = DiagSupportLib::GetSlotNumber();
 
   double results[8];
   double errLim = 20.0;  //Percentage allowable error

   bool localFail;

   CSCMultiWaveTypePmu *pmu;
   CSCMultiWaveTypeMux *mux;

   const char *testName = "Multiwave DUT IO Test";
   std::string testMsg;
   std::string testMsg2;
   std::string tmpMsg;

   if (!m_title)
   {
      m_dlog->useRegistry(localRegistryMW);
      m_dlog->DLogTestTitle(testName); 
   }

   Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
   int module;
   translator.systemSlot2physicalCageSlot(slot(), module);
   if(PhxUtils::isPhoenixSystem())
   {
        vector<std::string> fbNameList = {"LTXC_PHX_FINGER_MWAVE", "LTXC_FB_MWAVE"};
        if (DCVAPI::DiagSupportAPI::rightFingerBoard(PhxUtils::getMainStreet(module),
            slot(), fbNameList) == false)
        {
            m_dlog->DLogFailMessage(slot(), 0, 0, "Finger board does not match what the test expects",
                " LTXC_PHX_FINGER_MWAVE or LTXC_FB_MWAVE PN 974-1394");
            return true;
        } else {
            std::stringstream slotName;
            slotName << "Slot" << slot();
            LTXC::Core::Resource slotRsrc(slotName.str());    

            if(atoi(slotRsrc.getInstrument().getId().variationId().c_str()) >= 50) // rev 50+ is MW2
            {
                int dashNum = DiagSupportLib::getFingerDashNum(); // get fingercard rev
                if(dashNum == 0) // fingercard rev 0 is v1, rev 1 is v2
                {
                    m_dlog->DLogFailMessage(slot(), 0, 0, "Found PN 974-1394-00 expects",
                        " PN 974-1394-01");
                    return true;
                }
            }
        }
   }

   setTestName(testName);

   setChannel( allChannels() );	// enable all channels

   //__FIX_ME__
   //Need to test for existance of proper loadboard and
   //finger boards here!

// disconnect everything
   pmu = inst()->pmu();
   mux = inst()->mux();
   mux->connect(sig()  , CAL_BUS , MUX_DISCONNECT);
   mux->connect(sig()  , PMU_PATH , MUX_DISCONNECT);

   pmu->setForceMode(sig(), VFIM );

   //                   V    VRange
   pmu->setVForce(sig(),0 V, 14 V);

   //                   I     IRange
   pmu->setIForce(sig(),0 mA, 25 mA);

   //                      Count
   pmu->setMultiple(sig(), 100 );

   pmu->setVClampPositive(sig(), 15 V) ;

   pmu->setVClampNegative(sig(), -5 V) ;

   //                        Range  not used
   pmu->setVMeasRange(sig(), 11,    -4);


//Test output connections set 1: ADC P, ADC N, DAC P, DAC N
//
//For each of these outputs the finger board has two 10K resistors
//in series to ground.   NOTE: the middle of the two is connected
//to XXX P/N Sense but this node is open for this test so the net effect
//is 20K to ground.  By forcing 1V across these resistors we should
//measure 50uA.
//
//Test setup:
//ADC PMU force 1V
//Connect resource being tested:
//  DAC P:
//    DAC P   (close Kx045)
//    DAC P S (open  Kx031)
//
//  ADC P: 
//    ADC P   (close Kx002)
//    ADC P S (open  Kx005)
//
//  DAC N:
//    DAC N   (close Kx049)
//    DAC N S (open  Kx034)
//
//  ADC N:
//    ADC N   (close Kx033)
//    ADC N S (open  Kx036)
//
//ALL
//  Internal kelvin    (open  Dx014/Dx026)
//  Internal GND sense (open  Dx020/Dx028)
//
//Test sequence:
//Expected I = 1V across 20K = 50uA
//1) Measure I with CH1 DAC PMU P
//2) Measure I with CH1 ADC PMU P
//3) Measure I with CH2 DAC PMU P
//4) Measure I with CH2 ADC PMU P
//5) Measure I with CH3 DAC PMU P
//6) Measure I with CH3 ADC PMU P
//7) Measure I with CH4 DAC PMU P
//8) Measure I with CH4 ADC PMU P
//Repeat test sequence for PMU N

   pmu->setIMeasRange(sig(), 200 uA);

//------------------------------------------------
//------------------------------------------------
//Test 'N' signals
//------------------------------------------------
//------------------------------------------------
   mux->connect(sig(), GND_SENSE, MUX_INTERN);
   mux->connect(sig(), PMU_PATH,  MUX_SINGLE_P);

   pmu->linkFS(sig(),  true );  //internal kelvin?
   pmu->turnOn(sig());

   ml_testId = main_testId;

   testId = chan_testId;

   ML_BEGIN;	 //BEGIN Measurement Loop  NOTE: MACRO!

   localFail = false;	 

   pmu->setVForce(sig(), 1.0 V, 14 V);

   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );
   pmu->trigger(sig());
   chan_testId = ml_testId;

   CH_LOOP;  //BEGIN Channel Loop  NOTE: MACRO!

   getChanStr(mw_chIdx, testMsg, tmpMsg);
   testMsg2 = tmpMsg + "_P";

   pmu->getMeasValueI(loopSignal, results[mw_chIdx]);

   localFail += displayDcDataOSI(testId,
                                 mw_chIdx,     //channel
                                 testMsg,      //testName
                                 testMsg2,     //resultName
                                 U_A,          //unit
                                 50 uA,        //expectValue
                                 results[mw_chIdx],  //actualValue
                                 errLim,           //high %GB
                                 errLim,           //low %GB
                                 0.0,          //offsetAdj,
                                 100.0,        //rngError,
                                 0,            //useFsrError
                                 0,            //fsrError
                                 0,            //fsRange
                                 0,            //calVal
                                 localSlot);   //slot

   LOOP_END;  //END Channel Loop

   ML_END(localFail);  //END Measurement Loop

   pmu->turnOff(sig());
   mux->connect(sig()  , CAL_BUS , MUX_DISCONNECT);
   mux->connect(sig()  , PMU_PATH , MUX_DISCONNECT);

//------------------------------------------------
//------------------------------------------------
//Test 'N' signals
//------------------------------------------------
//------------------------------------------------
   mux->connect(sig(), GND_SENSE, MUX_INTERN);
   mux->connect(sig(), PMU_PATH,  MUX_SINGLE_N);

   pmu->linkFS(sig(),  true );  //internal kelvin?
   pmu->turnOn(sig());

   chan_testId += 1000;

   localFail = false;	 

   ML_BEGIN;	 //BEGIN Measurement Loop

   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );
   pmu->trigger(sig());

   CH_LOOP;  //BEGIN Channel Loop

   testId = chan_testId;
   getChanStr(mw_chIdx, testMsg, tmpMsg);
   testMsg2 = tmpMsg + "_N";

   pmu->getMeasValueI(loopSignal, results[mw_chIdx]);

   localFail += displayDcDataOSI(testId, mw_chIdx,
                                 testMsg, testMsg2,
                                 U_A,
                                 50 uA, results[mw_chIdx],
                                 errLim, errLim, //GB
                                 0.0, 100.0, 0, 0, 0, 0,
                                 localSlot);

   LOOP_END;  //END Channel Loop

   ML_END(localFail);  //END Measurement Loop

   pmu->turnOff(sig());
   mux->connect(sig()  , CAL_BUS , MUX_DISCONNECT);
   mux->connect(sig()  , PMU_PATH , MUX_DISCONNECT);

//--------------------
//Test output connections set 2: ADC P S, ADC N S, DAC P S, DAC N S
//
//For each of these outputs the finger board has two 10K resistors
//in series to ground.  The middle of the two is connected to XXX P/N
//Sense so by forcing 1V across these resistors we should measure 100uA.
//
//Test setup:
//ADC PMU force 1V
//Connect resource being tested:
//  DAC P:
//    DAC P   (close Kx045)
//    DAC P S (close Kx031)
//
//  ADC P: 
//    ADC P   (close Kx002)
//    ADC P S (close Kx005)
//
//  DAC N:
//    DAC N   (close Kx049)
//    DAC N S (close Kx034)
//
//  ADC N:
//    ADC N   (close Kx033)
//    ADC N S (close Kx036)
//
//ALL
//  External kelvin    (close Dx014/Dx026)
//  Internal GND sense (open  Dx020/Dx028)
//
//Test sequence:
//Expected I = 1V across 20K = 50uA
//1) Measure I with CH1 DAC PMU P
//2) Measure I with CH1 ADC PMU P
//3) Measure I with CH2 DAC PMU P
//4) Measure I with CH2 ADC PMU P
//5) Measure I with CH3 DAC PMU P
//6) Measure I with CH3 ADC PMU P
//7) Measure I with CH4 DAC PMU P
//8) Measure I with CH4 ADC PMU P
//Repeat test sequence for PMU N

//------------------------------------------------
//------------------------------------------------
//Test remote sense P signals
//------------------------------------------------
//------------------------------------------------
   mux->connect(sig(), GND_SENSE, MUX_INTERN);
   mux->connect(sig(), PMU_PATH,  MUX_KELVIN_P);

   pmu->linkFS(sig(),  false );  //external kelvin?
   pmu->turnOn(sig());

   localFail = false;	 

   chan_testId += 1000;

   ML_BEGIN;	 //BEGIN Measurement Loop

   pmu->setVForce(sig(), 0.5 V, 14 V);

   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );
   pmu->trigger(sig());

   CH_LOOP;  //BEGIN Channel Loop

   testId = chan_testId;
   getChanStr(mw_chIdx, testMsg, tmpMsg);
   testMsg2 = tmpMsg + "_P_S";

   pmu->getMeasValueI(loopSignal, results[mw_chIdx]);

   localFail += displayDcDataOSI(testId, mw_chIdx,
                                 testMsg, testMsg2,
                                 U_A,
                                 80 uA, results[mw_chIdx],
                                 50.0, 50.0, //GB
                                 0.0, 100.0, 0, 0, 0, 0,
                                 localSlot);

   LOOP_END;  //END Channel Loop

   ML_END(localFail);  //END Measurement Loop

   pmu->turnOff(sig());
   mux->connect(sig()  , CAL_BUS , MUX_DISCONNECT);
   mux->connect(sig()  , PMU_PATH , MUX_DISCONNECT);

//------------------------------------------------
//------------------------------------------------
//Test remote sense N signals
//------------------------------------------------
//------------------------------------------------
   mux->connect(sig(), GND_SENSE, MUX_INTERN);
   mux->connect(sig(), PMU_PATH,  MUX_KELVIN_N);

   pmu->linkFS(sig(),  false );  //external kelvin?
   pmu->turnOn(sig());

   localFail = false;	 

   chan_testId += 1000;

   ML_BEGIN;	 //BEGIN Measurement Loop

   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );
   pmu->trigger(sig());

   CH_LOOP;  //BEGIN Channel Loop

   testId = chan_testId;
   getChanStr(mw_chIdx, testMsg, tmpMsg);
   testMsg2 = tmpMsg + "_N_S";

   pmu->getMeasValueI(loopSignal, results[mw_chIdx]);

   localFail += displayDcDataOSI(testId, mw_chIdx,
                                 testMsg, testMsg2,
                                 U_A,
                                 80 uA, results[mw_chIdx],
                                 50.0, 50.0, //GB
                                 0.0, 100.0, 0, 0, 0, 0,
                                 localSlot);

   LOOP_END;  //END Channel Loop

   ML_END(localFail);  //END Measurement Loop

   pmu->turnOff(sig());
   mux->connect(sig()  , CAL_BUS , MUX_DISCONNECT);
   mux->connect(sig()  , PMU_PATH , MUX_DISCONNECT);

   //DAC/ADC GND S
   //Set up PMU for remote kelvin and extern GND sense.
   //Set up PMU to force 1mA.  The PMU will attempt to force
   //20V but get clamped.

   pmu->setForceMode(sig(), IFVM );

   pmu->setVClampPositive(sig(), 10 V) ;
   pmu->setVClampNegative(sig(), -5 V) ;

   mux->connect(sig(), GND_SENSE, MUX_INTERN);
   mux->connect(sig(), PMU_PATH,  MUX_KELVIN_P);

   pmu->linkFS(sig(),  false );  //external kelvin?
   pmu->turnOn(sig());

   localFail = false;	 

   chan_testId += 1000;

   ML_BEGIN;	 //BEGIN Measurement Loop

   pmu->setIForce(sig(), 1.0 mA, 2.0 mA);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );
   pmu->trigger(sig());

   CH_LOOP;  //BEGIN Channel Loop

   testId = chan_testId;
   getChanStr(mw_chIdx, testMsg, tmpMsg);
   testMsg2 = tmpMsg + "_GND_S";

   pmu->getMeasValueV(loopSignal, results[mw_chIdx]);

   localFail += displayDcDataOSI(testId, mw_chIdx,
                                 testMsg, testMsg2,
                                 U_V,
                                 3.35, results[mw_chIdx],
                                 errLim, errLim, //GB
                                 0.0, 100.0, 0, 0, 0, 0,
                                 localSlot);

   LOOP_END;  //END Channel Loop

   ML_END(localFail);  //END Measurement Loop

   pmu->turnOff(sig());
   mux->connect(sig()  , CAL_BUS , MUX_DISCONNECT);
   mux->connect(sig()  , PMU_PATH , MUX_DISCONNECT);

//------------------------------------------------
//------------------------------------------------
//Test VCOMM signals
//------------------------------------------------
//------------------------------------------------

   chan_testId += 1000;
   localFail = false;	 

   pmu->setForceMode(sig(), IFVM );

   pmu->setVClampPositive(sig(), 14 V) ;
   pmu->setVClampNegative(sig(), 0 V) ;

   mux->connect(sig(), GND_SENSE, MUX_INTERN);
   mux->connect(sig(), PMU_PATH,  MUX_KELVIN_N);
   mux->connect(sig(), SIGNAL_PATH_LF, MUX_VCM_SENSE_EXTERN, -1); // DAC channels only

   pmu->linkFS(sig(),  false );  //external kelvin?
   pmu->turnOn(sig());

   pmu->setIForce(sig(), 1.6 mA, 2.0 mA);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );
   pmu->trigger(sig());

   ML_BEGIN;	 //BEGIN Measurement Loop

   CH_LOOP;  //BEGIN Channel Loop

   switch (mw_chIdx)
   {
      case 1:
      case 3:
      case 5:
      case 7:
         continue;
   }
   testId = chan_testId;
   getChanStr(mw_chIdx, testMsg, tmpMsg);
   testMsg2 = "DAC_VCOMM";

   pmu->getMeasValueV(loopSignal, results[mw_chIdx]);

   localFail += displayDcDataOSI(testId, mw_chIdx,
                                 testMsg, testMsg2,
                                 U_V,
                                 5.85, results[mw_chIdx],
                                 14.53, 14.53, //GB
                                 0.0, 100.0, 0, 0, 0, 0,
                                 localSlot);

   LOOP_END;  //END Channel Loop

   ML_END(localFail);  //END Measurement Loop

   pmu->turnOff(sig());
   mux->connect(sig()  , SIGNAL_PATH_LF, MUX_VCM_SENSE_INTERN, -1);
   mux->connect(sig()  , SIGNAL_PATH_LF, MUX_DISCONNECT,        0);
   mux->connect(sig()  , CAL_BUS ,       MUX_DISCONNECT);
   mux->connect(sig()  , PMU_PATH ,      MUX_DISCONNECT);

#if __SPI_BUS_TEST_

   //SPI bus connections
   //  SPI_RESET* - connected to GPIO4
   //  SPI_SCLK   - connected to GPIO5
   //  SPI_SDI    - connected to GPIO6
   //  SPI_SDO    - connected to GPIO7
   //

   signed int addrOffset = 0;
   signed int expDat, rdDat;

   unsigned int boardVersion = inst()->getBoardVersion(sig());
   if(boardVersion >=3 )
      addrOffset=0x1000;

   //Set up I2C MUX on MainStreet
   signed int masterSDU = translator.physicalCageSlot2systemSlot(module, 0); // assuming sdu on slot0 of the module
   PhxUtils::PhxWriteReg(I2C_CSR, masterSDU, 1, I2C_INIT_USR);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 100 ms );  
   PhxUtils::DmdBus_waitSecDly(masterSDU, 100 ms );  

   //Reset I2C MUX on MainStreet
   PhxUtils::PhxWriteReg(I2C_WR, masterSDU, 1, I2C_CTL_BITS | 0xE0);  //Clear bank 0
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 100 ms );  
   PhxUtils::DmdBus_waitSecDly(masterSDU, 100 ms );  

   PhxUtils::PhxWriteReg(I2C_WR, masterSDU, 1, I2C_CTL_BITS | 0xE2);  //Clear bank 1
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 100 ms );  

   PhxUtils::PhxWriteReg(I2C_WR, masterSDU, 1, I2C_CTL_BITS | 0xE4);  //Clear bank 2
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 100 ms );  
   PhxUtils::DmdBus_waitSecDly(masterSDU, 100 ms );  

   //Create bits for selecting localSlot
   signed int byte0 = 0xE0 | (int((localSlot & 0x1F) / 8) << 1);        //Which MUX - 0xE0, 0xE2, 0xE4
   signed int byte1 = (1 << (localSlot & 0x7)) << I2C_WR_BYTE1_OFFSET;  //Shift slot into byte1
   unsigned int selectBits = I2C_CTL_BITS | byte1 | byte0;

   //Set up I2C MUX on MainStreet to talk to localSlot
   PhxUtils::PhxWriteReg(I2C_WR, masterSDU, 1, selectBits);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 100 ms );  
   PhxUtils::DmdBus_waitSecDly(masterSDU, 100 ms );  


   //Write all SPI lines low in FPGA
   inst()->writeReg( slot(), 0x48+addrOffset, 0x0, 0.0);

   //Read GPIO lines on MWave finger card via I2C through master SDU
   //here - expect 0x08 (GPIO bit 3) due to SPI_RESET being inverted
   //output
   expDat = 0x08;
   rdDat = ReadTestGPIO(localSlot, 0x08);

   localFail += m_dlog->DLog(testId, localSlot, mw_chIdx,
                             rdDat, expDat, expDat, expDat,
                             DCV::DLOG_SCALE_NONE,
                             DCV::DLOG_UNIT_HEX32,
                             "All SPI lines reset", 0);

   //Write GPIO lines all high here

   //Write SPI_RESET* high in FPGA
   inst()->writeReg( slot(), 0x48+addrOffset, 0x1, 0.0);

   //Read GPIO lines on MWave finger card
   //Expect 0x00 due to SPI_RESET being inverted output
   expDat = 0x00;
   rdDat = ReadTestGPIO(localSlot, 0x08);

   localFail += m_dlog->DLog(testId, localSlot, mw_chIdx,
                             rdDat, expDat, expDat, expDat,
                             DCV::DLOG_SCALE_NONE,
                             DCV::DLOG_UNIT_HEX32,
                             "Set SPI_RESET*", 0);

   //Write SPI_CLK high in FPGA
   inst()->writeReg( slot(), 0x48+addrOffset, 0x2, 0.0);

   //Read GPIO lines on MWave finger card here
   //Expect 0x10 (GPIO bit 4)
   expDat = 0x10;
   rdDat = ReadTestGPIO(localSlot, 0xE0);

   localFail += m_dlog->DLog(testId, localSlot, mw_chIdx,
                             rdDat, expDat, expDat, expDat,
                             DCV::DLOG_SCALE_NONE,
                             DCV::DLOG_UNIT_HEX32,
                             "Set SPI_SLK", 0);

   //Write SPI_SDI high in FPGA
   inst()->writeReg( slot(), 0x48+addrOffset, 0x4, 0.0);

   //Read GPIO lines on MWave finger card here
   //Expect 0x20 (GPIO bit 5)
   expDat = 0x20;
   rdDat = ReadTestGPIO(localSlot, 0xE0);

   localFail += m_dlog->DLog(testId, localSlot, mw_chIdx,
                             rdDat, expDat, expDat, expDat,
                             DCV::DLOG_SCALE_NONE,
                             DCV::DLOG_UNIT_HEX32,
                             "Set SPI_SDI", 0);

   //Reset SPI_SDI in FPGA
   inst()->writeReg( slot(), 0x48+addrOffset, 0x0, 0.0);

   //Set GPIO bit 6 high on MWave finger card
   signed int I2C_WR_Base = I2C_CTL_BITS | 0x46;
   signed int wrDat = 0x40 << I2C_WR_BYTE1_OFFSET;
   PhxUtils::PhxWriteReg(I2C_CSR, masterSDU, 1, I2C_INIT_USR);
   PhxUtils::PhxWriteReg(I2C_WR, masterSDU, 1, wrDat | I2C_WR_Base);

   expDat = 0x40;

   //Read register to see if SPI_SDO bit is set in FPGA.
   csc::UINT32 data;
   inst()->readReg(slot(), 0x48+addrOffset, data, 0.0);
   rdDat &= data & 0x40;

   localFail += m_dlog->DLog(testId, localSlot, mw_chIdx,
                             rdDat, expDat, expDat, expDat,
                             DCV::DLOG_SCALE_NONE,
                             DCV::DLOG_UNIT_HEX32,
                             "Set SPI_SDO", 0);
#endif

#if __OTHER_TESTS_

   //Trigger input 1-4 - connected to GPIO1
   //Force GPIO1 to cause trigger
   //
   //__FIX_ME__
   //HOW TO TEST?????

   //Serial line connections 
   //  SDA0 - connected to GPIO2
   //  SCL0 - connected to GPIO3
   //
   //__FIX_ME__
   //HOW TO TEST?????

#endif

   return( result());
}

//**************************************************************************************
// The content of the test empty, it is used to perform the eot under the base class
// to clean up the multiwave settings.
//**************************************************************************************
void MultiWaveCleanUp::registerTask()
{
}

bool MultiWaveCleanUp::test()
{	
	
	const char *testName = "Multiwave Clean Up Test";
	if (!m_title)
	{
    	m_dlog->useRegistry(localRegistryMW);
    	m_dlog->DLogTestTitle(testName); 
	}
	setTestName(testName);

	signed int localSlot = DiagSupportLib::GetSlotNumber();
	m_dlog->DLogPassMessage(localSlot, 0, 0, "Clean up is done.", "");

	return true;
}


//*********************************************************************
//* To reset cal data in the EEPROM to zero
//*********************************************************************
void MultiWaveCalEEPromResetToZero::registerTask()
{
}

bool MultiWaveCalEEPromResetToZero::test()
{
	
	const char* 	testName 	= "Reset MWAVE EEPROM Cal Data";

	m_dlog->useRegistry(localRegistryMW);
  	m_dlog->DLogTestTitle(testName);
	setTestName(testName);
	int global_slot = DiagSupportLib::GetSlotNumber();

	Core::TesterBusIf  tbus;
	Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(global_slot));
	int testerMode = CSCTesterMode::getInstance()->getTesterMode();
	if (testerMode == csc::keOffline || testerMode == csc::keSimulation)
	{
	}
	else
	{
		for (unsigned int k = 0; k < 512 * 4; k++ )
		{
			inst()->eeprom()->writeBufferd(sig(), k, 0uL);
		}
		inst()->eeprom()->flushBuffer(sig());
	}
	m_dlog->DLogPassMessage(global_slot, TR_NO_INT, 0, "Reset Mwave EEPROM cal data complete.", "");
	
	return true;
}




/****************************SPR#142798 added June 10,2012*******************************
 The following methods store  cal data from EEPROM to a file and restore it from the file.
 It is a Save and Restore cal data utility
 Use char parameter user interface to make the slot selection for mwave 
******************************************************************************************/

//CSCCalEEPRomStoreWrapper::CSCCalEEPRomStoreWrapper() { }

//CSCCalEEPRomStoreWrapper::~CSCCalEEPRomStoreWrapper() { }

void MultiWaveCalEEPRomStoreWrapper::registerTask()
{
}
/*******************************SPR#142798 added June 10,2012***************************
Method: 		int CSCCalEEPRomStoreWrapper::runTask()
Description :	This method saves the cal data from EEPROM into a file
Input :       None
Output :      None
******************************************************************************************/	
bool MultiWaveCalEEPRomStoreWrapper::test()
{
	
	const char* 	testName 	= "Store MWAVE EEPROM CAL Data";
	m_dlog->useRegistry(localRegistryMW);
  m_dlog->DLogTestTitle(testName);
	setTestName(testName);
	int result = keTR_PASSED ;
	char			 calfile[512];
	std::string		 serial_number;  // Serial number for the cardrmirakhu_UOP_142798

	try
	{
		int global_slot = DiagSupportLib::GetSlotNumber();

		Core::TesterBusIf  tbus;
		Core::Instrument *instrumt(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(global_slot));
		if (instrumt)
		serial_number = instrumt->getId().serialNum();
		int testerMode = CSCTesterMode::getInstance()->getTesterMode();
		if (testerMode == csc::keOffline || testerMode == csc::keSimulation){
		char *tester_name;
		tester_name = getenv("LTX_TESTER");
		snprintf(calfile, 512, "/opt/ltx/testers/%s/calfiles/MWAVE_Cal_Slot_%d_SN_%s", tester_name, global_slot, serial_number.c_str());
    }
	  else
	  {
		   sprintf(calfile, "/opt/ltx_nic/calfiles/MWAVE_Cal_Slot_%d_SN_%s", global_slot, serial_number.c_str());
   	}
		
		csc::UINT32 calData[2048];

    int testId = 0;
   	for(unsigned int i=0; i < 2048;i++)   // store
   	{
    	  inst()->eeprom()->read(sig(),i,calData[i]);
			 
   	}
      int Index = 0;
		  // save the vector received from EEPROM into a file at the above defined location 
			ofstream ofs(calfile,ios::binary);
			int size_in = sizeof(calData);
      //ofs.write((const char*)&size_in,sizeof(unsigned int));
      ofs.write((const char*)&calData[0],2048*4);
			//,size_in*sizeof(unsigned int));
      ofs.close();
			m_dlog->DLogPassMessage(global_slot, TR_NO_INT, 0, "Store data from EEPROM Done", "");
	}
	catch (CSCErrorException  &e)
	{
     cout << "  Error in Store data from EEPROM method"<<e.getMessage().c_str() << endl;
		 cout << "  Error in Store data from EEPROM method"<<e.getInternalMessage().c_str() << endl;

	}
	catch (exception  &e)
	{
     
		 cout << "Error in Store method " << e.what()<< endl;
	}
	
	return true;
	
}


/************************SPR#142798 Added June 10,2012**********************
The following methods are related to restoring data from a file into EEPROM
****************************************************************************/


void MultiWaveCalEEPRomRestoreWrapper::registerTask()
{	

}
/*******************************SPR#142798 added June 10, 2012****************
Method: 		int CSCCalEEPRomRestoreWrapper::runTask()
Description :	This method restores the cal data from a file to EEPROM
Input :       None
Output :      None
*******************************************************************************/	
bool MultiWaveCalEEPRomRestoreWrapper::test()
{
	
	const char* 	testName 	= "Restore MWAVE EEPROM CAL Data";
	m_dlog->useRegistry(localRegistryMW);
	m_dlog->DLogTestTitle(testName);
	setTestName(testName);
	int result = keTR_PASSED ;
	char	calfile[512];
	std::string		 serial_number;

	int global_slot = DiagSupportLib::GetSlotNumber();
	{

  Core::TesterBusIf tbus;
	Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(global_slot));
	if (instr)
	serial_number = instr->getId().serialNum();
  int testerMode = CSCTesterMode::getInstance()->getTesterMode();
  if (testerMode == csc::keOffline || testerMode == csc::keSimulation){
	char *tester_name;
	tester_name = getenv("LTX_TESTER");
	snprintf(calfile, 512, "/opt/ltx/testers/%s/calfiles/MWAVE_Cal_Slot_%d_SN_%s", tester_name, global_slot, serial_number.c_str());
  }
  else
  {
		   sprintf(calfile, "/opt/ltx_nic/calfiles/MWAVE_Cal_Slot_%d_SN_%s", global_slot, serial_number.c_str());
 	}
	try
	{
      ifstream ifs(calfile, ios::binary);
			int size_out;
      csc::UINT32 calData[2048*4];
			//ifs.read((char*)&size_out,sizeof(unsigned int));
      //outData.resize(size_out);
			ifs.read((char*)&calData[0],2048*4);


			//size_out*sizeof(unsigned int));

  	 for(unsigned int i=0; i < 2048;i++)   // store
  	 {
     	 inst()->eeprom()->writeBufferd(sig(),i,calData[i]);
   	 }
	   inst()->eeprom()->flushBuffer(sig());	// to eeprom


			m_dlog->DLogPassMessage(global_slot, TR_NO_INT, 0, "Restore data to EEPROM Done", "");

	}	
	catch (CSCErrorException  &e)
	{
     cout << "  Error in Restore data to EEPROM method"<<e.getMessage().c_str() << endl;
		 cout << "  Error in Restore data to EEPROM method"<<e.getInternalMessage().c_str() << endl;
	}
	catch (exception  &e)
	{
     
		 cout << "Error in restore method " << e.what()<< endl;
	}
	}  // for i

return true;	
}
