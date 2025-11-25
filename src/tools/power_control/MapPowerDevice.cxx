/***********************************************************************************
**                                                                                **
**          Confidential and Proprietary.  Copyright 1994 by LTX,                 **
**                         San Jose, California.                                  **
**  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. **
**                         All Rights Reserved.                                   **
**                                                                                **
**    LTX reserves all rights, title and interest with respect to copying,        **
**    modification or the distribution of such software programs and associated   **
**    documentation.                                                              **
**                                                                                **
************************************************************************************
**
** MapPowerDevice.c
**
** History:
**  06-17-94 -JNN- Created.
*/

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/file.h>
#include <sys/mman.h>
#include <sys/ioctl.h>
#include <sys/ioccom.h>
#include <ctype.h>
#include <pwrbd_ioctl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define EXPECT_PWRBD_ID 0x96000000
#define PWRBD_NAME "/dev/pwrbd"
#define PWRBD_SIZE 0x10000
#define PWRBD_VME_BASE_ADDRESS  0x02000000

char *pwrbd_phys_addr = {(char*) (PWRBD_VME_BASE_ADDRESS)};
unsigned char pwrbd_data[ PWRBD_SIZE ];
unsigned char * pwrbd_ptr = pwrbd_data;

static int fdriver = 0;
static int fdriver_open;
static pwrbdioarg p[1];

/* ** MapPowerDevice ****************************************************************************************** */

int MapPowerDevice()
{
    fdriver_open = 0; 
    p[0].pid = getpid();

    /*    printf("Process ID for this program = %d\n", idnum[0]); */

    /* Open the Sun's VME device driver */
    if ((fdriver = open (PWRBD_NAME, O_RDWR)) == -1)
    {  /* open failed */
        perror (PWRBD_NAME);
        exit (1);
    }

    if (ioctl(fdriver, PWRBDIOCPUSHSIG, p) == -1)/* Get signal pid*/
    {
        perror ("ioctl error in enable sig!");
        exit(-1);
    }

    pwrbd_ptr = (unsigned char*) (mmap ((caddr_t) 0, PWRBD_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, fdriver, 0));

    if (pwrbd_ptr == (unsigned char*) (-1))
    { /* mmap error */
        perror ("mmap");
        return (0);
    }
    fdriver_open = 1; 
    return (1);
} /* MapPowerDevice */

void UnMapPowerDevice()
{
    if (fdriver_open)
    {
        if (ioctl(fdriver, PWRBDIOCPOPSIG, p) == -1) /* disable signal */
        {
            perror("disable signal to current process");
            exit(-1);
        }
        close(fdriver);
    }
}  /*  void UnMapPowerDevice() */

int ReAttachToPowerDevice()
{
    if (fdriver_open)
    {
        if (ioctl(fdriver, PWRBDIOCPOPSIG, p) == -1) /* disable signal */
        {
            perror("disable signal to current process");
            exit(-1);
        }
        if (ioctl (fdriver, PWRBDIOCPUSHSIG, p) < 0)
        { /* ioctl error */
            perror ("ioctl error in enable sig!");
            exit (1);
        }
        return(1);
    }
    else
        return(-1);
}  /*  void ReAttachToPowerDevice() */
