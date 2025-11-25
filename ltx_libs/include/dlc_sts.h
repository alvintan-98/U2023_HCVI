/* 
 *  dlc_sts.h  --  status codes for new dlog subsystem 
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 * 
 *  97-02-05    sherryl spr 9531 - added DLC_SUMMARY_CALC_ERROR and DLC_NAN_DETECTED
 *  24-Oct-91   sherryl added DLC_UNEXPECTED_EOF error
 *  29-Mar-91   JHP     Created 
 */

#define DLC_UNEXPECTED_REC          (DLC_STS + 0x0001)
#define DLC_UNEXPECTED_REC_M        "Unexpected record type encountered (ltx/dlog)"     
#define DLC_BAD_SIGNATURE           (DLC_STS + 0x0002) 
#define DLC_BAD_SIGNATURE_M         "Bad dlog signature (ltx/dlog)" 
#define DLC_BAD_VERSION             (DLC_STS + 0x0003) 
#define DLC_BAD_VERSION_M           "Unsupported dlog version (ltx/dlog)" 
#define DLC_BAD_FORMAT              (DLC_STS + 0x0004) 
#define DLC_BAD_FORMAT_M            "Unsupported dlog format (ltx/dlog)" 
#define DLC_BAD_CONVERSION          (DLC_STS + 0x0005) 
#define DLC_BAD_CONVERSION_M        "Invalid dlog value conversion (ltx/dlog)"
#define DLC_UNEXPECTED_EOF          (DLC_STS + 0x0006)
#define DLC_UNEXPECTED_EOF_M        "Unexpected end of file encountered (ltx/dlog)"     
#define DLC_NO_TESTER               (DLC_STS + 0x0007)
#define DLC_NO_TESTER_M             "Tester directory not found. (ltx/dlog)"     
#define DLC_NO_HEAD                 (DLC_STS + 0x0008)
#define DLC_NO_HEAD_M               "Illegal head number. (ltx/dlog)"     
#define DLC_NOT_UP                  (DLC_STS + 0x0009)
#define DLC_NOT_UP_M                "Requested tester not up. (ltx/dlog)"     
#define DLC_SUMMARY_CALC_ERROR      (DLC_STS + 0x000A)
#define DLC_SUMMARY_CALC_ERROR_M    "Error calculating summary, due to bad dlog value. (ltx/dlog)"
#define DLC_NAN_DETECTED            (DLC_STS + 0x000B)
#define DLC_NAN_DETECTED_M          "Float value that is not a number detected. (ltx/dlog)"     

