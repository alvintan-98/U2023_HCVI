/*
    nirlpk.h
    Linux 2.6 kernel driver for register-level programming
    
    $DateTime: 2006/10/24 23:40:45 $
*/
/*
    Copyright (c) 2006, National Instruments Corporation
    All rights reserved.
    
    Redistribution and use in source and binary forms, with or without modification, 
    are permitted provided that the following conditions are met:
    
    1. Redistributions of source code must retain the above copyright notice, 
       this list of conditions and the following disclaimer. 
    2. Redistributions in binary form must reproduce the above copyright notice, 
       this list of conditions and the following disclaimer in the documentation 
       and/or other materials provided with the distribution. 
    3. Neither the name of National Instruments Corporation nor the names of its 
       contributors may be used to endorse or promote products derived from this 
       software without specific prior written permission. 
    
    THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" 
    AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE 
    IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE 
    ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS BE 
    LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR 
    CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF 
    SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS 
    INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN 
    CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) 
    ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE 
    POSSIBILITY OF SUCH DAMAGE.
*/
#ifndef ___nirlpk_h___
#define ___nirlpk_h___

/*
    misc. definitions
*/

#define nNIRLP_kPciMaxNumberOfBARs  2
#define nNIRLP_kDriverAlias         "nirlpk"

/* ------------------------------------------------------------------------------------------ */

/* 
    trace/debug macros 
*/

#define nNIRLP_kEnableDebugPrints 0
#define nNIRLP_InstantDebugPrints 1

#if nNIRLP_kEnableDebugPrints
#if nNIRLP_InstantDebugPrints
     #define nNIRLP_printDebug(fmt, args...) printk( KERN_ALERT "nirlpk: " fmt, ## args) 
#else
     #define nNIRLP_printDebug(fmt, args...) printk( KERN_DEBUG "nirlpk: " fmt, ## args)
#endif
#else
    #define nNIRLP_printDebug(fmt, args...)
#endif

#define nNIRLP_printStepDebug(fmt, args...) printk( KERN_DEBUG "nirlp: Step Debug: " fmt, ## args)

#define nNIRLP_printCritical(fmt, args...) printk( KERN_CRIT "nirlp: CRITICAL ERROR: " fmt, ## args)
#define nNIRLP_printWarning(fmt, args...) printk( KERN_WARNING "nirlp: warning: " fmt, ## args)

/* ------------------------------------------------------------------------------------------ */

/* 
    file operations
*/

static int nNIRLP_open    (struct inode *, struct file *);
static int nNIRLP_release (struct inode *, struct file *);

/******** different ioctl methods ********/


/* Every ioctl now enters unlocked in some fashon */
static long nNIRLP_unlocked_ioctl (struct file *filp, unsigned int cmd, unsigned long arg);

static long nNIRLP_compat_ioctl (struct file *filp, unsigned int cmd, unsigned long arg);

#ifndef HAVE_UNLOCKED_IOCTL

static int nNIRLP_ioctl(struct inode *pinode, struct file *filp, unsigned int cmd, unsigned long arg) {
    return (int) nNIRLP_compat_ioctl(filp, cmd, arg);
}

#endif



/****************/

static int nNIRLP_mmap    (struct file *, struct vm_area_struct *);
static int changeDetect_fasync(int fd, struct file *filp, int mode);
static unsigned int changeDetect_poll(struct file *filp, poll_table *wait);
/* Bringing in poll later, better than using signals */
/* ------------------------------------------------------------------------------------------ */

/*
    nNIRLP_tDMA

    Holds information on a DMA buffer.  Use tPCIDevice factory functions to create/destroy
    DMA buffers.  
    
    The tDMA descriptor holds two addesses: cpu and bus:
    - cpu is the virtual address usable by the kernel to access the buffer.
    - bus is the address passed to the device.  Note that this address may not be the 
      physical address as seen by the CPU.  If the system has an IOMMU, the kernel may
      map a 32-bit bus address to a 64-bit physical CPU address. 
    
      If you need the physical cpu address use __pa(address.cpu)
*/

struct nNIRLP_tDMA
{
    struct list_head link;
    size_t size;
    struct 
    {
        void       *cpu; 
        dma_addr_t  bus;
    } address;
};

void nNIRLP_tDMA_fixPageCount (struct nNIRLP_tDMA *, int); 

/* ------------------------------------------------------------------------------------------ */

/*
    nNIRLP_tDriverContext

    Holds the driver state (context) for an opened session.
*/

struct nNIRLP_tDriverContext 
{
    struct semaphore          lock;
    struct list_head          dmalist;
    struct nNIRLP_tPCIDevice *device;
};

/* constructor/destructor */

struct nNIRLP_tDriverContext *nNIRLP_tDriverContext_create (void);
void nNIRLP_tDriverContext_destroy (struct nNIRLP_tDriverContext *);

/* ------------------------------------------------------------------------------------------ */

/*
    nNIRLP_tPCIDevice
*/

struct nNIRLP_tPCIDevice 
{   
    struct list_head link;
    struct cdev cDev;
    struct pci_dev *pci_device;          /* linux pci device object */
#if LINUX_VERSION_CODE < KERNEL_VERSION(2,6,15)
    u32  bar[nNIRLP_kPciMaxNumberOfBARs]; /* pci device resources */
#else
    resource_size_t  bar[nNIRLP_kPciMaxNumberOfBARs]; /* pci device resources */
#endif
    u32 haveIrqHandler; /* agilliga: be sure only registered once */
    u32 haveIntr;
    spinlock_t sLock; /* agilliga: Using spinlocks for irq's */
    wait_queue_head_t wait; /* for pselect */
    struct fasync_struct *async_queue;
    void __iomem  *staticRegs; /* agilliga: same bar using ioremap, may just use one later once all is working */
  struct kfifo *chFifo[12];
};

/* constructor/destructor */

struct nNIRLP_tPCIDevice *nNIRLP_tPCIDevice_create (struct pci_dev *);
void nNIRLP_tPCIDevice_destroy (struct nNIRLP_tPCIDevice *);

struct nNIRLP_tDMA *nNIRLP_tPCIDevice_allocateDMA (struct nNIRLP_tPCIDevice *, size_t);
void nNIRLP_tPCIDevice_freeDMA (struct nNIRLP_tPCIDevice *, struct nNIRLP_tDMA *);

/*
   pci device detection callbacks - registered using pci_register_driver
*/

#if (LINUX_VERSION_CODE < KERNEL_VERSION(3,8,0))
static int __devinit nNIRLP_pciProbe (struct pci_dev *, const struct pci_device_id *);
static void __devexit nNIRLP_pciRemove (struct pci_dev *);
#else
static int nNIRLP_pciProbe (struct pci_dev *, const struct pci_device_id *);
static void nNIRLP_pciRemove (struct pci_dev *);
#endif

/* ------------------------------------------------------------------------------------------ */

/*
    proc file support
*/

int nNIRLP_mkProcEntries(void);
void nNIRLP_rmProcEntries(void);

#endif /* ___nirlpk_h___ */
