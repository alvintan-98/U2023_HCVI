/*
 *  include/ph_sts.h     --   PH Control status codes.
 * 
 *          -- needs include/status.h
 *
 *  Revision History
 *  ~~~~~~~~~~~~~~~~
 *  95-10-16    bnk     Added new SA Power status: PH_STATUS_SA_POWER_OFF
 *  10-29-92    blk     removed PH_AUTOMODE_SIO_IN_USE 
 *  05-05-92    ejg     Added PH_BAD_RS232_MODE_KEY
 *  04-15-92    ejg     Added PH_RS232_BAD_DPLX, PH_RS232_SIO_IN_USE,
 *                      PH_AUTOMODE_SIO_IN_USE
 *  04-04-91    AMM     Added PH_PROBER_DIED
 */

#define  PH_ADDRESS_ERROR          (PH_STS + 0x0001)
#define  PH_ADDRESS_ERROR_M        "Address error (intl/ph)"
#define  PH_SPUR_INT               (PH_STS + 0x0002)
#define  PH_SPUR_INT_M             "Spurious interrupt (intl/ph)"
#define  PH_BUS_ERROR              (PH_STS + 0x0003)
#define  PH_BUS_ERROR_M            "Bus error (intl/ph)"
#define  PH_BAD_OPCODE             (PH_STS + 0x0004)
#define  PH_BAD_OPCODE_M           "Bad opcode (intl/ph)"
#define  PH_BAD_COMMAND            (PH_STS + 0x0005)
#define  PH_BAD_COMMAND_M          "Bad command (intl/ph)"
#define  PH_DATA_NOT_ACCEPTED      (PH_STS + 0x0006)
#define  PH_DATA_NOT_ACCEPTED_M    "TC did not accept data (intl/ph)"
#define  PH_NO_OCS_INPUT           (PH_STS + 0x0007)
#define  PH_NO_OCS_INPUT_M         "No OCS input available (intl/ph)"
#define  PH_UNACK_ABORT            (PH_STS + 0x0008)
#define  PH_UNACK_ABORT_M          "OCS Abort unacknowledged (intl/ph)"
#define  PH_BAD_COOKIE             (PH_STS + 0x0009)
#define  PH_BAD_COOKIE_M           "Undefined cookie (intl/ph)"
#define  PH_HALT                   (PH_STS + 0x000a)
#define  PH_HALT_M                 "Halt from OCS (ltx/ocs)"
#define  PH_FLT_NOT_CLEARED        (PH_STS + 0x000b)
#define  PH_FLT_NOT_CLEARED_M      "Fault not cleared by TC (intl/ph)"
#define  PH_BAD_RS232_BPC          (PH_STS + 0x000c)
#define  PH_BAD_RS232_BPC_M        "Invalid rs232 bpc value (ltx/ph)"
#define  PH_BAD_RS232_STOP_BITS    (PH_STS + 0x000d)
#define  PH_BAD_RS232_STOP_BITS_M  "Invalid rs232 stop bit length (ltx/ph)"
#define  PH_BAD_RS232_BAUD_RATE    (PH_STS + 0x000e)
#define  PH_BAD_RS232_BAUD_RATE_M  "Invalid rs232 baud rate (ltx/ph)"
#define  PH_FAULTY_TH_SWITCH       (PH_STS + 0x000f)
#define  PH_FAULTY_TH_SWITCH_M     "Unknown power switch position (intl/ph)"
#define  PH_UNKNOWN_PORT_INT       (PH_STS + 0x0010)
#define  PH_UNKNOWN_PORT_INT_M     "Unknown port interrupt (intl/ph)"
#define  PH_RS232_T_TOUT           (PH_STS + 0x0011)
#define  PH_RS232_T_TOUT_M         "RS232 transmitter timeout (intl/ph)"
#define  PH_RS232_R_TOUT           (PH_STS + 0x0012)
#define  PH_RS232_R_TOUT_M         "RS232 receiver timeout (intl/ph)"
#define  PH_ILL_PROBER_PROMPT      (PH_STS + 0x0013)
#define  PH_ILL_PROBER_PROMPT_M    "Illegal Prober Prompt Code (intnl/phif)"
#define  PH_UNSUPP_PR_IF           (PH_STS + 0x0014)
#define  PH_UNSUPP_PR_IF_M         "Unsupported Prober/Handler Interface (intnl/phif)"
#define  PH_PROBER_DEAD            (PH_STS + 0x0015)
#define  PH_PROBER_DEAD_M          "Prober/Handler not responding (intnl/phif)"
#define  PH_BAD_PRB_RESPONSE       (PH_STS + 0x0016)                                    
#define  PH_BAD_PRB_RESPONSE_M     "Incorrect Response from Prober (intnl/phif)"
#define  PH_PRB_ERROR              (PH_STS + 0x0017)
#define  PH_PRB_ERROR_M            "Prober Error Condition Reported (intnl/phif)"
#define  PH_CONTROL_NOT_READY      (PH_STS + 0x0018)
#define  PH_CONTROL_NOT_READY_M    "PH Control Module Not Ready (intnl/ph comm)"
#define  PH_GETPOS_NOT_ENABLED     (PH_STS + 0x0019)
#define  PH_GETPOS_NOT_ENABLED_M   "Die Coord Request Not Enabled (intnl/phif)"
#define  PH_RS232_BAD_DPLX         (PH_STS + 0x001a)
#define  PH_RS232_BAD_DPLX_M       "Set duplex/loopback mode w/sio port closed (ltx/ph)"
#define  PH_RS232_SIO_IN_USE       (PH_STS + 0x001b)
#define  PH_RS232_SIO_IN_USE_M     "Opening Rs232 SIO port while in use (ltx/ph)"
#define  PH_BAD_RS232_MODE_KEY     (PH_STS + 0x001c)
#define  PH_BAD_RS232_MODE_KEY_M   "Set duplex/loopback mode with illegal key (ltx/ph)"
#define  PH_GPIB_TIMEOUT           (PH_STS + 0x001d)
#define  PH_GPIB_TIMEOUT_M         "PH GPIB timeout (intnl/ph)"
#define  PH_PROBER_DIED            (PH_STS + 0x0020)
#define  PH_PROBER_DIED_M          "Prober/Handler stopped responding (intnl/phif)"
#define  PH_STATUS_SA_POWER_OFF    (PH_STS + 0x0021)
#define  PH_STATUS_SA_POWER_OFF_M  "Socket Adapter Power is off (ltx/ph)"
#define  PH_AUTO_MODE_NOT_ENABLED  (PH_STS + 0x0022)
#define  PH_AUTO_MODE_NOT_ENABLED_M "Auto mode not enabled (intnl/phif)"


