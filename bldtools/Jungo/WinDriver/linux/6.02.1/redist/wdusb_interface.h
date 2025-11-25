#ifndef _WDUSB_INTERFACE_H_
#define _WDUSB_INTERFACE_H_

#if defined(__cplusplus)
    extern "C" {
#endif
#if defined(LINUX)
typedef struct semaphore *XEVENT;

#endif  

typedef struct _trans_t
{
    struct _trans_t *next;
    struct pipe_t *pipe;
    void *os_trans_ctx;
    BOOL is_halted;
    XEVENT halt_event;
} trans_t;

typedef struct pipe_t 
{
    HANDLE handle;
    trans_t *trans_list;
    os_spinlock_t trans_spinlock;
    UCHAR endpoint_address;
    UCHAR attributes;
    USHORT max_packet_size;  
} pipe_t;

DWORD Usb_device_attach(HANDLE os_dev_h, DWORD interface_num,
    DWORD configuration_value);

DWORD Usb_device_detach(HANDLE os_dev_h);

DWORD OS_register_devices(void **register_ctx, WDU_MATCH_TABLE *match_tables, 
    DWORD match_tabs_number, HANDLE file_handle);
DWORD OS_unregister_devices(void *register_handle);
DWORD OS_get_device_info(HANDLE os_dev_h, void *buf, 
    DWORD *buf_size, DWORD active_config, DWORD active_interface, 
    DWORD active_setting, BOOL is_kernelmode);
DWORD OS_set_interface(HANDLE os_dev_h, 
    WDU_ALTERNATE_SETTING **alt_setting_info, 
    DWORD interface_num, DWORD alternate_setting);
DWORD OS_open_pipe(HANDLE os_dev_h, 
    const WDU_ENDPOINT_DESCRIPTOR *endpoint_desc, pipe_t *pipe);
DWORD OS_close_device(HANDLE os_dev_h, pipe_t *pipes, DWORD pipes_number, 
    BOOL is_detach);
DWORD OS_reset_pipe(HANDLE os_dev_h, pipe_t *pipe);
DWORD OS_transfer(HANDLE os_dev_h, pipe_t *pipe, 
    HANDLE file_handle, DWORD is_read, DWORD options, PVOID buf, 
    DWORD bytes, DWORD *bytes_transferred, BYTE *setup_packet, DWORD timeout,
    PVOID ioctl_context);
DWORD OS_halt_transfer(void *os_trans_ctx);
BOOL OS_init();
void OS_uninit();

trans_t *create_transfer(pipe_t *pipe, void *OS_context);
void free_transfer(trans_t *trans);
const char *get_pipe_type(pipe_t *pipe);

HANDLE buf_init(void *buf_addr);
void *buf_malloc(HANDLE h, DWORD size);
void *buf_uninit(HANDLE h);

#ifdef __cplusplus
}
#endif

#endif

