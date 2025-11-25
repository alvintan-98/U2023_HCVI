#ifndef __SGPCI_H__
#define __SGPCI_H__
/*
 * @STARGEN_COPYRIGHT@
 */
/*
 * @(#)$RCSfile: sgpci.h,v $ $Revision: 1.7 $ (StarGen) $Date: 2002/01/08 17:07:58 $
 */
#include "sgcommon.h"

#define SG_PCI_TYPE0_BARS 6
#define SG_PCI_TYPE1_BARS 2

typedef struct _sg_pci_config {
     U16  vendorId;
     U16  deviceId;
     U16  command; 
     U16  status;
     U8   revisionId;
     U8   progIf;
     U8   subClass;  
     U8   baseClass; 
     U8   cacheLineSize;
     U8   latencyTimer;
     U8   headerType;
     U8   bist;
     
     union {
          struct _sg_pci_header_type_0 {
               /* these are 64 bits !!! to handle virtual addresses */
               /* they differ from standard PCI configuration space BAR's */
               U64  bar[SG_PCI_TYPE0_BARS]; 
               U32  cis;
               U16  subVendorId;
               U16  subSystemId;
               U64  ROMBar;
               U8   capabilitiesPtr;
               U8   reserved1[3];
               U32  reserved2;
               U8   intLine;
               U8   intPin; 
               U8   minGnt;
               U8   maxLat;
          } type0;
          struct _sg_pci_header_type_1 {
               /* these are 64 bits !!! to handle virtual addresses */
               /* they differ from standard PCI configuration space BAR's */
               U64  bar[SG_PCI_TYPE1_BARS];
               U32  cis;
               U16  subVendorID;
               U16  subSystemID;
               U64  ROMBar;
               U8   capabilitiesPtr;
               U8   reserved1[3];
               U8   reserved2[4];
               U8   intLine;
               U8   intPin; 
               U8   minGnt;
               U8   maxLat;
          } type1;
     } u0;
     
     U8 rest[192];
     
}sg_pci_config_t;


#define SG_PCI_ENABLE_IO_SPACE                 0x0001
#define SG_PCI_ENABLE_MEMORY_SPACE             0x0002
#define SG_PCI_ENABLE_BUS_MASTER               0x0004
#define SG_PCI_ENABLE_SPECIAL_CYCLES           0x0008
#define SG_PCI_ENABLE_WRITE_AND_INVALIDATE     0x0010
#define SG_PCI_ENABLE_VGA_COMPATIBLE_PALETTE   0x0020
#define SG_PCI_ENABLE_PARITY                   0x0040  
#define SG_PCI_ENABLE_WAIT_CYCLE               0x0080  
#define SG_PCI_ENABLE_SERR                     0x0100  
#define SG_PCI_ENABLE_FAST_BACK_TO_BACK        0x0200  

#define SG_PCI_STATUS_CAPABILITIES_LIST        0x0010  
#define SG_PCI_STATUS_66MHZ_CAPABLE            0x0020  
#define SG_PCI_STATUS_UDF_SUPPORTED            0x0040  
#define SG_PCI_STATUS_FAST_BACK_TO_BACK        0x0080  
#define SG_PCI_STATUS_DATA_PARITY_DETECTED     0x0100
#define SG_PCI_STATUS_DEVSEL                   0x0600  
#define SG_PCI_STATUS_SIGNALED_TARGET_ABORT    0x0800
#define SG_PCI_STATUS_RECEIVED_TARGET_ABORT    0x1000
#define SG_PCI_STATUS_RECEIVED_MASTER_ABORT    0x2000
#define SG_PCI_STATUS_SIGNALED_SYSTEM_ERROR    0x4000
#define SG_PCI_STATUS_DETECTED_PARITY_ERROR    0x8000

#define SG_PCI_BIOS_INT                    0x1A
#define SG_PCI_FUNCTION_ID                 0xB1
#define SG_PCI_BIOS_PRESENT                0x01
#define SG_FIND_PCI_DEVICE                 0x02
#define SG_FIND_PCI_CLASS_CODE             0x03
#define SG_GENERATE_SPECIAL_CYCLE          0x06
#define SG_READ_CONFIG_BYTE                0x08
#define SG_READ_CONFIG_WORD                0x09
#define SG_READ_CONFIG_DWORD               0x0A
#define SG_WRITE_CONFIG_BYTE               0x0B
#define SG_WRITE_CONFIG_WORD               0x0C
#define SG_WRITE_CONFIG_DWORD              0x0D
#define SG_PCI_INT_ACK                     0x00
#define SG_PCI_SPECIAL_CYCLE               0x01
#define SG_PCI_IO_READ                     0x02
#define SG_PCI_IO_WRITE                    0x03
#define SG_PCI_MEMORY_READ                 0x06
#define SG_PCI_MEMORY_WRITE                0x07
#define SG_PCI_CONFIG_READ                 0x0A
#define SG_PCI_CONFIG_WRITE                0x0B
#define SG_PCI_MEMORY_READ_MULTIPLE        0x0C
#define SG_PCI_DUAL_ACCESS_CYCLE           0x0D
#define SG_PCI_MEMORY_READ_LINE            0x0E
#define SG_PCI_MEMORY_WRITE_AND_INVALIDATE 0x0F
#define SG_PCI_INTASSERT                   0x11

typedef struct _sg_pci_device {
     U32 version;
     U32 flags;
     U32 bus;
     U32 device;
     U32 function;
     sg_pci_config_t pci_cfg;
} sg_pci_device_t;


/*
 * HISTORY
 * $Log: sgpci.h,v $
 * Revision 1.7  2002/01/08 17:07:58  mcmaster
 * indented according to k&r style, removed tabs, remove todo's, readying for release 1.0
 *
 * Revision 1.6  2001/11/08 22:30:47  dutile
 * Mods to enable va-based local-fid BARs to be passed down
 *
 * Revision 1.5  2001/09/10 20:08:14  dutile
 * Change common.h inclusion to sgcommon.h
 *
 * Revision 1.4  2001/02/22 23:00:31  dutile
 * Change BARS from U32's to U64's so upper bits can be used
 * by kernel/drivers for instance i.d./tag.
 *
 * Revision 1.3  2001/01/19 15:33:40  mcmaster
 * inherited pcibasic.h defines
 * appended SG_ to all PCI defines
 *
 * Revision 1.2  2000/10/30 16:21:16  mcmaster
 * misc changes
 *
 * Revision 1.1  2000/10/20 23:06:31  mcmaster
 * Added basic PCI support
 *
 *
 * $EndLog$
 */
#endif  /* __SGPCI_H__ */
