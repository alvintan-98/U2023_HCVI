#ifndef COFF_HEADER_H
#define COFF_HEADER_H

#define MC88MAGIC 	0x0000016d

struct filehdr {
	unsigned short		f_magic;	/* Magic number must be MC88MAGIC */
	unsigned short		f_nscns;	/* number of sections */
	long			f_timdat;	/* Time object module was created */
	long			f_symptr;	/* File offset of symbol table entries */
	long			f_nsyms;	/* Number of symbol table entries */
	unsigned short		f_opthdr;	/* size of optional header */
	unsigned short		f_flags;	/* see below */
};


#define  F_RELFLG       0000001
#define  F_EXEC         0000002
#define  F_LNNO         0000004
#define  F_LSYMS        0000010
#define  F_MINMAL       0000020
#define  F_UPDATE       0000040
#define  F_SWABD        0000100
#define  F_AR16WR       0000200
#define  F_AR32WR       0000400
#define  F_AR32W        0001000
#define  F_PATCH        0002000
#define  F_NODF         0002000
#define  F_BREAKPOINT   0020000
#define  F_STRIPPED     0040000
#define  F_PIC          0100000


#define AOUTMAGIC 0413

struct aouthdr {
	short		magic;		/* Must be 0413 */
	short		vstamp;		/* Version stamp */
	long		tsize;		/* Text size in bytes */
	long		dsize;		/* Initalized data size in bytes */
	long		bsize;		/* Uninitalized data size in bytes */
	long		entry;		/* Entry point */
	long		text_start;	/* Base of text */
	long		data_start;	/* Base of data */
};


struct scnhdr {
	char 		s_name[8];	/* section name */
	long		s_paddr;	
	long		s_vaddr;
	long		s_size;		/* size in bytes */
	long		s_scnptr;	/* Byte offset of start of raw data */
	long		s_relptr;	/* Pointer to relocation data */
	long		s_lnnoptr;	/* Pointer to line number data */
	unsigned long	s_nreloc;	/* number of relocation entries */
	unsigned long	s_nlnno;	/* number of line number entries */
	long		s_flags;	/* Flags */
};


struct reloc {
	long		r_vaddr;	/* virtual address of reference */
	long		r_symndx;	/* Index into symbol table */
	unsigned short	r_type;		/* Relocation type */
	unsigned short	r_offset;	/* high 16 bit of offset */
};


#define R_ABS		0x00	/* No relocation */
#define R_PCR16L	0x80	/* PC-relative 16 bit reference to the symbol's virtual address */
#define R_PCR26L	0x81	/* PC-relative 26 bit reference to the symbol's virtual address */
#define R_VRT16		0x82	/* Direct 16 bit reference to the symbol's virtual address */
#define R_HVRT16	0x83	/* only High 16 bits are used */
#define R_LVRT16	0x84	/* only low 16 bits are used */
#define R_VRT32		0x85	/* direct 32 bit reference to the symbol's virtual address */



struct lineno {
	union	{
		long	l_symndx;	/* symbol table index of function name if l_lnno == 0 */
		long 	l_paddr;	/* address of the line number */
	} l_addr;
	unsigned long	l_lnno;		/* line number */
};



struct syment {
	union {
		char	_n_name[8];
		struct	{
			long 	_n_zeros;
			long	_n_offset;
		} _n_n;
	} _n;
	long	n_value;	/* value of symbol */
	short	n_scnum;	/* section number */
	unsigned short	n_type;	/* basic and derived type */
	char	n_sclass;	/* storage class */
	char	n_numaux;	/* number of aux entries */
	short	n_pad;		/* unused */
};

#define	n_name		_n._n_name
#define n_zeros		_n._n_n._n_zeros
#define n_offset	_n._n_n._n_offset


#define FILNMLEN	14
#define DIMNUM		4
#define AUXENT		union auxent
#define AUXESZ		sizeof(auxent)

union auxent {
	struct {
		long	x_tagndx;
		union	{
			struct	{
				unsigned long 	x_lnno;
				unsigned long	x_size;
			} x_lnsz;
			long	x_fsize;
		} x_misc;
		union	{
			struct	{
				long	x_lnnoptr;
				long	x_endndx;
			} x_fcn;
			struct	{
				unsigned short	x_dimen[DIMNUM];
			} x_ary;
		} x_fcnary;
	} x_sym;
	union 	{
		char	x_fname[FILNMLEN];	/* old COFF version */
		struct	{
			long	_x_zeroes;
			long	_x_offset;
		} _x_x;
	} x_file;
	struct {
		long		x_scnlen;
		unsigned long	x_nreloc;
		unsigned long	x_nlinno;
	} x_scn;
};


#endif
