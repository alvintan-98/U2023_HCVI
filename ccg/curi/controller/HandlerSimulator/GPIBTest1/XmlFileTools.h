#pragma once


typedef map<std::string,std::string> StringMapList;
typedef list<std::string> StringList;

class XmlFileTools
{
public:
	XmlFileTools(void);
	~XmlFileTools(void);
	
	bool validateXMLFile(std::string& filename);
	bool loadConfigXMLFile(std::string filename2, StringList& myIncomingMesgMapList,std::string thisSelection);
	bool loadConfigEquipmentListXMLFile(std::string filename2, StringMapList& myEquipmentMapList);
	void XmlFileTools::processParameters(char* name, char *valueStr,StringList& myIncomingMesgMapList); // ,xmlTextReaderPtr reader); //,CGeneralParameters* myDlgHandlersPars);
	void XmlFileTools::copyInternalColl_Settings(StringList& copy1Settings, StringList& sourceSettings);
	void copyCGeneralParameters(CGeneralParameters *ptrOfCopy);	
	bool copyStringList(StringList& des1tSettings, StringList& sourceSettings)
	{
		int counter=0;
		for(coll_pos=sourceSettings.begin(); coll_pos != sourceSettings.end(); ++coll_pos)
		{
			std::string f;
			std::string s;
			f =  coll_pos->data(); 
			s =	f ; 
			des1tSettings.push_back(f);
		}	 
		if(counter<=0) 
			return false;
		else
			return true;
	}

private:
	enum {InternMesgTableLength = STRING_LEN1};
	string valuesList;
	int myXMLFileCount;
	int deviceID_GPIB;
	bool deviceID_Found;

	StringList coll_Settings; // set container for int/string values
	StringList coll_IncomingMesgPlusReply; // set container for int/string values
	StringList::iterator coll_pos;
	StringList::iterator coll_InMesgReplypos;

	CGeneralParameters xmlFileParameters;

//	TokenTTL_Table internal_TTL_TokenTable[InternMesgTableLength];

};
