/***************************************************************************
 *
 * Company: Rohde & Schwarz
 *
 * Project: NrpControl2.dll port for linux
 *
 * $Workfile: nrpzmodule.h $
 *
 * Author: Stefani Seibold
 *
 * Date of creation: 11.05.2007
 *
 ***************************************************************************/

#ifndef __NRPZMODULE_H_
#define __NRPZMODULE_H_

#include "linux/ioctl.h"

/* Get a minor range for your devices from the usb maintainer */
#define NRPZ_MINOR_BASE		192

/* we can have up to this number of device plugged in at once */
#define NRPZ_MAX_DEVICES	48

/* ----------------------
// CAN ioctl magic number
// ---------------------- */
#define NRPZ_IOC_MAGIC	'N'

#define NRPZ_GETSENSORINFO	_IOR( NRPZ_IOC_MAGIC, 0x01, struct nrpz_sensor_info *)
#define	NRPZ_START		_IO(  NRPZ_IOC_MAGIC, 0x02)
#define	NRPZ_WRITE_DONE		_IOW( NRPZ_IOC_MAGIC, 0x03, unsigned long)
#define	NRPZ_VENDOR_CONTROL_MSG	_IOW( NRPZ_IOC_MAGIC, 0x04, struct usb_control_req *) 	// was 12

#define	NRPZ_PROC_DIR		"nrpz"
#define	NRPZ_PROC_DEVINFO	"dev"

struct nrpz_sensor_info {
	unsigned char bDescriptorType;
	unsigned short bcdUSB;
	unsigned char bDeviceClass;
	unsigned char bDeviceSubClass;
	unsigned char bDeviceProtocol;
	unsigned char bMaxPacketSize0;
	unsigned short vendorId;
	unsigned short productId;
	unsigned short bcdDevice;
	unsigned char iManufacturer;
	unsigned char iProduct;
	unsigned char iSerialNumber;
	unsigned char bNumConfigurations;
	char protocol[128];
	char manufacturer[128];
	char productName[128];
	char serialNumber[128];
};

/*
 * structg for NRPZ_VENDOR_CONTROL
 */
typedef struct usb_control_req {
	int		Type;
	unsigned char	RequestTypeReservedBits;
	unsigned char	Request;
	unsigned short	Value;
	unsigned short	Index;
	unsigned char *	Buffer;
	unsigned short	Count;
} usb_control_req_t;

#endif

