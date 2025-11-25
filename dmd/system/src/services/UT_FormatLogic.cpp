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
//   $Workfile: UT_FormatLogic.cpp $
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2006
//
//   Version:       1.0
//
//   Date:          Mar, 01, 2006
//
//   Author:        Hanna Cai
//
//   Description:   This unit test is created to test out the correctness of
//                  the format logic class and the format logic RAM functionality
//
//-----------------------------------------------------------------------------
//
//   Change log:
//
//   Date     Rev ID.      Author  Description
//   -------- ----------   ------  --------------------------------------------
//   03/01/06 1.0	   hcai	   Created
//
//=============================================================================


//<unitTestName> UT_FormatLogic </unitTestName>
//<unitTestFiles> CSCFormatLogic.h
//CSCFormatLogic.cpp 
//CSCFormatLogicRAM.h
//CSCFormatLogicRAM.cpp
//</unitTestFiles>
#include <stdio.h>
#include <iostream>
#include <string>
#include <bitset>
#include <fstream>
#include "CSCBasicTypes.h"
#include "CSCFormatLogic.h"
#include "CSCFormatLogicRAM.h"
#include "CSCFormatLogicManager.h"
#include "OutputImpl.h"
#include "CErrorException.h"
#include "XMLSerializer.h"
#include "OutputImpl.h"
#include "CSCStreamHandler.h"

using namespace std;
using namespace csc;

const int pass = 0;
const int fail = 1;
const string _GOLDENLOGFILE  = "/tools/unitTestSupportFiles/Timing/UT_FormatLogic/utFormatLogic.log.golden";
const string _LOGFILE        = "/tools/unitTestSupportFiles/Timing/UT_FormatLogic/utFormatLogic.log";
const string _OUTPUTFILE1    = "/tools/unitTestSupportFiles/Timing/UT_FormatLogic/utFormatLogic.out1";
const string _OUTPUTFILE2    = "/tools/unitTestSupportFiles/Timing/UT_FormatLogic/utFormatLogic.out2";
const string _RTO1Path       = "/tools/unitTestSupportFiles/Timing/UT_FormatLogic/RTO1Path";
const string _RTO2Path       = "/tools/unitTestSupportFiles/Timing/UT_FormatLogic/RTO2Path";
const string _RTOLPath       = "/tools/unitTestSupportFiles/Timing/UT_FormatLogic/RTOLPath";



//golden file to compare the legacy init format logic ram to
//const string INIT_FMT_LGC_FILE = "/tools/unitTestSupportFiles/INIT_FMT_LGC";
//const string INIT_FMT_LGC_FILE_GOLDEN = "/tools/unitTestSupportFiles/INIT_FMT_LGC.golden";
//const string FMT_SWITCH_FILE = "/tools/unitTestSupportFiles/FMT_SWITCH_FILE";
//const string FMT_SWITCH_FILE_GOLDEN = "/tools/unitTestSupportFiles/FMT_SWITCH_FILE.golden";
void testCSCFormatLogicManager(int& status, fstream& logs){
  CSCFormatLogicManager* pManager = CSCFormatLogicManager::getInstance();
  CSCFormatLogic* pFormat;
  string errorStr;

  logs << "testCSCFormatLogicManager() begin..." << endl;
  //output the content of the manager
  logs << "Displaying the content of the Format Logic Manager..." << endl;
  logs << *pManager << endl;

  //try some combination of events
  //"DHLP" invalid event sequence
  if((pFormat = pManager->getFormat("DHLP")) != 0){
    errorStr = "CSCFormatLogicManager::getFormat should not find the valid event sequence ";
    errorStr +=  "\"DHLP\"";
    throw domain_error(errorStr);
  }
  
  //"DDUD"  should get "DU"
  if((pFormat = pManager->getFormat("DDUD")) == 0){
    errorStr = "CSCFormatLogicManager::getFormat cannot find valid event sequence ";
    errorStr +=  "\"DDUD\"";
    throw domain_error(errorStr);
  }

  if(pFormat->getName() != "DU"){
    errorStr = "CSCFormatLogicManager::getFormat did not return the correct format for ";
    errorStr +=  "\"DDUD\"";   
    throw domain_error(errorStr);
  }

  delete pFormat;
  //"XXHL"  should get "HLX"  
  if((pFormat = pManager->getFormat("XXHL")) == 0){
    errorStr = "CSCFormatLogicManager::getFormat cannot find valid event sequence ";
    errorStr +=  "\"XXHL\"";
    throw domain_error(errorStr);
  }
  
  if(pFormat->getName() != "HLX"){
    errorStr = "CSCFormatLogicManager::getFormat did not return the correct format for ";
    errorStr +=  "\"XXHL\"";   
    throw domain_error(errorStr);
  }
  
  delete pFormat;
  
  //"XHOX"  should get "HOX"
  if((pFormat = pManager->getFormat("XHOX")) == 0){
    errorStr = "CSCFormatLogicManager::getFormat cannot find valid event sequence ";
    errorStr +=  "\"XHOX\"";
    throw domain_error(errorStr);
  }
  
  if(pFormat->getName() != "HOX"){
    errorStr = "CSCFormatLogicManager::getFormat did not return the correct format for ";
    errorStr +=  "\"XHOX\"";   
    throw domain_error(errorStr);
  }
  
  delete pFormat;
  
  //"DUZZ"  should get "DUZ"
  if((pFormat = pManager->getFormat("DUZZ")) == 0){
    errorStr = "CSCFormatLogicManager::getFormat cannot find valid event sequence ";
    errorStr +=  "\"DUZZ\"";
    throw domain_error(errorStr);
  }

  if(pFormat->getName() != "DUZ"){
    errorStr = "CSCFormatLogicManager::getFormat did not return the correct format for ";
    errorStr +=  "\"DUZZ\"";   
    throw domain_error(errorStr);
  }

  delete pFormat;

  //"ZUDZ"  should get "DUZ"
  if((pFormat = pManager->getFormat("ZUDZ")) == 0){
    errorStr = "CSCFormatLogicManager::getFormat cannot find valid event sequence ";
    errorStr +=  "\"ZUDZ\"";
    throw domain_error(errorStr);
  }

  if(pFormat->getName() != "DUZ"){
    errorStr = "CSCFormatLogicManager::getFormat did not return the correct format for ";
    errorStr +=  "\"ZUDZ\"";   
    throw domain_error(errorStr);
  }
  
  delete pFormat;

  //"ZZDUPPDZP"  should get "DPUZ"
  if((pFormat = pManager->getFormat("ZZDUPPDZP")) == 0){
    errorStr = "CSCFormatLogicManager::getFormat cannot find valid event sequence ";
    errorStr +=  "\"ZZDUPPDZP\"";
    throw domain_error(errorStr);
  }
  
  if(pFormat->getName() != "DPUZ"){
    errorStr = "CSCFormatLogicManager::getFormat did not return the correct format for ";
    errorStr +=  "\"ZZDUPPDZP\"";   
    throw domain_error(errorStr);
  }

  delete pFormat;
}

void testCSCFormatLogic(int& status, fstream& logs){
  CSCFormatLogic* pFormat;
  CSCFormatLogic::UPDATEPORTDATA dataFixList;
  CSCFormatLogicManager* pManager = CSCFormatLogicManager::getInstance();
  vector<char> bitChars;
  string errorStr;
  string Diamond_ENV = getenv("DMD");
  string OUTPUTFILE1 = Diamond_ENV + _OUTPUTFILE1;
  string OUTPUTFILE2 = Diamond_ENV + _OUTPUTFILE2;
  //USING XMLSERIALIZER FOR DATA
  XMLSerializer serializer;
  DOMDocument *doc;
  DOMElement* rootElem;
  char buf[1000];
  logs << "testCSCFormatLogic() begin..." << endl;
  logs << "Retrieving the Format Logic for \"DPUZ\"..." << endl;
  pFormat = pManager->getFormat("DPUZ");
  logs << "Retrieving the bits for Each event:" << endl;
  if(!pFormat->getVectorBits('D', bitChars)){
    assert(0);
  }
  assert(bitChars.size() == CSCFormatLogic::NUMDATAPORTS);
  logs << "D ===> " << bitChars[0] << bitChars[1] << bitChars[2] << endl;
  if(!pFormat->getVectorBits('P', bitChars)){
    assert(0);
  }
  assert(bitChars.size() == CSCFormatLogic::NUMDATAPORTS);  
  logs << "P ===> " << bitChars[0] << bitChars[1] << bitChars[2] << endl;
  if(!pFormat->getVectorBits('U', bitChars)){
    assert(0);
  }
  assert(bitChars.size() == CSCFormatLogic::NUMDATAPORTS);
  logs << "U ===> " << bitChars[0] << bitChars[1] << bitChars[2] << endl;
  if(!pFormat->getVectorBits('Z', bitChars)){
    assert(0);
  }
  assert(bitChars.size() == CSCFormatLogic::NUMDATAPORTS);
  logs << "Z ===> " << bitChars[0] << bitChars[1] << bitChars[2] << endl;
  
  //use the first data port
  //dataPort.push_back(CSCFormatLogic::Sel_LV_M);
  //NOTE: before fixDataPorts() is called, the ram0 and ram1 data
  //of the format reads all 0s, an actual data port has to be assigned 
  //to the D0 or D1 values.
  dataFixList.push_back(make_pair(CSCFormatLogic::Sel_LV_M, false));
  dataFixList.push_back(make_pair(CSCFormatLogic::Sel_LV_O, false));
  pFormat->fixDataPorts(dataFixList);
  logs << "After fixing dataports, \"DPUZ\" reads..." << endl;
  logs << *pFormat << endl;

  //check out the data packing and unpacking
  logs << "Writing data to output file..." << endl;

  serializer.createDocument();
  doc = serializer.getDocument();
  rootElem = doc->getDocumentElement();
  pFormat->marshal(doc, rootElem, 0); 
  serializer.save(OUTPUTFILE1.c_str());  

  //#if 0
  logs << "Reading data from output file..." << endl;
  //USING XMLSERIALIZER FOR DATA
  serializer.load(OUTPUTFILE1.c_str());
  doc = serializer.getDocument();
  if (doc){
    rootElem = doc->getDocumentElement();
    if(rootElem == 0){
      CSCErrorInvalidFileFormat e("");
      e.setFormattedMessage(e.getFormat(), 
                            OUTPUTFILE1.c_str(),
                            "Cannot find the XML root element");
      THROW_FORMAT(e);
    }
    float fileVer = 1.0;
    pFormat->clear();
    pFormat->unmarshal(rootElem, fileVer, 0);
  }

  //#if 0
  logs << "Writing data to another output file..." << endl;
  //USING XMLSERIALIZER FOR DATA
  serializer.createDocument();
  doc = serializer.getDocument();
  rootElem = doc->getDocumentElement();
  pFormat->marshal(doc, rootElem, 0); 
  serializer.save(OUTPUTFILE2.c_str());  
  
  //#if 0
  //compare the two output files
  sprintf(buf, "diff %s %s", OUTPUTFILE1.c_str(), OUTPUTFILE2.c_str());
  if(system(buf) != 0){
    //files are different
    errorStr = "output files \"" + OUTPUTFILE1 + "\" and \"" + OUTPUTFILE2 + "\" are different!";
    throw domain_error(errorStr);
  }
  //#endif

  logs << "Output files are the same ... data marshaling verified!" << endl;

  //need to manage the format object memory as the manager creates a new
  //object, a copy of the one in the table.
  delete pFormat;
}

void testCSCFormatLogicRAM(int& status, fstream& logs){
  CSCFormatLogic* pFormat;
  CSCFormatLogic::UPDATEPORTDATA dataFixList;
  CSCFormatLogicManager* pManager = CSCFormatLogicManager::getInstance();
  CSCFormatLogicRAM* pRAM = CSCFormatLogicRAM::getInstance();
  unsigned long position, tmpPosition;
  string errorStr;
  CSCFormatLogic::CalValueType hi;
  CSCFormatLogic::CalValueType low;
  CSCFormatLogic::CalValueType hi_RAM;
  CSCFormatLogic::CalValueType low_RAM;
  map < unsigned char, unsigned char > updateList;
  map < unsigned char, unsigned char >::iterator updateIter;
  string Diamond_ENV = getenv("DMD");
  string RTO1Path = Diamond_ENV + _RTO1Path;
  string RTO2Path = Diamond_ENV + _RTO2Path;
  string RTOLPath = Diamond_ENV + _RTOLPath;
  string formatLogicFile1 = RTO1Path + FORMATLOGICFILE;
  string formatLogicFile2 = RTO2Path + FORMATLOGICFILE;
  string RTOLFile         = RTOLPath + FORMATLOGICFILE;
  char buf[1000];

  logs << "testCSCFormatLogicRAM() begin..." << endl;
  
  //first check the empty() function
  if(!pRAM->empty()){
    throw domain_error("RAM not initially empty!");
  }
  //loading the RAM with formats
  //"U"
  pFormat = pManager->getFormat("UUUU");
  if(!pRAM->addFmtLogic(pFormat, position)){
    throw domain_error("RAM space ran out unexpectedly!");
  }
  if(pRAM->getFmtLogic(position) != pFormat){
    errorStr = "CSCFormatLogicRAM::addFmtLogic() and CSCFormatLogicRAM::getFmtLogic() does not match!";
    throw domain_error(errorStr);
  }
  pRAM->getCalValType(position, hi_RAM, low_RAM);
  pFormat->getCalValType(hi, low);
  if((hi != hi_RAM) || (low != low_RAM)){
    throw domain_error("CSCFormatLogicRAM::getCalValType() is nto working the way it should!");
  }
  
  //"DU"
  pFormat = pManager->getFormat("DUUUU");
  dataFixList.push_back(make_pair(CSCFormatLogic::Sel_LV_M, false));
  pFormat->fixDataPorts(dataFixList);
  dataFixList.clear();
  //pFormat->fixDataPortName(CSCFormatLogic::Sel_LV_M, false); 
  if(!pRAM->addFmtLogic(pFormat, position)){
    throw domain_error("RAM space ran out unexpectedly!");
  }
  if(pRAM->getFmtLogic(position) != pFormat){
    errorStr = "CSCFormatLogicRAM::addFmtLogic() and CSCFormatLogicRAM::getFmtLogic() does not match!";
    throw domain_error(errorStr);
  }

  tmpPosition = position;
  pFormat = pManager->getFormat("DUUUU");
  dataFixList.push_back(make_pair(CSCFormatLogic::Sel_LV_M, false));
  pFormat->fixDataPorts(dataFixList);
  dataFixList.clear();
  //pFormat->fixDataPortName(CSCFormatLogic::Sel_LV_M, false); 
  if(!pRAM->addFmtLogic(pFormat, position)){
    throw domain_error("RAM space ran out unexpectedly!");
  }
  if(tmpPosition != position){
    errorStr = "CSCFormatLogicRAM::addFmtLogic() does not add redundant format logic correctly";
    throw domain_error(errorStr);
  }

  pFormat = pManager->getFormat("DUUUU");
  dataFixList.push_back(make_pair(CSCFormatLogic::Sel_LV_O, false));
  pFormat->fixDataPorts(dataFixList);
  dataFixList.clear();
  //pFormat->fixDataPortName(CSCFormatLogic::Sel_LV_O, false); 
  if(!pRAM->addFmtLogic(pFormat, position)){
    throw domain_error("RAM space ran out unexpectedly!");
  }
  if(pRAM->getFmtLogic(position) != pFormat){
    errorStr = "CSCFormatLogicRAM::addFmtLogic() and CSCFormatLogicRAM::getFmtLogic() does not match!";
    throw domain_error(errorStr);
  }

  pFormat = pManager->getFormat("DUUUU");
  dataFixList.push_back(make_pair(CSCFormatLogic::Sel_LV_M, true));
  pFormat->fixDataPorts(dataFixList);
  dataFixList.clear();
  //pFormat->fixDataPortName(CSCFormatLogic::Sel_LV_M, true); 
  if(!pRAM->addFmtLogic(pFormat, position)){
    throw domain_error("RAM space ran out unexpectedly!");
  }
  if(pRAM->getFmtLogic(position) != pFormat){
    errorStr = "CSCFormatLogicRAM::addFmtLogic() and CSCFormatLogicRAM::getFmtLogic() does not match!";
    throw domain_error(errorStr);
  }

  //"UZ"
  pFormat = pManager->getFormat("ZZZUUUU");
  dataFixList.push_back(make_pair(CSCFormatLogic::Sel_LV_N, false));
  pFormat->fixDataPorts(dataFixList);
  dataFixList.clear();
  //pFormat->fixDataPortName(CSCFormatLogic::Sel_LV_N, true); 
  if(!pRAM->addFmtLogic(pFormat, position)){
    throw domain_error("RAM space ran out unexpectedly!");
  }
  if(pRAM->getFmtLogic(position) != pFormat){
    errorStr = "CSCFormatLogicRAM::addFmtLogic() and CSCFormatLogicRAM::getFmtLogic() does not match!";
    throw domain_error(errorStr);
  }

  //"PZ"
  pFormat = pManager->getFormat("PZZZ");
  dataFixList.push_back(make_pair(CSCFormatLogic::Sel_LV_O, false));
  pFormat->fixDataPorts(dataFixList);
  dataFixList.clear();
  //pFormat->fixDataPortName(CSCFormatLogic::Sel_LV_O, true); 
  if(!pRAM->addFmtLogic(pFormat, position)){
    throw domain_error("RAM space ran out unexpectedly!");
  }
  if(pRAM->getFmtLogic(position) != pFormat){
    errorStr = "CSCFormatLogicRAM::addFmtLogic() and CSCFormatLogicRAM::getFmtLogic() does not match!";
    throw domain_error(errorStr);
  }

  //"DUZ"
  pFormat = pManager->getFormat("ZDUZ");
  dataFixList.push_back(make_pair(CSCFormatLogic::Sel_LV_N, true));
  dataFixList.push_back(make_pair(CSCFormatLogic::Sel_LV_O, true));
  pFormat->fixDataPorts(dataFixList);
  dataFixList.clear();
  //pFormat->fixDataPortName(CSCFormatLogic::Sel_LV_N, true); 
  //pFormat->fixDataPortName(CSCFormatLogic::Sel_LV_O, true); 
  if(!pRAM->addFmtLogic(pFormat, position)){
    throw domain_error("RAM space ran out unexpectedly!");
  }
  if(pRAM->getFmtLogic(position) != pFormat){
    errorStr = "CSCFormatLogicRAM::addFmtLogic() and CSCFormatLogicRAM::getFmtLogic() does not match!";
    throw domain_error(errorStr);
  }

  //"DPZ"
  pFormat = pManager->getFormat("DDPPZZ");
  dataFixList.push_back(make_pair(CSCFormatLogic::Sel_LV_M, false));
  dataFixList.push_back(make_pair(CSCFormatLogic::Sel_LV_O, false));
  pFormat->fixDataPorts(dataFixList);
  dataFixList.clear();
  //pFormat->fixDataPortName(CSCFormatLogic::Sel_LV_M, false); 
  //pFormat->fixDataPortName(CSCFormatLogic::Sel_LV_O, false); 
  if(!pRAM->addFmtLogic(pFormat, position)){
    throw domain_error("RAM space ran out unexpectedly!");
  }
  if(pRAM->getFmtLogic(position) != pFormat){
    errorStr = "CSCFormatLogicRAM::addFmtLogic() and CSCFormatLogicRAM::getFmtLogic() does not match!";
    throw domain_error(errorStr);
  }

  //"MUZ"
  pFormat = pManager->getFormat("MUZ");
  dataFixList.push_back(make_pair(CSCFormatLogic::Sel_LV_M, true));
  dataFixList.push_back(make_pair(CSCFormatLogic::Sel_LV_N, true));
  pFormat->fixDataPorts(dataFixList);
  dataFixList.clear();
  //pFormat->fixDataPortName(CSCFormatLogic::Sel_LV_M, true); 
  //pFormat->fixDataPortName(CSCFormatLogic::Sel_LV_N, true); 
  if(!pRAM->addFmtLogic(pFormat, position)){
    throw domain_error("RAM space ran out unexpectedly!");
  }
  if(pRAM->getFmtLogic(position) != pFormat){
    errorStr = "CSCFormatLogicRAM::addFmtLogic() and CSCFormatLogicRAM::getFmtLogic() does not match!";
    throw domain_error(errorStr);
  }

  //"DUPZ"
  pFormat = pManager->getFormat("DDUPPZZ");
  dataFixList.push_back(make_pair(CSCFormatLogic::Sel_LV_N, false));
  dataFixList.push_back(make_pair(CSCFormatLogic::Sel_LV_O, false));
  pFormat->fixDataPorts(dataFixList);
  dataFixList.clear();
  //pFormat->fixDataPortName(CSCFormatLogic::Sel_LV_N, false); 
  //pFormat->fixDataPortName(CSCFormatLogic::Sel_LV_O, false); 
  if(!pRAM->addFmtLogic(pFormat, position)){
    throw domain_error("RAM space ran out unexpectedly!");
  }
  if(pRAM->getFmtLogic(position) != pFormat){
    errorStr = "CSCFormatLogicRAM::addFmtLogic() and CSCFormatLogicRAM::getFmtLogic() does not match!";
    throw domain_error(errorStr);
  }

  //"T"
  pFormat = pManager->getFormat("TTTT");
  if(!pRAM->addFmtLogic(pFormat, position)){
    throw domain_error("RAM space ran out unexpectedly!");
  }
  if(pRAM->getFmtLogic(position) != pFormat){
    errorStr = "CSCFormatLogicRAM::addFmtLogic() and CSCFormatLogicRAM::getFmtLogic() does not match!";
    throw domain_error(errorStr);
  }

  //"HO"
  pFormat = pManager->getFormat("HHOO");
  dataFixList.push_back(make_pair(CSCFormatLogic::Sel_LV_N, false));
  pFormat->fixDataPorts(dataFixList);
  dataFixList.clear();
  //pFormat->fixDataPortName(CSCFormatLogic::Sel_LV_N, false); 
  if(!pRAM->addFmtLogic(pFormat, position)){
    throw domain_error("RAM space ran out unexpectedly!");
  }
  if(pRAM->getFmtLogic(position) != pFormat){
    errorStr = "CSCFormatLogicRAM::addFmtLogic() and CSCFormatLogicRAM::getFmtLogic() does not match!";
    throw domain_error(errorStr);
  }

  //"OV"
  pFormat = pManager->getFormat("OV");
  dataFixList.push_back(make_pair(CSCFormatLogic::Sel_LV_M, true));
  pFormat->fixDataPorts(dataFixList);
  dataFixList.clear();
  //pFormat->fixDataPortName(CSCFormatLogic::Sel_LV_M, true); 
  if(!pRAM->addFmtLogic(pFormat, position)){
    throw domain_error("RAM space ran out unexpectedly!");
  }
  if(pRAM->getFmtLogic(position) != pFormat){
    errorStr = "CSCFormatLogicRAM::addFmtLogic() and CSCFormatLogicRAM::getFmtLogic() does not match!";
    throw domain_error(errorStr);
  }

  //"HOX"
  pFormat = pManager->getFormat("XHXOX");
  dataFixList.push_back(make_pair(CSCFormatLogic::Sel_LV_M, false));
  dataFixList.push_back(make_pair(CSCFormatLogic::Sel_LV_O, false));
  pFormat->fixDataPorts(dataFixList);
  dataFixList.clear();
  //pFormat->fixDataPortName(CSCFormatLogic::Sel_LV_M, false); 
  //pFormat->fixDataPortName(CSCFormatLogic::Sel_LV_O, false); 
  if(!pRAM->addFmtLogic(pFormat, position)){
    throw domain_error("RAM space ran out unexpectedly!");
  }
  if(pRAM->getFmtLogic(position) != pFormat){
    errorStr = "CSCFormatLogicRAM::addFmtLogic() and CSCFormatLogicRAM::getFmtLogic() does not match!";
    throw domain_error(errorStr);
  }

  //"LTV"
  pFormat = pManager->getFormat("LTV");
  dataFixList.push_back(make_pair(CSCFormatLogic::Sel_LV_M, true));
  dataFixList.push_back(make_pair(CSCFormatLogic::Sel_LV_N, true));
  pFormat->fixDataPorts(dataFixList);
  dataFixList.clear();
  //pFormat->fixDataPortName(CSCFormatLogic::Sel_LV_M, true); 
  //pFormat->fixDataPortName(CSCFormatLogic::Sel_LV_N, true); 
  if(!pRAM->addFmtLogic(pFormat, position)){
    throw domain_error("RAM space ran out unexpectedly!");
  }
  if(pRAM->getFmtLogic(position) != pFormat){
    errorStr = "CSCFormatLogicRAM::addFmtLogic() and CSCFormatLogicRAM::getFmtLogic() does not match!";
    throw domain_error(errorStr);
  }

  //"HLTX"
  pFormat = pManager->getFormat("HXLTX");
  dataFixList.push_back(make_pair(CSCFormatLogic::Sel_LV_M, false));
  dataFixList.push_back(make_pair(CSCFormatLogic::Sel_LV_N, true));
  dataFixList.push_back(make_pair(CSCFormatLogic::Sel_LV_O, false));
  pFormat->fixDataPorts(dataFixList);
  dataFixList.clear();
  //pFormat->fixDataPortName(CSCFormatLogic::Sel_LV_M, false); 
  //pFormat->fixDataPortName(CSCFormatLogic::Sel_LV_N, true); 
  //pFormat->fixDataPortName(CSCFormatLogic::Sel_LV_O, false); 
  if(!pRAM->addFmtLogic(pFormat, position)){
    throw domain_error("RAM space ran out unexpectedly!");
  }
  if(pRAM->getFmtLogic(position) != pFormat){
    errorStr = "CSCFormatLogicRAM::addFmtLogic() and CSCFormatLogicRAM::getFmtLogic() does not match!";
    throw domain_error(errorStr);
  }

  //"HOTX"
  pFormat = pManager->getFormat("OOHOTX");
  dataFixList.push_back(make_pair(CSCFormatLogic::Sel_LV_M, true));
  dataFixList.push_back(make_pair(CSCFormatLogic::Sel_LV_N, false));
  dataFixList.push_back(make_pair(CSCFormatLogic::Sel_LV_O, true));
  pFormat->fixDataPorts(dataFixList);
  dataFixList.clear();
  //pFormat->fixDataPortName(CSCFormatLogic::Sel_LV_M, true); 
  //pFormat->fixDataPortName(CSCFormatLogic::Sel_LV_N, false); 
  //pFormat->fixDataPortName(CSCFormatLogic::Sel_LV_O, true); 
  if(!pRAM->addFmtLogic(pFormat, position)){
    throw domain_error("RAM space ran out unexpectedly!");
  }
  if(pRAM->getFmtLogic(position) != pFormat){
    errorStr = "CSCFormatLogicRAM::addFmtLogic() and CSCFormatLogicRAM::getFmtLogic() does not match!";
    throw domain_error(errorStr);
  }

  //check out the empty function again
  if(pRAM->empty()){
    throw domain_error("RAM should not be empty but CSCFormatLogicRAM::empty() returns true");
  }

  //write the contents of the RAM to the log file
  logs << "The RAM content first created..." << endl;
  logs << *pRAM << endl;

  //store the information into RTO1Path
  pRAM->store(RTO1Path);
  
  //clear
  pRAM->clear();
  if(!pRAM->empty()){
    throw domain_error("RAM is cleared but not empty!");
  }

  if(!pRAM->merge(RTO1Path, updateList)){
    errorStr = "CSCFormatLogicRAM::merge() cannot merge in data from ";
    errorStr += "\"" + RTO1Path + "\""; 
    throw domain_error(errorStr);
  }
  
  assert(updateList.empty());
  
  pRAM->store(RTO2Path);

  //compare the content of the files
  sprintf(buf, "diff %s %s", formatLogicFile1.c_str(), formatLogicFile2.c_str());
  if(system(buf) != 0){
    //files are different
    errorStr = "Format Logic RAM files \"" + formatLogicFile1 + "\" and \"" + formatLogicFile2 + "\" are different!";
    throw domain_error(errorStr);
  }

  //write the contents of the RAM to the log file
  logs << "The RAM content brought back from file, should be the same as the created RAM content..." << endl;
  logs << *pRAM << endl;

  pRAM->clear();

  logs << "Creating another RAM image..." << endl;  
  //create another RAM image and save it
  //"D"
  pFormat = pManager->getFormat("DDDD");
  if(!pRAM->addFmtLogic(pFormat, position)){
    throw domain_error("RAM space ran out unexpectedly!");
  }
  if(pRAM->getFmtLogic(position) != pFormat){
    errorStr = "CSCFormatLogicRAM::addFmtLogic() and CSCFormatLogicRAM::getFmtLogic() does not match!";
    throw domain_error(errorStr);
  }

  //"DU"
  pFormat = pManager->getFormat("DUUUU");
  dataFixList.push_back(make_pair(CSCFormatLogic::Sel_LV_N, false));
  pFormat->fixDataPorts(dataFixList);
  dataFixList.clear();
  //pFormat->fixDataPortName(CSCFormatLogic::Sel_LV_N, false); 
  if(!pRAM->addFmtLogic(pFormat, position)){
    throw domain_error("RAM space ran out unexpectedly!");
  }
  if(pRAM->getFmtLogic(position) != pFormat){
    errorStr = "CSCFormatLogicRAM::addFmtLogic() and CSCFormatLogicRAM::getFmtLogic() does not match!";
    throw domain_error(errorStr);
  }

  pFormat = pManager->getFormat("DUUUU");
  dataFixList.push_back(make_pair(CSCFormatLogic::Sel_LV_N, true));
  pFormat->fixDataPorts(dataFixList);
  dataFixList.clear();
  //pFormat->fixDataPortName(CSCFormatLogic::Sel_LV_N, true); 
  if(!pRAM->addFmtLogic(pFormat, position)){
    throw domain_error("RAM space ran out unexpectedly!");
  }
  if(pRAM->getFmtLogic(position) != pFormat){
    errorStr = "CSCFormatLogicRAM::addFmtLogic() and CSCFormatLogicRAM::getFmtLogic() does not match!";
    throw domain_error(errorStr);
  }
  
  pFormat = pManager->getFormat("DUUUU");
  dataFixList.push_back(make_pair(CSCFormatLogic::Sel_LV_M, false));
  pFormat->fixDataPorts(dataFixList);
  dataFixList.clear();
  //pFormat->fixDataPortName(CSCFormatLogic::Sel_LV_M, false); 
  if(!pRAM->addFmtLogic(pFormat, position)){
    throw domain_error("RAM space ran out unexpectedly!");
  }
  if(pRAM->getFmtLogic(position) != pFormat){
    errorStr = "CSCFormatLogicRAM::addFmtLogic() and CSCFormatLogicRAM::getFmtLogic() does not match!";
    throw domain_error(errorStr);
  }

  //DM
  pFormat = pManager->getFormat("DDDMMM");
  dataFixList.push_back(make_pair(CSCFormatLogic::Sel_LV_N, true));
  dataFixList.push_back(make_pair(CSCFormatLogic::Sel_LV_O, false));
  pFormat->fixDataPorts(dataFixList);
  dataFixList.clear();
  //pFormat->fixDataPortName(CSCFormatLogic::Sel_LV_N, true); 
  //pFormat->fixDataPortName(CSCFormatLogic::Sel_LV_O, false); 
  if(!pRAM->addFmtLogic(pFormat, position)){
    throw domain_error("RAM space ran out unexpectedly!");
  }
  if(pRAM->getFmtLogic(position) != pFormat){
    errorStr = "CSCFormatLogicRAM::addFmtLogic() and CSCFormatLogicRAM::getFmtLogic() does not match!";
    throw domain_error(errorStr);
  }

  pFormat = pManager->getFormat("DDDMMM");
  dataFixList.push_back(make_pair(CSCFormatLogic::Sel_LV_N, false));
  dataFixList.push_back(make_pair(CSCFormatLogic::Sel_LV_O, false));
  pFormat->fixDataPorts(dataFixList);
  dataFixList.clear();
  //pFormat->fixDataPortName(CSCFormatLogic::Sel_LV_N, false); 
  //pFormat->fixDataPortName(CSCFormatLogic::Sel_LV_O, false); 
  if(!pRAM->addFmtLogic(pFormat, position)){
    throw domain_error("RAM space ran out unexpectedly!");
  }
  if(pRAM->getFmtLogic(position) != pFormat){
    errorStr = "CSCFormatLogicRAM::addFmtLogic() and CSCFormatLogicRAM::getFmtLogic() does not match!";
    throw domain_error(errorStr);
  }
  
  //DUZ
  pFormat = pManager->getFormat("ZZZDDDUUU");
  dataFixList.push_back(make_pair(CSCFormatLogic::Sel_LV_N, true));
  dataFixList.push_back(make_pair(CSCFormatLogic::Sel_LV_O, false));
  pFormat->fixDataPorts(dataFixList);
  dataFixList.clear();
  //pFormat->fixDataPortName(CSCFormatLogic::Sel_LV_N, true); 
  //pFormat->fixDataPortName(CSCFormatLogic::Sel_LV_O, false); 
  if(!pRAM->addFmtLogic(pFormat, position)){
    throw domain_error("RAM space ran out unexpectedly!");
  }
  if(pRAM->getFmtLogic(position) != pFormat){
    errorStr = "CSCFormatLogicRAM::addFmtLogic() and CSCFormatLogicRAM::getFmtLogic() does not match!";
    throw domain_error(errorStr);
  }

  //PZ
  pFormat = pManager->getFormat("ZP");
  dataFixList.push_back(make_pair(CSCFormatLogic::Sel_LV_O, false));
  pFormat->fixDataPorts(dataFixList);
  dataFixList.clear();
  //pFormat->fixDataPortName(CSCFormatLogic::Sel_LV_O, false); 
  if(!pRAM->addFmtLogic(pFormat, position)){
    throw domain_error("RAM space ran out unexpectedly!");
  }
  if(pRAM->getFmtLogic(position) != pFormat){
    errorStr = "CSCFormatLogicRAM::addFmtLogic() and CSCFormatLogicRAM::getFmtLogic() does not match!";
    throw domain_error(errorStr);
  }

  //DUPZ
  pFormat = pManager->getFormat("DDUZPZ");
  dataFixList.push_back(make_pair(CSCFormatLogic::Sel_LV_M, false));
  dataFixList.push_back(make_pair(CSCFormatLogic::Sel_LV_N, false));
  pFormat->fixDataPorts(dataFixList);
  dataFixList.clear();
  //pFormat->fixDataPortName(CSCFormatLogic::Sel_LV_M, false); 
  //pFormat->fixDataPortName(CSCFormatLogic::Sel_LV_N, false); 
  if(!pRAM->addFmtLogic(pFormat, position)){
    throw domain_error("RAM space ran out unexpectedly!");
  }
  if(pRAM->getFmtLogic(position) != pFormat){
    errorStr = "CSCFormatLogicRAM::addFmtLogic() and CSCFormatLogicRAM::getFmtLogic() does not match!";
    throw domain_error(errorStr);
  }

  //LTV
  pFormat = pManager->getFormat("LTV");
  dataFixList.push_back(make_pair(CSCFormatLogic::Sel_LV_M, false));
  dataFixList.push_back(make_pair(CSCFormatLogic::Sel_LV_N, false));
  pFormat->fixDataPorts(dataFixList);
  dataFixList.clear();
  //pFormat->fixDataPortName(CSCFormatLogic::Sel_LV_M, false); 
  //pFormat->fixDataPortName(CSCFormatLogic::Sel_LV_N, false); 
  if(!pRAM->addFmtLogic(pFormat, position)){
    throw domain_error("RAM space ran out unexpectedly!");
  }
  if(pRAM->getFmtLogic(position) != pFormat){
    errorStr = "CSCFormatLogicRAM::addFmtLogic() and CSCFormatLogicRAM::getFmtLogic() does not match!";
    throw domain_error(errorStr);
  }

  pFormat = pManager->getFormat("LTV");
  dataFixList.push_back(make_pair(CSCFormatLogic::Sel_LV_M, true));
  dataFixList.push_back(make_pair(CSCFormatLogic::Sel_LV_N, true));
  pFormat->fixDataPorts(dataFixList);
  dataFixList.clear();
  //pFormat->fixDataPortName(CSCFormatLogic::Sel_LV_M, true); 
  //pFormat->fixDataPortName(CSCFormatLogic::Sel_LV_N, true); 
  if(!pRAM->addFmtLogic(pFormat, position)){
    throw domain_error("RAM space ran out unexpectedly!");
  }
  if(pRAM->getFmtLogic(position) != pFormat){
    errorStr = "CSCFormatLogicRAM::addFmtLogic() and CSCFormatLogicRAM::getFmtLogic() does not match!";
    throw domain_error(errorStr);
  }

  logs << "Created second RAM image looks like..." << endl;
  logs << *pRAM << endl;

  logs << "Store this RAM image into the second RTO data file..." << endl;
  //commit data to file
  pRAM->store(RTO2Path);

  pRAM->clear();

  logs << "Read in the first RAM image from data..." << endl;
  pRAM->merge(RTO1Path, updateList);
  assert(updateList.empty());

  logs << "merge in the second RAM image from data..." << endl;
  //merge in
  pRAM->merge(RTO2Path, updateList);

  //display the updateList
  for( updateIter = updateList.begin();
       updateIter != updateList.end();
       ++updateIter){
    logs << (unsigned long)updateIter->first << " ===> " << (unsigned long)updateIter->second << endl;
  }

  logs << "The Merged RAM image looks like..." << endl;
  logs << *pRAM << endl;

  logs << "Store the Merged RAM image into RTOL directory..." << endl;
  //save it to the rtol directory
  pRAM->store(RTOLPath);
  
  pRAM->clear();
  
  logs << "Merge in the Merged RAM image into RTOL directory..." << endl;
  pRAM->merge(RTOLPath, updateList);
  assert(updateList.empty());

  logs << "The final Merged RAM image looks like..." << endl;
  logs << *pRAM << endl;
}

int main(int argc, char** argv){
  int status = pass;
  fstream logs;
  string Diamond_ENV = getenv("DMD");
  string myLogFile = Diamond_ENV + _LOGFILE;
  string myGoldenLogFile = Diamond_ENV + _GOLDENLOGFILE;
  string errorStr;
  char buf[1000];
  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
  CSCOutputHandler *streamHandler = new CSCStreamHandler;
  msg->addHandler(streamHandler);
  
  try{
    //openning log file
    logs.open(myLogFile.c_str(), fstream::out);
    if(!logs.is_open()){
      errorStr = "Can't open file \"" + myLogFile + "\" for writing!";
      throw domain_error(errorStr);
    }
    
    //must initialize the XML writing system
    XMLSerializer::init();
    testCSCFormatLogicManager(status, logs);
    
    testCSCFormatLogic(status, logs);
    
    testCSCFormatLogicRAM(status, logs);

    logs.close();

    //#if 0
    //compare the two output files
    sprintf(buf, "diff %s %s", myLogFile.c_str(), myGoldenLogFile.c_str());
    if(system(buf) != 0){
      //files are different
      errorStr = "Log files \"" + myLogFile + "\" and \"" + myGoldenLogFile + "\" are different!";
      //throw domain_error(errorStr);
    }
    //#endif

  }
  
  catch(CSCErrorException& cscError){
    //catching csc exception
    status = fail;
    msg->output(csc::Error_T, cscError.getMessage().c_str());
  }
  
  catch(const exception& error){
    //catching ut specific exception
    status = fail;
    cerr << error.what() << endl;
  }

  if(status == pass){
    cout << "UT_FormatLogic passed!" << endl;
  }else{
    cout << "UT_FormatLogic failed!" << endl;
  }
  
  return status;
}
