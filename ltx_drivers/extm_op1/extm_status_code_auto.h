/******************************************************************************************************
	extm_status_code_auto.h	-	auto-generated file containing status code declaration
	DO NOT modify this file!
*******************************************************************************************************/

#define LTX_EXTM_STS	0x7e000000
#define EXTM_OP1_TM_ID	49
#define EXTM_OP1_STS	(LTX_EXTM_STS + (EXTM_OP1_TM_ID << 12))

#define EXTM_OP1_FAULT_STS	(EXTM_OP1_STS + 1)
#define EXTM_OP1_FAULT_STS_M	"EXTM_OP1 fault"

#define EXTM_OP1_OUT_OF_RANGE_STS	(EXTM_OP1_FAULT_STS + 1)
#define EXTM_OP1_OUT_OF_RANGE_STS_M	"EXTM_OP1 data out of range"

#define EXTM_OP1_OUT_OF_MEMORY_STS	(EXTM_OP1_OUT_OF_RANGE_STS + 1)
#define EXTM_OP1_OUT_OF_MEMORY_STS_M	"EXTM_OP1 memory allocation error, out of memory"

#define EXTM_OP1_ENUM_STS	(EXTM_OP1_OUT_OF_MEMORY_STS + 1)
#define EXTM_OP1_ENUM_STS_M	"EXTM_OP1 enum element not found"

#define EXTM_OP1_NUM_PIN_CHAN_STS	(EXTM_OP1_ENUM_STS + 1)
#define EXTM_OP1_NUM_PIN_CHAN_STS_M	"EXTM_OP1 array length less than number of pin/chan"

#define EXTM_OP1_FILE_OPEN_STS	(EXTM_OP1_NUM_PIN_CHAN_STS + 1)
#define EXTM_OP1_FILE_OPEN_STS_M	"EXTM_OP1 cannot open file"

#define EXTM_OP1_READ_BUFFER_SIZE_STS	(EXTM_OP1_FILE_OPEN_STS + 1)
#define EXTM_OP1_READ_BUFFER_SIZE_STS_M	"EXTM_OP1 in PUSH_END, actual read buffer size does not match the size given in PUSH_START"

#define EXTM_OP1_READ_BUFFER_ALIGNMENT_STS	(EXTM_OP1_READ_BUFFER_SIZE_STS + 1)
#define EXTM_OP1_READ_BUFFER_ALIGNMENT_STS_M	"EXTM_OP1 alignment error in PUSH_<type> function calls"

#define EXTM_OP1_READ_STRING_SIZE_STS	(EXTM_OP1_READ_BUFFER_ALIGNMENT_STS + 1)
#define EXTM_OP1_READ_STRING_SIZE_STS_M	"EXTM_OP1 error in PUSH_STRING_START,  str_size must be less than 256 and greater than 0"

#define EXTM_OP1_READ_STRING_STS	(EXTM_OP1_READ_STRING_SIZE_STS + 1)
#define EXTM_OP1_READ_STRING_STS_M	"EXTM_OP1 error in PUSH_STRING,  either PUSH_STRING_START not called before or invalid pointer passed in"

#define EXTM_OP1_READ_POINTER_STS	(EXTM_OP1_READ_STRING_STS + 1)
#define EXTM_OP1_READ_POINTER_STS_M	"EXTM_OP1 error in PUSH_BLOCK,  invalid pointer passed in"

#define EXTM_OP1_PIN_MAP_STS	(EXTM_OP1_READ_POINTER_STS + 1)
#define EXTM_OP1_PIN_MAP_STS_M	"EXTM_OP1 error in PIN_MAP, pin not found"

#define EXTM_OP1_ARRAY_SIZE_STS	(EXTM_OP1_PIN_MAP_STS + 1)
#define EXTM_OP1_ARRAY_SIZE_STS_M	"EXTM_OP1 array size mismatch with the size defined in STMT"

#define EXTM_OP1_MAX_RESERVED_STS	EXTM_OP1_STS + 100


#define EXTM_OP1_IMAX_RANGE_STS	(EXTM_OP1_MAX_RESERVED_STS + 1)
#define EXTM_OP1_IMAX_RANGE_STS_M	"imax out of range"

#define EXTM_OP1_FV_RANGE_STS	(EXTM_OP1_IMAX_RANGE_STS + 1)
#define EXTM_OP1_FV_RANGE_STS_M	"force voltage out of range"

