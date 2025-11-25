//==============================================================================
// Timer_Test.cpp (User function)
//
//	void Timer_Test_user_init(test_function& func)
//	void Timer_Test(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Timer_Test.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Timer_Test_user_init(test_function& func)
{
	Timer_Test_params *ours;
	ours = (Timer_Test_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Timer_Test(test_function& func)
{
	// The two lines below must be the first two in the function.
	Timer_Test_params *ours;
	ours = (Timer_Test_params *)func.params;

	char Timer1_TestName[MAX_PATH];
	int timen = 0;

	strcpy(Timer1_TestName, "My test0");


	StartTimer(0);
	StartTimer(1);
	StartTimer(2);

	UF.Timer.Delay(200e-3);
	PrintTimer(timen, Timer1_TestName);

	strcpy(Timer1_TestName, "My test1");
	//StartTimer(1);
	UF.Timer.Delay(500e-3);
	PrintTimer(1, Timer1_TestName);

	strcpy(Timer1_TestName, "My test2");
	//StartTimer(2);
	UF.Timer.Delay(900e-3);
	PrintTimer(2, Timer1_TestName);

	UF.Timer.Delay(400e-3);
	PrintTimer(2, Timer1_TestName);

	UF.Timer.Delay(200e-3);


}
