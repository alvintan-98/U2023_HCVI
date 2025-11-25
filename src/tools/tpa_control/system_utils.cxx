
#include <signal.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <tpa_control_include.hxx>
#include <server_load_util.hxx>
#include <hw_driver.hxx>

int
valid_load_file(char *name, char *str)
{
	
	FILE *load_file;	/* current load file */
	tpa_control_error = 0;
	file_valid[FILE_VALID] = 0;
	DEBUG_PRINT(stderr,"valid_load_file: name = %s \n",name);

	if (name == NULL) {
		tpa_control_error = CANNOT_FIND_FILE;
		return(0);
	}

	if ((load_file = fopen(name, "r")) == (FILE *) NULL) {
		tpa_control_error = CANNOT_OPEN_FILE;
		perror("fopen");
		return(0);
	}

	if (str != NULL) {
		*str = '\0';
	}
	switch (evTPA_Type(current_tpa_num)) {
		case FORCE88K_TPA	:
			DEBUG_PRINT ( stderr,"Looking at at CFE file and it is ");
			if (!valid_cfe_file(load_file, str)) {
				DEBUG_PRINT ( stderr,"Invalid\n");
				tpa_control_error = INVALID_TYPE;
			} else {
				DEBUG_PRINT ( stderr,"Valid\n");
			}
			break;
		case MVM166_TPA		:
			DEBUG_PRINT ( stderr,"Looking at at S3 file and it is ");
			if (!valid_bs3_file(load_file, str)) {
				tpa_control_error = INVALID_TYPE;
				DEBUG_PRINT ( stderr,"Invalid\n");
			} else {
				DEBUG_PRINT ( stderr,"Valid\n");
			}
			break;
		default			:
				tpa_control_error = INVALID_TYPE;
			break;
	}
	fclose(load_file);
	file_valid[FILE_VALID] = (tpa_control_error != INVALID_TYPE);;
	return(tpa_control_error != INVALID_TYPE);
}

int
load_tpa_server(unsigned long tpa_addr)
{
	FILE *load_file;	/* current load file */
	
	tpa_control_error = 0;
	DEBUG_PRINT(stderr,"valid_load_file: current_file  = %s \n",current_filename);

	if (current_filename == NULL) {
		tpa_control_error = CANNOT_FIND_FILE;
		return(0);
	}

	if ((load_file = fopen(current_filename, "r")) == (FILE *) NULL) {
		tpa_control_error = CANNOT_OPEN_FILE;
		perror("fopen");
		return(0);
	}

	switch (evTPA_Type(current_tpa_num)) {
		case FORCE88K_TPA	:
			DEBUG_PRINT ( stderr,"Loading a CFE file and it is ");
			if (!load_cfe_file(load_file, tpa_addr)) {
				DEBUG_PRINT ( stderr,"Invalid\n");
				tpa_control_error = INVALID_TYPE;
			} else {
				DEBUG_PRINT ( stderr,"Valid\n");
			}
			break;
		case MVM166_TPA		:
                        {
			DEBUG_PRINT ( stderr,"Loading a S3 file and it is ");
			int ret = load_bs3_file(load_file, (unsigned long) tpa_addr);
			if (!ret) {
				tpa_control_error = INVALID_TYPE;
				DEBUG_PRINT ( stderr,"Invalid\n");
			} else {
				DEBUG_PRINT ( stderr,"Valid\n");
				DEBUG_PRINT ( stderr,"Loaded 0x%08X bytes \n", ret);
			}
                        }
			break;
		default			:
				tpa_control_error = INVALID_TYPE;
			break;
	}
	fclose(load_file);
	return(tpa_control_error != INVALID_TYPE);
}



void
show_caution()
{
	DEBUG_PRINT(stderr,"show_caution: %d\n",tpa_control_error);
	if (tpa_control_error) {
		SET_DLG_STR(tpa_control_caution, 
			dlg_message_box_message_label_string,
			tpa_control_error_message[tpa_control_error-1]);
		SET_DLG_NULL ( tpa_control_caution, dlg_go_show);
		fprintf(stderr,"ERROR (tpa_control  %d) ", tpa_control_error);
		fprintf(stderr," %s\n", EV_NS(tpa_control_error_message[tpa_control_error-1]));
		tpa_control_error = 0;
	}
}


int
server_magic(unsigned long addr)
{
	struct tpa_dpr_struct *ptr;

	ptr = ((struct tpa_dpr_struct *) (addr + TPA_DPR_STRUCT_START));
	DEBUG_PRINT(stderr,"server_magic: %08x %08x %08x == %08x == %08x (%08x) \n",(addr+TPA_DPR_STRUCT_START),ptr, ptr->magic1, ptr->magic2, TPA_DPR_MAGIC, &(ptr->magic1));
	if (ptr->magic1 == ptr->magic2 && ptr->magic1 == TPA_DPR_MAGIC) {
		DEBUG_PRINT(stderr,"server_magic: return TRUE\n");
		return(TRUE);
	}
	return(FALSE);
}

char *
server_sccs(unsigned long addr)
{
	shmem_struct *ptr;

	ptr = &(((struct tpa_dpr_struct *) (addr+TPA_DPR_STRUCT_START))->shmem_struct_area);
	DEBUG_PRINT(stderr,"server_sccs: %08x %08x \n",(addr+TPA_DPR_STRUCT_START),ptr);
	
	return(&(ptr->sccs_string[0]));
}


typedef struct fifo_info_sturct {
        dlg_obj         obj_size;
        dlg_obj         obj_left;
        unsigned long   offset;
        unsigned long   size;
        unsigned long   size_used;
        unsigned long   size_left;
} fifo_info_struct;

#define NUM_OF_FIFO	5

static fifo_info_struct fifo_info[NUM_OF_FIFO] = {
	{
		server_error_size_title,
		server_error_left_title,
		TPA_ERROR_FIFO,
		TPA_ERROR_FIFO_SIZE,
		0,
		TPA_ERROR_FIFO_SIZE,
	},
	{
		server_micro_size_title,
		server_micro_left_title,
		MICRO_FIFO,
		MICRO_FIFO_SIZE,
		0,
		MICRO_FIFO_SIZE,
	},
	{
		server_global_size_title,
		server_global_left_title,
		GLOBAL_FIFO_TO_TPA,
		GLOBAL_FIFO_SIZE,
		0,
		GLOBAL_FIFO_SIZE,
	},
	{
		server_tc_to_tpa_size_title,
		server_tc_to_tpa_left_title,
		TC_TO_TPA_FIFO,
		TC_TO_TPA_FIFO_SIZE,
		0,
		TC_TO_TPA_FIFO_SIZE,
	},
	{
		server_tpa_to_tc_size_title,
		server_tpa_to_tc_left_title,
		TPA_TO_TC_FIFO,
		TPA_TO_TC_FIFO_SIZE,
		0,
		TPA_TO_TC_FIFO_SIZE,
	},
};


static void
init_one_fifo_info(struct fifo_info_struct *ptr)
{
	ptr->size_used = 0;
	ptr->size_left = ptr->size;
}


static void
update_one_fifo_info(unsigned long addr, fifo_info_struct *ptr) 
{
	void *fifo;
	struct packet_t *packet;
	int size;
	char line[20];

	DEBUG_PRINT(stderr,"update_one_fifo_info: %08x %08x\n",addr,ptr);
	fifo = ((void *) (addr + ptr->offset));
	DEBUG_PRINT(stderr,"update_one_fifo_info: %08x %08x\n",fifo,ptr->offset);
	init_one_fifo_info(ptr);
	DEBUG_PRINT(stderr,"%08x %08x\n", *((unsigned long *) ((unsigned long) fifo + 0x14)), *((unsigned long *) ((unsigned long) fifo + 0x18)));

	unsigned long read_ptr = *((unsigned long *) ((unsigned long) fifo + 0x18));
	unsigned long write_ptr = *((unsigned long *) ((unsigned long) fifo + 0x14));
	unsigned long fifo_size = *((unsigned long *) ((unsigned long) fifo + 0x1C));
	if (read_ptr < write_ptr) {
		ptr->size_used = write_ptr - read_ptr;
	} else if (read_ptr > write_ptr) {
		ptr->size_used = (fifo_size - read_ptr ) + write_ptr;
	} else ptr->size_used = 0;
	ptr->size_left = fifo_size - ptr->size_used;

	sprintf(line,"%d\0",ptr->size_used);
	SET_DLG_STR(ptr->obj_size, dlg_title_label_string, line);
	sprintf(line,"%d\n",ptr->size_left);
	SET_DLG_STR(ptr->obj_left, dlg_title_label_string, line);
}
	

void
server_update_fifo(unsigned long addr)
{
	int cnt;
	DEBUG_PRINT(stderr,"server_update_fifo: %08x\n",addr);
	for(cnt = 0; cnt < NUM_OF_FIFO; cnt++) {
		update_one_fifo_info(addr, &(fifo_info[cnt]));
	}
}

