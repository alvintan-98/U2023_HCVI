#ifndef __STARFABRIC_ARCH_H__
#define __STARFABRIC_ARCH_H__
/*
 *  This program is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU General Public License
 *  as published by the Free Software Foundation; either version 2
 *  of the License, or (at your option) any later version.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA  
 *  02111-1307, USA.
 */
/*
 * @(#)$RCSfile: sgarch.h,v $ $Revision: 1.3 $ (STARGEN) $Date: 2002/08/15 21:33:51 $
 */
#include <linux/config.h>

#define SF_MEM_TO_PCI_ADDRESS(Addr) Addr
#define SF_PCI_TO_MEM_ADDRESS(Addr) Addr

#define SF_PHANDLE_TO_VADDR(Handle)  ioremap_check(Handle)
#define SF_UNMAP_VADDR(Va)           iounmap(Va)

#define SF_INTERRUPT_CONNECT(Irq, Isr, Irq_Type, Name, Arg, Status) Status = request_irq(Irq, Isr, Irq_Type, Name, Arg)

#define SF_INTERRUPT_DISCONNECT(Irq, Arg, Status)  free_irq(Irq, Arg); Status = 0

#define SF_INTERRUPT_ENABLE(Irq, Status)
#define SF_INTERRUPT_DISABLE(Irq, Status)

#define SF_BYTESWAP_DWORD(Dword) Dword
#define SF_BYTESWAP_DWORD_ISR(Dword) Dword

#define SF_SYNC_MEM_TO_IO(Dev, Mem_addr, Size, Direction) \
      pci_dma_sync_single(Dev, Mem_addr, Size, Direction)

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
 */
#endif  /* __STARFABRIC_ARCH_H__ */
