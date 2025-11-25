#include "cosmlib/unit_test/UnitTest.h"
#include "cosmlib/time/LoopTimer.h"
#include <map>
#include "cosmlib/token/TokenTree.h"
#include "cosmlib/token/TokenTable.h"
#include "cosmlib/token/NameTokenTree.h"

#include <set>
#include <string>
#include <iostream>
#include <iomanip>

using namespace LTXC;

//----------------------------------------------------------------------------------
// dummyFunc to assure not optimized away.
extern int dummyFunc(Cosmos::Token::KeyType v1);

//----------------------------------------------------------------------------------
class TokenTest : public Cosmos::UnitTest
{
public:
	TokenTest(int argc, char *argv[]);
	~TokenTest() {}
	void Run();

private:
	TokenTest(const TokenTest &);
	TokenTest &operator=(const TokenTest &);

	void testToken();
	void testSpeed();
	void testTokenParser();
	void testLeafToken();
	void testTokenTree();
	void testTokenTable();
	void testNameToken();
	void testNameTokenTree();

	bool processInput(int argc, char *argv[]);
	void printHelp();
	bool checkSpeed;
	bool diffForce;
	bool skipTest;
	bool speedOnly;
	typedef std::map<Cosmos::Token::KeyType, std::string> UniqueTokenSet;
	UniqueTokenSet uSet;
	void displayNameToken(const Cosmos::NameToken &t);
	void testAndDisplayToken(UniqueTokenSet &unq, const Cosmos::Token &t, bool check=true);
	void testAndDisplayLoopToken(Cosmos::Token t);
	void tSetTestAndDisplay(const Cosmos::TokenParser&, const Cosmos::Token&);
};

//----------------------------------------------------------------------------------
TokenTest::TokenTest(int argc, char *argv[]):
	checkSpeed(0), diffForce(0), speedOnly(0)
{
	skipTest = false;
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

bool TokenTest::processInput(int argc, char *argv[])
{
	bool error = false;
	for (int i = 1; ((i < argc) && (!error)); i++) {
		char c, *cptr = argv[i];
		if ((c = *cptr++) != '-') return (1);

		std::string token;
		while (((c = *cptr++) != 0) && (c != '='))
			token += tolower(c);	// Force input tokens to lowercase.

		if      (token == "checkspeed") checkSpeed = diffForce = 1;
		else if (token == "speedonly")  speedOnly  = 1;
		else if (token == "nodiff")     diffForce  = 0;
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
void TokenTest::printHelp()
{
	std::cout << std::endl
			  << " TokenTest parameters: "                                             << std::endl
			  << "  -speedOnly  :: If given, run speed tests only."                << std::endl
			  << "  -checkSpeed :: If given, speed tests run and test limits."                << std::endl
			  << "                 This forces an Output diff so Datalog shows differences."  << std::endl
			  << "  -noDiff     :: If given, with checkSpeed, no output diff is forced."      << std::endl
			  << "  -pause      :: Pause with CIN for attaching debugger."                    << std::endl
			  << std::endl;
}

//----------------------------------------------------------------------------------
void TokenTest::Run()
{
	if (skipTest) {
		UT_FAIL("Tests Skipped.");
		return;
	}
	// Run all the tests
	testSpeed();
	if (speedOnly) return;
	std::cout << std::endl;

	testToken();
	std::cout << std::endl;

	testNameToken();
	std::cout << std::endl;

	testLeafToken();
	testTokenTree();
	testTokenTable();
	testNameTokenTree();
	testTokenParser();

	if (diffForce) std::cout << std::endl
							 << "xxxx Forcing Diff for unitTesting compare dump. xxxx"<<std::endl;
}

//----------------------------------------------------------------------------------
void TokenTest::testAndDisplayToken(UniqueTokenSet &unq, const Cosmos::Token &t, bool check)
{
	if (check) Cosmos::KeyToken::get(t,false); // Put in KeyTable.
	std::cout << std::setfill('0')<<std::hex
			  << "Token.key=0x"<<std::setw(16)<<t.key()
			  << "  str="<<t<<std::setfill(' ')<<std::dec;
	if (check) {
		UniqueTokenSet::iterator itr = unq.find(t.key());
		std::string name;
		t.lowerName(name);
		if (itr == unq.end()) unq.insert(UniqueTokenSet::value_type(t.key(),name));
		else if (itr->second != name) std::cout << "    ****** Not Unique ******";
	}
	std::cout <<std::endl;
}

//----------------------------------------------------------------------------------
void TokenTest::testToken()
{
	testAndDisplayToken(uSet,"a");
	testAndDisplayToken(uSet,"aa");
	testAndDisplayToken(uSet,"ab");
	testAndDisplayToken(uSet,"aaa");
	testAndDisplayToken(uSet,"aaaa");
	testAndDisplayToken(uSet,"abac");
	testAndDisplayToken(uSet,"aaaaa");
	testAndDisplayToken(uSet,"aaaaaa");
	testAndDisplayToken(uSet,"abacad");
	testAndDisplayToken(uSet,"aaaaaaa");
	testAndDisplayToken(uSet,"aaaaaaaa");
	testAndDisplayToken(uSet,"abacadae");
	testAndDisplayToken(uSet,"aaaaaaaaa");
	testAndDisplayToken(uSet,"aaaaaaaaaa");
	testAndDisplayToken(uSet,"abacadaeaf");
	testAndDisplayToken(uSet,"aaaaaaaaaaa");
	testAndDisplayToken(uSet,"aaaaaaaaaaaa");
	testAndDisplayToken(uSet,"abacadaeafag");
	testAndDisplayToken(uSet,"aaaaaaaaaaaaa");
	testAndDisplayToken(uSet,"aaaaaaaaaaaaaa");
	testAndDisplayToken(uSet,"abacadaeafagah");
	testAndDisplayToken(uSet,"aaaaaaaaaaaaaaa");
	testAndDisplayToken(uSet,"aaaaaaaaaaaaaaaa");
	testAndDisplayToken(uSet,"abacadaeafagahai");
	testAndDisplayToken(uSet,"aaaaaaaaaaaaaaaaa");
	testAndDisplayToken(uSet,"aaaaaaaaaaaaaaaaaa");
	testAndDisplayToken(uSet,"abacadaeafagahaiaj");
	testAndDisplayToken(uSet,"aaaaaaaaaaaaaaaaaaa");
	testAndDisplayToken(uSet,"aaaaaaaaaaaaaaaaaaaa");
	testAndDisplayToken(uSet,"abacadaeafagahaiajak");
	testAndDisplayToken(uSet,"aaaaaaaaaaaaaaaaaaaaa");
	testAndDisplayToken(uSet,"aaaaaaaaaaaaaaaaaaaaaa");
	testAndDisplayToken(uSet,"abacadaeafagahaiajakal");
	testAndDisplayToken(uSet,"aaaaaaaaaaaaaaaaaaaaaaa");
	testAndDisplayToken(uSet,"aaaaaaaaaaaaaaaaaaaaaaaa");
	testAndDisplayToken(uSet,"abacadaeafagahaiajakalam");
	testAndDisplayToken(uSet,"aaaaaaaaaaaaaaaaaaaaaaaaa");
	testAndDisplayToken(uSet,"aaaaaaaaaaaaaaaaaaaaaaaaaa");
	testAndDisplayToken(uSet,"abacadaeafagahaiajakalaman");
	testAndDisplayToken(uSet,"aaaaaaaaaaaaaaaaaaaaaaaaaaa");
	testAndDisplayToken(uSet,"aaaaaaaaaaaaaaaaaaaaaaaaaaaa");
	testAndDisplayToken(uSet,"abacadaeafagahaiajakalamanao");
	testAndDisplayToken(uSet,"aaaaaaaaaaaaaaaaaaaaaaaaaaaaa");
	testAndDisplayToken(uSet,"aaaaaaaaaaaaaaaaaaaaaaaaaaaaaa");
	testAndDisplayToken(uSet,"abacadaeafagahaiajakalamanaoap");
	testAndDisplayToken(uSet,"aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa");
	testAndDisplayToken(uSet,"aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa");
	testAndDisplayToken(uSet,"abacadaeafagahaiajakalamanaoapaq");
	testAndDisplayToken(uSet,"aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa");
	testAndDisplayToken(uSet,"aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa");
	testAndDisplayToken(uSet,"abacadaeafagahaiajakalamanaoapaqar");
	testAndDisplayToken(uSet,"aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa");
	testAndDisplayToken(uSet,"aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa");
	testAndDisplayToken(uSet,"abacadaeafagahaiajakalamanaoapaqaras");
	testAndDisplayToken(uSet,"aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa");
	testAndDisplayToken(uSet,"aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa");
	testAndDisplayToken(uSet,"abacadaeafagahaiajakalamanaoapaqarasat");
	testAndDisplayToken(uSet,"aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa");
	testAndDisplayToken(uSet,"aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa");
	testAndDisplayToken(uSet,"abacadaeafagahaiajakalamanaoapaqarasatau");
	testAndDisplayToken(uSet,"aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa");
	testAndDisplayToken(uSet,"aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa");
	testAndDisplayToken(uSet,"abacadaeafagahaiajakalamanaoapaqarasatauav");
	testAndDisplayToken(uSet,"aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa");
	testAndDisplayToken(uSet,"aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa");
	testAndDisplayToken(uSet,"abacadaeafagahaiajakalamanaoapaqarasatauavaw");
	testAndDisplayToken(uSet,"aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa");
	testAndDisplayToken(uSet,"aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa");
	testAndDisplayToken(uSet,"abacadaeafagahaiajakalamanaoapaqarasatauavawax");
	testAndDisplayToken(uSet,"aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa");
	testAndDisplayToken(uSet,"aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa");
	testAndDisplayToken(uSet,"abacadaeafagahaiajakalamanaoapaqarasatauavawaxay");
	testAndDisplayToken(uSet,"aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa");
	testAndDisplayToken(uSet,"aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa");
	testAndDisplayToken(uSet,"abacadaeafagahaiajakalamanaoapaqarasatauavawaxayaz");
	testAndDisplayToken(uSet,"aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa");
	testAndDisplayToken(uSet,"4");
	testAndDisplayToken(uSet,"4a");
	testAndDisplayToken(uSet,"4b");                                                 
	testAndDisplayToken(uSet,"44a");                                                 
	testAndDisplayToken(uSet,"444a");                                                
	testAndDisplayToken(uSet,"4b4c");                                               
	testAndDisplayToken(uSet,"4444a");                                               
	testAndDisplayToken(uSet,"44444a");                                              
	testAndDisplayToken(uSet,"4b4c4d");                                             
	testAndDisplayToken(uSet,"444444a");                                             
	testAndDisplayToken(uSet,"4444444a");                                            
	testAndDisplayToken(uSet,"4b4c4d4e");                                           
	testAndDisplayToken(uSet,"44444444a");                                           
	testAndDisplayToken(uSet,"444444444a");                                          
	testAndDisplayToken(uSet,"4b4c4d4e4f");                                         
	testAndDisplayToken(uSet,"4444444444a");                                         
	testAndDisplayToken(uSet,"44444444444a");                                        
	testAndDisplayToken(uSet,"4b4c4d4e4f4g");                                       
	testAndDisplayToken(uSet,"444444444444a");                                       
	testAndDisplayToken(uSet,"4444444444444a");                                      
	testAndDisplayToken(uSet,"4b4c4d4e4f4g4h");                                     
	testAndDisplayToken(uSet,"44444444444444a");                                     
	testAndDisplayToken(uSet,"444444444444444a");                                    
	testAndDisplayToken(uSet,"4b4c4d4e4f4g4h4i");                                   
	testAndDisplayToken(uSet,"4444444444444444a");                                   
	testAndDisplayToken(uSet,"44444444444444444a");                                  
	testAndDisplayToken(uSet,"4b4c4d4e4f4g4h4i4j");                                 
	testAndDisplayToken(uSet,"444444444444444444a");                                 
	testAndDisplayToken(uSet,"4444444444444444444a");                                
	testAndDisplayToken(uSet,"4b4c4d4e4f4g4h4i4j4k");                               
	testAndDisplayToken(uSet,"44444444444444444444a");                               
	testAndDisplayToken(uSet,"444444444444444444444a");                              
	testAndDisplayToken(uSet,"4b4c4d4e4f4g4h4i4j4k4l");                             
	testAndDisplayToken(uSet,"4444444444444444444444a");                             
	testAndDisplayToken(uSet,"44444444444444444444444a");                            
	testAndDisplayToken(uSet,"4b4c4d4e4f4g4h4i4j4k4l4m");                           
	testAndDisplayToken(uSet,"444444444444444444444444a");                           
	testAndDisplayToken(uSet,"4444444444444444444444444a");                          
	testAndDisplayToken(uSet,"4b4c4d4e4f4g4h4i4j4k4l4m4n");                         
	testAndDisplayToken(uSet,"44444444444444444444444444a");                         
	testAndDisplayToken(uSet,"444444444444444444444444444a");                        
	testAndDisplayToken(uSet,"4b4c4d4e4f4g4h4i4j4k4l4m4n4o");                       
	testAndDisplayToken(uSet,"4444444444444444444444444444a");                       
	testAndDisplayToken(uSet,"44444444444444444444444444444a");                      
	testAndDisplayToken(uSet,"4b4c4d4e4f4g4h4i4j4k4l4m4n4o4p");                     
	testAndDisplayToken(uSet,"444444444444444444444444444444a");                     
	testAndDisplayToken(uSet,"4444444444444444444444444444444a");                    
	testAndDisplayToken(uSet,"4b4c4d4e4f4g4h4i4j4k4l4m4n4o4p4q");                   
	testAndDisplayToken(uSet,"44444444444444444444444444444444a");                   
	testAndDisplayToken(uSet,"444444444444444444444444444444444a");                  
	testAndDisplayToken(uSet,"4b4c4d4e4f4g4h4i4j4k4l4m4n4o4p4q4r");                 
	testAndDisplayToken(uSet,"4444444444444444444444444444444444a");                 
	testAndDisplayToken(uSet,"44444444444444444444444444444444444a");                
	testAndDisplayToken(uSet,"4b4c4d4e4f4g4h4i4j4k4l4m4n4o4p4q4r4s");               
	testAndDisplayToken(uSet,"444444444444444444444444444444444444a");               
	testAndDisplayToken(uSet,"4444444444444444444444444444444444444a");              
	testAndDisplayToken(uSet,"4b4c4d4e4f4g4h4i4j4k4l4m4n4o4p4q4r4s4t");             
	testAndDisplayToken(uSet,"44444444444444444444444444444444444444a");             
	testAndDisplayToken(uSet,"444444444444444444444444444444444444444a");            
	testAndDisplayToken(uSet,"4b4c4d4e4f4g4h4i4j4k4l4m4n4o4p4q4r4s4t4u");           
	testAndDisplayToken(uSet,"4444444444444444444444444444444444444444a");           
	testAndDisplayToken(uSet,"44444444444444444444444444444444444444444a");          
	testAndDisplayToken(uSet,"4b4c4d4e4f4g4h4i4j4k4l4m4n4o4p4q4r4s4t4u4v");         
	testAndDisplayToken(uSet,"444444444444444444444444444444444444444444a");         
	testAndDisplayToken(uSet,"4444444444444444444444444444444444444444444a");        
	testAndDisplayToken(uSet,"4b4c4d4e4f4g4h4i4j4k4l4m4n4o4p4q4r4s4t4u4v4w");       
	testAndDisplayToken(uSet,"44444444444444444444444444444444444444444444a");       
	testAndDisplayToken(uSet,"444444444444444444444444444444444444444444444a");      
	testAndDisplayToken(uSet,"4b4c4d4e4f4g4h4i4j4k4l4m4n4o4p4q4r4s4t4u4v4w4x");     
	testAndDisplayToken(uSet,"4444444444444444444444444444444444444444444444a");     
	testAndDisplayToken(uSet,"44444444444444444444444444444444444444444444444a");    
	testAndDisplayToken(uSet,"4b4c4d4e4f4g4h4i4j4k4l4m4n4o4p4q4r4s4t4u4v4w4x4y");   
	testAndDisplayToken(uSet,"444444444444444444444444444444444444444444444444a");   
	testAndDisplayToken(uSet,"4444444444444444444444444444444444444444444444444a");  
	testAndDisplayToken(uSet,"4b4c4d4e4f4g4h4i4j4k4l4m4n4o4p4q4r4s4t4u4v4w4x4y4z"); 
	testAndDisplayToken(uSet,"44444444444444444444444444444444444444444444444444a"); 
	testAndDisplayToken(uSet,"444444444444444444444444444444444444444444444444444a");
	testAndDisplayToken(uSet,"4444444444444444444444444444444444444444444444444444");
}

//----------------------------------------------------------------------------------
void TokenTest::displayNameToken(const Cosmos::NameToken &t)
{
	Cosmos::KeyNameToken::get(t,false); // Put in KeyTable.
	std::cout << std::setfill('0')<<std::hex
			  << "NameToken.key=0x"<<std::setw(16)<<t.key()
			  <<std::dec<<std::setfill(' ')
			  << ", len= "<<t.length()
			  << ", hasDot= "<<t.hasDot()
			  << ", hasIdx= "<<t.hasIndex()
			  << ", idx= "<<t.index()
			  << ", isWide= "<<t.isWide()
			  << ", str="<<t<<std::endl;
	if (t.hasDot()) {
		std::cout<<"  Dot=> ";
		displayNameToken(t.dotToken());
	}
	if (t.hasIndex()) {
		std::cout<<"  Idx=> ";
		displayNameToken(t.indexToken());
	}
}

void TokenTest::testNameToken()
{
	displayNameToken("abdc");
	displayNameToken("abdcakhd");
	displayNameToken("abdqoueouqlc");
	displayNameToken("abdcapdpi.apppipi");
	displayNameToken("abdcapdpi.apppipip.injnodnsn");
	displayNameToken("abdcapdpi.apppipip.injnodnsn[5]");
	displayNameToken("abdcapdpi.injnodnsn[1239]");
	displayNameToken("abdcapdpi.injnodnsn[12]");
	displayNameToken("abdcapdpi.injnodnsn[[12]");
	displayNameToken("abdcapdpi.injnodnsn[1a2]");
	displayNameToken("abdcapdpi.injnodnsn[1a2");
	displayNameToken("abdcapdpi.injnodnsn 1a2]");
	displayNameToken("azAZ09[.i");
	displayNameToken("a.i[19]");
	displayNameToken("a.[19]");
	displayNameToken("a.i[19]");
	displayNameToken("a.i[19]");
	displayNameToken("a.i[  19]");
	displayNameToken("a.i[19   ]");
	displayNameToken("a.i[ 1 9 ]");

	displayNameToken("MixedPin\200fL.CS_DP_Xxx");
}

//----------------------------------------------------------------------------------
static void createNameToken(Cosmos::NameToken t)
{
	dummyFunc(t.key());
}

//----------------------------------------------------------------------------------
static void createNormToken(Cosmos::Token t)
{
	dummyFunc(t.key());
}

//----------------------------------------------------------------------------------
static void loopToken(Cosmos::Token t)
{
	for (; !t.atEnd(); t.next()) { // Traverse to leaf item.
		dummyFunc(t.key());
	}
}

//----------------------------------------------------------------------------------
static void loopCompToken(Cosmos::Token t, const Cosmos::Token &cmp)
{
	for (; !t.atEnd(); t.next()) { // Traverse to leaf item.
		if (cmp < t) 
			dummyFunc(t.key());
	}
}

//----------------------------------------------------------------------------------
void TokenTest::testAndDisplayLoopToken(Cosmos::Token t)
{

	for (; !t.atEnd(); t.next()) { // Traverse to leaf item.
		testAndDisplayToken(uSet, t);
	}
}

//----------------------------------------------------------------------------------
//----------------------------------------------------------------------------------
void TokenTest::testSpeed()
{
	Cosmos::LoopTimer ctok1 ("//Create Token,    char  :: ajdhouwouooenfon ::");
	Cosmos::LoopTimer ctok2 ("//Create NameTok,  char  :: ajdhouwouooenfon ::");
	Cosmos::LoopTimer ctok3 ("//Create NameTok,  char  :: ajdhouwouooe[52] ::");
	Cosmos::LoopTimer ctok5 ("//Create Token,    wchar :: ajdhouwouooenfon ::");
	Cosmos::LoopTimer ctok6 ("//Create NameTok,  wchar :: ajdhouwouooenfon ::");
	Cosmos::LoopTimer ctok7 ("//Create NameTok,  wchar :: ajdhouwouooe[52] ::");

	Cosmos::LoopTimer tok4c ("//TokenLoop      4 Levels, char ::levels.dcl.vil.min    ::");
	Cosmos::LoopTimer tok4w ("//TokenLoop      4 Levels, wide ::levels.dcl.vil.min    ::");
	Cosmos::LoopTimer tok3  ("//TokenLoop      3 Levels, char ::config.module.id      ::");
	Cosmos::LoopTimer tok2  ("//TokenLoop      2 Levels, char ::levels.pmupp          ::");
	Cosmos::LoopTimer tok1  ("//TokenLoop      1 Level,  char ::timing                ::");

	Cosmos::LoopTimer tc4c  ("//TokenLoop+Comp 4 Levels, char ::levels.dcl.vil.min    ::");
	Cosmos::LoopTimer tc4w  ("//TokenLoop+Comp 4 Levels, wide ::levels.dcl.vil.min    ::");
	Cosmos::LoopTimer tc3   ("//TokenLoop+Comp 3 Levels, char ::config.module.id      ::");
	Cosmos::LoopTimer tc2   ("//TokenLoop+Comp 2 Levels, char ::levels.pmupp          ::");
	Cosmos::LoopTimer tc1   ("//TokenLoop+Comp 1 Level,  char ::timing                ::");

	while (ctok1.loop(10000)) createNormToken("ajdhouwouooenfon");
	while (ctok2.loop(10000)) createNameToken("ajdhouwouooenfon");
	while (ctok3.loop(10000)) createNameToken("ajdhouwouoox[52]");
	while (ctok5.loop(10000)) createNormToken(L"ajdhouwouooenfon");
	while (ctok6.loop(10000)) createNameToken(L"ajdhouwouooenfon");
	while (ctok7.loop(10000)) createNameToken(L"ajdhouwouoox[52]");

	std::wstring wstr(L"levels.dcl.vil.min");
	while (tok4c.loop(1000)) loopToken("levels.dcl.vil.min");
	while (tok4w.loop(1000)) loopToken(wstr.c_str());
	while (tok3 .loop(1000)) loopToken("config.module.id");
	while (tok2 .loop(1000)) loopToken("levels.pmupp");
	while (tok1 .loop(1000)) loopToken("timing");             

	while (tc4c.loop(1000)) loopCompToken("levels.dcl.vil.min", "mncof");
	while (tc4w.loop(1000)) loopCompToken(wstr.c_str(),         "mncof");
	while (tc3 .loop(1000)) loopCompToken("config.module.id",   "mncof");
	while (tc2 .loop(1000)) loopCompToken("levels.pmupp",       "mncof");
	while (tc1 .loop(1000)) loopCompToken("timing",             "mncof");

	std::cout << std::endl;
	std::cout << ctok1   << std::endl;
	std::cout << ctok5   << std::endl;
	std::cout << ctok2   << std::endl;
	std::cout << ctok6   << std::endl;
	std::cout << ctok3   << std::endl;
	std::cout << ctok7   << std::endl;
	std::cout << std::endl;
	std::cout << tok4c   << std::endl;
	std::cout << tok4w   << std::endl;
	std::cout << tok3    << std::endl;
	std::cout << tok2    << std::endl;
	std::cout << tok1    << std::endl;
	std::cout << std::endl;
	std::cout << tc4c   << std::endl;
	std::cout << tc4w   << std::endl;
	std::cout << tc3    << std::endl;
	std::cout << tc2    << std::endl;
	std::cout << tc1    << std::endl;
	std::cout << std::endl;
	testAndDisplayLoopToken("abdcefghijklmnopqrstuvwxyz012347"); 
	testAndDisplayLoopToken("levels.dcl.vil.min"); 
	testAndDisplayLoopToken(wstr.c_str());         
	testAndDisplayLoopToken("config.module.id");   
	testAndDisplayLoopToken("levels.pmupp");       
	testAndDisplayLoopToken("timing");             

	std::cout << std::endl << "Test OwnerToken" << std::endl;
	char buff1[100] = "levels.dcl.vil.min.pmupp.id";
	char buff2[100] = "junkaa.jnk.xxx.yyy.zzz.wwwww.uuuu";
	std::cout << " buff1="<<buff1<<",  buff2="<<buff2<<std::endl;
	Cosmos::Token t1(buff1);
	t1.next(), t1.next();
	Cosmos::OwnerToken oTkn1(buff1);
	Cosmos::OwnerToken oTkn2(t1);
	// Corrupt buff1 to assure OwnerToken has taken prior version.
	for (int i = 0; (i < 50); ++i) buff1[i] = buff2[i];
	testAndDisplayLoopToken(oTkn1); 
	testAndDisplayLoopToken(oTkn2); 
	std::cout << std::endl;
}

//----------------------------------------------------------------------------------
//----------------------------------------------------------------------------------
void TokenTest::tSetTestAndDisplay(const Cosmos::TokenParser &tSet, const Cosmos::Token &rhs)
{
	std::cout<<"    TSet "
			 <<(tSet.contains(rhs)?"contains":"does not contain")
			 <<" "<<rhs.str()<<std::endl;
}

void TokenTest::testTokenParser()
{

	std::cout << std::endl << "Test TokenParser" << std::endl;
	for(Cosmos::TokenParser pToken(" levels  ,  d c l , v il, min,pmupp",","); !pToken.atEnd(); pToken.next())
		testAndDisplayToken(uSet, pToken, false);

	Cosmos::TokenParser tSet(" levels  ,  d c l , v il, min,pmupp,  time",",");
	if (!tSet.tokenize()) std::cout <<" **** TokenSet is empty "<<std::endl;
	std::cout<<std::endl<<"  tokenized set:"<<tSet.str()<<std::endl;
	tSetTestAndDisplay(tSet, "levels");
	tSetTestAndDisplay(tSet, "dcl");
	tSetTestAndDisplay(tSet, "vil");
	tSetTestAndDisplay(tSet, "vih");
	tSetTestAndDisplay(tSet, "MIN");
	tSetTestAndDisplay(tSet, "TiMe");
	tSetTestAndDisplay(tSet, "pmuPP");

	// The following are converted to legal setItems, they are not matching token items.
	//  This is because tokenParser.tokenized sets are intended for user string parsing,
	//  the tset.contains(tokenX) is done with a system defined tokenX which must be legal.
	tSetTestAndDisplay(tSet, "v Il");
	tSetTestAndDisplay(tSet, "vI l");

	Cosmos::TokenParser tSetE1("",",");
	if (tSetE1.tokenize()) std::cout <<" **** TokenSet is NOT empty "<<std::endl;
	std::cout<<"  tokenized empty set:"<<tSetE1.str()<<std::endl;

	Cosmos::TokenParser tSetE2("  ,   , ,,",",");
	if (tSetE2.tokenize()) std::cout <<" **** TokenSet is NOT empty "<<std::endl;
	std::cout<<"  tokenized empty set:"<<tSetE2.str()<<std::endl;

	std::cout << std::endl;
}

//----------------------------------------------------------------------------------
//----------------------------------------------------------------------------------
void TokenTest::testLeafToken()
{
	const Cosmos::LeafToken  vilMin  ("levels.dcl.vil.min");
	const Cosmos::LeafToken  vilMinW (L"levels.dcl.vil.min");
	const Cosmos::LeafToken  configId("config.module.id");
	const Cosmos::LeafToken  lvlPmupp("levels.pmupp");
	const Cosmos::LeafToken  cfg     ("config");;
	const Cosmos::LeafToken  timing  ("timing");

	UT_CONFIRM(vilMin.head()   == Cosmos::Token("levels"));
	UT_CONFIRM(vilMin          == Cosmos::Token("min"));
	UT_CONFIRM(vilMinW.head()  == Cosmos::Token("levels"));
	UT_CONFIRM(vilMinW         == Cosmos::Token("min"));
	UT_CONFIRM(configId.head() == Cosmos::Token("config"));
	UT_CONFIRM(configId        == Cosmos::Token("ID"));
	UT_CONFIRM(lvlPmupp.head() == Cosmos::Token("levels"));
	UT_CONFIRM(lvlPmupp        == Cosmos::Token("PmuPp"));
	UT_CONFIRM(timing.head()   == Cosmos::Token("timing"));
	UT_CONFIRM(timing          == Cosmos::Token("timing"));

	Cosmos::Token titr("levels.min.config.id.pmupp.module.timing");
	std::cout << std::endl << "Switch / leaf keytest: " << titr << std::endl;	
	for ( ; !titr.atEnd(); titr.next()) {
		if      (titr == vilMin)   std::cout << "loop match:: " << titr <<" == "<< vilMin  << std::endl;
		else if (titr == configId) std::cout << "loop match:: " << titr <<" == "<< configId<< std::endl;
		else if (titr == lvlPmupp) std::cout << "loop match:: " << titr <<" == "<< lvlPmupp<< std::endl;
		else if (titr == cfg)      std::cout << "loop match:: " << titr <<" == "<< cfg     << std::endl;
		else if (titr == timing)   std::cout << "loop match:: " << titr <<" == "<< timing  << std::endl; 
		else                       std::cout << "NO match::   " << titr << std::endl;
	}
	std::cout << std::endl;
}

//----------------------------------------------------------------------------------
//----------------------------------------------------------------------------------
typedef Cosmos::NameTokenTree<const char> NameTree;
static void printFindIt(const NameTree &tree, const std::string &pname, const Cosmos::NameToken &t)
{
	const char *val = tree.find(t);
	std::cout << pname;
	if (val) std::cout << val;
	else     std::cout << " ***** Empty *****";
	std::cout << std::endl;
}

void TokenTest::testNameTokenTree()
{
	NameTree myTree;
	std::cout << std::endl << " NameTokenTree testing: " <<std::endl;
	myTree.insert("timing",         "timing           Value");
	myTree.insert("config",         "config           Value");
	myTree.insert("config.Id",      "config.Id        Value");
	myTree.insert("levels.dcl.min", "levels.dcl.min   Value");
	myTree.insert("levels.dcl",     "levels.dcl       Value");
	myTree.insert("levels.dcl.max", "levels.dcl.max   Value");
	myTree.insert("le^els.dcl.vol", "le^els.dcl.vol   Value");
	myTree.insert("le^els.dcl.vol.spec", "le^els.dcl.vol.spec   Value");
	myTree.insert("le*els.dcl.vch", "le*els.dcl.vch   Value");
	myTree.insert("le#els.dcl.vcl", "le#els.dcl.vcl   Value");
	myTree.insert("levels",         "levels           Value");
	myTree.insert("timing.edge",    "timing.edge      ValueA");
	// Test case sensitivity.
	myTree.insert("tIming.edge",    "tIming.edge      ValueB");
	myTree.insert("timIng.edge",    "timIng.edge      ValueC");
	// Test collision
	myTree.insert("levels.dcl&vil", "levels.dcl&vil (collision0) Value");
	UT_CONFIRM(myTree.find      ("levels.dcl^vil") != 0);
	UT_CONFIRM(myTree.findUnique("levels.dcl^vil") == 0);
	myTree.insert("levels.dcl*vil", "levels.dcl*vil (collision1) Value");
	UT_CONFIRM(myTree.find      ("levels.dcl^vil") == 0);
	myTree.insert("levels.dcl^vil", "levels.dcl^vil (collision2) Value");

	printFindIt(myTree, "find  levels         : ","levels"        );
	printFindIt(myTree, "find  levels.dcl     : ","levels.dcl"    );
	printFindIt(myTree, "find  levels.dcl.min : ","levels.dcl.min");
	printFindIt(myTree, "find  levels.dcl.max : ","levels.dcl.max");
	printFindIt(myTree, "find  config         : ","config"        );
	printFindIt(myTree, "find  config.id      : ","config.Id"     );
	printFindIt(myTree, "find  timing         : ","timing"        );
	printFindIt(myTree, "find  timing.edge    : ","timing.edge"   );
	printFindIt(myTree, "find  tIming.edge    : ","tIming.edge"   );
	printFindIt(myTree, "find  timIng.edge    : ","timIng.edge"   );

	std::cout << std::endl << " NameTokenTree listing: TreeSize= " << myTree.size() <<std::endl;
	std::vector<std::string> list;
	myTree.list(list);
	for (std::vector<std::string>::iterator itr = list.begin(); itr != list.end(); ++itr) 
		std::cout << " TokenTree:  " << *itr <<std::endl;

	UT_CONFIRM(!myTree.empty());
	myTree.clear();
	UT_CONFIRM(myTree.empty());
	UT_CONFIRM(myTree.size() == 0);
}

//----------------------------------------------------------------------------------
//----------------------------------------------------------------------------------
typedef Cosmos::TokenTree<const char> TestTree;
void printTokenTreeRoute(TestTree &tree, const Cosmos::Token &t, const char *pstr) 
{
	Cosmos::Token remaining;
	const char *val1; 
	bool found = tree.route(t, val1, remaining);
	if (val1 == 0) val1 ="**Empty**";
	std::cout << pstr << (found?"Exst":"Null") <<" : "<<val1<<" : "<<remaining<<std::endl;
}

void printSubTree(TestTree &tree, const Cosmos::Token &t)
{
	const TestTree *sub(tree.subTree(t));
	std::cout << " SubTree: "<< t.getPrintable() << ((sub!=0)?"    found":"  *** empty ***")<<std::endl;
	if (sub) {
		std::vector<std::string> list;
		sub->list(list);
		for (std::vector<std::string>::iterator itr = list.begin(); itr != list.end(); ++itr) 
			std::cout << " SubTree:  " << *itr <<std::endl;
	}
}

void TokenTest::testTokenTree()
{
	TestTree myTree;
	std::cout << std::endl << " TokenTree testing: " <<std::endl;
	myTree.insert("timing",         "Timing           Value");
	myTree.insert("config",         "Config           Value");
	myTree.insert("config.Id",      "Config.Id        Value");
	myTree.insert("levels.dcl.min", "Levels.Dcl.Min   Value");
	myTree.insert("levels.dcl",     "Levels.Dcl       Value");
	myTree.insert("levels.dcl.max", "Levels.Dcl.Max   Value");
	myTree.insert("le^els.dcl.vol", "Le^els.Dcl.Vol   Value");
	myTree.insert("le^els.dcl.vol.spec", "Le^els.Dcl.Vol.spec   Value");
	myTree.insert("le*els.dcl.vch", "Le*els.Dcl.Vch   Value");
	myTree.insert("le#els.dcl.vcl", "Le#els.Dcl.Vcl   Value");
	myTree.insert("levels",         "Levels           Value");
	myTree.insert("timing.edge",    "Timing.Edge      Value");
	// Test collision
	myTree.insert("levels.dcl&vil", "Levels.Dcl&vil (collision0) Value");
	UT_CONFIRM(myTree.find      ("levels.dcl^vil") != 0);
	UT_CONFIRM(myTree.findUnique("levels.dcl^vil") == 0);
	myTree.insert("levels.dcl*vil", "Levels.Dcl*vil (collision1) Value");
	UT_CONFIRM(myTree.find      ("levels.dcl^vil") == 0);
	myTree.insert("levels.dcl^vil", "Levels.Dcl^vil (collision2) Value");

	std::cout << "find  Levels         : "<< myTree.find("levels"        ) << std::endl;
	std::cout << "find  Levels.Dcl     : "<< myTree.find("levels.dcl"    ) << std::endl;
	std::cout << "find  Levels.Dcl.Min : "<< myTree.find("levels.dcl.min") << std::endl;
	std::cout << "find  Levels.Dcl.Max : "<< myTree.find("levels.dcl.max") << std::endl;
	std::cout << "find  Config         : "<< myTree.find("config"        ) << std::endl;
	std::cout << "find  Config.Id      : "<< myTree.find("config.id"     ) << std::endl;
	std::cout << "find  Timing         : "<< myTree.find("timing"        ) << std::endl;
	std::cout << "find  Timing.Edge    : "<< myTree.find("timing.edge"   ) << std::endl;
	std::cout << "find  Levels.Dcl&vil (collision0) : "<< myTree.find("LevEls.Dcl&vIl") << std::endl;
	std::cout << "find  Levels.Dcl*vil (collision1) : "<< myTree.find("LevEls.dCl*ViL") << std::endl;
	std::cout << "find  Levels.Dcl^vil (collision2) : "<< myTree.find("lEvelS.DcL^vIl") << std::endl;
	std::cout << "find  Levels.Dcl%vil (<null>)     : "
			  << ((myTree.find("lEvelS.DcL%vIl") != 0)?"Error-NotNull":"<null>") << std::endl;

	printTokenTreeRoute(myTree, "levels.dcl",           "routeTo levels.dcl           : ");
	printTokenTreeRoute(myTree, "timing.edge.type.lsb", "routeTo timing.edge.type.lsb : ");
	printTokenTreeRoute(myTree, "timing.edge",          "routeTo timing.edge          : ");
	printTokenTreeRoute(myTree, "timing",               "routeTo timing               : ");

	printSubTree(myTree, "levels.dcl");
	printSubTree(myTree, "timing.edge");
	printSubTree(myTree, "config");

	std::cout << std::endl << " TokenTree listing: TreeSize= " << myTree.size() <<std::endl;
	std::vector<std::string> list;
	myTree.list(list);
	for (std::vector<std::string>::iterator itr = list.begin(); itr != list.end(); ++itr) 
		std::cout << " TokenTree:  " << *itr <<std::endl;

	std::cout << std::endl << " TokenTree iteration:"<<std::endl;
	for(TestTree::iterator itr(myTree.begin()); !itr.atEnd(); ++itr) {
		std::cout << "  " << itr.path() 
				  << " (" << (itr.hasDups()?"collision":"unique")
				  << ") ==> " << *itr << std::endl;
	}
	std::cout << std::endl;

	UT_CONFIRM(!myTree.empty());
	myTree.clear();
	UT_CONFIRM(myTree.empty());
	UT_CONFIRM(myTree.size() == 0);
}

//----------------------------------------------------------------------------------
typedef Cosmos::TokenTable<const char> TestTable;
void printTokenTblRoute(TestTable &table, const Cosmos::Token &t, const char *pstr) 
{
	Cosmos::Token remaining;
	const char *val1; 
	bool found = table.route(t, val1, remaining);
	if (val1 == 0) val1 ="**Empty**";
	std::cout << pstr << (found?"Exst":"Null") <<" : "<<val1<<" : "<<remaining<<std::endl;
}

void TokenTest::testTokenTable()
{
	TestTable myTbl;
	std::cout << std::endl << " TokenTbl testing: " <<std::endl;
	myTbl.insert("timing",         "Timing           Value");
	myTbl.insert("config",         "Config           Value");
	myTbl.insert("config.Id",      "Config.Id        Value");
	myTbl.insert("levels.dcl.min", "Levels.Dcl.Min   Value");
	myTbl.insert("levels.dcl",     "Levels.Dcl       Value");
	myTbl.insert("levels.dcl.max", "Levels.Dcl.Max   Value");
	myTbl.insert("le^els.dcl.vol", "Le^els.Dcl.Vol   Value");
	myTbl.insert("le^els.dcl.vol.spec", "Le^els.Dcl.Vol.spec   Value");
	myTbl.insert("le*els.dcl.vch", "Le*els.Dcl.Vch   Value");
	myTbl.insert("le#els.dcl.vcl", "Le#els.Dcl.Vcl   Value");
	myTbl.insert("levels",         "Levels           Value");
	myTbl.insert("timing.edge",    "Timing.Edge      Value");
	// Test collision
	myTbl.insert("levels.dcl&vil", "Levels.Dcl&vil (collision0) Value");
	UT_CONFIRM(myTbl.find      ("levels.dcl^vil") != 0);
	UT_CONFIRM(myTbl.findUnique("levels.dcl^vil") == 0);
	myTbl.insert("levels.dcl*vil", "Levels.Dcl*vil (collision1) Value");
	UT_CONFIRM(myTbl.find      ("levels.dcl^vil") == 0);
	myTbl.insert("levels.dcl^vil", "Levels.Dcl^vil (collision2) Value");

	std::cout << "find  Levels         : "<< myTbl.find("levels"        ) << std::endl;
	std::cout << "find  Levels.Dcl     : "<< myTbl.find("levels.dcl"    ) << std::endl;
	std::cout << "find  Levels.Dcl.Min : "<< myTbl.find("levels.dcl.min") << std::endl;
	std::cout << "find  Levels.Dcl.Max : "<< myTbl.find("levels.dcl.max") << std::endl;
	std::cout << "find  Config         : "<< myTbl.find("config"        ) << std::endl;
	std::cout << "find  Config.Id      : "<< myTbl.find("config.id"     ) << std::endl;
	std::cout << "find  Timing         : "<< myTbl.find("timing"        ) << std::endl;
	std::cout << "find  Timing.Edge    : "<< myTbl.find("timing.edge"   ) << std::endl;
	std::cout << "find  Levels.Dcl&vil (collision0) : "<< myTbl.find("LevEls.Dcl&vIl") << std::endl;
	std::cout << "find  Levels.Dcl*vil (collision1) : "<< myTbl.find("LevEls.dCl*ViL") << std::endl;
	std::cout << "find  Levels.Dcl^vil (collision2) : "<< myTbl.find("lEvelS.DcL^vIl") << std::endl;
	std::cout << "find  Levels.Dcl%vil (<null>)     : "
			  << ((myTbl.find("lEvelS.DcL%vIl") != 0)?"Error-NotNull":"<null>") << std::endl;

	printTokenTblRoute(myTbl, "levels.dcl",           "routeTo levels.dcl           : ");
	printTokenTblRoute(myTbl, "timing.edge.type.lsb", "routeTo timing.edge.type.lsb : ");
	printTokenTblRoute(myTbl, "timing.edge",          "routeTo timing.edge          : ");
	printTokenTblRoute(myTbl, "timing",               "routeTo timing               : ");

	std::cout << std::endl << " TokenTbl listing: TblSize= " << myTbl.size() << std::endl;
	std::vector<std::string> list;
	myTbl.list(list);
	for (std::vector<std::string>::iterator itr = list.begin(); itr != list.end(); ++itr) 
		std::cout << " TokenTable:  " << *itr <<std::endl;

	UT_CONFIRM(!myTbl.empty());
	myTbl.clear();
	UT_CONFIRM(myTbl.empty());
	UT_CONFIRM(myTbl.size() == 0);
}

//----------------------------------------------------------------------------------
//----------------------------------------------------------------------------------
int main(int argc, char *argv[])
{
	TokenTest test(argc, argv);
	test.DoRun();
}
