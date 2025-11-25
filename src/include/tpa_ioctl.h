/*************************************
	This is part of the TPA VME driver
	for the Sun4, supplied by Janice
	McLaughlin of the Sun Consulting
	group in April, 1989. I added this header.
		Don Organ 6/22/89
*************************************/
/*
 * @(#)tpa_ioctl.h 1.4 89/04/14 SMI Consulting
 */

#define	TPA_MAX_MMAPSIZE	0x2000000	/* currenty 32 Meg */

#define	TPAIOCGINTR		_IOR('a',1,int)	/* get device flags */
#define	TPAIOCSTIMEO		_IOW('a',2,int)	/* set timeout ticks */
#define	TPAIOCSADDR		_IOW('a',3,u_int)	/* set device address */
#define TPAIOCESIG		_IO('a',4)	/* enable signal on intr */
#define TPAIOCDSIG		_IO('a',5)	/* disable signal on intr */

