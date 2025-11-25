/******************************************************************************************************
	extm_status_code_auto.h	-	auto-generated file containing status code declaration
	DO NOT modify this file!
*******************************************************************************************************/

#define LTX_EXTM_STS	0x7e000000
#define PS_TM_ID	55
#define PS_STS	(LTX_EXTM_STS + (PS_TM_ID << 12))

#define PS_FAULT_STS	(PS_STS + 1)
#define PS_FAULT_STS_M	"PS fault"

#define PS_OUT_OF_RANGE_STS	(PS_FAULT_STS + 1)
#define PS_OUT_OF_RANGE_STS_M	"PS data out of range"

#define PS_OUT_OF_MEMORY_STS	(PS_OUT_OF_RANGE_STS + 1)
#define PS_OUT_OF_MEMORY_STS_M	"PS memory allocation error, out of memory"

#define PS_ENUM_STS	(PS_OUT_OF_MEMORY_STS + 1)
#define PS_ENUM_STS_M	"PS enum element not found"

#define PS_NUM_PIN_CHAN_STS	(PS_ENUM_STS + 1)
#define PS_NUM_PIN_CHAN_STS_M	"PS array length less than number of pin/chan"

#define PS_FILE_OPEN_STS	(PS_NUM_PIN_CHAN_STS + 1)
#define PS_FILE_OPEN_STS_M	"PS cannot open file"

#define PS_READ_BUFFER_SIZE_STS	(PS_FILE_OPEN_STS + 1)
#define PS_READ_BUFFER_SIZE_STS_M	"PS in PUSH_END, actual read buffer size does not match the size given in PUSH_START"

#define PS_READ_BUFFER_ALIGNMENT_STS	(PS_READ_BUFFER_SIZE_STS + 1)
#define PS_READ_BUFFER_ALIGNMENT_STS_M	"PS alignment error in PUSH_<type> function calls"

#define PS_READ_STRING_SIZE_STS	(PS_READ_BUFFER_ALIGNMENT_STS + 1)
#define PS_READ_STRING_SIZE_STS_M	"PS error in PUSH_STRING_START,  str_size must be less than 256 and greater than 0"

#define PS_READ_STRING_STS	(PS_READ_STRING_SIZE_STS + 1)
#define PS_READ_STRING_STS_M	"PS error in PUSH_STRING,  either PUSH_STRING_START not called before or invalid pointer passed in"

#define PS_READ_POINTER_STS	(PS_READ_STRING_STS + 1)
#define PS_READ_POINTER_STS_M	"PS error in PUSH_BLOCK,  invalid pointer passed in"

#define PS_PIN_MAP_STS	(PS_READ_POINTER_STS + 1)
#define PS_PIN_MAP_STS_M	"PS error in PIN_MAP, pin not found"

#define PS_ARRAY_SIZE_STS	(PS_PIN_MAP_STS + 1)
#define PS_ARRAY_SIZE_STS_M	"PS array size mismatch with the size defined in STMT"

#define PS_NO_ACTIVE_SITE_STS	(PS_ARRAY_SIZE_STS + 1)
#define PS_NO_ACTIVE_SITE_STS_M	"PS no site is activated"

#define PS_SET_OUT_OF_RANGE_STS	(PS_NO_ACTIVE_SITE_STS + 1)
#define PS_SET_OUT_OF_RANGE_STS_M	"PS no channel or invalid channel in channel set"

#define PS_INVALID_PGID_STS        (PS_SET_OUT_OF_RANGE_STS + 1)
#define PS_INVALID_PGID_STS_M      "Invalid or missing pins"

#define PS_PIN_ARRAY_SIZE_MISMATCH_STS	     (PS_INVALID_PGID_STS + 1)
#define PS_PIN_ARRAY_SIZE_MISMATCH_STS_M     "Number of pins and array size mismatch"

#define PS_MAX_RESERVED_STS	PS_STS + 100


