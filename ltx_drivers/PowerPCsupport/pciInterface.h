#include "processorSupport.h"

typedef  unsigned long U32;
typedef unsigned short U16;
typedef  unsigned char U8;

typedef enum
{
  PCI_STATUS_OK = 0,
  PCI_STATUS_DEVICE_NOT_FOUND
} PCI_STATUS;

#define PCI_INVALID_ADDRESS 0xFFFFFFFF

#define PCI_SWAP(x) ( \
                        (((x) & 0x000000FF) << 24) |\
                        (((x) & 0x0000FF00) <<  8) |\
                        (((x) & 0x00FF0000) >>  8) |\
                        (((x) & 0xFF000000) >> 24)  \
                    )

#define MEMMAP_CPU2PCI(_cpu_addr_) ((_cpu_addr_)-(CPU2PCI_START)+(PCI_START_FROM_CPU)) /* mapping done by the host/PCI bridge */
/*
  interface functions
*/
PCI_STATUS findPCIdevice   (U32 dword0, U8 *pBus,  U8 *pDev,    U8 *pFun);
PCI_STATUS configPCIdevice (U8 bus,     U8 device, U8 function, U32 ioStart, U32 memStart, U32 config);
void listPCIdevices (void);

