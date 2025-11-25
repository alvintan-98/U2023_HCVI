#ifndef _RELAY_BOARD_H_
#define _RELAY_BOARD_H_

#include <termios.h> //for communication via USB with Relay control board

enum RF_DMM_SELECTOR {NO_CONNECT = 0, AWG1_DMM, AWG2_DMM, DIG1_DMM, DIG2_DMM, DIG3_DMM, DIG4_DMM};

class USB_RELAY_BOARD
{
	public:
		USB_RELAY_BOARD();
		~USB_RELAY_BOARD();

		unsigned		RelayVersion();	//Reads firmware version of relay control board

		unsigned		RelayGetId();	//Reads ID of the relay control board

		bool 			RelayOn(unsigned relay);	//Energizes relay number 0-15
		bool 			RelayOff(unsigned relay);	//De-Energizes relay number 0-15
		bool 			RelayRead(unsigned relay, bool quiet = false);  //Reads state of relay number 0-15. Returns true if relay is on (closed), false if relay is off (open)
		unsigned char 	RelayReadAll();				//Reads relay states for all relays 0-15
		void 			RelayWriteAll(unsigned char setting); //Sets relay state for all relays 0-15

		void 			RelayReset(); //Resets relays to default state (all off)

		bool 			ConnectionMake(RF_DMM_SELECTOR selector); //Energizes selected connection, de-energizes all others (break before make)

	private:
		int SendCommand(const char *command, const char *response, int command_bytes);

		struct termios usbTerminalSettings;
		int usbTerminal_fd;

};

#endif
 
