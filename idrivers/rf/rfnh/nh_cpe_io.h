#pragma once
/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/********************************************
 * NightHawk RF Physical driver
 * 2013-08-23 bjoss
 ******************************************/

#include <string>
#include "rfnh.h"

namespace LTXC
{
    // Lower case to match IU names in OpTool/Help/AboutThisTester
    //char const *const UTL_HWTYPE_RFCPE = "RFCPE"; // resource name
    //char const *const RFCPE_NAME = "rfcpe";
}

class CPE_IO
{
    public:
      #define FIRST_CPE_SLOT 216
      #define MAX_CPE_UFM_SIZE 256    //Board info is in 1st 256 byte bank
      #define MAX_SLOTS 2    
      #define MAX_CPE_REGISTERS 16
      #define MAX_CPE_BOARDS_PER_SLOT 4
      #define MAX_CHANNELS_PER_CPE  8
      #define CPE_CALFACTOR_ENTRIES 1601

      #define CPE_BOARD_INFO_SIZE 256
      #define COMM_BOARD_INFO_SIZE 256
      #define MAX_BOARD_INFO_SIZE 256
      #define COMM_UFM_BOARD_INFO_START_ADDR 0

      #define CPE_FLASH_PAGE_SIZE 256
      #define CPE_FLASH_SUBSECTOR_SIZE 0x01000
      #define CPE_FLASH_SECTOR_SIZE    (16 * CPE_FLASH_SUBSECTOR_SIZE)
      #define CPE_FLASH_NUM_SUBSECTORS 1024
      #define CPE_FLASH_NUM_SECTORS    64

      #define CPE_FLASH_BOARD_INFO_START_ADDR 0 //Board Info is in first subsector.
      #define CPE_FLASH_CAL_START_ADDR (1 * CPE_FLASH_SUBSECTOR_SIZE) //Cal data starts in the second subsector
      #define MD5_SIZE 32
      #define SERIAL_SIZE 8
      #define PART_NUM_SIZE 11
      #define REVISION_SIZE 2 

      typedef struct {
        char md5_digest[MD5_SIZE+1];
        int64_t filesize;
//      char version[4];
//      char date[12];
        signed int hdr_checksum;
      } FLASH_HEADER;

      #define FLASH_HEADER_SIZE sizeof(FLASH_HEADER)
      union FLASH_HEADER_U{
      FLASH_HEADER fhStruct;
      unsigned char fhChar[FLASH_HEADER_SIZE];
      };


      typedef struct {
          char slot[1];
          char cpeModule[1];
          char present[1];
          char cal_md5[MD5_SIZE+1];         // add one char to allow zero termination
          char serialNum[SERIAL_SIZE+1];    // add one char to allow zero termination
          char partNum[PART_NUM_SIZE+1];    // add one char to allow zero termination
          char rev[REVISION_SIZE+1];        // add one char to allow zero termination
      } CPE_INVENTORY;

      #define CPE_INVENTORY_SIZE sizeof(CPE_INVENTORY)



      static void DUTPowerCycled(void);

      static std::string SetCpeMux(unsigned slot, unsigned cpeModule, unsigned port);
      static unsigned   GetCpeMux(unsigned slot, unsigned cpeModule);

      static bool WriteCpeCalfactorsToFlash(unsigned slot, unsigned cpeModule, std::string filename, std::string& err);
      static bool ReadCpeCalToFile(unsigned slot, unsigned cpeModule, std::string filename, std::string& err);
      static bool ClearCpeCalfactorsFromFlash(unsigned slot, unsigned cpeModule, std::string& err);
      static std::string GetCpeModuleInfo(unsigned slot, unsigned module, std::string& partNum, std::string& serial, std::string& rev);  
      static std::string SetCpeModuleInfo(unsigned slot, unsigned module, std::string partNum, std::string serial, std::string rev);  
      static double GetTemperature(unsigned slot, unsigned sensor);

      static void DiagWriteCPLDReg(unsigned slot, unsigned reg, unsigned value);
      static unsigned DiagReadCPLDReg(unsigned slot, unsigned reg);

      static unsigned CpeFlashReadRegister(unsigned slot, const unsigned cpeModule, const unsigned readCmd, const unsigned addr, unsigned char *data, const unsigned bytes, std::string& err);
      static void CpeFlashWriteRegister(unsigned slot, const unsigned cpeModule, const unsigned writeCmd, const unsigned addr, unsigned char* data, const unsigned bytes, std::string& err);

      static void SetCpePowerState(unsigned slot, bool powerOn); 
      static bool IsCpePresent(unsigned slot, unsigned cpeModule);

    protected:
      typedef enum 
      {
        //Page 0 registers
        CPE_REG_FLASH_0=0x0,
        CPE_REG_FLASH_1,
        CPE_REG_FLASH_2,
        CPE_REG_FLASH_3,
        CPE_REG_SWITCH_0,
        CPE_REG_SWITCH_1,
        CPE_REG_SWITCH_2,
        CPE_REG_SWITCH_3,
        CPE_REG_TEMP_L,
        CPE_REG_RESET,
        CPE_REG_TEMP_H,
        CPE_REG_REV,
        CPE_REG_UFM_SETH,
        CPE_REG_UFM_SETL,
        CPE_REG_UFM_WDAT,
        CPE_REG_UFM_RDAT,
        
        //Page 1 registers
        CPE_REG_GPIO_0 = 0x14,
        CPE_REG_GPIO_1 = 0x15,
        CPE_REG_P1_RESET = 0x19  //this is the same reset reg as 0x09 but in the page 1 address space
      }NH_CPE_CPLD_REG;

      enum
      {
        PAGE_NUM   = 0x80,    /* Read/Write */
        I2C_ADDR_2 = 0x40,    /* addr bit 2 select for temp sensor Read/Write */
        I2C_ADDR_1 = 0x20,    /* addr bit 1 select for temp sensor Read/Write */
        I2C_BUSY   = 0x10,    /* Read Only  */
        I2C_DV     = 0x08,    /* Read Only  */
        I2C_ADDR_0 = 0x04,    /* addr bit 0 select for temp sensor Read/Write */
        I2C_RD_REQ = 0x02,    /* Write Only */
        CPLD_RESET = 0x01     /* Read/Write */
      }CPE_REG_RESET_BITS;

      enum
      {
        UFM_BUSY   = 0x20,    /* Read Only  */
        UFM_DV     = 0x10,    /* Read Only  */
        UFM_RD_REQ = 0x08,    /* Write Only */
        UFM_WR_REQ = 0x04,    /* Write Only */
        UFM_ER_REQ = 0x02,    /* Write Only */
        UFM_ADDR_8 = 0x01     /* Read/Write */
      }CPE_UFM_SETH_BITS;

      enum
      {
        FLASH_CMD_READ_ID           = 0x9E,
        FLASH_CMD_READ_DISC         = 0x5A,
        FLASH_CMD_READ              = 0x03,
        FLASH_CMD_FAST_READ         = 0x0B,
        FLASH_CMD_WRITE_ENABLE      = 0x06,
        FLASH_CMD_WRITE_DISABLE     = 0x04,
        FLASH_CMD_READ_STATUS       = 0x05,
        FLASH_CMD_WRITE_STATUS      = 0x01,
        FLASH_CMD_READ_LOCK         = 0xE8,
        FLASH_CMD_WRITE_LOCK        = 0xE5,
        FLASH_CMD_READ_FLAG_STAT    = 0x70,
        FLASH_CMD_CLEAR_FLAG_STAT   = 0x50,
        FLASH_CMD_READ_NV_CONFIG    = 0xB5,
        FLASH_CMD_WRITE_NV_CONFIG   = 0xB1,
        FLASH_CMD_READ_VOL_CONFIG   = 0x85,
        FLASH_CMD_WRITE_VOL_CONFIG  = 0x81,
        FLASH_CMD_READ_ENH_VOL_CFG  = 0x65,
        FLASH_CMD_WRITE_ENH_VOL_CFG = 0x61,
        FLASH_CMD_PAGE_PROG         = 0x02,
        FLASH_CMD_SUBSECTOR_ERASE   = 0x20,
        FLASH_CMD_SECTOR_ERASE      = 0xD8,
        FLASH_CMD_BULK_ERASE        = 0xC7,
        FLASH_CMD_RESUME            = 0x7A,
        FLASH_CMD_SUSPEND           = 0x75,
        FLASH_CMD_READ_OTP          = 0x4B,
        FLASH_CMD_WRITE_OTP         = 0x42,

        //the following is not a flash device command, but a macro command created for this driver
        //Do not attempt to send this command directly to the device
        FLASH_WRITE_MEM             = 0xFA
      } CPE_FLASH_CMD;

      static unsigned CommUFMRead (unsigned slot, unsigned addr, unsigned char* data, unsigned bytes, std::string& err);
      static void     CommUFMWrite(unsigned slot, unsigned addr, char* data, unsigned bytes, std::string& err);

      static void      CommCPLDWriteReg(unsigned int slot, NH_CPE_CPLD_REG reg, unsigned wrData);
      static unsigned CommCPLDReadReg (unsigned int slot, NH_CPE_CPLD_REG reg);

      static unsigned CpeFlashReadMem(unsigned slot, unsigned cpeModule, unsigned addr, unsigned char* data, unsigned bytes, std::string& err);
      static void CpeFlashWriteMem(unsigned slot, unsigned cpeModule, unsigned addr, char* data, unsigned bytes, std::string& err);
      static bool ReadCpeCalfactors(unsigned slot, unsigned cpeModule, std::string& err);

      static void WaitCpeFlashNotBusy(unsigned slot, unsigned cpeModule, std::string& err);

      static void WaitUFMNotBusy(unsigned slot,std::string& err);
      static void WaitUFMDataValid(unsigned slot,std::string& err);

      static int ExtractString(unsigned char *buf, int i, int max, std::string& str);
      static std::string  ReadModuleInfo(unsigned module, unsigned slot, 
                        std::string& partNum, 
                        std::string& serialNum, 
                        std::string& rev,
                        std::string& parent,
                        std::string& partName,
                        std::string& varId,
                        std::string& swDriver,
                        std::string& comment);

      static std::string WriteModuleInfo(unsigned module, unsigned slot, 
                        std::string& partNum, 
                        std::string& serialNum, 
                        std::string& rev,
                        std::string& parent,
                        std::string& partName,
                        std::string& varId,
                        std::string& swDriver,
                        std::string& comment);

      static bool ReadFlashHeader(unsigned slot, unsigned cpeModule, FLASH_HEADER &flashHeader, std::string &err);

      static bool ReadInventoryFile(std::string& err);
      static bool ValidateInventory(std::string& err);
      static bool UpdateInventory(std::string& err);
      static bool WriteInventoryFile(std::string& err);
      static bool LoadCpeCalFiles(std::string& err);

      static unsigned char regCache[MAX_SLOTS][MAX_CPE_REGISTERS]; //Used for simulation

      static bool       _enableDelay;
      static bool       _debugLog;
      static bool       _logCalData;
      static bool       _cpePowerIsOn;
      static bool       _cpeInventoryLoaded;
      static bool       _cpeInventoryValid;
      static bool       _cpeDriverInitialized;
      static bool       _cpeCalLoaded[MAX_SLOTS][MAX_CPE_BOARDS_PER_SLOT];
      static bool       _cpePresent[MAX_SLOTS][MAX_CPE_BOARDS_PER_SLOT];
      static unsigned  _cpeMuxPort[MAX_SLOTS][MAX_CPE_BOARDS_PER_SLOT];
      static CPE_INVENTORY _cpeInventory[MAX_SLOTS][MAX_CPE_BOARDS_PER_SLOT];
      static float      _cpeCalFactorArray[MAX_SLOTS][MAX_CPE_BOARDS_PER_SLOT][CPE_CALFACTOR_ENTRIES];

      static FILE *     RFNHCalLogFD;
};  // end CPE_IO
