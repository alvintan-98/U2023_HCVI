
/* 
 * This class provides a test driver wrapper on top of tc_driver_comm
 *
 * 12/2004 Brune
 *
 */


#include <stdio.h>
#include <test_driver.hxx>


#if !defined(PHASE_TPA) && !defined(PHASE_TPA_SIM)

void
test_driver::test_driver_server()
{
	commReady(TPA_2_TC);  // read to read from TPA
	int num_channels = 0;
	unsigned16 *channels = NULL;

	// first we get the channels array
	readData(TPA_2_TC, num_channels, channels );

	
	ev_TestSettings *settings = NULL;
	int num_settings;
	// next we get the settings array
	readData(TPA_2_TC, num_settings, settings ); 


	ev_TestAction action;
	int num;
	// now we get the action to preform
	readData(TPA_2_TC, num, (char *)&action);
	

	// now call the actual driver and return results

	ev_test_action_dump( channels, num_channels, action, settings );
}

#else

void
test_driver::ev_test_action_execute(
			unsigned16 *channels, 
			int num_channels, 
			ev_TestAction action, 
			ev_TestSettings *settings, 
			float * /*measuriments*/, 
			boolean wait4results
			)
{
	int ret;
	commReady(TPA_2_TC);
	// stuff the channels over
	ret = writeData(TPA_2_TC, num_channels, sizeof(unsigned16), channels);

	// stuff the settings over
	ret = writeData(TPA_2_TC, num_channels, sizeof(ev_TestSettings), settings);

	// finally send the command
	ret = writeData(TPA_2_TC, 1, sizeof(ev_TestAction), (char *)&action);

	if( wait4results )
	{
	}
}

#endif

void
test_driver::ev_test_action_dump ( 
		unsigned16 *channels, 
		int num_channels, 
		ev_TestAction action, 
		ev_TestSettings* /*settings  */
		)
{
	fprintf(stderr,"ev_test_action_dump: action: %d, num_channels: %d \n",action,num_channels);
	for (int i = 0; i < num_channels; i++ )
	{
		fprintf(stderr,"channel %d: %d \n",i,channels[i]);
	}
}
