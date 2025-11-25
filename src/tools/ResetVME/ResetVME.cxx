/*
*/
#include <stdio.h>
#include <sys/types.h>
#include <fcntl.h>
#include <signal.h>
#include <string.h>
#include <sys/mman.h>
#include <sysent.h>
#include <sys/stat.h>
#include <unistd.h>

#include <ptvme.h>

/* Resets the VMEbus using the PT-915 adaptor on the Sparc 10 enVision controller
 * The reason it is so specific is because the attachment of the SBUS card on the
 * enVision controller is specific and the PT-915 is specific.
 *
 * Mei-Mei Su 6/8/93
 */

#define PTVME_DEVICE	"/dev/ptvmectl/0"	/* Name of the Sbus */

int
main(int , char *[])
{

	int dev = open(PTVME_DEVICE, (int)O_RDWR);
	
	if (dev == -1 ) {
		perror(PTVME_DEVICE);
		return -1;
	}

	if(ioctl(dev, PTIOCRESET) < 0){
                fprintf(stderr,"Adaptor did not reset \n");
		close(dev);
		return 1;
	}
	close(dev);
	return 0;
}
	

