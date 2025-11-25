#include "cosmlib/unit_test/UnitTest.h"
#include "cosmlib/numeric/EngValue.h"
#include <limits>
#include <iomanip>

using namespace LTXC;

namespace {
	class TestEngV : public Cosmos::UnitTest {
	public:
		void Run();
		bool DoNumTest();
	};
}

void TestEngV::Run()
{
	UT_CONFIRM(DoNumTest());
}


#define UT_CONFIRM(condition) DoConfirm(condition, #condition, __FILE__, __LINE__)
namespace {
	bool compare(double v1, double v2) {
		double rounder(1e-24);
		if (v1 > v2+rounder) return false;
		if (v1 < v2-rounder) return false;
		return true;
	}
}

bool TestEngV::DoNumTest()
{
	double zval( 0.0);
	double pval( 1.0);
	double nval(-1.0);

	double pinf( std::numeric_limits<double>::infinity());
	double ninf(-std::numeric_limits<double>::infinity());
	double qnan( std::numeric_limits<double>::quiet_NaN());
	
	std::cout <<" testing EngValue type checking:"
			  <<std::endl;

	bool failed(false);
	failed |= UT_LOG( Cosmos::RealValue(zval).isZero());
	failed |= UT_LOG(!Cosmos::RealValue(pval).isZero());
	failed |= UT_LOG(!Cosmos::RealValue(nval).isZero());
	failed |= UT_LOG(!Cosmos::RealValue(pinf).isZero());
	failed |= UT_LOG(!Cosmos::RealValue(ninf).isZero());
	failed |= UT_LOG(!Cosmos::RealValue(qnan).isZero());

	failed |= UT_LOG( Cosmos::RealValue(zval).isFinite());
	failed |= UT_LOG( Cosmos::RealValue(pval).isFinite());
	failed |= UT_LOG( Cosmos::RealValue(nval).isFinite());
	failed |= UT_LOG(!Cosmos::RealValue(pinf).isFinite());
	failed |= UT_LOG(!Cosmos::RealValue(ninf).isFinite());
	failed |= UT_LOG(!Cosmos::RealValue(qnan).isFinite());

	failed |= UT_LOG(!Cosmos::RealValue(zval).isNan());
	failed |= UT_LOG(!Cosmos::RealValue(pval).isNan());
	failed |= UT_LOG(!Cosmos::RealValue(nval).isNan());
	failed |= UT_LOG(!Cosmos::RealValue(pinf).isNan());
	failed |= UT_LOG(!Cosmos::RealValue(ninf).isNan());
	failed |= UT_LOG( Cosmos::RealValue(qnan).isNan());

	failed |= UT_LOG(!Cosmos::RealValue(zval).isInf());
	failed |= UT_LOG(!Cosmos::RealValue(pval).isInf());
	failed |= UT_LOG(!Cosmos::RealValue(nval).isInf());
	failed |= UT_LOG( Cosmos::RealValue(pinf).isInf());
	failed |= UT_LOG( Cosmos::RealValue(ninf).isInf());
	failed |= UT_LOG(!Cosmos::RealValue(qnan).isInf());

	unsigned int offs;
	failed |= UT_LOG(compare(Cosmos::SecondsValue  ("  1.232ns "   ), 1.232e-9));
	failed |= UT_LOG(compare(Cosmos::SecondsValue  ("  1.232n s "  ), 1.232e-9));
	failed |= UT_LOG(compare(Cosmos::SecondsValue  (  "1.232n"     ), 1.232e-9));
	failed |= UT_LOG(compare(Cosmos::SecondsValue  ("  1.232e-9"   ), 1.232e-9));
	failed |= UT_LOG(compare(Cosmos::SecondsValue  ("  1.232e-9 s "), 1.232e-9));
	failed |= UT_LOG(compare(Cosmos::SecondsValue  ("  1.232 "     ), 1.232));
	failed |= UT_LOG(compare(Cosmos::SecondsValue  ("  1.232 s "   ), 1.232));
	failed |= UT_LOG(compare(Cosmos::VoltageValue  ("  1.232 V"    ), 1.232));
	failed |= UT_LOG(compare(Cosmos::VoltageValue  ("  1.232 A"    ),  0.0));
	failed |= UT_LOG(compare(Cosmos::VoltageValue  ("  1.232 A", -1), -1.0));
	failed |= UT_LOG(compare(Cosmos::AmperageValue ("  1.232A ", -1), 1.232));
	failed |= UT_LOG(compare(Cosmos::FrequencyValue("  1.232H ", -1), -1));
	failed |= UT_LOG(compare(Cosmos::FrequencyValue("  1.232z ", -1), -1));
	failed |= UT_LOG(compare(Cosmos::FrequencyValue("  1.232H ", -1, &offs), 1.232) && (offs==7));
	failed |= UT_LOG(compare(Cosmos::FrequencyValue("  1.232z  ", -1, &offs), 1.232) && (offs==7));
	failed |= UT_LOG(compare(Cosmos::FrequencyValue("  1.232 z ", -1, &offs), 1.232) && (offs==7));
	failed |= UT_LOG(compare(Cosmos::FrequencyValue("  1.232 Hz "  ), 1.232));
	failed |= UT_LOG(compare(Cosmos::FrequencyValue("  1.232e6Hz " ), 1.232e6));
	failed |= UT_LOG(compare(Cosmos::FrequencyValue("  1.232MHz "  ), 1.232e6));

	std::string sval;
	failed |= UT_LOG(compare(Cosmos::SecondsValue  (" 123 Ms  ",-1,&offs), 123e6) && (offs == 9));
	failed |= UT_LOG(compare(Cosmos::FrequencyValue(" 123 Ms  ",-1,&offs), 123e6) && (offs == 6));
	failed |= UT_LOG(compare(Cosmos::FrequencyValue(" 123 MHz ",-1,&offs), 123e6) && (offs == 9));
	failed |= UT_LOG(compare(Cosmos::VoltageValue  (" 123 M  ", -1,&offs), 123e6) && (offs == 8));
	failed |= UT_LOG(compare(Cosmos::VoltageValue  (" 123e6"   ,-1,&offs), 123e6) && (offs == 6));
	failed |= UT_LOG(compare(Cosmos::VoltageValue (" 123000000",-1,&offs), 123e6) && (offs == 10));
	failed |= UT_LOG(compare(Cosmos::VoltageValue (" 123.00   ",-1,&offs), 123)   && (offs == 10));
	failed |= UT_LOG(compare(Cosmos::VoltageValue (" 123 00   ",-1,&offs), 123)   && (offs == 4));
	failed |= UT_LOG(compare(Cosmos::VoltageValue (" 123.00 f ",-1,&offs), 123e-15) && (offs == 10));
	failed |= UT_LOG(compare(Cosmos::VoltageValue (" 123.00a  ",-1,&offs), 123e-18) && (offs == 10));
	failed |= UT_LOG(compare(Cosmos::VoltageValue(" 123.00 x ",-1,&offs), 123)     && (offs == 7));
	failed |= UT_LOG(compare(Cosmos::VoltageValue(" 123.00x  ",-1,&offs), 123)     && (offs == 7));


	std::cout<<"group: width=1 prec=1"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(49.8714857e31)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(49.8714857e30)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(49.8714857e29)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(49.8714857e28)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(49.8714857e6)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(49.8714857e5)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(49.8714857e4)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(49.8714857e3)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(49.8714857e2)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(49.8714857e1)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(49.8714857e0)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(49.8714857e-1)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(49.8714857e-2)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(49.8714857e-3)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(49.8714857e-4)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(49.8714857e-5)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(49.8714857e-6)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(49.8714857e-7)<<"-next"<<std::endl;

	std::cout<<"group: width=1 prec=4"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(4)<<Cosmos::VoltageValue(49.8714857e31)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(4)<<Cosmos::VoltageValue(49.8714857e30)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(4)<<Cosmos::VoltageValue(49.8714857e29)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(4)<<Cosmos::VoltageValue(49.8714857e28)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(4)<<Cosmos::VoltageValue(49.8714857e6)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(4)<<Cosmos::VoltageValue(49.8714857e5)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(4)<<Cosmos::VoltageValue(49.8714857e4)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(4)<<Cosmos::VoltageValue(49.8714857e3)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(4)<<Cosmos::VoltageValue(49.8714857e2)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(4)<<Cosmos::VoltageValue(49.8714857e1)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(4)<<Cosmos::VoltageValue(49.8714857e0)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(4)<<Cosmos::VoltageValue(49.8714857e-1)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(4)<<Cosmos::VoltageValue(49.8714857e-2)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(4)<<Cosmos::VoltageValue(49.8714857e-3)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(4)<<Cosmos::VoltageValue(49.8714857e-4)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(4)<<Cosmos::VoltageValue(49.8714857e-5)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(4)<<Cosmos::VoltageValue(49.8714857e-6)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(4)<<Cosmos::VoltageValue(49.8714857e-7)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(4)<<Cosmos::VoltageValue(49.8714857e-8)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(4)<<Cosmos::VoltageValue(49.8714857e-9)<<"-next"<<std::endl;

	std::cout<<"group: width=9 prec=-2"<<std::endl;
	std::cout<<std::setw(9)<<std::setprecision(-2)<<Cosmos::VoltageValue(49.8714857e31)<<"-next"<<std::endl;
	std::cout<<std::setw(9)<<std::setprecision(-2)<<Cosmos::VoltageValue(49.8714857e30)<<"-next"<<std::endl;
	std::cout<<std::setw(9)<<std::setprecision(-2)<<Cosmos::VoltageValue(49.8714857e29)<<"-next"<<std::endl;
	std::cout<<std::setw(9)<<std::setprecision(-2)<<Cosmos::VoltageValue(49.8714857e28)<<"-next"<<std::endl;
	std::cout<<std::setw(9)<<std::setprecision(-2)<<Cosmos::VoltageValue(49.8714857e6)<<"-next"<<std::endl;
	std::cout<<std::setw(9)<<std::setprecision(-2)<<Cosmos::VoltageValue(49.8714857e5)<<"-next"<<std::endl;
	std::cout<<std::setw(9)<<std::setprecision(-2)<<Cosmos::VoltageValue(49.8714857e4)<<"-next"<<std::endl;
	std::cout<<std::setw(9)<<std::setprecision(-2)<<Cosmos::VoltageValue(49.8714857e3)<<"-next"<<std::endl;
	std::cout<<std::setw(9)<<std::setprecision(-2)<<Cosmos::VoltageValue(49.8714857e2)<<"-next"<<std::endl;
	std::cout<<std::setw(9)<<std::setprecision(-2)<<Cosmos::VoltageValue(49.8714857e1)<<"-next"<<std::endl;
	std::cout<<std::setw(9)<<std::setprecision(-2)<<Cosmos::VoltageValue(49.8714857e0)<<"-next"<<std::endl;
	std::cout<<std::setw(9)<<std::setprecision(-2)<<Cosmos::VoltageValue(49.8714857e-1)<<"-next"<<std::endl;
	std::cout<<std::setw(9)<<std::setprecision(-2)<<Cosmos::VoltageValue(49.8714857e-2)<<"-next"<<std::endl;
	std::cout<<std::setw(9)<<std::setprecision(-2)<<Cosmos::VoltageValue(49.8714857e-3)<<"-next"<<std::endl;
	std::cout<<std::setw(9)<<std::setprecision(-2)<<Cosmos::VoltageValue(49.8714857e-4)<<"-next"<<std::endl;
	std::cout<<std::setw(9)<<std::setprecision(-2)<<Cosmos::VoltageValue(49.8714857e-5)<<"-next"<<std::endl;
	std::cout<<std::setw(9)<<std::setprecision(-2)<<Cosmos::VoltageValue(49.8714857e-6)<<"-next"<<std::endl;
	std::cout<<std::setw(9)<<std::setprecision(-2)<<Cosmos::VoltageValue(49.8714857e-7)<<"-next"<<std::endl;
	std::cout<<std::setw(9)<<std::setprecision(-2)<<Cosmos::VoltageValue(49.8714857e-8)<<"-next"<<std::endl;
	std::cout<<std::setw(9)<<std::setprecision(-2)<<Cosmos::VoltageValue(49.8714857e-9)<<"-next"<<std::endl;
	std::cout<<std::setw(9)<<std::setprecision(-2)<<Cosmos::VoltageValue(49.8714857e-10)<<"-next"<<std::endl;
	std::cout<<std::setw(9)<<std::setprecision(-2)<<Cosmos::VoltageValue(49.8714857e-11)<<"-next"<<std::endl;
	std::cout<<std::setw(9)<<std::setprecision(-2)<<Cosmos::VoltageValue(49.8714857e-12)<<"-next"<<std::endl;
	std::cout<<std::setw(9)<<std::setprecision(-2)<<Cosmos::VoltageValue(49.8714857e-13)<<"-next"<<std::endl;
	std::cout<<std::setw(9)<<std::setprecision(-2)<<Cosmos::VoltageValue(49.8714857e-14)<<"-next"<<std::endl;
	std::cout<<std::setw(9)<<std::setprecision(-2)<<Cosmos::VoltageValue(49.8714857e-15)<<"-next"<<std::endl;
	std::cout<<std::setw(9)<<std::setprecision(-2)<<Cosmos::VoltageValue(49.8714857e-16)<<"-next"<<std::endl;
	std::cout<<std::setw(9)<<std::setprecision(-2)<<Cosmos::VoltageValue(49.8714857e-17)<<"-next"<<std::endl;
	std::cout<<std::setw(9)<<std::setprecision(-2)<<Cosmos::VoltageValue(49.8714857e-18)<<"-next"<<std::endl;
	std::cout<<std::setw(9)<<std::setprecision(-2)<<Cosmos::VoltageValue(49.8714857e-19)<<"-next"<<std::endl;
	std::cout<<std::setw(9)<<std::setprecision(-2)<<Cosmos::VoltageValue(49.8714857e-20)<<"-next"<<std::endl;

	std::cout<<"group2: width=1 prec=1"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(99.9714857e31)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(99.9714857e30)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(99.9714857e29)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(99.9714857e28)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(99.9714857e6)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(99.9714857e5)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(99.9714857e4)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(99.9714857e3)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(99.9714857e2)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(99.9714857e1)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(99.9714857e0)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(99.9714857e-1)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(99.9714857e-2)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(99.9714857e-3)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(99.9714857e-4)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(99.9714857e-5)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(99.9714857e-6)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(99.9714857e-7)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(99.9714857e-8)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(99.9714857e-9)<<"-next"<<std::endl;

	std::cout<<"group2: width=1 prec=-1"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(-1)<<Cosmos::VoltageValue(99.9714857e31)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(-1)<<Cosmos::VoltageValue(99.9714857e30)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(-1)<<Cosmos::VoltageValue(99.9714857e29)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(-1)<<Cosmos::VoltageValue(99.9714857e28)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(-1)<<Cosmos::VoltageValue(99.9714857e6)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(-1)<<Cosmos::VoltageValue(99.9714857e5)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(-1)<<Cosmos::VoltageValue(99.9714857e4)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(-1)<<Cosmos::VoltageValue(99.9714857e3)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(-1)<<Cosmos::VoltageValue(99.9714857e2)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(-1)<<Cosmos::VoltageValue(99.9714857e1)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(-1)<<Cosmos::VoltageValue(99.9714857e0)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(-1)<<Cosmos::VoltageValue(99.9714857e-1)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(-1)<<Cosmos::VoltageValue(99.9714857e-2)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(-1)<<Cosmos::VoltageValue(99.9714857e-3)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(-1)<<Cosmos::VoltageValue(99.9714857e-4)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(-1)<<Cosmos::VoltageValue(99.9714857e-5)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(-1)<<Cosmos::VoltageValue(99.9714857e-6)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(-1)<<Cosmos::VoltageValue(99.9714857e-7)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(-1)<<Cosmos::VoltageValue(99.9714857e-8)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(-1)<<Cosmos::VoltageValue(99.9714857e-9)<<"-next"<<std::endl;

	std::cout<<"group3: width=1 prec=1"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(50e31)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(50e30)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(50e29)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(50e28)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(50e6)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(50e5)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(50e4)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(50e3)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(50e2)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(50e1)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(50e0)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(50e-1)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(50e-2)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(50e-3)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(50e-4)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(50e-5)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(50e-6)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(50e-7)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(50e-8)<<"-next"<<std::endl;
	std::cout<<std::setw(1)<<std::setprecision(1)<<Cosmos::VoltageValue(50e-9)<<"-next"<<std::endl;

	std::cout<<"group3: width=5 prec=1"<<std::endl;
	std::cout<<std::setw(5)<<std::setprecision(1)<<Cosmos::VoltageValue(50e31)<<"-next"<<std::endl;
	std::cout<<std::setw(5)<<std::setprecision(1)<<Cosmos::VoltageValue(50e30)<<"-next"<<std::endl;
	std::cout<<std::setw(5)<<std::setprecision(1)<<Cosmos::VoltageValue(50e29)<<"-next"<<std::endl;
	std::cout<<std::setw(5)<<std::setprecision(1)<<Cosmos::VoltageValue(50e28)<<"-next"<<std::endl;
	std::cout<<std::setw(5)<<std::setprecision(1)<<Cosmos::VoltageValue(50e6)<<"-next"<<std::endl;
	std::cout<<std::setw(5)<<std::setprecision(1)<<Cosmos::VoltageValue(50e5)<<"-next"<<std::endl;
	std::cout<<std::setw(5)<<std::setprecision(1)<<Cosmos::VoltageValue(50e4)<<"-next"<<std::endl;
	std::cout<<std::setw(5)<<std::setprecision(1)<<Cosmos::VoltageValue(50e3)<<"-next"<<std::endl;
	std::cout<<std::setw(5)<<std::setprecision(1)<<Cosmos::VoltageValue(50e2)<<"-next"<<std::endl;
	std::cout<<std::setw(5)<<std::setprecision(1)<<Cosmos::VoltageValue(50e1)<<"-next"<<std::endl;
	std::cout<<std::setw(5)<<std::setprecision(1)<<Cosmos::VoltageValue(50e0)<<"-next"<<std::endl;
	std::cout<<std::setw(5)<<std::setprecision(1)<<Cosmos::VoltageValue(50e-1)<<"-next"<<std::endl;
	std::cout<<std::setw(5)<<std::setprecision(1)<<Cosmos::VoltageValue(50e-2)<<"-next"<<std::endl;
	std::cout<<std::setw(5)<<std::setprecision(1)<<Cosmos::VoltageValue(50e-3)<<"-next"<<std::endl;
	std::cout<<std::setw(5)<<std::setprecision(1)<<Cosmos::VoltageValue(50e-4)<<"-next"<<std::endl;
	std::cout<<std::setw(5)<<std::setprecision(1)<<Cosmos::VoltageValue(50e-5)<<"-next"<<std::endl;
	std::cout<<std::setw(5)<<std::setprecision(1)<<Cosmos::VoltageValue(50e-6)<<"-next"<<std::endl;
	std::cout<<std::setw(5)<<std::setprecision(1)<<Cosmos::VoltageValue(50e-7)<<"-next"<<std::endl;
	std::cout<<std::setw(5)<<std::setprecision(1)<<Cosmos::VoltageValue(50e-8)<<"-next"<<std::endl;
	std::cout<<std::setw(5)<<std::setprecision(1)<<Cosmos::VoltageValue(50e-9)<<"-next"<<std::endl;

	std::cout<<"group3: width=8 prec=4"<<std::endl;
	std::cout<<std::setw(8)<<std::setprecision(4)<<Cosmos::VoltageValue(50e31)<<"-next"<<std::endl;
	std::cout<<std::setw(8)<<std::setprecision(4)<<Cosmos::VoltageValue(50e30)<<"-next"<<std::endl;
	std::cout<<std::setw(8)<<std::setprecision(4)<<Cosmos::VoltageValue(50e29)<<"-next"<<std::endl;
	std::cout<<std::setw(8)<<std::setprecision(4)<<Cosmos::VoltageValue(50e28)<<"-next"<<std::endl;
	std::cout<<std::setw(8)<<std::setprecision(4)<<Cosmos::VoltageValue(50e6)<<"-next"<<std::endl;
	std::cout<<std::setw(8)<<std::setprecision(4)<<Cosmos::VoltageValue(50e5)<<"-next"<<std::endl;
	std::cout<<std::setw(8)<<std::setprecision(4)<<Cosmos::VoltageValue(50e4)<<"-next"<<std::endl;
	std::cout<<std::setw(8)<<std::setprecision(4)<<Cosmos::VoltageValue(50e3)<<"-next"<<std::endl;
	std::cout<<std::setw(8)<<std::setprecision(4)<<Cosmos::VoltageValue(50e2)<<"-next"<<std::endl;
	std::cout<<std::setw(8)<<std::setprecision(4)<<Cosmos::VoltageValue(50e1)<<"-next"<<std::endl;
	std::cout<<std::setw(8)<<std::setprecision(4)<<Cosmos::VoltageValue(50e0)<<"-next"<<std::endl;
	std::cout<<std::setw(8)<<std::setprecision(4)<<Cosmos::VoltageValue(50e-1)<<"-next"<<std::endl;
	std::cout<<std::setw(8)<<std::setprecision(4)<<Cosmos::VoltageValue(50e-2)<<"-next"<<std::endl;
	std::cout<<std::setw(8)<<std::setprecision(4)<<Cosmos::VoltageValue(50e-3)<<"-next"<<std::endl;
	std::cout<<std::setw(8)<<std::setprecision(4)<<Cosmos::VoltageValue(50e-4)<<"-next"<<std::endl;
	std::cout<<std::setw(8)<<std::setprecision(4)<<Cosmos::VoltageValue(50e-5)<<"-next"<<std::endl;
	std::cout<<std::setw(8)<<std::setprecision(4)<<Cosmos::VoltageValue(50e-6)<<"-next"<<std::endl;
	std::cout<<std::setw(8)<<std::setprecision(4)<<Cosmos::VoltageValue(50e-7)<<"-next"<<std::endl;
	std::cout<<std::setw(8)<<std::setprecision(4)<<Cosmos::VoltageValue(50e-8)<<"-next"<<std::endl;
	std::cout<<std::setw(8)<<std::setprecision(4)<<Cosmos::VoltageValue(50e-9)<<"-next"<<std::endl;

	std::cout<<"group3: width=8 prec=-1"<<std::endl;
	std::cout<<std::setw(8)<<std::setprecision(-1)<<Cosmos::VoltageValue(50e31)<<"-next"<<std::endl;
	std::cout<<std::setw(8)<<std::setprecision(-1)<<Cosmos::VoltageValue(50e30)<<"-next"<<std::endl;
	std::cout<<std::setw(8)<<std::setprecision(-1)<<Cosmos::VoltageValue(50e29)<<"-next"<<std::endl;
	std::cout<<std::setw(8)<<std::setprecision(-1)<<Cosmos::VoltageValue(50e28)<<"-next"<<std::endl;
	std::cout<<std::setw(8)<<std::setprecision(-1)<<Cosmos::VoltageValue(50e6)<<"-next"<<std::endl;
	std::cout<<std::setw(8)<<std::setprecision(-1)<<Cosmos::VoltageValue(50e5)<<"-next"<<std::endl;
	std::cout<<std::setw(8)<<std::setprecision(-1)<<Cosmos::VoltageValue(50e4)<<"-next"<<std::endl;
	std::cout<<std::setw(8)<<std::setprecision(-1)<<Cosmos::VoltageValue(50e3)<<"-next"<<std::endl;
	std::cout<<std::setw(8)<<std::setprecision(-1)<<Cosmos::VoltageValue(50e2)<<"-next"<<std::endl;
	std::cout<<std::setw(8)<<std::setprecision(-1)<<Cosmos::VoltageValue(50e1)<<"-next"<<std::endl;
	std::cout<<std::setw(8)<<std::setprecision(-1)<<Cosmos::VoltageValue(50e0)<<"-next"<<std::endl;
	std::cout<<std::setw(8)<<std::setprecision(-1)<<Cosmos::VoltageValue(50e-1)<<"-next"<<std::endl;
	std::cout<<std::setw(8)<<std::setprecision(-1)<<Cosmos::VoltageValue(50e-2)<<"-next"<<std::endl;
	std::cout<<std::setw(8)<<std::setprecision(-1)<<Cosmos::VoltageValue(50e-3)<<"-next"<<std::endl;
	std::cout<<std::setw(8)<<std::setprecision(-1)<<Cosmos::VoltageValue(50e-4)<<"-next"<<std::endl;
	std::cout<<std::setw(8)<<std::setprecision(-1)<<Cosmos::VoltageValue(50e-5)<<"-next"<<std::endl;
	std::cout<<std::setw(8)<<std::setprecision(-1)<<Cosmos::VoltageValue(50e-6)<<"-next"<<std::endl;
	std::cout<<std::setw(8)<<std::setprecision(-1)<<Cosmos::VoltageValue(50e-7)<<"-next"<<std::endl;
	std::cout<<std::setw(8)<<std::setprecision(-1)<<Cosmos::VoltageValue(50e-8)<<"-next"<<std::endl;
	std::cout<<std::setw(8)<<std::setprecision(-1)<<Cosmos::VoltageValue(50e-9)<<"-next"<<std::endl;
	return !failed;
}

int main (int argc, char ** argv)
{
	TestEngV test;
	test.DoRun();
	return 0;
}

