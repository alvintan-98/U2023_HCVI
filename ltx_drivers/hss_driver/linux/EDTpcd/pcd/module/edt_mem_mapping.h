

#ifndef EDT_MEM_MAPPING_H
#define EDT_MEM_MAPPING_H


typedef unsigned long kernel_addr_t;

typedef unsigned int bus_addr32_t; /* current PCI bus always 32 bit addresses */

#if !(defined(__APPLE__) || defined(VXWORKS))
typedef unsigned long user_addr_t;
#endif


typedef struct 
{
    bus_addr32_t busaddr;
    u_int count;
} EdtPCISg;

typedef struct
{

    unsigned long size;
    unsigned long user_addr;

    void   **page_pointers;  /* struct page addresses */

    void   **page_addresses; /* array of kernel addresses for pages */

    bus_addr32_t *dma_addresses; /* for kernel addresses */

    void   *vma;		/* hold vma for get_user_pages */

    unsigned long mapping_size;
    unsigned short npages; /* number of pages in user space */
    unsigned short offset;
    unsigned short sg_entries_needed;
    unsigned char user_mem;
    unsigned char own_pages;
    unsigned char is_mapped;
    unsigned char rw;
    unsigned char is_dma_mapped;
    
    void  *os_sglist; /* pointer to os-specific sglist */
    int   sglist_count; /* value returned by OS routine 
			   (may collapse sg list in Linux) */

    int pgsize;
    int sgsize;

    void *pci_dev;
    
} EdtMemMapping;


typedef struct {
#ifdef __APPLE__
    unsigned long addr ;
    unsigned long size ;
#else
    EdtPCISg *addr;
    EdtPCISg *allocated_addr; /* for swiotlb - addr may not be addressable */

    unsigned long physaddr;
    unsigned int size;
    unsigned int entries; /* size / sizeof(EdtPCISg) */
#endif
} EdtMemRange;

/* for the breakdown of	the sg list itself */
typedef struct
{
    u_int   m_Idx;		/* index of next long */
    u_int   m_Size;		/* number of valid longs, (entrys * 2) */
    u_int   is_adjusted;
    u_int   m_OwnSGMem;
    u_int   m_StoredSize;
    u_int   m_Adjusted;
    u_int   m_StoredEntrySize;
    u_int   m_AllocatedEntries;

#ifdef __linux__
    u_int *  m_List;
#else
    u_int  m_List[EDT_MAX_TODO*2];
#endif
    
    EdtMemRange  *  m_AllocatedList;

} sg_todo;


typedef int (*edt_user_function)(void *,void *, void *, u_int);


#endif
