#ifndef	_PVME_IOCTL
#define	_PVME_IOCTL

#pragma ident   "%Z%%M% %I%     %E% Solflower Computer, Inc."

/************************************************
 * Copyright (c) 1997, Solflower Computer, Inc. *
 ************************************************/


#define	PVMEIOC	('p'<<8)

#define	PVME_GETPROP	(PVMEIOC | 0x01)
#define	PVME_GETDIP	(PVMEIOC | 0x02)
#define	PVME_DISCONNECT	(PVMEIOC | 0x03)
#define	PVME_RECONNECT	(PVMEIOC | 0x04)
#define	PVME_INTRCLR	(PVMEIOC | 0x05)
#define	PVME_CHILD	(PVMEIOC | 0x06)
#define	PVME_PARENT	(PVMEIOC | 0x07)
#define	PVME_SIBLING	(PVMEIOC | 0x08)
#define	PVME_LIST	(PVMEIOC | 0x09)
#define	PVME_RMAP	(PVMEIOC | 0x0a)
#define	PVME_DEVREG	(PVMEIOC | 0x0b)

#define	PVME_VMERESET	(PVMEIOC | 0x0c)
#define	PVME_VMEHOLD	(PVMEIOC | 0x0d)
#define	PVME_VMERELEASE	(PVMEIOC | 0x0e)

#define	PVME_POWERSWITCH	(PVMEIOC | 0x0f)
#define	PVME_POWERCHECK		(PVMEIOC | 0x10)

#define	PVME_CTLOFFSET		(PVMEIOC | 0x11)

typedef struct _ioctlprop {
	void *	dip;
	char 	name[80];
	int	length;
} ioctlprop_t;

#endif	/* _PVME_IOCTL */
