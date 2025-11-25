/********************************************
 *  Copyright (C) LTX Corporation 2007
 *               ALL RIGHTS RESERVED
 *
 * NightHawk RF Physical driver
 * 2013-08-23 rnardi
 ******************************************/
#include "nh_cpe_io.h"

#include <cmath>
#include "cosmlib/numeric/EngValue.h"

using namespace std;
using namespace LTXC;
using namespace std;
//using namespace CPE_IO;

extern NightHawkCalTable  * RFNHCAL[];
extern bool RFNHCAL_loaded[];
extern FILE * drvLogFD;

/******************   CPE_IO class *********************/
bool        CPE_IO::_enableDelay=false;
bool        CPE_IO::_debugLog=false;
bool        CPE_IO::_logCalData=false;
bool        CPE_IO::_cpePowerIsOn= false;
bool        CPE_IO::_cpeInventoryValid= false;
bool        CPE_IO::_cpeInventoryLoaded= false;
bool        CPE_IO::_cpeDriverInitialized=false;
bool        CPE_IO::_cpeCalLoaded[MAX_SLOTS][MAX_CPE_BOARDS_PER_SLOT];
bool        CPE_IO::_cpePresent[MAX_SLOTS][MAX_CPE_BOARDS_PER_SLOT];
unsigned    CPE_IO::_cpeMuxPort[MAX_SLOTS][MAX_CPE_BOARDS_PER_SLOT];
float       CPE_IO::_cpeCalFactorArray[MAX_SLOTS][MAX_CPE_BOARDS_PER_SLOT][CPE_CALFACTOR_ENTRIES];

CPE_IO::CPE_INVENTORY CPE_IO::_cpeInventory[MAX_SLOTS][MAX_CPE_BOARDS_PER_SLOT];
FILE *     CPE_IO::RFNHCalLogFD=NULL;
unsigned char CPE_IO::regCache[MAX_SLOTS][MAX_CPE_REGISTERS];


bool CPE_IO::ReadInventoryFile(std::string& err)
{
    FILE* cpeConfigFD;
    std::string cpeConfigFilename = "/opt/ltx_nic/calfiles/NH_CPE_INVENTORY.inv";
    char cpeInvBuff[CPE_INVENTORY_SIZE];
    char dataChar;
    bool status = false;
    bool done;
    int i;
    int bytesRead;
    signed int lSize;
    signed int checksum=0;
    signed int sumCheck=0;

    if (fileExist(cpeConfigFilename))
    {
        cpeConfigFD= fopen(cpeConfigFilename.c_str(), "r" );
        if(NULL != cpeConfigFD)
        {
            // obtain file size:
            fseek (cpeConfigFD , 0 , SEEK_END);
            lSize = ftell (cpeConfigFD);
            rewind (cpeConfigFD);
            
            //validate the file checksum before updating our Inventory.
            for(i=0;i<lSize-sizeof(checksum);i++)
            {
                fread(&dataChar, 1, 1, cpeConfigFD); // read the cpe config file one char at a time
                sumCheck += dataChar;
            }
            fread(&checksum, 1, sizeof(checksum), cpeConfigFD);
            logStatus("Read Checksum of 0x%x comparing to sumCheck of 0x%x\n", checksum, sumCheck);
            if(sumCheck != checksum)
            {
                err = "CPE_IO::ReadInventoryFile Error inventory file checksum mismatch";
                fclose(cpeConfigFD);
                return false;
            }
            else
            rewind (cpeConfigFD);
            done = false;
            while(false == done)
            {
                bytesRead = fread(cpeInvBuff, 1, CPE_INVENTORY_SIZE, cpeConfigFD); // read the cpe config file
                if(bytesRead == CPE_INVENTORY_SIZE)
                {
                    unsigned slotIdx   = cpeInvBuff[0];
                    unsigned cpeModule = cpeInvBuff[1];
                    logStatus("Reading Inventory: slotIdx %d, cpeModule %d:\n", slotIdx, cpeModule);
                        
                    if(slotIdx < MAX_SLOTS && cpeModule < MAX_CPE_BOARDS_PER_SLOT)
                    {
                        char *pCpeInv= &_cpeInventory[slotIdx][cpeModule].slot[0];
                        for(i=0;i<CPE_INVENTORY_SIZE;i++)
                        {
                            pCpeInv[i]=cpeInvBuff[i];
                        }
                        logStatus("  Present: %d \n  MD5: %s \n  SN: %s \n  PN: %s \n  Rev: %s \n", 
                            _cpeInventory[slotIdx][cpeModule].present[0], 
                            _cpeInventory[slotIdx][cpeModule].cal_md5,
                            _cpeInventory[slotIdx][cpeModule].serialNum,
                            _cpeInventory[slotIdx][cpeModule].partNum,
                            _cpeInventory[slotIdx][cpeModule].rev);
                    }
                    else
                    {
                        err = "Error parsing CPE inventory file";
                        done = true;
                    }
                    lSize -= CPE_INVENTORY_SIZE;
                    if(lSize < CPE_INVENTORY_SIZE)
                    {
                        done = true;
                        if(sizeof(checksum) == lSize)
                            status = true; // just the checksum left to read
                    }
                }
                else
                {
                    err = "Error reading CPE inventory file: " + cpeConfigFilename;
                    done = true;    // this is the result of a file read error
                }
            }   // end while !done
            fclose(cpeConfigFD);
        } // end if cpeConfigFD != NULL
        else
        {
            err = "Error opening CpeConfig File: " + cpeConfigFilename;
        }
    }
    else
    {
        logStatus(" [Warning: No CpeConfig File found with name: %s] ", cpeConfigFilename.c_str());
    }
    
    return status;
}

bool CPE_IO::ValidateInventory(std::string& err)
{
    bool status = true;
    unsigned cpeModule;
    FLASH_HEADER flashHeader;
    unsigned slotIdx;
    
    //we should only get here if CPE power has been validated to be on but check again to be safe
    if(!_cpePowerIsOn)
    {
        err = "Error: Cannot validate CPE inventory. DUT/CPE not powered";
        return false;
    }
        
    //For each possible CPE module validate settings
    for(slotIdx=0; slotIdx<2; slotIdx++)
    {
        for(cpeModule=0; cpeModule < MAX_CPE_BOARDS_PER_SLOT; cpeModule++)
        {
            std::string partNum; 
            std::string serial;
            std::string rev;
        
            logStatus("Validating Inventory for slotIdx %d, cpeModule %d\n", slotIdx, cpeModule);
            logStatus("  Present: %d \n  MD5: %s \n  SN: %s \n  PN: %s \n  Rev: %s \n", 
                            _cpeInventory[slotIdx][cpeModule].present[0], 
                            _cpeInventory[slotIdx][cpeModule].cal_md5,
                            _cpeInventory[slotIdx][cpeModule].serialNum,
                            _cpeInventory[slotIdx][cpeModule].partNum,
                            _cpeInventory[slotIdx][cpeModule].rev);
    
            if(IsCpePresent(FIRST_CPE_SLOT+slotIdx, cpeModule))
            {
                if(_cpeInventory[slotIdx][cpeModule].present[0] != 1)
                {
                    logStatus("CPE_IO::ValidateInventory failed presence check for slot %d, CpeModule %d. Module is present but does not appear in Inventory.\n", slotIdx, cpeModule);
                    return false;
                }

                //Read Flash Header
                ReadFlashHeader(FIRST_CPE_SLOT+slotIdx, cpeModule, flashHeader, err);
                if(strncmp(flashHeader.md5_digest, _cpeInventory[slotIdx][cpeModule].cal_md5, MD5_SIZE))
                {
                    logStatus("CPE_IO::ValidateInventory failed MD5 check for slot %d, CpeModule %d has MD5 %s, Inventory has MD5 %s.\n", slotIdx, cpeModule, flashHeader.md5_digest, _cpeInventory[slotIdx][cpeModule].cal_md5);
                    return false;
                }

                //Read CPE module info from CPE flash
                GetCpeModuleInfo(FIRST_CPE_SLOT+slotIdx, CPE_MODULE1_INFO+cpeModule, partNum, serial, rev);

                if(strncmp(partNum.c_str(), _cpeInventory[slotIdx][cpeModule].partNum, PART_NUM_SIZE))
                {
                    logStatus("CPE_IO::ValidateInventory failed part number check for slot %d, CpeModule %d has PN %s, Inventory has PN %s.\n", slotIdx, cpeModule, partNum.c_str(), _cpeInventory[slotIdx][cpeModule].partNum);
                    return false;
                }
                
                if(strncmp(serial.c_str(), _cpeInventory[slotIdx][cpeModule].serialNum, SERIAL_SIZE))
                {
                    logStatus("CPE_IO::ValidateInventory failed serial number check for slot %d, CpeModule %d has SN %s, Inventory has SN %s.\n", slotIdx, cpeModule, serial.c_str(), _cpeInventory[slotIdx][cpeModule].serialNum);
                    return false;
                }
            
                if(strncmp(rev.c_str(), _cpeInventory[slotIdx][cpeModule].rev, REVISION_SIZE))
                {
                    logStatus("CPE_IO::ValidateInventory failed revision check for slot %d, CpeModule %d has rev %s, Inventory has rev %s.\n", slotIdx, cpeModule, rev.c_str(), _cpeInventory[slotIdx][cpeModule].rev);
                    return false;
                }
            }
            else
            {
                //if config had a module here then return false
                if(_cpeInventory[slotIdx][cpeModule].present[0] !=0)
                {
                    logStatus("CPE_IO::ValidateInventory failed presence check for slot %d, CpeModule %d. Module is not present but it appears in the Inventory.\n", slotIdx, cpeModule);
                    return false;
                }
            }
        }   //end for cpeModule
    } //end for slotIdx
    
    return status;
}

bool CPE_IO::UpdateInventory(std::string& err)
{
    unsigned cpeModule;
    FLASH_HEADER flashHeader;
    int i;
    unsigned slotIdx;
    
    //we should only get here if CPE power has been validated to be on but check again to be safe
    if(!_cpePowerIsOn)
    {
        err = "Error: Cannot update CPE inventory. DUT/CPE not powered";
        logStatus("%s\n", err.c_str());
        return false;
    }

    //For each possible CPE module
    for(slotIdx=0; slotIdx < MAX_SLOTS; slotIdx++)
    {
        for(cpeModule=0; cpeModule < MAX_CPE_BOARDS_PER_SLOT; cpeModule++)
        {
            std::string partNum; 
            std::string serial;
            std::string rev;
            
            _cpeInventory[slotIdx][cpeModule].slot[0]=(char)slotIdx;
            _cpeInventory[slotIdx][cpeModule].cpeModule[0]=(char)cpeModule;
        
            if(IsCpePresent(FIRST_CPE_SLOT+slotIdx, cpeModule))
            {
                _cpeInventory[slotIdx][cpeModule].present[0] = 1;

                //Read Flash Header and copy MD5 sum into Inventory
                ReadFlashHeader(FIRST_CPE_SLOT+slotIdx, cpeModule, flashHeader, err);
                strncpy(_cpeInventory[slotIdx][cpeModule].cal_md5, flashHeader.md5_digest, MD5_SIZE);
                _cpeInventory[slotIdx][cpeModule].cal_md5[MD5_SIZE]=0; //make sure it is zero terminated
            
                //Read CPE module info from CPE flash and copy into Inventory
                GetCpeModuleInfo(FIRST_CPE_SLOT+slotIdx, CPE_MODULE1_INFO+cpeModule, partNum, serial, rev);
    
                strncpy(_cpeInventory[slotIdx][cpeModule].partNum, partNum.c_str(), PART_NUM_SIZE);
                _cpeInventory[slotIdx][cpeModule].partNum[PART_NUM_SIZE]=0;    //make sure it is zero terminated
            
                strncpy(_cpeInventory[slotIdx][cpeModule].serialNum, serial.c_str(), SERIAL_SIZE);
                _cpeInventory[slotIdx][cpeModule].serialNum[SERIAL_SIZE]=0;    //make sure it is zero terminated
            
                strncpy(_cpeInventory[slotIdx][cpeModule].rev, rev.c_str(), REVISION_SIZE);
                _cpeInventory[slotIdx][cpeModule].rev[REVISION_SIZE]=0;    //make sure it is zero terminated
            }
            else
            {
                _cpeInventory[slotIdx][cpeModule].present[0]=0;

                for(i=0; i<MD5_SIZE+1; i++)
                    _cpeInventory[slotIdx][cpeModule].cal_md5[i]=0;
                         
                for(i=0; i<SERIAL_SIZE+1; i++)
                    _cpeInventory[slotIdx][cpeModule].serialNum[i]=0;    
                         
                for(i=0; i<PART_NUM_SIZE+1; i++)
                    _cpeInventory[slotIdx][cpeModule].partNum[i]=0;    
                         
                for(i=0; i<REVISION_SIZE+1; i++)
                    _cpeInventory[slotIdx][cpeModule].rev[i]=0;        
            }
        } //end for cpeModule
    } // end for slotIdx

    return true;
}

bool CPE_IO::WriteInventoryFile(std::string& err)
{
    FILE* cpeInvFD;
    std::string cpeInvFilename = "/opt/ltx_nic/calfiles/NH_CPE_INVENTORY.inv";
    std::string backupFile;
    signed int checksum=0;
    int i;
    char *pChar;
    bool status = false;
    unsigned slotIdx, cpeModule;

    if (fileExist(cpeInvFilename))
    {
        backupFile = cpeInvFilename + ".bak";
        logStatus("CPE_IO::WriteInventoryFile Moving file: %s to %s \n",cpeInvFilename.c_str(), backupFile.c_str());
        rename(cpeInvFilename.c_str(), backupFile.c_str()); 
    }

    cpeInvFD= fopen(cpeInvFilename.c_str(), "w" );
    if(NULL != cpeInvFD)
    {
        for(slotIdx=0; slotIdx < MAX_SLOTS; slotIdx++)
        {
            for(cpeModule=0; cpeModule<MAX_CPE_BOARDS_PER_SLOT; cpeModule++)
            {
                fwrite(_cpeInventory[slotIdx][cpeModule].slot, 1, CPE_INVENTORY_SIZE, cpeInvFD); 
                pChar = _cpeInventory[slotIdx][cpeModule].slot;
                for(i=0; i<CPE_INVENTORY_SIZE;i++)
                    checksum+= *pChar++;
            }
        }
        fwrite(&checksum, 1, sizeof(checksum), cpeInvFD);
        fclose(cpeInvFD);
        status = true;
    } // end if cpeInvFD != NULL
    else
    {
        err = "Error opening CPE Inventory File for writing: " + cpeInvFilename;
        logStatus("%s \n", err.c_str());
    }
    
    return status;
}

bool CPE_IO::LoadCpeCalFiles(std::string& err)
{
    bool status = true;
    unsigned slotIdx;
    unsigned cpeModule = 0;

    for (slotIdx =0; slotIdx< MAX_SLOTS; slotIdx++)
    {
        for(cpeModule=0; cpeModule<MAX_CPE_BOARDS_PER_SLOT; cpeModule++)
        {
            if(1 == _cpeInventory[slotIdx][cpeModule].present[0])
            {
                _cpeCalLoaded[slotIdx][cpeModule] = ReadCpeCalfactors(GetNHBrickSlot(slotIdx+1), cpeModule, err);
                
                if(true != _cpeCalLoaded[slotIdx][cpeModule])
                {
                    return false;
                }
            } //end if module present           
        } //end for cpeModule
    } //end for slotIdx
    
    return status;
}


 // ---------------------------------------------------
 //  UTILITY Functions
 //
 // ---------------------------------------------------

int CPE_IO::ExtractString(unsigned char *buf, int i, int max, std::string& str)
{
    unsigned char c = 0;
    int j;
    
    for(j=i; j < max; ++j)
    {
        if (!(c = buf[j]) || !isprint(c)) break;
        else str += c;
    }

    return j;    
} 

std::string  CPE_IO::ReadModuleInfo(unsigned module, unsigned slot, 
                                std::string& partNum, 
                                std::string& serialNum, 
                                std::string& rev,
                                std::string& parent,
                                std::string& partName,
                                std::string& varId,
                                std::string& swDriver,
                                std::string& comment)
{
    unsigned        field=0;
    unsigned int    bytesRead=0;
    char             size;
    unsigned char   data[MAX_BOARD_INFO_SIZE];
    unsigned char   chkSum=0;
    //unsigned char   chkSumSave;

    std::string err;
    
    switch(module)
    {
        case COMM_MODULE_INFO:
 //            bytesRead = CPE_IO::CommUFMRead(slot, COMM_UFM_BOARD_INFO_START_ADDR, data, COMM_BOARD_INFO_SIZE, err);
             bytesRead = CPE_IO::CommUFMRead(slot, COMM_UFM_BOARD_INFO_START_ADDR, data, 64, err);
//             printf("read %d bytes from Comm module\n",bytesRead);
             break;
        case CPE_MODULE1_INFO:
//             bytesRead = CPE_IO::CpeFlashReadMem(slot, 0, CPE_FLASH_BOARD_INFO_START_ADDR, data, CPE_BOARD_INFO_SIZE, err);
             bytesRead = CPE_IO::CpeFlashReadMem(slot, 0, CPE_FLASH_BOARD_INFO_START_ADDR, data, 64, err);
//             printf("read %d bytes from CPE module 1\n",bytesRead);
             break;
        case CPE_MODULE2_INFO:
             bytesRead = CPE_IO::CpeFlashReadMem(slot, 1, CPE_FLASH_BOARD_INFO_START_ADDR, data, CPE_BOARD_INFO_SIZE, err);
//             printf("read %d bytes from CPE module 2\n",bytesRead);
            break;
        case CPE_MODULE3_INFO:
             bytesRead = CPE_IO::CpeFlashReadMem(slot, 2, CPE_FLASH_BOARD_INFO_START_ADDR, data, CPE_BOARD_INFO_SIZE, err);
//             printf("read %d bytes from CPE module 3\n",bytesRead);
            break;
        case CPE_MODULE4_INFO:
             bytesRead = CPE_IO::CpeFlashReadMem(slot, 3, CPE_FLASH_BOARD_INFO_START_ADDR, data, CPE_BOARD_INFO_SIZE, err);
//             printf("read %d bytes from CPE module 4\n",bytesRead);
            break;
        default:
            return "CPE_IO::ReadModuleInfo: invalid module\n";
            break;
    }

  
     // The cmiService data format has a length field stored as the first
     // byte, and a 1's complement checksum stored at the end of the buffer.
     // Each of eight potential information fields is stored as a variable length
     // null terminated string. Fields are identified by a leading character as follows:
  
    // 			'@' Parent
    //			'=' PartName
    //			'&' VarId
    //			'^' RevId
    //			'$' PartNum
    //			'#' SerialNum
    //			'~' SwDriver
    //			'?' Comment
    //
    // We attempt to parse the data buffer as cmiService formatted.
  
	if  ((bytesRead >= 16) && (data[0] != data[1]) || (data[1] != data[2]) || (data[2] != data[3])) 
    {
		size = data[0];		// Somewhat good looking data.
        if(bytesRead >= size)
        {
    		chkSum = 0; // ChkSum byte located at buff[size]
    		for (int i = 0; i <= size; i++) chkSum += data[i];
            if(chkSum)
            {
                //printf("\ndata buffer read from flash:\n");
    		    //for (int i = 0; i <= size; i++)
                //{
                 //printf("0x%x ", data[i]);
                 //if(0==i%8) printf("\n");
                //}
                 //printf("\n");
        
                return "CPE_IO::ReadModuleInfo: Checksum error"; // chkSum should have been 0 for properly formatted cmiService compatible data
            }
        }
        else
          return "CPE_IO::ReadModuleInfo: Data truncation error";
        
	}

    //chkSumSave = data[size]; // save in case we need to restore this.
    data[size] = 0;	// Null terminate buffer, eliminating checksum to ensure we don't attempt to read beyond the end of last substring.
        
	parent ="Generic";
	for (int i = 1; i < size; ) 
    {
		char c = data[i++];
		std::string val;
            
		if      (c == '@') { i=ExtractString (data,i,size,val); parent   =val; /*printf("Parent: %s\n",val.c_str());   */}
		else if (c == '=') { i=ExtractString (data,i,size,val); partName =val; /*printf("PartName: %s\n",val.c_str()); */}
		else if (c == '&') { i=ExtractString (data,i,size,val); varId    =val; /*printf("varId: %s\n",val.c_str());    */}
		else if (c == '^') { i=ExtractString (data,i,size,val); rev      =val; /*printf("rev: %s\n",val.c_str());      */}
		else if (c == '$') { i=ExtractString (data,i,size,val); partNum  =val; /*printf("partNum: %s\n",val.c_str());  */}
		else if (c == '#') { i=ExtractString (data,i,size,val); serialNum=val; /*printf("serialNum: %s\n",val.c_str());*/}
		else if (c == '~') { i=ExtractString (data,i,size,val); swDriver =val; /*printf("swDriver: %s\n",val.c_str()); */}
		else if (c == '?') { i=ExtractString (data,i,size,val); comment  =val; /*printf("comment: %s\n",val.c_str());  */}
	}

    logStatus("ReadModuleInfo results: %s\n",err.c_str());
    return err;
} //end ReadModuleInfo

std::string  CPE_IO::WriteModuleInfo(unsigned module, unsigned slot, 
                                std::string& partNum, 
                                std::string& serialNum, 
                                std::string& rev,
                                std::string& parent,
                                std::string& partName,
                                std::string& varId,
                                std::string& swDriver,
                                std::string& comment)
{
    char data[MAX_BOARD_INFO_SIZE];
    int size = 0;
    unsigned char chkSum = 0;   //one's complement checksum of data inclusive of size.
    int bytesWritten = 0;
    std::string err, tmp;
    
    logStatus("CPE_IO::WriteModuleInfo: module %d, slot %d\n", module, slot);

     // The cmiService data format has a length field stored as the first
     // byte, and a 1's complement checksum stored at the end of the buffer.
     // Each of eight potential information fields is stored as a variable length
     // null terminated string. Fields are identified by a leading character as follows:
  
    // 			'@' Parent
    //			'=' PartName
    //			'&' VarId
    //			'^' RevId
    //			'$' PartNum
    //			'#' SerialNum
    //			'~' SwDriver
    //			'?' Comment
    //
    
    //Build up the data fields
    size=1;

    //Parent
    if(0==parent.size())
        parent = "NightHawk";
    tmp = "@"+parent;
    strncpy(&data[size], tmp.c_str(), tmp.size());
    size += tmp.size();
    data[size++]=0;    //Null termninate the substring - I think this is redundant but safer.
    
    //PartName
    if(0==partName.size())
    {
        switch(module)
        {
            case COMM_MODULE_INFO:
                 partName = "Comm";
                break;
            case CPE_MODULE1_INFO:
                 partName = "Cpe1";
                 break;
            case CPE_MODULE2_INFO:
                 partName = "Cpe2";
                break;
            case CPE_MODULE3_INFO:
                 partName = "Cpe3";
                break;
            case CPE_MODULE4_INFO:
                 partName = "Cpe4";
                break;
            default:
                return "WriteModuleInfo: invalid module type\n";
                break;
        }
    }
    tmp = "="+partName;
    strncpy(&data[size], tmp.c_str(), tmp.size());
    size += tmp.size();
    data[size++]=0;    //Null termninate the substring

    //VarId - optional
    if(0!=varId.size())
    {
        tmp = "&"+varId;
        strncpy(&data[size], tmp.c_str(), tmp.size());
        size += tmp.size();
        data[size++]=0;    //Null termninate the substring
    }

    //RevId - optional
    if(0!=rev.size())
    {
        tmp = "^" + rev;
        strncpy(&data[size], tmp.c_str(), tmp.size());
        size += tmp.size();
        data[size++]=0;    //Null termninate the substring
    }

    //PartNum - optional
    if(0!=partNum.size())
    {
        tmp = "$" + partNum;
        strncpy(&data[size], tmp.c_str(), tmp.size());
        size += tmp.size();
        data[size++]=0;    //Null termninate the substring
    }

    //SerialNum - optional
    if(0!=serialNum.size())
    {
        tmp = "#" + serialNum;
        strncpy(&data[size], tmp.c_str(), tmp.size());
        size += tmp.size();
        data[size++]=0;    //Null termninate the substring
    }

    //SwDriver - optional
    if(0!=swDriver.size())
    {
        tmp = "~" + swDriver;
        strncpy(&data[size], tmp.c_str(), tmp.size());
        size += tmp.size();
        data[size++]=0;    //Null termninate the substring
    }

    //Comment - optional
    if(0!=comment.size())
    {
        tmp = "?" + comment;
        strncpy(&data[size], tmp.c_str(), tmp.size());
        size += tmp.size();
        data[size++]=0;    //Null termninate the substring
    }

    data[0] = size; //store the size. Size is inclusive of the checksum byte which we will fill in next

    //compute and store the checksum
    chkSum =0;
    data[size]=0;
    for(int i=0; i<size; i++)
    {
        chkSum += data[i];
    }
    
    chkSum = (~chkSum)+1;  //convert to one's complement
    data[size] = chkSum;   //store the one's complement checksum
   
    size++;
    
    if(size > MAX_BOARD_INFO_SIZE)
       return "WriteModuleInfo: Info size exceeds space available\n";

//    logStatus("CPE_IO::WriteModuleInfo: data[0] 0x%x, data[1] 0x%x, data[2] 0x%x, data[3] 0x%x", data[0], data[1], data[2], data[3]);
    
    //write the data to UFM or EEPROM
    switch(module)
    {
        case COMM_MODULE_INFO:
             CPE_IO::CommUFMWrite(slot, COMM_UFM_BOARD_INFO_START_ADDR, data, size, err);
             break;
        case CPE_MODULE1_INFO:
             CPE_IO::CpeFlashWriteMem(slot, 0, CPE_FLASH_BOARD_INFO_START_ADDR, data, size, err);
             break;
        case CPE_MODULE2_INFO:
             CPE_IO::CpeFlashWriteMem(slot, 1, CPE_FLASH_BOARD_INFO_START_ADDR, data, size, err);
            break;
        case CPE_MODULE3_INFO:
             CPE_IO::CpeFlashWriteMem(slot, 2, CPE_FLASH_BOARD_INFO_START_ADDR, data, size, err);
            break;
        case CPE_MODULE4_INFO:
             CPE_IO::CpeFlashWriteMem(slot, 3, CPE_FLASH_BOARD_INFO_START_ADDR, data, size, err);
            break;
        default:
            return "CPE_IO::WriteModuleInfo: invalid module\n";
            break;
    }
   
    return err;
}

////////////////////////////
///// Access functions /////
////////////////////////////

std::string CPE_IO::SetCpeModuleInfo(unsigned slot, unsigned module, std::string partNum, std::string serial, std::string rev)
{
    std::string err;
    std::string parent   ="NightHawk";
    std::string partName;
    std::string varId;
    std::string swDriver ="";
    std::string comment  ="";
    
    logStatus("CPE_IO::SetCpeModuleInfo slot %d, module %d\n", slot, module);
    switch(module)
    {
       case COMM_MODULE_INFO:
          partName = "Comm";
          break;
       case CPE_MODULE1_INFO:
          partName = "Cpe1";
          break;
       case CPE_MODULE2_INFO:
          partName = "Cpe2";
          break;
       case CPE_MODULE3_INFO:
          partName = "Cpe3";
          break;
       case CPE_MODULE4_INFO:
          partName = "Cpe4";
          break;
       default:
          return "CPE_IO::SetCpeModuleInfo: invalid module number\n";
          break;
    }
    

    if(partNum.size() >= 11)
        varId = partNum.substr(9, 2);
    else
        varId = "";

    partNum = partNum.substr(0, 8);
    
    err = WriteModuleInfo(module, slot, partNum, serial, rev,
                          parent, partName, varId, swDriver, comment);

    return err;
}
  
std::string CPE_IO::GetCpeModuleInfo(unsigned slot, unsigned module, std::string& partNum, std::string& serial, std::string& rev)
{
   std::string err = "";
   std::string parent;
   std::string partName;
   std::string pnum;
   std::string varId;
   std::string swDriver;
   std::string comment;

   logStatus("CPE_IO::GetCpeModuleInfo slot %d, module %d\n", slot, module);

   err = ReadModuleInfo(module, slot, pnum, serial, rev,
                        parent, partName, varId, swDriver, comment);
   
   if(varId.size() > 0)
       partNum = pnum+"-"+varId;
   else
       partNum = pnum;
   
   return err;
}

void CPE_IO::CommCPLDWriteReg(unsigned int slot, NH_CPE_CPLD_REG reg, unsigned wrData)
{
   //unsigned garbage;
   logStatus("        CPE_IO:CommCPLDWriteReg  reg=0x%04x data=0x%04x",reg,wrData);

   regCache[slot&1][(unsigned)reg]=wrData;

   WriteFPGARegister(slot, FPGA_CPE_CLK_EN, 0x1,            _enableDelay);  // Turn on clock to Comm CPLD
   usecWait(10);
   
   WriteFPGARegister(slot, FPGA_CPE_DIN, 0x100,            _enableDelay);  // assert Comm Module CS
   WriteFPGARegister(slot, FPGA_CPE_DIN, (reg<<3) & 0x078, _enableDelay);  // bit[7]=0 for write, register addr bit[6:3]
   WriteFPGARegister(slot, FPGA_CPE_DIN, wrData,           _enableDelay);  // write the data
   WriteFPGARegister(slot, FPGA_CPE_DIN, 0x101,            _enableDelay);  // de-assert Comm Module CS
   /*garbage =*/ ReadFPGARegister (slot, FPGA_CPE_DOUT,0);                    // garbage read from DOUT is required to complete the transaction

   usecWait(20);
   WriteFPGARegister(slot, FPGA_CPE_CLK_EN, 0x0,            _enableDelay);  // Turn off clock to Comm CPLD
}

unsigned CPE_IO::CommCPLDReadReg(unsigned int slot, NH_CPE_CPLD_REG reg)
{
   unsigned rdData;

   WriteFPGARegister(slot, FPGA_CPE_CLK_EN, 0x1,            _enableDelay);  // Turn on clock to Comm CPLD
   usecWait(10);

   WriteFPGARegister(slot, FPGA_CPE_DIN, 0x100,                   _enableDelay);  // assert Comm Module CS
   WriteFPGARegister(slot, FPGA_CPE_DIN, ((reg<<3)|0x80) & 0x0F8, _enableDelay);  // bit[7]=1 for read, register addr bit[6:3]
   WriteFPGARegister(slot, FPGA_CPE_DIN, 0x0,                     _enableDelay);  // dummy byte for read
   WriteFPGARegister(slot, FPGA_CPE_DIN, 0x101,                   _enableDelay);  // de-assert Comm Module CS
   rdData = ReadFPGARegister (slot, FPGA_CPE_DOUT, regCache[slot&1][(unsigned)reg]);               // read from DOUT, use regCache for simData

   usecWait(20);
   WriteFPGARegister(slot, FPGA_CPE_CLK_EN, 0x0,            _enableDelay);  // Turn off clock to Comm CPLD
   if (isLogOn())
    logStatus("        CPE_IO:CommCPLDReadReg  reg=0x%04x data=0x%04x",reg,rdData);
   
   return rdData;
}

void CPE_IO::DiagWriteCPLDReg(unsigned slot, unsigned reg, unsigned value)
{
    unsigned resetReg;
    
    //Users aren't allowed to directly manipulate the page address bit in the reset registers
    if((reg == CPE_REG_RESET) || (reg == CPE_REG_P1_RESET))
        value &= ~PAGE_NUM;
    
    if(reg >= 0x10) 
    {
        //Set Page 1 of CPLD register space
        resetReg = CommCPLDReadReg(slot, CPE_REG_RESET);
        resetReg |= PAGE_NUM;
        CPE_IO::CommCPLDWriteReg(slot, CPE_REG_RESET, resetReg);
        
        CPE_IO::CommCPLDWriteReg(slot, (NH_CPE_CPLD_REG)(reg & 0x0f), value);

        //Set Page back to page 0 of CPLD register space
        resetReg &= ~PAGE_NUM;
        CPE_IO::CommCPLDWriteReg(slot, CPE_REG_RESET, resetReg);
        
        return;
    }

    CPE_IO::CommCPLDWriteReg(slot, (NH_CPE_CPLD_REG)reg, value);
    return;
}

unsigned CPE_IO::DiagReadCPLDReg(unsigned slot, unsigned reg)
{
    unsigned resetReg;
    unsigned readData;
    
    if(reg >= 0x10) 
    {
        //Set Page 1 of CPLD register space
        resetReg = CommCPLDReadReg(slot, CPE_REG_RESET);
        resetReg |= PAGE_NUM;
        CPE_IO::CommCPLDWriteReg(slot, CPE_REG_RESET, resetReg);
        
        readData = CPE_IO::CommCPLDReadReg(slot, (NH_CPE_CPLD_REG)(reg & 0x0f));
        
        //Set Page back to page 0 of CPLD register space
        resetReg &= ~PAGE_NUM;
        CPE_IO::CommCPLDWriteReg(slot, CPE_REG_RESET, resetReg);
    }
    else
    {    
        readData = CPE_IO::CommCPLDReadReg(slot, (NH_CPE_CPLD_REG)reg);
    }
        
    return readData;
}

void CPE_IO::DUTPowerCycled(void)
{
    std::string err;
    unsigned slot    = 216; //this needs to be dynamic
    
    _cpePowerIsOn = (bool)ReadFPGARegister (slot, FPGA_CPE_CPLD_ON, 1); 
    
    if(_cpePowerIsOn)
    {
        // Need to read board info from CPE flash and compare with cal file
        UpdateInventory(err);
        WriteInventoryFile(err);
        ReadInventoryFile(err);
        ValidateInventory(err);
        if(!LoadCpeCalFiles(err))
            logStatus("Error Loading CPE cal files: %s\n", err.c_str());
    }
}

void CPE_IO::SetCpePowerState(unsigned slot, bool powerOn)
{
    if(!using_sim)
    {
        _cpePowerIsOn = (bool)ReadFPGARegister (slot, FPGA_CPE_CPLD_ON, 1);
        logStatus("SetCpePowerState: Power is %s \n", _cpePowerIsOn==true?"on":"off");
        
#if 0
        //For testing only?
        std::string err;
        if(_cpePowerIsOn)
        {
            UpdateInventory(err);
            WriteInventoryFile(err);
            ReadInventoryFile(err);
            ValidateInventory(err);
            if(!LoadCpeCalFiles(err))
                logStatus("Error Loading CPE cal files: %s\n", err.c_str());
        }
#endif
    }
    else
        _cpePowerIsOn = powerOn;
}

unsigned CPE_IO::CommUFMRead(unsigned slot, unsigned addr, unsigned char* data, unsigned bytes, std::string& err)
{
   unsigned bytesRead=0;
   unsigned sethDat;

//printf("CPE_IO::CommUFMRead slot %d, addr %d, requested bytes %d :\n", slot, addr, bytes);

   for(bytesRead=0; bytesRead<bytes; bytesRead++)
   {
     if(!using_sim)
     {
        //Setup address to read from
        CommCPLDWriteReg(slot, CPE_REG_UFM_SETL,(addr+bytesRead)&0xff);

        //Issue Read Request
        sethDat = UFM_RD_REQ;
        if((addr+bytesRead)&0x100)
            sethDat |= UFM_ADDR_8;
        
//        printf("Issuing read request: sethDat 0x%x\n", sethDat);
        CommCPLDWriteReg(slot, CPE_REG_UFM_SETH, sethDat);
    
        //Wait for Data Valid
        WaitUFMDataValid(slot, err);
        if(!err.empty())
        {
 //           printf("Data Valid timeout\n");
            return bytesRead;
        }
       
        //Read Data
        data[bytesRead] = CommCPLDReadReg(slot, CPE_REG_UFM_RDAT) & 0xff;        // read data
  //      if(0 == bytesRead%8)
  //          printf("\n");
  //      printf("0x%x:0x%x, ", (addr+bytesRead)&0x1ff, data[bytesRead]);
     }
   }

//printf("\nread bytes %d \n\n", bytesRead);
   return bytesRead;
}

void CPE_IO::CommUFMWrite(unsigned slot, unsigned addr, char* data, unsigned bytes, std::string& err)
{
    unsigned ctr;
    unsigned status;
    unsigned int rdData;
    unsigned bytesWritten;
    unsigned sethDat;
//printf("CPE_IO::CommUFMWrite slot %d, addr %d, bytes %d, data: \n", slot, addr, bytes);
    err="";
    
//    printf("Wait for UFM not busy: ");
    WaitUFMNotBusy(slot, err);
    if(!err.empty())
        return;
//    printf(" success\n");
    
    // clear eeprom
    //Erase low 256 bytes of flash
//    printf("UFM Erase: ");
    CommCPLDWriteReg(slot, CPE_REG_UFM_SETH, UFM_ER_REQ);
    WaitUFMNotBusy(slot, err);
    if(!err.empty())
    {
//        printf("Timeout after erase request\n");
        return;
    }
//    printf(" success\n");
        
    for(bytesWritten=0; bytesWritten<bytes; bytesWritten++)
    {
      if(!using_sim)
      {
        //Write the address
        CommCPLDWriteReg(slot, CPE_REG_UFM_SETL,(addr+bytesWritten)&0xff);
        //Write the data
        CommCPLDWriteReg(slot, CPE_REG_UFM_WDAT, data[bytesWritten] & 0xff);
        //Issue the write UFM request
        sethDat = UFM_WR_REQ;
        if((addr+bytesWritten)&0x100)
            sethDat |= UFM_ADDR_8;
        CommCPLDWriteReg(slot, CPE_REG_UFM_SETH, sethDat);
    
        //wait for flash to be idle again
        WaitUFMNotBusy(slot, err);
        if(!err.empty())
        {
  //          printf("Timeout after write request\n");
            return;
        }

   //    if(0 == bytesWritten%8)
   //         printf("\n");
   //     printf("0x%x:0x%x, ",(addr+bytesWritten) &0x1ff, data[bytesWritten] & 0xff);
      }
    }
    
   // printf("\n\n");
}

unsigned CPE_IO::CpeFlashReadMem(unsigned slot, unsigned cpeModule, unsigned addr, unsigned char* data, unsigned bytes, std::string& err)
{
    unsigned bytesRead =0;
    if(cpeModule > 3)
    {
        err = "CPE_IO::ReadCpeFlashMem: invalid CPE module number must be between 0 & 3";
        return 0;
    }
    
    if(!using_sim)
        bytesRead = CpeFlashReadRegister(slot, cpeModule, FLASH_CMD_READ, addr, data, bytes, err);

    return bytesRead;
}

void CPE_IO::CpeFlashWriteMem(unsigned slot, unsigned cpeModule, unsigned addr, char* data, unsigned bytes, std::string& err)
{
    unsigned int bytesWritten;
    unsigned int pageBytes;
    unsigned int pageOffset;
    unsigned int currSubSectorAddr, lastSubSectorAddr;
    unsigned char rdData=0;
    unsigned dummy =0;
    unsigned count;
    unsigned char wDat[3];
    bool busy;
    bool newSubSector;

    logStatus("CPE_IO::WriteCpeFlashMem slot %d, cpeModule %d, bytes %d\n", slot, cpeModule, bytes);

    if(cpeModule > 3)
    {
        err = "CPE_IO::WriteCpeFlashMem: invalid CPE module number must be between 0 & 3";
        return;
    }

    if(!using_sim)
    {
        // Check whether any previous Write, Program or Erase cycle is on-going
        WaitCpeFlashNotBusy(slot, cpeModule, err);
        if(err.size()>0)
            return;

        bytesWritten =0;
        newSubSector=true;  //this ensures we erase the subsector before the first page program
        while(bytesWritten < bytes)
        {
            pageOffset = addr & (CPE_FLASH_PAGE_SIZE-1); //mask off the address offset in the page
            pageBytes = (bytes-bytesWritten)>CPE_FLASH_PAGE_SIZE?CPE_FLASH_PAGE_SIZE:(bytes-bytesWritten); //use the smaller of bytes remaining to write or page size
            pageBytes = (CPE_FLASH_PAGE_SIZE - pageOffset)>=pageBytes? pageBytes:  (CPE_FLASH_PAGE_SIZE - pageOffset);   //use the smaller of space remaining in the sector or the number of bytes to write
            
//           printf("CPE_IO::WriteCpeFlashMem writing %d bytes to addr 0x%x\n", pageBytes, addr);            
            
 //       CpeFlashReadRegister(slot, cpeModule, FLASH_CMD_READ_FLAG_STAT, dummy, &rdData, 1, err);
 //       printf("Flash Flag Status Register 0x%x\n", rdData);
 //       CpeFlashReadRegister(slot, cpeModule, FLASH_CMD_READ_STATUS, dummy, &rdData, 1, err);
 //       printf("Flash Status Register 0x%x\n", rdData);

            // Clear flag status register        
        CpeFlashReadRegister(slot, cpeModule, FLASH_CMD_READ_FLAG_STAT, dummy, &rdData, 1, err);
//        printf("Flash Flag Status Register 0x%x\n", rdData);
//        printf("Issuing Clear Flag Status cmd\n");
            CpeFlashWriteRegister(slot, cpeModule, FLASH_CMD_CLEAR_FLAG_STAT, dummy, &wDat[0], 0, err);
            if(err.size()>0)
                return;
            
            currSubSectorAddr = addr & (CPE_FLASH_SUBSECTOR_SIZE-1);
            if(newSubSector)
            {
                //Enable Flash Writes
//        printf("Sending Write Enable cmd\n");
                CpeFlashWriteRegister(slot, cpeModule, FLASH_CMD_WRITE_ENABLE, dummy, &wDat[0], 0, err);
                if(err.size()>0)
                    return;
        

 //       printf("Issuing SubSector Erase cmd\n");
                //Erase subsector
                CpeFlashWriteRegister(slot, cpeModule, FLASH_CMD_SUBSECTOR_ERASE, addr, &wDat[0], 0, err);
                if(err.size()>0)
                    return;

        CpeFlashReadRegister(slot, cpeModule, FLASH_CMD_READ_FLAG_STAT, dummy, &rdData, 1, err);
 //       printf("Flash Flag Status Register 0x%x\n", rdData);
 //       printf("Waiting for erase to complete\n");
                // Wait for erase to complete
                WaitCpeFlashNotBusy(slot, cpeModule, err);
                if(err.size()>0)
                    return;
               //Check status of erase operation        
 //       CpeFlashReadRegister(slot, cpeModule, FLASH_CMD_READ_STATUS, dummy, &rdData, 1, err);
 //       printf("Flash Status Register 0x%x\n", rdData);

                CpeFlashReadRegister(slot, cpeModule, FLASH_CMD_READ_FLAG_STAT, dummy, &rdData, 1, err);
                if(err.size()>0)
                    return;
 //       printf("Flash Flag Status Register 0x%x\n", rdData);

                if(   !(rdData & 0x80)  //Busy==0
                    || (rdData & 0x40)  //Erase Suspend==1
                    || (rdData & 0x20)  //Erase Failure==1
                    || (rdData & 0x10)  //Program Failure ==1 
                    || (rdData & 0x08)  //Vpp==Disabled==1
                    || (rdData & 0x04)  //Program Suspend==1
                    || (rdData & 0x02))  //Protection Failure==1
                {
                    logStatus("CpeFlashMem Erase cmd error. Flag status = 0x%x\n", rdData);
                    err="CPE_IO::WriteCpeFlashMem Erase cmd error";
                    return;
                }
                
                lastSubSectorAddr = addr & 0xfff000;
                newSubSector = false;
            } //end if newSubSector
        
            //Enable Flash Writes
//        printf("Sending Write Enable cmd\n");
            CpeFlashWriteRegister(slot, cpeModule, FLASH_CMD_WRITE_ENABLE, dummy, &wDat[0], 0, err);
            if(err.size()>0)
                return;

//        CpeFlashReadRegister(slot, cpeModule, FLASH_CMD_READ_STATUS, dummy, &rdData, 1, err);
//        printf("Flash Status Register 0x%x\n", rdData);

//        CpeFlashReadRegister(slot, cpeModule, FLASH_CMD_READ_FLAG_STAT, dummy, &rdData, 1, err);
//        printf("Flash Flag Status Register 0x%x\n", rdData);
        
            CpeFlashWriteRegister(slot, cpeModule, FLASH_CMD_PAGE_PROG, addr, (unsigned char *)&data[bytesWritten], pageBytes, err);
            if(err.size()>0)
                return;

//        printf("\nFlash Write command issued.\n");
//        CpeFlashReadRegister(slot, cpeModule, FLASH_CMD_READ_STATUS, dummy, &rdData, 1, err);
//        printf("Flash Status Register 0x%x\n", rdData);

//        CpeFlashReadRegister(slot, cpeModule, FLASH_CMD_READ_FLAG_STAT, dummy, &rdData, 1, err);
//        printf("Flash Flag Status Register 0x%x\n", rdData);

//        printf("\nWaiting for operation to finish ...\n");
            //Wait for program operation to finish
            WaitCpeFlashNotBusy(slot, cpeModule, err);
            if(err.size()>0)
                return;

//        printf("Flash write complete. Checking status\n");
            //Check status of write operation        
//        CpeFlashReadRegister(slot, cpeModule, FLASH_CMD_READ_STATUS, dummy, &rdData, 1, err);
//        printf("Flash Status Register 0x%x\n", rdData);

            CpeFlashReadRegister(slot, cpeModule, FLASH_CMD_READ_FLAG_STAT, dummy, &rdData, 1, err);
            if(err.size()>0)
                return;
//        printf("Flash Flag Status Register 0x%x\n", rdData);
            if(   !(rdData & 0x80)  //Busy==0
                || (rdData & 0x40)  //Erase Suspend==1
                || (rdData & 0x20)  //Erase Failure==1
                || (rdData & 0x10)  //Program Failure ==1 
                || (rdData & 0x08)  //Vpp==Disabled==1
                || (rdData & 0x04)  //Program Suspend==1
                || (rdData & 0x02))  //Protection Failure==1
            {
                logStatus("WriteCpeFlashMem Program cmd error. Flag status = 0x%x\n", rdData);
                err="CPE_IO::WriteCpeFlashMem Program cmd error";
                return;
            }
        
            addr += pageBytes;
            bytesWritten += pageBytes;
            currSubSectorAddr = addr & 0xfff000;
            if(lastSubSectorAddr != currSubSectorAddr)
                newSubSector = true;
            
        } //end while bytesWritten<bytes
        logStatus("\nFlash Write Complete\n");
    }
}


void CPE_IO::WaitCpeFlashNotBusy(unsigned slot, unsigned cpeModule, std::string& err)
{
    bool busy = true;
    unsigned count = 1000;
    unsigned dummy=0;
    unsigned char rdData;
    
    err = "";
    while(busy && count--)
    {
        CpeFlashReadRegister(slot, cpeModule, FLASH_CMD_READ_FLAG_STAT, dummy, &rdData, 1, err);
        if(err.size()>0)
            return;
        if((rdData & 0x80))
        {
            busy = false;
        }
        else
            msecWait(1);
    }
    
    if(0==count)
    {
        err="CPE_IO::WaitCpeFlashNotBusy: Timeout waiting for flash not busy";
        return;
    }
}

unsigned CPE_IO::CpeFlashReadRegister(unsigned slot, const unsigned cpeModule, const unsigned readCmd, const unsigned addr, unsigned char *data, const unsigned bytes, std::string& err)
{
    unsigned rdData, garbage, bytesRead;
    bool dummyClocks = false;
    bool addrBytes = false;
     
    bytesRead=0;
  
    if(cpeModule > 3)
    {
      logStatus("CPE_IO::CpeFlashReadRegister unsupported CPE module number 0x%x must be 0-3 \n", cpeModule);
      err = "Unsupported CPE module number";
      return 0;
    }
  
    switch(readCmd)
    {
      case FLASH_CMD_READ_ID:
      case FLASH_CMD_READ_STATUS:
      case FLASH_CMD_READ_FLAG_STAT:
      case FLASH_CMD_READ_NV_CONFIG:
      case FLASH_CMD_READ_VOL_CONFIG:
      case FLASH_CMD_READ_ENH_VOL_CFG:
        addrBytes = false;
        dummyClocks = false;
        break;

      case FLASH_CMD_READ:
      case FLASH_CMD_READ_LOCK:
        addrBytes = true;
        dummyClocks = false;
        break;

      case FLASH_CMD_READ_DISC:
      case FLASH_CMD_FAST_READ:
      case FLASH_CMD_READ_OTP:
        addrBytes = true;
        dummyClocks = true;
        break;
                
      default:
        err = "Unsupported Flash Read Register cmd";
        return 0;
    }
  
    // write the flash command
    WriteFPGARegister(slot, FPGA_CPE_CLK_EN, 0x1,          _enableDelay);  // Turn on clock to Comm CPLD
    usecWait(10);

    WriteFPGARegister(slot, FPGA_CPE_DIN, 0x100,           _enableDelay);  // assert Comm Module CS
    WriteFPGARegister(slot, FPGA_CPE_DIN, (cpeModule<<3),  _enableDelay);  // write command, CPLD address, flash num
    WriteFPGARegister(slot, FPGA_CPE_DIN, (readCmd),       _enableDelay);  // CPLD data, flash read command

 //   printf("CPE_IO::CpeFlashReadRegister sending command 0x%x \n", readCmd);
    rdData = ReadFPGARegister (slot, FPGA_CPE_DOUT, 0);                    // dummy read

    // write the flash address if applicable
    if(addrBytes)
    {
        WriteFPGARegister(slot, FPGA_CPE_DIN,(addr>>16) & 0xFF, _enableDelay);  // CPLD data, flash address bits 23:16
  //      printf("CPE_IO::CpeFlashReadRegister sending addr byte 0x%x \n", (addr>>16) & 0xFF);
        rdData = ReadFPGARegister (slot, FPGA_CPE_DOUT, 0); //dummy read
 
        WriteFPGARegister(slot, FPGA_CPE_DIN,(addr>>8) & 0xFF,  _enableDelay);  // CPLD data, flash address bits 15:8
   //     printf("CPE_IO::CpeFlashReadRegister sending addr byte 0x%x \n", (addr>>8) & 0xFF);
        rdData = ReadFPGARegister (slot, FPGA_CPE_DOUT, 0); //dummy read

        WriteFPGARegister(slot, FPGA_CPE_DIN, addr     & 0xFF,  _enableDelay);  // CPLD data, flash address bits 7:0
   //     printf("CPE_IO::CpeFlashReadRegister sending addr byte 0x%x \n", addr & 0xFF);
        rdData = ReadFPGARegister (slot, FPGA_CPE_DOUT, 0); //dummy read
    }

    if(dummyClocks)
    {
        WriteFPGARegister(slot, FPGA_CPE_DIN, 0,              _enableDelay);  //  generate 8 dummy clocks
 //       printf("CPE_IO::CpeFlashReadRegister dummy clock byte \n");
        rdData = ReadFPGARegister (slot, FPGA_CPE_DOUT, 0);                   //  dummy read
    }

    for(int i=0; i< bytes; i++)
    {
        WriteFPGARegister(slot, FPGA_CPE_DIN, 0,               _enableDelay);  // generate clock cycles to the flash device for reading
        rdData = ReadFPGARegister (slot, FPGA_CPE_DOUT, 0);                   // real read
        data[i] = (unsigned char)(rdData & 0xff);
//        printf("CPE_IO::CpeFlashReadRegister read data byte 0x%x \n", data[i]);
        bytesRead++;
    }

    WriteFPGARegister(slot, FPGA_CPE_DIN, 0x101,           _enableDelay);  // de-assert Comm Module CS
 
    usecWait(20);
    WriteFPGARegister(slot, FPGA_CPE_CLK_EN, 0x0,          _enableDelay);  // Turn off clock to Comm CPLD
    return bytesRead;   
}

void CPE_IO::CpeFlashWriteRegister(unsigned slot, const unsigned cpeModule, const unsigned writeCmd, const unsigned addr, unsigned char* data, const unsigned bytes, std::string& err)
{
    unsigned /*rdData,*/ timeout, numCmdDataBytes, numAddrBytes;
    unsigned addrByte;
    char cpldData;
    bool busy;

    if(cpeModule > 3)
    {
        logStatus("CPE_IO::CpeFlashWriteRegister unsupported CPE module number 0x%x must be 0-3 \n", cpeModule);
        err = "Unsupported CPE module number";
        return;
    } 
      
    switch(writeCmd)
    {
      case FLASH_CMD_WRITE_ENABLE:
      case FLASH_CMD_WRITE_DISABLE:
      case FLASH_CMD_CLEAR_FLAG_STAT:
      case FLASH_CMD_BULK_ERASE:
      case FLASH_CMD_RESUME:
      case FLASH_CMD_SUSPEND:
        numCmdDataBytes =0;
        numAddrBytes=0;
        break;
        
      case FLASH_CMD_WRITE_STATUS:
      case FLASH_CMD_WRITE_VOL_CONFIG:
      case FLASH_CMD_WRITE_ENH_VOL_CFG:
        numCmdDataBytes =1;
        numAddrBytes=0;
        break;

      case FLASH_CMD_WRITE_NV_CONFIG:
        numCmdDataBytes =2;
        numAddrBytes=0;
        break;
    
      case FLASH_CMD_SUBSECTOR_ERASE:
      case FLASH_CMD_SECTOR_ERASE:
        numCmdDataBytes =0;
        numAddrBytes=3;
        break;

      case FLASH_CMD_WRITE_LOCK:
        numCmdDataBytes =1;
        numAddrBytes=3;
        break;

      case FLASH_CMD_PAGE_PROG:
        numCmdDataBytes = bytes?bytes:1;
        numAddrBytes=3;
        break;
        
      //This is a special case to allow RF Diags to write more than one page at a time        
      case FLASH_WRITE_MEM:
        CpeFlashWriteMem(slot, cpeModule, addr, (char*) data, bytes, err);
        return;
        break;
        
      default:
        logStatus("CPE_IO::CpeFlashWriteRegister unsupported cmd 0x%x \n", writeCmd);
        err = "Unsupported cmd";
        return;
    }
      
    if(bytes < numCmdDataBytes)
    {
        logStatus("CPE_IO::CpeFlashWriteRegister expected at least %d data bytes, got %d\n", numCmdDataBytes, bytes);
        err = "Insufficient data";
        return;
    }
    
    // CPLD write
    WriteFPGARegister(slot, FPGA_CPE_CLK_EN, 0x1,                  _enableDelay);  // Turn on clock to Comm CPLD
    usecWait(10);

    WriteFPGARegister(slot, FPGA_CPE_DIN, 0x100,                   _enableDelay);  // assert Comm Module CS
    WriteFPGARegister(slot, FPGA_CPE_DIN, (cpeModule<<3) & 0x078,  _enableDelay);  // write command, CPLD address, flash num
    WriteFPGARegister(slot, FPGA_CPE_DIN, (writeCmd),              _enableDelay);  // CPLD data, flash reg write command
//    printf("CPE_IO::CpeFlashWriteRegister sending command 0x%x \n", writeCmd);
    /*rdData =*/ ReadFPGARegister (slot, FPGA_CPE_DOUT, 0);                            // dummy read

    int i =0;
    while(i < numAddrBytes)
    {
        addrByte =    (addr >> (8*(2-i))) & 0xFF;
        WriteFPGARegister(slot, FPGA_CPE_DIN, addrByte, _enableDelay);           // flash addr data
//        printf("CPE_IO::CpeFlashWriteRegister sending addr byte 0x%x \n", addrByte);
        /*rdData =*/ ReadFPGARegister (slot, FPGA_CPE_DOUT, 0);                            // dummy read
        i++;
    }
    
    i=0;
    while(i< numCmdDataBytes)
    {
//        printf("CPE_IO::CpeFlashWriteRegister sending data byte[%d]: 0x%x \n",i, data[i]);
        WriteFPGARegister(slot, FPGA_CPE_DIN, data[i] & 0xFF, _enableDelay);           // flash reg data
        /*rdData =*/ ReadFPGARegister (slot, FPGA_CPE_DOUT, 0);                                 // dummy read
        i++;
    }

    WriteFPGARegister(slot, FPGA_CPE_DIN, 0x101,                   _enableDelay);  // de-assert Comm Module CS
 
    usecWait(20);
    WriteFPGARegister(slot, FPGA_CPE_CLK_EN, 0x0,                  _enableDelay);  // Turn off clock to Comm CPLD
    return;
}

bool CPE_IO::WriteCpeCalfactorsToFlash(unsigned slot, unsigned cpeModule, std::string filename, std::string &err)
{
    bool calStatus = false;
    int i=0;
    int idxStart;
    signed int checksum=0;
    FLASH_HEADER_U flashHeader;

    LTXC::Cosmos::CpuTickTime startTime;
 
    err="";

    //First check to see if cpeModule is present.
    if(!IsCpePresent(slot, cpeModule))
    {
        err = "CPE_IO::WriteCpeCalfactorsToFlash Error: CPE module not present";
        return false;
    }
    
    FILE* calfile = fopen(filename.c_str(), "r" );
    if ( NULL == calfile )
    {
        err = "CPE_IO::WriteCpeCalfactorsToFlash ERROR: File doesn't exist: " ;
        logStatus("file %s not found\n", filename.c_str());
        return calStatus; 
    }
    fseek(calfile, 0, SEEK_END);
    int64_t sizeOfCalFile = ftell(calfile);
    rewind(calfile);


    int64_t tmpFileSize = sizeOfCalFile + FLASH_HEADER_SIZE; // add space to the fileSize to write the size and Date to flash
    int64_t segmentSize = CPE_FLASH_PAGE_SIZE;
    int64_t writeBufSize = (int64_t)((ceil((double)tmpFileSize / (double)segmentSize)) * segmentSize);
    unsigned char dataToWriteToFlash[writeBufSize];
    char readData[sizeOfCalFile];

    if ( (writeBufSize % segmentSize)!=0 )
    {
        calStatus = false;
        err = "CPE_IO::WriteCpeCalfactorsToFlash ERROR: writeBufSize is not on segment size boundry";
        return calStatus;
    }
  
    // make sure the file size is less than space in flash
    if ( (CPE_FLASH_SUBSECTOR_SIZE *(CPE_FLASH_NUM_SUBSECTORS-1)) <= tmpFileSize )
    {
        logStatus("Flash size in bytes: %d, cal file size: %d \n",(CPE_FLASH_SUBSECTOR_SIZE *(CPE_FLASH_NUM_SUBSECTORS-1)),tmpFileSize );
        err ="CPE_IO::WriteCpeCalfactorsToFlash ERROR: Calfile size too large for flash";
        fclose (calfile);
        calStatus = false;
        return calStatus;
    }

    // Build the flash header
    std::stringstream convert;
    std::string value;
    convert <<   sizeOfCalFile  <<  endl;
    value = convert.str();

    idxStart = sizeof(flashHeader.fhStruct.md5_digest);
    for (i=0; i < sizeof(flashHeader.fhStruct.filesize); i++ )
        flashHeader.fhChar[i+idxStart] = value[i];        

    //Read the data from the disk cal file
    fread(readData, 1, sizeOfCalFile, calfile); // read data from calfile into data structure
    if ( calfile ) fclose (calfile);

    //compute md5 digest on the file
    char md5Sum[MD5_SIZE+1];
    FILE* md5ResultFile;
    std::stringstream md5Cmd;
    md5Cmd << "md5sum " << filename << " > /tmp/CpeCalMd5Chk";
    system(md5Cmd.str().c_str());
    
    md5ResultFile = fopen("/tmp/CpeCalMd5Chk", "r" );
    if(NULL != md5ResultFile)
    {
        fread(md5Sum, 1, MD5_SIZE, md5ResultFile); // read computed md5 hash from disk file into data structure
        fclose(md5ResultFile);
    }
    md5Sum[MD5_SIZE]=0; //zero terminate
    
    strncpy(flashHeader.fhStruct.md5_digest, md5Sum, MD5_SIZE);
    flashHeader.fhStruct.md5_digest[MD5_SIZE]=0; //zero terminate
    
    logStatus("WriteCpeCalfactorsToFlash computed md5sum of: 0x%s\n", md5Sum);
    //compute the header checksum
    flashHeader.fhStruct.hdr_checksum =0;
    for (i = 0; i < FLASH_HEADER_SIZE-sizeof(flashHeader.fhStruct.hdr_checksum); i++ )
        flashHeader.fhStruct.hdr_checksum += flashHeader.fhChar[i];

    // convert to two's complement
    flashHeader.fhStruct.hdr_checksum = ~flashHeader.fhStruct.hdr_checksum +1;
 
    logStatus("Header checkum stored as 0x%x\n", flashHeader.fhStruct.hdr_checksum);
 
    // put the flashHeader into writeCalData buffer
    for (i = 0; i < FLASH_HEADER_SIZE; i++ )
    {
        dataToWriteToFlash[i] = flashHeader.fhChar[i];
    }
        
    // put the caldata into buffer to be written to flash
    int j = 0;
    for (i = FLASH_HEADER_SIZE; i < writeBufSize; i++ )
    {
      dataToWriteToFlash[i] = readData[j++];
    }
    
    //Write the buffer to flash
    CpeFlashWriteMem(slot, cpeModule, CPE_FLASH_CAL_START_ADDR, (char*)dataToWriteToFlash , writeBufSize, err);
    if(err.size()>0)
    {
       return false;
    }
    calStatus = true;
 
    logStatus("CPE_IO::WriteCpeCalfactorsToFlash success\n");
    LTXC::Cosmos::CpuTickTime endLoadTime;
    cout << "Time to read binary file and WriteCalData= "<<LTXC::Cosmos::SecondsValue(endLoadTime.time(startTime)) <<std::endl;
    return calStatus;
}

bool CPE_IO::ReadFlashHeader(unsigned slot, unsigned cpeModule, FLASH_HEADER &flashHeader, std::string &err)
{
    //unsigned bytesRead;
    signed int sumCheck=0;
    int64_t sizeOfCalFile = 0;
    unsigned char readCalHeader[FLASH_HEADER_SIZE];
    int idx = 0;
    int idxStart=0;
    char* pEnd;
    std::stringstream readBackSize;
    std::string readBackValue;

    //check to see if cpeModule is present.
//    printf("CPE_IO::ReadFlashHeader: Checking for module %d present\n", cpeModule);
    if(!IsCpePresent(slot, cpeModule))
    {
        err = "CPE_IO::ReadFlashHeader Error: CPE module not present";
        return false;
    }
//    printf("CPE_IO::ReadFlashHeader: CPE module %d is present\n", cpeModule);
    
    // read and parse the cal file header that we read from flash
    /*bytesRead =*/ CpeFlashReadRegister(slot, cpeModule, FLASH_CMD_READ, CPE_FLASH_CAL_START_ADDR, readCalHeader, FLASH_HEADER_SIZE, err);
    if(err.size()>0)
    {
        logStatus("CPE_IO::ReadFlashHeader Error: %s\n", err.c_str());
        return false;
    }

    //The sum of all header bytes should be zero
//    printf("Validating Flash Header Checksum:\n");
    for(idx=0; idx < FLASH_HEADER_SIZE - sizeof(flashHeader.hdr_checksum); idx++)
    {
//        if(0==idx%8) printf("\n");
//        printf("0x%x ", readCalHeader[idx]);
        sumCheck += readCalHeader[idx];
    }
//    printf("\nsumCheck prior to adding in header checksum is: 0x%x\n", sumCheck);
    
    idxStart = idx;
    flashHeader.hdr_checksum =0;
    for (idx = 0; idx < sizeof(flashHeader.hdr_checksum); idx++ )
    {
       flashHeader.hdr_checksum |=  (unsigned int)(readCalHeader[idxStart+idx] << (8*idx));
    }
//    printf("Read checksum of 0x%x from flash header\n", flashHeader.hdr_checksum);

    sumCheck += flashHeader.hdr_checksum;
    
//    printf("Adding header checksum to calculated checksum: 0x%x, should be zero.\n", sumCheck);
    if(0 != sumCheck)
    {
        err = "CPE_IO::ReadFlashHeader Error: Flash File Header checksum error. Header may be corrupt.";
        return false;
    }

    //MD5 Digest is first
//    printf("Reading md5 digest 0x");
    idxStart=0;
    for (idx = 0 ; idx < sizeof(flashHeader.md5_digest); idx++ )
    {
        flashHeader.md5_digest[idx] = readCalHeader[idxStart+idx] & 0xFF;
//        printf("%x", flashHeader.md5_digest[idx]);
//        if(0!=idx && 0==(idx%4)) printf(" ");
    }
//    printf(" from flash file header\n");
    
    //Filesize is next
//    printf("Reading filesize: ");
    readBackSize << flush;
    idxStart += idx;
    for (idx = 0 ; idx < sizeof(flashHeader.filesize); idx++ )
    {
//        printf("%x ",readCalHeader[idxStart+idx] );
        readBackSize << dec <<  readCalHeader[idxStart+idx] ;
    }
//    printf("\nreadBack %s", readBackSize.str().c_str());
    readBackValue = readBackSize.str();
    flashHeader.filesize = strtoll(readBackValue.c_str(), &pEnd, 10); 
    
//    printf("Read filesize %d from flash file header\n", flashHeader.filesize);
    
    if ( 0 ==  flashHeader.filesize )
    {
        err = "CPE_IO::ReadFlashHeader Error: Flash is empty";
        return false;
    }
    
    return true;

}

bool CPE_IO::ReadCpeCalToFile(unsigned slot, unsigned cpeModule, std::string filename, std::string& err)
{
    //This function simply reads the flash file contents into the filename provided

    bool calStatus = false;
    bool valid;
    bool md5Pass = false;
    int idx = 0;
    int idxStart=0;
    //unsigned bytesRead;
    int64_t sizeOfCalFile = 0;
    char md5Sum[MD5_SIZE+1];
    LTXC::Cosmos::CpuTickTime startTime;
    std::stringstream md5Cmd;
    std::string backupFile;
    FILE* md5ResultFile;
    unsigned slotIdx = slot & 1;
    int i;
    
    logStatus("CPE_IO::ReadCpeCalToFile: %s for CPE module %d\n", filename.c_str(), cpeModule);
        
    // At this point we need to create a disk cal file from flash, but we can only do this is the CPE module is powered
    _cpePowerIsOn = (bool)ReadFPGARegister (slot, FPGA_CPE_CPLD_ON, 1);
    if(!_cpePowerIsOn)
    {
        err = "Cannot read Calibration file to disk. CPE is not powered";
        return false;
    }
    
    // The CPE module is powered on so we can proceed to read from CPE flash
    FLASH_HEADER flashHeader;
    ReadFlashHeader(slot, cpeModule, flashHeader, err);
    
    signed int flashSize = flashHeader.filesize;
    unsigned char readFullFlash[flashSize];

    //Read in the cal file from CPE flash  
    /*bytesRead =*/ CpeFlashReadRegister(slot, cpeModule, FLASH_CMD_READ, CPE_FLASH_CAL_START_ADDR + FLASH_HEADER_SIZE, readFullFlash, flashSize, err);
    if(err.size()>0)
    {
        logStatus("CPE_IO::ReadCpeCalToFile Error: %s\n", err.c_str());
        return false;
    }

    //write the file to disk
    FILE* newCalFile = fopen(filename.c_str(), "w" );
    if(NULL != newCalFile) 
    {
        unsigned int bytesWritten3 = fwrite(&readFullFlash, 1, flashSize, newCalFile); 
        fclose(newCalFile);
    }

    //Validate the disk file md5 hash against the md5 hash read from flash.
    md5Cmd << flush;
    md5Cmd << "md5sum " << filename << " > /tmp/CpeCalMd5Chk";
    system(md5Cmd.str().c_str());
    
    md5ResultFile = fopen("/tmp/CpeCalMd5Chk", "r" );
    if(NULL != md5ResultFile)
    {
        fread(md5Sum, 1, MD5_SIZE, md5ResultFile); // read computed md5 hash from disk file into data structure
        fclose(md5ResultFile);
        md5Sum[MD5_SIZE]=0; //zero terminate
        
        if(0 == strncmp(md5Sum, flashHeader.md5_digest, MD5_SIZE))
            md5Pass = true;
        else
            md5Pass = false;

    }
    else
    {
         md5Pass = false; 
         calStatus = false;
         logStatus("Error: Could not read MD5 digest check results file\n");
    }

    if(md5Pass)
    {
        logStatus("Cal file created on disk. Verified MD5 digest with flash cal file\n");
        calStatus = true;
    }
    else
    {
        logStatus("Error: Calfile created on disk fails MD5 digest check\n");
        calStatus = false;
    }

    cout << "Finished Read" << endl;
    LTXC::Cosmos::CpuTickTime endLoadTime;
    cout << "Time to readCalData and write binary file= "<<LTXC::Cosmos::SecondsValue(endLoadTime.time(startTime)) <<std::endl;

    return calStatus;
}



bool CPE_IO::ReadCpeCalfactors(unsigned slot, unsigned cpeModule, std::string &err)
{
    bool calStatus = false;
    bool valid;
    bool md5Pass = false;
    int idx = 0;
    int idxStart=0;
    //unsigned bytesRead;
    int64_t sizeOfCalFile = 0;
    char md5Sum[MD5_SIZE+1];
    LTXC::Cosmos::CpuTickTime startTime;
    std::stringstream md5Cmd;
    std::string backupFile;
    FILE* md5ResultFile;
    std::stringstream nameStrm;
    std::string filename;
    unsigned slotIdx = slot & 1;
    int i;
    

    //check to see if cpeModule is present in the inventory. It may not be powered on at this time.
    logStatus("CPE_IO::ReadCpeCalfactors: Checking for module %d present\n", cpeModule);
    
    //We need to use the Inventory structure to validate 
    if(1 != _cpeInventory[slotIdx][cpeModule].present[0])
    {
        err = "CPE_IO::ReadCpeCalfactors Error: CPE module not present";
        return false;
    }
    logStatus("CPE_IO::ReadCpeCalfactors: CPE module %d is present\n", cpeModule);

    nameStrm <<"/opt/ltx_nic/calfiles/NH_CPE_SN" << _cpeInventory[slotIdx][cpeModule].serialNum << ".cal";
    filename = nameStrm.str();

    if (fileExist(filename))
    {
        //Validate the disk file md5 hash against the md5 hash stored in flash.
        logStatus("ReadCpeCalfactors comparing md5 digests ... \n");
        md5Cmd << "md5sum " << filename << " > /tmp/CpeCalMd5Chk";
        system(md5Cmd.str().c_str());
    
        md5ResultFile = fopen("/tmp/CpeCalMd5Chk", "r" );
        if(NULL != md5ResultFile)
        {
            fread(md5Sum, 1, MD5_SIZE, md5ResultFile); // read computed md5 hash from disk file into data structure
            fclose(md5ResultFile);
            md5Sum[MD5_SIZE]=0; //zero terminate
        }
        
        if(0 == strncmp(md5Sum, _cpeInventory[slotIdx][cpeModule].cal_md5, MD5_SIZE))
            md5Pass = true;
        else
            md5Pass = false;
        
        if(md5Pass)
            logStatus("Calfile found on disk with matching MD5 digest\n");
        else
            logStatus("Calfile found on disk fails MD5 digest check\n");
    }
        
    if(md5Pass && fileExist(filename))
    {
        // if cal file exists on disk open file and get size 
        FILE* calfile = fopen(filename.c_str(), "r" );
        if (  NULL != calfile )
        {
            logStatus("Disk file MD5 matches Inventory MD5. Reading in CPE Calfactors\n");
                
            //Read file into cal factors array
            fread(&_cpeCalFactorArray[slotIdx][cpeModule][0], sizeof(float),CPE_CALFACTOR_ENTRIES, calfile);
                
            cout << "Finished Read" << endl;
            fclose (calfile); // close the file
            LTXC::Cosmos::CpuTickTime endLoadTime;
            cout << "Time to readCalData and validate binary file= "<<LTXC::Cosmos::SecondsValue(endLoadTime.time(startTime)) <<std::endl;
            calStatus = true;
            return calStatus;
        }
        // the disk cal file info didn't match the flash cal file info we need to backup current file and create the requested disk file from flash
        if ( NULL != calfile )
        {
            fclose (calfile); // close the file for reading
            backupFile = filename + "_backup";
            cout << "Failed file compare, moving file: " << filename << " to " << backupFile << endl;
            rename(filename.c_str(), backupFile.c_str()); 
        }
    }

    // At this point we need to create a disk cal file from flash, but we can only do this is the CPE module is powered
    _cpePowerIsOn = (bool)ReadFPGARegister (slot, FPGA_CPE_CPLD_ON, 1);
    if(!_cpePowerIsOn)
    {
        err = "Calibration file needs to be created on disk but CPE is not powered";
        return false;
    }
    
    // The CPE module is powered on so we can proceed to read from CPE flash
    FLASH_HEADER flashHeader;
    ReadFlashHeader(slot, cpeModule, flashHeader, err);
    
    signed int flashSize = flashHeader.filesize;
    unsigned char readFullFlash[flashSize];

    //Read in the cal file from CPE flash  
    /*bytesRead =*/ CpeFlashReadRegister(slot, cpeModule, FLASH_CMD_READ, CPE_FLASH_CAL_START_ADDR + FLASH_HEADER_SIZE, readFullFlash, flashSize, err);
    if(err.size()>0)
    {
        logStatus("CPE_IO::ReadCpeCalfactors Error: %s\n", err.c_str());
        return false;
    }

    //write the file to disk
    FILE* newCalFile = fopen(filename.c_str(), "w" );
    if(NULL != newCalFile) 
    {
        unsigned int bytesWritten3 = fwrite(&readFullFlash, 1, flashSize, newCalFile); 
        fclose(newCalFile);
    }

    //Validate the disk file md5 hash against the md5 hash read from flash.
    md5Cmd << flush;
    md5Cmd << "md5sum " << filename << " > /tmp/CpeCalMd5Chk";
    system(md5Cmd.str().c_str());
    
    md5ResultFile = fopen("/tmp/CpeCalMd5Chk", "r" );
    if(NULL != md5ResultFile)
    {
        fread(md5Sum, 1, MD5_SIZE, md5ResultFile); // read computed md5 hash from disk file into data structure
        fclose(md5ResultFile);
        md5Sum[MD5_SIZE]=0; //zero terminate
        
        if(0 == strncmp(md5Sum, flashHeader.md5_digest, MD5_SIZE))
            md5Pass = true;
        else
            md5Pass = false;

    }
    else
    {
         md5Pass = false; 
         calStatus = false;
         logStatus("Error: Could not read MD5 digest check results file\n");
    }

    if(md5Pass)
    {
        logStatus("Cal file created on disk. Verified MD5 digest with flash cal file\n");
        //Copy data to calfactors array
        // if cal file exists on disk open file and get size 
        FILE* calfile = fopen(filename.c_str(), "r" );
        if (  NULL != calfile )
        {
            // check size
            fseek(calfile, 0, SEEK_END);
            sizeOfCalFile = ftell(calfile);
            rewind(calfile);   
            if ( sizeOfCalFile == flashHeader.filesize)
            {
                logStatus("Reading in CPE Calfactors\n");
                
                //Read file into cal factors array
                fread(&_cpeCalFactorArray[slotIdx][cpeModule][0], sizeof(float),CPE_CALFACTOR_ENTRIES, calfile);
                fclose (calfile); // close the file
                calStatus = true;
            }
        }
    }
    else
    {
        logStatus("Error: Calfile created on disk fails MD5 digest check\n");
    
        //If the file MD5 check fails, should I retry? Delete the disk file?
        backupFile = filename + "_badmd5";
        cout << "Failed MD5 check moving file: " << filename << " to " << backupFile << endl;
        rename(filename.c_str(), backupFile.c_str()); 
        calStatus = false;
    }

    cout << "Finished Read" << endl;
    LTXC::Cosmos::CpuTickTime endLoadTime;
    cout << "Time to readCalData and write binary file= "<<LTXC::Cosmos::SecondsValue(endLoadTime.time(startTime)) <<std::endl;

    return calStatus;
}

bool CPE_IO::ClearCpeCalfactorsFromFlash(unsigned slot, unsigned cpeModule, std::string &err)
{
    unsigned addr;
    unsigned dummy=0;
    unsigned char wDat, rdData;

    // Check whether any previous Write, Program or Erase cycle is on-going
    WaitCpeFlashNotBusy(slot, cpeModule, err);
    if(err.size()>0)
        return false;
        
    //Erase all subsectors except the first which is reservved for board info
    for(int i=1; i<CPE_FLASH_NUM_SUBSECTORS; i++)
    {
        addr = CPE_FLASH_CAL_START_ADDR + (i*CPE_FLASH_SUBSECTOR_SIZE);
        // Clear flag status register        
        CpeFlashWriteRegister(slot, cpeModule, FLASH_CMD_CLEAR_FLAG_STAT, dummy, &wDat, 0, err);
        if(err.size()>0)
            return false;

        //Enable Flash Writes
        CpeFlashWriteRegister(slot, cpeModule, FLASH_CMD_WRITE_ENABLE, dummy, &wDat, 0, err);
        if(err.size()>0)
            return false;
       
        //Erase subsector
        CpeFlashWriteRegister(slot, cpeModule, FLASH_CMD_SUBSECTOR_ERASE, addr, &wDat, 0, err);
        if(err.size()>0)
            return false;

        // Wait for erase to complete
        WaitCpeFlashNotBusy(slot, cpeModule, err);
        if(err.size()>0)
            return false;

        //Check status of erase operation        
        CpeFlashReadRegister(slot, cpeModule, FLASH_CMD_READ_FLAG_STAT, dummy, &rdData, 1, err);
        if(   !(rdData & 0x80)  //Busy==0
            || (rdData & 0x40)  //Erase Suspend==1
            || (rdData & 0x20)  //Erase Failure==1
            || (rdData & 0x10)  //Program Failure ==1 
            || (rdData & 0x08)  //Vpp==Disabled==1
            || (rdData & 0x04)  //Program Suspend==1
            || (rdData & 0x02))  //Protection Failure==1
        {
            err="CPE_IO::ClearCpeCalfactorsFromFlash Flash Erase cmd error";
            return false;
        }
        
    } //end for

    return true;
}


std::string CPE_IO::SetCpeMux(unsigned slot, unsigned cpeModule, unsigned port)
{
    unsigned cpeRegValue, portReadback;
    unsigned retryCount;
    bool done = false;
    std::stringstream err;
    unsigned slotIdx = slot&1;
    
    if(cpeModule > 3)
    {
        err << "CPE_IO::SetCpeMux unsupported CPE module number " << cpeModule << " must be 0-3.";
        UTL_ReportError (UTL_ERR_GENERIC_WARNING, err.str().c_str());
        return err.str();
    }

    if(port >8 || port ==0)
    {
        err << "CPE_IO::SetCpeMux unsupported CPE port number " << port << " must be 1-8.";
        UTL_ReportError (UTL_ERR_GENERIC_WARNING, err.str().c_str());
        return err.str();
    }
    
    switch(port)
    {
        case 1:
            cpeRegValue = 0x06;
            break;
        case 2:
            cpeRegValue = 0x46;
            break;
        case 3:
            cpeRegValue = 0x42;
            break;
        case 4:
            cpeRegValue = 0x02;
            break;
        case 5:
            cpeRegValue = 0x08;
            break;
        case 6:
            cpeRegValue = 0x88;
            break;
        case 7:
            cpeRegValue = 0x80;
            break;
        case 8:
            cpeRegValue = 0x00;
            break;
        default:    //should never get here based on previous port check
            err << "CPE_IO::SetCpeMux unsupported CPE port number " << port << " must be 1-8.";
            UTL_ReportError (UTL_ERR_GENERIC_WARNING, err.str().c_str());
            return err.str();
    }
    
    _cpeMuxPort[slotIdx][cpeModule] = port;

    NH_CPE_CPLD_REG reg = (NH_CPE_CPLD_REG)((unsigned)CPE_REG_SWITCH_0 + cpeModule);
    
     _cpePowerIsOn = (bool)ReadFPGARegister (slot, FPGA_CPE_CPLD_ON, 1);
    if(_cpePowerIsOn)
    {
        retryCount = 10;
        while (!done && retryCount--)
        {
            CommCPLDWriteReg(slot, reg, cpeRegValue);
    
            //Need to read back port setting to validate that no errors were made in writing value
            portReadback = GetCpeMux(slot, cpeModule);
    
            if(portReadback == port)
                done = true;
        }
        
        if(0 == retryCount)
        {
            err << "CPE_IO::SetCpeMux Error: Retries exceeded attempting to set cpeModule " << cpeModule << " port to " << port << ". Readbacks fail.";
            UTL_ReportError (UTL_ERR_GENERIC_WARNING, err.str().c_str());
            return err.str();
        }
    }
    else
    {
        //Throw Unison error
        err << "NightHawk brick " << slot << " Error: Trying to SetCpeMux selection, DUT/CPE Power is not on." << endl;
        UTL_ReportError (UTL_ERR_GENERIC_WARNING, err.str().c_str());
    }
    
    return "";
       
}

unsigned CPE_IO::GetCpeMux(unsigned slot, unsigned cpeModule)
{
    unsigned cpeRegValue, portNum;
    std::stringstream err;
    unsigned slotIdx = slot&1;

    if(cpeModule > 3)
    {
      logStatus("CPE_IO::GetCpeMux unsupported CPE module number %d must be 0-3 \n", cpeModule);
      return 0;
    }

    NH_CPE_CPLD_REG reg = (NH_CPE_CPLD_REG)((unsigned)CPE_REG_SWITCH_0 + cpeModule);

     _cpePowerIsOn = (bool)ReadFPGARegister (slot, FPGA_CPE_CPLD_ON, 1);
    if(_cpePowerIsOn)
    {
        cpeRegValue = CommCPLDReadReg(slot, reg);
    
        switch(cpeRegValue)
        {
            case 0x06:
                portNum = 1;   
                break;
            case 0x46:
                portNum = 2;  
                break;
            case 0x42:
                portNum = 3;
                break;
            case 0x02:
                portNum = 4;
                break;
            case 0x08:
                portNum = 5;
                break;
            case 0x88:
                portNum = 6;
                break;
            case 0x80:
                portNum = 7;
                break;
            case 0x00:
                portNum = 8;
                break;
            default:
                portNum = 99;
                break;
        }
    }
    else
    {
        //Throw Unison error
        err << "NightHawk brick " << slot << " Error: Trying to GetCpeMux setting, DUT/CPE Power is not on." << endl;
        UTL_ReportError (UTL_ERR_GENERIC_WARNING, err.str().c_str());
    }
    
    _cpeMuxPort[slotIdx][cpeModule] = portNum;
    
    return portNum;
}

bool CPE_IO::IsCpePresent(unsigned slot, unsigned cpeModule)
{
    unsigned char deviceId[20];
    unsigned dummy=0;
    std::string err = "";
    unsigned slotIdx = slot&1;

    if(cpeModule > 3)
    {
      logStatus("CPE_IO::IsCpePresent unsupported CPE module number 0x%x must be 0-3 \n", cpeModule);
      return false;
    }
    
//ToDo: Validate that slot in range, and that a Nighthawk instrument is present in the slot

    _cpePresent[slotIdx][cpeModule]=false;
    _cpePowerIsOn = (bool)ReadFPGARegister (slot, FPGA_CPE_CPLD_ON, 1);

    if(_cpePowerIsOn)
    {

        CpeFlashReadRegister(slot, cpeModule, FLASH_CMD_READ_ID, dummy, &deviceId[0], 4, err);
        if(err.size()>0)
        {
            return false;
        }

//        printf("0x%x, 0x%x, 0x%x, 0x%x \n", deviceId[0], deviceId[1], deviceId[2], deviceId[3]);

        if(0x20 == deviceId[0] &&
           0xBA == deviceId[1] &&
           0x16 == deviceId[2] &&
           0x10 == deviceId[3])
        {
            _cpePresent[slotIdx][cpeModule]=true;
            return true;
        }
        else
            return false;
    }
    else
    {
        err = "DUT Power is off. Cannot validate CPE presence.";
        return false;
    }
}

void CPE_IO::WaitUFMNotBusy(unsigned slot, std::string& err)
{
  unsigned ctr=0;
  unsigned busy;
  
  if(!using_sim)
  {
    busy = CommCPLDReadReg(slot, CPE_REG_UFM_SETH) & UFM_BUSY;
    while( busy)
    {
        if(ctr++>10000)
        { //Wait up to 1 sec
            err ="ERROR: Timed out waiting for UFM_BSY false ";
            return;
        }else
            msecWait(1);
         busy = CommCPLDReadReg(slot, CPE_REG_UFM_SETH) & UFM_BUSY;
    }
  }
}

void CPE_IO::WaitUFMDataValid(unsigned slot, std::string& err)
{
  unsigned ctr=0;
  unsigned dv;
  
  if(!using_sim)
  {
    dv = CommCPLDReadReg(slot, CPE_REG_UFM_SETH) & UFM_DV;
    while( 0==dv)
    {
        if(ctr++>10000)
        { //Wait up to 1 sec
            err ="ERROR: Timed out waiting for UFM_DV true ";
            return;
        }else
            msecWait(1);
        dv = CommCPLDReadReg(slot, CPE_REG_UFM_SETH) & UFM_DV;
    }
  }
}

double CPE_IO::GetTemperature(unsigned slot, unsigned sensor)
{
    double temperature=0.0;
    unsigned lowByte, highByte, resetData, count, limit;
    unsigned int combined;
    
    count =0;
    limit = 100;
    
     _cpePowerIsOn = (bool)ReadFPGARegister (slot, FPGA_CPE_CPLD_ON, 1);

    if(_cpePowerIsOn)
    {
        //Read the CPLD reset register and check for busy
        resetData = CommCPLDReadReg(slot, CPE_REG_RESET);
        while((resetData & I2C_BUSY) && (count++ < limit))
        {
            msecWait(1);
            resetData = CommCPLDReadReg(slot, CPE_REG_RESET);
        }
    
        if(resetData & I2C_BUSY)
            return -99.9; //return invalid reading
        
        resetData =0;
      
        //Set the temp sensor addr bits. Comm CPLD now supports up to 8 temp sensors (3 addr bits)
        if(sensor & 0x01)
            resetData |= I2C_ADDR_0;
        else
            resetData &= ~I2C_ADDR_0;
        
        if(sensor & 0x02)
            resetData |= I2C_ADDR_1;
        else
            resetData &= ~I2C_ADDR_1;

        if(sensor & 0x04)
            resetData |= I2C_ADDR_2;
        else
            resetData &= ~I2C_ADDR_2;

        //Set I2C read request bit
        resetData |= I2C_RD_REQ;
        CommCPLDWriteReg(slot, CPE_REG_RESET, resetData);
    
        count =0;
        resetData = CommCPLDReadReg(slot, CPE_REG_RESET);
        while(0==(resetData & I2C_DV) && (count++ < limit))
        {
            msecWait(1);
            resetData = CommCPLDReadReg(slot, CPE_REG_RESET);
        }
    
        if(0==(resetData & I2C_DV))
            return -89.9; //return invalid reading

        //Read temp sensor
        lowByte  = CommCPLDReadReg(slot, CPE_REG_TEMP_L);
        highByte = CommCPLDReadReg(slot, CPE_REG_TEMP_H);
        highByte &= 0x07; // highByte is really 3 bits.
        combined = (highByte << 8) | lowByte;
    
        if(combined & 0x0400)
        {
            // bit 10 is the sign: 1=negative
            combined = (combined ^ 0x7ff)+1; //two's complement
            temperature = -1.0 *((double)combined * 0.125);
        }
        else
        {
            // bit 10 is the sign: 0=positive
            temperature = ((double)combined * 0.125);
        }
    }   //end if _cpePowerIsOn
    else
    {
        temperature = -79.9;    //return invalid reading
    }
       
    return temperature;
}
