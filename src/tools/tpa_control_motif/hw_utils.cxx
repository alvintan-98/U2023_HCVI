//////////////////////////////////////////////////////////////////////
//
//   Revision History:
//   ~~~~~~~~~~~~~~~~~
//   00-03-01  jhj     LTXun07690: Changed to derive keys from tcids.
//
//////////////////////////////////////////////////////////////////////

#include <tpa_control.hxx>
#include <tester_struct.h>
#include <tpa_struct.h>
#include <tpa_stage3.h>
#include <server_load_util.hxx>
#include <sysent.h>
#include <ctype.h>
#include <mtplib/tcid.hxx>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <signal.h>
#include <sys/param.h>

#include <errno.h>

unsigned32 START_FIFO_AREA = MAX_PROGRAM_ADDRESS;
//int ev_TPA_puase_FLAG;
//int * volatile ev_TPA_pause_flag = &ev_TPA_puase_FLAG;
int evIsSparcTPA  = 0;
int tester_tcid = EVX_TESTER_TCID;
extern boolean tpa_server_sparc_died; // In tc_signal.cxx

/***************************************************************************
explicitly add definition of semun
****************************************************************************/
union semun {
     int val;
     struct semid_ds *buf;
     ushort *array;
};

/****************************************************************************
This function is also defined in $ms/envif/envif_signals.cxx.
Any changes to this function must also be made in that file.
******************************************************************/

void delete_hw_tpa_semaphore()
{
  int sem_key = SHMEM_BASE(tester_tcid)+TPA_SEM_KEY_OFFSET;
  int total_tpa = TOTAL_TPA;
  int hwsemid = 0;

  union semun s1;
  s1.val = 1;
  //fprintf(stderr, "delete_hw_tpa_semaphore: hwsemid=%d\n", hwsemid);  // jp
  if ((hwsemid = semget(sem_key,total_tpa,0)) != -1) {
    //fprintf(stderr,"delete_hw_tpa_semaphore: hwsemid=%d exists, being deleted.\n",hwsemid); // jp
    semctl(hwsemid,total_tpa,IPC_RMID,s1);
  }
}



void create_hw_tpa_semaphore()
{
  /* open semaphore key with total_tpa  semnum */
  int sem_key = SHMEM_BASE(tester_tcid)+TPA_SEM_KEY_OFFSET;
  int total_tpa = TOTAL_TPA;
  int hwsemid = 0;

  //fprintf(stderr,"create_hw_tpa_semaphore: key = %d\n",sem_key); // jp
  
  if ((hwsemid = semget(sem_key,total_tpa,0)) != -1) {
    //fprintf(stderr,"create_hw_tpa_semaphore: hwsemid = %d already exists\n",hwsemid); // jp
    return;
  }
  if ((hwsemid = semget(sem_key,total_tpa,0777 | IPC_CREAT)) == -1)  {
    /* This semaphore should be freshly created */
    perror("create_hw_tpa_semaphore: semget()");
    exit(1);
  }
  union semun s1,s2;
  s1.val = 1;
  s2.val = 1;
  for (int i = 0; i < total_tpa; i++)  {
    if (semctl(hwsemid,i,SETVAL,s1) == -1) {
      perror("semctl.1");
      fprintf(stderr,"create_hw_tpa_semaphore: semctl.1 failed, cannot create semaphore\n");
      delete_hw_tpa_semaphore();
      exit(1);
    }
    if ( semctl(hwsemid,i,GETVAL,s2) == -1)  {
      perror("semctl.2");
      fprintf(stderr,"create_hw_tpa_semaphore: semctl.2 failed, cannot create semaphore\n");
      delete_hw_tpa_semaphore();
      exit(1);
    }
  }
  //fprintf(stderr,"create_hw_tpa_semaphore: create hwsemid = %d\n",hwsemid);
}




char *
get_fullname(char *name)
{
	DEBUG_PRINT(stderr,"get_fullname(%s)\n", name);
	char *fullname = ev_get_file_list(name, "", FALSE);
		/* first get the fullname assuming name contained a full path */
	if (fullname == NULL) {	/* if not, then search through PATH */
		if ((fullname = ev_get_file_list(name, getenv("LTXPATH"), FALSE)) == NULL) {
			if ((fullname = ev_get_file_list(name, getenv("PATH"), FALSE)) == NULL) {
				/* File is not found */
				sprintf(TmpBuf, "%s : file not found", EV_NS(name));
				ErrorMessage(TmpBuf);
			}
		}
	}
	return(fullname);
}

int
set_fullname(char *name)
{
	DEBUG_PRINT(stderr,"set_fullname(%s) current_filename_default = %d\n", 
		(name != NULL ? name : "NULL") , current_filename_default);
	char *str = NULL;
	int ret = 1;
	if (name != NULL) { 
		str = get_fullname(name);
		if (str != NULL) {
			strcpy(current_filename, str);
			current_filename_default = 0;	/* no longer a default */
		} else ret = 0;
	}
	if (str == NULL) { /* did not get an answer from the input, or is a default value */
		/* either use the default names or use the user supplied name */
		if (!current_filename_default) {
			char *tmp_str = new char[strlen(current_filename) + 2];
			strcpy(tmp_str, current_filename);
			str = get_fullname(tmp_str);
			delete (tmp_str);
		}
		if (str == NULL) { /* if we get to here, then we are using the defaults */
			str = get_fullname(
				(Current_TPA_type == MVM166_TPA ? DEF_MVM_FILENAME : DEF_88K_FILENAME));
			if (str != NULL) {
				strcpy(current_filename, str);
			} else {
				/* no valid files are found */
				ret = 0;
				strcpy(current_filename,"\0");
			}
		}
	}
	binary_file_valid = (str != NULL);
	DEBUG_PRINT(stderr,"set_fullname: current_filename is now %s\n", current_filename);
	return(ret);
}


int
OpenDriver(int tpa)
{
	DEBUG_PRINT (stderr,"OpenDriver %d\n", tpa );
	int ret = -1;
	if ( open_hardware_drivers (tpa, (int32 **)&(tr_tpa[tpa].base_ptr))) {
		tpa_addr = (int *) tr_tpa[tpa].base_ptr;
		BusErrorCnt  = 0; /* reset BusErrorCnt  because a new device is openned */
		tr_tpa[tpa].hw_dpr = (struct tpa_dpr_struct *) &tr_tpa[tpa].base_ptr[TPA_DPR_STRUCT_START];
		tr_tpa[tpa].tpa_dpr = tr_tpa[tpa].hw_dpr;    /* start out with selecting the hardware */
		tr_tpa[tpa].boot_io_area = (ev_boot_io_struct *) & tr_tpa[tpa].base_ptr[EV_BOOT_IO_START];                         
		tr_tpa[tpa].SunDVMA = GetSunDVMA_Pointer(tpa);

		/* do a test read of the TPA memory */
		unsigned32  testword = *((unsigned32 *) tr_tpa[tpa].base_ptr);
		if (BusErrorCnt) { /* got a bus error */
			ErrorMessage("Got Bus Errors talking to the TPA");
		} else {
			Current_TPA_type = evTPA_Type(tpa);
			DEBUG_PRINT(stderr,"Connected to a %s\n", (Current_TPA_type == FORCE88K_TPA ? "Force 88K" :
				(Current_TPA_type == MVM166_TPA ? "Motorola MVME166" : "NONE")));
			if (Current_TPA_type == MVM166_TPA || Current_TPA_type == FORCE88K_TPA) {
				ret = 0;
			} else {
				ErrorMessage("Wrong TPA type found!");
			}
		}
	}
	DEBUG_PRINT( stderr,"OpenDriver return %d\n", ret);
	return(ret);
}

extern int evFindSparcTPA();

void
RunSparcTPA()
{
	char *tpa_sparc_name = get_fullname( get_pure_tool( "tpa_server_sparc" ));

	if (tpa_sparc_name == NULL || evFindSparcTPA()) {
		return;
	}

	tpa_server_sparc_died = FALSE;

	int pid;
	switch((pid = fork())) {
	case 0: /* child */
		if (execlp (tpa_sparc_name, tpa_sparc_name, NULL) == -1 ) {
			perror("execlp");
		}
		exit(0);
	case -1: /* error */
		perror("tpa_server_sparc fork");
		break;
	default: /* parent */
		//wait for tpa_server_sparc to start before exiting.
		while((tpa_server_sparc_died == FALSE) && (evFindSparcTPA() == 0))
			sleep(1);  //wait 1 second before polling again
		break;
	}
}

#define FLBOOT_BASE     0xD000207C
void
reboot_dpro()
{
        for (int ii = 0; ii < 8; ii++)
                write_to_boot_prom(FLBOOT_BASE + (ii * 0x8000), 0);
}

int
load_tpa_server(unsigned long addr)
{
  fprintf(stderr, "tpa_control load_tpa_server at beginning\n");  // jp
	FILE *load_file = NULL;

	int ret = 0;
	if (binary_file_valid && drivers_valid) {
		load_file = fopen(current_filename, "r");
		if (load_file != NULL) {
			switch (Current_TPA_type) {
				case FORCE88K_TPA :
					ret = load_cfe_file(load_file, addr);
					break;
				case MVM166_TPA :
					ret = load_bs3_file(load_file, addr);
					break;
				default	:
					ret = 0;
			}
			fclose(load_file);
		}
	}
   fprintf(stderr, "tpa_control load_tpa_server at end\n");  // jp
	return(ret);
}

char *
server_sccs(unsigned long addr)
{
	shmem_struct *ptr;

	ptr = &(((struct tpa_dpr_struct *) (addr+TPA_DPR_STRUCT_START))->shmem_struct_area);
	DEBUG_PRINT(stderr,"server_sccs: %08x %08x \n",(addr+TPA_DPR_STRUCT_START),ptr);

	return(&(ptr->sccs_string[0]));
}


void
spawn_evReset()
{
	int pid;
	switch((pid = fork())) {
		case 0:	/* child */
			if (execlp("evResetVME", NULL) == -1 ) {
				perror("execlp");
			}
			exit(0);
		case -1: /* error */
			perror("fork");
			break;
		default: /* parent */
			break;
	}
}


void 
DoCommand(int start, int argc, char *argv[])
{
	int tpa = current_tpa_num;
	if (argc > start) {
		switch ( argv[start][0] ) {
		    case 'q' : /* ask the tpa to quit */
			/* command quit { tpa } */
			if (argc > start + 1 && isdigit(argv[start+1][0])) {
				tpa = atoi(argv[start+1]);
			}
			current_tpa_num = tpa;
			get_status();
			DEBUG_PRINT(stderr,"command quit - tpa = %d drivers_valid = %d tpa_server_valid = %d\n",
				current_tpa_num, drivers_valid, tpa_server_valid);
                        delete_hw_tpa_semaphore();
			if (tpa_server_valid) {
				ev_tpa_exit(tpa);
			}
			break;
		    case 'd' : /* delete test context */
			/* command delete tcid# { tpa } */
                        {
			int tcid = 0;
			if (argc > start + 1 && isdigit(argv[start+1][0])) {
				tcid = atoi(argv[start+1]);
			} else {
				fprintf(stderr,"tpa_control command delete tcid# { tpa }\n");
				return;
			}
			start++;
			if (argc > start + 1 && isdigit(argv[start+1][0])) {
				tpa = atoi(argv[start+1]);
			}
			current_tpa_num = tpa;
			get_status();
			DEBUG_PRINT(stderr,"command delete tcid - tpa = %d tcid = %d tpa_server_valid = %d\n",
				current_tpa_num, tcid, tpa_server_valid);
			if (tpa_server_valid) {
				ev_tpa_delete_cxt(tpa, tcid);
                        }
			}
			break;
		    case 'l' : /* load the server file */
			/* command load { file } { tpa } */
			if (argc > start + 1 && isdigit(argv[start+1][0])) {
				tpa = atoi(argv[start+1]);
			} else if (argc > start + 1 && !isdigit(argv[start+1][0])) {
				set_fullname(argv[start+1]);
				start++;
				
				if (argc > start + 1 && isdigit(argv[start+1][0])) {
					tpa = atoi(argv[start+1]);
				}
			}
			current_tpa_num = tpa;
			set_fullname();
			get_status();
			DEBUG_PRINT(stderr,"command load file - tpa = %d file = %s tpa_server_valid = %d\n",
				current_tpa_num, current_filename, tpa_server_valid);
                        create_hw_tpa_semaphore();
			if (drivers_valid && !tpa_server_valid) {
				load_tpa_server((unsigned long) tpa_addr);
				reboot_dpro();
			} else if (!drivers_valid){
				RunSparcTPA();
				return;
			}
		    case 'g' :	/* run the loaded program in the TPA */
			/* command go { tpa } */
			if (argc > start + 1 && isdigit(argv[start+1][0])) {
				tpa = atoi(argv[start+1]);
			}
			DEBUG_PRINT(stderr,"command go- tpa = %d\n", tpa);
			if (OpenDriver(tpa) != -1) {
				boot_prom_go_program(tpa);
			}
			break;
		    default :
			fprintf(stderr,"unknown command %s \n", EV_NS(argv[start]));
			break;
		}
	} else fprintf(stderr,"tpa_control command ...\n");
}

void
write_to_boot_prom(unsigned long addr, unsigned long data)
{
	DEBUG_PRINT(stderr,"write to boot prom %08x %08x\n", addr, data);
	boot_prom_write(current_tpa_num, addr, data);
}

unsigned long
read_from_boot_prom( unsigned long addr)
{
	return(boot_prom_read(current_tpa_num, addr));
}

void
swrite_to_boot_prom(int index, unsigned long data)
{
	DEBUG_PRINT(stderr,"swrite to boot prom %d %08x\n", index, data);
	boot_prom_swrite(current_tpa_num, index, data);
}

unsigned long
sread_from_boot_prom( int index)
{
	return(boot_prom_sread(current_tpa_num, index));
}


/**********************************************************************
evFindSparcTPA is also defined in $ms/tpa_lib/common/tpa_init.cxx.
Any changes to this function must also be made in that file.
**********************************************************************/
int
evFindSparcTPA()
{
        struct stat buf;
        int val = 0;
        if (stat("/tmp/TPA_SERVER_PID", &buf) != -1) {
                int fd = open("/tmp/TPA_SERVER_PID", O_RDONLY, 0777);
                if (fd > -1) {
                        char Line[100];
                        Line[0] = '\0';
                        read(fd, Line, 100);
                        close(fd);
                        int pid = atoi(Line);
                        fprintf(stderr," Looking for %d ...", pid);
                        if (sigsend(P_PID, pid, SIGCONT) > -1) {
                                fprintf(stderr,"Found ...\n");
                                val = pid;
                        } else if (errno == EPERM) {
                                fprintf(stderr,"Found Other user...\n");
                                val = pid;
                        }else fprintf(stderr,"Not Found... \n");
                }
        }
        return(val);
}
