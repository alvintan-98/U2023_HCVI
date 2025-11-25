#ifndef COFF_HEADER_H
#define COFF_HEADER_H

/*****************************************************************************************************/
/* 	This is the coff_header.h file that used to be in tools/tpa_control. It is moved here so     */
/* 	it can be globally seen and the new file formats can be placed here                          */
/*	MMS - 11/3/93	                                                                             */
/*****************************************************************************************************/

#include <stdio.h>

#define MC88MAGIC 	0x0000016d

struct filehdr {
	unsigned short		f_magic;	/* Magic number must be MC88MAGIC */
	unsigned short		f_nscns;	/* number of sections */
	signed int			f_timdat;	/* Time object module was created */
	signed int			f_symptr;	/* File offset of symbol table entries */
	signed int			f_nsyms;	/* Number of symbol table entries */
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
	signed int		tsize;		/* Text size in bytes */
	signed int		dsize;		/* Initalized data size in bytes */
	signed int		bsize;		/* Uninitalized data size in bytes */
	signed int		entry;		/* Entry point */
	signed int		text_start;	/* Base of text */
	signed int		data_start;	/* Base of data */
};


struct scnhdr {
	char 		s_name[8];	/* section name */
	signed int		s_paddr;	
	signed int		s_vaddr;
	signed int		s_size;		/* size in bytes */
	signed int		s_scnptr;	/* Byte offset of start of raw data */
	signed int		s_relptr;	/* Pointer to relocation data */
	signed int		s_lnnoptr;	/* Pointer to line number data */
	unsigned int	s_nreloc;	/* number of relocation entries */
	unsigned int	s_nlnno;	/* number of line number entries */
	signed int		s_flags;	/* Flags */
};


struct reloc {
	signed int		r_vaddr;	/* virtual address of reference */
	signed int		r_symndx;	/* Index into symbol table */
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
		signed int	l_symndx;	/* symbol table index of function name if l_lnno == 0 */
		signed int 	l_paddr;	/* address of the line number */
	} l_addr;
	unsigned int	l_lnno;		/* line number */
};



struct syment {
	union {
		char	_n_name[8];
		struct	{
			signed int 	_n_zeros;
			signed int	_n_offset;
		} _n_n;
	} _n;
	signed int	n_value;	/* value of symbol */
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
		signed int	x_tagndx;
		union	{
			struct	{
				unsigned int 	x_lnno;
				unsigned int	x_size;
			} x_lnsz;
			signed int	x_fsize;
		} x_misc;
		union	{
			struct	{
				signed int	x_lnnoptr;
				signed int	x_endndx;
			} x_fcn;
			struct	{
				unsigned short	x_dimen[DIMNUM];
			} x_ary;
		} x_fcnary;
	} x_sym;
	union 	{
		char	x_fname[FILNMLEN];	/* old COFF version */
		struct	{
			signed int	_x_zeroes;
			signed int	_x_offset;
		} _x_x;
	} x_file;
	struct {
		signed int		x_scnlen;
		unsigned int	x_nreloc;
		unsigned int	x_nlinno;
	} x_scn;
};


typedef struct {
	unsigned int hdr_checksum;	/* checksum  the header */
	unsigned int size;		/* block size of data */
	unsigned int addr;		/* starting address */
	unsigned char comment[0x20];	/* text comment field */
	unsigned int blk_checksum;	/* checksum for the block */
} env_S3_binary_header;
int valid_cfe_file(FILE *fp, char *str = NULL);
int valid_s3_file(FILE *fp, char *str = NULL);
int valid_bs3_file(FILE *fp, char *str = NULL);
int load_cfe_file(FILE *fp, unsigned long tpa_addr);
int load_s3_file(FILE *fp, unsigned long tpa_addr);
int load_bs3_file(FILE *fp, unsigned long tpa_addr);

#endif
