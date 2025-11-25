#include "cosmlib/unit_test/UnitTest.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/time/CpuTickTime.h"
#include "cosmlib/xml/XmlParser.h"

#include <sstream>
#include <fstream>

#include <errno.h>
#define getErrNum() errno

using namespace LTXC;
using Cosmos::XmlParser;

//----------------------------------------------------------------------------------
class XmlParserTest : public Cosmos::UnitTest
{
public:
	XmlParserTest(int argc, char *argv[]);
	~XmlParserTest() {};
	void Run();

private:
	typedef std::vector<std::string> StringList;

	bool doTest(std::ostream &estr, bool passed, const char *text);

	bool testHelpers();
	bool scanXmlFiles();

	std::string getNextFile();
	void displayFiles(std::ostream&, const StringList&, const std::string&);
	bool processInput(int argc, char *argv[]);
	void printHelp();

	std::istream *pipeIn; // For piping in a fileList.

	StringList fileList;
	StringList::iterator fileItr;
	StringList countList;
	std::string printOutName;
	bool displayAll;
	bool displayEmpty;
	bool doFileScan;
	bool doCheckHelpers;
};

//----------------------------------------------------------------------------------
XmlParserTest::XmlParserTest(int argc, char *argv[]):
	pipeIn(0), fileItr(fileList.end()),
	displayAll(false), displayEmpty(false), 
	doFileScan(false), doCheckHelpers(false)
{
	bool error = false;
	try {
		error = processInput(argc, argv);
	}
	catch (Cosmos::BaseException &err) {
		std::cout << "Err caught in processing Input args" << std::endl;
		std::cout << err.what() << std::endl;
		error = 1;
	}
	if (error)
		printHelp();
}

bool XmlParserTest::processInput(int argc, char *argv[])
{
	doCheckHelpers = true;
	fileList.clear();
	pipeIn = 0;
	bool error = false;
	for (int i = 1; ((i < argc) && (!error)); i++) {
		char c, *cptr = argv[i];
		if (((c = *cptr++) != '-') && (c != '?')) {
			fileList.push_back(argv[i]);
			continue;
		}
		std::string token;
		while (((c = *cptr++) != 0) && (c != '='))
			token += tolower(c);	// Force input tokens to lowercase.

		if (token == "pause") {
			std::cout << "Pausing, waiting for return::";
			std::string tmpIn;
			std::cin >> tmpIn;
			std::cout << std::endl;
		}
		else if (token == "list") {
			++i;
			if (i < argc) {
				if (std::string("-") == argv[i]) pipeIn = &std::cin;
				else {
					char buff[4096];
					std::ifstream fList(argv[i]);
					if (!fList) {
						std::cout << "Error opening fileList: "<<argv[i];
						error = 1;
					}
					else
						while (fList.getline(buff, sizeof(buff)))
							fileList.push_back(buff);
					fList.close();
				}
			}
			else error = true;
		}
		else if (token == "prettyprint") {
			++i;
			if (i < argc) printOutName = argv[i];
			else error = true;
		}
		else if (token == "count") {
			++i;
			if (i < argc) {
				countList.clear();
				std::string tnames = argv[i];
				for(size_t x = 0, y = 0; x < tnames.size(); x = y) {
					y = tnames.find_first_of(',',x);
					if (y == std::string::npos) y = tnames.size();
					countList.push_back(tnames.substr(x,y-x));
					y++;
				}
			}
			else error = true;
		}
		else if (token == "displayall")     displayAll     = 1;
		else if (token == "dispempty")      displayEmpty   = 1;
		else if (token == "nocheckhelpers") doCheckHelpers = false;
		else error = 1;
	}
	fileItr = fileList.begin();
	if (pipeIn || (fileItr != fileList.end())) doFileScan = true;
	else {
		doFileScan = false;
		if (!doCheckHelpers) error = 1;
	}
	if (error) doCheckHelpers = doFileScan = false;
	return (error);
}

void XmlParserTest::printHelp() {
	std::cout << std::endl
			  << " testParser [options] xmlFile1 [xmlFile2 ...]: "            << std::endl
			  << "  -pause         :: Pause with CIN for attaching debugger." << std::endl
			  << "  -noCheckHelpers :: Do not run helper check."              << std::endl
			  << "  -displayall    :: Display full tree info."                << std::endl
			  << "  -dispEmpty     :: Display empty fileNames."               << std::endl
			  << "  -list <fName>  :: File containing list of patterns to load (1 per line)"  << std::endl
			  << "                 :: Use - to pipe in file list."  << std::endl
			  << "  -prettyPrint <fileName> :: Pretty print the xml to file." << std::endl
			  << "  -count <t1,t2,t3> :: Count # sections for each token."    << std::endl
			  << std::endl;
}

void XmlParserTest::displayFiles(std::ostream &ostr, const StringList &flist, const std::string &name) {
	if (flist.empty()) return;
	ostr<< "**** "<<name<<" fileList:"<<std::endl;
	for(unsigned int i = 0; i < flist.size(); ++i)
		ostr<< "  "<<flist[i]<<std::endl;
}

std::string XmlParserTest::getNextFile() {
	if (fileItr != fileList.end()) return (*fileItr++);
	if (pipeIn) {
		char buff[4096];
		if ((pipeIn->rdstate() & (std::ios::badbit | std::ios::failbit | std::ios::eofbit)) == 0)
			if (pipeIn->getline(buff, sizeof(buff)))
				if (std::string(".") != buff) return buff;
		pipeIn = 0;
	}
	return "";
}

//-------------------------------------------------------------------------------
bool XmlParserTest::doTest(std::ostream &estr, bool passed, const char *condition_text)
{
	if (!passed)         estr<< "**Fail:"<<condition_text<<std::endl;
	else if (displayAll) estr<< "  Pass:"<<condition_text<<std::endl;
	return !passed;
}
// Run via a #define macro so the condition text is captured.
#define DoMyTest(estr, condition) doTest(estr, condition, #condition)

//-------------------------------------------------------------------------------
bool XmlParserTest::testHelpers()
{
	Cosmos::CpuTickTime startTime;
	bool failed(false);
	std::stringstream ostr;
	failed |= DoMyTest(ostr,( XmlParser::isValidTagName("Good1234")));
	failed |= DoMyTest(ostr,( XmlParser::isValidTagName("_Good")));
	failed |= DoMyTest(ostr,( XmlParser::isValidTagName(":Good")));
	failed |= DoMyTest(ostr,( XmlParser::isValidTagName(":Good.Tag-")));
	failed |= DoMyTest(ostr,(!XmlParser::isValidTagName("XmlBad")));
	failed |= DoMyTest(ostr,(!XmlParser::isValidTagName("Xml")));
	failed |= DoMyTest(ostr,(!XmlParser::isValidTagName(".Bad")));
	failed |= DoMyTest(ostr,(!XmlParser::isValidTagName(" Bad")));
	failed |= DoMyTest(ostr,(!XmlParser::isValidTagName("1Bad")));
	failed |= DoMyTest(ostr,(!XmlParser::isValidTagName("")));
	failed |= DoMyTest(ostr,(!XmlParser::isValidTagName(" ")));
	failed |= DoMyTest(ostr,(!XmlParser::isValidTagName(".")));
	failed |= DoMyTest(ostr,(!XmlParser::isValidTagName("Bad<Tag")));
	failed |= DoMyTest(ostr,(!XmlParser::isValidTagName("Bad>Tag")));
	failed |= DoMyTest(ostr,(!XmlParser::isValidTagName("BadTag=")));
	failed |= DoMyTest(ostr,(!XmlParser::isValidTagName("Bad?")));

	failed |= DoMyTest(ostr,( XmlParser::isValidAttribName("Good1213")));
	failed |= DoMyTest(ostr,( XmlParser::isValidAttribName("_Good")));
	failed |= DoMyTest(ostr,( XmlParser::isValidAttribName(":Good")));
	failed |= DoMyTest(ostr,( XmlParser::isValidAttribName(":Good.Attrib-")));
	failed |= DoMyTest(ostr,( XmlParser::isValidAttribName("XmlGood")));
	failed |= DoMyTest(ostr,( XmlParser::isValidAttribName("Xml")));
	failed |= DoMyTest(ostr,(!XmlParser::isValidAttribName(".Bad")));
	failed |= DoMyTest(ostr,(!XmlParser::isValidAttribName(" Bad")));
	failed |= DoMyTest(ostr,(!XmlParser::isValidAttribName("")));
	failed |= DoMyTest(ostr,(!XmlParser::isValidAttribName(" ")));
	failed |= DoMyTest(ostr,(!XmlParser::isValidAttribName(".")));
	failed |= DoMyTest(ostr,(!XmlParser::isValidAttribName("Bad<Attrib")));
	failed |= DoMyTest(ostr,(!XmlParser::isValidAttribName("Bad>Attrib")));
	failed |= DoMyTest(ostr,(!XmlParser::isValidAttribName("Bad=")));
	failed |= DoMyTest(ostr,(!XmlParser::isValidAttribName("Bad?")));

	failed |= DoMyTest(ostr,( XmlParser::isValidContent("this is good")));
	failed |= DoMyTest(ostr,( XmlParser::isValidContent("this >is ? good! ]]> \'  \t \n \f \" content -->")));
	failed |= DoMyTest(ostr,(!XmlParser::isValidContent("this is <bad")));
	failed |= DoMyTest(ostr,(!XmlParser::isValidContent("<this is bad")));
	failed |= DoMyTest(ostr,(!XmlParser::isValidContent("this is bad<")));

	failed |= DoMyTest(ostr,( XmlParser::isValidCData("this is a good cdata")));
	failed |= DoMyTest(ostr,( XmlParser::isValidCData("this >is ? good! ]> \' </> \t \n \f ]] \"")));
	failed |= DoMyTest(ostr,( XmlParser::isValidCData("this >is ? good! ]> \' </> \t \n \f ]] \"] ")));
	failed |= DoMyTest(ostr,( XmlParser::isValidCData("this >is ? good! ]> \' </> \t \n \f ]] \"]] ")));
	failed |= DoMyTest(ostr,(!XmlParser::isValidCData("this is bad]")));
	failed |= DoMyTest(ostr,(!XmlParser::isValidCData("this is bad]]")));
	failed |= DoMyTest(ostr,(!XmlParser::isValidCData("this is bad]]>a")));

	failed |= DoMyTest(ostr,( XmlParser::isValidSingleTagComment("this is good")));
	failed |= DoMyTest(ostr,( XmlParser::isValidSingleTagComment("this <is ? good! ]] \'  \t \n \f \"--")));
	failed |= DoMyTest(ostr,(!XmlParser::isValidSingleTagComment("this is >bad")));
	failed |= DoMyTest(ostr,(!XmlParser::isValidSingleTagComment(">this is bad")));
	failed |= DoMyTest(ostr,(!XmlParser::isValidSingleTagComment("this is bad>")));

	failed |= DoMyTest(ostr,( XmlParser::isValidMultiTagComment("this is a good multiTagComment")));
	failed |= DoMyTest(ostr,( XmlParser::isValidMultiTagComment("this >is ? good! ]> -> \' </> \t \n \f ]] \"")));
	failed |= DoMyTest(ostr,( XmlParser::isValidMultiTagComment("this >is ? good! ]> -> \' </> \t \n \f ]] \"- ")));
	failed |= DoMyTest(ostr,( XmlParser::isValidMultiTagComment("this >is ? good! ]> -> \' </> \t \n \f ]] \"-- ")));
	failed |= DoMyTest(ostr,(!XmlParser::isValidMultiTagComment("this is bad-")));
	failed |= DoMyTest(ostr,(!XmlParser::isValidMultiTagComment("this is bad--")));
	failed |= DoMyTest(ostr,(!XmlParser::isValidMultiTagComment("this is bad-->a")));

	failed |= DoMyTest(ostr,('\"' == XmlParser::getAttribQuoteChar("this is a good attrib")));
	failed |= DoMyTest(ostr,('\"' == XmlParser::getAttribQuoteChar("")));
	failed |= DoMyTest(ostr,('\"' == XmlParser::getAttribQuoteChar(" ")));
	failed |= DoMyTest(ostr,('\"' == XmlParser::getAttribQuoteChar("\'")));
	failed |= DoMyTest(ostr,('\'' == XmlParser::getAttribQuoteChar("\"")));
	failed |= DoMyTest(ostr,('\"' == XmlParser::getAttribQuoteChar("this \'is\' a \'good\' attrib")));
	failed |= DoMyTest(ostr,('\"' == XmlParser::getAttribQuoteChar("this \'is\' a \'good attrib")));
	failed |= DoMyTest(ostr,('\'' == XmlParser::getAttribQuoteChar("this \"is\" a \"good\" attrib")));
	failed |= DoMyTest(ostr,('\'' == XmlParser::getAttribQuoteChar("this \"is\" a \"good attrib")));
	failed |= DoMyTest(ostr,('\"' == XmlParser::getAttribQuoteChar("this >is ? good! ]> -> \' </> \t \n \f ]]")));
	failed |= DoMyTest(ostr,('\'' == XmlParser::getAttribQuoteChar("this >is ? good! ]> -> </> \t \n \f ]] \"- ")));
	failed |= DoMyTest(ostr,(0    == XmlParser::getAttribQuoteChar("this \'is\" bad")));
	Cosmos::CpuTickTime endTime;
	if (failed || displayAll)
		std::cout << ostr.str();
	std::cout << "CheckHelper: "<<Cosmos::SecondsValue(endTime.time(startTime))<<std::endl;
	return !failed;
}

//-------------------------------------------------------------------------------
bool XmlParserTest::scanXmlFiles()
{
	Cosmos::CpuTickTime startTime;
	XmlParser myParser;
	StringList openErrs;
	StringList emptyFiles;
	typedef std::map<XmlParser::ParseErr::ErrType,StringList> ParseErrMap;
	std::map<XmlParser::ParseErr::ErrType,std::string> parseErrNames;
	ParseErrMap parseErrs;
	int parseErrCount(0);
	int fileCount(0);

	while(true) {
		const std::string &fname(getNextFile());
		if (fname.empty()) break;

		++fileCount;
		Cosmos::CpuTickTime fullTime;
		XmlParser::FullFileBuffer parseFile(fname.c_str());
		if (!parseFile) {
			openErrs.push_back(fname);
			std::cout <<"**** testParser:: Cannot open file: "<<fname<<std::endl
					  <<"                  "<<parseFile.errString()<<std::endl;
			continue;
		}
		std::cout <<"Parsing file: "<<fname<<std::endl;
		Cosmos::CpuTickTime execTime;
		XmlParser::TagSectionPtr treeRoot(myParser.parseFile(parseFile, false, true));
		Cosmos::CpuTickTime endTime;

		const XmlParser::ParseErrList &errList(myParser.getErrors());

		std::cout <<"  Full time: " <<Cosmos::SecondsValue(endTime.time(fullTime))
				  <<", Parse time: "<<Cosmos::SecondsValue(endTime.time(execTime))
				  <<", Open time: " <<Cosmos::SecondsValue(execTime.time(fullTime))
				  <<", numErrs= "<<errList.size()
				  <<", "<<(myParser.getHeaders().empty()?"**NoHeader**":"hasHeader");
		if (myParser.getRecursionCount()) 
			std::cout <<", #Recursions= "<<myParser.getRecursionCount();
		if (myParser.getCommentCount()) 
			std::cout <<", #Comments= "<<myParser.getCommentCount();
		if (myParser.getCDataCount()) 
			std::cout <<", #CData= "<<myParser.getCDataCount();
		std::cout<<std::endl;
		if (treeRoot.valid()) {
			treeRoot->displayInfo(std::cout, false, "  ");
			if (!countList.empty())
				for(unsigned int i=0; i < countList.size(); ++i)
					std::cout<<"  Count["<<countList[i]<<"]= "
							 <<treeRoot->count(countList[i].c_str(), true) 
							 << std::endl;
		}
		else {
			emptyFiles.push_back(fname);
			std::cout<<"Warning:**** Empty file / non-xml file"<<std::endl;
		}

		if (!errList.empty()) {
			std::cout<<"Error:*****************************************"<<std::endl;

			XmlParser::ParseErr::ErrType maxErrType(XmlParser::ParseErr::Unknown);
			for(unsigned int i = 0; i < errList.size(); ++i) {
				std::cout<<"  "<<*errList[i]<<std::endl;			
				XmlParser::ParseErr::ErrType etype(errList[i]->errType());
				parseErrNames[etype] = errList[i]->errTypeName();
				if (etype > maxErrType) maxErrType = etype;
			}
			parseErrs[maxErrType].push_back(fname);
			parseErrCount++;
		}
		if (treeRoot.valid() && displayAll) {
			std::cout<<"---------------------------------------"<<std::endl;
			treeRoot->displayInfo(std::cout, true, "  ");
		}
		std::cout<<std::endl;
		if (treeRoot.valid() && !printOutName.empty()) {
			std::ofstream outFile(printOutName.c_str());
			if (!outFile) {
				UT_FAIL(("Error opening outputFile: "+printOutName).c_str());
				return false;
			}
			std::cout<<" Pretty Printing to: "<< printOutName <<std::endl;
			const XmlParser::TagList &headers(myParser.getHeaders());
			for(unsigned int i = 0; i < headers.size(); ++i)
				headers[i]->printTree(outFile, -1, true);
			treeRoot->printTree(outFile, 100, true);
		}
	}
	Cosmos::CpuTickTime stopTime;
	std::cout << "ParseTime: "<<Cosmos::SecondsValue(stopTime.time(startTime))<<", FileCount= "<<fileCount;
	if (!openErrs.empty())   std::cout <<", openErrs= " <<openErrs.size();
	if (!emptyFiles.empty()) std::cout <<", emptyFiles= "<<emptyFiles.size();
	if (!parseErrs.empty())  std::cout <<", parseErrs= "<<parseErrCount;
	std::cout<<std::endl;
	if (displayEmpty) displayFiles(std::cout, emptyFiles, "EmptyFiles");

	displayFiles(std::cerr, openErrs,  "OpenErrors");
	for(ParseErrMap::iterator itr(parseErrs.begin()); itr != parseErrs.end(); ++itr)
		displayFiles(std::cerr, itr->second, "ParseError::"+parseErrNames[itr->first]);

	if (!openErrs.empty() || !parseErrs.empty()) {
		std::string badFile;
		if (!openErrs.empty()) badFile = openErrs.front();
		else badFile = parseErrs.begin()->second.front();
		std::cout<<std::endl;
		std::cerr << "Xml errors detected, first bad file: \n  "<<badFile<<std::endl;
		UT_FAIL(("Xml errors detected, first bad file: \n  "+badFile+"\n").c_str());
		return false;
	}
	return true;
}

//----------------------------------------------------------------------------------
void XmlParserTest::Run()
{
	if (doCheckHelpers) {
		UT_CONFIRM(testHelpers());
		std::cout << std::endl;
	}
	if (doFileScan) {
		UT_CONFIRM(scanXmlFiles());
		std::cout << std::endl;
	}
	else std::cout << "No files given for scanning."<< std::endl;
}

int main(int argc, char*argv[])
{
	XmlParserTest test(argc, argv);
	test.DoRun();
}
