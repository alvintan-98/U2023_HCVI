/*
 * This file contains share routines between nicmond and tad.
 * The routines in this file return information about the physical node
 * configuration and OS installed on the machine on which these run.
 *
 *  Revision History:                                                   
 *
 *  2002-11-07  Sherryl Radbil Created.
 */

#ifndef NIC_UTIL_H
#define NIC_UTIL_H


/* Functions */

/*  Returns the amount of memory on the node and speed of all processors. */
extern char *get_memory_and_processor_info();

/*  Returns the node name, OS version, machine type, architecture and platform. */
extern char *get_node_info();

/*  Returns the system OS name and release. */
extern char *get_sys_release_info();

#endif /* ifndef NIC_UTIL_H */
