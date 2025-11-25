#include "cosmlib/unit_test/UnitTest.h"
#include "cosmlib/file/DirectoryTree.h"

#include <vector>

using namespace LTXC;
using Cosmos::DirectoryTree;
using Cosmos::FileUtil;

//----------------------------------------------------------------------------------
class FileSupportTest : public Cosmos::UnitTest
{
public:
	FileSupportTest(int argc, char *argv[]);
	~FileSupportTest() {}
	void Run();

private:
	FileSupportTest(const FileSupportTest&);
	FileSupportTest &operator=(const FileSupportTest&);

	void testFileUtil();
	void testSelectionDirectoryTree();
	void testRevedDataDirectoryTree();

	bool processInput(int argc, char *argv[]);
	void printHelp();

	bool diffForce;
	bool skipTest;
};

//----------------------------------------------------------------------------------
FileSupportTest::FileSupportTest(int argc, char *argv[]):
	diffForce(false), skipTest(false)
{
	try {
		skipTest = processInput(argc, argv);
	}
	catch (char *str) {
		std::cout << "Err caught in processing Input args" << std::endl;
		std::cout << " " << str << std::endl;
		skipTest = 1;
	}
	if (skipTest)
		printHelp();
}

bool FileSupportTest::processInput(int argc, char *argv[])
{
	bool error = false;
	for (int i = 1; ((i < argc) && (!error)); i++) {
		char c, *cptr = argv[i];
		if ((c = *cptr++) != '-') return (1);

		std::string token;
		while (((c = *cptr++) != 0) && (c != '='))
			token += tolower(c);	// Force input tokens to lowercase.

		if      (token == "forcediff") diffForce = 1;
		else if (token == "pause") {
			std::cout << "Pausing, waiting for return::";
			std::string tmpIn;
			std::cin >> tmpIn;
			std::cout << std::endl;
		}
	}
	return (error);
}

//------------------------------------------------------------------------------------------------
void FileSupportTest::printHelp()
{
	std::cout << std::endl
			  << " FileSupportTest parameters: "                           << std::endl
			  << "  -forceDiff  :: Force output diff for comparison display." << std::endl
			  << "  -pause      :: Pause with CIN for attaching debugger." << std::endl
			  << std::endl;
}

//----------------------------------------------------------------------------------
void FileSupportTest::Run()
{
	if (skipTest) {
		UT_FAIL("Tests Skipped.");
		return;
	}
	// Run all the tests
	testFileUtil();
	std::cout << std::endl;
	testRevedDataDirectoryTree();
	std::cout << std::endl;
	testSelectionDirectoryTree();
	std::cout << std::endl;
	
	if (diffForce) std::cout << std::endl
							 << "xxxx Forcing Diff for unitTesting compare dump. xxxx"<<std::endl;
}

//----------------------------------------------------------------------------------
void FileSupportTest::testFileUtil()
{
	std::cout<<" Testing FileUtil"<<std::endl;

	std::string sName1("name1.tmp");
	FileUtil::PathName pName1(sName1);
	UT_CONFIRM(pName1 == sName1);

	std::string sName2("   name1.tmp     ");
	FileUtil::PathName pName2(sName2);
	UT_CONFIRM(pName2 != sName2); // Verify ws stripping occured.
	UT_CONFIRM(pName2 == pName1);

	//--------------------------------------------------------------------
	std::string sVer1("dira/dirb\\dirc/name1.tmp");
	FileUtil::PathName pVer1(sVer1);
	std::cout<<"// name="<<sVer1<<", pname="<<pVer1<<", len="<<pVer1.length()<<std::endl;
	UT_CONFIRM(pVer1 != sVer1);
	UT_CONFIRM(pVer1.length()==24);
	UT_CONFIRM(pVer1[ 4] == FileUtil::PathName::seperator());
	UT_CONFIRM(pVer1[ 9] == FileUtil::PathName::seperator());
	UT_CONFIRM(pVer1[14] == FileUtil::PathName::seperator());

	//--------------------------------------------------------------------
	std::cout<<std::endl;
	std::string sgoodParts1("/usr/data1/dir2/testData.123.stf");
	FileUtil::NameParts goodParts1 (sgoodParts1);
	FileUtil::NameParts goodParts2 ("/usr/data1/dir2/aa.testData.rev22.stf");
	FileUtil::NameParts goodParts3 ("dir2/aa.testData.r44.stf");
	FileUtil::NameParts goodParts4 ("./dir2/.testData.re33.stf");

	UT_CONFIRM(goodParts1.fullPath()  == FileUtil::PathName(sgoodParts1));
	UT_CONFIRM(goodParts1.parentDir() == FileUtil::PathName("/usr/data1/dir2/"));
	UT_CONFIRM(goodParts1.fileName()  == "testData.123.stf");
	UT_CONFIRM(goodParts1.baseName()  == "testData");
	UT_CONFIRM(goodParts1.numericId() == 123);
	UT_CONFIRM(goodParts1.extension() == "stf");

	UT_CONFIRM(goodParts2.parentDir() == FileUtil::PathName("/usr/data1/dir2/"));
	UT_CONFIRM(goodParts2.fileName()  == "aa.testData.rev22.stf");
	UT_CONFIRM(goodParts2.baseName()  == "aa.testData");
	UT_CONFIRM(goodParts2.numericId() == 22);
	UT_CONFIRM(goodParts2.extension() == "stf");

	UT_CONFIRM(goodParts3.parentDir() == FileUtil::PathName("dir2/"));
	UT_CONFIRM(goodParts3.fileName()  == "aa.testData.r44.stf");
	UT_CONFIRM(goodParts3.baseName()  == "aa.testData");
	UT_CONFIRM(goodParts3.numericId() == 44);
	UT_CONFIRM(goodParts3.extension() == "stf");

	UT_CONFIRM(goodParts4.parentDir() == FileUtil::PathName("./dir2/"));
	UT_CONFIRM(goodParts4.fileName()  == ".testData.re33.stf");
	UT_CONFIRM(goodParts4.baseName()  == ".testData");
	UT_CONFIRM(goodParts4.numericId() == 33);
	UT_CONFIRM(goodParts4.extension() == "stf");

	//--------------------------------------------------------------------
	std::cout<<std::endl;
	FileUtil::NameParts noNumParts1("aa.testData.22r.stf");
	FileUtil::NameParts noNumParts2(".testData.a21.stf");
	FileUtil::NameParts noNumParts3("testData.r55");

	UT_CONFIRM(noNumParts1.parentDir().empty());
	UT_CONFIRM(noNumParts1.fileName()  == "aa.testData.22r.stf");
	UT_CONFIRM(noNumParts1.baseName()  == "aa.testData.22r");
	UT_CONFIRM(noNumParts1.numericId() == 0);
	UT_CONFIRM(noNumParts1.extension() == "stf");

	UT_CONFIRM(noNumParts2.parentDir().empty());
	UT_CONFIRM(noNumParts2.fileName()  == ".testData.a21.stf");
	UT_CONFIRM(noNumParts2.baseName()  == ".testData.a21");
	UT_CONFIRM(noNumParts2.numericId() == 0);
	UT_CONFIRM(noNumParts2.extension() == "stf");

	UT_CONFIRM(noNumParts3.parentDir().empty());
	UT_CONFIRM(noNumParts3.fileName()  == "testData.r55");
	UT_CONFIRM(noNumParts3.baseName()  == "testData");
	UT_CONFIRM(noNumParts3.numericId() == 55);
	UT_CONFIRM(noNumParts3.extension() == "");

	//--------------------------------------------------------------------
	std::cout<<std::endl;
	FileUtil::NameParts noExtParts1("testData_22r_stf");
	FileUtil::NameParts noExtParts2("/usr/testData");

	UT_CONFIRM(noExtParts1.parentDir().empty());
	UT_CONFIRM(noExtParts1.fileName()  == "testData_22r_stf");
	UT_CONFIRM(noExtParts1.baseName()  == noExtParts1.baseName());
	UT_CONFIRM(noExtParts1.numericId() == 0);
	UT_CONFIRM(noExtParts1.extension().empty());

	UT_CONFIRM(noExtParts2.parentDir() == FileUtil::PathName("/usr/"));
	UT_CONFIRM(noExtParts2.fileName()  == "testData");
	UT_CONFIRM(noExtParts2.baseName()  == noExtParts2.baseName());
	UT_CONFIRM(noExtParts2.numericId() == 0);
	UT_CONFIRM(noExtParts2.extension().empty());

	//--------------------------------------------------------------------
	FileUtil::NameParts noFileParts1("/usr/");
	UT_CONFIRM(noFileParts1.parentDir() == FileUtil::PathName("/usr/"));
	UT_CONFIRM(noFileParts1.fileName().empty());
	UT_CONFIRM(noFileParts1.baseName().empty());
	UT_CONFIRM(noFileParts1.numericId() == 0);
	UT_CONFIRM(noFileParts1.extension().empty());

	FileUtil::NameParts noFileParts2("dir1/");
	UT_CONFIRM(noFileParts2.parentDir() == FileUtil::PathName("dir1/"));
	UT_CONFIRM(noFileParts2.fileName().empty());
	UT_CONFIRM(noFileParts2.baseName().empty());
	UT_CONFIRM(noFileParts2.numericId() == 0);
	UT_CONFIRM(noFileParts2.extension().empty());

	FileUtil::NameParts noDirParts1("/testData");
	UT_CONFIRM(noDirParts1.parentDir().empty());
	UT_CONFIRM(noDirParts1.fileName() == "testData");
	UT_CONFIRM(noDirParts1.baseName() == noDirParts1.baseName());
	UT_CONFIRM(noDirParts1.numericId() == 0);
	UT_CONFIRM(noDirParts1.extension().empty());

	FileUtil::NameParts noDirParts2("./testData");
	UT_CONFIRM(noDirParts2.parentDir() == FileUtil::PathName("./"));
	UT_CONFIRM(noDirParts2.fileName() == "testData");
	UT_CONFIRM(noDirParts2.baseName() == noDirParts2.baseName());
	UT_CONFIRM(noDirParts2.numericId() == 0);
	UT_CONFIRM(noDirParts2.extension().empty());

	FileUtil::NameParts emptyParts("");
	UT_CONFIRM(emptyParts.parentDir().empty());
	UT_CONFIRM(emptyParts.fileName().empty());
	UT_CONFIRM(emptyParts.baseName().empty());
	UT_CONFIRM(emptyParts.numericId() == 0);
	UT_CONFIRM(emptyParts.extension().empty());

	//--------------------------------------------------------------------
	//--------------------------------------------------------------------
	//!Test the misc utility methods:
	std::string tmpFName1("existenceTestFile1.txt");
	std::string tmpFName2("existenceTestFile2.txt");
	std::string tmpFName3("existenceTestFile3.txt");
	{
		std::ofstream tmpF1;
		tmpF1.open(tmpFName2.c_str(), std::ios::out);
		//       123456789012345678901234567890
		tmpF1 <<"This is a 30 char output Test!"<<std::endl;
	}
	FileUtil::deleteFile(tmpFName1);
	FileUtil::deleteFile(tmpFName3);
	std::cout << "// SizeTest: "<<tmpFName1<<" = "<<FileUtil::getFileSize(tmpFName1)<<std::endl;
	std::cout << "// SizeTest: "<<tmpFName2<<" = "<<FileUtil::getFileSize(tmpFName2)<<std::endl;
	std::cout << "// SizeTest: "<<tmpFName3<<" = "<<FileUtil::getFileSize(tmpFName3)<<std::endl;
	
	UT_CONFIRM(!FileUtil::fileExists(tmpFName1));
	UT_CONFIRM( FileUtil::fileExists(tmpFName2));
	UT_CONFIRM(!FileUtil::fileExists(tmpFName3));

	UT_CONFIRM(FileUtil::getFileSize(tmpFName1) <= 0);
	UT_CONFIRM(FileUtil::getFileSize(tmpFName2) >= 30);
	UT_CONFIRM(FileUtil::getFileSize(tmpFName3) <= 0);

	UT_CONFIRM(!FileUtil::canAccessFile(tmpFName1, false));
	UT_CONFIRM( FileUtil::canAccessFile(tmpFName2, false));
	UT_CONFIRM(!FileUtil::canAccessFile(tmpFName3, false));

	UT_CONFIRM(!FileUtil::fileExists(tmpFName1));
	UT_CONFIRM( FileUtil::fileExists(tmpFName2));
	UT_CONFIRM(!FileUtil::fileExists(tmpFName3));

	UT_CONFIRM( FileUtil::deleteFile(tmpFName2));

	UT_CONFIRM(!FileUtil::fileExists(tmpFName1));
	UT_CONFIRM(!FileUtil::fileExists(tmpFName2));
	UT_CONFIRM(!FileUtil::fileExists(tmpFName3));
}

//----------------------------------------------------------------------------------
void FileSupportTest::testSelectionDirectoryTree()
{
	std::cout<<" Testing Selection DirectoryTree"<<std::endl;

	DirectoryTree selectTree("../exampleSelectionDirectoryTree"); 
	selectTree.searchAndFillTree("");
	std::cout<<"  Working set:"<<std::endl;	
	selectTree.displayTree(std::cout, "//   ");
	std::vector<std::string> flist;
	selectTree.getFiles(flist);
	UT_CONFIRM(flist.size() == 18);

	DirectoryTree::GuideList guideList;
	guideList.push_back(DirectoryTree::GuideDir("TypeA"));  // Toplevel is not optional in test-case example.
	guideList.push_back(DirectoryTree::GuideDir("Rev1",true)); // Indicate Rev1 selection requested.
	guideList.push_back(DirectoryTree::GuideDir("ModX_Rev2",true)); // Indicate ModX specialization request.
	FileUtil::PathName foundFile("");

	std::cout<<std::endl;
	UT_CONFIRM(guideList[0]=="TypeA");
	UT_CONFIRM(guideList[1]=="Rev1");
	UT_CONFIRM(guideList[2]=="ModX_Rev2");
	UT_CONFIRM(selectTree.findFile("nameA",".cod",guideList,foundFile));
	UT_CONFIRM(foundFile == FileUtil::PathName("../exampleSelectionDirectoryTree/TypeA/nameA.cod")); 
	UT_CONFIRM(selectTree.findFile("nameB",".cod",guideList,foundFile));
	UT_CONFIRM(foundFile == FileUtil::PathName("../exampleSelectionDirectoryTree/TypeA/nameB.cod")); 
	UT_CONFIRM(selectTree.findFile("nameC",".cod",guideList,foundFile));
	UT_CONFIRM(foundFile == FileUtil::PathName("../exampleSelectionDirectoryTree/TypeA/nameC.cod")); 
	UT_CONFIRM(selectTree.findFile("nameD",".cod",guideList,foundFile));
	UT_CONFIRM(foundFile == FileUtil::PathName("../exampleSelectionDirectoryTree/TypeA/nameD.cod")); 

	std::cout<<std::endl;
	guideList[1]=DirectoryTree::GuideDir("Rev2",true);
	UT_CONFIRM(guideList[0]=="TypeA");
	UT_CONFIRM(guideList[1]=="Rev2");
	UT_CONFIRM(guideList[2]=="ModX_Rev2");
	UT_CONFIRM(selectTree.findFile("nameA",".cod",guideList,foundFile));
	UT_CONFIRM(foundFile == FileUtil::PathName("../exampleSelectionDirectoryTree/TypeA/nameA.cod")); 
	UT_CONFIRM(selectTree.findFile("nameB",".cod",guideList,foundFile));
	UT_CONFIRM(foundFile == FileUtil::PathName("../exampleSelectionDirectoryTree/TypeA/Rev2/nameB.cod")); 
	UT_CONFIRM(selectTree.findFile("nameC",".cod",guideList,foundFile));
	UT_CONFIRM(foundFile == FileUtil::PathName("../exampleSelectionDirectoryTree/TypeA/nameC.cod")); 
	UT_CONFIRM(selectTree.findFile("nameD",".cod",guideList,foundFile));
	UT_CONFIRM(foundFile == FileUtil::PathName("../exampleSelectionDirectoryTree/TypeA/Rev2/nameD.cod")); 

	std::cout<<std::endl;
	guideList[1]=DirectoryTree::GuideDir("Rev3",true);
	UT_CONFIRM(guideList[0]=="TypeA");
	UT_CONFIRM(guideList[1]=="Rev3");
	UT_CONFIRM(guideList[2]=="ModX_Rev2");
	UT_CONFIRM(selectTree.findFile("nameA",".cod",guideList,foundFile));
	UT_CONFIRM(foundFile == FileUtil::PathName("../exampleSelectionDirectoryTree/TypeA/nameA.cod")); 
	UT_CONFIRM(selectTree.findFile("nameB",".cod",guideList,foundFile));
	UT_CONFIRM(foundFile == FileUtil::PathName("../exampleSelectionDirectoryTree/TypeA/Rev2/nameB.cod")); 
	UT_CONFIRM(selectTree.findFile("nameC",".cod",guideList,foundFile));
	UT_CONFIRM(foundFile == FileUtil::PathName("../exampleSelectionDirectoryTree/TypeA/nameC.cod")); 
	UT_CONFIRM(selectTree.findFile("nameD",".cod",guideList,foundFile));
	UT_CONFIRM(foundFile == FileUtil::PathName("../exampleSelectionDirectoryTree/TypeA/Rev2/nameD.cod")); 

	std::cout<<std::endl;
	guideList[1]=DirectoryTree::GuideDir("Rev4",true);
	UT_CONFIRM(guideList[0]=="TypeA");
	UT_CONFIRM(guideList[1]=="Rev4");
	UT_CONFIRM(guideList[2]=="ModX_Rev2");
	UT_CONFIRM(selectTree.findFile("nameA",".cod",guideList,foundFile));
	UT_CONFIRM(foundFile == FileUtil::PathName("../exampleSelectionDirectoryTree/TypeA/nameA.cod")); 
	UT_CONFIRM(selectTree.findFile("nameB",".cod",guideList,foundFile));
	UT_CONFIRM(foundFile == FileUtil::PathName("../exampleSelectionDirectoryTree/TypeA/Rev2/nameB.cod")); 
	UT_CONFIRM(selectTree.findFile("nameC",".cod",guideList,foundFile));
	UT_CONFIRM(foundFile == FileUtil::PathName("../exampleSelectionDirectoryTree/TypeA/Rev4/nameC.cod")); 
	UT_CONFIRM(selectTree.findFile("nameD",".cod",guideList,foundFile));
	UT_CONFIRM(foundFile == FileUtil::PathName("../exampleSelectionDirectoryTree/TypeA/Rev4/nameD.cod")); 

	std::cout<<std::endl;
	guideList[0]=DirectoryTree::GuideDir("TypeB");
	guideList[1]=DirectoryTree::GuideDir("Rev1",true);
	UT_CONFIRM(guideList[0]=="TypeB");
	UT_CONFIRM(guideList[1]=="Rev1");
	UT_CONFIRM(guideList[2]=="ModX_Rev2");
	UT_CONFIRM(selectTree.findFile("nameA",".cod",guideList,foundFile));
	UT_CONFIRM(foundFile == FileUtil::PathName("../exampleSelectionDirectoryTree/TypeB/nameAanyTextHere.cod")); 
	UT_CONFIRM(selectTree.findFile("nameB",".cod",guideList,foundFile));
	UT_CONFIRM(foundFile == FileUtil::PathName("../exampleSelectionDirectoryTree/TypeB/nameB.cod")); 
	UT_CONFIRM(selectTree.findFile("nameC",".cod",guideList,foundFile));
	UT_CONFIRM(foundFile == FileUtil::PathName("../exampleSelectionDirectoryTree/TypeB/nameC.cod")); 

	std::cout<<std::endl;
	guideList[2]=DirectoryTree::GuideDir("ModX_Rev3",true);
	UT_CONFIRM(guideList[0]=="TypeB");
	UT_CONFIRM(guideList[1]=="Rev1");
	UT_CONFIRM(guideList[2]=="ModX_Rev3");
	UT_CONFIRM(selectTree.findFile("nameA",".cod",guideList,foundFile));
	UT_CONFIRM(foundFile == FileUtil::PathName("../exampleSelectionDirectoryTree/TypeB/nameAanyTextHere.cod")); 
	UT_CONFIRM(selectTree.findFile("nameB",".cod",guideList,foundFile));
	std::cout<<foundFile<<std::endl;
	UT_CONFIRM(foundFile == FileUtil::PathName("../exampleSelectionDirectoryTree/TypeB/ModX_Rev3/nameB.cod")); 
	UT_CONFIRM(selectTree.findFile("nameC",".cod",guideList,foundFile));
	UT_CONFIRM(foundFile == FileUtil::PathName("../exampleSelectionDirectoryTree/TypeB/nameC.cod")); 

	std::cout<<std::endl;
	guideList[1]=DirectoryTree::GuideDir("Rev3",true);
	guideList[2]=DirectoryTree::GuideDir("ModX_Rev4",true);
	UT_CONFIRM(guideList[0]=="TypeB");
	UT_CONFIRM(guideList[1]=="Rev3");
	UT_CONFIRM(guideList[2]=="ModX_Rev4");
	UT_CONFIRM(selectTree.findFile("nameA",".cod",guideList,foundFile));
	UT_CONFIRM(foundFile == FileUtil::PathName("../exampleSelectionDirectoryTree/TypeB/nameAanyTextHere.cod")); 
	UT_CONFIRM(selectTree.findFile("nameB",".cod",guideList,foundFile));
	UT_CONFIRM(foundFile == FileUtil::PathName("../exampleSelectionDirectoryTree/TypeB/ModX_Rev3/nameB.cod")); 
	UT_CONFIRM(selectTree.findFile("nameC",".cod",guideList,foundFile));
	UT_CONFIRM(foundFile == FileUtil::PathName("../exampleSelectionDirectoryTree/TypeB/nameC.cod")); 

	std::cout<<std::endl;
	guideList[0]=DirectoryTree::GuideDir("TypeC");
	guideList[1]=DirectoryTree::GuideDir("Rev2",true);
	guideList[2]=DirectoryTree::GuideDir("ModX_Rev2",true);
	UT_CONFIRM(guideList[0]=="TypeC");
	UT_CONFIRM(guideList[1]=="Rev2");
	UT_CONFIRM(guideList[2]=="ModX_Rev2");
	UT_CONFIRM(selectTree.findFile("nameA",".cod",guideList,foundFile));
	UT_CONFIRM(foundFile == FileUtil::PathName("../exampleSelectionDirectoryTree/TypeC/nameA.cod")); 
	UT_CONFIRM(selectTree.findFile("nameB",".cod",guideList,foundFile));
	UT_CONFIRM(foundFile == FileUtil::PathName("../exampleSelectionDirectoryTree/TypeC/nameB.cod")); 
	UT_CONFIRM(selectTree.findFile("nameC",".cod",guideList,foundFile));
	UT_CONFIRM(foundFile == FileUtil::PathName("../exampleSelectionDirectoryTree/TypeC/nameC.cod")); 

	std::cout<<std::endl;
	guideList[1]=DirectoryTree::GuideDir("Rev3",true);
	UT_CONFIRM(guideList[0]=="TypeC");
	UT_CONFIRM(guideList[1]=="Rev3");
	UT_CONFIRM(guideList[2]=="ModX_Rev2");
	UT_CONFIRM(selectTree.findFile("nameA",".cod",guideList,foundFile));
	UT_CONFIRM(foundFile == FileUtil::PathName("../exampleSelectionDirectoryTree/TypeC/Rev3/nameA.cod")); 
	UT_CONFIRM(selectTree.findFile("nameB",".cod",guideList,foundFile));
	UT_CONFIRM(foundFile == FileUtil::PathName("../exampleSelectionDirectoryTree/TypeC/nameB.cod")); 
	UT_CONFIRM(selectTree.findFile("nameC",".cod",guideList,foundFile));
	UT_CONFIRM(foundFile == FileUtil::PathName("../exampleSelectionDirectoryTree/TypeC/Rev3/nameC.cod")); 

	std::cout<<std::endl;
	guideList[2]=DirectoryTree::GuideDir("ModX_Rev5",true);
	UT_CONFIRM(guideList[0]=="TypeC");
	UT_CONFIRM(guideList[1]=="Rev3");
	UT_CONFIRM(guideList[2]=="ModX_Rev5");
	UT_CONFIRM(selectTree.findFile("nameA",".cod",guideList,foundFile));
	UT_CONFIRM(foundFile == FileUtil::PathName("../exampleSelectionDirectoryTree/TypeC/Rev3/nameA.cod")); 
	UT_CONFIRM(selectTree.findFile("nameB",".cod",guideList,foundFile));
	UT_CONFIRM(foundFile == FileUtil::PathName("../exampleSelectionDirectoryTree/TypeC/nameB.cod")); 
	UT_CONFIRM(selectTree.findFile("nameC",".cod",guideList,foundFile));
	UT_CONFIRM(foundFile == FileUtil::PathName("../exampleSelectionDirectoryTree/TypeC/Rev3/ModX_Rev5/nameC.cod")); 

	std::cout<<std::endl;
	guideList[1]=DirectoryTree::GuideDir("Rev5",true);
	guideList[2]=DirectoryTree::GuideDir("ModX_Rev6",true);
	UT_CONFIRM(guideList[0]=="TypeC");
	UT_CONFIRM(guideList[1]=="Rev5");
	UT_CONFIRM(guideList[2]=="ModX_Rev6");
	UT_CONFIRM(selectTree.findFile("nameA",".cod",guideList,foundFile));
	UT_CONFIRM(foundFile == FileUtil::PathName("../exampleSelectionDirectoryTree/TypeC/Rev3/nameA.cod")); 
	UT_CONFIRM(selectTree.findFile("nameB",".cod",guideList,foundFile));
	UT_CONFIRM(foundFile == FileUtil::PathName("../exampleSelectionDirectoryTree/TypeC/nameB.cod")); 
	UT_CONFIRM(selectTree.findFile("nameC",".cod",guideList,foundFile));
	UT_CONFIRM(foundFile == FileUtil::PathName("../exampleSelectionDirectoryTree/TypeC/Rev3/ModX_Rev5/nameC.cod")); 

	std::cout<<std::endl;
}

//----------------------------------------------------------------------------------
void FileSupportTest::testRevedDataDirectoryTree()
{
	std::cout<<" Testing RevedData DirectoryTree"<<std::endl;

	DirectoryTree dataTree("../exampleRevedDataDirectoryTree"); 
	dataTree.searchAndFillTree("");
	std::cout<<"  Working set:"<<std::endl;	
	dataTree.displayTree(std::cout, "//   ");
	std::vector<std::string> flist;
	dataTree.getFiles(flist);
	UT_CONFIRM(flist.size() == 29);

	DirectoryTree::FileRevisionList revList;
	UT_CONFIRM(dataTree.findFiles("dataTypeB",".sample",revList));
	for(unsigned int i(0); i < revList.size(); ++i)
		std::cout<<"// "<<revList[i].parentDir()
				 <<" "<<revList[i].baseName()
				 <<" ."<<revList[i].numericId()
				 <<". "<<revList[i].extension()
				 <<std::endl;
	UT_CONFIRM(revList.size()==4);
	UT_CONFIRM(revList.back().numericId()==1);
	UT_CONFIRM(revList[0].numericId()==34);
	UT_CONFIRM(revList[1].numericId()==23);
	UT_CONFIRM(revList[2].numericId()==2);

	DirectoryTree::FileRevisionList jnkList;
	UT_CONFIRM(dataTree.findFiles("",".junk",jnkList,true));
	UT_CONFIRM(jnkList.size()==3);

	DirectoryTree dataTree2("../exampleRevedDataDirectoryTree"); 
	dataTree2.searchAndFillTree(".sample");
	std::vector<std::string> flist2;
	dataTree2.getFiles(flist2);
	UT_CONFIRM(flist2.size() == 26);

	DirectoryTree::FileRevisionList revList2;
	UT_CONFIRM(dataTree2.findFiles("dataTypeB",".sample",revList2));
	UT_CONFIRM(revList2.size()==4);

	DirectoryTree::FileRevisionList jnkList2;
	UT_CONFIRM(!dataTree2.findFiles("",".junk",jnkList2,true));
	UT_CONFIRM(jnkList2.size()==0);

	DirectoryTree::FileRevisionList modList;
	UT_CONFIRM(!dataTree.findFiles("dataMod",".sample",modList));
	UT_CONFIRM(dataTree.findFiles("dataMod",".sample",modList,true));
	for(unsigned int i(0); i < modList.size(); ++i)
		std::cout<<"// "<<modList[i].parentDir()
				 <<" "<<modList[i].baseName()
				 <<" ."<<modList[i].numericId()
				 <<". "<<modList[i].extension()
				 <<std::endl;
	UT_CONFIRM(modList.size()==14);
	UT_CONFIRM(modList[0].parentDir()==FileUtil::PathName("../exampleRevedDataDirectoryTree/aNewSection/"));
	UT_CONFIRM(modList[0].numericId()==125);
	UT_CONFIRM(modList[0].baseName()=="dataMod1");
	UT_CONFIRM(modList[1].numericId()==24);
	UT_CONFIRM(modList[1].baseName()=="dataMod3v");
	UT_CONFIRM(modList[2].numericId()==24);
	UT_CONFIRM(modList[2].baseName()=="dataMod1");
	UT_CONFIRM(modList[3].numericId()==21);
	UT_CONFIRM(modList[3].baseName()=="dataMod3v");
	UT_CONFIRM(modList[6].numericId()==1);
	UT_CONFIRM(modList[6].baseName()=="dataMod1");
	UT_CONFIRM(modList[7].parentDir()==FileUtil::PathName("../exampleRevedDataDirectoryTree/sectionX/"));
}

//----------------------------------------------------------------------------------
//----------------------------------------------------------------------------------
int main(int argc, char *argv[])
{
	FileSupportTest test(argc, argv);
	test.DoRun();
}
