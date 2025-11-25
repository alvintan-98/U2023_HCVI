#ifndef TEST_DRIVER_HXX
#define TEST_DRIVER_HXX

#include <tc_driver_comm.hxx>

struct ev_TestSettings
{
	int a;
	int b;
	float z;
	float y;
};
enum ev_TestAction {
	TEST_JUMP,
	TEST_RUN,
	TEST_STOP,
	TEST_DIVE
};

/* 
 * this class provides a test driver wrapper on top of tc_driver_comm
 *
 *   12/2004 Brune
 */

class test_driver : public tc_driver_comm 
{

	public:



		test_driver();

		// TPA side call
		void ev_test_action_execute(
			unsigned16 *channels, 
			int num_channels, 
			ev_TestAction action, 
			ev_TestSettings *settings, 
			float *measuriments, 
			boolean wait4results
			);

		// TC side server
		void test_driver_server();

		boolean test_driver_dataWaiting();


		// debug dump
		void ev_test_action_dump(
			unsigned16 *channels, 
			int num_channels, 
			ev_TestAction action, 
			ev_TestSettings *settings
			);

};





#endif
