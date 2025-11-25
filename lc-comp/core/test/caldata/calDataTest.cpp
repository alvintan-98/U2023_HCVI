//#include "cosmlib/unit_test/UnitTest.h"
#include "corelib/caldata/CalData.h"
#include "corelib/caldata/CalFile.h"
#include "cosmlib/exception/Exceptions.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/time/CpuTickTime.h"
#include "cosmlib/time/MicroSecDelay.h"

#include <sstream>
#include <fstream>

#ifdef _WINDOWS
#define getErrNum() errno
#else
#include <errno.h>
#define getErrNum() errno
#endif

using namespace LTXC;
using Core::CalData;

//----------------------------------------------------------------------------------
class CalDataTest //: public Cosmos::UnitTest
{
public:
	CalDataTest(int argc, char *argv[]);
	~CalDataTest() {};
	void Run();

private:
	typedef std::vector<std::string> StringList;

	bool doTest(std::ostream &estr, bool passed, const char *text);

	bool createCalData();		// Creation of default caldata.
	bool accessCalData();		// Read only access testing (Runtime).
	bool updateCalData();		// Update    access testing (CalMode).

	bool upprevCalData();		// UpRev   cal data testing Load time.
	bool dwnrevCalData();		// DownRev cal data testing Save time.

	bool scanCalFiles();		// Scan a series of calfile for load speed.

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
	bool doRevCheck;
	bool doCalAccess;
};

//----------------------------------------------------------------------------------
CalDataTest::CalDataTest(int argc, char *argv[]):
	pipeIn(0), fileItr(fileList.end()),
	displayAll(false), displayEmpty(false), 
	doFileScan(false), doRevCheck(false), doCalAccess(false)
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
	Cosmos::BaseException::clearException();
	if (error)
		printHelp();
}

bool CalDataTest::processInput(int argc, char *argv[])
{
	doRevCheck = true;
	doCalAccess = true;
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
				for(unsigned int x = 0, y = 0; x < tnames.size(); x = y) {
					y = tnames.find_first_of(',',x);
					if (y == std::string::npos) y = tnames.size();
					countList.push_back(tnames.substr(x,y-x));
					y++;
				}
			}
			else error = true;
		}
		else if (token == "displayall") displayAll   = 1;
		else if (token == "dispempty")  displayEmpty = 1;
		else if (token == "norevcheck") doRevCheck   = false;
		else if (token == "nocalcheck") doCalAccess  = false;
		else error = 1;
	}
	fileItr = fileList.begin();
	if (pipeIn || (fileItr != fileList.end())) doFileScan = true;
	else {
		doFileScan = false;
		if (!doRevCheck && !doCalAccess) error = 1;
	}
	if (error) doCalAccess = doRevCheck = doFileScan = false;
	return (error);
}

void CalDataTest::printHelp() {
	std::cout << std::endl
			  << " calDataTest [options] calFile1 [calFile2 ...]: "           << std::endl
			  << "  -pause         :: Pause with CIN for attaching debugger." << std::endl
			  << "  -noCalCheck    :: Do not run data access tests."          << std::endl
			  << "  -noRevCheck    :: Do not run revision handling tests."    << std::endl
			  << "  -displayall    :: Display full tree info."                << std::endl
			  << "  -dispEmpty     :: Display empty fileNames."               << std::endl
			  << "  -list <fName>  :: File containing list of patterns to load (1 per line)"  << std::endl
			  << "                 :: Use - to pipe in file list."  << std::endl
			  << "  -prettyPrint <fileName> :: Pretty print the xml to file." << std::endl
			  << "  -count <t1,t2,t3> :: Count # sections for each token."    << std::endl
			  << std::endl;
}

void CalDataTest::displayFiles(std::ostream &ostr, const StringList &flist, const std::string &name) {
	if (flist.empty()) return;
	ostr<< "**** "<<name<<" fileList:"<<std::endl;
	for(unsigned int i = 0; i < flist.size(); ++i)
		ostr<< "  "<<flist[i]<<std::endl;
}

std::string CalDataTest::getNextFile() {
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
bool CalDataTest::doTest(std::ostream &estr, bool passed, const char *condition_text)
{
	if (!passed)         estr<< "**Fail:"<<condition_text<<std::endl;
	else if (displayAll) estr<< "  Pass:"<<condition_text<<std::endl;
	return !passed;
}
// Run via a #define macro so the condition text is captured.
#define DoMyTest(estr, condition) doTest(estr, condition, #condition)

//-------------------------------------------------------------------------------
namespace {
	const int dfltSegTbl[] = { 0x2030,0x4010,0x6020,0x5886,
							   0x7132,0x8a3f,0x9f45,0xa913,
							   0xb132,0xba3f,0xc345,0xc913,
							   0xd132,0xda3f,0xdf45,0xe913,
							   0xf012 };
	const Cosmos::ConstArrayOfInt dfltSegArr
	  (dfltSegTbl, (int)(sizeof(dfltSegTbl)/sizeof(unsigned int)), false);
}

void defaultGainOffsI(CalData::Element &cal) {
	cal.create("Gain",CalData::Element::IValue).setDefault((int)0x8000);	// Mid-range value

	cal.create("Offs",CalData::Element::IValue).setDefault((int)0x0000);	// O offset.
}
void defaultSegTbl(const Cosmos::Token &t, CalData::Element &cal) {
	cal.create(t,CalData::Element::IArray).setDefault(dfltSegArr);
}

void defaultChanDC(CalData::Element &chanCal)
{
	CalData::Element &pmuppIRng(chanCal.create("PmuPP").create("IRange",CalData::Element::Table));
	for(int irng(0); irng<4; ++irng)
		defaultGainOffsI(pmuppIRng.create(irng));

	defaultGainOffsI(chanCal.create("PmuPP").create("VForce"));
	defaultGainOffsI(chanCal.create("PmuPP").create("VMeas"));

	chanCal.create("DCL").create("VIH",CalData::Element::IArray).setDefault(dfltSegArr);
	chanCal.create("DCL").create("VIL",CalData::Element::IArray).setDefault(dfltSegArr);
	chanCal.create("DCL").create("VOH",CalData::Element::IArray).setDefault(dfltSegArr);
	chanCal.create("DCL").create("VOL",CalData::Element::IArray).setDefault(dfltSegArr);
	chanCal.create("DCL").create("VCH",CalData::Element::IArray).setDefault(dfltSegArr);
	chanCal.create("DCL").create("VCL",CalData::Element::IArray).setDefault(dfltSegArr);
	chanCal.create("DCL").create("VTerm",CalData::Element::IArray).setDefault(dfltSegArr);
	chanCal.create("DCL").create("VRef",CalData::Element::IArray).setDefault(dfltSegArr);
	chanCal.create("DCL").create("IOH",CalData::Element::IArray).setDefault(dfltSegArr);
	chanCal.create("DCL").create("IOL",CalData::Element::IArray).setDefault(dfltSegArr);
}

bool CalDataTest::createCalData()
{								// Creation of default caldata.

	std::cout<<"Starting creation"<<std::endl;	

	Cosmos::CpuTickTime startTime;
	bool failed(false);
	CalData myData;
	myData.setContainer(new Core::CalFile("tmpCalnew.xml"));
	CalData::Element &root(myData.writeAccess());

	CalData::Element &chanCal(root.create("Channel",CalData::Element::Table));
	for(int chan(0); chan<4; ++chan)
		defaultChanDC(chanCal.create(chan));

	const Cosmos::ArrayOfDouble dfltPwrLine(16);
	for(int dim1(0); dim1<4; ++dim1) 
		for(int dim2(0); dim2<4; ++dim2) 
			root.create("RfPower").
				create("SettingA",CalData::Element::Table).
				create(dim1,CalData::Element::Table).
				create(dim2,CalData::Element::DArray).setDefault(dfltPwrLine);

	for(int dim1(0); dim1<4; ++dim1) 
		for(int dim2(0); dim2<4; ++dim2) 
			root.create("RfPower").
				create("SettingB",CalData::Element::Table).
				create(dim1,CalData::Element::Table).
				create(dim2,CalData::Element::DArray).setDefault(dfltPwrLine);

	for(int dim1(0); dim1<4; ++dim1) 
		for(int dim2(0); dim2<4; ++dim2) 
			root.create("RfPower").
				create("SettingC",CalData::Element::Table).
				create(dim1,CalData::Element::Table).
				create(dim2,CalData::Element::DArray).setDefault(dfltPwrLine);

	root.create("RfPower").create("ScaleA").create("Offs" ,CalData::Element::DValue).setDefault(911.8);
	root.create("RfPower").create("ScaleA").create("Power",CalData::Element::DValue).setDefault(911.8);
	root.create("RfPower").create("ScaleA").create("Ratio",CalData::Element::DArray).setDefault(dfltPwrLine);
	root.create("RfPower").create("ScaleB").create("Offs" ,CalData::Element::DValue).setDefault(911.8);
	root.create("RfPower").create("ScaleB").create("Power",CalData::Element::DValue).setDefault(911.8);
	root.create("RfPower").create("ScaleB").create("Ratio",CalData::Element::DArray).setDefault(dfltPwrLine);
	root.create("RfPower").create("ScaleC").create("Offs" ,CalData::Element::DValue).setDefault(911.8);
	root.create("RfPower").create("ScaleC").create("Power",CalData::Element::DValue).setDefault(911.8);
	root.create("RfPower").create("ScaleC").create("Ratio",CalData::Element::DArray).setDefault(dfltPwrLine);

	std::cout<<"Starting save"<<std::endl;	
	myData.save();
	std::cout<<"Done with save"<<std::endl;	
	return true;

	Cosmos::CpuTickTime endTime;
	//if (failed || displayAll)
	//std::cout << ostr.str();
	std::cout << "createCalData: "<<Cosmos::SecondsValue(endTime.time(startTime))<<std::endl;
	return !failed;
}

double accessChanDC(const CalData::Element &chanCal)
{
	double sum(0);
	CalData::Element &pmuppIRng();
	for(int irng(0); irng<4; ++irng) {
		sum += chanCal["PmuPP.IRange"][irng]["Gain"].getD();
		sum += chanCal["PmuPP.IRange"][irng]["Offs"].getD();
	}
	sum += chanCal["PmuPP.VForce.Gain"].getD();
	sum += chanCal["PmuPP.VForce"]["Offs"].getD();
	sum += chanCal["PmuPP.VMeas.Gain"].getD();
	sum += chanCal["PmuPP"]["VMeas.Offs"].getD();

	for(int i(0); i < dfltSegArr.size(); ++i) {
		sum += chanCal["DCL.VIH"  ].getI(i);
		sum += chanCal["dCL.VIL"  ].getI(i);
		sum += chanCal["DcL.VOH"  ].getI(i);
		sum += chanCal["DCl.VOL"  ].getI(i);
		sum += chanCal["dcL.vCh"  ].getI(i);
		sum += chanCal["DCL.vCL"  ].getI(i);
		sum += chanCal["DCL.vTERm"].getI(i);
		sum += chanCal["dcL.vrEf" ].getI(i);
		sum += chanCal["DCL.Iol"  ].getI(i);
		sum += chanCal["DCL.ioH"  ].getI(i);
	}
	return sum;
}

bool CalDataTest::accessCalData()
{	// Read only access testing (Runtime)
	Cosmos::CpuTickTime startTime;
	bool failed(false);
	CalData myData;
	myData.setContainer(new Core::CalFile("tmpCalnew.xml"));

	std::cout<<"Starting read"<<std::endl;	
	myData.load(true);
	std::cout<<"Done with load"<<std::endl;	

	double sum(0);
	const CalData::Element &root(myData.root());
	const CalData::Element &chanCal(root["Channel"]);
	for(int chan(0); chan<4; ++chan)
		sum += accessChanDC(chanCal[chan]);

	for(int dim1(0); dim1<4; ++dim1) 
		for(int dim2(0); dim2<4; ++dim2) 
			for(int dim3(0); dim3<16; ++dim3) 
				sum += root["RfPower.SettingA"][dim1][dim2].getD(dim3);

	for(int dim1(0); dim1<4; ++dim1) 
		for(int dim2(0); dim2<4; ++dim2) 
			for(int dim3(0); dim3<16; ++dim3) 
				sum += root["RfPower.SettingB"][dim1][dim2].getDArray()[dim3];

	for(int dim1(0); dim1<4; ++dim1) 
		for(int dim2(0); dim2<4; ++dim2) 
			for(int dim3(0); dim3<16; ++dim3) 
				sum += root["RfPower.SettingC"][dim1][dim2].getD(dim3);

	sum += root["RfPower.ScaleA.Offs"].getD();
	sum += root["RfPower"]["ScaleA.Power"].getD();
	sum += root["RfPower.ScaleA"]["Ratio"].getD(15);
	sum += root["RfPower.ScaleB.Offs"].getD();
	sum += root["RfPower.ScaleB.Power"].getD();
	sum += root["RfPower.ScaleB.Ratio"].getD(15);
	sum += root["RfPower.ScaleC.Offs"].getD();
	sum += root["RfPower.ScaleC.Power"].getD();
	sum += root["RfPower.ScaleC.Ratio"].getD(15);

	std::cout<<"Starting save "<<sum<<std::endl;	
	myData.save();
	std::cout<<"Done with save"<<std::endl;	

	myData.writeAccess()["RfPower.ScaleB.Offs"].setD(102.23);
	myData.writeAccess()["RfPower.ScaleB.Ratio"].setD(-120.3,15);
	myData.writeAccess()["RfPower.ScaleB.Ratio"].setD(65.312913081,5);
	myData.setContainer(new Core::CalFile("tmpCalUpd.xml"));
	std::cout<<"Starting update save "<<sum<<std::endl;	
	myData.save();
	std::cout<<"Done with update save"<<std::endl;	

	return true;

	Cosmos::CpuTickTime endTime;
	//if (failed || displayAll)
	//std::cout << ostr.str();
	std::cout << "createCalData: "<<Cosmos::SecondsValue(endTime.time(startTime))<<std::endl;
	return !failed;
}

bool CalDataTest::updateCalData()
{	// Update access testing (Calmode)
	return true;
}

bool CalDataTest::upprevCalData()
{	// UpRev cal data testing (Load time)
	return true;
}

bool CalDataTest::dwnrevCalData()
{	// DownRev cal data testing (Save time)
	return true;
}

//-------------------------------------------------------------------------------
bool CalDataTest::scanCalFiles()
{
	int fileCount(0);

	std::string outName(printOutName);
	while(true) {
		const std::string &fname(getNextFile());
		if (fname.empty()) break;

		++fileCount;
		Cosmos::CpuTickTime tTime; 
		{
			CalData myData;
			myData.setContainer(new Core::CalFile(fname));
			myData.load(true);
			myData.root().displayInfo(std::cout, 0, "  ");

			if (!outName.empty()) {
				Cosmos::CpuTickTime startTime; 
				myData.setContainer(new Core::CalFile(outName));
				myData.save();
				Cosmos::CpuTickTime stopTime; 
				std::cout<<" Output saved to: "<<outName<<", time= "<<Cosmos::SecondsValue(stopTime.time(startTime))<<std::endl;
			}
		}
		Cosmos::CpuTickTime totalTime; 
		std::cout<<" Totaltime: "<<Cosmos::SecondsValue(totalTime.time(tTime))<<std::endl;
	}
	return true;
}

//----------------------------------------------------------------------------------
#define UT_CONFIRM(x) x

void CalDataTest::Run()
{
	if (doCalAccess) {
		UT_CONFIRM(createCalData()); // Creation of default caldata.
		Cosmos::MicroSecDelay::wait(1000000); // Sleep 1 sec to assure date-stamp change. 
		UT_CONFIRM(accessCalData()); // Read only access testing (Runtime).
		UT_CONFIRM(updateCalData()); // Update    access testing (CalMode).
		std::cout << std::endl;
	}
	if (doRevCheck) {
		UT_CONFIRM(upprevCalData()); // UpRev   cal data testing Load time.
		UT_CONFIRM(dwnrevCalData()); // DownRev cal data testing Save time.
		std::cout << std::endl;
	}
	if (doFileScan) {
		UT_CONFIRM(scanCalFiles());
		std::cout << std::endl;
	}
	else std::cout << "No files given for scanning."<< std::endl;
}

int main(int argc, char*argv[])
{
	CalDataTest test(argc, argv);
	//test.DoRun();
	try {
		test.Run();
		return 0;
	}
	catch(Cosmos::BaseException &err) {
		std::cout<<"Caught Cosmos exception:"<<std::endl
				 <<err.what()<<std::endl;
		return -1;
	}
	catch(std::exception &err) {
		std::cout<<"Caught STD exception:"<<std::endl
				 <<err.what()<<std::endl;
		return -2;
	}
	catch(...) {
		std::cout<<"**************************************"<<std::endl
				 <<"*******Caught unknown exception*******"<<std::endl
				 <<Cosmos::ErrorData::getSysErrNumString(getErrNum())<<std::endl
				 <<std::endl;
		return -3;
	}
	Cosmos::BaseException::clearException();
	return -4;
}
