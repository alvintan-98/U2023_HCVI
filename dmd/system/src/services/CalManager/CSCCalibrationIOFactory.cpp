//****************************************************************************
//
//   Revision Information:
//
//   $Revision: 3 $
//   $Date: 10/12/05 9:21p $
//   $Author: Hcai $
//
//****************************************************************************
//
//   $Workfile: CSCCalibrationIOFactory.cpp $
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2005
//
//   Version:       1.0
//
//   Date:          Oct, 12, 2005
//
//   Author:        Hanna Cai
//
//   Description:   CSCCalibrationIOFactory manages calibration IO objects
//                  so that the client does not need to know what kind of
//                  persistency that the calibration data is being stored
//                  on or retrieved from
//
//-----------------------------------------------------------------------------
//
//   Change log:
//
//   Date     Rev ID.      Author  Description
//   -------- ----------   ------  --------------------------------------------
//   10/12/05 1.0	   hcai	   Created
//
//=============================================================================

#include <unistd.h>
#include <pwd.h>
#include <sys/types.h>

#include "CSCCalibrationIOFactory.h"
#include "Dpin96VernierCalibrationEEPROMIO.h"
#include "Dpin96VernierCalibrationFileIO.h"

#include "InterconnectCalFileReaderImp.h"
#include "InterconnectCalDefaultImp.h"


#include "InterModuleCalFileReaderImp.h"
#include "InterSlotCalFileReaderImp.h"

#include "Dpin96AcCalNvmImp.h"

using namespace std;
using namespace CSC::DMD::CalManager;

CSCCalibrationIOFactory* CSCCalibrationIOFactory::m_pFactory = 0;
CSCCalibrationIOFactory::CalMode
CSCCalibrationIOFactory::m_calMode = CSCCalibrationIOFactory::NoCal;

CSCCalibrationIOFactory::~CSCCalibrationIOFactory(){
  clear();

  if(m_pFactory != 0){
    delete m_pFactory;
    m_pFactory = 0;
  }
}

CSCCalibrationIOFactory::CSCCalibrationIOFactory(){
  //find the calibration file path
  establishCalFilePath();
}

void
CSCCalibrationIOFactory::establishCalFilePath( ) {

    bool found = false;

    char *p;
    if ( ( p = getenv ( "DMD_CAL_HOME_DIR" ) ) != 0 ) {
	m_CalFilePath = p;
	found = true;
    }

    if ( !found ) {
	formDmdCalFilePath ( m_CalFilePath, true );
	if ( m_CalFilePath.size ( ) != 0 ) found = true;;
    }

    if ( !found ) {
	string userName = "field";
	getUsrHomeDir(userName, m_CalFilePath);
	m_CalFilePath = m_CalFilePath + "/calibration/";
    }
}

void
CSCCalibrationIOFactory::formDmdCalFilePath ( std::string& calDir,
					      bool checkIfReadable ) {
    std::string dmdBaseDir ( getenv ( "DMD" ) );
    string calDirSubDir ( "/cal/" );

    if ( 0 != getenv ("DMD") ) {
	calDir = dmdBaseDir + calDirSubDir;
	char hostName[ 100 ];
	gethostname ( hostName, 100 );
	calDir = calDir + hostName;
	calDir = calDir + "/";

	if ( checkIfReadable && access ( calDir.c_str( ) , R_OK ) != 0 ) {
	    calDir.clear ( );
	}
    }
}

const std::string&
CSCCalibrationIOFactory::getCalFilePath() {
    return m_CalFilePath;
}

void
CSCCalibrationIOFactory::clear(){
  LISTOFVERNIERCALIO::iterator pos;

  for(pos = m_ListOfVernierCalIO.begin();
      pos != m_ListOfVernierCalIO.end();
      ++pos){
    (*pos)->clear();
    delete (*pos);
  }
  m_ListOfVernierCalIO.clear();
}


CSCCalibrationIOFactory*
CSCCalibrationIOFactory::getInterface(){
  if(m_pFactory == 0){
    m_pFactory = new CSCCalibrationIOFactory();
  }

  return m_pFactory;
}

Dpin96VernierCalibrationIO*
CSCCalibrationIOFactory::getVernierCalIO(unsigned int slot)
{
  string filePath; //The calibration file path
  string str1;
  string str2 ;
  if ( getenv("ADC_VERNIER_CAL_EXPERIMENT") )
	  str1 = getenv("ADC_VERNIER_CAL_EXPERIMENT");
  else str1 = "false" ;
  str2 = "true" ;
  if (str1 == str2 ) {
	  cout << "Forcing a vernier Cal File" << endl ;
	  Dpin96VernierCalibrationFileIO* pFile = new Dpin96VernierCalibrationFileIO( m_CalFilePath );
	  m_ListOfVernierCalIO.push_back(pFile);
	  return pFile;
  }
  else {
	  //check to see if there is valid data in the EEPROM
	  Dpin96VernierCalibrationEEPROMIO* pEEPROMIO = new Dpin96VernierCalibrationEEPROMIO();
	  if(pEEPROMIO->isCalValid(slot)){
	    //data is valid in the EEPROM
	    //return the EEPROM IO
	    //add the object to the list
	    m_ListOfVernierCalIO.push_back(pEEPROMIO);
	    return pEEPROMIO;
	  }else{
	    delete pEEPROMIO;
	    Dpin96VernierCalibrationFileIO* pFile = new Dpin96VernierCalibrationFileIO( m_CalFilePath );
	    m_ListOfVernierCalIO.push_back(pFile);
	    return pFile;
	  }
  }
}

InterconnectCalReader*
CSCCalibrationIOFactory::getInterconnectCalReader ( )
{
    char *pEnv = getenv ( "DMD_INTERCONNECT_CAL_FILE" );

    std::string interconnectCalFile = (pEnv == 0 ? "InterconnectCal.xml" : pEnv);
    std::string calFileNameWithPath = m_CalFilePath + interconnectCalFile;

    if ((m_calMode != InterconnectCal)
        && access ( calFileNameWithPath.c_str ( ) , F_OK ) == 0 ) {
	return new InterconnectCalFileReaderImp ( calFileNameWithPath );
    } else {
	return new InterconnectCalDefaultImp ( );
    }
}

Dpin96AcCalReader* CSCCalibrationIOFactory::getDpin96AcCalReader(int slot,
						Dpin96AcCalNvmContainer& dpin96AcCALNvmContainer,
						CSC::DMD::teVenusType    venusType )
{
    Dpin96AcCalReader* acCalReader = 0;
    acCalReader = new Dpin96AcCalNvmImp(slot, dpin96AcCALNvmContainer);
    return acCalReader;
}


CSC::DMD::CalManager::InterModuleCalReader*
CSCCalibrationIOFactory::getModuleCalReader (  )
{
    stringstream ostrStrem;

    char* pEnv = getenv ( "DMD_DPIN96_MODULE_CAL_FILE" );

    if ( 0 == pEnv ) {
	ostrStrem << getCalFilePath ( )
		  << "InterModuleCal.xml";
    } else {
	ostrStrem << pEnv;
    }

    std::string calFileName (  ostrStrem.str ( ) );

    return new InterModuleCalFileReaderImp ( calFileName );
}

CSC::DMD::CalManager::InterSlotCalReader*
CSCCalibrationIOFactory::getSlotCalReader (  )
{
    stringstream ostrStrem;

    char* pEnv = getenv ( "DMD_DPIN96_SLOT_CAL_FILE" );

    if ( 0 == pEnv ) {
	ostrStrem << getCalFilePath ( )
		  << "InterSlotCal.xml";
    } else {
	ostrStrem << pEnv;
    }

    std::string calFileName (  ostrStrem.str ( ) );

    return new InterSlotCalFileReaderImp ( calFileName );
}
