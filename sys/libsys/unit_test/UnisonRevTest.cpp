#include <unistd.h>
#include "unit_test/LtxSutMacros.h"
#include "UnisonRev.h"
#include <sys/stat.h>
#include <sys/types.h>
#include <fcntl.h>
#include "UnisonRelease.h"
#include <cstring>
#include <cstdio>
#include <iostream>
#include <boost/range/combine.hpp>

using namespace UTL;

#define CHECK_FALSE(x) CHECK(!(x))

TEST(UnisonRevTest)
{
                            // test operation with invalid revisions
    UnisonRev rev1;
    CHECK(rev1.Valid() == false);
    UnisonRev rev2("U17031");
    CHECK(rev2.Valid() == false);
    CHECK(rev1.GetMajorNumber() == -1);
    CHECK(rev1.GetMinorNumber() == -1);
    CHECK(rev1.GetBugFixNumber() == -1);
    CHECK(rev1.GetModifier() == ' ');
    std::string str1 = rev1.GetRevision();
    CHECK(str1.size() == 0);
    CHECK((rev1 == rev2) == true);
    CHECK((rev1 != rev2) == false);
    CHECK((rev1 < rev2) == false);
    CHECK((rev1 <= rev2) == true);
    CHECK((rev1 > rev2) == false);
    CHECK((rev1 >= rev2) == true);

                            // test operation with valid revisions
    UnisonRev rev3("U1.0.2");
    CHECK(rev3.Valid() == true);
    CHECK(rev3.GetMajorNumber() == 1);
    CHECK(rev3.GetMinorNumber() == 0);
    CHECK(rev3.GetBugFixNumber() == 2);
    CHECK(rev1.GetModifier() == ' ');
    str1 = rev3.GetRevision();
    CHECK(str1 == "U1.0.2");
    CHECK((rev3 == rev2) == false);         // compare to invalid
    CHECK((rev3 != rev2) == true);
    // rev2 is invalid, so rev3 is greater than rev2
    CHECK((rev3 > rev2) == true);
    CHECK((rev3 >= rev2) == true);
    CHECK((rev3 < rev2) == false);
    CHECK((rev3 <= rev2) == false);

    rev1 = rev3;
    CHECK(rev1.Valid() == true);
    CHECK(rev1.GetMajorNumber() == 1);
    CHECK(rev1.GetMinorNumber() == 0);
    CHECK(rev1.GetBugFixNumber() == 2);
    CHECK(rev1.GetModifier() == ' ');
    CHECK((rev1 == rev3) == true);
    CHECK((rev1 != rev3) == false);
    CHECK((rev1 < rev3) == false);
    CHECK((rev1 <= rev3) == true);
    CHECK((rev1 > rev3) == false);
    CHECK((rev1 >= rev3) == true);

    rev2 = "U2.30.21";
    CHECK(rev2.Valid() == true);
    CHECK(rev2.GetMajorNumber() == 2);
    CHECK(rev2.GetMinorNumber() == 30);
    CHECK(rev2.GetBugFixNumber() == 21);

    rev1 = "U1.30.21";                  // check Major rev bit for comparison
    CHECK((rev1 == rev2) == false);
    CHECK((rev1 != rev2) == true);
    CHECK((rev1 < rev2) == true);
    CHECK((rev2 < rev1) == false);
    CHECK((rev1 <= rev2) == true);
    CHECK((rev1 > rev2) == false);
    CHECK((rev2 > rev1) == true);
    CHECK((rev1 >= rev2) == false);

    rev1 = "U2.29.21";                  // check Minor for comparison
    CHECK((rev1 == rev2) == false);
    CHECK((rev1 != rev2) == true);
    CHECK((rev1 < rev2) == true);
    CHECK((rev2 < rev1) == false);
    CHECK((rev1 <= rev2) == true);
    CHECK((rev1 > rev2) == false);
    CHECK((rev2 > rev1) == true);
    CHECK((rev1 >= rev2) == false);

    rev1 = "U2.30.20";                  // check BugFix for comparison
    CHECK((rev1 == rev2) == false);
    CHECK((rev1 != rev2) == true);
    CHECK((rev1 < rev2) == true);
    CHECK((rev2 < rev1) == false);
    CHECK((rev1 <= rev2) == true);
    CHECK((rev1 > rev2) == false);
    CHECK((rev2 > rev1) == true);
    CHECK((rev1 >= rev2) == false);

    UnisonRev rev5("U3.1.D5");
    CHECK(rev5.Valid() == true);
    CHECK(rev5.GetRevision() == "U3.1.D5");
    UnisonRev rev4("U3.1.P4");
    CHECK(rev4.Valid() == true);
    CHECK(rev4.GetRevision() == "U3.1.P4");
    rev3 = "U3.1.A3";
    CHECK(rev3.Valid() == true);
    CHECK(rev3.GetRevision() == "U3.1.A3");
    rev2 = "U3.1.B2";
    CHECK(rev2.Valid() == true);
    CHECK(rev2.GetRevision() == "U3.1.B2");
    rev1 = "U3.1.0";
    CHECK(rev1.Valid() == true);
    CHECK(rev1.GetRevision() == "U3.1.0");
                            //Test invalid names
    rev1 = "U3.1.C1";
    CHECK_FALSE(rev1.Valid());
    rev1 = "U3.01.1";
    CHECK_FALSE(rev1.Valid());
    rev1 = "U03.1.1";
    CHECK_FALSE(rev1.Valid());
    rev1 = "U3.1.01";
    CHECK_FALSE(rev1.Valid());
    rev1 = "U0170";
    CHECK_FALSE(rev1.Valid());
    rev1 = "1703";
    CHECK_FALSE(rev1.Valid());
    rev1 = "1703.P1";
    CHECK_FALSE(rev1.Valid());
    rev1 = "U4.5.X";
    CHECK_FALSE(rev1.Valid());
    rev1 = "U4.5.X.SJ20170113";
    CHECK_FALSE(rev1.Valid());

    rev1 = "U1703.D1";
    CHECK(rev1.Valid());
    CHECK(rev1.GetMajorNumber() == 17);
    CHECK(rev1.GetMinorNumber() == 3);
    CHECK(rev1.GetBugFixNumber() == -1);
    CHECK(rev1.GetModifier() == ' ');
    rev1 = "U1703.A1.B0";
    CHECK(rev1.Valid());
    CHECK(rev1.GetMajorNumber() == 17);
    CHECK(rev1.GetMinorNumber() == 3);
    CHECK(rev1.GetBugFixNumber() == 1);
    CHECK(rev1.GetModifier() == 'A');
    rev1 = "U1703.B0";
    CHECK(rev1.Valid());
    CHECK(rev1.GetMajorNumber() == 17);
    CHECK(rev1.GetMinorNumber() == 3);
    CHECK(rev1.GetBugFixNumber() == -1);
    CHECK(rev1.GetModifier() == ' ');


    rev1 = "U1709";
    CHECK(rev1.Valid());
    str1 = rev1.GetRevision();
    CHECK(str1.size() == 5);
    rev2 = "U1703.B2";
    CHECK(rev2.Valid());
    CHECK(rev1.GetMajorNumber() == 17);
    CHECK(rev1.GetMinorNumber() == 9);
    CHECK(rev1.GetBugFixNumber() == -1);
    CHECK(rev1.GetModifier() == ' ');
    CHECK(rev2.GetMajorNumber() == 17);
    CHECK(rev2.GetMinorNumber() == 3);
    CHECK(rev2.GetBugFixNumber() == 2);
    CHECK(rev2.GetModifier() == 'B');

    str1 = rev2.GetRevision();
    CHECK(str1.size() == 8);
    CHECK_FALSE((rev1 == rev2));
    CHECK(rev1 != rev2);
    CHECK_FALSE(rev1 < rev2);
    CHECK_FALSE(rev1 <= rev2);
    CHECK(rev1 > rev2);
    CHECK(rev1 >= rev2);

    rev2 = "U5.2.3";
    str1 = rev2.GetRevision();
    CHECK(str1.size() == 6);
    CHECK_FALSE((rev1 == rev2));
    CHECK(rev1 != rev2);
    CHECK_FALSE(rev1 < rev2);
    CHECK_FALSE(rev1 <= rev2);
    CHECK(rev1 > rev2);
    CHECK(rev1 >= rev2);
    rev1 = rev2;
    CHECK(rev1.Valid());
    str1 = rev1.GetRevision();
    CHECK(str1 == "U5.2.3");
    CHECK(rev1.GetMajorNumber() == 5);
    CHECK(rev1.GetMinorNumber() == 2);
    CHECK(rev1.GetBugFixNumber() == 3);
    CHECK(rev1.GetModifier() == ' ');

    rev1 = "U5.1.2.SJ20170113";
    CHECK(rev1.Valid());
    str1 = rev1.GetRevision();
    CHECK(str1 == "U5.1.2");
    CHECK(rev1.GetMajorNumber() == 5);
    CHECK(rev1.GetMinorNumber() == 1);
    CHECK(rev1.GetBugFixNumber() == 2);
    CHECK(rev1.GetModifier() == ' ');

    rev1 = "U5.1.A2.SJ20170113";
    CHECK(rev1.Valid());
    str1 = rev1.GetRevision();
    CHECK(str1 == "U5.1.A2");
    CHECK(rev1.GetMajorNumber() == 5);
    CHECK(rev1.GetMinorNumber() == 1);
    CHECK(rev1.GetBugFixNumber() == 2);
    CHECK(rev1.GetModifier() == 'A');

    rev1 = "U5.1.X.SJ20170113";
    CHECK_FALSE(rev1.Valid());
    CHECK(rev1.GetMajorNumber() == -1);
    CHECK(rev1.GetMinorNumber() == -1);
    CHECK(rev1.GetBugFixNumber() == -1);
    CHECK(rev1.GetModifier() == ' ');


    rev1 = "U1709.SJ20170113";
    CHECK(rev1.Valid());
    str1 = rev1.GetRevision();
    CHECK(str1 == "U1709");
    CHECK(rev1.GetMajorNumber() == 17);
    CHECK(rev1.GetMinorNumber() == 9);
    CHECK(rev1.GetBugFixNumber() == -1);
    CHECK(rev1.GetModifier() == ' ');

    rev1 = "U1709.A1.SJ20170113";
    CHECK(rev1.Valid());
    str1 = rev1.GetRevision();
    CHECK(str1 == "U1709.A1");
    CHECK(rev1.GetMajorNumber() == 17);
    CHECK(rev1.GetMinorNumber() == 9);
    CHECK(rev1.GetBugFixNumber() == 1);
    CHECK(rev1.GetModifier() == 'A');

    rev1 = "U1709.A1.B2";
    CHECK(rev1.Valid());
    str1 = rev1.GetRevision();
    CHECK(str1 == "U1709.A1");
    CHECK(rev1.GetMajorNumber() == 17);
    CHECK(rev1.GetMinorNumber() == 9);
    CHECK(rev1.GetBugFixNumber() == 1);
    CHECK(rev1.GetModifier() == 'A');
    rev2 = "U1709.A1YV20170113";
    CHECK(rev2.GetMajorNumber() == 17);
    CHECK(rev2.GetMinorNumber() == 9);
    CHECK(rev2.GetBugFixNumber() == 1);
    CHECK(rev2.GetModifier() == 'A');
    CHECK_EQUAL(rev1, rev2);

    rev1 = "U1.7.9.BDAY.SJ19880321";
    CHECK(rev1.Valid());
    rev1 = "U1709.BDAY.SJ19880321";
    CHECK(rev1.Valid());
    rev2 = "U1709";
    CHECK(rev2.Valid());
    CHECK_EQUAL(rev1, rev2);
}

TEST(UnisonRevTest2)
{
    std::vector<std::string> strs {
        // Order of these should be sorted:
        "U3.2.D1", "U3.2.D2", "U3.2.P1", "U3.2.P2", "U3.2.A1", "U3.2.A2", "U3.2.B1", "U3.2.B2", "U3.2.0",
        "U4.0.0", "U4.0.1", "U4.1.0", "U4.1.1", "U4.3.0", "U4.3.1", "U4.3.2",
        "U5.0.0", "U5.0.1", "U5.1.0", "U5.1.1", "U5.2.0", "U5.2.1", "U5.2.2",
        "U1703.A1", "U1703.A2", "U1703.B1", "U1703.B2", "U1703", "U1703.1", "U1703.2", "U1703.P1", "U1703.P2",
        "U1709.A1", "U1709.A2", "U1709.B1", "U1709.B2", "U1709", "U1709.1", "U1709.2", "U1709.P1", "U1709.P2",
        "U1803.A1", "U1803.A2", "U1803.B1", "U1803.B2", "U1803", "U1803.1", "U1803.2", "U1803.P1", "U1803.P2"
    };

    std::vector<UTL::UnisonRev> revs ( strs.begin(), strs.end() );

    for(auto && pair : boost::combine(strs, revs))
    {
        auto & str = pair.get<0>();
        auto & rev = pair.get<1>();
        CHECK_EQUAL(str, rev.GetRevision());
    }

    // Sorting it using the < operator should result in the same list as above
    std::sort(revs.begin(), revs.end());

    for(auto && pair : boost::combine(strs, revs))
    {
        auto & str = pair.get<0>();
        auto & rev = pair.get<1>();
        CHECK_EQUAL(str, rev.GetRevision());
    }
}

TEST(TestUnisonRelease)
{
	// During the build /vobs/source/include/user/UnisonRelease.h is updated based off of files in /vobs/source/include/release_numbers.
	// For each UCM project a file needs to be added to the release_numbers directory that is named as <UCM project name>-number. That
	// file should contain the release string which can be compose of:
	//	U<major>.<minor>.<bug fix>
	// or
	//	U<major>.<minro>.<A or B><number>
	// or
	// 	U<major number with 2 digits><minor number with 2 didgits>
	// or
	//
	// Examples: U3.1.0, U3.1.B1, U4.1.A1, etc.
	// The following tests insure that UnisonRelease.h is properly setup. The files in release_numbers should be maintained by the
	// release managers (Serita, Matt, and Ronnie) so contact them if you encounter any issues.
    UnisonRev rev1(UTL_UNISON_RELEASE);
    CHECK(rev1.Valid() == true);
    std::string str1 = rev1.GetRevision();
    CHECK(str1.size() > 0);
    CHECK(str1 == UTL_UNISON_RELEASE);
    fprintf(stdout, "UTL_UNISON_RELEASE = %s - Parsed = %s\n", UTL_UNISON_RELEASE, str1.c_str());
}

bool MyPreSetup()
{
    UTOverrideDriverLoad();
    return true;
}

SIMPLE_RUN_ALL_WITH_PRE_SETUP(MyPreSetup);
