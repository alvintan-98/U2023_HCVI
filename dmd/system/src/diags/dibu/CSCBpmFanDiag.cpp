
//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CSCBpmFanDiag.cpp $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2007 Credence Systems Corporation
//
// Version: 1.0
//
// Date:
// Author:  Cheng-Wei Lee
//
// Description:
//
//
// 12/20/07 CWL: Created
//

#include "CSCBpmFanDiag.h"
// #include "CDCCalUtil.h"
#include "UtilImpl.h"
#include <math.h>
#include "testerbus/manager/TesterBusIf.h"

#define	D40_CONFIG_ENABLE	1

using namespace LTXC;
using namespace CSC;
using namespace CSC::Services;
using namespace CSC::Diag;
using namespace CSC::Diag::Dibu;

//***************************************************************************
//* If the ramp up time is more than 40 seconds, the test should be failed.
//***************************************************************************
const double            FAN_SETUP_WAIT_TIME     = 4.0;
const unsigned int      FAN_SETUP_MAX_WAIT_LOOP = 15;

//***************************************************************************
//*
//***************************************************************************
CSCBpmFanControl::CSCBpmFanControl(int slot, CTaskBase *dcInterface)
                : CSCDibuDiagBaseClass(dcInterface)
{
   m_slot   = slot;
   m_DCInterface = dcInterface;

   init(m_slot);
}

//***************************************************************************
//*
//***************************************************************************
CSCBpmFanControl::~CSCBpmFanControl(void)
{

}

//***************************************************************************
//*
//***************************************************************************
int
CSCBpmFanControl::runTest(void)
{

   unsigned int		cntl_rate = 0x24;
   unsigned int		fan_rate  = 0x24;
   unsigned int		min_rate  = 37;
   unsigned int		max_rate  = 45;
   unsigned int		inc_rate  = 4;
   unsigned int		bucket    = 1;
   unsigned int		version;
   char                 buf[256];
   int	                taskResult;
   unsigned int         fan_speed;
   unsigned int         reading;
   BPMSpiInterfaceImp * pBpmSpiInterface;

   taskResult = keTR_PASSED;

   sprintf(buf,"Fan Speed Diagnostic -\n");
   m_DCInterface->LogMessage(buf, keDCLOG_ALL);

   Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
   // get first module
   int module;
   translator.systemSlot2physicalCageSlot(CSCTHConfigMap::getInstance()->getConfigTable().begin()->first, module);
   if (m_slot != translator.physicalCageSlot2systemSlot(module, 9)) {
     sprintf(buf,"DIBU card has to be on slot 9 of module %d to perform this diagnostic.", module);
       m_DCInterface->LogMessage(buf, keDCLOG_ALL);
       taskResult = keTR_NONE;
       return(taskResult);
   }

   if (m_DIBUCardImp->isBpmInterfaceSpi ( ) != true) {
       sprintf(buf,"DIBU card has suport SPI bus to perform this diagnostic.");
       m_DCInterface->LogMessage(buf, keDCLOG_ALL);
       taskResult = keTR_NONE;
       return(taskResult);
   }

   pBpmSpiInterface =
         static_cast<BPMSpiInterfaceImp*>(m_DIBUCardImp->getBpmInterface ( ));

#  if (D40_CONFIG_ENABLE)
   if (pBpmSpiInterface->isThmbPresent(true)) {
       cntl_rate = 0x18;
       fan_rate  = 0x18;
//       fan_rate  = 0x1F;
       min_rate  = 24;
       max_rate  = 28;
       inc_rate  = 2;
       bucket    = 4;
   }
#  endif   // D40_CONFIG_ENABLE

   int slotByModule(translator.systemSlot2physicalCageSlot(m_slot, module));
   for (unsigned int mod = 0; mod < bucket; mod++) {

      if (pBpmSpiInterface->getVersionInfo(mod, version) == false) {
	 continue;
      }
      sprintf(buf,"\nInitialize module %d fan ...\n", mod);
      m_DCInterface->LogMessage(buf, keDCLOG_ALL);
      pBpmSpiInterface->init(mod, slotByModule);
      CSCUtilImpl::DMD_wait(8.0);

      sprintf(buf,"\n\nTesting Module %u ...\n", mod);
      m_DCInterface->LogMessage(buf, keDCLOG_ALL);

      pBpmSpiInterface->getFanCtrlRegister(mod, fan_speed);
      if (fan_speed != cntl_rate) {
          sprintf(buf,"Fan speed seting is %d RPM after reset, it should be %d RPM. Test abort\n",
                fan_speed * 100, cntl_rate * 100);
          m_DCInterface->LogMessage(buf, keDCLOG_FAIL);
          taskResult = keTR_FAILED;
	  continue;
      }

      pBpmSpiInterface->getFanRateRegister(mod, fan_speed);
      if ((fan_speed > (fan_rate + 1)) || (fan_speed < (fan_rate - 1))){
          sprintf(buf,"Actual fan speed reading is %d RPM after reset, it should be in range between %d RPM and %d RPM. Test abort.\n",
                fan_speed * 100, (fan_rate - 1) * 100, (fan_rate + 1) * 100);
          m_DCInterface->LogMessage(buf, keDCLOG_ALL);
          taskResult = keTR_FAILED;
	  continue;
      }

      sprintf(buf,"\n\nFan Speed Set    Minimum    Actual    Maximum    Status\n");
      m_DCInterface->LogMessage(buf, keDCLOG_ALL);
      sprintf(buf, "=============    =======    ======    =======    ======\n");
      m_DCInterface->LogMessage(buf, keDCLOG_ALL);

      //************************************************************************
      //* According to the spec., the maximum fan speed is 4600 rpm.
      //* Since there may be some factors limit the fan speed to reach the
      //* maximum speed, the maximum test speed is set to 4500 rpm.
      //************************************************************************
      for (fan_speed = min_rate; fan_speed <= max_rate; fan_speed += inc_rate) {
         pBpmSpiInterface->setFanCtrlRegister(mod, fan_speed);

         for (unsigned int count = 0;count < FAN_SETUP_MAX_WAIT_LOOP; count++) {
            CSCUtilImpl::DMD_wait(FAN_SETUP_WAIT_TIME);
            pBpmSpiInterface->getFanRateRegister(mod, reading);
            if ((reading <= fan_speed + 1) && (reading >= fan_speed - 1)) {
               break;
            }
         }
         if ((reading > fan_speed + 1) || (reading < fan_speed - 1)) {
            sprintf(buf,"     %4d          %4d      %4d       %4d      Fail\n",
                fan_speed * 100, (fan_speed - 1) * 100, reading * 100,
                (fan_speed + 1) * 100);
            m_DCInterface->LogMessage(buf, keDCLOG_FAIL);
            taskResult = keTR_FAILED;

	    int ret = m_DCInterface->ReportMsrmntResult(keTR_FAILED);
            if (ret == keCMD_STOP) {
	       throw keTR_ABORTED;
            }
         }
         else {
            sprintf(buf,"     %4d          %4d      %4d       %4d      Pass\n",
                fan_speed * 100, (fan_speed - 1) * 100, reading * 100,
                (fan_speed + 1) * 100);
            m_DCInterface->LogMessage(buf, keDCLOG_PASS);
	    int ret = m_DCInterface->ReportMsrmntResult(keTR_PASSED);
            if (ret == keCMD_STOP) {
	       throw keTR_ABORTED;
            }

         }

      }  //for (fan_speed =  ...

      // Slow down the fan
      pBpmSpiInterface->setFanCtrlRegister(mod, min_rate);
      pBpmSpiInterface->init(mod, slotByModule);

   }  // for (unsigned int mod ...

   // Restore the inital state

   return(taskResult);

} // end CSCBpmFanControl::runTest

//***************************************************************************
//*
//***************************************************************************
void
CSCBpmFanDiagWrapper::registerTask()
{
    Register("Star BP Fan Control Test",
	     keTSKTYPE_DIAGNOSTICS,
	     ((std::string(__FILE__) + std::string(__func__)).c_str()),
	     "REV000",
	     // description:
	     "The test is used to test whether the system fan can reach the specified rpm within the period of time. "
             );

    DeclareTargetType(csc::keInstrumentType_DIBU);

} // end CSCBpmFanDiagWrapper::registerTask

//***************************************************************************
//*
//***************************************************************************
int
CSCBpmFanDiagWrapper::runTask()
{
    int taskResult = keTR_ABORTED;

    // Get Slot of the board being tested
    int iSlot(0);
    if(!GetTargetLocation(&iSlot))
	{
	    Trace("No slot information provided.\n", keDCTRACE_ALL);
	    return keTR_ABORTED;
	}

    try {

        // instantiate CSCDibuDiagsGndSensechks class
	CSCBpmFanControl fan_cntl(iSlot, this);

	taskResult = fan_cntl.runTest ( );

    } catch (CSCErrorException  &e)  {
	cerr << e.getMessage().c_str();
	cerr << e.getInternalMessage().c_str();
    } catch (exception  &e)  {
	cerr << e.what() << endl;
    }

    return taskResult;

} // end CSCBpmFanDiagWrapper::runTask

