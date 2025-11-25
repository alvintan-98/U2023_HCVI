///-----------------------------------------------------------------------------
//
#include <iostream>


#include "DPIN96FixtureCalLoader.h"

#include "CSCCalibrationIOFactory.h"
#include <vector>


#include <xercesc/dom/DOM.hpp>
#include <map>
#include <xercesc/parsers/XercesDOMParser.hpp>
#include "xercesc/parsers/XercesDOMParser.hpp"
#include "xercesc/dom/DOM.hpp"
#include <string>
#include <sstream>                      // ostream
#include <iosfwd>                       // stream classes
#include <iomanip>                      // stream manipulators
#include <time.h>
#include <fstream>                      // ofstream, ifsream

//These classes are used to parse the vernier calibration
//data but will be removed once the factory class is in


#include "DPIN96_BI.h"
#include "instrument_generic/generic/Instrument.h"       // LTXC::Core::Resource::Instrument
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"       // for Core::ThreadInfo

#include "DPIN96InterposerData.h"  //

//-----------------------------------------------------------------------------
//
using namespace CSC::DMD;
using namespace CSC::DMD::CalManager;
using namespace csc;
using namespace std;
using namespace LTXC;

//-----------------------------------------------------------------------------
//
static bool DebugPrintCal = false;

csc::UINT32             DPIN96FixtureCalLoader::m_dfltVenus1CalRamVals[ CAL_RAM_SIZE ];
csc::UINT32             DPIN96FixtureCalLoader::m_dfltVenus2CalRamVals[ CAL_RAM_SIZE ];
csc::UINT32             DPIN96FixtureCalLoader::m_dfltVenus2R3CalRamVals[ CAL_RAM_SIZE ];
csc::UINT32             DPIN96FixtureCalLoader::m_dfltVenus3R7CalRamVals[ CAL_RAM_SIZE ];
csc::UINT32             DPIN96FixtureCalLoader::m_dfltVenus3R8CalRamVals[ CAL_RAM_SIZE ];

DPIN96FixtureCalLoader::VenusDefaultCalMapType  DPIN96FixtureCalLoader::m_mapOfVenusDefaultCalValues;

//----------------------------------------------------------------
//
static const double       secondsPerCalRegBit     = 19.53125e-12;
static const double       secondsPerHalfCalRegBit = secondsPerCalRegBit / 2;

// the cal registers are 12 bits wide
static const unsigned int maxCalValue             = 0xFFF;

//-----------------------------------------------------------------------------
//
unsigned int
DPIN96FixtureCalLoader::secondToTgCalRegValue ( double delay )
{
    double regValue = (delay + secondsPerHalfCalRegBit )
	/ secondsPerCalRegBit;

    return static_cast<unsigned int> ( regValue );
}

double
DPIN96FixtureCalLoader::tgCalRegValueToSecond ( unsigned int regValue )
{
    return regValue * secondsPerCalRegBit;
}

double DPIN96FixtureCalLoader::m_incidentDrvCmpRatio = 0.75;

DPIN96FixtureCalLoader::DPIN96FixtureCalLoader ( Core::InstrumentInfo const * instInfo )
    : m_pInstInfo ( instInfo ),
      m_dmdBus(instInfo->getInstr().getBus().getRegisterBus("DmdBus")),
      m_venusWarningDisplayed ( false ),
      m_incidentCorrection(true),
      m_acTempCompCal(false),
      m_tdrMeas(false)
{
    m_omniTgEvtTypes = OmniTgEventTypes::OmniTgEventTypesInstance ( );

    m_tgCalToFormatAdrsMap =
	OmniTgCalToFormatAdrsMap::OmniTgCalToFormatAdrsMapInstance ( );

    int slotId(instInfo->getSlotId());

    //get tester specific module/slot values
    //
    // Determine tester type to be used to determine what needs to be done.
    std::string const& testerTypeName(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
    if( testerTypeName.empty() )
    {
        m_slot = 0;
        m_module = 0;
        return;
    }
    if( testerTypeName.compare("DMD") )
    { // Not a DMD Tester
        m_slot = slotId;
    } else {
        // DMD Tester still requires the Module relative slot number.
        m_slot = Core::TesterBusIf().getUserSystemTranslator().systemSlot2physicalCageSlot(slotId, m_module);
    }
    m_module = 0;

    genDefaultCalRamValue( );
}

//-----------------------------------------------------------------------------
//
void
DPIN96FixtureCalLoader::loadFixtureCal ( PerInstrumentFixtureCalMap&  perInstrumentCal,
					 unsigned int                 virtualChnlStart,
					 CSCSDPIN96Nvm*               nvm,
					 const VenusDieId&            venusDieIdArg,
                                         bool incidentCorrection,
                                         bool interslotCorrection)
{
    VenusDieId  venusDieId = venusDieIdArg;
    m_incidentCorrection = incidentCorrection;
    m_interslotCorrection = interslotCorrection;
    double interSlotCalValue;
    Slot2SlotCalStruct slot2SlotData;

    // Check the env flags.
    static bool envCheck = true;
    static bool legacyCal = false;
    if (envCheck){
        DebugPrintCal = ( getenv ("DMD_DISPLAY_CAL") != 0 );

	if(getenv("DMD_LEGACY_AC_CAL_MODE") != NULL){
            legacyCal = true;
	    cout << "DMD_LEGACY_AC_CAL_MODE is set!" << endl;
        }

        // Get the driver comparator correction ratio (default at 1/2 or 0.50).
        if (m_incidentCorrection){
            char *env = getenv("DMD_TINCIDENT_DRV_CMP_RATIO");
            if (env != NULL){
                string str(env);
                double ratio = 0.5;
                istringstream stream(str);
                stream >> ratio;
//                 if (DebugPrintCal)
                cout << "DMD_TINCIDENT_DRV_CMP_RATIO = " << ratio << endl;
                if (ratio <= 1.0 && ratio >= 0)
                    m_incidentDrvCmpRatio = ratio;
            }
        }
        envCheck = false;
    }

    assertValidVenusType ( venusDieId );

    Dpin96AcCalNvmContainer dpin96AcCalNvmContainer(m_slot);

    nvm->getAcCalibrationData ( dpin96AcCalNvmContainer );

    // Calculate the avg delta Tincident for the two OMNI of the slot.
    double avgDelTincident0 = 0, avgDelTincident1 = 0;
    if (m_incidentCorrection && !legacyCal){
        nvm->calcAvgDelTincident(avgDelTincident0, avgDelTincident1);
    }

    // create the ac cal file reader
    AutoDpin96AcCalReader acCalReader(Dpin96AcCalReader::getFileReader(m_slot,
									  dpin96AcCalNvmContainer,
									  venusDieId.getType ( ) ) );

    acCalReader->readCalFile ( );

    // retrieve interslot value from eeprom or xml file depending on cal methodology
    if(nvm->isAcCalTypeOneTimeFactory()) {

        // get interslot value from eeprom if enabled & valid
        nvm->getSlot2SlotCalData(slot2SlotData);
        if(m_interslotCorrection && slot2SlotData.isSlot2SlotFlagSet()) {
           interSlotCalValue = slot2SlotData.getSlot2SlotCalValue();
        }
        else {
           interSlotCalValue = 0.0;
        }
    }
    else {
        // get interslot value from xml file
        interSlotCalValue = getInterSlotCal(acCalReader->getAcCalVersion());
    }
    if ( NULL != getenv("DMD_FORCE_SLOT_XML_FILE") ) 
	interSlotCalValue = getInterSlotCal(acCalReader->getAcCalVersion());

    // create the interconnect cal file reader
    AutoInterconnectCalReader interConnectCalReader ( InterconnectCalReader::getFileReader ( ) );

    interConnectCalReader->readCalFile ( );

    csc::UINT32* dfltVenusCalRamVals = m_mapOfVenusDefaultCalValues[ venusDieId.getType ( ) ];

    CSCFormatLogicRAM* formatLogicRAM = CSCFormatLogicRAM::getInstance();
	
	double legacy_ta_global_offset = 0.0 ;
	if(nvm->isAcCalTypeOneTimeFactory()) { 
		char* global_offset = getenv("DMD_LEGACY_TA_GLOBAL_OFFSET") ;
		if ( NULL !=  global_offset ){
			if ( 1 == sscanf(global_offset,"%lg", &legacy_ta_global_offset ) ) 
				legacy_ta_global_offset *= 1e-12 ; //expect a number in pico seconds
			else
				legacy_ta_global_offset = 0.0 ;
		}
	}

        int 
            blank_ch = 0, 
            blank_tot = 0;

   TempBaselineCalStruct tempBaselineData;

   //Get current EEPROM data and extract temperature to get
   //temperature differential
   nvm->getTempBaselineCalData(tempBaselineData);
   nvm->getSlot2SlotCalData(slot2SlotData);

   LTXC::Core::TesterBusIf testerBusIf;
   std::string const &testerType(testerBusIf.getSystemConfiguratorName());
   bool const isPhxTester(static_cast<bool>(!testerType.compare("PHX")));

  m_blank_tcal = 0;
  DPIN96InterposerData interposerData;

  for (PerInstrumentFixtureCalMap::iterator itr = perInstrumentCal.begin(), iEnd = perInstrumentCal.end(); itr != iEnd;  ++itr) {
    double fixtureCal = *(itr->second);
    bool fail = false ;
    int chnlNum       = itr->first;
    if (DebugPrintCal) {
      cout << "Chnl " << chnlNum << " " << fixtureCal << endl;
    }
    double interConnectCal;

    if (isPhxTester)
    {
       //SPR 141004 - Use fixed DMDx DPIN96 interposer trace lengths if we're not runnig
       //the AC temperature compensation cal.
       if (m_acTempCompCal)
          interConnectCal = 0;
       else
       {
          interConnectCal = interposerData.getDpin96IntrpsrLen(chnlNum);

          //SPR 144390 - Add an emperically derived offset of -100pS.
          interConnectCal -= 100e-12;
       }
#ifdef DEBUG_MODE
//       printf(">>>DEBUG loadFixtureCal channel %d interConnectCal of %fnS\n", chnlNum, interConnectCal * 1e9);
//       printf(">>>DEBUG loadFixtureCal channel %d fixtureCal of %fnS\n", chnlNum, fixtureCal * 1e9);
#endif
    }
    else
       interConnectCal = legacy_ta_global_offset + 
          interConnectCalReader->getCalValue(m_slot, chnlNum);

        csc::UINT32 calRamVals[4][ CAL_RAM_SIZE ];

        double lengthTweak;
        if (isPhxTester)
        {
           //SPR 140004 - use absolute incident edge difference between factory and current
           lengthTweak = slot2SlotData.m_slot2SlotCalIncident[chnlNum] - tempBaselineData.m_tIncident[chnlNum];
//           printf(">>>DEBUG DPIN96FixtureCalLoader::loadFixtureCal channel %d temp diff adjustment of %fpS\n",
//                  chnlNum, lengthTweak * 1e12);
//           printf(">>>DEBUG DPIN96FixtureCalLoader::loadFixtureCal channel %d interconnect cal = %fpS\n",
//                  chnlNum, interConnectCal * 1e12);
//           printf(">>>DEBUG DPIN96FixtureCalLoader::loadFixtureCal channel %d fixture cal = %fpS\n",
//                  chnlNum, fixtureCal * 1e12);
        }
        else
           lengthTweak =(chnlNum < 48) ? avgDelTincident0 : avgDelTincident1;

	// DebugPrintCal = true;
	if ( formatLogicRAM->empty ( ) == false ) {
	    getOneChnlCalValue( acCalReader,
                                formatLogicRAM,
                                venusDieId, chnlNum,
                                interSlotCalValue,
                                fixtureCal,
                                interConnectCal,
                                lengthTweak,
                                calRamVals,
                                fail);
	} else {
	    getOneChnlCalValue( acCalReader,
                                venusDieId, chnlNum,
                                interSlotCalValue,
                                fixtureCal,
                                interConnectCal,
                                lengthTweak,
                                dfltVenusCalRamVals,
                                calRamVals,
                                fail);
	}
	//UOD needs fail marker per channel, it'll inspect the incoming map for this value
	//OC 7/13/10
	if ( fail == true ) *(itr->second) = -999999999 ;

	loadOneTgCalRam( chnlNum + virtualChnlStart,
			 calRamVals[ 0 ], calRamVals[ 1 ],
			 calRamVals[ 2 ], calRamVals[ 3 ] );

	// DebugPrintCal = false;
        if (m_blank_tcal)
        {
            blank_tot += m_blank_tcal;
            m_blank_tcal = 0;
            ++blank_ch;
        }
    }
    if (blank_ch)
        std::cout << "***** WARNING ***** The Dpin96 in slot " 
			<< m_slot << " has " 
			<< blank_tot << " blank timing calibration value in " 
			<< blank_ch << " different channels " << std::endl;

    DebugPrintCal = false;
}

//-----------------------------------------------------------------------------
//
double
DPIN96FixtureCalLoader::getInterSlotCal (  const CSCSFWVersion& acCalVersion )
{
    AutoInterModuleCalReader interModuleCalReader (  InterModuleCalReader::getFileReader ( ) );

    interModuleCalReader->readCalFile ( );

    double interModuleCalValue = interModuleCalReader->getCalValue ( m_module );

    double interSlotCalValue = 0;

    CSCSFWVersion acCalVersionWithInterslotCal ( CSC::DMD::CalManager::acCalVersion, 1, 0, 0);

    if ( ( acCalVersion >= acCalVersionWithInterslotCal ) ||
		 (NULL != getenv("DMD_FORCE_SLOT_XML_FILE") ) ) {

	// create the inter slot cal file reader
	AutoInterSlotCalReader interSlotCalReader ( InterSlotCalReader::getFileReader ( ) );

	interSlotCalReader->readCalFile ( );

	interSlotCalValue = interSlotCalReader->getCalValue(m_slot);
    }

    return interModuleCalValue + interSlotCalValue;
}

//-----------------------------------------------------------------------------
//
void
DPIN96FixtureCalLoader::assertValidVenusType ( VenusDieId& venusDieId )
{
    if ( venusDieId.isValidVenusType ( ) == false ) {

	VenusTypeWarningException e ( "DPIN96FixtureCalLoader::assertValidVenusType" );
	e.setFormattedMessage( e.getFormat(),
			       venusDieId.getSlot(), venusDieId.getChannel ( ),
			       venusDieId.getDieId ( ), venusDieId.getDieId ( ) );

	//the changes to the following section will have the following 3 outcomes
	//1. No exception will be thrown in the case of unrecognized venus die ID
	//2. The environment var will be useless
	//3. A warning will be generated and output to the console which will contain
	//   the foreign die ID 
	cerr <<  dec << "Warning: Unrecognized Venus Die ID at S"
		<< venusDieId.getSlot() <<" with Die ID 0x" << hex << venusDieId.getDieId ( ) << dec << endl ;
	venusDieId.setType ( CSC::DMD::keVenus2R3 ); //in all likelyhood, new venus will be
						    //V2 compatible. and if not, we're in deep doodoo anyway
    }
}


//-----------------------------------------------------------------------------
//
static void
displayAcCal ( int                 chnlNum,
	       int                 tgNum,
	       const std::string&  edgeName,
	       double              calValue,
	       double              fixtureCal,
	       double              totalCal,
	       unsigned int       calRegValue)
{
    std::cout << " Chnl " << setw( 5 ) << chnlNum
	      << " TgNum "       << tgNum << setw ( 9 ) << edgeName
	      << setfill ('.')
	      << "  Edge Cal "   << setw ( 11 ) << calValue
	      << "  FixtureCal " << setw ( 11 ) << fixtureCal
	      << "  Total cal "  << setw ( 11 ) << totalCal
	      << "  Cal Register value " << hex << calRegValue << dec
	      << setfill (' ')
	      << std::endl;
}

//-----------------------------------------------------------------------------
//
unsigned int
DPIN96FixtureCalLoader::calculateCalValue (const std::string&      edgeName,
					    AutoDpin96AcCalReader&  calReader,
					    VenusDieId              venusDieId,
					    int                     chnlNum,
					    int                     tgNum,
					    double                  interSlotCal,
					    double                  fixtureCal,
					    double                  interConnectCal,
						double                  avgDelTincident,
						bool&					fail)
{
    if (DebugPrintCal && chnlNum == 0){
        cout << "DPIN96FixtureCalLoader::calculateCalValue(): "
             << " edgeName = " << edgeName
             << " tgNum = " << tgNum << endl;
    }

    double calValue = calReader->getTgCalValue( chnlNum, tgNum, edgeName );

//    if (((chnlNum == 0) || (chnlNum == 48)) && (tgNum == 0))
//       printf(">>>DEBUG calculateCalValue channel %d edge %s initial cal factor = %fnS\n",
//              chnlNum, edgeName.c_str(), calValue * 1e9);

    if ( 0 == calValue ) {
	calValue = m_omniTgEvtTypes->defaultCalValue ( venusDieId.getType( ), edgeName );
        ++m_blank_tcal;
    }

    OmniTgEventCatagory tgEvtCatagory = eUnknown;

    tgEvtCatagory = m_omniTgEvtTypes->eventCatagory ( venusDieId.getType( ), edgeName );
	if (tgEvtCatagory == eUnknown)
	{
		// SPR 145600a: should never reach here.
		cout << "Venus chip revision for channel " << chnlNum << " is not supported." << endl;
	}

//    if (((chnlNum == 0) || (chnlNum == 48)) && (tgNum == 0))
//       printf(">>>DEBUG calculateCalValue channel %d edge %s initial cal value of %fnS\n", chnlNum, edgeName.c_str(), calValue * 1e9);

    double totalCal = calValue;

    double fixInterConectCal = interConnectCal + fixtureCal;
    if ( etgEvtDrive == tgEvtCatagory ) totalCal -= fixInterConectCal;
    else if ( etgEvtStrobe == tgEvtCatagory ) totalCal += fixInterConectCal;

    totalCal += interSlotCal;

//    if (((chnlNum == 0) || (chnlNum == 48)) && (tgNum == 0))
//    {
//       printf(">>>DEBUG calculateCalValue channel %d edge %s interConnectCal of %fnS\n", chnlNum, edgeName.c_str(), interConnectCal * 1e9);
//       printf(">>>DEBUG calculateCalValue channel %d edge %s fixtureCal of %fnS\n", chnlNum, edgeName.c_str(), fixtureCal * 1e9);
//       printf(">>>DEBUG calculateCalValue channel %d edge %s avgDelTincident of  %fpS\n", chnlNum, edgeName.c_str(), avgDelTincident * 1e12);
//       printf(">>>DEBUG calculateCalValue channel %d edge %s interSlotCal of  %fpS\n", chnlNum, edgeName.c_str(), interSlotCal * 1e12);
//       printf(">>>DEBUG calculateCalValue channel %d edge %s cal factor BEFORE temp compensation = %fnS\n",
//              chnlNum, edgeName.c_str(), totalCal * 1e9);
//    }


    //Compensate for Tincident delta due to the change of temperature.
    //Use ratio defined by m_incidentDrvCmpRatio.  Subtract ratio of
    //avgDelTincident from drive and add to compare.  Note that the
    //way this is written, when the ratio = 0.25 we subtract 0.25 of
    //avgDelTincident from drive and add 0.75 of avgDelTincident to
    //compare.  Conversly, when the ratio = 0.75 we subtract 0.75 of
    //avgDelTincident from drive and add 0.25 of avgDelTincident to
    //compare.

    if (m_incidentCorrection){
        if (edgeName.find("Drv") != string::npos){
            totalCal -= (avgDelTincident*m_incidentDrvCmpRatio);
            if (DebugPrintCal && (chnlNum == 0 || chnlNum == 47)){
                cout << "Channel " << chnlNum << ": Subtract avgDelTincident "
                     << (avgDelTincident*m_incidentDrvCmpRatio) << endl;
            }
        }
        else{
            totalCal += (avgDelTincident*(1.0-m_incidentDrvCmpRatio));
            if (DebugPrintCal && (chnlNum == 0 || chnlNum == 47)){
                cout << "Channel " << chnlNum << ": Add avgDelTincident "
                     << (avgDelTincident*(1.0-m_incidentDrvCmpRatio)) << endl;
            }
        }
    }

    unsigned int calRegValue =  secondToTgCalRegValue ( totalCal );

//    if (((chnlNum == 0) || (chnlNum == 48)) && (tgNum == 0))
//    {
//       printf(">>>DEBUG calculateCalValue channel %d edge %s cal factor AFTER temp compensation of %fnS\n",
//              chnlNum, edgeName.c_str(), totalCal * 1e9);
//       printf(">>>DEBUG calculateCalValue channel %d edge %s final hex cal factor = 0x%X\n",
//              chnlNum, edgeName.c_str(), calRegValue);
//    }

    // Throw an exception in case the cal value is out of range unless
    // the behavior is overwritten by the env flag DMD_ENABLE_CAL_MODE.
    static bool envCheck = true;
    //static bool overWriteCalValueException = false;
    if (envCheck){
        if(getenv("DMD_OVERWRITE_CAL_VALUE_EXCEPTION") != NULL){
            //overWriteCalValueException = true;
            cout << "DMD_OVERWRITE_CAL_VALUE_EXCEPTION is set." << endl;
        }
        envCheck = false;
    }
    if (  totalCal < 0 ||  calRegValue > maxCalValue ) {
			fail = true ;
			if ( getenv("FIX_CAL_OLD_ERR") ) {
            	cout << "Chn " << dec << chnlNum << " cal out of range:"
                 	<< " RegValue=0x" << hex << calRegValue << dec
                 	<< " Setting defaults. Timing Cal may need to be rerun" << endl;
			}
	 if ( etgEvtDrive == tgEvtCatagory ) calRegValue = 0x400;
    	 else if ( etgEvtStrobe == tgEvtCatagory )  calRegValue = 0x800 ;
		else  calRegValue = 0x0 ;
    }

    if ( DebugPrintCal ) displayAcCal ( chnlNum, tgNum, edgeName, calValue,
					fixtureCal, totalCal, calRegValue );

    return calRegValue;
}

//-----------------------------------------------------------------------------
//
void
DPIN96FixtureCalLoader::getOneChnlCalValue( AutoDpin96AcCalReader&  calReader,
					    CSCFormatLogicRAM*      formatLogicRAM,
					    VenusDieId              venusDieId,
					    int                     chnlNum,
					    double                  interSlotCal,
					    double                  fixtureCal,
					    double                  interConnectCal,
					    double                  avgDelTincident,
					    csc::UINT32             calRamVals[4] [CAL_RAM_SIZE ],
					    bool&                   fail )
{
    bool lfail ;
    memset (calRamVals, 0xEE, sizeof(csc::UINT32)*4*CAL_RAM_SIZE);

    unsigned int formatLogicRamSize = CSCFormatLogicRAM::getFormatLogicRamSize ( );

    for ( unsigned int ramLocation = 0 ; ramLocation < formatLogicRamSize; ++ramLocation ) {
	const std::string& hiEdgeName = formatLogicRAM->getHiCalValTypeName ( ramLocation );
	const std::string& lowEdgeName = formatLogicRAM->getLowCalValTypeName ( ramLocation );
	if ( hiEdgeName.size ( ) == 0 && lowEdgeName.size ( ) == 0 ) continue;

	if ( DebugPrintCal ) {
	    cout << setfill ('.')
		 << "Ram Location " << ramLocation
		 << "     Hi Cal Type name " << setw( 8 ) << hiEdgeName
		 << "     Low Cal Name "     << setw( 8 ) << lowEdgeName
		 << setfill ( ' ' ) << endl;
        }

	for ( int tgNum = 0 ; tgNum < 4; ++tgNum ) {
		lfail = false ;
	    assert ( ramLocation + formatLogicRamSize < CAL_RAM_SIZE );
	    calRamVals[tgNum][ ramLocation ] = calculateCalValue ( lowEdgeName,
								   calReader, venusDieId,
								   chnlNum, tgNum,
								   interSlotCal,
								   fixtureCal,
								   interConnectCal,
								   avgDelTincident,
								   lfail );
	    if ( lfail == true ) fail = true ; 

	    lfail = false ;
	    int highDataCalRamLoc = ramLocation + formatLogicRamSize;
	    calRamVals[tgNum][ highDataCalRamLoc ]= calculateCalValue ( hiEdgeName,
									calReader, venusDieId,
									chnlNum, tgNum,
									interSlotCal,
									fixtureCal,
									interConnectCal,
									avgDelTincident,
									lfail );
	    if ( lfail == true ) fail = true ; 
	}
    }
}

//-----------------------------------------------------------------------------
//
void
DPIN96FixtureCalLoader::getOneChnlCalValue( AutoDpin96AcCalReader&  calReader,
					    VenusDieId              venusDieId,
					    int                     chnlNum,
					    double                  interSlotCal,
					    double                  fixtureCal,
					    double                  interConnectCal,
					    double                  avgDelTincident,
					    const csc::UINT32     dfltCalRamVals[ CAL_RAM_SIZE ],
					    csc::UINT32             calRamVals[4] [CAL_RAM_SIZE ],
					    bool&                   fail)
{
    for ( int tgNum = 0 ; tgNum < 4; ++tgNum )
	memcpy ( calRamVals[ tgNum ], dfltCalRamVals, sizeof(csc::UINT32) * CAL_RAM_SIZE);

    TgCalToTgFormatAdrsMap& tgCalToFrmtAdrsMap =
	m_tgCalToFormatAdrsMap->getTgCalToTgFrmtAdrsMap ( );

    TgCalToTgFormatAdrsMap::iterator itor = tgCalToFrmtAdrsMap.begin ( );

    for (  ; itor != tgCalToFrmtAdrsMap.end ( ) ; ++itor ) {
	std::string& edgeName = itor->second;
	int adrs = itor->first;

//        if ((chnlNum == 0) || (chnlNum == 48))
//           printf(">>>DEBUG getOneChnlCalValue TG RAM Address = %d\n", adrs);

	bool lfail ;
	for ( int tgNum = 0 ; tgNum < 4; ++tgNum ) {

	    lfail = false ;
	    calRamVals[tgNum][ adrs ] = calculateCalValue ( edgeName,
							    calReader,
							    venusDieId,
							    chnlNum,
							    tgNum,
							    interSlotCal,
							    fixtureCal,
							    interConnectCal,
							    avgDelTincident,
							    lfail);
	    if ( lfail == true ) fail = true ;
	}
    }
}


//-----------------------------------------------------------------------------
//
unsigned int
DPIN96FixtureCalLoader::defaultCalValue ( CSC::DMD::teVenusType  venusType,
					  const std::string&     evtType )
{
    OmniTgEventCatagory tgEvtCatagory = etgEvtDrive;
    if ( evtType == "Strobe" ) tgEvtCatagory = etgEvtStrobe;

    double calValue = m_omniTgEvtTypes->defaultCalValue ( venusType, tgEvtCatagory );
    return secondToTgCalRegValue ( calValue );
}

//-----------------------------------------------------------------------------
//
void
DPIN96FixtureCalLoader::genDefaultCalRamValue( )
{
    static bool firstTime = true;

    if ( true == firstTime ) {

	firstTime = false;

	unsigned int venus1_DfltDrvCal   = DEF_VAL_DRV_CAL_RAM;
	unsigned int venus2_DfltDrvCal   = defaultCalValue ( CSC::DMD::keVenus2,  "Drive" );
	unsigned int venus2R3_DfltDrvCal = defaultCalValue ( CSC::DMD::keVenus2R3, "Drive" );
	unsigned int venus3R7_DfltDrvCal   = defaultCalValue ( CSC::DMD::keVenus3R7,  "Drive" );
	unsigned int venus3R8_DfltDrvCal   = defaultCalValue ( CSC::DMD::keVenus3R8,  "Drive" );

	unsigned int venus1_DfltCmpCal   = DEF_VAL_CMP_CAL_RAM;
	unsigned int venus2_DfltCmpCal   = defaultCalValue ( CSC::DMD::keVenus2,  "Strobe" );
	unsigned int venus2R3_DfltCmpCal = defaultCalValue ( CSC::DMD::keVenus2R3, "Strobe" );
	unsigned int venus3R7_DfltCmpCal = defaultCalValue ( CSC::DMD::keVenus3R7,  "Strobe" );
	unsigned int venus3R8_DfltCmpCal = defaultCalValue ( CSC::DMD::keVenus3R8,  "Strobe" );

	unsigned int i;

	for ( i = 0 ; i < N_DRV_FMTS ; i++ ) {
	    m_dfltVenus1CalRamVals[i]   = venus1_DfltDrvCal;
	    m_dfltVenus2CalRamVals[i]   = venus2_DfltDrvCal;
	    m_dfltVenus2R3CalRamVals[i] = venus2R3_DfltDrvCal;
	    m_dfltVenus3R7CalRamVals[i] = venus3R7_DfltDrvCal;
	    m_dfltVenus3R8CalRamVals[i] = venus3R8_DfltDrvCal;
	}

	for ( i = N_DRV_FMTS ; i < S_TG_CAL_RAM0/2 ; i++ ) {
	    m_dfltVenus1CalRamVals[i]   = venus1_DfltCmpCal;
	    m_dfltVenus2CalRamVals[i]   = venus2_DfltCmpCal;
	    m_dfltVenus2R3CalRamVals[i] = venus2R3_DfltCmpCal;
	    m_dfltVenus3R7CalRamVals[i] = venus3R7_DfltCmpCal;
	    m_dfltVenus3R8CalRamVals[i] = venus3R8_DfltCmpCal;
	}

	for ( i = S_TG_CAL_RAM0/2 ; i < (N_DRV_FMTS + S_TG_CAL_RAM0/2 ); i++ ) {
	    m_dfltVenus1CalRamVals[i]   = venus1_DfltDrvCal;
	    m_dfltVenus2CalRamVals[i]   = venus2_DfltDrvCal;
	    m_dfltVenus2R3CalRamVals[i] = venus2R3_DfltDrvCal;
	    m_dfltVenus3R7CalRamVals[i] = venus3R7_DfltDrvCal;
	    m_dfltVenus3R8CalRamVals[i] = venus3R8_DfltDrvCal;
	}

	for ( i = (N_DRV_FMTS + S_TG_CAL_RAM0/2 ) ; i < S_TG_CAL_RAM0 ; i++ ) {
	    m_dfltVenus1CalRamVals[i]   = venus1_DfltCmpCal;
	    m_dfltVenus2CalRamVals[i]   = venus2_DfltCmpCal;
	    m_dfltVenus2R3CalRamVals[i] = venus2R3_DfltCmpCal;
	    m_dfltVenus3R7CalRamVals[i] = venus3R7_DfltDrvCal;
	    m_dfltVenus3R8CalRamVals[i] = venus3R8_DfltDrvCal;
	}

	m_mapOfVenusDefaultCalValues[ CSC::DMD::keVenus1 ]   = m_dfltVenus1CalRamVals;
	m_mapOfVenusDefaultCalValues[ CSC::DMD::keVenus2 ]   = m_dfltVenus2CalRamVals;
	m_mapOfVenusDefaultCalValues[ CSC::DMD::keVenus2R3 ] = m_dfltVenus2R3CalRamVals;
	m_mapOfVenusDefaultCalValues[ CSC::DMD::keVenus3R7 ] = m_dfltVenus3R7CalRamVals;
	m_mapOfVenusDefaultCalValues[ CSC::DMD::keVenus3R8 ] = m_dfltVenus3R7CalRamVals;
    }
}

//-----------------------------------------------------------------------------
//
void
DPIN96FixtureCalLoader::Delay()
{
    /* 4 dummy cycles when switching region */
    writeRegister (dpin96::Page_Omni_All, A_CHAN_REG, dpin96::IC_VPM_SYS_NULL );

    writeRegister ( dpin96::Page_Omni_All, A_SYS_DUMMY, 0x0);
    writeRegister ( dpin96::Page_Omni_All, A_SYS_DUMMY, 0x0);
    writeRegister ( dpin96::Page_Omni_All, A_SYS_DUMMY, 0x0);
    writeRegister ( dpin96::Page_Omni_All, A_SYS_DUMMY, 0x0);
}

//-----------------------------------------------------------------------------
//
void
DPIN96FixtureCalLoader::loadOneTgCalRam( int virtualChnlNum ,
					 csc::UINT32 tg0_CalRamVals[ CAL_RAM_SIZE ],
					 csc::UINT32 tg1_CalRamVals[ CAL_RAM_SIZE ],
					 csc::UINT32 tg2_CalRamVals[ CAL_RAM_SIZE ],
					 csc::UINT32 tg3_CalRamVals[ CAL_RAM_SIZE ] )
{
    Delay();
    writeRegister( dpin96::Page_Omni_All, A_CHAN_REG, virtualChnlNum );
    burstWrite(dpin96::Page_Omni_All, A_TG_CAL_RAM0, S_TG_CAL_RAM0, tg0_CalRamVals );

    Delay();
    writeRegister( dpin96::Page_Omni_All, A_CHAN_REG, virtualChnlNum );
    burstWrite(dpin96::Page_Omni_All, A_TG_CAL_RAM1, S_TG_CAL_RAM1, tg1_CalRamVals );

    Delay();
    writeRegister( dpin96::Page_Omni_All, A_CHAN_REG, virtualChnlNum );
    burstWrite(dpin96::Page_Omni_All, A_TG_CAL_RAM2, S_TG_CAL_RAM2, tg2_CalRamVals );

    Delay();
    writeRegister( dpin96::Page_Omni_All, A_CHAN_REG, virtualChnlNum );
    burstWrite(dpin96::Page_Omni_All, A_TG_CAL_RAM3, S_TG_CAL_RAM3, tg3_CalRamVals );
}

//-----------------------------------------------------------------------------
//
void
DPIN96FixtureCalLoader::init_cal_ram( VenusDieId   venusDieId,
				      unsigned int startChnl,
				      unsigned int endChnl)
{
    assertValidVenusType ( venusDieId );

    csc::UINT32* dfltVenusCalRamVals = m_mapOfVenusDefaultCalValues[ venusDieId.getType ( ) ];
    assert ( 0 != dfltVenusCalRamVals );

    for ( unsigned int chnlNum = startChnl ; chnlNum < endChnl; ++chnlNum ) {
	loadOneTgCalRam( chnlNum,
			 dfltVenusCalRamVals, dfltVenusCalRamVals,
			 dfltVenusCalRamVals, dfltVenusCalRamVals);
    }

    writeRegister ( dpin96::Page_Omni_All, A_CHAN_REG, dpin96::IC_VPM_SYS_NULL );
}

//-----------------------------------------------------------------------------
//
void
DPIN96FixtureCalLoader::initUtilChannelsCalRam( VenusDieId   venusDieId )
{
    unsigned int utilChnlsGroupIdStart = dpin96::IC_VPM_SYS_UTIL;

    init_cal_ram ( venusDieId, utilChnlsGroupIdStart, utilChnlsGroupIdStart + 1 );
}

//-----------------------------------------------------------------------------
//
void
DPIN96FixtureCalLoader::init_vernier_cal_ram( unsigned int startChannel,
					      unsigned int endChannel )
{
  Dpin96VernierCalData calData;

  //get the factory class that is used to manage
  //the calibration IO objects
  CSCCalibrationIOFactory* pCalIOFactory = CSCCalibrationIOFactory::getInterface();

  //get a verniercal IO object
  int const slot(m_pInstInfo->getSlotId());
  Dpin96VernierCalibrationIO* calIO = pCalIOFactory->getVernierCalIO(slot);

  calIO->load(slot, calData);

  //calData.display();

  for( unsigned int i = startChannel; i < endChannel; i++){

      // set the channel we are writting to
      writeRegister( dpin96::Page_Omni_All, A_CHAN_REG, i );

      Dpin96VernierCalData::VernierCodeArray Code;

      calData.getCalData(i,
			 Dpin96VernierCalData::TG_A,
			 Dpin96VernierCalData::DRIVE,
			 Code);

    burstWrite(dpin96::Page_Omni_All, A_TG_A_DRV_VRN_CAL_RAM,
	       S_TG_A_DRV_VRN_CAL_RAM, calData.getCalDataPointer(Code));

    calData.getCalData(i,
                       Dpin96VernierCalData::TG_A,
                       Dpin96VernierCalData::EXPECT,
                       Code);

    burstWrite(dpin96::Page_Omni_All, A_TG_A_EXP_VRN_CAL_RAM,
	       S_TG_A_EXP_VRN_CAL_RAM, calData.getCalDataPointer(Code));

    calData.getCalData(i,
                       Dpin96VernierCalData::TG_B,
                       Dpin96VernierCalData::DRIVE,
                       Code);

    burstWrite(dpin96::Page_Omni_All, A_TG_B_DRV_VRN_CAL_RAM,
	       S_TG_B_DRV_VRN_CAL_RAM, calData.getCalDataPointer(Code));

    calData.getCalData(i,
                       Dpin96VernierCalData::TG_B,
                       Dpin96VernierCalData::EXPECT,
                       Code);
    burstWrite(dpin96::Page_Omni_All, A_TG_B_EXP_VRN_CAL_RAM,
	       S_TG_B_EXP_VRN_CAL_RAM, calData.getCalDataPointer(Code));

    calData.getCalData(i,
                       Dpin96VernierCalData::TG_C,
                       Dpin96VernierCalData::DRIVE,
                       Code);

    burstWrite(dpin96::Page_Omni_All, A_TG_C_DRV_VRN_CAL_RAM,
	       S_TG_C_DRV_VRN_CAL_RAM, calData.getCalDataPointer(Code));

    calData.getCalData(i,
                       Dpin96VernierCalData::TG_C,
                       Dpin96VernierCalData::EXPECT,
                       Code);

    burstWrite(dpin96::Page_Omni_All, A_TG_C_EXP_VRN_CAL_RAM,
	       S_TG_C_EXP_VRN_CAL_RAM, calData.getCalDataPointer(Code));

    calData.getCalData(i,
                       Dpin96VernierCalData::TG_D,
                       Dpin96VernierCalData::DRIVE,
                       Code);


    burstWrite(dpin96::Page_Omni_All, A_TG_D_DRV_VRN_CAL_RAM,
	       S_TG_D_DRV_VRN_CAL_RAM, calData.getCalDataPointer(Code));

    calData.getCalData(i,
                       Dpin96VernierCalData::TG_D,
                       Dpin96VernierCalData::EXPECT,
                       Code);

    burstWrite(dpin96::Page_Omni_All, A_TG_D_EXP_VRN_CAL_RAM,
	       S_TG_D_EXP_VRN_CAL_RAM, calData.getCalDataPointer(Code));

  }

  //memory cleanup all the  IO object
  pCalIOFactory->clear();
  return;

}

//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------
//
void
DPIN96FixtureCalLoader::initUtilChannelsVernierCalRam( )
{
    unsigned int utilChnlsGroupIdStart = dpin96::IC_VPM_SYS_UTIL;

    init_vernier_cal_ram ( utilChnlsGroupIdStart, utilChnlsGroupIdStart + 1 );
}

//-----------------------------------------------------------------------------
//
void
DPIN96FixtureCalLoader::writeRegister( csc::UINT32 pageSelect,
				       csc::UINT32 address,
				       csc::UINT32 data)
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( m_dmdBus );
    reg.write(BI_PAGE, pageSelect);
    reg.write(address, data);
}

//-----------------------------------------------------------------------------
//
void
DPIN96FixtureCalLoader::burstWrite(csc::UINT32 page,
				   csc::UINT32 address,
				   csc::UINT32 nElements,
				   csc::UINT32* pData)
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( m_dmdBus );
    reg.write(BI_PAGE, page);
    Cosmos::ArrayOfInt data((int*) pData, nElements, false);
    // TBD: work-around until Russ provide a new dmaWrite
    //reg.postMemBlkWrite(address, data);
    for(int i(0); i < data.size(); ++i)
        reg.write(address + i*4, data[i]);
}

//-----------------------------------------------------------------------------
//
