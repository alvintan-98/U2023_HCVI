#include "cosmlib/unit_test/UnitTest.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/string_util/PooledString.h"
#include "cosmlib/string_util/StringPoolMem.h"

#include "math.h"


// Needs to be in LTXC::Cosmos namespace since the test is a friend to the StringPoolMem.
namespace LTXC { namespace Cosmos {
class TestStringPool : public Cosmos::UnitTest
{
public:
  void Run();
  void TestPooledString();
  void TestPooledStringOrDouble();
};


void TestStringPool::Run()
{
	TestPooledString();
	TestPooledStringOrDouble();
}

void TestStringPool::TestPooledString()
{
	// Create a few simple strings
	PooledString abc("abc");
	UT_CONFIRM(abc == "abc");
	PooledString ab("ab");
	UT_CONFIRM(ab == "ab");
	PooledString abcd("abcd");
	UT_CONFIRM(abcd == "abcd");
	// The default constructor gives the pooled empty string
	PooledString empty;
	UT_CONFIRM(empty == "");

	// If we add a string to the pool again we should get the exact same pointer back
	PooledString abc2("abc");
	UT_CONFIRM(abc2 == "abc");
	UT_CONFIRM(abc2 == abc);

	// Test copy constructor
	PooledString abcCopy(abc);
	UT_CONFIRM(abcCopy == "abc");
	UT_CONFIRM(abcCopy == abc);

	// Test assignment operator
	abcCopy = abcd;
	UT_CONFIRM(abcCopy == "abcd");
	UT_CONFIRM(abcCopy == abcd);

	// Test inequality operators
	UT_CONFIRM(abc != "ab");
	UT_CONFIRM(abc != ab);
	UT_CONFIRM(abc != "abcd");
	UT_CONFIRM(abc != abcd);
	UT_CONFIRM(abc != "");
	UT_CONFIRM(abc != empty);

	// Test cast
	const char *str = (const char *)abc;
	UT_CONFIRM(strcmp(str, "abc") == 0);

	// Test nullStr, empty() and clear()
	UT_CONFIRM(empty.empty());
	UT_CONFIRM(!abc.empty());
	UT_CONFIRM(empty == PooledString::nullStr());
	UT_CONFIRM(empty == "");
	UT_CONFIRM(abc != PooledString::nullStr());
	UT_CONFIRM(PooledString::nullStr().empty());
	UT_CONFIRM(PooledString::nullStr() == "");
	PooledString xyz("xyz");
	UT_CONFIRM(!xyz.empty());
	xyz.clear();
	UT_CONFIRM(xyz.empty());
	UT_CONFIRM(xyz == PooledString::nullStr());

	// Test output to a stream
	std::ostringstream myStream;
	myStream << abc;
	UT_CONFIRM(myStream.str() == "abc");


	// Add lots of strings to the pool to check it grows properly. This should be enough to make it grow twice.
	signed int numStrings = Cosmos::StringPoolMem::INIT_BUCKET_COUNT * 2 * Cosmos::StringPoolMem::HASH_GROW_THRESHOLD;
	std::string lastStr;
	for(int i = 0; true; ) {
		std::stringstream sname;
		sname<<"tmp"<<i;
		PoolString(sname.str());
		if (++i > numStrings) {
			lastStr = sname.str();
			break;
		}
	}
	// Check a few of the strings to make sure they were added ok
	UT_CONFIRM(PoolString("tmp0") == "tmp0");
	UT_CONFIRM(PoolString(lastStr) == lastStr.c_str());
	// Check some of the pointers for the strings we originally added are still valid
	UT_CONFIRM(PoolString("abc") == abc);
	UT_CONFIRM(PoolString("") == empty);
}

void TestStringPool::TestPooledStringOrDouble()
{
	PooledStringOrDouble psd;
	PooledString testString("this is a test string");
	PooledString testString2("here's another string");

	// Test newly-constructed object - should be empty
	UT_CONFIRM(psd.getType() == PooledStringOrDouble::NoType);
	UT_CONFIRM(Cosmos::RealValue(psd.getDouble()).isNan());
	UT_CONFIRM(psd.getString().empty());

	// Set to a double value
	psd.setDouble(42.0);
	UT_CONFIRM(psd.getType() == PooledStringOrDouble::DoubleType);
	UT_CONFIRM((int)psd.getDouble() == 42);
	UT_CONFIRM(psd.getString().empty());

	// Set to a string value
	psd.setString(testString);
	UT_CONFIRM(psd.getType() == PooledStringOrDouble::StringType);
	UT_CONFIRM(Cosmos::RealValue(psd.getDouble()).isNan());
	UT_CONFIRM(psd.getString() == testString);

	// Reset back to empty
	psd.setEmpty();
	UT_CONFIRM(psd.getType() == PooledStringOrDouble::NoType);
	UT_CONFIRM(Cosmos::RealValue(psd.getDouble()).isNan());
	UT_CONFIRM(psd.getString().empty());

	// Test constructor from a double
	PooledStringOrDouble psd_double(-99.0);
	UT_CONFIRM(psd_double.getType() == PooledStringOrDouble::DoubleType);
	UT_CONFIRM((int)psd_double.getDouble() == -99);
	UT_CONFIRM(psd_double.getString().empty());

	// Test constructor from a string
	PooledStringOrDouble psd_string(testString2);
	UT_CONFIRM(psd_string.getType() == PooledStringOrDouble::StringType);
	UT_CONFIRM(Cosmos::RealValue(psd.getDouble()).isNan());
	UT_CONFIRM(psd_string.getString() == testString2);

	// Test copy constructor
	PooledStringOrDouble psd_copy1(psd);
	PooledStringOrDouble psd_copy2(psd_double);
	PooledStringOrDouble psd_copy3(psd_string);
	UT_CONFIRM(psd_copy1.getType() == PooledStringOrDouble::NoType);
	UT_CONFIRM(Cosmos::RealValue(psd.getDouble()).isNan());
	UT_CONFIRM(psd_copy1.getString().empty());
	UT_CONFIRM(psd_copy2.getType() == PooledStringOrDouble::DoubleType);
	UT_CONFIRM((int)psd_copy2.getDouble() == -99);
	UT_CONFIRM(psd_copy2.getString().empty());
	UT_CONFIRM(psd_copy3.getType() == PooledStringOrDouble::StringType);
	UT_CONFIRM(Cosmos::RealValue(psd.getDouble()).isNan());
	UT_CONFIRM(psd_copy3.getString() == testString2);

	// Test assignment operator
	psd = psd_double;
	UT_CONFIRM(psd.getType() == PooledStringOrDouble::DoubleType);
	UT_CONFIRM((int)psd.getDouble() == -99);
	UT_CONFIRM(psd.getString().empty());
	psd = psd_string;
	UT_CONFIRM(psd.getType() == PooledStringOrDouble::StringType);
	UT_CONFIRM(Cosmos::RealValue(psd.getDouble()).isNan());
	UT_CONFIRM(psd.getString() == testString2);
	psd = psd_copy1;
	UT_CONFIRM(psd.getType() == PooledStringOrDouble::NoType);
	UT_CONFIRM(Cosmos::RealValue(psd.getDouble()).isNan());
	UT_CONFIRM(psd.getString().empty());
}
}}
int main (int argc, char ** argv)
{
	LTXC::Cosmos::TestStringPool test;
	test.DoRun();
	return 0;
}

