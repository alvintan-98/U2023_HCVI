#include "stdafx.h"
#include <libxml/xmlreader.h>
#include <string>
#include <map>
#include <list>
#include <queue>
using namespace std;
#include <constants.h>
#include ".\GPIBParameters.h"
#include "xmlFileTools.h"
#include "afxwin.h"

#ifdef LIBXML_READER_ENABLED

XmlFileTools::XmlFileTools(void)
{
}

XmlFileTools::~XmlFileTools(void)
{
}

bool XmlFileTools::validateXMLFile(std::string& filename)
{
   xmlTextReaderPtr reader;
   int ret;

   reader = xmlNewTextReaderFilename(filename.c_str());
    if (reader != NULL) {
        ret = xmlTextReaderRead(reader);
        while (ret == 1) {
            ret = xmlTextReaderRead(reader);
        }
        xmlFreeTextReader(reader);
        if (ret != 0) {
			printf("%s : failed to parse\n", filename.c_str());
			return false;
        }
    } else {
        printf("Unable to open %s\n", filename);
		return false;
    }
	return true;
}

bool XmlFileTools::loadConfigEquipmentListXMLFile(std::string myFilename, StringMapList& myEquipmentMapList) //, CGeneralParameters* xmlFileParameters)
{
	xmlTextReaderPtr reader;
	int ret; int depth=0; int valueIntegerCnt=0;
    xmlChar *name, *value;
	bool insideSelectedEquip =false;

	reader = xmlReaderForFile(myFilename.c_str(), NULL, 0);
	myXMLFileCount=-1;
	
    while ((ret = xmlTextReaderRead(reader)) == 1) 
	{
	    name = xmlTextReaderName(reader);
		char strTemp[STRING_LEN1];

		if (name == NULL)
				name = xmlStrdup(BAD_CAST "--");
		value = xmlTextReaderValue(reader);

	if(xmlTextReaderNodeType(reader) == XML_READER_TYPE_ELEMENT)
		{
			sprintf(strTemp,"%s",name);
			if(strcmp(strTemp,"SelectedEquipment") == 0  || strcmp(strTemp,"Equipment") == 0)
			{	
					valueIntegerCnt++;
					xmlTextReaderMoveToNextAttribute(reader);
					char nameStr[STRING_LEN1];
					char matchValue[STRING_LEN1];
					char valueStr[STRING_LEN1];
					char integerStr[25];
					name = xmlTextReaderName(reader);
					value = xmlTextReaderValue(reader);
					sprintf(nameStr,"%s",name);
					sprintf(valueStr,"%s",value);
					sprintf(matchValue,"%s:%s",nameStr,valueStr);
					sprintf(integerStr,"%d",valueIntegerCnt++);
					std::string theIntStr(integerStr);
					std::string theValueForEq(valueStr); 
					myEquipmentMapList.insert(make_pair(theValueForEq,theIntStr));
			}
		} // if(xmlTextReade...
    } // while ((ret = xmlTex
    xmlFreeTextReader(reader);

	if(ret == 0)
		return true;
	else
		return false;
}
bool XmlFileTools::loadConfigXMLFile(std::string myFilename,StringList& myIncomingMesgMapList,std::string thisSelection ) //, CGeneralParameters* xmlFileParameters)
{	char strTemp[STRING_LEN1];char strTemp2[STRING_LEN1]; 	
	bool insideSelectedEquip =false;bool sectionWasRead=false;
	int ret; int depth=0; bool resultLoaded=false;
    xmlChar *name, *value; 	xmlTextReaderPtr reader;

	reader = xmlReaderForFile(myFilename.c_str(), NULL, 0);
	myXMLFileCount=-1;	
    while ((ret = xmlTextReaderRead(reader)) == 1 && sectionWasRead==false) 
	{   name = xmlTextReaderName(reader);
		if(name == NULL)
			name = xmlStrdup(BAD_CAST "--");
		value = xmlTextReaderValue(reader);
		if(xmlTextReaderNodeType(reader) == XML_READER_TYPE_ELEMENT)
		{// thisSelection
			sprintf(strTemp,"%s",name); sprintf(strTemp2,"%s",value);
			if ((strcmp(strTemp,"SelectedEquipment") == 0 ||strcmp(strTemp,"Equipment") == 0 )
				)
			{
				
				xmlTextReaderMoveToNextAttribute(reader);
				char nameStr[STRING_LEN1];
				char matchValue[STRING_LEN1];
				char valueStr[STRING_LEN1];
				name = xmlTextReaderName(reader);
				value = xmlTextReaderValue(reader);
				sprintf(nameStr,"%s",name);
				sprintf(valueStr,"%s",value);
				sprintf(matchValue,"%s:%s",nameStr,valueStr);
				if( strcmp(valueStr,thisSelection.c_str()) == 0)
				{   
					while ((ret = xmlTextReaderRead(reader)) == 1 && sectionWasRead == false) 
					{	
						name = xmlTextReaderName(reader);
						if (name == NULL)
							name = xmlStrdup(BAD_CAST "--");
						value = xmlTextReaderValue(reader);
						while (xmlTextReaderMoveToNextAttribute(reader) && sectionWasRead == false)
						{	char nameStr[STRING_LEN1];
							char matchValue[STRING_LEN1];
							char valueStr[STRING_LEN1];
							name = xmlTextReaderName(reader);
							value = xmlTextReaderValue(reader);
							sprintf(nameStr,"%s",name);
							sprintf(valueStr,"%s",value);
							sprintf(matchValue,"%s:%s",nameStr,valueStr);	
							this->xmlFileParameters.debugFlag=false;
							if( strcmp(valueStr,thisSelection.c_str()) == 0)
							{  
								resultLoaded = true;
							}
							processParameters(nameStr,valueStr,myIncomingMesgMapList);
						} // while (xmlText...
						if(resultLoaded == true)
						{
							sectionWasRead = true;
						}
					} // if(insideSelecte
				}
			} // if(xmlTextReade...
		} // while ((ret = xmlTex
	}
    xmlFreeTextReader(reader);
	return(resultLoaded);
} 

void XmlFileTools::processParameters(char* myNameStr, char *valueFound,StringList& myIncomingMesgMapList) // ,xmlTextReaderPtr reader) // ,CGeneralParameters* xmlFileParameters)
{
	static std::string prevToken("null");
	static std::string prevValue("null");
	
	if(strcmp(myNameStr,"InMessage") == 0)
	{
		valuesList.clear();
		++myXMLFileCount;
		prevToken =valueFound;
		xmlFileParameters.lenOftableForMessages = myXMLFileCount;
		valuesList.append(myNameStr);
		valuesList.append("=");
		valuesList.append(valueFound);
		valuesList.append("¿");
	}
	else
	if(strcmp(myNameStr,"OutMessage") == 0)
	{
		prevValue = valueFound;
		valuesList.append(myNameStr);
		valuesList.append("=");
		valuesList.append(valueFound);
		valuesList.append("¿");
	}
	else
	if(strcmp(myNameStr,"EntryState") == 0)
	{
		prevValue = valueFound;
		valuesList.append(myNameStr);
		valuesList.append("=");
		valuesList.append(valueFound);
		valuesList.append("¿");
	}
	else
	if(strcmp(myNameStr,"NewState") == 0)
	{
		prevValue = valueFound;
		valuesList.append(myNameStr);
		valuesList.append("=");
		valuesList.append(valueFound);
		valuesList.append("¿");
	}
	else	
	if(strcmp(myNameStr,"token") == 0)
	{
		++myXMLFileCount;
		valuesList.clear();
		prevToken =valueFound;
		xmlFileParameters.lenOftableForMessages = myXMLFileCount;
		valuesList.append(myNameStr);
		valuesList.append("=");
		valuesList.append(valueFound);
		valuesList.append("¿");
	}
	else	
	if(strcmp(myNameStr,"value") == 0)
	{
		prevValue = valueFound;
		valuesList.append(myNameStr);
		valuesList.append("=");
		valuesList.append(valueFound);
		valuesList.append("¿");
		myIncomingMesgMapList.push_back(valuesList);
	}
	else 
	if(strcmp(myNameStr,"StatusLabel") == 0)
	{
		valuesList.append(myNameStr);
		valuesList.append("=");
		valuesList.append(valueFound);
		valuesList.append("¿");
	}
	else
	if(strcmp(myNameStr,"ReplyType") == 0)
	{
		valuesList.append(myNameStr);
		valuesList.append("=");
		valuesList.append(valueFound);
		valuesList.append("¿");

		int r331 = (int)valuesList.find("InMessage");
		int r332 = (int)valuesList.find("OutMessage");
		int r333 = (int)valuesList.find("StatusLabel");
		int r334 = (int)valuesList.find("ReplyType");
		
		if(	valuesList.find("InMessage") >= 0 && valuesList.find("OutMessage") >= 0 
			&& valuesList.find("StatusLabel") >= 0 )
		{
			int begin1 = (int)valuesList.find("InMessage=",0);
			int begin2 = (int)valuesList.find("=",begin1);
			int end1 = (int)valuesList.find("¿",begin2);
			myIncomingMesgMapList.push_front(valuesList);
			std::string inMesgString2 = valuesList.substr(begin2+1,end1-(begin2+1));
		}
	}
	else
	if (strcmp(myNameStr,"DeviceID") == 0)
	{
			deviceID_GPIB = atoi(valueFound);
			deviceID_Found = true;
			if(deviceID_GPIB >=1 && deviceID_GPIB <= 30)
				xmlFileParameters.myGPIB_Parameters.boardID = deviceID_GPIB;
			// xmlFileParameters.myGPIB_Parameters.eos :: IT IS CONSTANT FOR NOW
			// xmlFileParameters.myGPIB_Parameters.eot :: IT IS CONSTANT FOR NOW
			// xmlFileParameters.myGPIB_Parameters.sad :: IT IS CONSTANT FOR NOW
			// xmlFileParameters.myGPIB_Parameters.tmo :: IT IS CONSTANT FOR NOW
	}				
	else
	if (strcmp(myNameStr,"BaudValue") == 0)
	{
		std::string value(valueFound);
		if(value ==	xmlFileParameters.convertFromIntToStdStr(9600))
			xmlFileParameters.myRS232_Parameters.baudRate = ((unsigned long) 9600);
		else 
		if(value ==	xmlFileParameters.convertFromIntToStdStr(4800))
			xmlFileParameters.myRS232_Parameters.baudRate = ((unsigned long) 4800);
		else 
		if(value ==	xmlFileParameters.convertFromIntToStdStr(2400))
			xmlFileParameters.myRS232_Parameters.baudRate = ((unsigned long) 2400);
	}
	else
	if (strcmp(myNameStr,"DataBit") == 0)
	{
		std::string value(valueFound);
		if(value ==	xmlFileParameters.convertFromIntToStdStr(8))
			xmlFileParameters.myRS232_Parameters.dataByteSize = ((unsigned long) 8);
		else 
		if(value ==	xmlFileParameters.convertFromIntToStdStr(7))
			xmlFileParameters.myRS232_Parameters.dataByteSize = ((unsigned long) 7);
		else 
		if(value ==	xmlFileParameters.convertFromIntToStdStr(6))
			xmlFileParameters.myRS232_Parameters.dataByteSize = ((unsigned long) 6);
		else
		if(value ==	xmlFileParameters.convertFromIntToStdStr(5))
			xmlFileParameters.myRS232_Parameters.dataByteSize = ((unsigned long) 5);
	}
	else
	if (strcmp(myNameStr,"StopBit") == 0)
	{
		std::string value(valueFound);
		if(value.c_str() == std::string("ONE"))
			xmlFileParameters.myRS232_Parameters.stopBits = xmlFileParameters.oneStopBit;
		else
		if(value.c_str() == std::string("ONEPOINTFIVE"))
			xmlFileParameters.myRS232_Parameters.stopBits = xmlFileParameters.onePointFiveStopBit;
		else
		if(value.c_str() == std::string("TWO"))
			xmlFileParameters.myRS232_Parameters.stopBits = xmlFileParameters.twoStopBit;
		else
			xmlFileParameters.myRS232_Parameters.stopBits = xmlFileParameters.oneStopBit;
	}
	else
	if (strcmp(myNameStr,"Port") == 0)
	{
		std::string value(valueFound);
		if(value ==	xmlFileParameters.convertFromIntToStdStr(1))
			xmlFileParameters.myRS232_Parameters.portNumber = ((unsigned long) 1);
		else
		if(value ==	xmlFileParameters.convertFromIntToStdStr(2))
			xmlFileParameters.myRS232_Parameters.portNumber = ((unsigned long) 2);
		else
		if(value ==	xmlFileParameters.convertFromIntToStdStr(3))
			xmlFileParameters.myRS232_Parameters.portNumber = ((unsigned long) 3);
		else
		if(value ==	xmlFileParameters.convertFromIntToStdStr(4))
			xmlFileParameters.myRS232_Parameters.portNumber = ((unsigned long) 4);
	}
	else
	if (strcmp(myNameStr,"Parity") == 0)
	{
		std::string value(valueFound);
		if(value.c_str() == std::string("NONE"))
			xmlFileParameters.myRS232_Parameters.parity = xmlFileParameters.noneParity;
		else 
		if(value.c_str() == std::string("ODD"))
			xmlFileParameters.myRS232_Parameters.parity = xmlFileParameters.oddParity;
		else 
		if(value.c_str() == std::string("EVEN"))
			xmlFileParameters.myRS232_Parameters.parity = xmlFileParameters.evenParity;
		else 
		if(value.c_str() == std::string("MARK"))
			xmlFileParameters.myRS232_Parameters.parity = xmlFileParameters.markParity;
		else 
		if(value.c_str() == std::string("SPACE"))
			xmlFileParameters.myRS232_Parameters.parity = xmlFileParameters.spaceParity;
		else
			xmlFileParameters.myRS232_Parameters.parity = xmlFileParameters.noneParity;
	}
	else
	if (strcmp(myNameStr,"EquipmentName") == 0)
	{
		std::string value(valueFound);
//		while( ((int)value.find(":"))  >= 0)
//		{
//			value.replace(value.find(":"),1,std::string(" "));
//		}
		xmlFileParameters.equipmentName = value;
	}
	else
	if (strcmp(myNameStr,"EquipmentType") == 0)
	{
		std::string value(valueFound);
		xmlFileParameters.equipmentType=value;
	}
	else
	if (strcmp(myNameStr,"Device") == 0)
	{
		std::string value(valueFound);
		std::string devStr("Device=");
		xmlFileParameters.equipmentDevice = valueFound;
		devStr.append(valueFound);
		myIncomingMesgMapList.push_back(devStr); // xmlFileParameters.equipmentDevice);
		// myIncomingMesgMapList.insert(make_pair(std::string("Device"),xmlFileParameters.equipmentDevice));
	}
	else
	if (strcmp(myNameStr,"EquipmentDebug") == 0)
	{
		std::string value(valueFound);
		if(value.find("true")>=0 || value.find("TRUE")>=0)
			xmlFileParameters.debugFlag=true;
	}
}


void XmlFileTools::copyInternalColl_Settings(StringList& copy1Settings, StringList& sourceSettings)
{
	for(coll_pos=sourceSettings.begin(); coll_pos != sourceSettings.end(); ++coll_pos)
	{
		copy1Settings.push_back(coll_pos->data());
	}	 
}

void XmlFileTools::copyCGeneralParameters(CGeneralParameters *ptrOfCopy)
{
	xmlFileParameters.threadRunning=ptrOfCopy->threadRunning ;
	xmlFileParameters.STO_request=ptrOfCopy->STO_request;
	xmlFileParameters.stopIT=ptrOfCopy->stopIT;
//	strcpy(ptrOfCopy->currentIncomingMessage,xmlFileParameters.currentIncomingMessage);
	memcpy(ptrOfCopy,&xmlFileParameters,sizeof(CGeneralParameters));
}

#endif
