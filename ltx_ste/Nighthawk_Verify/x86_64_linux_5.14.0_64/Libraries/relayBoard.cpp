#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h> //for communication via USB with Relay control board
#include <string.h>
#include <errno.h>
#include "relayBoard.h"

////////////////////////////////////////////
// Numato Relay control board class methods
///////////////////////////////////////////

// Constructor
USB_RELAY_BOARD::USB_RELAY_BOARD()
{
  
	//Initialize communication channel with relay board
	//Open port for communication and set port parameters
#if 0
	memset(&usbTerminalSettings, 0, sizeof(usbTerminalSettings));
	usbTerminalSettings.c_iflag = (INLCR | IGNCR);	//map NL to CR-NL and ignore CR on input
	usbTerminalSettings.c_oflag = ONLCR;	//map NL to CR-NL on output
	usbTerminalSettings.c_cflag = (CLOCAL | CREAD);	//ignore modem controls, enable reading
	usbTerminalSettings.c_lflag = ICANON;	//Enable canonical mode
//	usbTerminalSettings.c_cc[VMIN] = 0; //read doesn't block
//	usbTerminalSettings.c_cc[VTIME] =5; //0.5 second timeout
#else
	memset(&usbTerminalSettings, 0, sizeof(usbTerminalSettings));
	usbTerminalSettings.c_iflag = 0x406;	
	usbTerminalSettings.c_oflag = 0x0;	
	usbTerminalSettings.c_cflag = 0x8bd;	
	usbTerminalSettings.c_lflag = 0x8a30;	
	usbTerminalSettings.c_cc[VMIN] = 0x64; 
	usbTerminalSettings.c_cc[VTIME] =0x2; 
	usbTerminalSettings.c_cc[VEOF] =0x4; 
	usbTerminalSettings.c_cc[VEOL] =0x0; 
	usbTerminalSettings.c_cc[VEOL2] =0x0; 

#endif
//	usbTerminal_fd = open("/dev/ttyACM0", O_RDWR | O_NONBLOCK | O_NOCTTY | O_NDELAY | O_RSYNC | O_SYNC);
	usbTerminal_fd = open("/dev/ttyACM0", O_RDWR | O_NONBLOCK | O_NOCTTY | O_NDELAY | O_RSYNC | O_SYNC);
  if(-1 == usbTerminal_fd)
  {
    printf("Error opening /dev/ttyACM0 for communication with USB Relay Board\n");
  }
  else
  {
#if 0
	  struct termios oldTerminalSettings;
	  tcgetattr(usbTerminal_fd, &oldTerminalSettings);
	  printf("Previous term c_iflag: 0x%x\n", oldTerminalSettings.c_iflag);
	  printf("Previous term c_oflag: 0x%x\n", oldTerminalSettings.c_oflag);
	  printf("Previous term c_cflag: 0x%x\n", oldTerminalSettings.c_cflag);
	  printf("Previous term c_lflag: 0x%x\n", oldTerminalSettings.c_lflag);
	  printf("Previous term c_cc[VMIN]: 0x%x\n", oldTerminalSettings.c_cc[VMIN]);
	  printf("Previous term c_cc[VTIME]: 0x%x\n", oldTerminalSettings.c_cc[VTIME]);
	  printf("Previous term c_cc[VEOF]: 0x%x\n", oldTerminalSettings.c_cc[VEOF]);
	  printf("Previous term c_cc[VEOL]: 0x%x\n", oldTerminalSettings.c_cc[VEOL]);
	  printf("Previous term c_cc[VEOL2]: 0x%x\n", oldTerminalSettings.c_cc[VEOL2]);
#endif
	  tcsetattr(usbTerminal_fd, TCSANOW, &usbTerminalSettings);
  }
}

// Destructor
USB_RELAY_BOARD::~USB_RELAY_BOARD()
{
	RelayReset();	//Put all relays in de-energized state

	//Close communication channel with relay board
	close(usbTerminal_fd);
}

int USB_RELAY_BOARD::SendCommand(const char *command, const char *response, int command_bytes)
{
	int res = 0;
	res = write(usbTerminal_fd, command, command_bytes);	//send command to read firmware version
	if(0 == res || -1 == res)
	{
		printf("SendRelayCommand write returned %d, errno %d\n", res, errno);
		close(usbTerminal_fd);
		return 0;
	}

	res = tcdrain(usbTerminal_fd);
	if(-1 == res)
	{
		printf("tcdrain returned %d, errno %d\n", res, errno);
		close(usbTerminal_fd);
		return 0;
	}

	int wait_count=0;
	int byte_count=0;
	bool done = false;
	while (!done)
	{
		usleep(1000);
		char c=0;
		res = read(usbTerminal_fd, &c, 1); 
		//printf("read returned result %d\n", res);
		if (res > 0)
		{
			if (0x0D!=c) // "CR"
			{
			//	printf("%c", c);
				char * cPtr = (char*)(response + byte_count++);
				*cPtr  = c;
			}

			if (0x3E == c)	// ">" prompt character
			{
				done = true;
			}
		}

		if(0 == res)
		{
			done = true;
		}

		if (-1 == res)
		{
			if(11 == errno && wait_count++<10)
			{
				//printf("... ");
				done = true;
			}
			else
			{
				printf("Error reading input. Errno %d\n",errno);
				close(usbTerminal_fd);
				return 0;
			}
		}
	}
	return byte_count;
}

// USB_RELAY_BOARD::RelayVersion()
// Reads firmware version of relay control board
unsigned USB_RELAY_BOARD::RelayVersion()
{
	unsigned version=0;

	char response[255];
	memset(&response, 0, sizeof(response));
	int bytes = SendCommand("ver\r", response, 4);
	version = atoi(&response[4]);
	//printf("Read USB Relay Board firmware version. %d Bytes read as %s returning %d\n", bytes, response, version);

	return version;
}

// USB_RELAY_BOARD::RelayGetId()
// Reads ID of the relay control board
unsigned USB_RELAY_BOARD::RelayGetId()
{
	char response[255];
	memset(&response, 0, sizeof(response));
	int bytes = SendCommand("id get\r", response, 7);
	unsigned id = atoi(&response[7]);

	//printf("USB RelayGetId. %d Bytes read as %s returning %d\n", bytes, response, id);

	return id;
}


// USB_RELAY_BOARD::RelayOn(unsigned relay)
// Energizes relay number 0-15
bool USB_RELAY_BOARD::RelayOn(unsigned relay)
{
	bool status = false;
	char command[20];
	sprintf(command,"relay on %d\r", relay);
	char response[255];
	memset(&response, 0, sizeof(response));

	int bytes = SendCommand(command, response, 11);
	//printf("\nRelayON: received %d bytes: %s\n", bytes, response);

	status = USB_RELAY_BOARD::RelayRead(relay, true);
	//printf("USB RelayOn: Set Relay %d ON %s\n", relay, status?"success":"failure");

	return status;
}

// USB_RELAY_BOARD::RelayOff(unsigned relay)
// De-Energizes relay number 0-15
bool USB_RELAY_BOARD::RelayOff(unsigned relay)
{
	bool status = false;
	char command[20];
	sprintf(command,"relay off %d\r", relay);
	char response[255];
	memset(&response, 0, sizeof(response));

	int bytes = SendCommand(command, response, 12);
	//printf("\nRelayOFF: received %d bytes:  %s\n", bytes, response);

	status = !(USB_RELAY_BOARD::RelayRead(relay, true));

	//printf("USB RelayOff: Set Relay %d OFF %s\n", relay, status?"success":"failure");

	return status;
}

// USB_RELAY_BOARD::RelayRead(unsigned relay)
// Reads relay state relay number 0-15.
// quiet mode to suppress printf
// Returns true if relay is on (closed), false if relay is off (open)
bool USB_RELAY_BOARD::RelayRead(unsigned relay, bool quiet)
{
	bool state = false;
	char command[25];
	sprintf(command,"relay read %d\r", relay);
	char response[255];
	memset(&response, 0, sizeof(response));

	int bytes = SendCommand(command, response, 13);
	//printf("\nReadRelay: received %d bytes:  %s\n", bytes, response);

	if( 0 == strncmp(&response[13], "on",2))
		state = true;

	if (!quiet)
	{
		printf("USB RelayRead %s returning %s\n",response, state?"true":"false");
	}

	return state;
}

// USB_RELAY_BOARD::RelayReadAll()
// Reads relay states for all relays 0-15
unsigned char USB_RELAY_BOARD::RelayReadAll()
{
	unsigned char state =0;
	char command[25];
	sprintf(command,"relay readall\r");
	char response[255];
	memset(&response, 0, sizeof(response));

	int bytes = SendCommand(command, response, 14);

	char bitMask[3] = {0,0,0};
	bitMask[0] = response[14];
	bitMask[1] = response[15];
	bitMask[2] = 0;

	state = (unsigned char) strtol(bitMask, NULL, 16);

	//printf("USB RelayReadAll readback %d bytes: %s. Found bit mask %s: returning 0x%.2x\n", bytes, response, bitMask, state);

	return state;
}

// USB_RELAY_BOARD::RelayWriteAll(unsigned char setting)
// Sets relay state for all relays 0-7
void USB_RELAY_BOARD::RelayWriteAll(unsigned char setting)
{
	char command[25];
	sprintf(command,"relay writeall %.2x\r", setting);
	char response[255];
	memset(&response, 0, sizeof(response));

	int bytes = SendCommand(command, response, 18);
	//printf("RelayWriteAll: readback %d bytes: %s\n", bytes, response);
}

// USB_RELAY_BOARD::RelayReset()
// Resets relays to default state (all off)
void USB_RELAY_BOARD::RelayReset()
{
	char command[25];
	sprintf(command,"reset\r");
	char response[255];
	memset(&response, 0, sizeof(response));

	int bytes = SendCommand(command, response, 6);
}

// USB_RELAY_BOARD::ConnectionMake(RF_DMM_SELECTOR selector)
// Energizes selected connection, de-energizes all others (break before make)
bool USB_RELAY_BOARD::ConnectionMake(RF_DMM_SELECTOR selector)
{
	bool status = false;
	RelayReset(); // Break before Make

	usleep(500000); //500mS
	if (NO_CONNECT != selector)
	{
		status = RelayOn(selector-AWG1_DMM);
	}
	else
	{
		status = (0 == RelayReadAll());
	}
	return status;
}
