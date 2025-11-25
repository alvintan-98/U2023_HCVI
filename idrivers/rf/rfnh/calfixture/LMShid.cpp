
#include <libusb-1.0/libusb.h>
#include <asm/types.h>
#include <sys/ioctl.h>
#include <linux/hiddev.h>
#include <stdio.h>
#include <math.h>
#include <string.h>
#include <pthread.h>
#include <time.h>
#include "LMShid.h"
#include <stdbool.h>
#include <unistd.h>
#include <iostream>
#include "cosmlib/time/MicroSecDelay.h"

#define DEBUG_OUT 0  /* set this to 1 in order to see debugging output, 2 for a ton of output, or 3 for many tons */
#define FALSE 0
#define TRUE !FALSE

#define PACKET_CTRL_LEN 8
#define PACKET_INT_LEN 8
#define INTERFACE 0
#define ENDPOINT_INT_IN 0x82
#define TIMEOUT 500
#define LIBVER "0.90"

void *brick_handler_function (void *ptr);


namespace vaunix
{

/* ----------------------------------------------------------------- */
/* globals we'll be using at runtime */
char errmsg[32]; // For the status->string converter

bool bVerbose = FALSE; // True to generate debug oriented printf output

bool TestMode = TRUE; // if TestMode is true we fake it -- no HW access
// TestMode defaults to FALSE for production builds

LMSPARAMS lms [MAXDEVICES]; // an array of structures each of which holds the info for a given 
// device. The DeviceID is the index into the array. Devices may come and go
// so there is no guarantee that the active elements are contiguous

time_t starttime, currtime;

char sVNX1[32] = "LMS-103";
char sVNX2[32] = "LMS-123";
char sVNX3[32] = "LMS-203";
char sVNX4[32] = "LMS-802";

unsigned short dev1VID = 0x041f; // device VID for Vaunix LMS-103
unsigned short dev1PID = 0x1220; // device PID for Vaunix LMS-103
unsigned short dev2VID = 0x041f; // device VID for Vaunix LMS-123
unsigned short dev2PID = 0x1222; // device PID for Vaunix LMS-123
unsigned short dev3VID = 0x041f; // device VID for Vaunix LMS-203
unsigned short dev3PID = 0x1223; // device PID for Vaunix LMS-203
unsigned short dev4VID = 0x041f; // device VID for Vaunix LMS-802
unsigned short dev4PID = 0x1221; // device PID for Vaunix LMS-802

/* stuff for the threads */
pthread_t threads[MAXDEVICES];
libusb_device_handle *thread_devhandles[MAXDEVICES];
#define THREAD_IDLE 0
#define THREAD_START 1
#define THREAD_EXIT 3
#define THREAD_DEAD 4
#define THREAD_ERROR -1




// --------------------- other device specific equates ------------------------
#define HW_MAXP 40; // MaxPower is the output of the device in db -- +10 in this case
                    // NB -- the value used in the SetPower function is relative attenuation
                    // not absolute power!!
#define tmpMinFrequency 500000000
#define tmpMaxFrequency 1000000000
#define tmpMinPowerLevel -160
#define tmpMaxPowerLevel 40

}// namespace
using namespace vaunix;

// --------------- Device IO support functions ----------------------------




bool CheckDeviceOpen(DEVID deviceID)
{
  if (TestMode) return TRUE;// in test mode all devices are always available
  //  if ((lms[deviceID].DevStatus & DEV_OPENED) && (deviceID != 0) && (threads[deviceID] != NULL))
  if ((lms[deviceID].DevStatus & DEV_OPENED) && (deviceID != 0))
    return TRUE;
  else
    return FALSE;
}




// ------------------------------------------------------------------------
bool DevNotLocked(DEVID deviceID)
{
  if (TestMode) return TRUE;// this shouldn't happen, but just in case...
  if (!(lms[deviceID].DevStatus & DEV_LOCKED))
    return TRUE;// we return TRUE if the device is not locked!
  else
    return FALSE;
}




// ------------------------------------------------------------------------
void LockDev(DEVID deviceID, bool lock)
{
  if (TestMode) return;// this shouldn't happen, but just in case...
  if (lock) {
    lms[deviceID].DevStatus = lms[deviceID].DevStatus | DEV_LOCKED;
    return;
  } else {
    lms[deviceID].DevStatus = lms[deviceID].DevStatus & ~DEV_LOCKED;
    return;
  }
}




/* A function to display the status as string */
char* fnLMS_perror(LVSTATUS status)
{
  strcpy(errmsg, "STATUS_OK");
  if (BAD_PARAMETER == status) strcpy(errmsg, "BAD_PARAMETER");
  if (BAD_HID_IO == status) strcpy(errmsg, "BAD_HID_IO");
  if (DEVICE_NOT_READY == status) strcpy(errmsg, "DEVICE_NOT_READY");
  
  // Status returns for DevStatus
  if (INVALID_DEVID == status) strcpy(errmsg, "INVALID_DEVID");
  if (DEV_CONNECTED == status) strcpy(errmsg, "DEV_CONNECTED");
  if (DEV_OPENED == status) strcpy(errmsg, "DEV_OPENED");
  if (SWP_ACTIVE == status) strcpy(errmsg,  "SWP_ACTIVE");
  if (SWP_UP == status) strcpy(errmsg, "SWP_UP");
  if (SWP_REPEAT == status) strcpy(errmsg, "SWP_REPEAT");
  if (SWP_BIDIRECTIONAL == status) strcpy(errmsg, "SWP_BIDIRECTIONAL");
  
  return errmsg;

}




#if	( DEBUG_OUT > 0 )
char LibVersion[] = LIBVER;
char* fnLMS_LibVersion(void)
{
  return LibVersion;
}
#endif


  
/* functions based on hid_io.cpp */
bool VNXOpenDevice(DEVID deviceID)
{

  if (!(lms[deviceID].DevStatus & DEV_CONNECTED))    // we can't open a device that isn't there!
    return DEVICE_NOT_READY;
  
  if (DEBUG_OUT > 1) printf("Starting thread %d\n", deviceID);
  lms[deviceID].thread_command = THREAD_START; /* open device and start processing */
  int usbStat = libusb_init(NULL);
  if (usbStat != LIBUSB_SUCCESS) {
      std::cout << "libusb_init failed, error code = " << libusb_error_name(usbStat) << std::endl;
      return false;
  }
  pthread_create(&threads[deviceID], NULL, brick_handler_function, reinterpret_cast<void*>(deviceID));
  lms[deviceID].DevStatus = lms[deviceID].DevStatus | DEV_OPENED;
  
  return STATUS_OK;
}




void report_data_decode(unsigned char rcvdata[], int tid)
{
  int i;
  unsigned int dataval;
  char temp[32];

  if ((DEBUG_OUT > 1) && (rcvdata[0] != 0x4e)) {
    printf("Decoding ");
    for (i=0; i<8; i++)
      printf("%02x ", rcvdata[i]);
    printf("\n");
  }

  /* the first byte tells us the type, the second is the data length
     tid is the thread ID it came from so we can stash the value into lms[] */
  /* first decode the bytes */
  dataval = 0;
  if (0 < rcvdata[1]) {
    for (i=0; i<rcvdata[1]; i++)
      dataval = (dataval<<8) + rcvdata[1+rcvdata[1]-i];
  }
  if (DEBUG_OUT > 1) printf("Data payload decodes to %d (%08x)\n", dataval, dataval);	// 32_to_64_porting
  /* now we'll assign it to lms[] */

  // handle the status report
  switch(rcvdata[0]) {
  case VNX_DSS_STATUS:
    if (DevNotLocked(tid)) {
      lms[tid].Frequency = rcvdata[2] + (rcvdata[3]<<8) + (rcvdata[4]<<16) + (rcvdata[5]<<24); // update the frequency
      if (DEBUG_OUT > 0) printf("Status decode device = %d, Frequency = %d", tid, lms[tid].Frequency);
      if (DEBUG_OUT > 1) { printf("."); fflush(0); }

      if (rcvdata[6] & (SWP_ONCE | SWP_CONTINUOUS))        // are we sweeping?
    lms[tid].DevStatus = lms[tid].DevStatus | SWP_ACTIVE;
      else
    lms[tid].DevStatus = lms[tid].DevStatus & ~SWP_ACTIVE;

      // -- fill in the SWP_UP status bit
      if (rcvdata[6] & (SWP_DIRECTION))        // are we downwards?
    lms[tid].DevStatus = lms[tid].DevStatus & ~SWP_UP;
      else
    lms[tid].DevStatus = lms[tid].DevStatus | SWP_UP;

      // -- fill in the continuous sweep bit
      if (rcvdata[6] & (SWP_CONTINUOUS))        // are we in continuous sweep mode
    lms[tid].DevStatus = lms[tid].DevStatus | SWP_REPEAT;
      else
    lms[tid].DevStatus = lms[tid].DevStatus & ~SWP_REPEAT;
        
      // -- fill in the sweep type bit
      if (rcvdata[6] & (SWP_BIDIR))        // are we in bi-directional sweep mode
    lms[tid].DevStatus = lms[tid].DevStatus | SWP_BIDIRECTIONAL;
      else
    lms[tid].DevStatus = lms[tid].DevStatus & ~SWP_BIDIRECTIONAL;
    } /* if devnotlocked() */

    if (DEBUG_OUT > 0) printf("DevStatus at the end of ParseHidPacket: %d \n", (lms[tid].DevStatus & DEV_RDTHREAD));
    break;

  case VNX_DSS_FREQUENCY:
    if (DEBUG_OUT > 0) printf(" Frequency = %u\n", dataval);	// 32_to_64_porting
    if (DevNotLocked(tid))
      lms[tid].Frequency = dataval;
    break;

  case VNX_DSS_SWPTIME:
    if (DEBUG_OUT > 0) printf(" Sweep Time = %u\n", dataval);	// 32_to_64_porting
    if (DevNotLocked(tid))
      lms[tid].SweepTime = dataval;
    break;

  case VNX_DSS_FSTART:
    if (DEBUG_OUT > 0) printf(" Sweep Start Frequency = %u\n", dataval);	// 32_to_64_porting
    if (DevNotLocked(tid))
      lms[tid].StartFrequency = dataval;
    break;

  case VNX_DSS_FSTOP:
    if (DEBUG_OUT > 0) printf(" Sweep End Frequency = %u\n", dataval);		// 32_to_64_porting
    if (DevNotLocked(tid))
      lms[tid].EndFrequency = dataval;
    break;

  case VNX_SWEEP:
    if (DEBUG_OUT > 0) printf(" Sweep Mode = %d\n", rcvdata[2]);
    if (DevNotLocked(tid))
      lms[tid].Frequency = dataval;        //!!! RD not done yet !!!
    break;

  case VNX_ONTIME:
    if (DEBUG_OUT > 0) printf(" Pulse On Time = %u\n", dataval);	// 32_to_64_porting
    if (DevNotLocked(tid))
      lms[tid].PulseOnTime = dataval;
    break;

  case VNX_OFFTIME:
    if (DEBUG_OUT > 0) printf(" Pulse Off Time = %u\n", dataval);	// 32_to_64_porting
    if (DevNotLocked(tid))
      lms[tid].PulseOffTime = dataval;
    break;

  case VNX_PULSE_MODE:
    if (DEBUG_OUT > 0) printf(" Pulse Mode = %x\n", rcvdata[2]);
    dataval = rcvdata[2] & 0x03;                // make sure we only get two bits of mode
    if (DevNotLocked(tid)) {
      lms[tid].Modebits = lms[tid].Modebits & ~PWM_MASK;    // clear the PWM bitfield
      dataval <<= 8;                                        // align the PWM bits with their bitfield
      lms[tid].Modebits = lms[tid].Modebits | dataval;    // or in the PWM mode bits
    }
    break;

  case VNX_RFMUTE:
    if (rcvdata[2]) strcpy(temp, "RF ON");
    else strcpy(temp, "RF OFF");
    if (DEBUG_OUT > 0) printf("%s \n", temp);

    if (DevNotLocked(tid)) {
      if (rcvdata[2]) {
    lms[tid].Modebits = lms[tid].Modebits | MODE_RFON;
      } else {
    lms[tid].Modebits = lms[tid].Modebits & ~MODE_RFON;
      }
    }
    break;

  case VNX_INTOSC:
    if (rcvdata[2]) strcpy(temp, "Using Internal Osc");
    else strcpy(temp, "Using External Osc");
    if (DEBUG_OUT > 0) printf("%s \n", temp);

    if (DevNotLocked(tid)) {
      if (rcvdata[2]) {
    lms[tid].Modebits = lms[tid].Modebits | MODE_INTREF;
      } else {
    lms[tid].Modebits = lms[tid].Modebits & ~MODE_INTREF;
      }
    }
    break;

  case VNX_PWR:
    if (DEBUG_OUT > 0) printf(" Power Setting = %d units)\n", rcvdata[2]);
    if (DevNotLocked(tid))
      lms[tid].Power = rcvdata[2];
    break;

  case VNX_MAX_PWR:
    if (DEBUG_OUT > 0) printf(" Max Power Setting = %d units)\n", rcvdata[2]);
    if (DevNotLocked(tid))
      lms[tid].MaxPower = rcvdata[2];
    break;

  case VNX_MINFREQUENCY:
    if (DEBUG_OUT > 0) printf(" Minimum Frequency = %u\n", dataval);	// 32_to_64_porting
    if (DevNotLocked(tid))
      lms[tid].MinFrequency = dataval * 10000;    // our device returns MinFrequency in 100 KHz units
    break;

  case VNX_MAXFREQUENCY:
    if (DEBUG_OUT > 0) printf(" Maximum Frequency = %u\n", dataval);	// 32_to_64_porting
    if (DevNotLocked(tid))
      lms[tid].MaxFrequency = dataval * 10000;    // same as MinFrequency
    break;

  case VNX_SETSERNUM:
    if (DEBUG_OUT > 0) printf(" Serial Number = %u\n", dataval);	// 32_to_64_porting
    if (DevNotLocked(tid))
      lms[tid].SerialNumber = dataval;        // NB -- we never use this path!
    break;
  } /* switch */

  return;
}




// ************* The read thread handler for the brick ***********************
void *brick_handler_function (void *threadID)
{
  int i;
  intptr_t tid;     // 32_to_64_porting
  tid = reinterpret_cast<intptr_t>(threadID);
  int usb_status = LIBUSB_SUCCESS;
  int retries;
 
  if (DEBUG_OUT > 0) printf("brick_handler_function: Starting thread for device %tx\n", tid);
  while ((lms[tid].thread_command >=0) &&
     (lms[tid].thread_command != THREAD_EXIT)) {
    switch(lms[tid].thread_command) {
    case THREAD_IDLE: /* idle */
      /* this is where we wait for incoming USB data */
      usb_status = LIBUSB_ERROR_TIMEOUT;
      retries = 50;
      int transferred;
      while ((usb_status == LIBUSB_ERROR_TIMEOUT) && (retries--) && (THREAD_IDLE == lms[tid].thread_command)) {

      usb_status = libusb_bulk_transfer(thread_devhandles[tid],  // handle
					ENDPOINT_INT_IN, // endpoint
					(unsigned char *)lms[tid].rcvbuff, // buffer
					PACKET_INT_LEN, // max length
					&transferred,
					TIMEOUT);
/*  // Removed SPR 135817 Adding this comment to document change
     usb_status = usb_interrupt_read(thread_devhandles[tid],  // handle
                    ENDPOINT_INT_IN, // endpoint
                    lms[tid].rcvbuff, // buffer
                    PACKET_INT_LEN, // max length
                    TIMEOUT);   
*/    
    if (usb_status == LIBUSB_ERROR_TIMEOUT) LTXC::Cosmos::MicroSecDelay::wait(1000); /* wait 20 ms before trying again */
      }
      //      printf("Thread %d reports %d...\n", tid, usb_status);
      if (usb_status >= 0) {
    if (DEBUG_OUT > 1) {
      printf("brick_handler_function: Thread %td reports %d...", tid, usb_status);
      for (i=0; i<usb_status; i++)
        printf("%02x ", lms[tid].rcvbuff[i]);
      printf("\n");
    }
    /* decode the HID data */
    report_data_decode((unsigned char*)(lms[tid].rcvbuff), tid);
    if (DEBUG_OUT > 1) printf("brick_handler_function: Decoded device %td data %02x, decodewatch=%02x\n", tid, lms[tid].rcvbuff[0], lms[tid].decodewatch);
    if (lms[tid].decodewatch == lms[tid].rcvbuff[0]) {
      if (DEBUG_OUT > 0) printf("brick_handler_function: Clearing decodewatch %02x for thread %td\n", lms[tid].decodewatch, tid);
      lms[tid].decodewatch = 0;
    }
      } else
    if (DEBUG_OUT > 0) perror("THREAD_IDLE");
      break;
    case THREAD_START: /* starting up */
      /* we'll open the device. First we have to locate it */
      if (DEBUG_OUT > 0) printf("brick_handler_function: Thread %td is looking for the device\n", tid);

      lms[tid].thread_command = THREAD_ERROR; /* assume it will fail */
      libusb_device **usbList;
      int numUsb = libusb_get_device_list(NULL, &usbList);
      if (numUsb < LIBUSB_SUCCESS) {
	  std::cout << "brick_handler_function: libusb_get_device_list failed, error code = " << libusb_error_name(numUsb) << std::endl;
	  return nullptr;
      }
      for (int i(0);i < numUsb;i++) {
	  struct libusb_device_descriptor usbDesc;
	  int usbStat = libusb_get_device_descriptor(usbList[i], &usbDesc);
	  if (usbStat < LIBUSB_SUCCESS) {
	      std::cout << "brick_handler_function: libusb_init failed, error code = " << libusb_error_name(usbStat) << std::endl;
	      libusb_free_device_list(usbList, 1);
	      return nullptr;
	  }
	  usbStat = libusb_open(usbList[i], &thread_devhandles[tid]);
	  if (usbStat == LIBUSB_SUCCESS) {
	      usb_status = libusb_get_string_descriptor_ascii(thread_devhandles[tid], usbDesc.iSerialNumber, (unsigned char *)lms[tid].rcvbuff, sizeof(lms[tid].rcvbuff));
	  }
	  //libusb_free_device_list(usbList, 1);
	  if (usbStat < LIBUSB_SUCCESS) {
	      std::cout << "brick_handler_function: RF Calibration Fixture: ERROR: Unable to retrive source S/N." << std::endl;
	      libusb_close(thread_devhandles[tid]);
	      return nullptr;
	  }
	  if (DEBUG_OUT > 1) printf("brick_handler_function: string %d = [%s] looking to match [%s]\n", usbDesc.iSerialNumber, lms[tid].rcvbuff, lms[tid].Serialstr);
	  if ((usbDesc.idVendor == lms[tid].idVendor) &&
	      (usbDesc.idProduct == lms[tid].idProduct) &&
	      (0 == strcmp(lms[tid].rcvbuff, lms[tid].Serialstr))) {
	      struct libusb_config_descriptor *cfgDesc;
	      usbStat = libusb_get_active_config_descriptor(usbList[i], &cfgDesc);
	      libusb_detach_kernel_driver(thread_devhandles[tid], cfgDesc->interface->altsetting->bInterfaceNumber);
	      usbStat = libusb_set_configuration(thread_devhandles[tid], 1);
	      if (usbStat < LIBUSB_SUCCESS)
		  std::cout << "RF Calibration Fixture: ERROR: Unable to change source config (" << libusb_error_name(usbStat) << ")" << std::endl;
	      if (DEBUG_OUT > 1) printf ("brick_handler_function: set configuration: %s\n", usb_status ? "failed" : "passed");
	      usbStat = libusb_claim_interface(thread_devhandles[tid], cfgDesc->interface->altsetting->bInterfaceNumber);
	      if (usbStat < LIBUSB_SUCCESS)
		  std::cout << "brick_handler_function: RF Calibration Fixture: ERROR: Unable to claim source interface (" << libusb_error_name(usbStat) << ")" << std::endl;

	      if (DEBUG_OUT > 1) printf ("brick_handler_function: claim interface: %s\n", usb_status ? "failed" : "passed");

	      lms[tid].thread_command = THREAD_IDLE;
	      break;
	  } else {
	      /* if the device we opened isn't the one we wanted, close it */
	      libusb_close(thread_devhandles[tid]);
	  }
      libusb_free_device_list(usbList, 1);
      } /* for numUsb */
      break;
    } /* switch */
  } /* while */
  if (DEBUG_OUT > 0) printf("brick_handler_function: Exiting thread for device %td because command=%d\n", tid, lms[tid].thread_command);
  if (THREAD_EXIT == lms[tid].thread_command)
    libusb_close(thread_devhandles[tid]);
  lms[tid].thread_command = THREAD_DEAD;
  pthread_exit(NULL);
}



// -------------- SendReport -------------------------------------------------

bool SendReport(int deviceID, char command, char *pBuffer, int cbBuffer)
{
  int i;
  int send_status;
  int retries;
  // Make sure the buffer that is being passed to us fits
  if (cbBuffer > HR_BLOCKSIZE) {
    // Report too big, don't send!
    return FALSE;
  }

  if (DEBUG_OUT > 1) printf("SR: command=%x cbBuffer=%x\n", command, cbBuffer);
  lms[deviceID].sndbuff[0] = command;        // command to device
  lms[deviceID].sndbuff[1] = cbBuffer;
  lms[deviceID].sndbuff[2] = pBuffer[0];
  lms[deviceID].sndbuff[3] = pBuffer[1];
  lms[deviceID].sndbuff[4] = pBuffer[2];
  lms[deviceID].sndbuff[5] = pBuffer[3];
  lms[deviceID].sndbuff[6] = pBuffer[4];
  lms[deviceID].sndbuff[7] = pBuffer[4];
  if (DEBUG_OUT > 1) {
    printf("SR: ");
    for (i=0; i<8; i++) {
      printf("%02x ", lms[deviceID].sndbuff[i]);
    }
    printf("\n");
  }

  /* we have to wait for a file handle to appear */
  retries = 0;
  while ((0 == thread_devhandles[deviceID]) && (retries++ < 10))
    sleep(1);
  /* we have data to write to the device */
  if (DEBUG_OUT > 1) printf("SR: sending the write...\n");
  send_status = libusb_control_transfer(thread_devhandles[deviceID],
                0x21,
                0x09, //HID_REPORT_SET,
                0x200,
                0,
		(unsigned char *)lms[deviceID].sndbuff,
                PACKET_CTRL_LEN,
                TIMEOUT);

  if (DEBUG_OUT > 1) { 
    printf("(status=%d handle=%td)", send_status, (intptr_t)thread_devhandles[deviceID]);	// 32_to_64_porting
    if (send_status < LIBUSB_SUCCESS) perror("SendReport"); else printf("\n");
  }

  return TRUE;
}




// ------------ GetParameter ---------------------------------------------
//
// The GetParam argument is the command byte sent to the device to get
// a particular value. The response is picked up by the read thread and
// parsed by it. The parser clears the corresponding event.


bool GetParameter(int deviceID, int GetParam)
{
    char VNX_param[8] = {0, 0, 0, 0, 0, 0, 0, 0};
    int timedout;

    if (DEBUG_OUT > 0) printf(" sending a GET command = %x\n", (char) GetParam );
    lms[deviceID].decodewatch = (char) GetParam;
    if (!SendReport(deviceID, (char)GetParam, VNX_param, 0)) {
      return FALSE;
    }

    if (DEBUG_OUT > 0) printf(" SendReport sent a GET command successfully to device %d = %x\n", deviceID, (char) GetParam );
    
    starttime = time(NULL);
    timedout = 0;

    /* wait until the value is decoded or 2 seconds have gone by */
    while ((lms[deviceID].decodewatch > 0) && (0 == timedout)) {
      if ((time(NULL)-starttime) > 2) timedout = 1;
    }

    return (0 == timedout) ? TRUE : FALSE;
}




// -------------- Get Routines to read device settings --------------------
//
// Note: for these functions deviceID is not checked for validity
//         since it was already checked in the calling program.

bool GetFrequency(DEVID deviceID)
{
  if (DEBUG_OUT > 0) printf(" In GetFrequency\n");
  // --- first we send the command out to the device --
  if (!GetParameter(deviceID, VNX_DSS_FREQUENCY))
    return FALSE;
  return TRUE;
}




// -------------------------------

bool GetPower(DEVID deviceID)
{
  // --- first we send the command out to the device --
  if (!GetParameter(deviceID, VNX_PWR))
    return FALSE;
  return TRUE;
}




// -------------------------------

bool GetFStart(DEVID deviceID)
{
  // --- first we send the command out to the device --
  //printf("GetFstart - called with ID=%d\n", deviceID);
  if (!GetParameter(deviceID, VNX_DSS_FSTART))
    return FALSE;
  return TRUE;
}




// -------------------------------

bool GetFEnd(DEVID deviceID)
{
  // --- first we send the command out to the device --
  if (!GetParameter(deviceID, VNX_DSS_FSTOP))
    return FALSE;
  return TRUE;
}




// -------------------------------
bool GetSweep(DEVID deviceID)
{
  // --- first we send the command out to the device --
  if (!GetParameter(deviceID, VNX_DSS_SWPTIME))
    return FALSE;
  return TRUE;
}




// -------------------------------
bool GetMaxPower(DEVID deviceID)
{
  // --- first we send the command out to the device --
  if (!GetParameter(deviceID, VNX_MAX_PWR))
    return FALSE;
  return TRUE;
}




// -------------------------------
bool GetRF_On(DEVID deviceID)
{
  // --- first we send the command out to the device --
  if (!GetParameter(deviceID, VNX_RFMUTE))
    return FALSE;
  return TRUE;
}




// ---------------------------------
bool GetUseIntOsc(DEVID deviceID)
{
  // --- first we send the command out to the device --
  if (!GetParameter(deviceID, VNX_INTOSC))
    return FALSE;
  return TRUE;
}




bool GetFMinimum(DEVID deviceID)
{
  // --- first we send the command out to the device --
  if (!GetParameter(deviceID, VNX_MINFREQUENCY))
    return FALSE;
  return TRUE;
}



// -------------------------------
bool GetPulseOnTime(DEVID deviceID)
{    
  // --- first we send the command out to the device --
  if (!GetParameter(deviceID, VNX_ONTIME))
    return FALSE;
  return TRUE;
}




// -------------------------------
bool GetPulseOffTime(DEVID deviceID)
{    
  // --- first we send the command out to the device --
  if (!GetParameter(deviceID, VNX_OFFTIME))
    return FALSE;
  return TRUE;
}




// -------------------------------
bool GetPulseMode(DEVID deviceID)
{    
  // --- first we send the command out to the device --
  if (!GetParameter(deviceID, VNX_PULSE_MODE))
    return FALSE;
  return TRUE;
}




/* functions to manage devices, not getting or retrieving data */
/*-------------------------------------------------------------*/

void FindVNXDevices()
{
  bool bFound;
  int hTemp;  // temporary variable
  int HWType; // temporary variable for hardware/model type
  int HWMinFrequency; // temporary variable for default minimum frequency
  int HWMaxFrequency; // temporary variable for default maximum frequency
  int HWMaxPower; // temporary variable for default maximum power
  char HWName[32];  // temporary variable for the hardware model name
  char HWSerial[8]; // temporary holder for the serial number
  struct libusb_device_handle *devhandle;
  char rcvbuff[32];
    
  libusb_context *usbContext; // Use local context to avod issues with other code
  int usbStat = libusb_init(&usbContext);
  if (usbStat != LIBUSB_SUCCESS) {
      std::cout << "libusb_init failed, error code = " << libusb_error_name(usbStat) << std::endl;
  }
  if (DEBUG_OUT > 2)
  {
      libusb_set_option(usbContext, LIBUSB_OPTION_LOG_LEVEL, 3); /* if we want lots of debug, let's see the USB output too. */
  }
  else
  {
      libusb_set_option(usbContext, LIBUSB_OPTION_LOG_LEVEL, 0);
  }
  int i;
  
  /* ... */
    
  // We need to remove devices from our table that are no longer connected ---
  // to do this we clear the "connected" flag for each table entry that is not open initially
  // then, as we find them we re-set the "connected" flag
  // anybody who doesn't have his "connected" flag set at the end is gone - we found it
  // previously but not this time
  
  for (i = 1; i<MAXDEVICES; i++){
    if ((lms[i].SerialNumber != 0) && !(lms[i].DevStatus & DEV_OPENED))
      lms[i].DevStatus = lms[i].DevStatus & ~DEV_CONNECTED;     
  }

  libusb_device **usbList;
  int numUsb = libusb_get_device_list(usbContext, &usbList);
  if (numUsb < LIBUSB_SUCCESS) {
      std::cout << "libusb_init failed, error code = " << libusb_error_name(numUsb) << std::endl;
  }
  for (int i(0);i < numUsb;i++) {
      struct libusb_device_descriptor usbDesc;
      int usbStat = libusb_get_device_descriptor(usbList[i], &usbDesc);
      if (usbStat < LIBUSB_SUCCESS) {
	  std::cout << "libusb_init failed, error code = " << libusb_error_name(usbStat) << std::endl;
	  libusb_free_device_list(usbList, 1);
      }
      if (DEBUG_OUT > 1) printf("Vendor: %04x PID: %04x\n", usbDesc.idVendor, usbDesc.idProduct);
      HWType = 0;
      /* check this device to see if it's one of our devices */
      if ((dev1VID == usbDesc.idVendor) &&
      (dev1PID == usbDesc.idProduct)) HWType = 1;
      if ((dev2VID == usbDesc.idVendor) &&
      (dev2PID == usbDesc.idProduct)) HWType = 2;
      if ((dev3VID == usbDesc.idVendor) &&
      (dev3PID == usbDesc.idProduct)) HWType = 3;
      if ((dev4VID == usbDesc.idVendor) &&
      (dev4PID == usbDesc.idProduct)) HWType = 4;
      if (HWType) { /* we like this device and we'll keep it */
	  if (DEBUG_OUT > 1) printf("Opening device %04x:%04x serial %04x type %d\n",
				    usbDesc.idVendor,
				    usbDesc.idProduct,
				    usbDesc.iSerialNumber, HWType);
	  int usb_status = libusb_open(usbList[i], &devhandle);
	  if (usb_status == LIBUSB_SUCCESS) {
	      usb_status = libusb_get_string_descriptor_ascii(devhandle, usbDesc.iSerialNumber, (unsigned char *)rcvbuff, sizeof(rcvbuff));
	      libusb_close(devhandle);
	  }
	  if (DEBUG_OUT > 1) printf("string %d = [%s]\n", usbDesc.iSerialNumber, rcvbuff);
	  if (usb_status < 0) strcpy(HWSerial, ""); else strcpy(HWSerial, rcvbuff+3);


	  switch(HWType) {
	  case 1: // LMS-103
	      strcpy(HWName, sVNX1);
	      HWMinFrequency = 500000000;  // 5 GHz in 10Hz units
	      HWMaxFrequency = 1000000000; // 10 GHz max
	      HWMaxPower = HW_MAXP;
	      break;
	  case 2:  // LMS-123
	      strcpy(HWName, sVNX2);
	      HWMinFrequency = 800000000; // 8 GHz min
	      HWMaxFrequency = 1200000000; // 12 GHz max
	      HWMaxPower = HW_MAXP;
	      break;
	  case 3: // LMS-203
	      strcpy(HWName, sVNX3);
	      HWMinFrequency = 500;
	      HWMaxFrequency = 2500;
	      HWMaxPower = HW_MAXP;
	      break;
	  case 4: // LMS-802
	      strcpy(HWName, sVNX4);
	      HWMinFrequency = 400000000; // 4 GHz min
	      HWMaxFrequency = 800000000; // 8 GHz max
	      HWMaxPower = HW_MAXP;
	      break;
	  } /* HWType switch */
    
	  /* find an open slot to save the data */
	  // lets see if we have this unit in our table of devices already
	  bFound = FALSE;
    
	  for (i = 1; i<MAXDEVICES; i++){
	      if (lms[i].SerialNumber == atoi(HWSerial)) {
		  // we already have the device in our table
		  bFound = TRUE;
		  lms[i].DevStatus = lms[i].DevStatus | DEV_CONNECTED; // its here, mark it as connected
		  // at this point the device is present, but not in use, no sense looking more
		  break;
	      }
	  }    // end of for loop
    
	  // if the device isn't in the table we need to add it
	  if (!bFound) {
	      hTemp = 0;
	      for (i = 1; i<MAXDEVICES; i++) {
		  if (lms[i].SerialNumber == 0) {
		      hTemp = i;
		      break;
		  }
	      } // end of for loop search for an empty slot in our array of devices
      
	      /* save all of the data we've already aquired */
	      if (hTemp) {
		  lms[hTemp].SerialNumber = atoi(HWSerial);                    // save the device's serial number
		  lms[hTemp].DevStatus = lms[hTemp].DevStatus | DEV_CONNECTED;    // mark it as present
		  strcpy (lms[hTemp].ModelName, HWName);                 // save the device's model name
		  //        lms[hTemp].usb_device_handle = NULL;     // make sure we're in the unopened state!
		  lms[hTemp].MinFrequency = HWMinFrequency;
		  lms[hTemp].MaxFrequency = HWMaxFrequency;                // default values for frequency range
		  lms[hTemp].MaxPower = HWMaxPower;                    // default value for maximum power
		  /* The device has been closed so let's make sure we can find it again */
		  lms[hTemp].idVendor = usbDesc.idVendor;
		  lms[hTemp].idProduct = usbDesc.idProduct;
		  strcpy(lms[hTemp].Serialstr, rcvbuff);
		  if (DEBUG_OUT > 1) {
		      printf("Stored as new device #%d\n", hTemp);
		      printf("Serial number=%d\n", lms[hTemp].SerialNumber);
		      printf("Devstatus=%08x\n", lms[hTemp].DevStatus);
		      printf("Model name=%s\n", lms[hTemp].ModelName);
		      printf("MinFrequency=%d\n", lms[hTemp].MinFrequency);
		      printf("MaxFrequency=%d\n", lms[hTemp].MaxFrequency);
		      printf("MaxPower=%d\n", lms[hTemp].MaxPower);
		      printf("Vendor ID=%04x\n", lms[hTemp].idVendor);
		      printf("Product ID=%04x\n", lms[hTemp].idProduct);
		      printf("Serial number=%s\n", lms[hTemp].Serialstr);
		  }
	      } else {
		  // our table of devices is full, not much we can do
	      }
	  } /* if !bfound  */
	  /* get any other data we might need */
      } /* if HWType */
  } // for numUsb
  /* clean up the structure and mark unused slots */
  for (i = 1; i<MAXDEVICES; i++){
      if ((lms[i].SerialNumber != 0) && !(lms[i].DevStatus & DEV_CONNECTED))
	  lms[i].SerialNumber = 0;    // mark this slot as unused     
      
      if (lms[i].SerialNumber == 0)
	  lms[i].DevStatus = 0;        // clear the status for robustness!
  }    // end of zombie removal for loop
}




/* ----------------------------------------------------------------- */

void fnLMS_Init(void)
{
  /* clear out the storage structure. Must be called once before anything else */
  int i;

  for (i = 0; i<MAXDEVICES; i++){
    lms[i].DevStatus = 0; // init to no devices connected
    lms[i].SerialNumber = 0; // clear the serial number
    lms[i].ModelName[0] = 0; // put a null string in each model name field
  }

  libusb_init(NULL);
#if (DEBUG_OUT > 0)  
  printf("library version %s\n", fnLMS_LibVersion());
#endif
}




void fnLMS_SetTestMode(bool testmode)
{
  TestMode = testmode;
}




int fnLMS_GetNumDevices()
{
  int retval = 0;
  int NumDevices = 0;
  int i;
  
  // See how many devices we can find, or have found before
  if (TestMode){
    
    // construct a fake device
    lms[1].SerialNumber = 100103;
    lms[1].DevStatus = lms[1].DevStatus | DEV_CONNECTED;
    lms[1].MinFrequency =  500000000;// 5Ghz in 10 hz resolution
    lms[1].MaxFrequency = 1000000000;// 10Ghz in 10 hz resolution
    lms[1].MaxPower = 40;// 10db in our .25db step system
    lms[1].MinPower = 40 - 200;// the LMS-103 has a 50 db attenuation range (? RD)
    strcpy (lms[1].ModelName, "LMS-103");
    
    // construct a second fake device
    lms[2].SerialNumber = 200123;
    lms[2].DevStatus = lms[2].DevStatus | DEV_CONNECTED;
    lms[2].MinFrequency = 800000000;// 8Ghz in 100Khz resolution
    lms[2].MaxFrequency = 1200000000;// 12Ghz in 100Khz resolution
    lms[2].MaxPower = 40;// 10db in our .25db step system
    lms[2].MinPower = 40 - 200;// the '123 has a 50 db attenuation range (? RD)
    strcpy (lms[2].ModelName, "LMS-123");

    retval = 2;
    
  } else {
    // go look for some real hardware
    FindVNXDevices();

    // Total up the number of devices we have
    for (i = 0; i < MAXDEVICES; i++){
      if (lms[i].DevStatus & DEV_CONNECTED) NumDevices++; 
    }
    retval = NumDevices;

  }
  return retval;
}




int fnLMS_GetDevInfo(DEVID *ActiveDevices)
{
  int i;
  int NumDevices = 0;
  
  if ( ActiveDevices == NULL) return 0; // bad array pointer, no place to put the DEVIDs
  
  for (i = 1; i < MAXDEVICES; i++){ // NB -- we never put an active device in lms[0] - so DEVIDs start at 1
    if (lms[i].DevStatus & DEV_CONNECTED) {
      ActiveDevices[NumDevices] = i;
      NumDevices++;
    }
  }
  
  return NumDevices;
}




int fnLMS_GetModelName(DEVID deviceID, char *ModelName)
{
  int NumChars = 0;

  if (deviceID >= MAXDEVICES){
    return 0;
  }

  NumChars = strlen(lms[deviceID].ModelName);
  // If NULL result pointer, just return the number of chars in the name
  if ( ModelName == NULL) return NumChars;
  strcpy(ModelName, lms[deviceID].ModelName);

  return NumChars;
}




int fnLMS_InitDevice(DEVID deviceID)
{

  if ((deviceID >= MAXDEVICES) || (deviceID == 0)){
    return INVALID_DEVID;
  }
  
  if (TestMode)
    lms[deviceID].DevStatus = lms[deviceID].DevStatus | DEV_OPENED;
  else {
    // Go ahead and open a handle to the hardware
    if (VNXOpenDevice(deviceID))//VNXOpenDevice returns 0 if the open succeeded
      return DEVICE_NOT_READY;
    if (DEBUG_OUT > 0) printf("Time to start getting parameters from device %d\n", deviceID);

      // Get the rest of the device parameters from the device
    
    if (!GetFrequency(deviceID))// read the frequency from the device (in 10Hz units)
      return BAD_HID_IO;
    if (DEBUG_OUT > 0) printf("Got Frequency...");

    if (!GetFStart(deviceID))
      return BAD_HID_IO;
    if (DEBUG_OUT > 0) printf("Got FStart...");

    if (!GetFEnd(deviceID))// read the sweep end frequency
      return BAD_HID_IO;
    if (DEBUG_OUT > 0) printf("Got FEnd...");

    if (!GetSweep(deviceID))// read the sweep time
      return BAD_HID_IO;
    if (DEBUG_OUT > 0) printf("Got Sweep...");

    if (!GetPower(deviceID))
      return BAD_HID_IO;
    if (DEBUG_OUT > 0) printf("Got Power...");

    if (!GetMaxPower(deviceID))
      return BAD_HID_IO;
    if (DEBUG_OUT > 0) printf("Got Max Power...");

    lms[deviceID].MinPower = lms[deviceID].MaxPower - 200; // all the LMS devices have a 50 db attenuation range

    if (!GetRF_On(deviceID))
      return BAD_HID_IO;
    if (DEBUG_OUT > 0) printf("Got RF On...");

    if (!GetUseIntOsc(deviceID))
      return BAD_HID_IO;
    
    if (!GetFMinimum(deviceID))
      return BAD_HID_IO;
    if (DEBUG_OUT > 0) printf("Got FMinimum...");

    if (!GetPulseOffTime(deviceID)) // read the parameters for the internal pulse modulation feature
      return BAD_HID_IO;
    if (DEBUG_OUT > 0) printf("Got Pulse Off Time...");

    if (!GetPulseOnTime(deviceID)) // ditto
      return BAD_HID_IO;
    if (DEBUG_OUT > 0) printf("Got Pulse On Time...");

    if (!GetPulseMode(deviceID)) // ditto, put the pulse mode control bits into our Modebits dword
      return BAD_HID_IO;
    if (DEBUG_OUT > 0) printf("Device Open Successful!\n");
  } // end of real device open process case

  // if we got here everything worked OK
  return STATUS_OK;
}





int fnLMS_GetSerialNumber(DEVID deviceID)
{
  if (deviceID >= MAXDEVICES)
    return 0;
  
  return lms[deviceID].SerialNumber;
}




LVSTATUS fnLMS_SetFrequency(DEVID deviceID, int frequency)
{
  if (deviceID >= MAXDEVICES)
    return INVALID_DEVID;

  if (!CheckDeviceOpen(deviceID))
    return DEVICE_NOT_READY;

  LockDev(deviceID, TRUE); // prevent updates to the frequency variable reported by the device!
  
  int old_frequency = lms[deviceID].Frequency;
  
  // if ((frequency >= lms[deviceID].MinFrequency) && (frequency <= lms[deviceID].MaxFrequency)) { 
  // using hardcoded limits to prevent messages due to possible memory corruption
  if ((frequency >= tmpMinFrequency) && (frequency <= tmpMaxFrequency)) 
  {  
    lms[deviceID].Frequency = frequency;
    if (TestMode)
      return STATUS_OK;// in test mode we update our internal variables, but don't talk to the real HW
  } else {

    fprintf(stderr, "\n Inside Vaunix driver \n");
    fprintf(stderr, "fnLMS_SetFrequency --> BAD_PARAMETER,\n ");
//    fprintf(stderr, "lms[deviceID].MinFrequency = [%d], \n ", lms[deviceID].MinFrequency);
//    fprintf(stderr, "lms[deviceID].MaxFrequency = [%d], \n", lms[deviceID].MaxFrequency);
    fprintf(stderr, "lms[deviceID].HWMinFrequency = [%d], \n", tmpMinFrequency);
    fprintf(stderr, "lms[deviceID].HWMaxFrequency = [%d], \n", tmpMaxFrequency);    
    fprintf(stderr, "lms[deviceID].SerialNumber = [%d], \n", lms[deviceID].SerialNumber);
    fprintf(stderr, "frequency = [%d], \n", frequency);
    fprintf(stderr, "deviceID = [%u], \n", deviceID);
    fprintf(stderr, "lms[deviceID].MyDevID = [%d], ", lms[deviceID].MyDevID);
    fprintf(stderr, "\n");    
    fflush( stderr );
    return BAD_PARAMETER;
  }
  // the frequency value is OK, lets send it to the hardware
  char *ptr = (char *) &(lms[deviceID].Frequency);

  if (DEBUG_OUT > 0) printf("deviceID = %d ptr = %tx Frequency = %x\n", deviceID , (intptr_t)ptr, *ptr);	// 32_to_64_porting

  // SPR143907 - Commenting out the hardcoded delay; this is taken care of in the firmware
  //  LTXC::Cosmos::MicroSecDelay::wait(10000); /* wait 10 ms for any reads to stop */
 
 if (!SendReport(deviceID, VNX_DSS_FREQUENCY | VNX_SET, ptr, 4)){

    lms[deviceID].Frequency = old_frequency;
    LockDev(deviceID, FALSE);// We're done using the frequency variables, unlock them..
    return BAD_HID_IO;
  }
  LockDev(deviceID, FALSE);// We're done, let the status reports update frequency (in case of a sweep)
  return STATUS_OK;
}





LVSTATUS fnLMS_SetPowerLevel(DEVID deviceID, int powerlevel)
{
  if (deviceID >= MAXDEVICES)
    return INVALID_DEVID;
  
  if (!CheckDeviceOpen(deviceID))
    return DEVICE_NOT_READY;
  
  int old_powerlevel = lms[deviceID].Power;

  // We use an absolute power level for the API, so the attenuation is computed from the value set by the user
  
  // First off, check if the desired power setting is in range
//  if ((powerlevel > lms[deviceID].MaxPower) || (powerlevel < lms[deviceID].MinPower))
  // using hardcoded limits to prevent messages due to possible memory corruption
  if ((powerlevel > tmpMaxPowerLevel) || (powerlevel < tmpMinPowerLevel))
    {

    fprintf(stderr, "\n Inside Vaunix driver \n");
    fprintf(stderr, "fnLMS_SetPowerLevel --> pwr level out of range \n ");
//    fprintf(stderr, "lms[deviceID].MinPower = [%d],\n ", lms[deviceID].MinPower);
//    fprintf(stderr, "lms[deviceID].MaxPower = [%d], \n", lms[deviceID].MaxPower);
    fprintf(stderr, "tmpMinPowerLevel = [%d], \n ", tmpMinPowerLevel);   
    fprintf(stderr, "tmpMaxPowerLevel = [%d], \n ", tmpMaxPowerLevel);      
    fprintf(stderr, "lms[deviceID].SerialNumber = [%d], \n ", lms[deviceID].SerialNumber);
    fprintf(stderr, "powerlevel = [%d], \n ", powerlevel);
    fprintf(stderr, "deviceID = [%u], \n", deviceID);
    fprintf(stderr, "lms[deviceID].MyDevID = [%d], \n", lms[deviceID].MyDevID);
    fprintf(stderr, "\n");    
    fflush( stderr );
    return BAD_PARAMETER;
  }
  
  // We set the attenuation relative to MaxPower, so we have to subtract the power level value to get the attenuation
  // for powerlevel settings below 0 db we end up adding the value since it is negative.
  
//   powerlevel = (lms[deviceID].MaxPower - powerlevel);
  powerlevel = (tmpMaxPowerLevel - powerlevel);  
  
  if ((powerlevel >= 0) && (powerlevel <= 4 * MAX_ATTEN)){
    lms[deviceID].Power = powerlevel;
    if (TestMode)
      return STATUS_OK;// in test mode we update our internal variables, but don't talk to the real HW
  } else
  {

    fprintf(stderr, "\n Inside Vaunix driver attenuation relative to MaxPower\n");
    fprintf(stderr, "lms[deviceID].SerialNumber = [%d], ", lms[deviceID].SerialNumber);
    fprintf(stderr, "powerlevel = [%d], ", powerlevel);
    fprintf(stderr, "deviceID = [%u], ", deviceID);
    fprintf(stderr, "lms[deviceID].MyDevID = [%d], ", lms[deviceID].MyDevID);
    fprintf(stderr, "\n");    
    fflush( stderr );
    return BAD_PARAMETER;
  }
  
  // the power level value is OK, lets send it to the hardware

  char *ptr = (char *) &(lms[deviceID].Power);

  if (DEBUG_OUT > 0) printf("deviceID = %d ptr = %tx PowerLevel = %x\n", deviceID, (intptr_t)ptr, *ptr);	// 32_to_64_porting

  // SPR143907 - Commenting out the hardcoded delay; this is taken care of in the firmware
  //LTXC::Cosmos::MicroSecDelay::wait(10000); /* wait 10 ms for any reads to stop */

  if (!SendReport(deviceID, VNX_PWR | VNX_SET, ptr, 4)){
    lms[deviceID].Power = old_powerlevel;
    return BAD_HID_IO;
  }
  return STATUS_OK;
}




LVSTATUS fnLMS_SetRFOn(DEVID deviceID, bool on)
{
  if (deviceID >= MAXDEVICES)
    return INVALID_DEVID;

  if (!CheckDeviceOpen(deviceID))
      return DEVICE_NOT_READY;

  char VNX_command[4] = {0, 0, 0, 0};

  if (on) {
    lms[deviceID].Modebits = lms[deviceID].Modebits & ~MODE_RFON;
    lms[deviceID].Modebits = lms[deviceID].Modebits | MODE_RFON;
    VNX_command[0] = 1;
  } else { // off
    lms[deviceID].Modebits = lms[deviceID].Modebits & ~MODE_RFON;
    VNX_command[0] = 0;
  }

  if (TestMode)
    return STATUS_OK; // in test mode we update our internal variables, but don't talk to the real HW

  LTXC::Cosmos::MicroSecDelay::wait(10000); /* wait 10 ms for any reads to stop */
  if (!SendReport(deviceID, VNX_RFMUTE | VNX_SET, VNX_command, 1)) {
    return BAD_HID_IO;
  }

  return STATUS_OK;
}





LVSTATUS fnLMS_SetUseInternalRef(DEVID deviceID, bool internal)
{
  if (deviceID >= MAXDEVICES)
    return INVALID_DEVID;
  
  if (!CheckDeviceOpen(deviceID))
    return DEVICE_NOT_READY;
  
  char VNX_command[4] = {0, 0, 0, 0};

  if (internal) {
    lms[deviceID].Modebits = lms[deviceID].Modebits | MODE_INTREF;
    VNX_command[0] = 1;
  } else {
    lms[deviceID].Modebits = lms[deviceID].Modebits & ~MODE_INTREF;
    VNX_command[0] = 0;
  }

  if (TestMode)
    return STATUS_OK; // in test mode we update our internal variables, but don't talk to the real HW

  LTXC::Cosmos::MicroSecDelay::wait(10000); /* wait 10 ms for any reads to stop */
  if (!SendReport(deviceID, VNX_INTOSC | VNX_SET, VNX_command, 1)) {
    return BAD_HID_IO;
  }

  return STATUS_OK;
}





int fnLMS_GetFrequency(DEVID deviceID)
{
  if (deviceID >= MAXDEVICES)
    return INVALID_DEVID;
  
  if (!CheckDeviceOpen(deviceID))
    return DEVICE_NOT_READY;
  
  return lms[deviceID].Frequency;
}





int fnLMS_GetPowerLevel(DEVID deviceID)
{
  if (deviceID >= MAXDEVICES)
    return INVALID_DEVID;
  
  if (!CheckDeviceOpen(deviceID))
    return DEVICE_NOT_READY;

  return lms[deviceID].Power;
}




int fnLMS_GetMaxPwr(DEVID deviceID)
{
  if (deviceID >= MAXDEVICES)
    return INVALID_DEVID;
  
  if (!CheckDeviceOpen(deviceID))
    return DEVICE_NOT_READY;
  
  return lms[deviceID].MaxPower;
}




int fnLMS_GetMinPwr(DEVID deviceID)
{
  if (deviceID >= MAXDEVICES)
    return INVALID_DEVID;

  if (!CheckDeviceOpen(deviceID))
    return DEVICE_NOT_READY;

  return lms[deviceID].MinPower;
}


