#ifndef TC_DRIVER_GTOM_HXX
#define TC_DRIVER_GTOM_HXX

#include <tc_driver_comm.hxx>
/* 
 * this class provides a GTOM driver wrapper on top of tc_driver_comm
 *
 * The API of the TC GTOM driver is mimic'd by the global methods defined
 * at the bottom of this file. The actual TC GTOM driver calls are the same
 * except that "tc_driver" is replaced with "ev"
 * 
 *   The implementation is located in /vobs/src/rtus/tc_drivers
 *
 *   1/2005 Brune
 */

class tc_driver_GTOM : public tc_driver_comm 
{

	public:

		enum Action
		{
			RESET,
			CONNECT_PPMU,
			CONNECT_CPMU,
			DISCONNECT_PPMU,
			DISCONNECT_CPMU
		};



		tc_driver_GTOM();

		// TPA side call
		// these map to the actual calls (change tc_driver to ev )
		int tc_driver_GTOM_action_execute( Action action, int num_channels, int* channels);

		// tc side data check
		boolean tc_driver_GTOM_dataWaiting() { return dataWaiting(TPA_2_TC); }

	private:

		// not implemented
		tc_driver_GTOM( const tc_driver_GTOM& z);
};

// since the driver world of envision is basically "C" code, these are defined global
// to mimic

#if !defined(TPA)


#else
void tc_driver_GTOM_EOT_Reset      ();
int  tc_driver_GTOM_ConnectPPMU    (int *channels, int num_channels);
int  tc_driver_GTOM_ConnectCPMU    (int *channels, int num_channels);
int  tc_driver_GTOM_DisconnectPPMU (int *channels, int num_channels);
int  tc_driver_GTOM_DisconnectCPMU (int *channels, int num_channels);
#endif



#endif
