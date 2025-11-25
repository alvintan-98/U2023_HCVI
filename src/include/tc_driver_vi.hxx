#ifndef TC_DRIVER_VI_HXX
#define TC_DRIVER_VI_HXX

#include <tc_driver_comm.hxx>
/* 
 * this class provides a VI driver wrapper on top of tc_driver_comm
 *
 * The API of the TC VI driver is mimic'd by the global methods defined
 * at the bottom of this file. The actual TC VI driver calls are the same
 * except that "tc_driver" is replaced with "ev"
 * 
 *   The implementation is located in /vobs/src/rtus/tc_drivers
 *
 *   1/2005 Brune
 */

#include <ev_TM_vi.hxx>   // API for real driver


//int ev_vi_action_execute(/*evTestCh*/ int *chanList, unsigned short chanNum, ev_VIAction action, 
//                                ev_VISettings *vis, float *measurement, boolean wait = TRUE);

class tc_driver_VI : public tc_driver_comm 
{

	public:

		tc_driver_VI();

		// TPA side call
		// these map to the actual calls (change tc_driver to ev )
		int tc_driver_VI_action_execute( evTestCh *channels, 
						unsigned short num_channels, 
						ev_VIAction action, 
                				ev_VISettings *vis, 
						float *measurement, 
						boolean wait );



		// TC side server
		void tc_driver_VI_action_server();

		// tc side data check
		boolean tc_driver_VI_dataWaiting() { return dataWaiting(TPA_2_TC); }


		// debug dump
		void tc_driver_VI_Dump(int num, int* channels);

	private:

		// not implemented
		tc_driver_VI( const tc_driver_VI& z);
};

// since the driver world of envision is basically "C" code, these are defined global
// to mimic

boolean tc_driver_vi_dataWaiting();
void tc_driver_vi_Server();

#endif
