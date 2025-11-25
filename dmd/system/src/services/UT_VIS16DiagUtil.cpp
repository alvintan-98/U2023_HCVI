//************************************************************************
//
//   Revision Information:
//
//   $Revision$
//   $Date$
//   $Author$
//
//************************************************************************
//
//   $Workfile: VIS16DiagUtil.cpp $
//
//------------------------------------------------------------------------
//
//   Copyright(c) Credence-SZ Systems GmbH, 2004
//
//   Version:       1.0
//
//   Date:          May, 07, 2004
//
//   Author:        Raimund Baltin
//
//   Description:   Utilities for simple diag or advanced unit test.
//
//
//
//************************************************************************

#include "UT_ServicesUtil.h"
#include "UT_VIS16DiagUtil.h"
#include <iostream>
#include <iomanip>
#include <fstream>
#include <ctime>
#include <cmath>
#include "UtilImpl.h"


using namespace std;
using namespace vis16;
using namespace csc;
using namespace CSC::DMD;

VIS16Test::VIS16Test(csc::UINT32 key, const std::string description)
   : UTTest<CSCVIS16Type>(key, description, csc::keInstrumentType_VIS16)
{
}


VIS16Test::~VIS16Test()
{
}


csc::SignalID VIS16Test::channelToSignal(csc::UINT32 channel)
{
   const csc::SignalID ch[] = { (keInstrumentType_VIS16 << 24) | 0x00,
                           (keInstrumentType_VIS16 << 24) | 0x01,
                           (keInstrumentType_VIS16 << 24) | 0x02,
                           (keInstrumentType_VIS16 << 24) | 0x03,
                           (keInstrumentType_VIS16 << 24) | 0x04,
                           (keInstrumentType_VIS16 << 24) | 0x05,
                           (keInstrumentType_VIS16 << 24) | 0x06,
                           (keInstrumentType_VIS16 << 24) | 0x07,
                           (keInstrumentType_VIS16 << 24) | 0x08,
                           (keInstrumentType_VIS16 << 24) | 0x09,
                           (keInstrumentType_VIS16 << 24) | 0x0a,
                           (keInstrumentType_VIS16 << 24) | 0x0b,
                           (keInstrumentType_VIS16 << 24) | 0x0c,
                           (keInstrumentType_VIS16 << 24) | 0x0d,
                           (keInstrumentType_VIS16 << 24) | 0x0e,
                           (keInstrumentType_VIS16 << 24) | 0x0f,
                           (keInstrumentType_VIS16 << 24) | 0x10,
                           (keInstrumentType_VIS16 << 24) | 0x11,
                           (keInstrumentType_VIS16 << 24) | 0x12,
                           (keInstrumentType_VIS16 << 24) | 0x13,
                           (keInstrumentType_VIS16 << 24) | 0x14,
                           (keInstrumentType_VIS16 << 24) | 0x15,
                           (keInstrumentType_VIS16 << 24) | 0x16,
                           (keInstrumentType_VIS16 << 24) | 0x17,
                           (keInstrumentType_VIS16 << 24) | 0x18,
                           (keInstrumentType_VIS16 << 24) | 0x19,
                           (keInstrumentType_VIS16 << 24) | 0x1a,
                           (keInstrumentType_VIS16 << 24) | 0x1b,
                           (keInstrumentType_VIS16 << 24) | 0x1c,
                           (keInstrumentType_VIS16 << 24) | 0x1d,
                           (keInstrumentType_VIS16 << 24) | 0x1e,
                           (keInstrumentType_VIS16 << 24) | 0x1f,
                           (keInstrumentType_VIS16 << 24) | 0x20};
   if(channel < 32) {
      return ch[channel];
   } else {
      return ch[32];
   }
}

int VIS16Test::getNumberOfVis16Instruments ( )
{
    int numOfVis16Inst = 0;

    CSCTHConfigMap *pTHConfig            = CSCTHConfigMap::getInstance();
    for ( size_t i = 0; i < pTHConfig->get_m_configMapSize( ) ; i++ )  {

        const CSCTHConfigMap::SlotConfigMap& entry = pTHConfig->getConfigMapEntry( i ) ;
        csc::teInstrumentType instType = entry.get_m_instrumentType ( );

        if ( instType == csc::keInstrumentType_VIS16 ) numOfVis16Inst++;

    }

    return numOfVis16Inst;
}

void VIS16Test::loadDiagonalResMap()
{
    CSCMessageDriverInterface *pMsgDrvIf = CSCMessageDriverInterface::getInstance();
    vector<CSCTHConfigMap::SlotConfigMap> slotConfigMapVec;
    vector<CSCTHConfigMap::SlotConfigMap>::iterator  configIter;
    pMsgDrvIf->getTestHeadConfig( slotConfigMapVec );

    csc::UINT32 site_count  = 1; //  assumption for unit test
    csc::UINT32 module_count= 4; 
    csc::UINT32 slot_count  = csc::KMAX_SLOT; //  Max of Slot 
                         
    int numOfVis16Inst = getNumberOfVis16Instruments ( );
    CSCRM_ServicesResMapInterfaceImpl* pResMap = CSCRM_ServicesResMapInterfaceImpl::getInterface();
    pResMap->init(numOfVis16Inst, site_count, module_count, slot_count);

    bool bVIS16SetFlag            = false;

    csc::UINT32 brdNum            =0;
    for( configIter= slotConfigMapVec.begin(), brdNum =0;
         configIter != slotConfigMapVec.end();
         configIter++ ) {

        csc::InstrumentTypeID instrumentType_ID   = createInstrumentTypeID(configIter->get_m_instrumentType(), 0);
        csc::UINT32 res_module          = configIter->get_m_module();
        csc::UINT32 res_slot            = configIter->get_m_slot();

        if (csc::keInstrumentType_VIS16 == getInstrumentType(instrumentType_ID)) {
        
	    csc::UINT32 resource_ID = (instrumentType_ID & 0xFFFF) << 16;
	    csc::UINT32 temp32Buff  = (res_module & 0x0F ) << 12;
	    resource_ID = resource_ID | temp32Buff;

	    temp32Buff  = (res_slot & 0x0F ) << 8;
	    resource_ID = resource_ID | temp32Buff;
	    temp32Buff  = brdNum  & 0xFF;
	    resource_ID = resource_ID | brdNum;
	    
	    brdNum++;

            if( bVIS16SetFlag == false ){
		pResMap->getResMap()->addInstrumentType(getInstrumentType(instrumentType_ID), 32 + 1,0, VIS16CHANNEL_COUNT);
		bVIS16SetFlag = true;
            }
            //  add resource with ID=RESOURCE_ID, Type=INSTRUMENTTYPE_ID at (RES_MODILE, RES_SLOT) location
            pResMap->getResMap()->addResource(resource_ID, getInstrumentType(instrumentType_ID), res_module, res_slot);
            
        if( ((MODULE == -1) || (MODULE == static_cast<int> (res_module))) && ((SLOT == -1) || (SLOT == static_cast<int>(res_slot)))) 
		{
		//  create diagonal signal map
      
		// DPS only allow to use the first 16 channel count
		UINT32 uiChannel;
		UINT32 uiSignalID;

		for ( uiChannel = 0; uiChannel < 16; ++uiChannel)
		{
			uiSignalID = (instrumentType_ID << 16) | uiChannel;
			//pResMap->getResMap()->addSignal(uiSignalID, false, SITE, resource_ID, uiChannel);
			pResMap->getResMap()->addSignal(uiSignalID, SIGTYPE_INOUT, SITE, resource_ID, uiChannel); 
		}
      
		UINT32 uiSigPos = 16;
      
		for( uiChannel = 16;uiChannel < 24;++uiChannel)
		{
			uiSignalID = (instrumentType_ID << 16) | uiSigPos++;
			//pResMap->getResMap()->addSignal(uiSignalID, true, SITE, resource_ID, uiChannel);
			pResMap->getResMap()->addSignal(uiSignalID, SIGTYPE_INOUT, SITE, resource_ID, uiChannel); 
		}
      
        for( uiChannel = 0;uiChannel < 16;uiChannel+=2) 
		{
			uiSignalID = (instrumentType_ID << 16) | uiSigPos++;
			pResMap->getResMap()->addSignal(uiSignalID, SIGTYPE_INOUT, SITE, resource_ID, uiChannel); 
			pResMap->getResMap()->addSignal(uiSignalID, SIGTYPE_INOUT, SITE, resource_ID, uiChannel+1); 
			//pResMap->getResMap()->addSignal(uiSignalID, true, SITE, resource_ID, uiChannel);
			//pResMap->getResMap()->addSignal(uiSignalID, true, SITE, resource_ID, uiChannel+1);
		}
      
		//  add ALL signal group
			uiSignalID = (instrumentType_ID << 16) | uiSigPos;
			for ( uiChannel = 0; uiChannel < 16; ++uiChannel)
			{
				// pResMap->getResMap()->addSignal(uiSignalID, true, SITE, resource_ID, uiChannel);
				pResMap->getResMap()->addSignalGroup(uiSignalID, SITE, resource_ID, uiChannel); 
			}
       }
	}         
    }

    //  instantiate instrument manager
    CSCInstrumentManager* pIManager = CSCInstrumentManager::getIMInstance();
    //  set qualified sites
    pResMap->getResMapInterface()->setQualifiedSite(SITE, true);
    //  introduce Resource Map to Instrument Manager
    vector<UINT32> failModeVec;
    vector<UINT32> failSlotVec;
    vector<UINT32> failInstVec;
    pIManager->initResourceMap(pResMap, failModeVec, failSlotVec, failInstVec);
    //  generate signal/site map memory images
    pResMap->generateTables();
    pIManager->loadResource();
        
    // set qualified sites, only site 0 is qualified
    UINT32 siteBits[8] = {0, 0, 0, 0, 0, 0, 0, 0};  
    siteBits[0] = 0x1;

    pIManager->setQualifySite(site_count, siteBits);
}

int main(int argc, const char* argv[])
{
   int result = 0;
   UTEnvironment::init(argc, argv);

   //CSCRM_ServicesResMapInterfaceImpl* pResMap =CSCRM_ServicesResMapInterfaceImpl::getInterface();

    //  if file can't be opened raise an exception
   if (!UTEnvironment::env()->logfile()->is_open())
   {
      cerr << "File write error" << endl;
      UTEnvironment::cleanup();
      return 1;
   }

    CSCInstrumentManager *pIManager = 0;

   try{
     LOGFILE << "Guard Band Low = " << UTEnvironment::env()->gbl() * 100;
     LOGFILE << " Guard Band High = " << UTEnvironment::env()->gbh() * 100 << endl;
     pIManager = CSCInstrumentManager::getIMInstance();
     VIS16Test::loadDiagonalResMap();
     pIManager->initInstruments();
     pIManager->loadInit();
     pIManager->sot();
     UTController::runTest();
     pIManager->eot();

     pIManager->initCleanup();

   }
   catch (CSCErrorException &e ){
            result = 3;
            MSG->output(csc::Error_T, e.getMessage().c_str());
            MSG->output(csc::Message_T, "UT_VIS16 Fail\n");
            if(pIManager) {
               pIManager->eot();
               pIManager->initCleanup();
            }
   }
   catch (std::domain_error &ex) {
         //    output error description
         std::cerr << ex.what() << endl;
         std::cerr << "UT_VIS16 Fail\n";
         result = 2;
	 if(pIManager) pIManager->initCleanup();
   }


   UTEnvironment::cleanup();
   return result;
}


bool VIS16Test::saveAsAWAV(vector<double> data, const string& filename,
                             const std::string& name, double sampleOffset,
                             const std::string& xUnit, const std::string& yUnit)
{
   string n(name);
   struct tm t;
   time_t timeVal = time(0);
   localtime_r(&timeVal, &t);

   if(name.size() == 0)
   {
      n = filename;
   }
   ofstream out;
   out.open(filename.c_str());
   if(out.good())
   {
      out << "version awav   0 2 0;" << endl;
      out << setfill('0');
      out << "date " << setw(2) << t.tm_mon+1 << " " << t.tm_mday << " " << setw(4)
          << t.tm_year+1900 << ";" << endl;
      out << "time " << setw(2) << t.tm_hour << " " << t.tm_min << " " << t.tm_sec << ";" << endl;
      out << setw(0);
      out << "name = \"" << n << "\";" << endl;
      out << "type = rrect;" << endl;
      out << "size = " << data.size() << ";" << endl;
      out << "sample_interval = " << sampleOffset << ";" << endl;
      out << "x_units = \"" << xUnit << "\";" << endl;
      out << "y_units = \"" << yUnit << "\";" << endl;
      out << "pattern;" << endl;
      out << showpoint;
      for(unsigned int i = 0;i < data.size();++i)
      {
         out << data[i] << ";" << endl;
      }
      out << "pattern_end;" << endl;
   }
   return out.good();
}
 
 
void VIS16Test::printCalValues()
{
   csc::UINT32 calValues[16];
   double readValue;
   cout << "Name                       0       1       2       3";
   cout << "       4       5       6       7       8       9";
   cout << "      10      11      12      13      14      15" << endl;
   cout << "----------------------------------------------------";
   cout << "------------------------------------------------";
   cout << "------------------------------------------------" << endl;
   getCalRegs(ForceOffset[CalRange2V], calValues);
   printCalValue("ForceOffset 2V", calValues);
   getCalRegs(ForceOffset[CalRange6V], calValues);
   printCalValue("ForceOffset 6V", calValues);
   getCalRegs(ForceOffset[CalRange20V], calValues);
   printCalValue("ForceOffset 20V", calValues);
   getCalRegs(ForceOffset[CalRange60V], calValues);
   printCalValue("ForceOffset 60V", calValues);

   getCalRegs(ForceGain[CalRange2V], calValues);
   printCalValue("ForceGain 2V", calValues);
   getCalRegs(ForceGain[CalRange6V], calValues);
   printCalValue("ForceGain 6V", calValues);
   getCalRegs(ForceGain[CalRange20V], calValues);
   printCalValue("ForceGain 20V", calValues);
   getCalRegs(ForceGain[CalRange60V], calValues);
   printCalValue("ForceGain 60V", calValues);


   getCalRegs(ClampPOffset[CalRange300nA], calValues);
   printCalValue("ClampPOffset 300nA", calValues);
   getCalRegs(ClampPOffset[CalRange3uA], calValues);
   printCalValue("ClampPOffset 3uA", calValues);
   getCalRegs(ClampPOffset[CalRange300uA], calValues);
   printCalValue("ClampPOffset 300uA", calValues);
   getCalRegs(ClampPOffset[CalRange3mA], calValues);
   printCalValue("ClampPOffset 3mA", calValues);
   getCalRegs(ClampPOffset[CalRange30mA], calValues);
   printCalValue("ClampPOffset 30mA", calValues);
   getCalRegs(ClampPOffset[CalRange300mA], calValues);
   printCalValue("ClampPOffset 300mA", calValues);

   getCalRegs(ClampPGain[CalRange300nA], calValues);
   printCalValue("ClampPGain 300nA", calValues);
   getCalRegs(ClampPGain[CalRange3uA], calValues);
   printCalValue("ClampPGain 3uA", calValues);
   getCalRegs(ClampPGain[CalRange300uA], calValues);
   printCalValue("ClampPGain 300uA", calValues);
   getCalRegs(ClampPGain[CalRange3mA], calValues);
   printCalValue("ClampPGain 3mA", calValues);
   getCalRegs(ClampPGain[CalRange30mA], calValues);
   printCalValue("ClampPGain 30mA", calValues);
   getCalRegs(ClampPGain[CalRange300mA], calValues);
   printCalValue("ClampPGain 300mA", calValues);

   getCalRegs(ClampNOffset[CalRange300nA], calValues);
   printCalValue("ClampNOffset 300nA", calValues);
   getCalRegs(ClampNOffset[CalRange3uA], calValues);
   printCalValue("ClampNOffset 3uA", calValues);
   getCalRegs(ClampNOffset[CalRange300uA], calValues);
   printCalValue("ClampNOffset 300uA", calValues);
   getCalRegs(ClampNOffset[CalRange3mA], calValues);
   printCalValue("ClampNOffset 3mA", calValues);
   getCalRegs(ClampNOffset[CalRange30mA], calValues);
   printCalValue("ClampNOffset 30mA", calValues);
   getCalRegs(ClampNOffset[CalRange300mA], calValues);
   printCalValue("ClampNOffset 300mA", calValues);

   getCalRegs(ClampNGain[CalRange300nA], calValues);
   printCalValue("ClampNGain 300nA", calValues);
   getCalRegs(ClampNGain[CalRange3uA], calValues);
   printCalValue("ClampNGain 3uA", calValues);
   getCalRegs(ClampNGain[CalRange300uA], calValues);
   printCalValue("ClampNGain 300uA", calValues);
   getCalRegs(ClampNGain[CalRange3mA], calValues);
   printCalValue("ClampNGain 3mA", calValues);
   getCalRegs(ClampNGain[CalRange30mA], calValues);
   printCalValue("ClampNGain 30mA", calValues);
   getCalRegs(ClampNGain[CalRange300mA], calValues);
   printCalValue("ClampNGain 300mA", calValues);


   getCalRegs(UMeasOffset[CalRange2V], calValues);
   printCalValue("UMeasOffset 2V", calValues);
   getCalRegs(UMeasOffset[CalRange6V], calValues);
   printCalValue("UMeasOffset 6V", calValues);
   getCalRegs(UMeasOffset[CalRange20V], calValues);
   printCalValue("UMeasOffset 20V", calValues);
   getCalRegs(UMeasOffset[CalRange60V], calValues);
   printCalValue("UMeasOffset 60V", calValues);

   getCalRegs(UMeasGain[CalRange2V], calValues);
   printCalValue("UMeasGain 2V", calValues);
   getCalRegs(UMeasGain[CalRange6V], calValues);
   printCalValue("UMeasGain 6V", calValues);
   getCalRegs(UMeasGain[CalRange20V], calValues);
   printCalValue("UMeasGain 20V", calValues);
   getCalRegs(UMeasGain[CalRange60V], calValues);
   printCalValue("UMeasGain 60V", calValues);

   getCalRegs(IMeasOffset[CalRange300nA], calValues);
   printCalValue("IMeasOffset 300nA", calValues);
   getCalRegs(IMeasOffset[CalRange3uA], calValues);
   printCalValue("IMeasOffset 3uA", calValues);
   getCalRegs(IMeasOffset[CalRange300uA], calValues);
   printCalValue("IMeasOffset 300uA", calValues);
   getCalRegs(IMeasOffset[CalRange3mA], calValues);
   printCalValue("IMeasOffset 3mA", calValues);
   getCalRegs(IMeasOffset[CalRange30mA], calValues);
   printCalValue("IMeasOffset 30mA", calValues);
   getCalRegs(IMeasOffset[CalRange300mA], calValues);
   printCalValue("IMeasOffset 300mA", calValues);

   getCalRegs(IMeasGain[CalRange300nA], calValues);
   printCalValue("IMeasGain 300nA", calValues);
   getCalRegs(IMeasGain[CalRange3uA], calValues);
   printCalValue("IMeasGain 3uA", calValues);
   getCalRegs(IMeasGain[CalRange300uA], calValues);
   printCalValue("IMeasGain 300uA", calValues);
   getCalRegs(IMeasGain[CalRange3mA], calValues);
   printCalValue("IMeasGain 3mA", calValues);
   getCalRegs(IMeasGain[CalRange30mA], calValues);
   printCalValue("IMeasGain 30mA", calValues);
   getCalRegs(IMeasGain[CalRange300mA], calValues);
   printCalValue("IMeasGain 300mA", calValues);


   getCalRegs(CompV1Offset[CalRange2V], calValues);
   printCalValue("CompV1Offset 2V", calValues);
   getCalRegs(CompV1Offset[CalRange6V], calValues);
   printCalValue("CompV1Offset 6V", calValues);
   getCalRegs(CompV1Offset[CalRange20V], calValues);
   printCalValue("CompV1Offset 20V", calValues);
   getCalRegs(CompV1Offset[CalRange60V], calValues);
   printCalValue("CompV1Offset 60V", calValues);

   getCalRegs(CompV1Gain[CalRange2V], calValues);
   printCalValue("CompV1Gain 2V", calValues);
   getCalRegs(CompV1Gain[CalRange6V], calValues);
   printCalValue("CompV1Gain 6V", calValues);
   getCalRegs(CompV1Gain[CalRange20V], calValues);
   printCalValue("CompV1Gain 20V", calValues);
   getCalRegs(CompV1Gain[CalRange60V], calValues);
   printCalValue("CompV1Gain 60V", calValues);


   getCalRegs(CompV2Offset[CalRange2V], calValues);
   printCalValue("CompV2Offset 2V", calValues);
   getCalRegs(CompV2Offset[CalRange6V], calValues);
   printCalValue("CompV2Offset 6V", calValues);
   getCalRegs(CompV2Offset[CalRange20V], calValues);
   printCalValue("CompV2Offset 20V", calValues);
   getCalRegs(CompV2Offset[CalRange60V], calValues);
   printCalValue("CompV2Offset 60V", calValues);

   getCalRegs(CompV2Gain[CalRange2V], calValues);
   printCalValue("CompV2Gain 2V", calValues);
   getCalRegs(CompV2Gain[CalRange6V], calValues);
   printCalValue("CompV2Gain 6V", calValues);
   getCalRegs(CompV2Gain[CalRange20V], calValues);
   printCalValue("CompV2Gain 20V", calValues);
   getCalRegs(CompV2Gain[CalRange60V], calValues);
   printCalValue("CompV2Gain 60V", calValues);


   getCalRegs(CompI1Offset[CalRange300nA], calValues);
   printCalValue("CompI1Offset 300nA", calValues);
   getCalRegs(CompI1Offset[CalRange3uA], calValues);
   printCalValue("CompI1Offset 3uA", calValues);
   getCalRegs(CompI1Offset[CalRange300uA], calValues);
   printCalValue("CompI1Offset 300uA", calValues);
   getCalRegs(CompI1Offset[CalRange3mA], calValues);
   printCalValue("CompI1Offset 3mA", calValues);
   getCalRegs(CompI1Offset[CalRange30mA], calValues);
   printCalValue("CompI1Offset 30mA", calValues);
   getCalRegs(CompI1Offset[CalRange300mA], calValues);
   printCalValue("CompI1Offset 300mA", calValues);

   getCalRegs(CompI1Gain[CalRange300nA], calValues);
   printCalValue("CompI1Gain 300nA", calValues);
   getCalRegs(CompI1Gain[CalRange3uA], calValues);
   printCalValue("CompI1Gain 3uA", calValues);
   getCalRegs(CompI1Gain[CalRange300uA], calValues);
   printCalValue("CompI1Gain 300uA", calValues);
   getCalRegs(CompI1Gain[CalRange30mA], calValues);
   printCalValue("CompI1Gain 30mA", calValues);
   getCalRegs(CompI1Gain[CalRange30mA], calValues);
   printCalValue("CompI1Gain 30mA", calValues);
   getCalRegs(CompI1Gain[CalRange300mA], calValues);
   printCalValue("CompI1Gain 300mA", calValues);


   getCalRegs(CompI2Offset[CalRange300nA], calValues);
   printCalValue("CompI2Offset 300nA", calValues);
   getCalRegs(CompI2Offset[CalRange3uA], calValues);
   printCalValue("CompI2Offset 3uA", calValues);
   getCalRegs(CompI2Offset[CalRange300uA], calValues);
   printCalValue("CompI2Offset 300uA", calValues);
   getCalRegs(CompI2Offset[CalRange3mA], calValues);
   printCalValue("CompI2Offset 3mA", calValues);
   getCalRegs(CompI2Offset[CalRange30mA], calValues);
   printCalValue("CompI2Offset 30mA", calValues);
   getCalRegs(CompI2Offset[CalRange300mA], calValues);
   printCalValue("CompI2Offset 300mA", calValues);

   getCalRegs(CompI2Gain[CalRange300nA], calValues);
   printCalValue("CompI2Gain 300nA", calValues);
   getCalRegs(CompI2Gain[CalRange3uA], calValues);
   printCalValue("CompI2Gain 3uA", calValues);
   getCalRegs(CompI2Gain[CalRange300uA], calValues);
   printCalValue("CompI2Gain 300uA", calValues);
   getCalRegs(CompI2Gain[CalRange3mA], calValues);
   printCalValue("CompI2Gain 3mA", calValues);
   getCalRegs(CompI2Gain[CalRange30mA], calValues);
   printCalValue("CompI2Gain 30mA", calValues);
   getCalRegs(CompI2Gain[CalRange300mA], calValues);
   printCalValue("CompI2Gain 300mA", calValues);


   getCalRegs(VDiffOffset[CalRangeDiff10V], calValues);
   printCalValue("VDiffOffset 10V", calValues);
   getCalRegs(VDiffOffset[CalRangeDiff2V], calValues);
   printCalValue("VDiffOffset 2V", calValues);
   getCalRegs(VDiffOffset[CalRangeDiff200mV], calValues);
   printCalValue("VDiffOffset 200mV", calValues);
   getCalRegs(VDiffOffset[CalRangeDiff20mV], calValues);
   printCalValue("VDiffOffset 20mV", calValues);

   getCalRegs(VDiffGain[CalRangeDiff10V], calValues);
   printCalValue("VDiffGain 10V", calValues);
   getCalRegs(VDiffGain[CalRangeDiff2V], calValues);
   printCalValue("VDiffGain 2V", calValues);
   getCalRegs(VDiffGain[CalRangeDiff200mV], calValues);
   printCalValue("VDiffGain 200mV", calValues);
   getCalRegs(VDiffGain[CalRangeDiff20mV], calValues);
   printCalValue("VDiffGain 20mV", calValues);
   
      // common mode register voltage und current  
   getCalRegs(VoltageCMRR, calValues);
   printCalValue("CMMR Voltage", calValues);
   getCalRegs(CurrentCMRR, calValues);
   printCalValue("CMMR Current", calValues);
   
   // print load resistors
   
      inst()->getResistorCalValue(module(), slot(),CalR1, readValue);
      cout << "Loadresitor   10R: " <<  readValue << endl;
      inst()->getResistorCalValue(module(), slot(),CalR2, readValue);
      cout << "Loadresitor   100R: " <<  readValue << endl;
      inst()->getResistorCalValue(module(), slot(),CalR3, readValue);
      cout << "Loadresitor   1K: " <<  readValue << endl;
      inst()->getResistorCalValue(module(), slot(),CalR4, readValue);
      cout << "Loadresitor   10K: " <<  readValue << endl;
      inst()->getResistorCalValue(module(), slot(),CalR6, readValue);
      cout << "Loadresitor   1M: " <<  readValue << endl;
      inst()->getResistorCalValue(module(), slot(),CalR7, readValue);
      cout << "Loadresitor   10M: " <<  readValue << endl;
   

}


void VIS16Test::printCalValue(const std::string& name, CalValues& values)
{
  cout << left << setw(20) << name << right << dec;
  for(int i=0;i < 16;++i) {
     cout << setw(8) << values[i];
  }
  cout << endl;
}


void VIS16Test::getCalRegs(csc::UINT32 reg, CalValues& values)
{
   for(int i = 0;i < 16;++i) {
      inst()->readCalReg(module(), slot(), i, reg, values[i]);
   }
}



////////////////////////////////////////////////////////////////////////////////
//  display routines - f.sch
////////////////////////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////////////////////////

//VIS16Test
// convert normed inputValue (in V,A,Ohm) to value with unit

double  VIS16Test::normToUnit (  const std::string& unitStr,
                                     double inValue)
{
 double out = inValue;
 char*  pch;
 bool	found=false;
 int 	i = 0;
 struct  unit_t   { 	char*	unitChar;	double	factor; 	};
 const	unit_t   unitFac[]  = { { "m", 1e3 },
				{ "u", 1e6 },
				{ "n", 1e9 },
				{ "p", 1e12 },
				{ "k", 1e-3 },
				{ "M", 1e-6 },
				{ "G", 1e-9 }
				};
  
  
 while ((found==false) && (i<7))
  {
 //     	pch=strchr(unitStr.c_str(),unitFac[i].unitChar);
      	pch=strchr(unitStr.c_str(),unitFac[i].unitChar[0]);
   	if (pch!=NULL) {
  	  found=true;
	  out = unitFac[i].factor * out;
	}
	else i++;
 };
  return out;
}


void  VIS16Test::logMessage (std::stringstream& sout)
{
//	cout << "." ;

    if (BREAK > 0)
    	cout << sout.str();
    LOGFILE  << sout.str();
}

void  VIS16Test::dispTestHeader(int channel, int testNr, const std::string& str)
{
    std::stringstream sout;

    sout << endl;
    sout << "     =========================================================================================" << endl;
    sout << "     Testnr " << setw(4) << testNr << ":  " << str << endl;
    sout << "     ";

    switch(channel) {
      case 32:
		sout << "Channel 0..15 parallel   "<< endl;
	        break;
      case -1:
      		sout << endl;
         	break;
      case 24:
		sout << "Channel 0&1   "  << endl;
         	break;
      case 25:
		sout << "Channel 2&3   "  << endl;
         	break;
      case 26:
		sout << "Channel 4&5   "  << endl;
           	break;
      case 27:
		sout << "Channel 6&7   "  << endl;
         	break;
      case 28:
		sout << "Channel 8&9   "  << endl;
         	break;
      case 29:
		sout << "Channel 10&11   "  << endl;
          	break;
      case 30:
		sout << "Channel 12&13   "  << endl;
         	break;
      case 31:
		sout << "Channel 14&15   "  << endl;
         	break;
      default:
      	sout << "Channel " << channel << "  "   << endl;
   }

    sout << "     =========================================================================================" << endl;

    VIS16Test::logMessage ( sout );
}



void  VIS16Test::printDCMeasureHdr()
{
    std::stringstream strStrm;


    // if UNIT_TEST_MODE {
    // else    // diag mode
    //   {
    //   }
   

	//          "         10        20        30        40        50        60        70        80        90        100       110       120
	//          "123456789-123456789-123456789-123456789-123456789-123456789-123456789-123456789-123456789-123456789-123456789-123456789-
	//          "0:0 123456789-12345 CHxxx |123456789-123456789-123456789-|1234567890|1234567890|123456789-12| 1234|1234567 
//    	strStrm << endl;
//	strStrm <<  "M:S Test Step       ChNum  Result Name                  | Value      | lo.Limit | up.Limit | Unit| Result " << endl;
//	strStrm <<  "=== =============== ===== ============================== ============ ========== ========== ===== ======= " << endl;

// only in unittest mode
    	strStrm << endl;
	strStrm <<  "Result//M:S Test Step       ChNum  Result Name                  | Value      | lo.Limit | up.Limit | Unit " << endl;
	strStrm <<  "======//=== =============== ===== ============================== ============ ========== ========== ===== " << endl;

   	logMessage ( strStrm );
}



////////////////////////////////////////////////////////////////////////////////
//
// Description: This will display the result for measurements, calculate the limits and make pass/fail decision
//		calculate symetric limits regarding fsr or measvalue+offset
//
// Arguments:
//    INPUT:
//		int channel,		-- channelnr show CHxxx; write blanks if chnr < 0
//		std::string testName,	-- name of teststep
//              int    &testNameflag	-- flat to show testName  ==0 -> show teststep header and set to 1
//		std::string resultName,
//		std::string unit,	-- unit of displayed result
//		int	digits		-- nur of dipsplayed digits
//		double expectValue,	-- expected value for limit calculation
//		double actualValue,	-- real measured value
//		double highGB,		-- 100% is normal; higher values extend the specification
//		double lowGB,		-- 100% is normal; hihter values extend the specification
//		double offsetError,	-- offset error limit for calucation (if useFSRError=0)
//		double rngError,	-- range error limit in % if not fsr calculation (if useFSRError=0)
//		int useFsrError,	-- 0=measvalue relative limits;  1=fsr relative limits
//		double fsrError,	-- fsr in %
//		double fsRange		-- fsr
//		int    &hdrflag,	-- flag to keep track if header has already ==0 -> show teststep header and set to 1
//		int calVal)		-- not used yet
//    OUTPUT:
//
// Return Value:  SUCCESS or FAIL status
//		if unity test:  0=pass   else fail
//
////////////////////////////////////////////////////////////////////////////////

int VIS16Test::displayDcData( 		int channel,
							const std::string& testName,
                                        		int    &testNameflag,
							const std::string& resultName,
                                       			const std::string& unit,
							int	digits,
                                        		double expectValue,
                                        		double actualValue,
                                        		double highGB,
                                        		double lowGB,
                                        		double offsetAdj,
                                        		double rngError,
							int useFsrError,
							double fsrError,
							double fsRange,
                                        		int    &hdrflag,
                                        		int calVal)

{

//   int cResult = keDiagErrorCode_Success;
   int	cresultFail   = 0;
   double difference  = 0;
   double   vHiLimit  = 0;
   double   vLoLimit  = 0;
   double noCalError  = 1; //1=no additional error
   stringstream sout;

   fsRange = fabs(fsRange);


//   if(!calVal){//no cal values
//      noCalError = NO_CALIBRATION_ERROR_MULTIPLIER; //more error room WITHOUT cal values
//   }
   //use noCalError multiplier x offset error??

   if (useFsrError==1)		// limit calculation over FSR error
   	{
   //                          ======== hardware % gain error  *  ==== guardband adjust ==========
   vHiLimit = ((expectValue) +  (fabs(fsRange*fsrError/100)		* (highGB/100.0)));
   vLoLimit = ((expectValue) -  (fabs(fsRange*fsrError/100)		* (highGB/100.0)));
	}
   	else			// limit calculation over measError and offset  !!! tbd not coded
	{
	   //                          ======== hardware % gain error + offset adjust ===========    =========== guardband adjust ==========
   vHiLimit = ((expectValue) + ((fabs (expectValue * rngError/100) + fabs(noCalError * offsetAdj)) * (highGB/100.0)));
   vLoLimit = ((expectValue) - ((fabs (expectValue * rngError/100) + fabs(noCalError * offsetAdj)) * (lowGB /100.0)));
	}


   difference = actualValue - expectValue;
   //need to determinr pass/fail........failing bit etc
   if ( actualValue > vHiLimit ||  actualValue < vLoLimit ){
      cresultFail = 1;
      setFail();
   }

   if( 1 ){
      if(hdrflag == 0){
         //print header only once
         VIS16Test::printDCMeasureHdr();
         hdrflag = 1;//set the flag so header is not printed again
      }

// only in unittest mode
	{
      if (cresultFail==0) {
         sout<<" PASS //";
      }
      else {
         sout<<"*FAIL*//";
      }
      }

      sout<<module()<<":"<<slot()<<" ";

      sout.setf(ios::fixed);
      sout.unsetf(ios::right);	//default to right justified
      sout.setf(ios::left);	//set to left justified
      if (testNameflag==0) {
	sout<<setw(15)<<setfill(' ' )<<testName;
      	testNameflag=1;		//show only once
	}
	else sout<<setw(15)<<setfill(' ' ) << " ";
      if (channel<0) sout<<setw(6)<<setfill(' ') << " ";
      	else sout<<" CH"<<setw(3)<<setfill(' ' )<<channel;

      sout<<"|"<<setw(30)<<setfill(' ' )<<resultName;
      sout.unsetf(ios::left);//reset left justified

      sout.setf(ios::right);//default to right justified
      sout<<"|"<< setw(12)<<setprecision(digits)<<actualValue;
      sout<<"|"<< setw(10)<<setprecision(digits)<<vLoLimit;
      sout<<"|"<< setw(10)<<setprecision(digits)<<vHiLimit;
      sout.unsetf(ios::right);//default to right justified
//      sout.unsetf(ios::fixed);
      
      sout.setf(ios::left);//set to left justified
      sout<<"| "<< setw(4)<<unit;
      sout.unsetf(ios::left);//reset left justified

// only in diagmode
//      if (cresultFail==0) {
//         sout<<"|  PASS ";
//      }
//      else {
//         sout<<"| *FAIL* ";
//      }
     	sout<<endl;

      VIS16Test::logMessage ( sout );
   }
  return cresultFail;
}




////////////////////////////////////////////////////////////////////////////////
//
// Description: This will display the result for measurements,
// 		same output format as displazDcDate, only with absolute limits as parameter
//		unsymetric limits are possible
//
// Arguments:
//    INPUT:
//		int channel,		-- channelnr show CHxxx; write blanks if chnr < 0
//		std::string testName,	-- name of teststep
//              int    &testNameflag	-- flat to show testName  ==0 -> show teststep header and set to 1
//		std::string resultName,
//		std::string unit,	-- unit of displayed result
//		int	digits		-- nur of dipsplayed digits
//		double expectValue,	-- expected value for limit calculation
//		double actualValue,	-- real measured value
//		double highGB,		-- 100% is normal; higher values extend the specification
//		double lowGB,		-- 100% is normal; hihter values extend the specification
//		double offsetError,	-- offset error limit for calucation (if useFSRError=0)
//		double rngError,	-- range error limit in % if not fsr calculation (if useFSRError=0)
//		int useFsrError,	-- 0=measvalue relative limits;  1=fsr relative limits
//		double fsrError,	-- fsr in %
//		double fsRange		-- fsr
//		int    &hdrflag,	-- flag to keep track if header has already ==0 -> show teststep header and set to 1
//		int calVal)		-- not used yet
//    OUTPUT:
//
// Return Value:  SUCCESS or FAIL status
//		if unity test:  0=pass   else fail
//
////////////////////////////////////////////////////////////////////////////////

int VIS16Test::displayDcDataAbslimit( 	int channel,
					const std::string& testName,
					int   &testNameflag,
					const std::string& resultName,
					const std::string& unit,
					int	digits,
					double actualValue,
					double vLoLimit,
					double vHiLimit,
					int    &hdrflag,
					int calVal)

{

//   int cResult = keDiagErrorCode_Success;
   int	cresultFail   = 0;
   stringstream sout;

//   if(!calVal){//no cal values
//      noCalError = NO_CALIBRATION_ERROR_MULTIPLIER; //more error room WITHOUT cal values
//   }
   //use noCalError multiplier x offset error??

    if ( actualValue > vHiLimit ||  actualValue < vLoLimit ){
      cresultFail = 1;
      setFail();
   }

   if( 1 ){
      if(hdrflag == 0){
         //print header only once
         VIS16Test::printDCMeasureHdr();
         hdrflag = 1;//set the flag so header is not printed again
      }

// only in unittest mode
	{
      if (cresultFail==0) {
         sout<<" PASS //";
      }
      else {
         sout<<"*FAIL*//";
      }
      }

      sout<<module()<<":"<<slot()<<" ";

      sout.setf(ios::fixed);
      sout.unsetf(ios::right);	//default to right justified
      sout.setf(ios::left);	//set to left justified
      if (testNameflag==0) {
	sout<<setw(15)<<setfill(' ' )<<testName;
      	testNameflag=1;		//show only once
	}
	else sout<<setw(15)<<setfill(' ' ) << " ";
      if (channel<0) sout<<setw(6)<<setfill(' ') << " ";
      	else sout<<" CH"<<setw(3)<<setfill(' ' )<<channel;

      sout<<"|"<<setw(30)<<setfill(' ' )<<resultName;
      sout.unsetf(ios::left);//reset left justified

      sout.setf(ios::right);//default to right justified
      sout<<"|"<< setw(12)<<setprecision(digits)<<actualValue;
      sout<<"|"<< setw(10)<<setprecision(digits)<<vLoLimit;
      sout<<"|"<< setw(10)<<setprecision(digits)<<vHiLimit;
      sout.unsetf(ios::right);//default to right justified
//      sout.unsetf(ios::fixed);
      
      sout.setf(ios::left);//set to left justified
      sout<<"| "<< setw(4)<<unit;
      sout.unsetf(ios::left);//reset left justified

// only in diagmode
//      if (cresultFail==0) {
//         sout<<"|  PASS ";
//      }
//      else {
//         sout<<"| *FAIL* ";
//      }
     	sout<<endl;

      VIS16Test::logMessage ( sout );
   }
  return cresultFail;
}



////////////////////////////////////////////////////////////////////////////////
//
// Description: This will display the result for measurements, limits come from paramenter  and make pass/fail decision
//
// Arguments:
//    INPUT:
//		int channel,		-- channelnr show CHxxx; write blanks if chnr < 0
//		std::string testName,	-- name of teststep
//              int    &testNameflag	-- show testname only if 0; set flat to 1
//		std::string resultName,
//		std::string unit,	-- unit of displayed result
//		int	digits		-- nur of dipsplayed;-1=hex; 
//		UINT32 actualValue,	-- real measured value
//		UINT32 vLoLimit,		-- limit vor compare
//		UINT32 vHiLimit,		-- limit vor compare
//		int    &hdrflag,		- flag to keep track if header has already
//		int calVal)		-- not used yet
//    OUTPUT:
//
// Return Value:  SUCCESS or FAIL status
//
////////////////////////////////////////////////////////////////////////////////

int VIS16Test::displayRegData( 		int channel,
							const std::string& testName,
                                        		int    &testNameflag,
							const std::string& resultName,
                                       			const std::string& unit,
							int	digits,
                                        		csc::UINT32 actualValue,
							csc::UINT32 vLoLimit,
							csc::UINT32 vHiLimit,
                                        		int    &hdrflag,
                                        		int calVal)

{

//   int cResult = keDiagErrorCode_Success;
   int	cresultFail 	= 0;
   bool  showHex = false;
   stringstream sout;

  if (digits < 0) {
	showHex=true;
	digits = abs(digits);
   }

   //need to determinr pass/fail........failing bit etc
   if ( actualValue > vHiLimit ||  actualValue < vLoLimit ){
      cresultFail = 1;
      setFail();
   }

   if( 1 ){ 
      if(hdrflag == 0){
         //print header only once 
         VIS16Test::printDCMeasureHdr();
         hdrflag = 1;//set the flag so header is not printed again
      }

// only in unittest mode
	{	
      if (cresultFail==0) {
         sout<<" PASS //";
      }
      else {
         sout<<"*FAIL*//";
      }
      }

      sout<<module()<<":"<<slot()<<" ";
	
      sout.setf(ios::fixed);
      sout.unsetf(ios::right);//default to right justified
      sout.setf(ios::left);//set to left justified
      if (testNameflag==0) {
	sout<<setw(15)<<setfill(' ' )<<testName;
//	sout.write(testName,15);
      	testNameflag=1;		//show only once
	}
	else sout<<setw(15)<<setfill(' ' ) << " ";
      if (channel<0) sout<<setw(6)<<setfill(' ') << " ";
      	else sout<<" CH"<<setw(3)<<setfill(' ')<<channel;

      sout<<"|"<<setw(30)<<setfill(' ' )<<resultName;
      sout.unsetf(ios::left);//reset left justified
      
      sout.setf(ios::right);//default to right justified

      if (showHex==true) {	// show hex
	    sout <<hex; 
      	    sout<<"|"<<setw(12-digits)<<setfill(' ')<<"0x";
	    	sout<<setw(digits)<<setfill('0')<<actualValue;
      	    sout<<"|"<<setw(10-digits)<<setfill(' ')<<"0x";
	    	sout<<setw(digits)<<setfill('0')<<vLoLimit;
      	    sout<<"|"<<setw(10-digits)<<setfill(' ')<<"0x";
	    	sout<<setw(digits)<<setfill('0')<<vHiLimit;
	    sout<<dec<<setfill(' ');
	}
	else {				// show normal presition
	    sout<<"|"<< setw(12)<<setprecision(digits)<<actualValue;
	    sout<<"|"<< setw(10)<<setprecision(digits)<<vLoLimit;
	    sout<<"|"<< setw(10)<<setprecision(digits)<<vHiLimit;
	}

      sout.unsetf(ios::right);//default to right justified
//      sout.unsetf(ios::fixed);
      
      sout.setf(ios::left);//set to left justified
      sout<<"| "<< setw(4)<<unit;
      sout.unsetf(ios::left);//reset left justified

// only in diagmode
//      if (cresultFail==0) {
//         sout<<"|  PASS ";
//      }
//      else {
//         sout<<"| *FAIL* ";
//      }
	sout<<endl;

      VIS16Test::logMessage ( sout );
   }
  return cresultFail;
}





#if 0

////////////////////////////////////////////////////////////////////////////////
//
// VIS16Test::compareRegData( )
//
// Description: This Function will compare actual data with expect data for
//             register with expectData
//             The exect, actual data will be displayed to output(if enabled).
//             A pass or fail will be determined & dislayed for set of data.
//
//
//
// Arguments:
//    INPUT:   CSCRegInfo   reg  - register offset value
//		module, slot, 
//             string regName - register offset name, slot number, module number
//             int write_data - data value written
//             int expect_data   - data value expected (masking included)
//             int actual_data   - actual data read
//             CSCDiagControl* Control - datalog control...etc
//             int &hdrflag   - flag to keep track if header has already
//                         been displayed
//
//
//    OUTPUT:
//
//
// Return Value:  SUCCESS or FAIL status
//
// Comments: This func will be replaced by the diag controller.
//
////////////////////////////////////////////////////////////////////////////////

//##ModelId=405B4634018C
int VIS16Test::compareRegData( 
				int: slot,
				int: channel,
				std::string testName,
                                int    &testNameflag,
				string resultName,
                                csc::UINT32 write_data,
                                csc::UINT32 expect_data,
                                csc::UINT32 actual_data,
                                int &hdrflag
                                )

{
   stringstream  sout;
   int	cresultFail 	= 0;

   //need to get datalog control from outside func
 //  int cResult = keDiagErrorCode_Success;

   //need to determine pass/fail........failing bit etc

   if( actual_data != expect_data ){
      cresultFail = 1;
      setFail();

   }

   //if( cResult || diagGetValue("DC_DIAGS/ALLDATA") != "" ){  //}
   {
      if( hdrflag == 0 ){
          VIS16Test::printRegDataHdr(DCInterface);
         hdrflag = 1;
      }

      //check DISPLAY_LEVEL----ALL > FAILS > NONE ...
      //be aware unwanted flags may be set!!!!!!!!
      sout.unsetf(ios::showbase);//reset flag
      sout.setf(ios::left);//set to left justified
      sout<<"  "<<setw(33)<<setiosflags(ios::left)<<setfill(' ' )<<regName;
      sout<<"  0x"<< setw(8)<<resetiosflags(ios::left)<<setfill('0')<<hex<<reg.m_adr;
      sout<<"  0x"<< setw(8)<<setfill('0')<<hex<<write_data;
      sout<<"  0x"<< setw(8)<<setfill('0')<<hex<<reg.m_mask;
      sout<<"  0x"<< setw(8)<<setfill('0')<<hex<<expect_data;
      sout<<"  0x"<< setw(8)<<setfill('0')<<hex<<actual_data;
      resetiosflags(ios::left);
  

      if (cResult == keDiagErrorCode_Fail)  {
         sout<<" *FAIL* "<<endl;
         DCInterface->LogMessage(sout, keDCLOG_FAIL);
      }
      else  {
         sout<<"  PASS "<<endl;
         DCInterface->LogMessage(sout, keDCLOG_PASS);
      }
   }  
   return cResult;
}

#endif


//frasch
// binary search of real comparator switch level
// if vDelta is 0; set to about -+ 100mV comparator swing as start points
bool VIS16Test::checkVCompBinarySearch(csc::SignalID sigID, 		// binary search of switching point
				long VNr, 			// number of Comp 1=V1,   2=V2
				double forceRange, 		// force and meas range  2V,6V, 20V, 60V
				double forceValue, 		// forced voltage = expected comparator switch voltage
				long nReadings,			// number of reading per voltage
				long nrOfIntegrations,		// number of komplete circle integrations - not supported until now
				long hystereOn,			// measue hystere 0=off,  1=from low to high,  2=from high to low
				long &readCompSwiched,		// read status whether comparator switched, 1= swiched ok
				double &voltageAtEnd,
				const std::string& message 		// meassage for breakpoint
				)
     
       	
{
     UINT32  readData = 0;
     long 	sumReadDataV1,  sumReadDataV2, sumReadDataI1,  sumReadDataI2, vSteps;
     double   compV1, compV2, compI1, compI2, compOutput, vDelta;
     double	waitTime;
     bool	found = false;
     double  stopDelta, vComp, vCompHystLow, vCompHystHigh, vCompHyst;
    double breakLimit = 0.5;
    double	vRange = 0.0;
    double	voltage = 0.0;
     									//  check arround 50mV below and higher of the expected voltage; 
     vDelta = forceRange / 10;   		
     vComp = forceValue - (vDelta/4);	// startvoltage at comparator
     vCompHystLow = vComp;		// to ensure comparator is high before
     vCompHystHigh = forceValue + (vDelta/4);   // to ensure comparator is low before

     stopDelta = forceRange / 65535;
     waitTime = 0.5e-3;
     readCompSwiched = -1;
     vSteps = 0;	
     
     					// force meas current of voltage
     if (VNr<=2)    inst()->setVForce(sigID, forceRange, forceValue);
     else {
	inst()->setIClamp(sigID, forceRange, fabs(forceValue), -1*fabs(forceValue));
	inst()->getVRange(sigID, vRange);
	inst()->getVForce(sigID, voltage);
	if (forceValue < 0)	inst()->setVForce(sigID, vRange, -1*fabs(voltage));
		else  		inst()->setVForce(sigID, vRange, fabs(voltage));
	}
     inst()->setVIGates(sigID, On, On);

     CSCUtilImpl::DMD_wait(20*waitTime);

     while ((vSteps<16) && (vDelta >= stopDelta))
      	{
	   vSteps = vSteps+1;
								// select and force hysterese return voltage to vComp
	   if (hystereOn==1)  vCompHyst = vCompHystLow;
	   if (hystereOn==2)  vCompHyst = vCompHystHigh;
	   if (hystereOn!=0) { 		// reset comparator to a define state before
		switch(VNr) {
		case 1:		inst()->setVLimitHi(sigID,vCompHyst,forceRange);	   break;	  // VOH = V1_COMP
		case 2:		inst()->setVLimitLo(sigID,vCompHyst,forceRange);	   break;	  // VOL = V2_COMP
		case 3:		inst()->setILimitHi(sigID,vCompHyst,forceRange);	   break;	  // IOH = I1_COMP
		case 4:		inst()->setILimitLo(sigID,vCompHyst,forceRange);	   break;	  // IOL = I2_COMP
		default:   	;	break;
		}
		CSCUtilImpl::DMD_wait(waitTime);
		}
								// force vComp to selected comparator
	   switch(VNr) {
	   case 1:		inst()->setVLimitHi(sigID,vComp,forceRange);	   break;	  // VOH = V1_COMP
	   case 2:		inst()->setVLimitLo(sigID,vComp,forceRange);	   break;	  // VOL = V2_COMP
	   case 3:		inst()->setILimitHi(sigID,vComp,forceRange);	   break;	  // IOH = I1_COMP
	   case 4:		inst()->setILimitLo(sigID,vComp,forceRange);	   break;	  // IOL = I2_COMP
	   default:   	;	break;
	   }
	   CSCUtilImpl::DMD_wait(waitTime);

	   breakpoint(message, 5);				// break on each step

	   sumReadDataV1=0;
	   sumReadDataV2=0;
	   sumReadDataI1=0;	
	   sumReadDataI2=0;
	   
	   for ( int i = 0; i < nReadings ; i++ )  {					// get Comparator output
	   	inst()->getCompState(sigID, 0, readData);
		//  inst()-> readReg(module(), slot(), 0x180098,   readData,  0);
     		sumReadDataV1	= sumReadDataV1 +  ((readData >> 0) & 0x1 );	
     		sumReadDataV2	= sumReadDataV2 +  ((readData >> 1) & 0x1 );	
    		sumReadDataI1	= sumReadDataI1 +  ((readData >> 2) & 0x1 );	
    		sumReadDataI2	= sumReadDataI2 +  ((readData >> 3) & 0x1 );	
		}
	   compV1 = sumReadDataV1 /  nReadings;	
	   compV2 = sumReadDataV2 /  nReadings;
	   compI1 = sumReadDataI1 /  nReadings;	
	   compI2 = sumReadDataI2 /  nReadings;	
	   
	switch(VNr) {
	case 1:		compOutput = compV1;	   break;
	case 2:		compOutput = compV2;	   break;
	case 3:		compOutput = compI1;	   break;
	case 4:		compOutput = compI2;	   break;
	default:   	compOutput = -1;	break;
	}
   
	voltageAtEnd = vComp;			// return voltage from last measurement
	vDelta = vDelta / 2;

	if   (compOutput >= breakLimit) {	// vcomp lower than vMeas
	   	vComp = vComp+vDelta;
	        if (vSteps==1)  readCompSwiched = 0;
		}
	else	{						// vcomp higher than vMeas
	   	vComp = vComp-vDelta;
	        if ((vSteps==2)  && (readCompSwiched==0))
			readCompSwiched = 1;			// show that comparator works in the first 2 limits
		}

	}  // while not step to smallest vDelta      	 
  
	
//	cout << "vcompOutput:  " << compOutput << endl;

	

	return found;
	
}


// ************************************************************
// read samplecount and RAM and display RAM
// ************************************************************
void VIS16Test::readAndDisplayRam(const string& message, csc::SignalID sig )
{
	unsigned long count=0;
	vector<double> samples ;
	double	sampleFreq =0;
	char	xunits[100];

//	std::string	 xunits;
//	xunits = "kHz";

	inst()->getMultiple(sig,count);

#if 0
	if (count > 0) {
		inst()->getSampledValues(sig, 0, 0, count, samples);

	  	LOGFILE << ". //   RAM content " <<  endl;

		for (string::size_type l = 0; l < samples.size(); l++)
			LOGFILE << ". //   Address:  " << l <<  "    Value:  " << samples[l]  <<  endl ;
		}
#endif

if (count > 0) {
	inst()->getSampledValues(sig, 0, 0, count, samples);

	if (BREAK==1) {				// write samples in logfile
		LOGFILE << ". //   RAM content " <<  endl;
		for (string::size_type l = 0; l < samples.size(); l++)
			LOGFILE << ". //   Address:  " << l <<  "    Value:  " << samples[l]  <<  endl ;
		}

	if ((BREAK==2) or (BREAK==3))
		{				// write samples in dspWave
		inst()->getSampleFrequency(sig,sampleFreq);		// read sampleFrq for display
		if (sampleFreq>=1e3)
			sprintf(xunits,"%1.2f kHz = %1.2f us/sample",(sampleFreq/1e3),((1/sampleFreq)*1e6));
		else
			sprintf(xunits,"%1.2f Hz = %1.2f ms/sample",(sampleFreq),((1/sampleFreq)*1e3));

		DspWaveform *sampleWave = new DspWaveform(DspWaveform::wftRRect, message, samples,0);
   		sampleWave->setXUnits(xunits);
		PLOTTER->display(sampleWave);
		delete sampleWave;

		if (BREAK==3) breakpoint(message, 2);	// break on each step
		}
	}
}	// readAndDisplayRam

void VIS16Test::setPowerAmpVolt(int channel )
{

    //long data_off  = 0x0;
    long data_on = 0x000A;
    double wait = 500e-6;

 switch(channel) {
      case 0:
         inst()-> writeReg(module(), slot(), 0x180090,   data_on,  wait);
         break;
      case 1:
      inst()-> writeReg(module(), slot(), 0x188090,   data_on,  wait);
          break;
      case 2:
      inst()-> writeReg(module(), slot(), 0x190090,   data_on,  wait);
          break;
      case 3:
      inst()-> writeReg(module(), slot(), 0x198090,   data_on,  wait);
          break;
      case 4:
      inst()-> writeReg(module(), slot(), 0x1A0090,   data_on,  wait);
          break;
      case 5:
      inst()-> writeReg(module(), slot(), 0x1A8090,   data_on,  wait);
          break;
      case 6:
      inst()-> writeReg(module(), slot(), 0x1B0090,   data_on,  wait);
          break;
      case 7:
       inst()-> writeReg(module(), slot(), 0x1B8090,   data_on,  wait);
          break;
      case 8:
       inst()-> writeReg(module(), slot(), 0x1C0090,   data_on,  wait);
          break;
      case 9:
      inst()-> writeReg(module(), slot(), 0x1C8090,   data_on,  wait);
          break;
      case 10:
      inst()-> writeReg(module(), slot(), 0x1D0090,   data_on,  wait);
          break;
      case 11:
       inst()-> writeReg(module(), slot(), 0x1D8090,   data_on,  wait);
          break;
      case 12:
      inst()-> writeReg(module(), slot(), 0x1E0090,   data_on,  wait);
          break;
      case 13:
      inst()-> writeReg(module(), slot(), 0x1E8090,   data_on,  wait);
          break;
      case 14:
       inst()-> writeReg(module(), slot(), 0x1F0090,   data_on,  wait);
          break;
      case 15:
    	     inst()-> writeReg(module(), slot(), 0x1F8090,   data_on,  wait);
          break;

      default: ;
   }


//     inst()-> writeReg(module, slot, 0x180090,   data_off,  0);
//     inst()-> writeReg(module, slot, 0x188090,   data_on,  0);
//
//
//
//
//
//
//
//
//
//
//
//

}


void VIS16Test::setup()
{
#if 0				// done in instrumstd::ent init
   inst()->setBaseSupply(module(), slot(), true);
   usleep(500000);
   inst()->setPowerSupply(module(), slot(), StV30,   StVDNC);  // P30V power volt on
   inst()->setPowerSupply(module(), slot(), StVDNC,   StV30);  // N30V power volt on
   usleep(500000);
#endif


// temporary set supply on poweramp to +/70V

    //long data_off  = 0x0;
    //long data_on = 0x000A;
    //double wait = 500e-6;

//     inst()-> writeReg(module(), slot(), 0x180090,   data_off,  0);
//     inst()-> writeReg(module(), slot(), 0x188090,   data_on,  0);
//     inst()-> writeReg(module(), slot(), 0x190090,   data_on,  0);
//     inst()-> writeReg(module(), slot(), 0x198090,   data_on,  0);
//     inst()-> writeReg(module(), slot(), 0x1A0090,   data_on,  0);
//     inst()-> writeReg(module(), slot(), 0x1A8090,   data_on,  0);
//     inst()-> writeReg(module(), slot(), 0x1B0090,   data_on,  0);
//     inst()-> writeReg(module(), slot(), 0x1B8090,   data_on,  0);
//     inst()-> writeReg(module(), slot(), 0x1C0090,   data_on,  0);
//     inst()-> writeReg(module(), slot(), 0x1C8090,   data_on,  0);
//     inst()-> writeReg(module(), slot(), 0x1D0090,   data_on,  0);
//     inst()-> writeReg(module(), slot(), 0x1D8090,   data_on,  0);
//     inst()-> writeReg(module(), slot(), 0x1E0090,   data_on,  0);
//    inst()-> writeReg(module(), slot(), 0x1E8090,   data_on,  0);
//     inst()-> writeReg(module(), slot(), 0x1F0090,   data_on,  0);
//     inst()-> writeReg(module(), slot(), 0x1F8090,   data_on,  wait);


// !!!!! temp until fpga reset ok
inst()-> writeReg(module(), slot(), 0x180314,   0x08,  0);
inst()-> writeReg(module(), slot(), 0x188314,   0x08,  0);
inst()-> writeReg(module(), slot(), 0x190314,   0x08,  0);
inst()-> writeReg(module(), slot(), 0x198314,   0x08,  0);
inst()-> writeReg(module(), slot(), 0x1A0314,   0x08,  0);
inst()-> writeReg(module(), slot(), 0x1A8314,   0x08,  0);
inst()-> writeReg(module(), slot(), 0x1B0314,   0x08,  0);
inst()-> writeReg(module(), slot(), 0x1B8314,   0x08,  0);


}


void VIS16Test::setdown()
{
#if 0				// done in instrument init
   inst()->setPowerSupply(module(), slot(), StV0,   StV0);  // 30V power volt off

   inst()->setBaseSupply(module(), slot(), false);
#endif

// temporary set supply off  poweramp to +/-24V

    //long data_off  = 0x0;
    //long data_on = 0x000A;
    //double wait = 500e-6;

//     inst()-> writeReg(module(), slot(), 0x180090,   data_off,  0);
//     inst()-> writeReg(module(), slot(), 0x188090,   data_off,  0);
//     inst()-> writeReg(module(), slot(), 0x190090,   data_off,  0);
//     inst()-> writeReg(module(), slot(), 0x198090,   data_off,  0);
//     inst()-> writeReg(module(), slot(), 0x1A0090,   data_off,  0);
//     inst()-> writeReg(module(), slot(), 0x1A8090,   data_off,  0);
//     inst()-> writeReg(module(), slot(), 0x1B0090,   data_off,  0);
//     inst()-> writeReg(module(), slot(), 0x1B8090,   data_off,  0);
//     inst()-> writeReg(module(), slot(), 0x1C0090,   data_off,  0);
//     inst()-> writeReg(module(), slot(), 0x1C8090,   data_off,  0);
//     inst()-> writeReg(module(), slot(), 0x1D0090,   data_off,  0);
//     inst()-> writeReg(module(), slot(), 0x1D8090,   data_off,  0);
//     inst()-> writeReg(module(), slot(), 0x1E0090,   data_off,  0);
//     inst()-> writeReg(module()(), slot(), 0x1E8090,   data_off,  0);
//     inst()-> writeReg(module(), slot(), 0x1F0090,   data_off,  0);
//     inst()-> writeReg(module(), slot(), 0x1F8090,   data_off,  wait);

}


long VIS16Test::getVersion()
{
     UINT32  readData = 0;
     inst()-> readReg(module(), slot(), 0x000030,   readData,  0.0);
     readData = ((readData >> 8) & 0xFF );		// version  bit 8..15
     
     return readData;
}
 

bool VIS16Test::checkVComp(csc::SignalID sigID, 		// linear search of switching point
					long VNr, 					// number of Comp 1=V1,   2=V2
					double vExpect, 			// forced voltage = expected comparator switch voltage
					double vRange, 				// force and meas range  2V,6V, 20V, 60V
					double vDelta,  			// +-volage for comparator voltage regarding vExpect
											// start = vRange-vDelta;  stop= vRange+vDelta
					long vSteps,				// number of voltage steps
					long nReadings,		// number of reading per voltage
					double breakLimit,		// reading limit for break , typ 0.5
					long &readCompSwiched,		// read status whether comparator switched, 1= swiched ok
					double &readCompAtBreak,
					double &voltageAtBreak,
					 csc::UINT32 module,
					 csc::UINT32 slot)
{
     UINT32  readData = 0;
     long 	sumReadDataV1,  sumReadDataV2;
     double   compV1, compV2;
     double	waitTime;
     bool	found = false;
     bool	firstCheck = true;
     double  startVoltage, stopVoltage, stepVoltage, vComp;
     
     startVoltage = vExpect - vDelta;
     vComp = startVoltage;
     stopVoltage = vExpect + vDelta;
     stepVoltage = (2*vDelta) / (vSteps-1);
     waitTime = 1e-3;
     readCompSwiched = -1;
     
     inst()->setVForce(sigID, vRange, vExpect);
     inst()->setVLimitHi(sigID,startVoltage,vRange);	
     inst()->setVLimitLo(sigID,startVoltage,vRange);	
     CSCUtilImpl::DMD_wait(10e-3);
     
     
     while ((found == false) && (vComp <= stopVoltage))
      	{
	   if (VNr == 1)	    inst()->setVLimitHi(sigID, vRange, vComp);		// VOH = V1_COMP
	   else 			inst()->setVLimitLo(sigID, vRange, vComp);		// VOL	 = V2_COMP
	   CSCUtilImpl::DMD_wait(waitTime);
	   
	   sumReadDataV1=0;
     	   sumReadDataV2=0;
	   
	   for ( int i = 0; i < nReadings ; i++ )  {
	   	inst()-> getCompState(sigID, 0, readData);
		inst()-> readReg(module, slot, 0x180098,   readData,  0);
     		sumReadDataV1	= sumReadDataV1 +  ((readData >> 0) & 0x1 );
     		sumReadDataV2	= sumReadDataV2 +  ((readData >> 1) & 0x1 );	
		}
	   compV1 = sumReadDataV1 /  nReadings;
	   compV2 = sumReadDataV2 /  nReadings;	
	   
	   //  comparator i
	   // vMeas  in+,    vComp in-  ->  on rising vComp output goes from 1 to 0
	   if ((VNr == 1) && (compV1 <= breakLimit))  found=true;
	   if ((VNr == 2) && (compV2 <= breakLimit))  found=true;
	   
	   if (found==false) {			// increase voltage
	   	vComp = vComp+stepVoltage;
		if (vComp > stopVoltage)  
			vComp = stopVoltage;
	   	}

	// check for comparator switched
	   if (firstCheck==true)  {
	   		firstCheck=false;
			readCompSwiched = 0;
			}
	      else 
	         if  (found==true)
			readCompSwiched = 1;
	 
	}  // while not found      	 
  
	// readCompAtStart,
	   if (VNr == 1)    readCompAtBreak = compV1;
	   if (VNr == 2)    readCompAtBreak = compV2;
	   
	voltageAtBreak = vComp;
	
	cout << "vcompV1:  " << compV1 << endl;

	return found;
	
}

void VIS16Test::gateOffVMode(csc::SignalID sig )
{
  	inst()->setVIGates(sig, Off, DNC);
	CSCUtilImpl::DMD_wait(500e-6);
   	inst()->setVIGates(sig, Off, Off);
}

void VIS16Test::gateOffIMode(csc::SignalID sig )
{
  	inst()->setVIGates(sig, DNC, Off);
	CSCUtilImpl::DMD_wait(500e-6);
   	inst()->setVIGates(sig, Off, Off);
}


// ************************************************************
// switch vi 10 times  on and off to test with scope
// ************************************************************

void VIS16Test::VIonOff(csc::SignalID sig )
{
   for ( int i = 0; i < 20 ; i++ )
   {
#if 0
   	inst()->setVIGates(sig, On, On);
      	waitms(10);

  	inst()->setVIGates(sig, Off, Off);
   	waitms(10);
#endif

  	inst()->setVIGates(sig, Off, On);
	waitms(0.1);
   	inst()->setVIGates(sig, On, On);
      	waitms(10);
  	inst()->setVIGates(sig, Off, On);
      	waitms(0.2);
  	inst()->setVIGates(sig, Off, Off);
   	waitms(10);

	}
}


// ************************************************************
// wait specified delay, trigger measurement  and measure with ADC
//
// ************************************************************

double VIS16Test::triggerAndMeasure(const string& message,  int stoplevel,  csc::SignalID sig,
							double delay, double waitUntilMeasureReady)
{
	double delayms = (delay * 1000);			// convert to ms
	double waitUntilms = (waitUntilMeasureReady * 1000);
	double measVoltage=0.0;
   waitms(delayms);
   if(stoplevel < 999999) {
       breakpoint(message, stoplevel);
   }

	inst()->trigger(sig, 0xFFF);
	waitms(waitUntilms);

  	inst()->getMeasuredValue(sig,0,measVoltage);

	if ((BREAK==1) or (BREAK==2) or (BREAK==3))				// read sample RAM
		readAndDisplayRam(message, sig );

	return measVoltage;
}

// ************************************************************
// wait specified delay, trigger measurement  and measure with ADC
//
// ************************************************************

double VIS16Test::triggerAndMeasure(csc::SignalID sig,
							double delay, double waitUntilMeasureReady)
{
   return triggerAndMeasure("", 999999, sig, delay,waitUntilMeasureReady );
}



// ************************************************************
// switch vi on, wait specified delay and measure with ADC
// then switch vi off and wait same time
// ************************************************************
double VIS16Test::VIonMeasureAndOff(const string& message,  int stoplevel,  csc::SignalID sig,
						double delay, double waitUntilMeasureReady)
{
	double delayms = (delay * 1000);			// convert to ms
	double waitUntilms = (waitUntilMeasureReady * 1000);
	double measVoltage=0.0;
   	inst()->setVIGates(sig, On, On);
      	waitms(delayms);
        breakpoint(message, stoplevel);

	inst()->trigger(sig, 0xFFF);
	waitms(waitUntilms);

  	inst()->getMeasuredValue(sig,0,measVoltage);
	inst()->setVIGates(sig, Off, DNC);
   	waitms(0.7*delayms);
	inst()->setVIGates(sig, Off, Off);

	if ((BREAK==1) or (BREAK==2) or (BREAK==3))				// read sample RAM
		readAndDisplayRam(message, sig );

	return measVoltage;
}





void VIS16Test::dispString(const string& str)
{
	LOGFILE << ".   //  " <<  str  << endl;
}


void VIS16Test::checkAndDisp(double value, double lowLim, double highLim,  const std::string& str)
{
  //double voltage = 0;
  bool	 pass = true;

  if ((value > highLim) || (value < lowLim)) {
  	pass = false;
  	setFail();
  }

  if (pass == true)
	LOGFILE << "Pass   // Read: " << value <<  "     Lowlim: " << lowLim << "     Highlim: " << highLim <<  "   " <<  str  << endl;
  else
	LOGFILE << "Fail     // Read: " << value <<  "     Lowlim: " << lowLim << "     Highlim: " << highLim <<   "   " <<  str  << endl;
 }


void VIS16Test::checkAndDispResult(double value, double lowLim, double highLim,  const std::string& str)
{
  //double voltage = 0;
  bool	 pass = true;

  if ((value > highLim) || (value < lowLim)) {
  	pass = false;
  	setFail();
  }

  if (pass == true)
	LOGFILE << "Pass   // Voltage: " << value <<  "     Lowlim: " << lowLim << "     Highlim: " << highLim <<  "   " <<  str  << endl;
  else
	LOGFILE << "Fail     // Voltage: " << value <<  "     Lowlim: " << lowLim << "     Highlim: " << highLim <<   "   " <<  str  << endl;
 }

void VIS16Test::checkAndDispResultCurr(double value, double lowLim, double highLim, const string& str)
{
  //double voltage = 0;
  bool	 pass = true;

  if ((value > highLim) || (value < lowLim)) {
  	pass = false;
  	setFail();
  	}

  if (pass == true)
	LOGFILE << "Pass   // Current: " << value <<  "     Lowlim: " << lowLim << "     Highlim: " << highLim <<  "   "+str  << endl;
  else
	LOGFILE << "Fail     // Current: " << value <<  "     Lowlim: " << lowLim << "     Highlim: " << highLim <<   "   "+str  << endl;
 }

void VIS16Test::checkAndDispResultTemp(double value, double lowLim, double highLim, const string& str)
{
  //double voltage = 0;
  bool	 pass = true;

  if ((value > highLim) || (value < lowLim)) {
  	pass = false;
  	setFail();
  	}

  if (pass == true)
	LOGFILE << "Pass   // Grad C: " << value <<  "     Lowlim: " << lowLim << "     Highlim: " << highLim <<  "   "+str  << endl;
  else
	LOGFILE << "Fail     // Grad C: " << value <<  "     Lowlim: " << lowLim << "     Highlim: " << highLim <<   "   "+str  << endl;
}


void VIS16Test::checkAndDispCalError(const string& str1, double value, const string& unit, double fsRange,
						double lowLim, double highLim, const string& str2, const string& str3)
{
  //double voltage = 0;
  bool	 pass = true;
  double fsrError =0;
 
  
  
  if ((value > highLim) || (value < lowLim)){
    pass = false;
    setFail();
  }


   if  (fsRange != 0)   {            // show with   fsError
     	 fsrError = value / (fsRange) * 100;
 	if (pass == true)
		LOGFILE << "Pass   //  "  <<  str1 <<  value <<  unit <<  "  (" <<  fsrError <<  "% FSR)   LL: " << lowLim  << unit << "     UL: " << highLim <<  unit+"   "+str2+str3 << endl;
	else
		LOGFILE << "Fail   //  "  <<  str1 <<  value <<  unit <<  "  (" <<  fsrError <<  "% FSR)   LL: " << lowLim  << unit << "     UL: " << highLim <<  unit+"   "+str2+str3  << endl;
	}
	else  {
 	if (pass == true)
		LOGFILE << "Pass   //  "  <<  str1 <<  value <<  unit <<  "                                          LL: " << lowLim  << unit << "     UL: " << highLim <<  unit+"   "+str2+str3 << endl;
	else
		LOGFILE << "Fail   //  "  <<  str1 <<  value <<  unit <<  "                                          LL: " << lowLim  << unit << "     UL: " << highLim <<  unit+"   "+str2+str3  << endl;
	
	}
	
	
	
 }

 
// convert a double value (offset )in a  two complement register value
 csc::UINT32 VIS16Test::convert2twoComp_15bit(double value)
 {
    long	      longData;
    UINT32	 data;

    longData = static_cast<long>(value+0.5);
    longData = longData &  0x0FFFF;
    data = static_cast<UINT32>(longData);
   
//   data = static_cast<UINT32>(value+0.5);
 //   data = data & 0x07FF;   11bit
 // data = data & 0xFFFF;
   return data;
 }
 
// convert a double value (gain )in a  two complement register value
 csc::UINT32 VIS16Test::convert2twoComp_12bit(double value)
 {
   long	      longData;
   UINT32 data;

   longData = static_cast<long>(value+0.5);
   longData = longData &  0x0FFFF;
//    longData = longData &  0x0FFF;   // for test  !!!!!
  
   data = static_cast<UINT32>(longData);
  
//   data = static_cast<UINT32>(value+0.5);
//   data = data & 0x0FFF;
   return data;
 }


double VIS16Test::getResistorValue(	CSCVIS16StCalLoad resist    )
{
	CSCVIS16EepromData calRegister;
	double resistor, readValue;
	
	switch(resist)
   	{
	case St10R  :
			calRegister = CalR1;
			resistor = 10.0;
			break;
	case St100R  :
			calRegister = CalR2;
			resistor = 100.0;
			break;
	case St1K  :
			calRegister = CalR3;
			resistor = 1000.0;
			break;
	case St10K  :
			calRegister = CalR4;
			resistor = 10000.0;
			break;
	case St1M  :
			calRegister = CalR6;
			resistor = 1000000.0;
			break;
	case St10M  :
			calRegister = CalR7;
			resistor = 10000000.0;
			break;
	default:  // open or incorrect;   
			calRegister = CalR1;
			resistor = 1e100;
			break;
	} 			
	inst()->getResistorCalValue(module(), slot(), calRegister, readValue);
			
		
     return readValue;
}


// ************************************************************
//  trigger DMM,  wait and read value return   // with new routine
//  
// read data from the meter
// return < 0 --> error occur
// return > 0 --> number of characters read
// ************************************************************

double VIS16Test::vis16measDMM(double measTime)
{
   double result=0;
   
   result = vm()->measRes();
   return (result);
  
   
}



// ************************************************************
//  setDMMVoltMode  with range and accuraccy
//  
// vRange = expected voltage for select range - ca. 20% overhead available
// mode    = accurracy		digit,   	periods,   autozero 
//		0 = standard		6,5		10		on
// 		1 = high 		    6,5		100		on
//		2 = fast		    6,5		    1		on
//		3 = veryfast		 6,5		10		off
// ************************************************************

void VIS16Test::setDMMVoltMode(double vRange, long mode, long sample, double &measTime)
{
	long value = 0;
	//double res = 0.0;
	//double dummyD = 0.0;
	//long dummyL =0;
	double vRng = abs(vRange);
	//int returnValue = 0;

   vm()->writePort("INP:IMP:AUTO ON\n");
	vm()->setTrigDel(0.0);				// no delay after trigger

	vm()->setVoltRng(vRng);
 
   	switch(mode)
   	{
	case 0:	// standard
		value = vm()->setNPLC(Volt, 10);
		measTime = 0.2;
		break;
	case 1:		// high presision
//		value = vm()->setNPLC(Volt, 100);
		measTime = 2.0;
		break;
	case 2:		// fast   5,5 digits 1 period
		value = vm()->setNPLC(Volt, 1);	
		measTime = 0.02;
		break;
	case 3:		// very fast
		value = vm()->setNPLC(Volt, 0.2);	
		measTime = 0.002;
		break;

	 default:  //incorrect;
	 	break;
	}
#if false	
	 vm()->getVoltRes(dummyD);
   	 cout << "VoltageResolution=" << dummyD << endl;
	 vm()->getNPLC(Volt, dummyD);
  	 cout << "NPLC=" << dummyD << endl;
	 vm()->getVoltRng(dummyD);
  	 cout << "VoltRange=" << dummyD << endl;
	 vm()->getTrigDel(dummyD);
  	 cout << "Triggerdelay=" << dummyD << endl;
	 
#endif
	 
	return;
	
}



// ************************************************************
//  setDMMPath
//  
// mode	  0 = all off
//		2 = 2 wire voltage mode
//		4 = 4 wire mode for resitance measurement
// busDMM  0 = do not connect to BUS connected DMM
//			1 == connect also to BUS connected DMM
// guardOn = 1  default connect with guard
//		 	other future
// ************************************************************

void VIS16Test::setDMMPath(long mode, long busDMM, long guardOn)
{
	//double dd =0;
	
	if (mode==0)			// open DMM lines
	{
						// setDMMToCalSBus(module, slot, hiF, hiS, hiGuard, loF, loS, loGuard)
		inst()->setDMMToCalSBus(module(),slot(), Off, Off, Off, Off, Off, Off);
						// setDMMCalSToCalBus(module, slot, hiSTS, hiFTS, hiFTF, loSTS, loFTS, loFTF)
		inst()->setDMMCalSToCalBus(module(),slot(), Off, Off, Off, Off, Off, Off);
	}
	else
	{
		//  connect CALS bus to internal CAL_BUS  - always with guard connection
	     switch(mode)
	    {
	    case 2:		// 2-wire measurement on calbus sense path for basic voltage measurement
			inst()->setDMMCalSToCalBus(module(),slot(), Off, On, Off, Off, On, Off);
			 break;
	    case 4:		// 4-wire measurement basic resitance measurement
			inst()->setDMMCalSToCalBus(module(),slot(), On, Off, On, On, Off, On);
				  break;
	    default:
			  break;
	    }

	  if  (busDMM==1)  	// connect  busDMM to internal bus
	  {
	     switch(mode)
	    {
	    case 2:		// 2-wire measurement on calbus sense path for basic voltage measurement
	  		  inst()->setDMMToCalSBus(module(),slot(), On, Off, On, On, Off, On);
			  break;
	    case 4:		// 4-wire measurement basic resitance measurement
	  		  inst()->setDMMToCalSBus(module(),slot(), On, On, On, On, On, On);
			  break;
	    default:
			  break;
	    }
	}
	}   // else
}  // setDMMPath



