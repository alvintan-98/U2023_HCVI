/*
**  dpro4_emu_commands.hxx
**
**  Copyright 7/2002   LTX Corp
**
**  Created by Bryon Daly
**
*/

#ifndef DPRO4EMUCOMMANDS_HXX
#define DPRO4EMUCOMMANDS_HXX


#define DPRO4EMU_ON               0x0001    // turn on dpro4 emulation mode
#define DPRO4EMU_OFF              0x0002    // turn off dpro4 emulation mode
#define DPRO4EMU_INIT             0x0003    // initialize everything
#define DPRO4EMU_INIT_CHAN        0x0004    // initialize stuff on single channel
#define DPRO4EMU_CONNECT          0x0005    // connect chan
#define DPRO4EMU_CONNECT_R        0x0006    // connect reply
#define DPRO4EMU_DISCONNECT       0x0007    // disconnect chan
#define DPRO4EMU_DISCONNECT_R     0x0008    // disconnect reply
#define DPRO4EMU_SET              0x0009    // set capt/host mode, etc
#define DPRO4EMU_SET_R            0x000A    // set reply
#define DPRO4EMU_SETUP_HW         0x000B    // forces setup of actual dpro hw
#define DPRO4EMU_READ             0x000C    // read data request
#define DPRO4EMU_DATA_RETURN      0x000D    // requested data follows
#define DPRO4EMU_WAIT             0x000E    // wait for capture
#define DPRO4EMU_WAIT_DONE        0x000F    // capture complete
#define DPRO4EMU_WAIT_TIMEOUT     0x0010    // capture timed out
#define DPRO4EMU_ERROR_STS        0x0011    // capture complete
#define DPRO4EMU_XFER             0x0012    // big block data write for benchmarking (unused)
#define DPRO4EMU_AREYOUDONE       0x0013    // check to make sure that we're done
#define DPRO4EMU_READY            0x0014    // emu side is ready for next command
#define DPRO4EMU_CAPT_COUNT_Q     0x0015    // query current capture queue count
#define DPRO4EMU_CAPT_COUNT_R     0x0016    // returned capture queue count value
#define DPRO4EMU_SET_STS_Q        0x0017    // query set status info (mode, ws, ori)
#define DPRO4EMU_SET_STS_R        0x0018    // returned set status info
#define DPRO4EMU_CONN_PIN_Q       0x0019    // query pin connections
#define DPRO4EMU_CONN_PIN_R       0x001A    // returned pin connections
#define DPRO4EMU_DATA_SZ_Q        0x001B    // query size of first capture avail to be read back
#define DPRO4EMU_DATA_SZ_R        0x001C    // returned capture size

#define DPRO4EMU_MAX_CMD          0x001C    // highest cmd val so we can range check


// error status codes for dpro4 emulator
// unfortunately, we can't direct use the open platform mechanism, because the
// dpro driver (and its corresponding status headers) is not guaranteed to be
// built until before the dpro_lite would need to use it.  So we use separate
// codes here, which the dpro driver will translate to open platform fault
// codes.  So any new codes added here must have an equivalent code in dpro.sdf,
// and a case to convert it in lite_err_msg()
// also note these numbers start much higher than the commands, to avoid
// potential confusion
#define DPRO4EMU_ERR_OK               0x0000  // sts OK - this is not sent to dpro driver
#define DPRO4EMU_ERR_MEM_FAIL         0x1001  // memory alloc error
#define DPRO4EMU_ERR_INVALID_CHAN     0x1002  // bad dpro_lite channel
#define DPRO4EMU_ERR_INVALID_PINS     0x1003  // invalid digital pin list
#define DPRO4EMU_ERR_CAPT_OVFL        0x1004  // exceded allowed number of captures on capt queue
#define DPRO4EMU_ERR_DATA_OVFL        0x1005  // data overflow on capture queue
#define DPRO4EMU_ERR_BAD_CMD          0x1006  // invalid command to dpro_lite
#define DPRO4EMU_ERR_CHAN_NOT_LOC     0x1007  // channel not on that dpro
#define DPRO4EMU_ERR_READ_SOCK_FAIL   0x1008  // failure reading socket
#define DPRO4EMU_ERR_WRITE_SOCK_FAIL  0x1009  // failure writing socket
#define DPRO4EMU_ERR_INV_CAPT_MODE    0x100A  // invalid capture mode specified
#define DPRO4EMU_ERR_INV_WORD_SIZE    0x100B  // invalid word size specified
#define DPRO4EMU_ERR_INV_ORIENT       0x100C  // invalid orientation specified
#define DPRO4EMU_ERR_INTERN_ERROR     0x100D  // internal error or some sort
#define DPRO4EMU_ERR_3GL_MODE         0x100E  // not in dpro4 compatibility mode
#define DPRO4EMU_ERR_LITE_NO_HISTO    0x100F  // Histogramming not supported in lite emu


#endif /* DPRO4EMUCOMMANDS_HXX */
