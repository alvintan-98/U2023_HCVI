//****************************************************************************
//
//   Revision Information:
//
//   $Revision: 3 $
//   $Date: 3/06/03 9:21p $
//   $Author: Hcai $
//
//****************************************************************************
//
//   $Workfile: Dpin96VernierCalibrationFileIO.cpp $
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2005
//
//   Version:       1.0
//
//   Date:          Sep, 13, 2005
//
//   Author:        Hanna Cai
//
//   Description:   Dpin96VernierCalibrationFileIO manages the calibration 
//                  data persistency via calibration file
//
//-----------------------------------------------------------------------------
//
//   Change log:
//
//   Date     Rev ID.      Author  Description
//   -------- ----------   ------  --------------------------------------------
//   09/13/05 1.0	   hcai	   Created
//   05/06/07 whatever	   Ovi	   Allowed for a atructue of xml file in which
// 				   all drive TGs have their cal numbers listed first
// 				   followed by all expect TGs' cal data.
// 				   The algorithm had assumed both drive and then expect
// 				   data listed for each TG.
// 				   The new algoriothm was tested to allow both structures.
// 				   The new vernier cal produces cal data in this new
// 				   format...
//
//=============================================================================
// to get the directory of a user
#include <unistd.h>
#include <sstream>

#include <xercesc/dom/DOM.hpp>
#include <xercesc/dom/DOMImplementation.hpp>
#include <xercesc/dom/DOMImplementationLS.hpp>
#include "CmdDataModel/XStrUtil.h"

#include "Dpin96VernierCalibrationFileIO.h"
using namespace std;
using namespace CSC::DMD::CalManager;


Dpin96VernierCalibrationFileIO::Dpin96VernierCalibrationFileIO(const std::string& calFilePath){
  m_pFileReader = new CSCXmlFileReader();
  m_errReporter = new DOMTreeErrorReporter(); 
  m_sCalFilePath = calFilePath;
}

Dpin96VernierCalibrationFileIO::Dpin96VernierCalibrationFileIO(){
  m_pFileReader = new CSCXmlFileReader();
  m_errReporter = new DOMTreeErrorReporter(); 
  m_sCalFilePath = "./";
}


Dpin96VernierCalibrationFileIO::~Dpin96VernierCalibrationFileIO(){
  clear();
}

void
Dpin96VernierCalibrationFileIO::clear(){
  if(m_pFileReader != 0 ){
    delete m_pFileReader;
    m_pFileReader = 0;
  }

  if(m_errReporter != 0 ){
    delete m_errReporter;
    m_errReporter = 0;
  }
}

void Dpin96VernierCalibrationFileIO::load(unsigned int slot, Dpin96VernierCalData &calData)
{
  vector<csc::UINT32> VernierCodes;
  VernierCodes.reserve(VernierCodePerTG);
  unsigned int channelNum;
 
  ostringstream ostrStr;

  ostrStr << m_sCalFilePath << "Dpin96VerCal_S_" << slot << ".xml";
  string calFileName = ostrStr.str();
  //cout << "The Vernier file name is \"" << calFileName << "\"" << endl;
  //first have to verify where the cal file comes from
  //a standard name for it?

  //look for the cal files

  //check to see if it is accessible
  if ( access ( calFileName.c_str( ) , R_OK ) != 0 ) {
    //throw an exception here
    // cout << calFileName << " inaccessible!" << endl;
    // cout << "Loading default values..." << endl;
	// Ovi Chitayat - 5/19/2010, SPR 128148 - Diamond no longer loads or uses
	//vernier cal data from files. this can safely be commented out.
	//trying to disable ::load from being called may disrupt other logic...
    return;
  }

  //if accessible, parse it
  DOMDocument *doc = m_pFileReader->parseXmlFile ( calFileName, m_errReporter );
  
  //check to see if there is an error in the parsing
  if(m_errReporter->getSawErrors()){
    //saw error,  what should we do? 
    cout << calFileName << " parsing error!" << endl;
    return;   
  }
  
  //no parsing errors continue
  DOMElement* rootElement = doc->getDocumentElement();
  
  //verify that the root element is of dpin96 vernier cal type
  string fileType;
  m_pFileReader->getElementTagName ( rootElement, fileType );
  if ( "Dpin96VerCal" != fileType ) {
    //not expect file should we throw an exception
    cout << calFileName << " is not a Dpin96 Vernier cal file." << endl;
    return;   
  }
  //get the element of VerCal
  DOMNodeList* VerCalElements = doc->getElementsByTagName ( X("VerCal") );
  DOMElement* VerCalElement = dynamic_cast<DOMElement*>(VerCalElements->item(0));
  DOMNodeList* channelElements = VerCalElement->getElementsByTagName( X("Channel"));
  XMLSize_t numOfChnls = channelElements->getLength ( );
  for ( XMLSize_t chanIndex = 0 ; chanIndex < numOfChnls; ++chanIndex ) {
    //get each channel's data
    DOMElement* channelElement = dynamic_cast<DOMElement*>(channelElements->item(chanIndex));
    channelNum = XMLString::parseInt(channelElement->getAttribute ( X("number") ));
    //get the list of  TG's
    DOMNodeList* TGElements = channelElement->getElementsByTagName( X("Tg"));
    XMLSize_t numOfTGs = TGElements ->getLength ( );
    for( XMLSize_t TGIndex = 0; TGIndex < numOfTGs; ++TGIndex){
      //get each Tg's data
      DOMElement* TGElement = dynamic_cast<DOMElement*>(TGElements->item(TGIndex));
      //get the drive element of that TG
      DOMNodeList* driveElements = TGElement->getElementsByTagName( X("Drive"));
      DOMNode* driveElement = driveElements->item(0);
      if ( driveElement ) { //if drive side's data is present
	      string driveVernierCodes = Str(driveElement->getFirstChild()->getNodeValue());
	      stringToVernierCodes(driveVernierCodes, VernierCodes);
	      //all done save the array of vernier code into the Cal data structure
	      calData.setCalData(channelNum, 
				 static_cast<Dpin96VernierCalData::TEGNUM>(TGIndex), 
				 Dpin96VernierCalData::DRIVE, 
				 VernierCodes);
      }
      DOMNodeList* expectElements = TGElement->getElementsByTagName( X("Expect"));
      DOMNode* expectElement = expectElements->item(0);
      if (expectElement) { //if expect side's data is present
	      string expectVernierCodes = Str(expectElement->getFirstChild()->getNodeValue());
	      stringToVernierCodes(expectVernierCodes, VernierCodes);
	     //all done save the array of vernier code into the Cal data structure
	      calData.setCalData(channelNum, 
				 static_cast<Dpin96VernierCalData::TEGNUM>(TGIndex), 
				 Dpin96VernierCalData::EXPECT, 
				 VernierCodes);
      }
    }
  }
}

void 
Dpin96VernierCalibrationFileIO::stringToVernierCodes(const string& stringCode, 
                                                     Dpin96VernierCalData::VernierCodeArray& VernierCodes) const {
  unsigned int i;
  csc::UINT32 code;
  VernierCodes.clear();
  //get string read in as numerical values
  istringstream is(stringCode);
  //cout << "VernierCodes: ";
  for(i = 0; i < VernierCodePerTG; i++){
    is >> hex >> code;
    VernierCodes.push_back(code);
    //cout << VernierCodes[i] << " ";
  }
  //cout << endl;  
}

void
Dpin96VernierCalibrationFileIO::unload(unsigned int slot, const Dpin96VernierCalData &calData)
{
}
