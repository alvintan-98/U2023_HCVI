#define MAX_PARAMS 20		/* maximum amount of parameters allowed */
#define NAMELEN 60

typedef enum {
  VOID,			/* type of void */
  INTEGER,		/* type of int32 */
  FLOATING,		/* type of tr_float_t */
  VOID_PTR,		/* pointer to void */
  INT_PTR,		/* pointer to int32 */
  FLOAT_PTR,		/* pointer to tr_float_t */
  INT_ARRAY,		/* type of tr_int_array */
  FLOAT_ARRAY,		/* type of tr_float_array */
  S_ARRAY_SIZE,		/* type of tr_send_block_size */
  R_ARRAY_SIZE,		/* type of tr_read_block_size */
  TPA_NUMBER		/* type of tr_tpa_number */
} rpc_data_types;

typedef enum {
  NO_MERGE,             /* no merge operation or not applicable */
  RETURN_ALL,           /* no merge, return all data */
  EXTERNAL,             /* external routine */
  MERGE_OR,             /* logical OR */
  MERGE_AND,            /* logical AND */
  MERGE_COMPARE,        /* consistency compare */
  MERGE_ADD             /* addition */
} rpc_data_merge_types;

struct rpc_params_struct {
  char name[NAMELEN];			/* name of variable */
  rpc_data_types data_type;	/* data type */
};

struct rpc_compiler_struct {
  char name[NAMELEN];				/* wrapper/RTTS routine name */
  char handler_name[NAMELEN];			/* handler's name */
  char send_struct_name[NAMELEN];		/* name of structure for send data */
  char receive_struct_name[NAMELEN];		/* name of structure for receive data */
  rpc_data_types return_type;			/* type of return data from routines */
  rpc_data_merge_types ret_data_merge;          /* return data merge operation */
  int number_of_params;				/* number of parameters in routine */
  struct rpc_params_struct *param[MAX_PARAMS];	/* array of parameters to routines */
  rpc_data_merge_types ret_param_merge;          /* return parameter merge operation */
};
