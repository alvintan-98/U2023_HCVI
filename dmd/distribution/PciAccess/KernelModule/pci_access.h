/*
 * Macros to help debugging
 */
#ifndef _PCI_ACCESS_H_
#define _PCI_ACCESS_H_
#undef PDEBUG             /* undef it, just in case */
//#define PCI_ACCESS_DEBUG 1
#ifdef PCI_ACCESS_DEBUG
#  ifdef __KERNEL__
     /* This one if debugging is on, and kernel space */
#    define PDEBUG(fmt, args...) printk( KERN_INFO "PCI_ACCESS: " fmt, ## args)
#  else
     /* This one for user space */
#    define PDEBUG(fmt, args...) fprintf(stderr, fmt, ## args)
#  endif
#else
#  define PDEBUG(fmt, args...) /* not debugging: nothing */
#endif

#undef PDEBUGG
#define PDEBUGG(fmt, args...) /* nothing: it's a placeholder */

struct allocNode {
	unsigned int exist; /* indicator for pid existence */
	pid_t pid;  /* process ID */
	DWORD dwBytes; /* the size of the allocation */
	void *pKernelAddr; /* allocate kernel memory pointer */
	dma_addr_t pPhysicalAddr;
}addrNode;

#endif /*_PCI_ACCESS_H_*/
