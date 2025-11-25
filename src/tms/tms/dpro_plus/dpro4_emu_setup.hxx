/*
**  dpro4_emu_setup.hxx
**
**  Copyright 7/2002   LTX Corp
**
**  Created by Bryon Daly
**
*/

#ifndef DPRO4EMUSETUP_HXX
#define DPRO4EMUSETUP_HXX


#define DPRO4_DBG_SOCK     0x01
#define DPRO4_DBG_DISP     0x02
#define DPRO4_DBG_CAPT     0x04
#define DPRO4_DBG_PREP     0x08
#define DPRO4_DBG_CPM      0x10
#define DPRO4_DBG_SETUP    0x20
#define DPRO4_DBG_SEM      0x40

#define DPRO4_DBG_ALL_HW   (DPRO4_DBG_CAPT | DPRO4_DBG_CPM | DPRO4_DBG_SETUP | DPRO4_DBG_SEM)


#define DBG_DPRO4(x)       if (dpro4_debug_flag) { x; }
#define DBG_DPRO4_SOCK(x)  if (dpro4_debug_flag & DPRO4_DBG_SOCK) { x; }
#define DBG_DPRO4_DISP(x)  if (dpro4_debug_flag & DPRO4_DBG_DISP) { x; }
#define DBG_DPRO4_CAPT(x)  if (dpro4_debug_flag & DPRO4_DBG_CAPT) { x; }
#define DBG_DPRO4_PREP(x)  if (dpro4_debug_flag & DPRO4_DBG_PREP) { x; }
#define DBG_DPRO4_CPM(x)   if (dpro4_debug_flag & DPRO4_DBG_CPM) { x; }
#define DBG_DPRO4_SETUP(x) if (dpro4_debug_flag & DPRO4_DBG_SETUP) { x; }
#define DBG_DPRO4_SEM(x)   if (dpro4_debug_flag & DPRO4_DBG_SEM) { x; }


#define DPRO4MODESTR()  (DPRO4EmuMode ? "ON" : "OFF")

int read_dpro4_data(char *read_buf, LWORD size);
int flush_dpro4_data(LWORD size);
void flush_dpro4_data(void);
int write_dpro4_data(char *write_buf, LWORD size);
void send_error(const WORD reply, const WORD errcode);
void init_dpro4_state(void);
void set_io_blocking(int blocking);


extern LWORD dpro4_debug_flag;
extern boolean DPRO4EmuMode;  // set when dpro4 dpro driver connects to us
extern int dpro4_drv_fd;  // socket from dpro4 dpro driver


#endif /* DPRO4EMUSETUP_HXX */
