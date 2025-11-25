#ifndef __STARFABRIC_ARCH_H__
#define __STARFABRIC_ARCH_H__
/*
 * @STARGEN_COPYRIGHT@
 */
/*
 * @(#)$RCSfile: sgarch.h,v $ $Revision: 1.5 $ (STARGEN) $Date: 2004/07/08 22:01:21 $
 */
//#include <linux/config.h>

#define SF_PCIMEM_DOWNSTREAM(Addr) Addr
#define SF_PCIMEM_UPSTREAM(Addr) Addr

#define SF_PHANDLE_TO_VADDR(Handle)  ioremap_check(Handle)
#define SF_UNMAP_VADDR(Va)           iounmap(Va)

#define SF_INTERRUPT_CONNECT(Irq, Isr, Irq_Type, Name, Arg, Status) Status = request_irq(Irq, Isr, Irq_Type, Name, Arg)

#define SF_INTERRUPT_DISCONNECT(Irq, Arg, Status)  free_irq(Irq, Arg); Status = 0

#define SF_INTERRUPT_ENABLE(Irq, Status)
#define SF_INTERRUPT_DISABLE(Irq, Status)

#ifdef __powerpc__   /* big endian */
#define LLSB(x) ((x) & 0xff)
#define LNLSB(x) (((x) >> 8) & 0xff)
#define LNMSB(x) (((x) >> 16) & 0xff)
#define LMSB(x)  (((x) >> 24) & 0xff)
#define SF_BYTESWAP_WORD(x) ((LLSB(x) << 8) | (LNLSB(x)))
#define SF_BYTESWAP_DWORD(x) ((LLSB(x) << 24) | \
                     (LNLSB(x) << 16)| \
                     (LNMSB(x) << 8) | \
                     (LMSB(x)))
#else /* little endian */
#define SF_BYTESWAP_DWORD(Dword) Dword
#define SF_BYTESWAP_DWORD_ISR(Dword) Dword
#endif

/* Calsoft : pci_dma_sync_single() deprecated in 2.6 kernel */
#if LINUX_VERSION_CODE >= KERNEL_VERSION(2,6,0)
#define SF_SYNC_MEM_TO_IO(Dev, Mem_addr, Size, Direction) \
      pci_dma_sync_single_for_cpu(Dev, Mem_addr, Size, Direction)
#define SF_SYNC_IO_TO_MEM(Dev, Mem_addr, Size, Direction) \
      pci_dma_sync_single_for_device(Dev, Mem_addr, Size, Direction)
#else
#define SF_SYNC_MEM_TO_IO(Dev, Mem_addr, Size, Direction) \
      pci_dma_sync_single(Dev, Mem_addr, Size, Direction)
#endif

/* Destination channel params for host->PCI device (mem-mapped) BARS */
#define SG20XX_PCI_DEV_BAR_BASE_REGION 0x80000000UL	/* Start @2G boundary	*/
#define SG20XX_PCI_DEV_BAR_SIZE_REGION 0x40000000UL	/* 1G			*/

/*
 * if physical conn-handles are used
 */
/* #define SF_CONN_HANDLES_ARE_PHYSICAL 1 */



/*

 * Change the following defines if PCI accesses done differently
 * on a particular architecture.

#define INB	inb
#define INW	inw
#define INL	inl
#define OUTB	outb
#define OUTW	outw
#define OUTL	outl
 */
#define READB	readb
#define READW	readw
#define READL	readl
#define WRITEB	writeb
#define WRITEW	writew
#define WRITEL	writel



/*
 * HISTORY
 * $Log: sgarch.h,v $
 * Revision 1.5  2004/07/08 22:01:21  dutile
 * merge to 1.2.3 release
 *
 * Revision 1.3.2.1.2.2  2004/04/26 22:12:59  dutile
 * minor tweak to enable PPC Linux support
 *
 * Revision 1.4  2003/08/01 20:44:27  dutile
 * merge v1.2-almost-v1.2.1
 *
 * Revision 1.3.2.1.2.1  2003/07/21 20:28:40  dutile
 * change SF_MEM_TO_PCI_ADDRESS to SF_PCIMEM_DOWNSTREAM
 *
 * Revision 1.3.2.1  2003/05/23 19:08:11  dutile
 * change SF_PCI_TO_MEM_ADDRESS to SF_PCIMEM_UPSTREAM
 *
 * Revision 1.3  2002/08/15 21:33:51  dutile
 * Add SF_BYTESWAP_DWORD_ISR definition.
 *
 * Revision 1.2  2002/08/13 22:59:42  dutile
 * Added more defines, moved some from sg20xx.h, to make porting
 * to other OS env's easier.
 *
 * Revision 1.1  2002/08/08 20:21:13  dutile
 * New file to macro-ize & capture hw &/or sw architecture diffs.
 * -- an aid to porting to other OS's as well.
 *
 *
 * $EndLog$
 */
#endif  /* __STARFABRIC_ARCH_H__ */
