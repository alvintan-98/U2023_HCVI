
#ifndef WAVE_CON_H
#define WAVE_CON_H

#ifndef __cplusplus

/*
extern bool_t svc_sendreply();
extern bool_t xdr_pointer();
extern bool_t xdr_array();
*/

#endif

extern int      wave_errno;

#ifndef __cplusplus

extern char    *wc_perror();

#else

extern char    *wc_perror(char*);

#endif

#define E_SYSTEM_ERROR 1
#define E_CLIENT_LIMIT 2
#define E_SERVER_LIMIT 3
#define E_USER_MISMATCH 4
#define E_UNKNOWN_HOST 5
#define E_INVALID_HEAD 6
#define E_CANT_CONNECT 7
#define E_SERVER_DIED 8
#define E_MEMORY_ERROR 9
#define E_NO_ENTRY 10
#define E_NO_ACCESS 11
#define E_NO_LOCK 12
#define E_UNKNOWN_PIN 13
#define E_WDB_WARNING 14
#define E_WDB_ERROR 15
#define E_PARAM_ERROR 16
#define E_TDOMAIN_ERROR 17
#define CB_NOP 0
#define CB_CHANGES 1
#define CB_RECONNECT 2
#define CB_LONG_OP 3
#define CB_LONG_OP_ERRORS 4
#define CB_LONG_OP_CANCEL 5
#define CB_UNKNOWN 255
#define ANY_CHANGE 0
#define WAVEFORM_CHANGE 1
#define ADD_WAVEFORM 2
#define DELETE_WAVEFORM 3
#define FCONTEXT_CHANGE 4
#define SCOPE_CHANGE 5
#define LONG_OP_DONE 6
#define SHMOO_CHANGE 7
#define MARGIN_CHANGE 8
#define RPI_CF_PIN_NAME 1000
#define RPI_CF_PIN_IO_TYPE 1001
#define RPI_CF_PIN_SCAN_TYPE 1002
#define RPI_CF_PIN_CHANNEL 1003
#define RPI_CF_PIN_SITE 1004
#define RPI_CF_PINLIST_NAME 1005
#define RPI_CF_FORCE_FMT 1006
#define RPI_CF_FORCE_RISE 1007
#define RPI_CF_FORCE_FALL 1008
#define RPI_CF_INHIBIT_FMT 1009
#define RPI_CF_INHIBIT_START 1010
#define RPI_CF_INHIBIT_STOP 1011
#define RPI_CF_STROBE_FMT 1012
#define RPI_CF_STROBE_START 1013
#define RPI_CF_STROBE_STOP 1014
#define RPI_CF_CYCLE 1015
#define RPI_CF_RAIL 1016
#define RPI_CF_RAIL_VH 1017
#define RPI_CF_RAIL_VL 1018
#define RPI_CF_COMPARATOR_VH 1019
#define RPI_CF_COMPARATOR_VL 1020
#define RPI_CF_LOAD_MODE 1021
#define RPI_CF_LOAD_VOLT_PULLUP 1022
#define RPI_CF_LOAD_VOLT_PULLDOWN 1023
#define RPI_CF_LOAD_CURR_PULLUP 1024
#define RPI_CF_LOAD_CURR_PULLDOWN 1025
#define RPI_CF_CLAMP_PULL_UP 1026
#define RPI_CF_CLAMP_PULL_DOWN 1027
#define RPI_CF_POWER_VOLT 1028
#define RPI_CF_POWER_CURRENT 1029
#define RPI_CF_SPEC 1030
#define RPI_CF_SCAN 1031
#define RPI_CF_RUN 1032
#define RPI_CF_PATTERN 1033
#define RPI_CF_SUPERCLK_CYCLE 1034
#define RPI_CF_SUPERCLK_SKEW 1035
#define RPI_CF_SUPERCLK_SKEW_MODE 1036
#define RPI_CF_SUPERCLK_RUN_MODE 1037
#define RPI_CF_MST_PASS_GATE 1038
#define RPI_CF_AWG_CYCLE_SRC 1039
#define RPI_CF_AWG_STATUS 1040
#define RPI_CF_AWG_OUTPUT 1041
#define RPI_CF_AWG_FILTER 1042
#define RPI_CF_AWG_AMPLITUDE 1043
#define RPI_CF_AWG_OFFSET 1044
#define RPI_CF_AWG_MODULATION 1045
#define RPI_CF_AWG_UPIN 1046
#define RPI_CF_AWG_TRIG_SRC 1047
#define RPI_CF_AWG_TRIG_MODE 1048
#define RPI_CF_AWG_QUAL_SRC 1049
#define RPI_CF_AWG_QUAL_MODE 1050
#define RPI_CF_AWG_ADV_TRIG_SRC 1051
#define RPI_CF_AWG_ADV_QUAL_SRC 1052
#define RPI_CF_AWG_ADV_TRIG_MODE 1053
#define RPI_CF_AWG_PIN_TRIGGER 1054
#define RPI_CF_FTEST 1055
#define RPI_CF_DCP_ERROR_ENABLE 1056
#define RPI_CF_DCP_UPIN_EXPECT 1057
#define RPI_CF_DCP_ERROR_MASK 1058
#define RPI_CF_DCP_UPIN_ERROR_STAT 1059
#define RPI_CF_DCP_HI_COMPARE 1060
#define RPI_CF_DCP_LO_COMPARE 1061
#define RPI_CF_DCP_UPIN_CONNECT 1062
#define RPI_CF_DCP_UPIN_THRESHOLD 1063
#define RPI_CF_DCP_DUTCLK_SRC 1064
#define RPI_CF_DCP_DUTCLK_LODRIVE 1065
#define RPI_CF_DCP_DUTCLK_HIDRIVE 1066
#define RPI_CF_DCP_TRIG_SRC 1067
#define RPI_CF_DCP_TRIG_MODE 1068
#define RPI_CF_DCP_QUAL_SRC 1069
#define RPI_CF_DCP_QUAL_MODE 1070
#define RPI_CF_DCP_CAP_CLK_SRC 1071
#define RPI_CF_DCP_CAP_CLK_DELAY 1072
#define RPI_CF_DCP_CAP_STROBE_SRC 1073
#define RPI_CF_CP_SAMPLE_COUNT 1074
#define RPI_CF_CP_CAPTURE_ADDR 1075
#define RPI_CF_PIN 1076
#define RPI_CF_PINLIST 1077
#define RPI_CF_FORCE_TIMING 1078
#define RPI_CF_INHIBIT_TIMING 1079
#define RPI_CF_STROBE_TIMING 1080
#define RPI_CF_TIME_CYCLE 1081
#define RPI_CF_RAIL_VOLTAGE 1082
#define RPI_CF_COMPARATOR 1083
#define RPI_CF_POWERSUPPLY 1084
#define RPI_CF_VOLTAGE 1085
#define RPI_CF_SUPERCLK 1086
#define RPI_CF_AWG_TRIGGER 1087
#define RPI_CF_AWG_ADVANCE 1088
#define RPI_CF_DCP_TRIGGER 1089
#define RPI_CF_DCP_ERROR_SETUP 1090
#define RPI_CF_SET 1091
#define RPI_CF_START_VECTOR 1092
#define RPI_CF_STOP_VECTOR 1093
#define RPI_CF_SPF_MEMORY 1094
#define RPI_CF_FTEST_MODE 1095
#define RPI_CF_AWG_LOAD 1096
#define RPI_CF_ACP_ENABLE 1097
#define RPI_CF_ACP_RANGE 1098
#define RPI_CF_ACP_BANDWIDTH 1099
#define RPI_CF_ACP_OFFSET 1100
#define RPI_CF_ACP_UPIN_CONNECT 1101
#define RPI_CF_ACP_UPIN_COMPARE 1102
#define RPI_CF_ACP_CHAN_TRIG 1103
#define RPI_CF_ACP_CHAN_TRIG_LEVEL 1104
#define RPI_CF_ACP_TRIG_SRC 1105
#define RPI_CF_ACP_TRIG_MODE 1106
#define RPI_CF_ACP_QUAL_SRC 1107
#define RPI_CF_ACP_QUAL_MODE 1108
#define RPI_CF_ACP_STRB_CLK_SRC 1109
#define RPI_CF_ACP_STRB_SKEW_SRC 1110
#define RPI_CF_ACP_PIN_TRIG_SRC 1111
#define RPI_CF_ACP_CHAN_SETUP 1112
#define RPI_CF_ACP_TRIGGER 1113
#define RPI_CF_ACP_CAP_STRB_SRC 1114
#define RPI_CF_CYCLE_SM1 1115
#define RPI_CF_CYCLE_SM2 1116
#define RPI_CF_CYCLE_SM3 1117
#define RPI_CF_CYCLE_SM4 1118
#define RPI_CF_CYCLE_SM5 1119
#define RPI_CF_CYCLE_SM6 1120
#define RPI_CF_CYCLE_SM7 1121
#define RPI_CF_CYCLE_SM8 1122
#define RPI_CF_IO_RELAY 1123
#define RPI_CF_PMU_RELAY 1124
#define RPI_CF_GENERIC 1125
#define RPI_CF_CLEAR 1126
#define RPI_CF_IFAIL 1127
#define RPI_CF_DATALOG_MAX_ERROR 1128
#define RPI_CF_PATREF 1129
#define RPI_CF_SCOPE 1130
#define RPI_CF_LOAD_RELAY 1131
#define RPI_CF_CLAMP_PULL_CENTER 1132
#define RPI_CF_SITE_MASK 1133
#define RPI_CF_LOT_NUMBER 1134
#define RPI_CF_SERIAL_NUMBER 1135
#define RPI_CF_TEST_NAME 1136
#define RPI_CF_SHMOO_CALLBACK 1137
#define FATAL_OS 0x80000000
#define FATAL_PRIM 0x40000000
#define FATAL_ELEM 0x20000000
#define FATAL_WDB 0x10000000
#define FATAL_DATA 0x08000000
#define WARN_OS 0x00800000
#define WARN_PRIM 0x00400000
#define WARN_ELEM 0x00200000
#define WARN_WDB 0x00100000
#define WARN_DATA 0x00080000
#define FATAL_MASK 0xFF000000
#define WARN_MASK 0x00FF0000
#define RES_WAVEFORM 1
#define RES_RESOURCE 2
#define MK_TEXT_DATA 1
#define MK_INT_DATA 2
#define MK_DBL_DATA 3

struct WAVEFORM_MSG {
	int asize;
	int type;
	int flags;
	struct {
		u_int lptr_len;
		int *lptr_val;
	} lptr;
	struct {
		u_int dptr_len;
		double *dptr_val;
	} dptr;
	char *name;
	char *xunits;
	char *yunits;
	char *phunits;
	double xscale;
	double xoffset;
};
typedef struct WAVEFORM_MSG WAVEFORM_MSG;
BOOL WINAPI xdr_WAVEFORM_MSG(XDR *,WAVEFORM_MSG *);


struct RESOURCE {
	char *name;
	int type;
};
typedef struct RESOURCE RESOURCE;
BOOL WINAPI xdr_RESOURCE(XDR *,RESOURCE *);


struct MK_DATA_MSG {
	int type;
	union {
		double mk_dbl;
		int mk_int;
		char *mk_text;
	} MK_DATA_MSG_u;
};
typedef struct MK_DATA_MSG MK_DATA_MSG;
BOOL WINAPI xdr_MK_DATA_MSG(XDR *,MK_DATA_MSG *);


struct MK_DATA_NODE_MSG {
	MK_DATA_MSG data;
	struct MK_DATA_NODE_MSG *next;
	char *label;
};
typedef struct MK_DATA_NODE_MSG MK_DATA_NODE_MSG;
BOOL WINAPI xdr_MK_DATA_NODE_MSG(XDR *,MK_DATA_NODE_MSG *);


struct MK_NODE_MSG {
	double xCoord;
	double yCoord;
	int *prev;
	struct MK_NODE_MSG *next;
	MK_DATA_NODE_MSG *data;
	char *label;
	int type;
};
typedef struct MK_NODE_MSG MK_NODE_MSG;
BOOL WINAPI xdr_MK_NODE_MSG(XDR *,MK_NODE_MSG *);


struct MK_TYPE_LIST_MSG {
	struct MK_TYPE_LIST_MSG *next;
	char *marker_type;
};
typedef struct MK_TYPE_LIST_MSG MK_TYPE_LIST_MSG;
BOOL WINAPI xdr_MK_TYPE_LIST_MSG(XDR *,MK_TYPE_LIST_MSG *);


struct MARKER_MSG {
	MK_NODE_MSG *root;
	MK_TYPE_LIST_MSG *typeRoot;
	int maxSize;
	int currSize;
};
typedef struct MARKER_MSG MARKER_MSG;
BOOL WINAPI xdr_MARKER_MSG(XDR *,MARKER_MSG *);


struct COMBINED_READ_MSG {
	WAVEFORM_MSG waveform;
	MARKER_MSG marker;
};
typedef struct COMBINED_READ_MSG COMBINED_READ_MSG;
BOOL WINAPI xdr_COMBINED_READ_MSG(XDR *,COMBINED_READ_MSG *);


struct OPEN_MSG {
	char *client_host_name;
	char *client_prog_name;
	char *client_user_name;
	int client_proc_id;
	int client_notify_port;
	int client_reconnect_port;
	int debug_flag;
	int trace_flag;
};
typedef struct OPEN_MSG OPEN_MSG;
BOOL WINAPI xdr_OPEN_MSG(XDR *,OPEN_MSG *);


struct READ_MSG {
	char *path_name;
};
typedef struct READ_MSG READ_MSG;
BOOL WINAPI xdr_READ_MSG(XDR *,READ_MSG *);


struct read_result {
	int errnum;
	union {
		COMBINED_READ_MSG combined;
	} read_result_u;
};
typedef struct read_result read_result;
BOOL WINAPI xdr_read_result(XDR *,read_result *);


struct resource_result {
	int errnum;
	union {
		struct {
			u_int resource_list_len;
			RESOURCE *resource_list_val;
		} resource_list;
	} resource_result_u;
};
typedef struct resource_result resource_result;
BOOL WINAPI xdr_resource_result(XDR *,resource_result *);


struct WRITE_MSG {
	char *path_name;
	WAVEFORM_MSG waveform;
};
typedef struct WRITE_MSG WRITE_MSG;
BOOL WINAPI xdr_WRITE_MSG(XDR *,WRITE_MSG *);


struct CHANGE_MSG {
	int type;
	char *waveform_path;
	struct CHANGE_MSG *next;
};
typedef struct CHANGE_MSG CHANGE_MSG;
BOOL WINAPI xdr_CHANGE_MSG(XDR *,CHANGE_MSG *);


struct changes_result {
	int errnum;
	union {
		CHANGE_MSG *changes;
	} changes_result_u;
};
typedef struct changes_result changes_result;
BOOL WINAPI xdr_changes_result(XDR *,changes_result *);


struct void_res {
	int errnum;
	union {
		int unused;
	} void_res_u;
};
typedef struct void_res void_res;
BOOL WINAPI xdr_void_res(XDR *,void_res *);


struct int_res {
	int errnum;
	union {
		int value;
	} int_res_u;
};
typedef struct int_res int_res;
BOOL WINAPI xdr_int_res(XDR *,int_res *);


struct uint_res {
	int errnum;
	union {
		u_int value;
	} uint_res_u;
};
typedef struct uint_res uint_res;
BOOL WINAPI xdr_uint_res(XDR *,uint_res *);


struct bool_res {
	int errnum;
	union {
		int value;
	} bool_res_u;
};
typedef struct bool_res bool_res;
BOOL WINAPI xdr_bool_res(XDR *,bool_res *);


struct string_res {
	int errnum;
	union {
		char *name;
	} string_res_u;
};
typedef struct string_res string_res;
BOOL WINAPI xdr_string_res(XDR *,string_res *);


struct char_block_res {
	int errnum;
	union {
		struct {
			u_int block_len;
			char *block_val;
		} block;
	} char_block_res_u;
};
typedef struct char_block_res char_block_res;
BOOL WINAPI xdr_char_block_res(XDR *,char_block_res *);


struct uint_block_res {
	int errnum;
	union {
		struct {
			u_int block_len;
			u_int *block_val;
		} block;
	} uint_block_res_u;
};
typedef struct uint_block_res uint_block_res;
BOOL WINAPI xdr_uint_block_res(XDR *,uint_block_res *);


struct addr_range_msg {
	char *name;
	int start_addr;
	int stop_addr;
	int table_idx;
};
typedef struct addr_range_msg addr_range_msg;
BOOL WINAPI xdr_addr_range_msg(XDR *,addr_range_msg *);


struct addr_res {
	int errnum;
	union {
		addr_range_msg res;
	} addr_res_u;
};
typedef struct addr_res addr_res;
BOOL WINAPI xdr_addr_res(XDR *,addr_res *);


struct pinlist_msg {
	char *name;
	int table_idx;
};
typedef struct pinlist_msg pinlist_msg;
BOOL WINAPI xdr_pinlist_msg(XDR *,pinlist_msg *);


struct pinlist_res {
	int errnum;
	union {
		pinlist_msg res;
	} pinlist_res_u;
};
typedef struct pinlist_res pinlist_res;
BOOL WINAPI xdr_pinlist_res(XDR *,pinlist_res *);


struct connected_msg {
	char *host_name;
	int pid;
};
typedef struct connected_msg connected_msg;
BOOL WINAPI xdr_connected_msg(XDR *,connected_msg *);


struct scope_msg {
	int flags;
	int ref;
	int link;
	int cycles;
	int pts;
	int autoOn;
	char *name;
	char *pins;
	double val;
	double start;
	double stop;
	double samp;
	double vmin;
	double vmax;
	double vreso;
};
typedef struct scope_msg scope_msg;
BOOL WINAPI xdr_scope_msg(XDR *,scope_msg *);


struct scope_result {
	int errnum;
	union {
		scope_msg *changes;
	} scope_result_u;
};
typedef struct scope_result scope_result;
BOOL WINAPI xdr_scope_result(XDR *,scope_result *);

#define RPI_searchForward 0
#define RPI_searchBackward 1
#define RPI_searchUnknown 2

typedef u_int Pin_dir;
BOOL WINAPI xdr_Pin_dir(XDR *,Pin_dir *);

#define RPI_dirUnknown 0
#define RPI_dirIn 1
#define RPI_dirOut 2
#define RPI_dirInout 3

typedef u_int RPILoop_type;
BOOL WINAPI xdr_RPILoop_type(XDR *,RPILoop_type *);

#define RPI_noLoop 0x0
#define RPI_loop 0x1
#define RPI_loopPass 0x2
#define RPI_loopAdvance 0x4
#define RPI_repeat 0x8

struct RPI_GET_ATTR_RQST {
	u_int site;
	struct {
		u_int pinId_list_len;
		u_int *pinId_list_val;
	} pinId_list;
	u_int start_vector;
	u_int stop_vector;
};
typedef struct RPI_GET_ATTR_RQST RPI_GET_ATTR_RQST;
BOOL WINAPI xdr_RPI_GET_ATTR_RQST(XDR *,RPI_GET_ATTR_RQST *);


struct RPI_VOID_RPLY {
	u_int nothing;
};
typedef struct RPI_VOID_RPLY RPI_VOID_RPLY;
BOOL WINAPI xdr_RPI_VOID_RPLY(XDR *,RPI_VOID_RPLY *);


struct rpi_void_rply_res {
	int errnum;
	union {
		RPI_VOID_RPLY value;
	} rpi_void_rply_res_u;
};
typedef struct rpi_void_rply_res rpi_void_rply_res;
BOOL WINAPI xdr_rpi_void_rply_res(XDR *,rpi_void_rply_res *);


struct RPI_UINT_RECT_RPLY {
	u_int rows;
	u_int cols;
	struct {
		u_int attr_list_len;
		u_int *attr_list_val;
	} attr_list;
};
typedef struct RPI_UINT_RECT_RPLY RPI_UINT_RECT_RPLY;
BOOL WINAPI xdr_RPI_UINT_RECT_RPLY(XDR *,RPI_UINT_RECT_RPLY *);


struct rpi_uint_rect_rply_res {
	int errnum;
	union {
		RPI_UINT_RECT_RPLY value;
	} rpi_uint_rect_rply_res_u;
};
typedef struct rpi_uint_rect_rply_res rpi_uint_rect_rply_res;
BOOL WINAPI xdr_rpi_uint_rect_rply_res(XDR *,rpi_uint_rect_rply_res *);


struct RPI_UINT_SET_RECT_RQST {
	u_int site;
	struct {
		u_int pinId_list_len;
		u_int *pinId_list_val;
	} pinId_list;
	u_int start_vector;
	u_int stop_vector;
	struct {
		u_int attr_list_len;
		u_int *attr_list_val;
	} attr_list;
};
typedef struct RPI_UINT_SET_RECT_RQST RPI_UINT_SET_RECT_RQST;
BOOL WINAPI xdr_RPI_UINT_SET_RECT_RQST(XDR *,RPI_UINT_SET_RECT_RQST *);


struct RPI_BOOL_RECT_RPLY {
	u_int rows;
	u_int cols;
	struct {
		u_int attr_list_len;
		BOOL *attr_list_val;
	} attr_list;
};
typedef struct RPI_BOOL_RECT_RPLY RPI_BOOL_RECT_RPLY;
BOOL WINAPI xdr_RPI_BOOL_RECT_RPLY(XDR *,RPI_BOOL_RECT_RPLY *);


struct rpi_bool_rect_rply_res {
	int errnum;
	union {
		RPI_BOOL_RECT_RPLY value;
	} rpi_bool_rect_rply_res_u;
};
typedef struct rpi_bool_rect_rply_res rpi_bool_rect_rply_res;
BOOL WINAPI xdr_rpi_bool_rect_rply_res(XDR *,rpi_bool_rect_rply_res *);


struct RPI_BOOL_SET_RECT_RQST {
	u_int site;
	struct {
		u_int pinId_list_len;
		u_int *pinId_list_val;
	} pinId_list;
	u_int start_vector;
	u_int stop_vector;
	struct {
		u_int attr_list_len;
		BOOL *attr_list_val;
	} attr_list;
};
typedef struct RPI_BOOL_SET_RECT_RQST RPI_BOOL_SET_RECT_RQST;
BOOL WINAPI xdr_RPI_BOOL_SET_RECT_RQST(XDR *,RPI_BOOL_SET_RECT_RQST *);


struct RPI_CHAR_RECT_RPLY {
	u_int rows;
	u_int cols;
	struct {
		u_int attr_list_len;
		char *attr_list_val;
	} attr_list;
};
typedef struct RPI_CHAR_RECT_RPLY RPI_CHAR_RECT_RPLY;
BOOL WINAPI xdr_RPI_CHAR_RECT_RPLY(XDR *,RPI_CHAR_RECT_RPLY *);


struct rpi_char_rect_rply_res {
	int errnum;
	union {
		RPI_CHAR_RECT_RPLY value;
	} rpi_char_rect_rply_res_u;
};
typedef struct rpi_char_rect_rply_res rpi_char_rect_rply_res;
BOOL WINAPI xdr_rpi_char_rect_rply_res(XDR *,rpi_char_rect_rply_res *);


struct RPI_CHAR_SET_RECT_RQST {
	u_int site;
	struct {
		u_int pinId_list_len;
		u_int *pinId_list_val;
	} pinId_list;
	u_int start_vector;
	u_int stop_vector;
	struct {
		u_int attr_list_len;
		char *attr_list_val;
	} attr_list;
};
typedef struct RPI_CHAR_SET_RECT_RQST RPI_CHAR_SET_RECT_RQST;
BOOL WINAPI xdr_RPI_CHAR_SET_RECT_RQST(XDR *,RPI_CHAR_SET_RECT_RQST *);


struct RPI_OPCODE {
	BOOL changeLoopType;
	u_int loopType;
	BOOL changeLoopCount;
	u_int loopCount;
	BOOL changeLoopStop;
	BOOL loopStop;
	BOOL changeRepeatCount;
	u_int repeatCount;
};
typedef struct RPI_OPCODE RPI_OPCODE;
BOOL WINAPI xdr_RPI_OPCODE(XDR *,RPI_OPCODE *);


struct RPI_OPCODE_RECT {
	struct {
		u_int changeLoopType_len;
		BOOL *changeLoopType_val;
	} changeLoopType;
	struct {
		u_int loopType_len;
		u_int *loopType_val;
	} loopType;
	struct {
		u_int changeLoopCount_len;
		BOOL *changeLoopCount_val;
	} changeLoopCount;
	struct {
		u_int loopCount_len;
		u_int *loopCount_val;
	} loopCount;
	struct {
		u_int changeLoopStop_len;
		BOOL *changeLoopStop_val;
	} changeLoopStop;
	struct {
		u_int loopStop_len;
		BOOL *loopStop_val;
	} loopStop;
	struct {
		u_int changeRepeatCount_len;
		BOOL *changeRepeatCount_val;
	} changeRepeatCount;
	struct {
		u_int repeatCount_len;
		u_int *repeatCount_val;
	} repeatCount;
};
typedef struct RPI_OPCODE_RECT RPI_OPCODE_RECT;
BOOL WINAPI xdr_RPI_OPCODE_RECT(XDR *,RPI_OPCODE_RECT *);


struct RPI_OPCODE_RECT_RPLY {
	u_int rows;
	u_int cols;
	struct RPI_OPCODE_RECT attr_list;
};
typedef struct RPI_OPCODE_RECT_RPLY RPI_OPCODE_RECT_RPLY;
BOOL WINAPI xdr_RPI_OPCODE_RECT_RPLY(XDR *,RPI_OPCODE_RECT_RPLY *);


struct rpi_opcode_rect_rply_res {
	int errnum;
	union {
		RPI_OPCODE_RECT_RPLY value;
	} rpi_opcode_rect_rply_res_u;
};
typedef struct rpi_opcode_rect_rply_res rpi_opcode_rect_rply_res;
BOOL WINAPI xdr_rpi_opcode_rect_rply_res(XDR *,rpi_opcode_rect_rply_res *);


struct RPI_OPCODE_FINDREP_RQST {
	u_int site;
	u_int search_direction;
	struct {
		u_int pinId_list_len;
		u_int *pinId_list_val;
	} pinId_list;
	u_int start_pin_idx;
	u_int start_vector;
	u_int stop_vector;
	struct RPI_OPCODE find_opcode;
	struct RPI_OPCODE replace_opcode;
};
typedef struct RPI_OPCODE_FINDREP_RQST RPI_OPCODE_FINDREP_RQST;
BOOL WINAPI xdr_RPI_OPCODE_FINDREP_RQST(XDR *,RPI_OPCODE_FINDREP_RQST *);


struct RPI_OPCODE_FILL_RQST {
	u_int site;
	struct {
		u_int pinId_list_len;
		u_int *pinId_list_val;
	} pinId_list;
	u_int start_vector;
	u_int stop_vector;
	struct RPI_OPCODE fill_opcode;
};
typedef struct RPI_OPCODE_FILL_RQST RPI_OPCODE_FILL_RQST;
BOOL WINAPI xdr_RPI_OPCODE_FILL_RQST(XDR *,RPI_OPCODE_FILL_RQST *);


struct RPI_SCAN_ENABLE_FINDREP_RQST {
	u_int site;
	u_int search_direction;
	struct {
		u_int pinId_list_len;
		u_int *pinId_list_val;
	} pinId_list;
	u_int start_pin_idx;
	u_int start_vector;
	u_int stop_vector;
	BOOL find_scan_enable;
	BOOL replace_scan_enable;
};
typedef struct RPI_SCAN_ENABLE_FINDREP_RQST RPI_SCAN_ENABLE_FINDREP_RQST;
BOOL WINAPI xdr_RPI_SCAN_ENABLE_FINDREP_RQST(XDR *,RPI_SCAN_ENABLE_FINDREP_RQST *);


struct RPI_SCAN_ENABLE_FILL_RQST {
	u_int site;
	struct {
		u_int pinId_list_len;
		u_int *pinId_list_val;
	} pinId_list;
	u_int start_vector;
	u_int stop_vector;
	BOOL fill_scan_enable;
};
typedef struct RPI_SCAN_ENABLE_FILL_RQST RPI_SCAN_ENABLE_FILL_RQST;
BOOL WINAPI xdr_RPI_SCAN_ENABLE_FILL_RQST(XDR *,RPI_SCAN_ENABLE_FILL_RQST *);


struct RPI_VECTOR_TRIGGER_FINDREP_RQST {
	u_int site;
	u_int search_direction;
	struct {
		u_int pinId_list_len;
		u_int *pinId_list_val;
	} pinId_list;
	u_int start_pin_idx;
	u_int start_vector;
	u_int stop_vector;
	BOOL find_vector_trigger;
	BOOL replace_vector_trigger;
};
typedef struct RPI_VECTOR_TRIGGER_FINDREP_RQST RPI_VECTOR_TRIGGER_FINDREP_RQST;
BOOL WINAPI xdr_RPI_VECTOR_TRIGGER_FINDREP_RQST(XDR *,RPI_VECTOR_TRIGGER_FINDREP_RQST *);


struct RPI_VECTOR_TRIGGER_FILL_RQST {
	u_int site;
	struct {
		u_int pinId_list_len;
		u_int *pinId_list_val;
	} pinId_list;
	u_int start_vector;
	u_int stop_vector;
	BOOL fill_vector_trigger;
};
typedef struct RPI_VECTOR_TRIGGER_FILL_RQST RPI_VECTOR_TRIGGER_FILL_RQST;
BOOL WINAPI xdr_RPI_VECTOR_TRIGGER_FILL_RQST(XDR *,RPI_VECTOR_TRIGGER_FILL_RQST *);


struct RPI_TIMESET_FINDREP_RQST {
	u_int site;
	u_int search_direction;
	struct {
		u_int pinId_list_len;
		u_int *pinId_list_val;
	} pinId_list;
	u_int start_pin_idx;
	u_int start_vector;
	u_int stop_vector;
	u_int find_timeset;
	u_int replace_timeset;
};
typedef struct RPI_TIMESET_FINDREP_RQST RPI_TIMESET_FINDREP_RQST;
BOOL WINAPI xdr_RPI_TIMESET_FINDREP_RQST(XDR *,RPI_TIMESET_FINDREP_RQST *);


struct RPI_TIMESET_FILL_RQST {
	u_int site;
	struct {
		u_int pinId_list_len;
		u_int *pinId_list_val;
	} pinId_list;
	u_int start_vector;
	u_int stop_vector;
	u_int fill_timeset;
};
typedef struct RPI_TIMESET_FILL_RQST RPI_TIMESET_FILL_RQST;
BOOL WINAPI xdr_RPI_TIMESET_FILL_RQST(XDR *,RPI_TIMESET_FILL_RQST *);


struct RPI_CYCLESET_FINDREP_RQST {
	u_int site;
	u_int search_direction;
	struct {
		u_int pinId_list_len;
		u_int *pinId_list_val;
	} pinId_list;
	u_int start_pin_idx;
	u_int start_vector;
	u_int stop_vector;
	u_int find_cycleset;
	u_int replace_cycleset;
};
typedef struct RPI_CYCLESET_FINDREP_RQST RPI_CYCLESET_FINDREP_RQST;
BOOL WINAPI xdr_RPI_CYCLESET_FINDREP_RQST(XDR *,RPI_CYCLESET_FINDREP_RQST *);


struct RPI_CYCLESET_FILL_RQST {
	u_int site;
	struct {
		u_int pinId_list_len;
		u_int *pinId_list_val;
	} pinId_list;
	u_int start_vector;
	u_int stop_vector;
	u_int fill_cycleset;
};
typedef struct RPI_CYCLESET_FILL_RQST RPI_CYCLESET_FILL_RQST;
BOOL WINAPI xdr_RPI_CYCLESET_FILL_RQST(XDR *,RPI_CYCLESET_FILL_RQST *);


struct RPI_PAT_FINDREP_RQST {
	u_int site;
	u_int search_direction;
	struct {
		u_int pinId_list_len;
		u_int *pinId_list_val;
	} pinId_list;
	u_int start_pin_idx;
	u_int start_vector;
	u_int stop_vector;
	char *find_pattern;
	char *replace_pattern;
};
typedef struct RPI_PAT_FINDREP_RQST RPI_PAT_FINDREP_RQST;
BOOL WINAPI xdr_RPI_PAT_FINDREP_RQST(XDR *,RPI_PAT_FINDREP_RQST *);


struct RPI_PAT_FILL_RQST {
	u_int site;
	struct {
		u_int pinId_list_len;
		u_int *pinId_list_val;
	} pinId_list;
	u_int start_vector;
	u_int stop_vector;
	char *fill_pattern;
};
typedef struct RPI_PAT_FILL_RQST RPI_PAT_FILL_RQST;
BOOL WINAPI xdr_RPI_PAT_FILL_RQST(XDR *,RPI_PAT_FILL_RQST *);


struct RPI_PAT_FINDREP_RPLY {
	u_int found_vector;
	u_int found_pin_idx;
	u_int found;
};
typedef struct RPI_PAT_FINDREP_RPLY RPI_PAT_FINDREP_RPLY;
BOOL WINAPI xdr_RPI_PAT_FINDREP_RPLY(XDR *,RPI_PAT_FINDREP_RPLY *);


struct rpi_pat_findrep_rply_res {
	int errnum;
	union {
		RPI_PAT_FINDREP_RPLY value;
	} rpi_pat_findrep_rply_res_u;
};
typedef struct rpi_pat_findrep_rply_res rpi_pat_findrep_rply_res;
BOOL WINAPI xdr_rpi_pat_findrep_rply_res(XDR *,rpi_pat_findrep_rply_res *);


struct RPI_PAT_INVERT_RQST {
	u_int site;
	struct {
		u_int pinId_list_len;
		u_int *pinId_list_val;
	} pinId_list;
	u_int start_vector;
	u_int stop_vector;
};
typedef struct RPI_PAT_INVERT_RQST RPI_PAT_INVERT_RQST;
BOOL WINAPI xdr_RPI_PAT_INVERT_RQST(XDR *,RPI_PAT_INVERT_RQST *);


struct RPI_SYS_GET_PINS_RPLY {
	struct {
		u_int pinId_list_len;
		u_int *pinId_list_val;
	} pinId_list;
	struct {
		u_int pinName_list_len;
		char *pinName_list_val;
	} pinName_list;
};
typedef struct RPI_SYS_GET_PINS_RPLY RPI_SYS_GET_PINS_RPLY;
BOOL WINAPI xdr_RPI_SYS_GET_PINS_RPLY(XDR *,RPI_SYS_GET_PINS_RPLY *);


struct rpi_sys_get_pins_rply_res {
	int errnum;
	union {
		RPI_SYS_GET_PINS_RPLY value;
	} rpi_sys_get_pins_rply_res_u;
};
typedef struct rpi_sys_get_pins_rply_res rpi_sys_get_pins_rply_res;
BOOL WINAPI xdr_rpi_sys_get_pins_rply_res(XDR *,rpi_sys_get_pins_rply_res *);


struct RPI_GET_OPSITES_RPLY {
	u_int site_mask;
};
typedef struct RPI_GET_OPSITES_RPLY RPI_GET_OPSITES_RPLY;
BOOL WINAPI xdr_RPI_GET_OPSITES_RPLY(XDR *,RPI_GET_OPSITES_RPLY *);


struct rpi_sys_opsites_rply_res {
	int errnum;
	union {
		RPI_GET_OPSITES_RPLY value;
	} rpi_sys_opsites_rply_res_u;
};
typedef struct rpi_sys_opsites_rply_res rpi_sys_opsites_rply_res;
BOOL WINAPI xdr_rpi_sys_opsites_rply_res(XDR *,rpi_sys_opsites_rply_res *);


struct RPI_GET_PINNAME_RQST {
	u_int pinId;
};
typedef struct RPI_GET_PINNAME_RQST RPI_GET_PINNAME_RQST;
BOOL WINAPI xdr_RPI_GET_PINNAME_RQST(XDR *,RPI_GET_PINNAME_RQST *);


struct RPI_GET_PINNAME_RPLY {
	char *name;
};
typedef struct RPI_GET_PINNAME_RPLY RPI_GET_PINNAME_RPLY;
BOOL WINAPI xdr_RPI_GET_PINNAME_RPLY(XDR *,RPI_GET_PINNAME_RPLY *);


struct rpi_get_pinname_rply_res {
	int errnum;
	union {
		RPI_GET_PINNAME_RPLY value;
	} rpi_get_pinname_rply_res_u;
};
typedef struct rpi_get_pinname_rply_res rpi_get_pinname_rply_res;
BOOL WINAPI xdr_rpi_get_pinname_rply_res(XDR *,rpi_get_pinname_rply_res *);


struct RPI_OPCODE_SET_RECT_RQST {
	u_int site;
	struct {
		u_int pinId_list_len;
		u_int *pinId_list_val;
	} pinId_list;
	u_int start_vector;
	u_int stop_vector;
	struct RPI_OPCODE_RECT attr_list;
};
typedef struct RPI_OPCODE_SET_RECT_RQST RPI_OPCODE_SET_RECT_RQST;
BOOL WINAPI xdr_RPI_OPCODE_SET_RECT_RQST(XDR *,RPI_OPCODE_SET_RECT_RQST *);


struct RPI_GET_SCAN_RQST {
	u_int site;
	struct {
		u_int pinId_list_len;
		u_int *pinId_list_val;
	} pinId_list;
	u_int start_vector;
	u_int start_link;
	u_int stop_link;
};
typedef struct RPI_GET_SCAN_RQST RPI_GET_SCAN_RQST;
BOOL WINAPI xdr_RPI_GET_SCAN_RQST(XDR *,RPI_GET_SCAN_RQST *);


struct RPI_SCAN_SET_RECT_RQST {
	u_int site;
	struct {
		u_int pinId_list_len;
		u_int *pinId_list_val;
	} pinId_list;
	u_int start_vector;
	u_int start_link;
	u_int stop_link;
	struct {
		u_int attr_list_len;
		char *attr_list_val;
	} attr_list;
};
typedef struct RPI_SCAN_SET_RECT_RQST RPI_SCAN_SET_RECT_RQST;
BOOL WINAPI xdr_RPI_SCAN_SET_RECT_RQST(XDR *,RPI_SCAN_SET_RECT_RQST *);


struct RPI_ADD_PIN_RQST {
	char *pinname;
};
typedef struct RPI_ADD_PIN_RQST RPI_ADD_PIN_RQST;
BOOL WINAPI xdr_RPI_ADD_PIN_RQST(XDR *,RPI_ADD_PIN_RQST *);


struct RPI_ADD_PIN_RPLY {
	u_int pinId;
};
typedef struct RPI_ADD_PIN_RPLY RPI_ADD_PIN_RPLY;
BOOL WINAPI xdr_RPI_ADD_PIN_RPLY(XDR *,RPI_ADD_PIN_RPLY *);


struct RPI_SCAN_FINDREP_RQST {
	u_int site;
	u_int search_direction;
	struct {
		u_int pinId_list_len;
		u_int *pinId_list_val;
	} pinId_list;
	u_int vector;
	u_int start_pin_idx;
	u_int start_link;
	u_int stop_link;
	char *find_pattern;
	char *replace_pattern;
};
typedef struct RPI_SCAN_FINDREP_RQST RPI_SCAN_FINDREP_RQST;
BOOL WINAPI xdr_RPI_SCAN_FINDREP_RQST(XDR *,RPI_SCAN_FINDREP_RQST *);


struct RPI_SCAN_FILL_RQST {
	u_int site;
	struct {
		u_int pinId_list_len;
		u_int *pinId_list_val;
	} pinId_list;
	u_int vector;
	u_int start_pin_idx;
	u_int start_link;
	u_int stop_link;
	char *fill_pattern;
};
typedef struct RPI_SCAN_FILL_RQST RPI_SCAN_FILL_RQST;
BOOL WINAPI xdr_RPI_SCAN_FILL_RQST(XDR *,RPI_SCAN_FILL_RQST *);


struct RPI_SCAN_FINDREP_RPLY {
	u_int found_link;
	u_int found_pin_idx;
	u_int found;
};
typedef struct RPI_SCAN_FINDREP_RPLY RPI_SCAN_FINDREP_RPLY;
BOOL WINAPI xdr_RPI_SCAN_FINDREP_RPLY(XDR *,RPI_SCAN_FINDREP_RPLY *);


struct rpi_scan_findrep_rply_res {
	int errnum;
	union {
		RPI_SCAN_FINDREP_RPLY value;
	} rpi_scan_findrep_rply_res_u;
};
typedef struct rpi_scan_findrep_rply_res rpi_scan_findrep_rply_res;
BOOL WINAPI xdr_rpi_scan_findrep_rply_res(XDR *,rpi_scan_findrep_rply_res *);


struct RPI_SCAN_INVERT_RQST {
	u_int site;
	struct {
		u_int pinId_list_len;
		u_int *pinId_list_val;
	} pinId_list;
	u_int vector;
	u_int start_link;
	u_int stop_link;
};
typedef struct RPI_SCAN_INVERT_RQST RPI_SCAN_INVERT_RQST;
BOOL WINAPI xdr_RPI_SCAN_INVERT_RQST(XDR *,RPI_SCAN_INVERT_RQST *);


struct RPI_SAVE_PATTERN_RQST {
	u_int site;
	struct {
		u_int pinId_list_len;
		u_int *pinId_list_val;
	} pinId_list;
	char *file_name;
	u_int start_vector;
	u_int stop_vector;
};
typedef struct RPI_SAVE_PATTERN_RQST RPI_SAVE_PATTERN_RQST;
BOOL WINAPI xdr_RPI_SAVE_PATTERN_RQST(XDR *,RPI_SAVE_PATTERN_RQST *);


struct RPI_PARSE_PINSPEC_RQST {
	char *pin_spec;
};
typedef struct RPI_PARSE_PINSPEC_RQST RPI_PARSE_PINSPEC_RQST;
BOOL WINAPI xdr_RPI_PARSE_PINSPEC_RQST(XDR *,RPI_PARSE_PINSPEC_RQST *);


struct RPI_PARSE_PINSPEC_RPLY {
	struct {
		u_int pinId_list_len;
		u_int *pinId_list_val;
	} pinId_list;
	struct {
		u_int pinName_list_len;
		char *pinName_list_val;
	} pinName_list;
};
typedef struct RPI_PARSE_PINSPEC_RPLY RPI_PARSE_PINSPEC_RPLY;
BOOL WINAPI xdr_RPI_PARSE_PINSPEC_RPLY(XDR *,RPI_PARSE_PINSPEC_RPLY *);


struct rpi_parse_pinspec_rply_res {
	int errnum;
	union {
		RPI_PARSE_PINSPEC_RPLY value;
	} rpi_parse_pinspec_rply_res_u;
};
typedef struct rpi_parse_pinspec_rply_res rpi_parse_pinspec_rply_res;
BOOL WINAPI xdr_rpi_parse_pinspec_rply_res(XDR *,rpi_parse_pinspec_rply_res *);


struct RPI_SEQUENCER_RQST {
	u_int site;
	struct {
		u_int pinId_list_len;
		u_int *pinId_list_val;
	} pinId_list;
};
typedef struct RPI_SEQUENCER_RQST RPI_SEQUENCER_RQST;
BOOL WINAPI xdr_RPI_SEQUENCER_RQST(XDR *,RPI_SEQUENCER_RQST *);


struct RPI_SEQUENCER_RPLY {
	struct {
		u_int sequencer_list_len;
		u_int *sequencer_list_val;
	} sequencer_list;
};
typedef struct RPI_SEQUENCER_RPLY RPI_SEQUENCER_RPLY;
BOOL WINAPI xdr_RPI_SEQUENCER_RPLY(XDR *,RPI_SEQUENCER_RPLY *);


struct rpi_sequencer_rply_res {
	int errnum;
	union {
		RPI_SEQUENCER_RPLY value;
	} rpi_sequencer_rply_res_u;
};
typedef struct rpi_sequencer_rply_res rpi_sequencer_rply_res;
BOOL WINAPI xdr_rpi_sequencer_rply_res(XDR *,rpi_sequencer_rply_res *);


struct RPI_SHMOO_EXECUTE_RQST {
	struct {
		u_int setup_len;
		char *setup_val;
	} setup;
	u_int siteMask;
};
typedef struct RPI_SHMOO_EXECUTE_RQST RPI_SHMOO_EXECUTE_RQST;
BOOL WINAPI xdr_RPI_SHMOO_EXECUTE_RQST(XDR *,RPI_SHMOO_EXECUTE_RQST *);


struct RPI_SHMOO_COORD_SET_RQST {
	int x;
	int y;
	BOOL retest;
	u_int siteMask;
	struct {
		u_int setup_len;
		char *setup_val;
	} setup;
};
typedef struct RPI_SHMOO_COORD_SET_RQST RPI_SHMOO_COORD_SET_RQST;
BOOL WINAPI xdr_RPI_SHMOO_COORD_SET_RQST(XDR *,RPI_SHMOO_COORD_SET_RQST *);


struct RPI_MARGIN_EXECUTE_RQST {
	struct {
		u_int setup_len;
		char *setup_val;
	} setup;
	u_int siteMask;
};
typedef struct RPI_MARGIN_EXECUTE_RQST RPI_MARGIN_EXECUTE_RQST;
BOOL WINAPI xdr_RPI_MARGIN_EXECUTE_RQST(XDR *,RPI_MARGIN_EXECUTE_RQST *);


struct RPI_GET_DWAVE_DATA_RQST {
	struct {
		u_int pinId_list__len;
		u_int *pinId_list__val;
	} pinId_list_;
	u_int firstCycle_;
	u_int lastCycle_;
	BOOL getFail_;
	u_int siteMask_;
};
typedef struct RPI_GET_DWAVE_DATA_RQST RPI_GET_DWAVE_DATA_RQST;
BOOL WINAPI xdr_RPI_GET_DWAVE_DATA_RQST(XDR *,RPI_GET_DWAVE_DATA_RQST *);


struct RPI_DIGITAL_EVENT {
	u_char state_;
	double time_;
};
typedef struct RPI_DIGITAL_EVENT RPI_DIGITAL_EVENT;
BOOL WINAPI xdr_RPI_DIGITAL_EVENT(XDR *,RPI_DIGITAL_EVENT *);


struct RPI_DWAVE {
	struct {
		u_int tEvents__len;
		struct RPI_DIGITAL_EVENT *tEvents__val;
	} tEvents_;
	struct {
		u_int dEvents__len;
		struct RPI_DIGITAL_EVENT *dEvents__val;
	} dEvents_;
	BOOL fail_;
};
typedef struct RPI_DWAVE RPI_DWAVE;
BOOL WINAPI xdr_RPI_DWAVE(XDR *,RPI_DWAVE *);


struct RPI_DWAVE_CYCLE {
	double period_;
	u_int timeSet_;
	u_int cycleSet_;
	u_int cycleNumber_;
	u_int vectorAddress_;
};
typedef struct RPI_DWAVE_CYCLE RPI_DWAVE_CYCLE;
BOOL WINAPI xdr_RPI_DWAVE_CYCLE(XDR *,RPI_DWAVE_CYCLE *);


struct RPI_DWAVE_INITIAL {
	u_char initialInhibitState_;
	u_char initialDriverState_;
	u_char initialExpectState_;
	u_char initialDeviceState_;
};
typedef struct RPI_DWAVE_INITIAL RPI_DWAVE_INITIAL;
BOOL WINAPI xdr_RPI_DWAVE_INITIAL(XDR *,RPI_DWAVE_INITIAL *);


struct RPI_DWAVE_DATA {
	u_int signalCount_;
	u_int cycleCount_;
	BOOL hasResponse_;
	struct {
		u_int dWaves__len;
		RPI_DWAVE *dWaves__val;
	} dWaves_;
	struct {
		u_int cycle_info__len;
		RPI_DWAVE_CYCLE *cycle_info__val;
	} cycle_info_;
	struct {
		u_int initial_info__len;
		RPI_DWAVE_INITIAL *initial_info__val;
	} initial_info_;
};
typedef struct RPI_DWAVE_DATA RPI_DWAVE_DATA;
BOOL WINAPI xdr_RPI_DWAVE_DATA(XDR *,RPI_DWAVE_DATA *);


struct rpi_dwave_data_res {
	int errnum;
	union {
		RPI_DWAVE_DATA *value;
	} rpi_dwave_data_res_u;
};
typedef struct rpi_dwave_data_res rpi_dwave_data_res;
BOOL WINAPI xdr_rpi_dwave_data_res(XDR *,rpi_dwave_data_res *);


struct RPI_DERROR_DATA_RPLY {
	u_int empty;
};
typedef struct RPI_DERROR_DATA_RPLY RPI_DERROR_DATA_RPLY;
BOOL WINAPI xdr_RPI_DERROR_DATA_RPLY(XDR *,RPI_DERROR_DATA_RPLY *);


struct rpi_derror_data_res {
	int errnum;
	union {
		RPI_DERROR_DATA_RPLY value;
	} rpi_derror_data_res_u;
};
typedef struct rpi_derror_data_res rpi_derror_data_res;
BOOL WINAPI xdr_rpi_derror_data_res(XDR *,rpi_derror_data_res *);


struct RPI_LONGOP_LOOPBACK_RQST {
	u_int duration;
};
typedef struct RPI_LONGOP_LOOPBACK_RQST RPI_LONGOP_LOOPBACK_RQST;
BOOL WINAPI xdr_RPI_LONGOP_LOOPBACK_RQST(XDR *,RPI_LONGOP_LOOPBACK_RQST *);


struct RPI_LONGOP_RPLY {
	BOOL success;
	u_int longOpId;
};
typedef struct RPI_LONGOP_RPLY RPI_LONGOP_RPLY;
BOOL WINAPI xdr_RPI_LONGOP_RPLY(XDR *,RPI_LONGOP_RPLY *);


struct rpi_longop_res {
	int errnum;
	union {
		RPI_LONGOP_RPLY value;
	} rpi_longop_res_u;
};
typedef struct rpi_longop_res rpi_longop_res;
BOOL WINAPI xdr_rpi_longop_res(XDR *,rpi_longop_res *);


struct RPI_GET_DERROR_DATA_RQST {
	u_int empty;
};
typedef struct RPI_GET_DERROR_DATA_RQST RPI_GET_DERROR_DATA_RQST;
BOOL WINAPI xdr_RPI_GET_DERROR_DATA_RQST(XDR *,RPI_GET_DERROR_DATA_RQST *);


struct RPI_SHMOO_SERIAL_NUMBER_RQST {
	u_int siteMask;
};
typedef struct RPI_SHMOO_SERIAL_NUMBER_RQST RPI_SHMOO_SERIAL_NUMBER_RQST;
BOOL WINAPI xdr_RPI_SHMOO_SERIAL_NUMBER_RQST(XDR *,RPI_SHMOO_SERIAL_NUMBER_RQST *);


struct RPI_CYCLE_TO_VECTOR_RQST {
	u_int cycleNumber;
	u_int site;
	struct {
		u_int pinId_list_len;
		u_int *pinId_list_val;
	} pinId_list;
};
typedef struct RPI_CYCLE_TO_VECTOR_RQST RPI_CYCLE_TO_VECTOR_RQST;
BOOL WINAPI xdr_RPI_CYCLE_TO_VECTOR_RQST(XDR *,RPI_CYCLE_TO_VECTOR_RQST *);


struct RPI_CYCLE_TO_VECTOR_RPLY {
	struct {
		u_int vectorAddr_len;
		u_int *vectorAddr_val;
	} vectorAddr;
	struct {
		u_int loopCount_len;
		u_int *loopCount_val;
	} loopCount;
};
typedef struct RPI_CYCLE_TO_VECTOR_RPLY RPI_CYCLE_TO_VECTOR_RPLY;
BOOL WINAPI xdr_RPI_CYCLE_TO_VECTOR_RPLY(XDR *,RPI_CYCLE_TO_VECTOR_RPLY *);


struct rpi_cycle_to_vector_res {
	int errnum;
	union {
		RPI_CYCLE_TO_VECTOR_RPLY value;
	} rpi_cycle_to_vector_res_u;
};
typedef struct rpi_cycle_to_vector_res rpi_cycle_to_vector_res;
BOOL WINAPI xdr_rpi_cycle_to_vector_res(XDR *,rpi_cycle_to_vector_res *);


struct RPI_VECTOR_TO_CYCLE_RQST {
	u_int vectorAddr;
	u_int loopCount;
	u_int site;
	struct {
		u_int pinId_list_len;
		u_int *pinId_list_val;
	} pinId_list;
};
typedef struct RPI_VECTOR_TO_CYCLE_RQST RPI_VECTOR_TO_CYCLE_RQST;
BOOL WINAPI xdr_RPI_VECTOR_TO_CYCLE_RQST(XDR *,RPI_VECTOR_TO_CYCLE_RQST *);


struct RPI_VECTOR_TO_CYCLE_RPLY {
	struct {
		u_int cycleNumber_len;
		u_int *cycleNumber_val;
	} cycleNumber;
};
typedef struct RPI_VECTOR_TO_CYCLE_RPLY RPI_VECTOR_TO_CYCLE_RPLY;
BOOL WINAPI xdr_RPI_VECTOR_TO_CYCLE_RPLY(XDR *,RPI_VECTOR_TO_CYCLE_RPLY *);


struct rpi_vector_to_cycle_res {
	int errnum;
	union {
		RPI_VECTOR_TO_CYCLE_RPLY value;
	} rpi_vector_to_cycle_res_u;
};
typedef struct rpi_vector_to_cycle_res rpi_vector_to_cycle_res;
BOOL WINAPI xdr_rpi_vector_to_cycle_res(XDR *,rpi_vector_to_cycle_res *);


struct RPI_SHMOO_PORT_RQST {
	char *host;
	u_int port;
};
typedef struct RPI_SHMOO_PORT_RQST RPI_SHMOO_PORT_RQST;
BOOL WINAPI xdr_RPI_SHMOO_PORT_RQST(XDR *,RPI_SHMOO_PORT_RQST *);


struct RPI_MARGIN_PORT_RQST {
	char *host;
	u_int port;
};
typedef struct RPI_MARGIN_PORT_RQST RPI_MARGIN_PORT_RQST;
BOOL WINAPI xdr_RPI_MARGIN_PORT_RQST(XDR *,RPI_MARGIN_PORT_RQST *);


struct RPI_CYCLE_TIMES_GET_RQST {
	u_int firstCycle;
	u_int lastCycle;
	u_int siteMask;
	struct {
		u_int pinId_list_len;
		u_int *pinId_list_val;
	} pinId_list;
};
typedef struct RPI_CYCLE_TIMES_GET_RQST RPI_CYCLE_TIMES_GET_RQST;
BOOL WINAPI xdr_RPI_CYCLE_TIMES_GET_RQST(XDR *,RPI_CYCLE_TIMES_GET_RQST *);


struct RPI_CYCLE_TIMES_GET_RPLY {
	struct {
		u_int cycleTimes_len;
		double *cycleTimes_val;
	} cycleTimes;
};
typedef struct RPI_CYCLE_TIMES_GET_RPLY RPI_CYCLE_TIMES_GET_RPLY;
BOOL WINAPI xdr_RPI_CYCLE_TIMES_GET_RPLY(XDR *,RPI_CYCLE_TIMES_GET_RPLY *);


struct rpi_cycle_times_get_res {
	int errnum;
	union {
		RPI_CYCLE_TIMES_GET_RPLY value;
	} rpi_cycle_times_get_res_u;
};
typedef struct rpi_cycle_times_get_res rpi_cycle_times_get_res;
BOOL WINAPI xdr_rpi_cycle_times_get_res(XDR *,rpi_cycle_times_get_res *);


struct RPI_PATREFS_GET_RQST {
	u_int startVector;
	u_int stopVector;
};
typedef struct RPI_PATREFS_GET_RQST RPI_PATREFS_GET_RQST;
BOOL WINAPI xdr_RPI_PATREFS_GET_RQST(XDR *,RPI_PATREFS_GET_RQST *);


struct RPI_PATREFS_GET_RPLY {
	char *name;
	u_int start;
	u_int length;
	struct RPI_PATREFS_GET_RPLY *next;
};
typedef struct RPI_PATREFS_GET_RPLY RPI_PATREFS_GET_RPLY;
BOOL WINAPI xdr_RPI_PATREFS_GET_RPLY(XDR *,RPI_PATREFS_GET_RPLY *);


struct rpi_patrefs_get_res {
	int errnum;
	union {
		RPI_PATREFS_GET_RPLY *value;
	} rpi_patrefs_get_res_u;
};
typedef struct rpi_patrefs_get_res rpi_patrefs_get_res;
BOOL WINAPI xdr_rpi_patrefs_get_res(XDR *,rpi_patrefs_get_res *);

#define RPI_FORCE_F0 0x1
#define RPI_FORCE_RZ 0x2
#define RPI_FORCE_R1 0x4
#define RPI_FORCE_PULSE 0x8
#define RPI_FORCE_DNRZ 0x10
#define RPI_FORCE_ALTF 0x20
#define RPI_FORCE_F1 0x40
#define RPI_FORCE_RZI 0x80
#define RPI_FORCE_R1I 0x100
#define RPI_FORCE_PULSEI 0x200
#define RPI_FORCE_ALTM 0x400
#define RPI_FORCE_SBC 0x800
#define RPI_FORCE_SBCI 0x1000
#define RPI_FORCE_RC 0x2000
#define RPI_FORCE_MUX 0x4000
#define RPI_FORCE_M200 0x8000
#define RPI_FORCE_BAD 0x10000
#define RPI_INHIBIT_FON 0x1
#define RPI_INHIBIT_RI 0x2
#define RPI_INHIBIT_CI 0x4
#define RPI_INHIBIT_DNRI 0x8
#define RPI_INHIBIT_ALTI 0x10
#define RPI_INHIBIT_FOFF 0x20
#define RPI_INHIBIT_RNI 0x40
#define RPI_INHIBIT_CNI 0x80
#define RPI_INHIBIT_SBC 0x100
#define RPI_INHIBIT_BAD 0x200
#define RPI_COMPARE_NO_ERRORS 0x1
#define RPI_COMPARE_MASK 0x2
#define RPI_COMPARE_LOW_VOLTAGE 0x4
#define RPI_COMPARE_HIGH_VOLTAGE 0x8
#define RPI_COMPARE_NORMAL 0x10
#define RPI_COMPARE_TRISTATE 0x20
#define RPI_COMPARE_FIXED_ONE 0x40
#define RPI_COMPARE_WINDOW_STROBE 0x80
#define RPI_COMPARE_DOUBLE_STROBE 0x100
#define RPI_COMPARE_ALT_COMPARE 0x200
#define RPI_COMPARE_FI_SELF 0x400
#define RPI_COMPARE_FI_PARTNER 0x800
#define RPI_COMPARE_CM_PARTNER 0x1000
#define RPI_COMPARE_BAD 0x2000

struct RPI_FORMAT {
	u_int forceFormat;
	u_int inhibitFormat;
	u_int compareFormat;
};
typedef struct RPI_FORMAT RPI_FORMAT;
BOOL WINAPI xdr_RPI_FORMAT(XDR *,RPI_FORMAT *);


struct RPI_FORMAT_GET_RQST {
	u_int siteMask;
	struct {
		u_int pinId_list_len;
		u_int *pinId_list_val;
	} pinId_list;
};
typedef struct RPI_FORMAT_GET_RQST RPI_FORMAT_GET_RQST;
BOOL WINAPI xdr_RPI_FORMAT_GET_RQST(XDR *,RPI_FORMAT_GET_RQST *);


struct RPI_FORMAT_GET_RPLY {
	struct {
		u_int formats_len;
		RPI_FORMAT *formats_val;
	} formats;
};
typedef struct RPI_FORMAT_GET_RPLY RPI_FORMAT_GET_RPLY;
BOOL WINAPI xdr_RPI_FORMAT_GET_RPLY(XDR *,RPI_FORMAT_GET_RPLY *);


struct rpi_format_get_res {
	int errnum;
	union {
		RPI_FORMAT_GET_RPLY value;
	} rpi_format_get_res_u;
};
typedef struct rpi_format_get_res rpi_format_get_res;
BOOL WINAPI xdr_rpi_format_get_res(XDR *,rpi_format_get_res *);


#ifdef __cplusplus
extern "C" {
#endif

#define WAVECONNECTPROG ((u_long)0x20001000)
#define WAVECONNECTVERS ((u_long)3)
#define OPEN_CONNECTION ((u_long)1)
extern int *open_connection_3(OPEN_MSG *, void *);
#define CLOSE_CONNECTION ((u_long)2)
int *close_connection_3(void *, void *);
#define LOCK_TESTER ((u_long)3)
int *lock_tester_3(void *, void *);
#define UNLOCK_TESTER ((u_long)4)
int *unlock_tester_3(void *, void *);
#define READ_WAVEFORM ((u_long)5)
read_result *read_waveform_3(READ_MSG *, void *);
#define WRITE_WAVEFORM ((u_long)6)
int *write_waveform_3(WRITE_MSG *, void *);
#define READ_RESOURCES ((u_long)7)
resource_result *read_resources_3(READ_MSG *, void *);
#define READ_CHANGES ((u_long)8)
changes_result *read_changes_3(void *, void *);
#define INVOKE_SCOPE ((u_long)9)
int_res *invoke_scope_3(void *, void *);
#define SCOPE_DISPLAY ((u_long)10)
void_res *scope_display_3(scope_msg *, void *);
#define SCOPE_READ ((u_long)11)
scope_result *scope_read_3(void *, void *);
#define GET_ADDR_RANGE ((u_long)57)
addr_res *get_addr_range_3(addr_range_msg *, void *);
#define GET_PINLIST ((u_long)58)
pinlist_res *get_pinlist_3(pinlist_msg *, void *);
#define CLIENT_CONNECTED ((u_long)71)
int_res *client_connected_3(connected_msg *, void *);
#define RPI_GET_PIN_DIRECTION ((u_long)250)
rpi_uint_rect_rply_res *rpi_get_pin_direction_3(RPI_GET_ATTR_RQST *, void *);
#define RPI_GET_PIN_CHANNEL ((u_long)251)
rpi_uint_rect_rply_res *rpi_get_pin_channel_3(RPI_GET_ATTR_RQST *, void *);
#define RPI_GET_PIN_ID ((u_long)252)
rpi_uint_rect_rply_res *rpi_get_pin_id_3(RPI_GET_ATTR_RQST *, void *);
#define RPI_GET_TIMESET ((u_long)253)
rpi_uint_rect_rply_res *rpi_get_timeset_3(RPI_GET_ATTR_RQST *, void *);
#define RPI_SET_TIMESET ((u_long)254)
rpi_void_rply_res *rpi_set_timeset_3(RPI_UINT_SET_RECT_RQST *, void *);
#define RPI_GET_CYCLESET ((u_long)255)
rpi_uint_rect_rply_res *rpi_get_cycleset_3(RPI_GET_ATTR_RQST *, void *);
#define RPI_SET_CYCLESET ((u_long)256)
rpi_void_rply_res *rpi_set_cycleset_3(RPI_UINT_SET_RECT_RQST *, void *);
#define RPI_GET_OPCODE ((u_long)257)
rpi_opcode_rect_rply_res *rpi_get_opcode_3(RPI_GET_ATTR_RQST *, void *);
#define RPI_SET_OPCODE ((u_long)258)
rpi_void_rply_res *rpi_set_opcode_3(RPI_OPCODE_SET_RECT_RQST *, void *);
#define RPI_GET_FUNC_START ((u_long)259)
rpi_uint_rect_rply_res *rpi_get_func_start_3(RPI_GET_ATTR_RQST *, void *);
#define RPI_GET_FUNC_STOP ((u_long)260)
rpi_uint_rect_rply_res *rpi_get_func_stop_3(RPI_GET_ATTR_RQST *, void *);
#define RPI_GET_VECTOR_TRIGGER ((u_long)261)
rpi_bool_rect_rply_res *rpi_get_vector_trigger_3(RPI_GET_ATTR_RQST *, void *);
#define RPI_SET_VECTOR_TRIGGER ((u_long)262)
rpi_void_rply_res *rpi_set_vector_trigger_3(RPI_BOOL_SET_RECT_RQST *, void *);
#define RPI_GET_SCAN_ENABLE ((u_long)263)
rpi_bool_rect_rply_res *rpi_get_scan_enable_3(RPI_GET_ATTR_RQST *, void *);
#define RPI_SET_SCAN_ENABLE ((u_long)264)
rpi_void_rply_res *rpi_set_scan_enable_3(RPI_BOOL_SET_RECT_RQST *, void *);
#define RPI_GET_PATTERN ((u_long)265)
rpi_char_rect_rply_res *rpi_get_pattern_3(RPI_GET_ATTR_RQST *, void *);
#define RPI_SET_PATTERN ((u_long)266)
rpi_void_rply_res *rpi_set_pattern_3(RPI_CHAR_SET_RECT_RQST *, void *);
#define RPI_GET_SCAN ((u_long)267)
rpi_char_rect_rply_res *rpi_get_scan_3(RPI_GET_SCAN_RQST *, void *);
#define RPI_SET_SCAN ((u_long)268)
rpi_void_rply_res *rpi_set_scan_3(RPI_SCAN_SET_RECT_RQST *, void *);
#define RPI_FILL_PATTERN ((u_long)269)
rpi_void_rply_res *rpi_fill_pattern_3(RPI_PAT_FILL_RQST *, void *);
#define RPI_FIND_PATTERN ((u_long)270)
rpi_pat_findrep_rply_res *rpi_find_pattern_3(RPI_PAT_FINDREP_RQST *, void *);
#define RPI_FIND_REPLACE_PATTERN ((u_long)271)
rpi_pat_findrep_rply_res *rpi_find_replace_pattern_3(RPI_PAT_FINDREP_RQST *, void *);
#define RPI_INVERT_PATTERN ((u_long)272)
rpi_void_rply_res *rpi_invert_pattern_3(RPI_PAT_INVERT_RQST *, void *);
#define RPI_GET_OPERATIONAL_SITES ((u_long)273)
rpi_sys_opsites_rply_res *rpi_get_operational_sites_3(void *, void *);
#define RPI_GET_PINS ((u_long)274)
rpi_sys_get_pins_rply_res *rpi_get_pins_3(void *, void *);
#define RPI_GET_PINNAME ((u_long)275)
rpi_get_pinname_rply_res *rpi_get_pinname_3(RPI_GET_PINNAME_RQST *, void *);
#define RPI_MIN_VECTOR ((u_long)277)
rpi_uint_rect_rply_res *rpi_min_vector_3(RPI_GET_ATTR_RQST *, void *);
#define RPI_MAX_VECTOR ((u_long)278)
rpi_uint_rect_rply_res *rpi_max_vector_3(RPI_GET_ATTR_RQST *, void *);
#define RPI_GET_SCAN_SETUP ((u_long)279)
rpi_bool_rect_rply_res *rpi_get_scan_setup_3(RPI_GET_ATTR_RQST *, void *);
#define RPI_GET_SCAN_LEN ((u_long)280)
rpi_uint_rect_rply_res *rpi_get_scan_len_3(RPI_GET_ATTR_RQST *, void *);
#define RPI_FILL_TIMESET ((u_long)281)
rpi_void_rply_res *rpi_fill_timeset_3(RPI_TIMESET_FILL_RQST *, void *);
#define RPI_FIND_TIMESET ((u_long)282)
rpi_pat_findrep_rply_res *rpi_find_timeset_3(RPI_TIMESET_FINDREP_RQST *, void *);
#define RPI_FIND_REPLACE_TIMESET ((u_long)283)
rpi_pat_findrep_rply_res *rpi_find_replace_timeset_3(RPI_TIMESET_FINDREP_RQST *, void *);
#define RPI_FILL_CYCLESET ((u_long)284)
rpi_void_rply_res *rpi_fill_cycleset_3(RPI_CYCLESET_FILL_RQST *, void *);
#define RPI_FIND_CYCLESET ((u_long)285)
rpi_pat_findrep_rply_res *rpi_find_cycleset_3(RPI_CYCLESET_FINDREP_RQST *, void *);
#define RPI_FIND_REPLACE_CYCLESET ((u_long)286)
rpi_pat_findrep_rply_res *rpi_find_replace_cycleset_3(RPI_CYCLESET_FINDREP_RQST *, void *);
#define RPI_FILL_VECTOR_TRIGGER ((u_long)287)
rpi_void_rply_res *rpi_fill_vector_trigger_3(RPI_VECTOR_TRIGGER_FILL_RQST *, void *);
#define RPI_FIND_VECTOR_TRIGGER ((u_long)288)
rpi_pat_findrep_rply_res *rpi_find_vector_trigger_3(RPI_VECTOR_TRIGGER_FINDREP_RQST *, void *);
#define RPI_FIND_REPLACE_VECTOR_TRIGGER ((u_long)289)
rpi_pat_findrep_rply_res *rpi_find_replace_vector_trigger_3(RPI_VECTOR_TRIGGER_FINDREP_RQST *, void *);
#define RPI_FILL_SCAN_ENABLE ((u_long)290)
rpi_void_rply_res *rpi_fill_scan_enable_3(RPI_SCAN_ENABLE_FILL_RQST *, void *);
#define RPI_FIND_SCAN_ENABLE ((u_long)291)
rpi_pat_findrep_rply_res *rpi_find_scan_enable_3(RPI_SCAN_ENABLE_FINDREP_RQST *, void *);
#define RPI_FIND_REPLACE_SCAN_ENABLE ((u_long)292)
rpi_pat_findrep_rply_res *rpi_find_replace_scan_enable_3(RPI_SCAN_ENABLE_FINDREP_RQST *, void *);
#define RPI_FILL_OPCODE ((u_long)293)
rpi_void_rply_res *rpi_fill_opcode_3(RPI_OPCODE_FILL_RQST *, void *);
#define RPI_FIND_OPCODE ((u_long)294)
rpi_pat_findrep_rply_res *rpi_find_opcode_3(RPI_OPCODE_FINDREP_RQST *, void *);
#define RPI_FIND_REPLACE_OPCODE ((u_long)295)
rpi_pat_findrep_rply_res *rpi_find_replace_opcode_3(RPI_OPCODE_FINDREP_RQST *, void *);
#define RPI_FILL_SCAN_PATTERN ((u_long)296)
rpi_void_rply_res *rpi_fill_scan_pattern_3(RPI_SCAN_FILL_RQST *, void *);
#define RPI_FIND_SCAN_PATTERN ((u_long)297)
rpi_scan_findrep_rply_res *rpi_find_scan_pattern_3(RPI_SCAN_FINDREP_RQST *, void *);
#define RPI_FIND_REPLACE_SCAN_PATTERN ((u_long)298)
rpi_scan_findrep_rply_res *rpi_find_replace_scan_pattern_3(RPI_SCAN_FINDREP_RQST *, void *);
#define RPI_INVERT_SCAN_PATTERN ((u_long)299)
rpi_void_rply_res *rpi_invert_scan_pattern_3(RPI_SCAN_INVERT_RQST *, void *);
#define RPI_SAVE_PATTERN ((u_long)300)
rpi_void_rply_res *rpi_save_pattern_3(RPI_SAVE_PATTERN_RQST *, void *);
#define RPI_PARSE_PINSPEC ((u_long)301)
rpi_parse_pinspec_rply_res *rpi_parse_pinspec_3(RPI_PARSE_PINSPEC_RQST *, void *);
#define RPI_GET_SEQUENCER ((u_long)302)
rpi_sequencer_rply_res *rpi_get_sequencer_3(RPI_SEQUENCER_RQST *, void *);
#define RPI_GET_SERVER_STUB ((u_long)303)
rpi_char_rect_rply_res *rpi_get_server_stub_3(RPI_GET_ATTR_RQST *, void *);
#define RPI_SET_SERVER_STUB ((u_long)304)
rpi_void_rply_res *rpi_set_server_stub_3(RPI_CHAR_SET_RECT_RQST *, void *);
#define RPI_GET_DWAVE_DATA ((u_long)305)
rpi_dwave_data_res *rpi_get_dwave_data_3(RPI_GET_DWAVE_DATA_RQST *, void *);
#define RPI_GET_DERROR_DATA ((u_long)306)
rpi_derror_data_res *rpi_get_derror_data_3(RPI_GET_DERROR_DATA_RQST *, void *);
#define RPI_SHMOO_EXECUTE ((u_long)350)
rpi_longop_res *rpi_shmoo_execute_3(RPI_SHMOO_EXECUTE_RQST *, void *);
#define RPI_SHMOO_CALLBACK_NAMES_GET ((u_long)351)
char_block_res *rpi_shmoo_callback_names_get_3(void *, void *);
#define RPI_SHMOO_EXECUTE_COORD ((u_long)352)
bool_res *rpi_shmoo_execute_coord_3(RPI_SHMOO_COORD_SET_RQST *, void *);
#define RPI_OPERATOR_NAME_GET ((u_long)353)
string_res *rpi_operator_name_get_3(void *, void *);
#define RPI_PROGRAM_NAME_GET ((u_long)354)
string_res *rpi_program_name_get_3(void *, void *);
#define RPI_LOT_NUMBER_GET ((u_long)355)
string_res *rpi_lot_number_get_3(void *, void *);
#define RPI_SERIAL_NUMBER_GET ((u_long)356)
string_res *rpi_serial_number_get_3(RPI_SHMOO_SERIAL_NUMBER_RQST *, void *);
#define RPI_TESTNAME_GET ((u_long)357)
string_res *rpi_testname_get_3(void *, void *);
#define RPI_PROG_GROUPNAMES_GET ((u_long)358)
char_block_res *rpi_prog_groupnames_get_3(void *, void *);
#define RPI_PROG_SPECNAMES_GET ((u_long)359)
char_block_res *rpi_prog_specnames_get_3(void *, void *);
#define RPI_CHANNELS_GET ((u_long)360)
uint_block_res *rpi_channels_get_3(void *, void *);
#define RPI_SHMOO_LOOPBACK ((u_long)361)
rpi_longop_res *rpi_shmoo_loopback_3(RPI_SHMOO_EXECUTE_RQST *, void *);
#define RPI_LONGOP_LOOPBACK ((u_long)362)
rpi_longop_res *rpi_longop_loopback_3(RPI_LONGOP_LOOPBACK_RQST *, void *);
#define RPI_READ_CHANGES ((u_long)363)
changes_result *rpi_read_changes_3(void *, void *);
#define RPI_GET_SITE_COUNT ((u_long)364)
uint_res *rpi_get_site_count_3(void *, void *);
#define RPI_GET_CYCLE_TO_VECTOR ((u_long)365)
rpi_cycle_to_vector_res *rpi_get_cycle_to_vector_3(RPI_CYCLE_TO_VECTOR_RQST *, void *);
#define RPI_GET_VECTOR_TO_CYCLE ((u_long)366)
rpi_vector_to_cycle_res *rpi_get_vector_to_cycle_3(RPI_VECTOR_TO_CYCLE_RQST *, void *);
#define RPI_GET_FUNC_START_CYCLE ((u_long)367)
uint_block_res *rpi_get_func_start_cycle_3(RPI_GET_ATTR_RQST *, void *);
#define RPI_GET_FUNC_STOP_CYCLE ((u_long)368)
uint_block_res *rpi_get_func_stop_cycle_3(RPI_GET_ATTR_RQST *, void *);
#define RPI_SHMOO_PORT_OPEN ((u_long)369)
bool_res *rpi_shmoo_port_open_3(RPI_SHMOO_PORT_RQST *, void *);
#define RPI_SHMOO_PORT_CLOSE ((u_long)370)
bool_res *rpi_shmoo_port_close_3(RPI_SHMOO_PORT_RQST *, void *);
#define RPI_CYCLE_TIMES_GET ((u_long)371)
rpi_cycle_times_get_res *rpi_cycle_times_get_3(RPI_CYCLE_TIMES_GET_RQST *, void *);
#define RPI_PATREFS_GET ((u_long)372)
rpi_patrefs_get_res *rpi_patrefs_get_3(RPI_PATREFS_GET_RQST *, void *);
#define RPI_FORMAT_GET ((u_long)373)
rpi_format_get_res *rpi_format_get_3(RPI_FORMAT_GET_RQST *, void *);
#define RPI_MARGIN_EXECUTE ((u_long)374)
rpi_longop_res *rpi_margin_execute_3(RPI_MARGIN_EXECUTE_RQST *, void *);
#define RPI_MARGIN_PORT_OPEN ((u_long)375)
bool_res *rpi_margin_port_open_3(RPI_MARGIN_PORT_RQST *, void *);
#define RPI_MARGIN_PORT_CLOSE ((u_long)376)
bool_res *rpi_margin_port_close_3(RPI_MARGIN_PORT_RQST *, void *);
#define RPI_MARGIN_LOOPBACK ((u_long)377)
rpi_longop_res *rpi_margin_loopback_3(RPI_MARGIN_EXECUTE_RQST *, void *);


/* used by server stub */
//int server_proc (int);

#ifdef __cplusplus
}
#endif

#endif
