#include<Unison.h>
using namespace UTL;
double correct = 10ms;
double test1 = 1E1;
#include <chrono>

auto  chronoTest = 10ms;
void myfunc(int value) 
{
    myfunc(10ms);
}
double unisonTest = 10ms;

using namespace std;

auto  chronoTestBad = 10ms;
void myfuncBad(double value = 10ms)
{
    myfuncBad(10ms);
}
double unisonTestBad = 10ms;

double amp = 10aA + 10A;

//SPR191358
class BaseController
{
public:
    BaseController ();

protected:
    double Delay;
    double Delay1;
    double Delay2;
    double Delay3;
    double Delay4;
    int test;
};

constexpr int x = 5ms;

BaseController::BaseController ()
//: Delay((0ms/5ms,4ms+2ms,15ms%2ms)), Delay((0aA/5aA,4aA+2aA,15aA%2aA)), Delay2( 20ms), Delay3(30ms ), Delay4 ( 140ms ), test(1aA)
: Delay(0ms), Delay1(0aA), Delay2( 20ms), Delay3(30ms ), Delay4 ( 140ms ), test(1aA)
{
    double d1 = 10ms;
    double d2 = 100ms;
    double d3 = 100aA;
    auto   d5 = double(0ms);
}
/*
 * 
 */


#include <Unison.h>

void MyFuncUnison(FloatS value = 10ms)
{

    auto myVar = FloatS(0ms);
}

class BaseControllerUnison
{
public:
    BaseControllerUnison ();

protected:
    FloatS                  Delay;
    FloatS                  Delay2ns;
    FloatS                  Delay3ns;
};

BaseControllerUnison::BaseControllerUnison (): Delay(0ms), Delay2ns
(10ms), Delay3ns {0ms}
{
}

