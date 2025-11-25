/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/********************************************
 * NightHawk RF Physical driver
 * 2011-12-21 rnardi
 ******************************************/
#include "nh_dig_io.h"
#include "nh_synth_io.h"
#include "nh_recv_io.h"
#include "nh_src_io.h"
#include "rf/rfnh/rfnh_hardware.h"
#include "nh_awg_io.h"
#include "testerbus/manager/InstrumentTable.h"

using namespace std;
using namespace LTXC;
using namespace std;

extern NightHawkCalTable  * RFNHCAL[];
extern bool RFNHCAL_loaded[];
extern bool NighthawkIsCPIx;

#define ENABLE_DRIVER_LOG false
FILE * drvLogFD = NULL;
RFNH_HARDWARE::RFNH_HARDWARE(){

  logStatus("IN: RFNH_HARDWARE constructor");
}

RFNH_HARDWARE::~RFNH_HARDWARE( ){
}

bool CheckHardwareAgainstCal(unsigned brick, std::string &name, std::string &hwPartNum, std::string &hwSerial, std::string &hwRev, 
                                                     std::string &calPartNum, std::string &calSerial, std::string &calRev)
{
    bool result = true;
    
        if(calPartNum.compare("")!=0 && hwPartNum.compare("")!=0 && hwPartNum.compare("-")!=0 && hwPartNum.compare(calPartNum) != 0)
        {
            std::stringstream err;
            result = false;
            err << "NightHawk brick " << brick << ", " << name << " part number " << hwPartNum << " does not match calibrated " << name << " part number " << calPartNum << "." << endl;
            UTL_ReportError (UTL_ERR_GENERIC_WARNING, err.str().c_str());
        }
        if(calSerial.compare("")!=0 && hwSerial.compare("")!=0 && hwSerial.compare(calSerial) != 0)
        {
            std::stringstream err;
            result = false;
            err << "NightHawk brick " << brick << ", " << name << " serial number " << hwSerial <<" does not match calibrated " << name <<" serial number " << calSerial <<"." <<endl;
            UTL_ReportError (UTL_ERR_GENERIC_WARNING, err.str().c_str());
        }
        if(calRev.compare("")!=0 && hwRev.compare("")!=0 && hwRev.compare(calRev) != 0)
        {
            std::stringstream err;
            result = false;
            err << "NightHawk brick " << brick << ", " <<name << " revision " << hwRev <<" does not match calibrated " << name << " revision " << calRev << "." << endl;
            UTL_ReportError (UTL_ERR_GENERIC_WARNING, err.str().c_str());
        }
        
    return result;
}

void RFNH_HARDWARE::Initialize(bool power_up){
  logStatus("IN: RFNH_HARDWARE::Initialize pwruup=%d\n",power_up);
  if(power_up){
    #if ENABLE_DRIVER_LOG
	    drvLogFD=fopen("/tmp/RFNHLoadCal.Log", "w"); 
	    fprintf(drvLogFD,"IN: RFNH_HARDWARE::Initialize pwrup=%d\n",power_up);
    #endif
	LoadCalFactors();

    #if ENABLE_DRIVER_LOG
	fflush(drvLogFD);
	#endif
  }
  unsigned slot[2];
  slot[0]=GetNHBrickSlot(1);
  slot[1]=GetNHBrickSlot(2);
  for(int i=0; i<2; i++){
    if(slot[i] ==-1)
      continue;
    else{
      //Check temperature using Source module as proxy for unit. 
      //Calibration file must have been loaded, and temperature must be within +/- 10C of calibrated temperature
      
      if(power_up && SRC_IO::isCalFileLoaded(slot[i]) && !SRC_IO::isTemperatureInRange(slot[i], 10.0))
      {
        std::stringstream err;
        err  << "Current NightHawk brick " << (i+1) <<" temperature of " << SRC_IO::GetTemperature(slot[i]) << " degrees C is not within the calibrated range.";
        //err  << " This unit was calibrated at " << SRC_IO::GetCalTemperature(slot[i]) << " degrees C.";
        UTL_ReportError (UTL_ERR_GENERIC_WARNING, err.str().c_str());
        logStatus("Warning: NIGHTHAWK hardware brick %d not within calibrated temperature range", i+1);
      }
      
      if(power_up && SRC_IO::isCalFileLoaded(slot[i]))
      {
        //Check hardware module serial numbers against serial numbers stored in calibration file
        std::string name;
        std::string hwPartNum, hwSerial, hwRev;
        std::string calPartNum, calSerial, calRev;
        unsigned brick = SLOT_TO_BRICK(slot[i]);
      
        //Unit
        name = "Nighthawk Unit";
        ReadNighthawkBoardInfo(slot[i], hwPartNum, hwSerial, hwRev, NH_UNIT_INFO);
        RFNHCAL[brick-1]->GetUnitInfo(calPartNum, calSerial, calRev);
        CheckHardwareAgainstCal(brick, name, hwPartNum, hwSerial, hwRev, calPartNum, calSerial, calRev);

        //Baseboard module
        name = "Baseboard";
        ReadNighthawkBoardInfo(slot[i], hwPartNum, hwSerial, hwRev, NH_BASEBOARD_INFO);
        RFNHCAL[brick-1]->GetBaseboardInfo(calPartNum, calSerial, calRev);
        CheckHardwareAgainstCal(brick, name, hwPartNum, hwSerial, hwRev, calPartNum, calSerial, calRev);

        //AWG module
        name = "Awg";
        ReadNighthawkBoardInfo(slot[i], hwPartNum, hwSerial, hwRev, AWG_MODULE_INFO);
        RFNHCAL[brick-1]->GetAwgInfo(calPartNum, calSerial, calRev);
        CheckHardwareAgainstCal(brick, name, hwPartNum, hwSerial, hwRev, calPartNum, calSerial, calRev);

        //Src module
        name = "Source";
        ReadNighthawkBoardInfo(slot[i], hwPartNum, hwSerial, hwRev, SRC_MODULE_INFO);
        RFNHCAL[brick-1]->GetSourceInfo(calPartNum, calSerial, calRev);
        CheckHardwareAgainstCal(brick, name, hwPartNum, hwSerial, hwRev, calPartNum, calSerial, calRev);
      
        //Dig module
        name = "Digitizer";
        ReadNighthawkBoardInfo(slot[i], hwPartNum, hwSerial, hwRev, DIG_MODULE_INFO);
        RFNHCAL[brick-1]->GetDigitizerInfo(calPartNum, calSerial, calRev);
        CheckHardwareAgainstCal(brick, name, hwPartNum, hwSerial, hwRev, calPartNum, calSerial, calRev);
      
        //Recv module
        name = "Receiver";
        ReadNighthawkBoardInfo(slot[i], hwPartNum, hwSerial, hwRev, RECV_MODULE_INFO);
        RFNHCAL[brick-1]->GetReceiveInfo(calPartNum, calSerial, calRev);
        CheckHardwareAgainstCal(brick, name, hwPartNum, hwSerial, hwRev, calPartNum, calSerial, calRev);
     
        //Synth module
        name = "Synthesizer";
        ReadNighthawkBoardInfo(slot[i], hwPartNum, hwSerial, hwRev, SYNTH_MODULE_INFO);
        RFNHCAL[brick-1]->GetSynthesizerInfo(calPartNum, calSerial, calRev);
        CheckHardwareAgainstCal(brick, name, hwPartNum, hwSerial, hwRev, calPartNum, calSerial, calRev);
      
        //LED Module
        name = "LED";
        ReadNighthawkBoardInfo(slot[i], hwPartNum, hwSerial, hwRev, LED_MODULE_INFO);
        RFNHCAL[brick-1]->GetLedInfo(calPartNum, calSerial, calRev);
        CheckHardwareAgainstCal(brick, name, hwPartNum, hwSerial, hwRev, calPartNum, calSerial, calRev);

      }
      
      
       
      SYN_IO::Initialize(slot[i],power_up);
      DIG_IO::Initialize(slot[i],power_up);
      DIG_ADC::Initialize(slot[i],power_up);
      DIG_CONNECT::Initialize(slot[i],power_up);
      DIG_DAC::Initialize(slot[i],power_up);
      SRC_IO::Initialize(slot[i],power_up);
      RECV_IO::Initialize(slot[i],power_up);
      if(power_up || RFNHIsDiag)
	    AWG_IO::Initialize(slot[i],"rfnh",power_up);
      //BOB For now until triggers inplemented do this
      WriteFPGARegister(slot[i],FPGA_ADC_TRIG_SEL,(unsigned)0);       //Trigger all channels with ch 0 CPU trigger
      WriteFPGARegister(slot[i],FPGA_ADC_TRIG_CPU_ENABLE,(unsigned)1); //Enable CH0 CPU trigger
    }
  }
}

void RFNH_HARDWARE::AddHardware( string name, const unsigned short slot, const BoardPartInfo boardInfo, unsigned int address )
{
  logStatus("IN: RFNH_HARDWARE::AddHardware");
  unsigned FPGARev;
  logStatus("****  IN: RFNH_HARDWARE::AddHardware"); 
  Cosmos::BitMask const &nhSlots = Core::TesterBus::InstrumentTable::getInstrumentTable().getLabeledSlots(BOARD_NAME_NIGHTHAWK); // available only after testerBusIf.initBus()
  unsigned brick((slot % 2) + 1);
  bool isFirstBrick(brick == 1);

  if (!nhSlots[slot])
    logStatus("ERROR: Invalid slot number=%d for NIGHTHAWK RF hardware",slot);
  else {
    SetNHBrickSlot(brick,slot);
    if(isFirstBrick) SetFPGAMode(slot);
  }
}

void RFNH_HARDWARE::LoadCalFactors(void){

  unsigned slot1 = GetNHBrickSlot(1);
  unsigned slot2 = GetNHBrickSlot(2);

  RFNHCAL[0] = new NightHawkCalTable; //Instantiate Object for each head and assume we'll use them
  RFNHCAL[1] = new NightHawkCalTable;
  RFNHCAL_loaded[0]=false;
  RFNHCAL_loaded[1]=false;

  //BOB Need to think about how we could get valid cal file in simulator
  if(using_sim){
    if(slot1 != -1)
      RFNHCAL_loaded[0]=true;
    if(slot2 != -1)
      RFNHCAL_loaded[1]=true;
    return;
  }

  char buf[5000];
  string BaseName = getenv( "CUSTOMER_DIR" );
  BaseName.append("/testers/");
  BaseName.append(getenv( "LTX_TESTER" ));
  BaseName.append("/calfiles/NightHawk_Calfactors_Factory_SN");
  string partNum, serial, rev;

  std::stringstream stream;
  bool sts;//true == good
  string Filename;
  if(slot1 != -1){
    ReadNighthawkBoardInfo(slot1, partNum, serial, rev );
    Filename = BaseName + serial + ".cal";
    string backup(Filename);
    backup.append("_backup");

    sts =  ReadNighthawkCalfactorsFromFlash(1, Filename.c_str() );
    if(!sts){
      if(access(Filename.c_str(), R_OK) !=0){
	logStatus("ERROR: Calling ReadNighthawkCalfactorsFromFlash failed\n");
	return;
      }
    }

    //See if flash has old format....it is smaller than backup
    //If so, use backup
    struct stat stcal, stbackup;
    unsigned calSize, backupSize;
    calSize=backupSize=0;

    if(stat(Filename.c_str(), &stcal) == 0)
      calSize=stcal.st_size;
    if(access(backup.c_str(),R_OK) == 0){ 
       if(stat(backup.c_str(),&stbackup) ==0)
	 backupSize=stbackup.st_size;
    }
/*
    if(backupSize>calSize){
      string obsolete(Filename);
      obsolete.append(".obsolete");
      rename(Filename.c_str(),obsolete.c_str());
      rename(backup.c_str(),Filename.c_str());
    }
*/
    logStatus("LOOKING FOR CAL File: %s   \n", calSize >= backupSize ?Filename.c_str() : backup.c_str());

    if(CAL_OK == RFNHCAL[0]->ReadFromFile(Filename)){
      RFNHCAL_loaded[0]=true;
      logStatus("FOUND\n");
    }else
      logStatus("NOT FOUND\n");
  }
  if(slot2 != -1){
    ReadNighthawkBoardInfo(slot2, partNum, serial,rev );
    Filename = BaseName + serial + ".cal";
    //stream=BaseName + serial + ".cal_bob";
    sts =  ReadNighthawkCalfactorsFromFlash(2, Filename.c_str() );
    if(!sts){
      logStatus("ERROR: Calling ReadNighthawkCalfactorsFromFlash failed\n");
      return;
    }
    if(CAL_OK == RFNHCAL[1]->ReadFromFile(Filename))
      RFNHCAL_loaded[1]=true;
  }

}







