#include <stdlib.h>
#include <algorithm>

#include  <sched.h>
#include  <error.h>
#include  <errno.h>

#include "CSCMessageDriverInterface.h"

#include <string>
#include "CSCDps16Eeprom.h"
#include <vector>
#include <map>

#include "instrument_generic/generic/Instrument.h"       // LTXC::Core::Resource::Instrument
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"       // for Core::ThreadInfo

using namespace LTXC;
using LTXC::Cosmos::MicroSecDelay;


/**************************************************************
 *
 *
 */

/**************************************************************
 *
 *
 */
CSCDps16Eeprom::CSCDps16Eeprom(csc::UINT32 slot) :
  m_slot ( slot ),
  m_pInstInfo(CSCMessageDriverInterface::getInstance()->getInstInfoObj(m_slot)),
  m_dmdBus(m_pInstInfo->getInstr().getBus().getRegisterBus("DmdBus"))
  
{
  m_writeDelay = 200;

  char *delay = getenv("DELAY");
  if ( delay != 0 ) m_writeDelay = atoi ( delay );
}

/**************************************************************
 *
 *
 */
void CSCDps16Eeprom::writeWordToReg ( unsigned int regAddress, unsigned int data )
{
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  reg.setRegisterBus( m_dmdBus );
  reg.write(regAddress, data);
}

/**************************************************************
 *
 *
 */
unsigned int CSCDps16Eeprom::readWord ( unsigned int address )
{
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  reg.setRegisterBus( m_dmdBus );
  return reg.read(toDpsBrdCalEpromAdrs(address)) & 0xFFFF;
}

/**************************************************************
 *
 *
 */
void CSCDps16Eeprom::writeWord ( unsigned int eePromIndex, unsigned int data ) 
{
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  reg.setRegisterBus( m_dmdBus );
  reg.write(toDpsBrdCalEpromAdrs(eePromIndex), data);
}

/**************************************************************
 *
 * If while the eeprom is in the process of doing an internal
 *  write two consective reads from the same loacation is done
 *  it will result in data and not data. 
 *     That is if for example if we read from location 0 and get
 *     0x123 the first time the next read from the same location
 *     will result in 0xEDC. 
 *
 * When two reads from the same location result in the same data
 *    the eeprom is done with the internal update.
 *
 */
void CSCDps16Eeprom::waitForEepromWriteToBeDone( )
{
  unsigned int data;

  data = readWord ( 0 );

  int i;
  for ( i = 0 ; i < 1000; i++ ) {
    unsigned int newData = readWord ( 0 );
    if ( data == newData ) break;
    else data = newData;
    MicroSecDelay::wait ( 10 );
  }

}

/**************************************************************
 *
 *
 */
void CSCDps16Eeprom::enableEepromForDataWrite ( )
{
  writeWord(0x5555, 0xAAAA );
  writeWord(0x2AAA, 0x5555 );
  writeWord(0x5555, 0xA0A0 );
}

/**************************************************************
 *
 *
 */
const std::vector<unsigned int>& CSCDps16Eeprom::padEepromData ( const std::vector<unsigned int>& userData,
							 std::vector<unsigned int>& padedData,
							 unsigned int& startAddress)
{

  int paddingAtHead = startAddress % dpsEepromSegmentSize;

  if ( ( paddingAtHead == 0 ) && ((userData.size ( ) % dpsEepromSegmentSize) == 0 ) ) return userData;

  if( paddingAtHead != 0 ) {
    startAddress -= paddingAtHead;
    std::vector<unsigned int> epromData;
    readFromEeprom ( epromData, startAddress, paddingAtHead );
    for ( size_t i = 0 ; i < epromData.size ( ); i++ ) {
      padedData.push_back ( epromData[ i ] );
    }
  }
   
  for ( size_t i = 0 ; i < userData.size ( ); i++ ) {
    padedData.push_back ( userData[ i ] );
  }

  int paddingAtTail = dpsEepromSegmentSize - (padedData.size ( ) % dpsEepromSegmentSize);

  if ( paddingAtTail != 0 ) {
    std::vector<unsigned int> epromData;
    readFromEeprom ( epromData, startAddress + padedData.size( ), paddingAtTail );
    for ( size_t i = 0 ; i < epromData.size ( ); i++ ) {
      padedData.push_back ( epromData[ i ] );
    }
  }

  return padedData;
}

/**************************************************************
 *
 *
 */
bool CSCDps16Eeprom::validEepromWrite ( const std::vector<unsigned int>& data, 
					int dataVectorStartIndex, int numberOfData,
					unsigned int startAddress  )
{
    std::vector<unsigned int> eepromData;

    readFromEeprom ( eepromData, startAddress, numberOfData );

    bool valid;
    valid = std::equal ( eepromData.begin ( ), eepromData.end ( ), 
			 data.begin ( ) + dataVectorStartIndex );

    if ( valid == false ) {
	static bool debug = false;
	for ( int i = 0 ; i < numberOfData; i++ ) {
	    if ( eepromData[ i ] != data[ i + dataVectorStartIndex ] ) {
		if ( debug ) std::cout << " eepromData " << eepromData[ i ] << " data " 
				       << data [ i + dataVectorStartIndex ] << std::endl;
	    }
	}
    }

    return valid;
}

/**************************************************************
 *
 */
void CSCDps16Eeprom:: askDpsToHoldOffWritesAndBufferTheData ( )
{
    writeWordToReg ( dps16::dpsResetAndStatus, 1 << 12 );
}

/**************************************************************
 *
 */
void CSCDps16Eeprom::askDpsToWriteTheBufferedData ( )
{
    writeWordToReg ( dps16::dpsResetAndStatus, 1 << 13 );
}

/**************************************************************
 *
 */
bool CSCDps16Eeprom::writeOneSegmentToEeprom ( const std::vector<unsigned int>& data, 
					     int vectorIndex,
					     unsigned int startAddress,
					     bool validate )
{
  int numberOfTrys = 0;
  bool writeHasError = false;

  do {
    if ( numberOfTrys > 0 ) std::cout << "**************** TRYING AGAIN " << startAddress << std::endl;

    askDpsToHoldOffWritesAndBufferTheData ( );

    enableEepromForDataWrite ( );

    for (  int i = 0 ; i < dpsEepromSegmentSize; i++ ) {
      writeWord ( startAddress + i , data[ i + vectorIndex ] );
    }

    askDpsToWriteTheBufferedData ( );

    // wait for the dps to transfer the data to the EEPROM and
    // the EEProm to start writting (150 us)
    MicroSecDelay::wait ( 150  + 50);

    waitForEepromWriteToBeDone( );

    if ( validate ) writeHasError = ( validEepromWrite ( data, vectorIndex, 128, startAddress ) == false ) ;

  } while ( writeHasError && (++numberOfTrys < 4));

  if ( numberOfTrys >= 4 )   std::cout << "!!!!!!!!!!!!!!!!!!!!!!! Error At " << startAddress << std::endl;

  return true;

}

/**************************************************************
 *
 *
 */
void CSCDps16Eeprom::readFromEeprom ( std::vector<unsigned int>& data,
				    unsigned int startAddress, int numberOfBytes )
{
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  reg.setRegisterBus( m_dmdBus );

  for ( int i = 0 ; i < numberOfBytes; i++ )
    data.push_back (reg.read(toDpsBrdCalEpromAdrs(startAddress + i)) & 0xFFFF);
}


/**************************************************************
 *
 *
 */
bool CSCDps16Eeprom::writeToEeprom ( const std::vector<unsigned int>& data, 
				   unsigned int startAddress,
				   bool validate)
{

  std::vector<unsigned int> padedData;

  const std::vector<unsigned int>& dataToEeprom = padEepromData ( data, padedData, startAddress );

  for ( size_t dataIndex = 0 ; dataIndex < dataToEeprom.size ( ) ; dataIndex += dpsEepromSegmentSize ) {
    writeOneSegmentToEeprom ( dataToEeprom, dataIndex, startAddress + dataIndex, validate );
  }

  return true;
}

/**************************************************************
 *
 *
 */
bool CSCDps16Eeprom::writeToEeprom ( const std::map<unsigned int, unsigned int>& data, 
				   unsigned int offset, bool validate)
{

  unsigned int firstKey = data.begin()->first;
  unsigned int lastKey = data.rbegin()->first;
  
  std::vector<unsigned int> eepromData;
  readFromEeprom ( eepromData, firstKey, lastKey - firstKey + 1 );

  std::vector<unsigned int> padedData;
  for ( size_t index = firstKey; index <= lastKey; index++ ) {
    unsigned int currentData;

    if ( data.find ( index ) != data.end ( ) ) {
       currentData = data.find( index )->second;
    } else {
      currentData = eepromData[ index - firstKey ];
    }

    padedData.push_back ( currentData );
  }

  return writeToEeprom ( padedData, firstKey, validate ) ;
}


