#include <stdio.h>
#include <BootProm.hxx>
#include <vme_mail.h>
#include <boot_io.h>
#include <force_trap.h>

extern "C" {
void VME_mail( VME_mail_packet *mail );
};

static unsigned char ret_val;

extern unsigned long DebugArray[];
void
VME_mail( VME_mail_packet *mail)
{
	unsigned long checksum = 0;

	DebugArray[10] = (unsigned long) mail;
	DebugArray[11] = (unsigned long) mail->command;
	DebugArray[12] = (unsigned long) mail->argument;
	DebugArray[13] = (unsigned long) mail->checksum;
	DebugArray[14] = 0;
	DebugArray[15] = 0;

	if (VME_MAIL_NEW(mail)) {
	DebugArray[14] = 0xFFFFFFFF;
		switch(mail->command ) {
			case EV_EXIT_PROG & VME_MAIL_MASK : 
				control_c_flag = 0;
				break;
			case EV_GO_PROG	& VME_MAIL_MASK : 
				go_address = (unsigned long)mail->argument;
				break;
			case EV_INTERRUPT & VME_MAIL_MASK : 
				*((unsigned long *) mail->return_addr) = (unsigned long) VME_RETURN_FLAG;
				CLEAR_IO_ID_LOCK();
				exit(0);
				break;
			case EV_PROG_STATE & VME_MAIL_MASK :
				mail->return_val = (go_address == 0);
				*((unsigned long *) mail->return_addr) = VME_RETURN_FLAG;
				CLEAR_IO_ID_LOCK();
				break;
			case EV_VME_ECHO & VME_MAIL_MASK :
				mail->return_val = GetVMESlot();
				break;
			case EV_VME_RESET & VME_MAIL_MASK	:
				*((unsigned long *) mail->return_addr) = (unsigned long) VME_RETURN_FLAG;
				CLEAR_IO_ID_LOCK();
				boot_reset();
				break;
			case EV_TPA_CONFIG & VME_MAIL_MASK :
				{ 
				  unsigned long address;
				  address = (unsigned long)mail->argument;
				  boot_routine(TPA_CONFIG, &address, 0);
				}
				break;
			case EV_VME_SCCS & VME_MAIL_MASK :
				mail->return_val = ((unsigned long) &(BootBanner[0]));
				break;
			case EV_MEM_READ & VME_MAIL_MASK :
				/* Read an absolute address */
				mail->return_val = *((unsigned long *) mail->argument);
				break;
			case EV_MEM_WRITE & VME_MAIL_MASK :
				/* write an absolute address */
				*((unsigned long *) mail->argument) = mail->return_val;
				break;
			case EV_SRAM_READ & VME_MAIL_MASK :
				boot_routine(SRAM_READ,&(mail->argument), &ret_val);
				mail->return_val = (unsigned long) ret_val;
				break;
			case EV_SRAM_WRITE & VME_MAIL_MASK :
				ret_val = (unsigned char) mail->return_val;
				boot_routine(SRAM_WRITE,&(mail->argument), &ret_val);
				break;
			case EV_SERVER_VEC :
				{
					unsigned long sum = EV_MAX_SERVER_VECTOR;
				        boot_routine(CKSUM_BLK, TPA_SERVER_VECTOR_TBL, &sum);
					if (sum == TPA_SERVER_VECTOR_TBL->tbl_checksum) {
						sum = EV_SERVER_TBL_SIZE;
						boot_routine(CKSUM_BLK, TPA_SERVER_VECTOR_TBL , &sum);
						DebugArray[16] = sum;
						DebugArray[17] = TPA_SERVER_VECTOR_TBL->checksum;
						if (sum == TPA_SERVER_VECTOR_TBL->checksum) {
						DebugArray[15] = 0xFFFFFFFF;
							DO_TPA_SERVER_VECTOR(TPA_SERVER_VECTOR_TBL->current_vector_number);
							TPA_SERVER_VECTOR_TBL->checksum =  0;
						} else bad_server_vector++;
					} else bad_server_vector++;
					TPA_SERVER_VECTOR_TBL->current_vector_number = 0;
				}
				break;
			default : 
				break;
		}
		if (!(mail->command & ~VME_MAIL_MASK)) {
			*((unsigned long *) mail->return_addr) = VME_RETURN_FLAG;
		}
		CLEAR_IO_ID_LOCK();
	}
}

