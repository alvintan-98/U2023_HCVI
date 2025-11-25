/*  ltxprintX.hxx - header for ltxprintX.cxx
 */
/* 
 *          Copyright 1996, LTX Corporation
 */
/*
 *  Revision History:
 *
 *  96-02-22   alam    Created
 *
 */


#ifndef LTXPRINTX_H 
#define LTXPRINTX_H 

#include <X11/Intrinsic.h>
#include <X11/Xlib.h>
#include "include/sts.hxx"

//can not include XWDFile.h, causes conflict with ltx_std.h
#define XWD_FILE_VERSION 7
typedef unsigned int CARD32;
typedef unsigned int xwdval;

typedef struct _xwd_file_header {
        CARD32 header_size;         /* Size of the entire file header (bytes). */
        CARD32 file_version;        /* XWD_FILE_VERSION */
        CARD32 pixmap_format;       /* Pixmap format */
        CARD32 pixmap_depth;        /* Pixmap depth */
        CARD32 pixmap_width;        /* Pixmap width */
        CARD32 pixmap_height;       /* Pixmap height */
        CARD32 xoffset;             /* Bitmap x offset */
        CARD32 byte_order;          /* MSBFirst, LSBFirst */
        CARD32 bitmap_unit;         /* Bitmap unit */
        CARD32 bitmap_bit_order;    /* MSBFirst, LSBFirst */
        CARD32 bitmap_pad;          /* Bitmap scanline pad */
        CARD32 bits_per_pixel;      /* Bits per pixel */
        CARD32 bytes_per_line;      /* Bytes per scanline */
        CARD32 visual_class;        /* Class of colormap */
        CARD32 red_mask;            /* Z red mask */
        CARD32 green_mask;          /* Z green mask */
        CARD32 blue_mask;           /* Z blue mask */
        CARD32 bits_per_rgb;        /* Log2 of distinct color values */
        CARD32 colormap_entries;    /* Number of entries in colormap */
        CARD32 ncolors;             /* Number of Color structures */
        CARD32 window_width;        /* Window width */
        CARD32 window_height;       /* Window height */
        CARD32 window_x;            /* Window upper left X coordinate */
        CARD32 window_y;            /* Window upper left Y coordinate */
        CARD32 window_bdrwidth;     /* Window border width */
#ifdef WORD64
        CARD32 header_end;          /* Pad to fill out word */
#endif
} XWDFileHeader;

/* Constant Pixmap Size */
#define LTXPRINT_WIDTH   940
#define LTXPRINT_HEIGHT  550


#endif /* LTXPRINTX_H */
