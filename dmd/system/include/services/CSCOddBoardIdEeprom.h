//
//*******************************************************************
//
//	$Workfile: CSCOddBoardIdEeprom.h $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2008 Credence Systems Corporation
//
// Version: 1.0.0
// 
// Date: 04/14/2008
//
// Author: Cheng-Wei Lee
//
//-------------------------------------------------------------------

#if !defined( __ODD_BOARD_ID_EEPROM_H__ )
#define __ODD_BOARD_ID_EEPROM_H__

#include "testerbus/instrument/InstrumentInfo.h"

namespace CSC {
    namespace Services {
		class BPMSpiInterfaceImp;
		namespace Dibu {
			class DIBUCardImp;
		}
	}
}

using namespace CSC;
using namespace CSC::Services;
using namespace CSC::Services::Dibu;


//********************************************************************
//* Address map on EEPROM
//********************************************************************
const unsigned int	PART_NUMBER_ADDRESS	= 0xF800;
const unsigned int	SERIAL_NUMBER_ADDRESS	= 0xF840;
const unsigned int	BOARD_TYPE_ADDRESS	= 0xF880;
const unsigned int	INSTR_VERSION_ADDRESS	= 0xF890;
const unsigned int	INSTR_REVISION_ADDRESS	= 0xF8A0;

const unsigned int	SIZE_OF_PART_NUMBER	= 16;
const unsigned int	SIZE_OF_SERIAL_NUMBER	= 16;
const unsigned int	SIZE_OF_BOARD_TYPE	= 4;
const unsigned int	SIZE_OF_VERSION		= 4;
const unsigned int	SIZE_OF_REVISION	= 4;

//********************************************************************
//* Control word bit setting
//********************************************************************
const unsigned long	I2C_CTL_SIG     	= 0x0A0;
const unsigned long	I2C_DEV_NUM  		= 0;
const unsigned long	I2C_CTL_WR   		= 0;
const unsigned long	I2C_CTL_RD   		= 0x001;

//********************************************************************
//* EEPROM_I2C Registers
//********************************************************************
const unsigned long	I2C_TX_RX_ADDRS 	= 0x0AC;

const unsigned long	I2C_CTRL_ADDRS  	= 0x0A8;
const unsigned long	I2C_CTRL_CORE_ENABLE    = 0x080;

const unsigned long	I2C_CSR_ADDRS   	= 0x0B0;
const unsigned long	I2C_W_START_BIT   	= 0x080;
const unsigned long	I2C_W_STOP_BIT    	= 0x040;
const unsigned long	I2C_W_READ_SLAVE_BIT    = 0x020;
const unsigned long	I2C_W_WRITE_SLAVE_BIT   = 0x010;
const unsigned long	I2C_W_SEND_ACK_BIT      = 0x000;
const unsigned long	I2C_W_SEND_NACK_BIT     = 0x008;
const unsigned long	I2C_W_ACK_RUPT_BIT      = 0x001;
const unsigned long	I2C_R_RECV_ACK_BIT   	= 0x080;
const unsigned long	I2C_R_BUSY_BIT   	= 0x040;
const unsigned long	I2C_R_ARB_LOST_BIT   	= 0x020;
const unsigned long	I2C_R_XFER_WORKING_BIT  = 0x002;
const unsigned long	I2C_R_RUPT_PEND_BIT     = 0x001;

const unsigned long	I2C_PRESCALE_LO_ADDRS   = 0x0A0;
const unsigned long	I2C_PRESCALE_HI_ADDRS   = 0x0A4;

//********************************************************************
//* The unit number is used to identify the read/write instrument.
//* 		unit  =  0	Module 0 BPM
//* 		unit  =  1	Module 1 BPM
//* 		unit  =  2	Module 2 BPM
//* 		unit  =  3	Module 3 BPM
//* 		unit  =  4	THMB
//*
//* The maximum sizes of part number and serial number are 16
//* characters long.
//********************************************************************
class CSCOddBrdEepromInterface
{

 public:
   CSCOddBrdEepromInterface(void);
   ~CSCOddBrdEepromInterface(void);


 private:
   DIBUCardImp *	m_dibu;	
   LTXC::Core::InstrumentInfo const *m_instInfo_driver;
   BPMSpiInterfaceImp * m_spi_iface;


};
#endif //  __ODD_BOARD_ID_EEPROM_H__
