#include <unit_test/BoostTestSut.h>

#include <Unison.h>
#include <iostream>
#include <vector>
#include <string>
#include <memory>

#include <ExternalVarSupport.h>
#include "UnitTestSupport.h"
#include <boost/algorithm/string/erase.hpp>
#include <boost/assign/list_of.hpp>
#include <boost/typeof/typeof.hpp>

#include "../Serialize.h"
#include "../Deserialize.h"

#include "include/dev/PinSupport.h"


using namespace UTL;
using UTL_SV_Helpers::ClearScalarValue;
using namespace boost::assign;
using namespace LTXC::UnitTest;


#include "../SVs.h"

namespace SVs = LTXC::Uipc::SVs;


class BasicVarComImpl : public LTXC::Uipc::SVs::BasicVarComServant
{
public:
    virtual LTXC::Uipc::SVs::BasicVar get(const std::string &input);
};


SVs::BasicVar BasicVarComImpl::get(const std::string &input)
{
    UTL::IntS test(968);
    return LTXC::MakeUipc(test);
}


template<typename T>
bool SVTest(T const & control)
{
    auto uipcInfo = LTXC::MakeUipc(control);
    T result;
    LTXC::MakeBasicVar(uipcInfo, result);
    T resultCheck = static_cast<T &>(result);
    std::cout << "Control: ";
    control.Print(); 
    std::cout << "Test:   ";
    resultCheck.Print();
    std::cout << std::endl;
    return (control == resultCheck);
}

void header(std::string str)
{
    std::cout << std::endl;
    std::cout << "-------------" << std::endl;
    std::cout << str << std::endl;
    std::cout << "-------------" << std::endl;
}


BOOST_AUTO_TEST_SUITE(UIPCTest)

BOOST_AUTO_TEST_CASE(Test)
{

    //Setup enum
    enum RegEnum 
    {
        RE_OFF,
        RE_LOW,
        RE_MEDIUM,
        RE_REGULAR,
        RE_HIGH,
        RE_KABOOM
    };


    //Setup some pins to use
    std::vector<int> resources({-1,-1,-1});
    UTL_AllocateDynamicPin("Pin1", resources);
    UTL_AllocateDynamicPin("Pin2", resources);
    UTL_AllocateDynamicPin("Pin3", resources);

    //Single site test
    {
    //BoolS
    header("BoolS");
    UTL::BoolS test(true);
    BOOST_CHECK(SVTest(test));
    test = false;
    BOOST_CHECK(SVTest(test));
    test = UTL::UTL_VOID;
    BOOST_CHECK(SVTest(test));
    }
    {
    //IntS
    header("IntS");
    UTL::IntS test(968);
    BOOST_CHECK(SVTest(test));
    test = (-500);
    BOOST_CHECK(SVTest(test));
    test = UTL::UTL_VOID;
    BOOST_CHECK(SVTest(test));
    }
    {
    //UnsignedS
    header("UnsignedS");
    UTL::UnsignedS test(968);
    BOOST_CHECK(SVTest(test));
    test = 500;
    BOOST_CHECK(SVTest(test));
    test = UTL::UTL_VOID;
    BOOST_CHECK(SVTest(test));
    }
    {
    //FloatS
    header("FloatS");
    UTL::FloatS test(-968);
    BOOST_CHECK(SVTest(test));
    test = 500.5;
    BOOST_CHECK(SVTest(test));
    test = UTL::UTL_VOID;
    BOOST_CHECK(SVTest(test));
    }
    {
    //StringS
    header("StringS");
    UTL::StringS test("TEST!");
    BOOST_CHECK(SVTest(test));
    test = "StringTest3!";
    BOOST_CHECK(SVTest(test));
    test = UTL::UTL_VOID;
    BOOST_CHECK(SVTest(test));
    }
    {
    //EnumS
    //header("EnumS");
    //UTL::EnumS<RegEnum> test(typeid(RegEnum));
    //BOOST_CHECK(SVTest(test));
    //test = RegEnum::RE_OFF;
    //BOOST_CHECK(SVTest(test));
    //test = RegEnum::RE_LOW;
    //BOOST_CHECK(SVTest(test));
    }
    {
    //BoolS1D
    header("BoolS1D");
    UTL::BoolS1D test(10,true);
    BOOST_CHECK(SVTest(test));
    test[5] = false;
    BOOST_CHECK(SVTest(test));
    test = UTL::UTL_VOID;
    BOOST_CHECK(SVTest(test));
    }
    {
    //BoolS2D
    header("BoolS2D");
    UTL::BoolS2D test(2,5,true);
    BOOST_CHECK(SVTest(test));
    test[1] = false;
    BOOST_CHECK(SVTest(test));
    test = UTL::UTL_VOID;
    BOOST_CHECK(SVTest(test));
    }
    {
    //BoolS3D
    header("BoolS3D");
    UTL::BoolS3D test(2,5,3,true);
    BOOST_CHECK(SVTest(test));
    test[1][4][2] = false;
    BOOST_CHECK(SVTest(test));
    test = UTL::UTL_VOID;
    BOOST_CHECK(SVTest(test));
    }
    {
    //IntS1D
    header("IntS1D");
    UTL::IntS1D test(2,5);
    BOOST_CHECK(SVTest(test));
    test[1] = -689;
    BOOST_CHECK(SVTest(test));
    test = UTL::UTL_VOID;
    BOOST_CHECK(SVTest(test));
    }
    {
    //IntS2D
    header("IntS2D");
    UTL::IntS2D test(2,5,5);
    BOOST_CHECK(SVTest(test));
    test[1][4] = -689;
    BOOST_CHECK(SVTest(test));
    test = UTL::UTL_VOID;
    BOOST_CHECK(SVTest(test));
    }
    {
    //IntS3D
    header("IntS3D");
    UTL::IntS3D test(2,5,3,5);
    BOOST_CHECK(SVTest(test));
    test[1][4][2] = 689;
    BOOST_CHECK(SVTest(test));
    test = UTL::UTL_VOID;
    BOOST_CHECK(SVTest(test));
    }
    {
    //UnsignedS1D
    header("UnsignedS1D");
    UTL::UnsignedS1D test(2,5);
    BOOST_CHECK(SVTest(test));
    test[1] = 689;
    BOOST_CHECK(SVTest(test));
    test = UTL::UTL_VOID;
    BOOST_CHECK(SVTest(test));
    }
    {
    //UnsignedS2D
    header("UnsignedS2D");
    UTL::UnsignedS2D test(2,5,5);
    BOOST_CHECK(SVTest(test));
    test[1][4] = 689;
    BOOST_CHECK(SVTest(test));
    test = UTL::UTL_VOID;
    BOOST_CHECK(SVTest(test));
    }
    {
    //UnsignedS3D
    header("UnsignedS3D");
    UTL::UnsignedS3D test(2,5,3,5);
    BOOST_CHECK(SVTest(test));
    test[1][4][2] = 689;
    BOOST_CHECK(SVTest(test));
    test = UTL::UTL_VOID;
    BOOST_CHECK(SVTest(test));
    }
    {
    //FloatS1D   
    header("FloatS1D");
    UTL::FloatS1D test(2,5);
    BOOST_CHECK(SVTest(test));
    test[1] = -689.34;
    BOOST_CHECK(SVTest(test));
    test = UTL::UTL_VOID;
    BOOST_CHECK(SVTest(test));
    }
    {
    //FloatS2D 
    header("FloatS2D");
    UTL::FloatS2D test(2,5,5);
    BOOST_CHECK(SVTest(test));
    test[1][4] = -689.34;
    BOOST_CHECK(SVTest(test));
    test = UTL::UTL_VOID;
    BOOST_CHECK(SVTest(test));
    }
    {
    //FloatS3D
    header("FloatS3D");
    UTL::FloatS3D test(2,5,3,5);
    BOOST_CHECK(SVTest(test));
    test[1][4][2] = -689.34;
    BOOST_CHECK(SVTest(test));
    test = UTL::UTL_VOID;
    BOOST_CHECK(SVTest(test));
    }
    {
    //StringS1D
    header("StringS1D");
    UTL::StringS1D test(2,"TEST");
    BOOST_CHECK(SVTest(test));
    test[1] = "NEXT TEST";
    BOOST_CHECK(SVTest(test));
    test = UTL::UTL_VOID;
    BOOST_CHECK(SVTest(test));
    }
    {
    //StringS2D
    header("StringS2D");
    UTL::StringS2D test(2,5,"TEST");
    BOOST_CHECK(SVTest(test));
    test[1][4] = "NEXT TEST";
    BOOST_CHECK(SVTest(test));
    test = UTL::UTL_VOID;
    BOOST_CHECK(SVTest(test));
    }
    {
    //StringS3D
    header("StringS3D");
    UTL::StringS3D test(2,5,3,"TEST");
    BOOST_CHECK(SVTest(test));
    test[1][4][2] = "NEXT TEST";
    BOOST_CHECK(SVTest(test));
    test = UTL::UTL_VOID;
    BOOST_CHECK(SVTest(test));
    }

    //MultiSite
    {
    //PinM
    header("PinM");
    UTL::PinM test("Pin1");
    BOOST_CHECK(SVTest(test));
    test = "Pin2";
    BOOST_CHECK(SVTest(test));
    test = UTL::UTL_VOID;
    BOOST_CHECK(SVTest(test));
    }
    {
    //PinML
    header("PinML");
    UTL::PinML test(UTL::PinM("Pin1"));
    BOOST_CHECK(SVTest(test));
    test = (test + UTL::PinM("Pin2")) + UTL::PinM("Pin3");
    BOOST_CHECK(SVTest(test));
    test = UTL::UTL_VOID;
    BOOST_CHECK(SVTest(test));
    }
    {
    //BoolM
    header("BoolM");
    UTL::BoolM test(true);
    BOOST_CHECK(SVTest(test));
    test[SITE_2] = false;
    BOOST_CHECK(SVTest(test));
    test[SITE_2] = UTL::UTL_VOID;
    BOOST_CHECK(SVTest(test));
    }
    {
    //IntM
    header("IntM");
    UTL::IntM test(56);
    BOOST_CHECK(SVTest(test));
    test[SITE_2] = -533;
    BOOST_CHECK(SVTest(test));
    test[SITE_2] = UTL::UTL_VOID;
    BOOST_CHECK(SVTest(test));
    test = UTL::UTL_VOID;
    BOOST_CHECK(SVTest(test));
    }
    {
    //UnsignedM
    header("UnsignedM");
    UTL::UnsignedM test(56);
    BOOST_CHECK(SVTest(test));
    test[SITE_2] = 533;
    BOOST_CHECK(SVTest(test));
    test[SITE_2] = UTL::UTL_VOID;
    BOOST_CHECK(SVTest(test));
    }
    {
    //FloatM
    header("FloatM");
    UTL::FloatM test(56);
    BOOST_CHECK(SVTest(test));
    test[SITE_2] = -533.2;
    BOOST_CHECK(SVTest(test));
    test[SITE_2] = UTL::UTL_VOID;
    BOOST_CHECK(SVTest(test));
    test = UTL::UTL_VOID;
    BOOST_CHECK(SVTest(test));
    }
    {
    //StringM
    header("StringM");
    UTL::StringM test("One");
    BOOST_CHECK(SVTest(test));
    test[SITE_2] = "Two";
    BOOST_CHECK(SVTest(test));
    test[SITE_2] = UTL::UTL_VOID;
    BOOST_CHECK(SVTest(test));
    test = UTL::UTL_VOID;
    BOOST_CHECK(SVTest(test));
    }
    {
    //BoolM1D
    header("BoolM1D");
    UTL::BoolM1D test(5,true);
    BOOST_CHECK(SVTest(test));
    test[SITE_2] = false;
    BOOST_CHECK(SVTest(test));
    test[SITE_2][1] = true;
    BOOST_CHECK(SVTest(test));
    test[SITE_2] = UTL::UTL_VOID;
    BOOST_CHECK(SVTest(test));
    }
    {
    //BoolM2D
    header("BoolM2D");
    UTL::BoolM2D test(5,2,true);
    BOOST_CHECK(SVTest(test));
    test[SITE_2] = false;
    BOOST_CHECK(SVTest(test));
    test[SITE_2][1][1] = true;
    BOOST_CHECK(SVTest(test));
    test[SITE_2] = UTL::UTL_VOID;
    BOOST_CHECK(SVTest(test));
    }
    {
    //BoolM3D
    header("BoolM3D");
    UTL::BoolM3D test(5,2,3,true);
    BOOST_CHECK(SVTest(test));
    test[SITE_2] = false;
    BOOST_CHECK(SVTest(test));
    test[SITE_2][1][0][2] = true;
    BOOST_CHECK(SVTest(test));
    test[SITE_2] = UTL::UTL_VOID;
    BOOST_CHECK(SVTest(test));
    }
    {
    //IntM1D
    header("IntM1D");
    UTL::IntM1D test(5,70);
    BOOST_CHECK(SVTest(test));
    test[SITE_2] = -39;
    BOOST_CHECK(SVTest(test));
    test[SITE_2][1] = 3;
    BOOST_CHECK(SVTest(test));
    test[SITE_2] = UTL::UTL_VOID;
    BOOST_CHECK(SVTest(test));
    }
    {
    //IntM2D
    header("IntM2D");
    UTL::IntM2D test(5,2,70);
    BOOST_CHECK(SVTest(test));
    test[SITE_2] = -39;
    BOOST_CHECK(SVTest(test));
    test[SITE_2][1][1] = 3;
    BOOST_CHECK(SVTest(test));
    test[SITE_2] = UTL::UTL_VOID;
    BOOST_CHECK(SVTest(test));
    }
    {
    //IntM3D
    header("IntM3D");
    UTL::IntM3D test(5,2,3,70);
    BOOST_CHECK(SVTest(test));
    test[SITE_2] = -39;
    BOOST_CHECK(SVTest(test));
    test[SITE_2][1][1][2] = 3;
    BOOST_CHECK(SVTest(test));
    test[SITE_2] = UTL::UTL_VOID;
    BOOST_CHECK(SVTest(test));
    }
    {
    //UnsignedM1D
    header("UnsignedM1D");
    UTL::UnsignedM1D test(5,70);
    BOOST_CHECK(SVTest(test));
    test[SITE_2] = 39;
    BOOST_CHECK(SVTest(test));
    test[SITE_2][1] = 3;
    BOOST_CHECK(SVTest(test));
    test[SITE_2] = UTL::UTL_VOID;
    BOOST_CHECK(SVTest(test));
    }
    {
    //UnsignedM2D
    header("UnsignedM2D");
    UTL::UnsignedM2D test(5,2,70);
    BOOST_CHECK(SVTest(test));
    test[SITE_2] = 39;
    BOOST_CHECK(SVTest(test));
    test[SITE_2][1][1] = 3;
    BOOST_CHECK(SVTest(test));
    test[SITE_2] = UTL::UTL_VOID;
    BOOST_CHECK(SVTest(test));
    }
    {
    //UnsignedM3D
    header("UnsignedM3D");
    UTL::UnsignedM3D test(5,2,3,70);
    BOOST_CHECK(SVTest(test));
    test[SITE_2] = 39;
    BOOST_CHECK(SVTest(test));
    test[SITE_2][1][1][2] = 3;
    BOOST_CHECK(SVTest(test));
    test[SITE_2] = UTL::UTL_VOID;
    BOOST_CHECK(SVTest(test));
    }
    {
    //FloatM1D
    header("FloatM1D");
    UTL::FloatM1D test(5,70);
    BOOST_CHECK(SVTest(test));
    test[SITE_2] = 39;
    BOOST_CHECK(SVTest(test));
    test[SITE_2][1] = 3;
    BOOST_CHECK(SVTest(test));
    test[SITE_2] = UTL::UTL_VOID;
    BOOST_CHECK(SVTest(test));
    }
    {
    //FloatM2D
    header("FloatM2D");
    UTL::FloatM2D test(5,2,70);
    BOOST_CHECK(SVTest(test));
    test[SITE_2] = -39.5;
    BOOST_CHECK(SVTest(test));
    test[SITE_2][1][1] = 3;
    BOOST_CHECK(SVTest(test));
    test[SITE_2] = UTL::UTL_VOID;
    BOOST_CHECK(SVTest(test));
    }
    {
    //FloatM3D
    header("FloatM3D");
    UTL::FloatM3D test(5,2,3,70);
    BOOST_CHECK(SVTest(test));
    test[SITE_2] = -39.5;
    BOOST_CHECK(SVTest(test));
    test[SITE_2][1][1][2] = 3;
    BOOST_CHECK(SVTest(test));
    test[SITE_2] = UTL::UTL_VOID;
    BOOST_CHECK(SVTest(test));
    }
/*
    //Make server
    LTXC::Uipc::LocalServer server("uipc_unittest_sv");
    server.serve(new BasicVarComImpl(), "top");

    //Make client
    LTXC::Uipc::RemoteServer rServer("mil-jvennema-cnt", server.getPort());

    LTXC::Uipc::SVs::BasicVarCom client(rServer, "top");

    
    UTL::IntS test(968);
    auto bvt = LTXC::MakeUipc(test);
    auto bv  = client.get("hello");
    BOOST_CHECK(bv.data.value.uipcGetWhichMember() == bvt.data.value.uipcGetWhichMember());
    BOOST_CHECK(bv.data.type == bvt.data.type);
    BOOST_CHECK(bv.data.cfg == bvt.data.cfg);
    BOOST_CHECK(bv.data.value.iv() == bvt.data.value.iv());


    //LTXC::MakeBasicVar(bv, *var);
    
    server.requestShutdown();
    server.waitForShutdown();
*/
}

BOOST_AUTO_TEST_SUITE_END()

bool Setup()
{
    extern bool LoadDrivers(const std::vector<std::string> & vec);
    if (!LoadDrivers(std::vector<std::string> ()))
        return false;
    SetLoadedSites(list_of(UTL::SITE_1)(UTL::SITE_2));
    SetActiveSites(list_of(UTL::SITE_1)(UTL::SITE_2));
    return true;
}
RUN_TESTS_WITH_SETUP(&Setup,NULL);
