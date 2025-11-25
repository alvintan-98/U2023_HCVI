/* 
 * Header file for WinDriver Linux.
 *
 * This file may be distributed only as part of the 
 * application you are distributing, and only if it 
 * significantly contributes to the functionality of your 
 * application. (see \windriver\docs\license.txt for details).
 *
 * Web site: http://www.jungo.com
 * Email:    support@jungo.com
 *
 * (C) Jungo 1999 - 2003
 */

#ifndef _LINUX_WRAPPERS_H_
#define _LINUX_WRAPPERS_H_

#include <linux/mm.h>
#include <asm/mman.h>
#include <linux/timer.h>

#if defined(__cplusplus)
    extern "C" {
#endif

typedef struct
{
    unsigned long phys; // Physical address of page.
    unsigned long size; // Size of page.
} LINUX_dma_page;     

typedef struct
{
    unsigned long bus_num;
    unsigned long devfn;
    unsigned long irq;
} LINUX_pnp_data;

typedef struct os_spinlock_t
{
    spinlock_t *spinlock;
    unsigned long flags;
}os_spinlock_t;

int LINUX_down_interruptible(struct semaphore * sem);
void LINUX_up(struct semaphore * sem);
struct semaphore * LINUX_create_mutex(void);
void LINUX_free_mutex(struct semaphore * sem);
void * LINUX_vmalloc(unsigned long size);
void LINUX_vfree(void * addr);
void *LINUX_kmalloc(unsigned int size, int dma);
void LINUX_kfree(void *addr);
void LINUX_copy_from_user(void * to, const void * from, unsigned long n);
void LINUX_copy_to_user(void * to, const void * from, unsigned long n);
void LINUX_MOD_INC_USE_COUNT(void);
void LINUX_MOD_DEC_USE_COUNT(void);
int LINUX_register_chrdev(unsigned int major, const char * name);
int LINUX_unregister_chrdev(unsigned int major, const char * name);
void LINUX_queue_task_bh_immediate(struct tq_struct *bh);
void LINUX_schedule_task(struct tq_struct *bh);
struct tq_struct *LINUX_bh_alloc(void (*routine)(void *), void *data);
int LINUX_request_irq(unsigned int irq,
               void (*handler)(int, void *, struct pt_regs *),
               unsigned long flags, 
               const char *device,
               void *dev_id);
void LINUX_free_irq(unsigned int irq, void *dev_id);
unsigned long LINUX_uvirt_to_phys(unsigned long adr);
unsigned long LINUX_kvirt_to_phys(unsigned long adr);
unsigned long LINUX_phys_to_virt(unsigned long adr);
unsigned long LINUX_uvirt_to_bus(unsigned long adr);
unsigned long LINUX_kvirt_to_bus(unsigned long adr);
unsigned long LINUX_phys_to_bus(unsigned long adr);
void * LINUX_ioremap (unsigned long offset, unsigned long size);
void LINUX_iounmap(void *addr);
unsigned long LINUX_do_mmap(struct file * file, unsigned long addr, unsigned long len,
    unsigned long prot, unsigned long flags, unsigned long off);
int LINUX_do_munmap(unsigned long addr, unsigned int len);
void LINUX_cli(void);
void LINUX_sti(void);
int LINUX_pcibios_present(void);
int LINUX_pcibios_read_config_byte (unsigned char bus, unsigned char dev_fn,
                  unsigned char where, unsigned char *val);
int LINUX_pcibios_read_config_word (unsigned char bus, unsigned char dev_fn,
                  unsigned char where, unsigned short *val);
int LINUX_pcibios_read_config_dword (unsigned char bus, unsigned char dev_fn,
                  unsigned char where, unsigned int *val);
int LINUX_pcibios_write_config_byte (unsigned char bus, unsigned char dev_fn,
                   unsigned char where, unsigned char val);
int LINUX_pcibios_write_config_word (unsigned char bus, unsigned char dev_fn,
                   unsigned char where, unsigned short val);
int LINUX_pcibios_write_config_dword (unsigned char bus, unsigned char dev_fn,
                   unsigned char where, unsigned int val);
void LINUX_udelay(unsigned long usecs);
void LINUX_schedule(void);

void LINUX_register_windriver_symboles();
void LINUX_register_symboles();
int WDlinuxOpen(struct inode *inode, struct file *filp);
int WDlinuxClose(struct inode *inode, struct file *filp);
int WDlinuxIoctl(struct inode *inode, struct file *filp, unsigned int cmd, unsigned long arg);
int init_module_cpp(void);
void cleanup_module_cpp(void);
unsigned int LINUX_need_copy_from_user(void);
struct semaphore * LINUX_create_semaphore(void);
void LINUX_free_semaphore(struct semaphore * sem);
unsigned int LINUX_MAP_NR(unsigned int addr);
unsigned long LINUX_jiffies();
long LINUX_get_time_in_sec();
void *LINUX_high_memory();
int LINUX_printk(const char *fmt, ...);
int LINUX_sprintf(char *buf, const char *fmt, ...);
int LINUX_vsprintf(char *buf, const char *fmt, va_list args);
void LINUX_mem_map_reserve(unsigned int p);
void LINUX_mem_map_unreserve(unsigned int p);
unsigned int LINUX_is_version_2_0(void);
void LINUX_add_timer(struct timer_list *timer);
void LINUX_init_timer(struct timer_list *timer);
void LINUX_del_timer(struct timer_list *timer);
int LINUX_build_sg_dma(LINUX_dma_page *page_list, size_t *pages, size_t size,
    void *buf, void **handle);
int LINUX_free_sg_dma(void *handle);
unsigned int LINUX_get_version(void);
void LINUX_spin_lock_init(os_spinlock_t *lock);
void LINUX_spin_lock_uninit(os_spinlock_t *lock);
void LINUX_spin_unlock_irq(os_spinlock_t *lock);
void LINUX_spin_lock_irq(os_spinlock_t *lock);
void LINUX_spin_unlock_irqrestore(os_spinlock_t *lock);
void LINUX_spin_lock_irqsave(os_spinlock_t *lock);
unsigned long LINUX_atomic_inc(atomic_t *val);
unsigned long LINUX_atomic_dec(atomic_t *val);
void LINUX_event_create(struct semaphore **event);
void LINUX_event_wait(struct semaphore **event);
void LINUX_event_set(struct semaphore **event);
void LINUX_event_destroy(struct semaphore **event);
void LINUX_flush_scheduled_tasks(void);

void LINUX_pci_set_master(unsigned char bus, unsigned char dev_fn);

unsigned char LINUX_inb(unsigned short port);
unsigned short LINUX_inw(unsigned short port);
unsigned int LINUX_inl(unsigned short port);
void LINUX_outb(unsigned char value, unsigned short port);
void LINUX_outw(unsigned short value, unsigned short port);
void LINUX_outl(unsigned int value, unsigned short port);
void LINUX_insb(unsigned short port, void * addr, unsigned long count);
void LINUX_insw(unsigned short port, void * addr, unsigned long count);
void LINUX_insl(unsigned short port, void * addr, unsigned long count);
void LINUX_insw(unsigned short port, void * addr, unsigned long count);
void LINUX_outsb(unsigned short port, const void * addr, unsigned long count);
void LINUX_outsw(unsigned short port, const void * addr, unsigned long count);
void LINUX_outsl(unsigned short port, const void * addr, unsigned long count);
char * LINUX_strcpy(char * dest,const char *src);
void * LINUX_memset(void *adrr ,int s, size_t count);
int LINUX_strncmp(const char * cs,const char * ct,size_t count);
int LINUX_strcmp(const char * cs,const char * ct);
char *LINUX_strcat(char * dest,const char * src);
void * LINUX_memcpy(void * to, const void * from, size_t n);
size_t LINUX_strlen(const char * s);
char *LINUX_strncpy(char *dest, const char *src, size_t count);

#if defined(__cplusplus)
    }
#endif
    
#endif //_LINUX_WRAPPERS_H_
