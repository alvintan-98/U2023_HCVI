#include "cosmlib/unit_test/UnitTest.h"
#include "cosmlib/string_util/OStreamFlags.h"

#include <iomanip>

using namespace LTXC;
using Cosmos::OStreamFlags;

class OStreamTest : public Cosmos::UnitTest {
public:
	OStreamTest(int argc, char*argv[]) { }

	~OStreamTest() { }

	void Run();
};

//-------------------------------------------------------------
class DoPrint {
	friend std::ostream &operator<<(std::ostream &str, DoPrint const &rhs);
	const std::string _myName;
public:
	DoPrint():_myName("printer") {}
	~DoPrint() {}

	void display(std::ostream &str) {
		if      (OStreamFlags::isXml(str))  str << " Xdisplay: " << _myName;
		else if (OStreamFlags::isHtml(str)) str << " Hdisplay: " << _myName;
		else                                        str << " Ndisplay: " << _myName;
	}

private: // Disallow copies of any kind.
	DoPrint(const DoPrint&);
	DoPrint &operator=(const DoPrint&);
};

std::ostream &operator<<(std::ostream &str, DoPrint const &rhs)
{ 
	if      (OStreamFlags::isXml(str))  str << " Xstream: " << rhs._myName;
	else if (OStreamFlags::isHtml(str)) str << " Hstream: " << rhs._myName;
	else                                        str << " Nstream: " << rhs._myName;
	return str;
}

void testCout()
{
	DoPrint nPrint;
	std::cout << "cout::"<< std::endl
		<< nPrint << std::endl
		<< std::setw(25)<<nPrint << std::endl;
	std::cout << std::endl;
	nPrint.display(std::cout);
}

void testOstr(std::ostream &ostr)
{
	DoPrint nPrint;
	ostr << "astr::"<< std::endl
		<< nPrint << std::endl
		<< std::setw(25)<<nPrint << std::endl;
	ostr << std::endl;
	nPrint.display(ostr);
}

//-------------------------------------------------------------
// Our test, 
//  Check the various printing methods, 
//   intermixing in the print stream to assure 
//   objects are carried through properly.
//
//    stdout    of objects
//    ostream   of objects
//    XmlStream of objects
//
void OStreamTest::Run() 
{
	std::stringstream astr;
	std::stringstream bstr;
	std::stringstream cstr;
	std::stringstream tstr;
	bstr << OStreamFlags::html;
	cstr << OStreamFlags::xml;
	tstr << OStreamFlags::text;

	// Create an objects on stack to separate auto-created xmlstream addresses.
	std::cout<< "-Begin cout test -------------------------------------" << std::endl;
	testCout();
	std::cout << std::endl 
		<< "-End cout test -------------------------------------" << std::endl;

	std::cout<< "-Begin norm ostream test -------------------------------------" << std::endl;
	testOstr(astr);
	std::cout << "astr::"<< astr.str() << std::endl 
		<< "-End norm ostream test -------------------------------------" << std::endl;

	std::cout<< "-Begin html ostream test -------------------------------------" << std::endl;
	testOstr(bstr);
	std::cout << "bstr::"<< bstr.str() << std::endl 
		<< "-End html ostream test -------------------------------------" << std::endl;

	std::cout<< "-Begin xml ostream test -------------------------------------" << std::endl;
	testOstr(cstr);
	std::cout << "cstr::"<< cstr.str() << std::endl 
		<< "-End xml ostream test -------------------------------------" << std::endl;

	std::cout<< "-Begin text ostream test -------------------------------------" << std::endl;
	testOstr(tstr);
	std::cout << "tstr::"<< tstr.str() << std::endl 
		<< "-End text ostream test -------------------------------------" << std::endl;
}

int main(int argc, char*argv[])
{
	OStreamTest test(argc, argv);
	test.DoRun();
}
