/********************************************************
 *      file    :       sun_dvma.c
 *      purpose :       deals with initiallization and
 *                      closing for the SUN's DVMA space
 *      modules :       ev_open_dvma
 *                      ev_close_dvma
 ********************************************************/

#include <stdio.h>
#include <sys/file.h>
#include <sys/mman.h>
#include <sys/types.h>
#include <sys/ioctl.h>
#include <sys/time.h>
#include <ctype.h>
#include <signal.h>
#include <assert.h>
#include <sun_dvma.h>
#include <fcntl.h>
#include <errno.h>
#include <unistd.h>

#include <sys/stat.h>

ev_dvma_addr_type *addr;

