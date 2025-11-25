/*  ltxprintX.cxx - standard X routines to spool files to a printer
 * 
 *      Copyright 1996, LTX Corporation
 */

/*          
 *  Revision History:
 *
 *  96-10-07   tomb    Resolve compilation messages reported by insight of
 *                     insure++ 3.0 (SPR 9376).
 *  03-07-96   jtao    SPR 7001: Modified functions ltx_xwd and  dump_pixmap to initialize variables.
 *  22-02-96   alam    Created
 *
 */

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <time.h>
#include <unistd.h>
#include <signal.h>

#include <sys/types.h>
#include <sys/stat.h>
#include <sys/file.h>

#include "include/ltxprintX.hxx"


INT image_format = ZPixmap;
INT local_image_depth  = 0;

/***************************************************************************
 *                      Function Prototypes                                *
 ***************************************************************************/


VOID dump_pixmap (Display *display, Window window, Pixmap pixmap, FILE *out, STS &sts);
INT  image_size (XImage *image);
VOID _swapshort (TEXT *bp, unsigned n);
VOID _swaplong (TEXT *bp, unsigned n);
INT  get_Xcolors (Display *display, XWindowAttributes *win_info, XColor **colors);

/*******************************************************************************/

/*-h- VOID dump_pixmap (Display *display, Window window, Pixmap pixmap, FILE *out, STS &sts)
 *
 *     display   -  display id
 *     window    -  window id
 *     pixmap    -  pixmap id
 *     out       -  file name to dump the image
 *     sts       -  status
 *
 *  Actually dumps a pixmap to a file which must already be open for writing             
 */

VOID dump_pixmap (Display *display, Window window, Pixmap pixmap, FILE *out, STS &sts)
    {
	unsigned int swaptest = 1;
	XColor *colors;
	unsigned buffer_size=0;
	int win_name_size;
	int header_size;
	int ncolors, i;
	char *win_name;
	XWindowAttributes win_info;
	Window root;
	XImage *image=NULL;
	int absx=0, absy=0, x=0, y=0;
	unsigned width=0, height=0;
	int window_x, window_y;
	unsigned int window_width=0, window_height=0;
	unsigned int border_width;
	unsigned int window_depth;
	//XGCValues values;
	XWDFileHeader header;
	static GC temp_pixmap_gc = NULL;
	Boolean free_window_name;

	if (!XGetWindowAttributes(display, window, &win_info)) 
        {
		sts.error ( UNIX_STS, "Image print unable to get window attributes");
		return;
        }
	/* Get the parameters of the window being dumped. */
	//values.background = BlackPixelOfScreen(DefaultScreenOfDisplay(display));
	//values.foreground = WhitePixelOfScreen(DefaultScreenOfDisplay(display));

	XGetGeometry(display, pixmap, &root, &window_x, &window_y,
                 &window_width, &window_height, &border_width, &window_depth);

	temp_pixmap_gc = XCreateGC(display, pixmap, 0, 0);
	XSetPlaneMask(display, temp_pixmap_gc, XAllPlanes());
	XSetFunction(display, temp_pixmap_gc, GXcopy);

	if (!(free_window_name = (Boolean) XFetchName(display, window, &win_name)))
        	win_name = (char *) "xwdump";

	//sizeof(char) is included for the null string terminator
	win_name_size = strlen(win_name) + sizeof(char);

	//build an image from the pixmap
    XSetPlaneMask(display, temp_pixmap_gc, XAllPlanes());
	XSetFunction(display, temp_pixmap_gc, GXcopy);
	image = XGetImage(display, pixmap, 0, 0,
                      window_width, window_height, XAllPlanes(), image_format);


	XFreeGC(display, temp_pixmap_gc);
	if (!image) 
        {
        sts.error (UNIX_STS, "Image print unable to get image at %dx%d+%d+%d",
                   width, height, x, y);
        return;
        }

	//Determine the pixmap size
	buffer_size = image_size(image);

	ncolors = get_Xcolors(display, &win_info, &colors);

	//Calculate header size
	header_size = sizeof(XWDFileHeader) + win_name_size;

        local_image_depth = image->depth;

	//Write out header information
	header.header_size = (xwdval) header_size;
	header.file_version = (xwdval) XWD_FILE_VERSION;
	header.pixmap_format = (xwdval) image_format;
	header.pixmap_depth = (xwdval) image->depth;
	header.pixmap_width = (xwdval) image->width;
	header.pixmap_height = (xwdval) image->height;
	header.xoffset = (xwdval) image->xoffset;
	header.byte_order = (xwdval) image->byte_order;
	header.bitmap_unit = (xwdval) image->bitmap_unit;
	header.bitmap_bit_order = (xwdval) image->bitmap_bit_order;
	header.bitmap_pad = (xwdval) image->bitmap_pad;
	header.bits_per_pixel = (xwdval) image->bits_per_pixel;
	header.bytes_per_line = (xwdval) image->bytes_per_line;
	header.visual_class = (xwdval) win_info.visual->c_class;
	header.red_mask = (xwdval) win_info.visual->red_mask;
	header.green_mask = (xwdval) win_info.visual->green_mask;
	header.blue_mask = (xwdval) win_info.visual->blue_mask;
	header.bits_per_rgb = (xwdval) win_info.visual->bits_per_rgb;
	header.colormap_entries = (xwdval) win_info.visual->map_entries;
	header.ncolors = ncolors;
    header.window_width = (xwdval) image->width;
	header.window_x = absx;
	header.window_y = absy;
	header.window_bdrwidth = (xwdval) win_info.border_width;

	if (*(char *) &swaptest) 
        {
		_swaplong((char *) &header, sizeof(header));
		for (i = 0; i < ncolors; i++) 
            {
			_swaplong((char *) &colors[i].pixel, sizeof(signed int));
			_swapshort((char *) &colors[i].red, 3 * sizeof(short));
            }
        }
	(void) fwrite((char *) &header, sizeof(header), 1, out);
	(void) fwrite(win_name, win_name_size, 1, out);

	//Write out the color maps, if any 
	(void) fwrite((char *) colors, sizeof(XColor), ncolors, out);

	//Write out the buffer
	(void) fwrite(image->data, (int) buffer_size, 1, out);

	//free the color buffer
    if (ncolors > 0)
		free(colors);

	//Free window name string
	if (free_window_name)
		XFree(win_name);

	//Free image
	XDestroyImage(image);
    
    }


/*-h- INT image_size (XImage *image)
 *
 *    image  -  image id
 *
 *    Returns the image size
 */
INT image_size (XImage *image)
    {
	if (image_format != ZPixmap)
		return (image->bytes_per_line * image->height * image->depth);

	return (image->bytes_per_line * image->height);
    }

/*-h- VOID _swapshort (TEXT *bp, unsigned n)
 *
 *    bp   -  color buffer
 *    n    -  how much to swap
 *
 *    This function is used by ltx_xwud/dump_pixmap to swap color pixels
 */
VOID _swapshort (TEXT *bp, unsigned n)
    {
	char c;
	char *ep = bp + n;

	while (bp < ep) 
        {
        c = *bp;
        *bp = *(bp + 1);
        bp++;
        *bp++ = c;
        }
    }

/*-h- VOID _swaplong (TEXT *bp, unsigned n)
 *
 *    bp   -  color buffer
 *    n    -  how much to swap
 *
 *    This function is used by ltx_xwud/dump_pixmap to swap color pixels
 */
VOID _swaplong (TEXT *bp, unsigned n)
    {
	char c;
	char *ep = bp + n;
	char *sp;

	while (bp < ep) 
        {
		sp = bp + 3;
		c = *sp;
		*sp = *bp;
		*bp++ = c;
		sp = bp + 1;
		c = *sp;
		*sp = *bp;
		*bp++ = c;
		bp += 2;
        }
    }

/*-h- INT get_Xcolors (Display *display, XWindowAttributes *win_info, XColor **colors)
 *
 *    display   -  display id
 *    win_info  -  window att. structure passed in 
 *    colors    -  colors structure filled in
 *
 *    Get the XColors of all pixels in image - returns # of colors
 */
INT get_Xcolors (Display *display, XWindowAttributes *win_info, XColor **colors)
    {
	int i, ncolors;

	if (!win_info->colormap)
		return (0);

	if (win_info->visual->c_class == TrueColor ||
	    win_info->visual->c_class == DirectColor)
		return (0);	/* XXX punt for now */

	ncolors = win_info->visual->map_entries;

	if (!(*colors = (XColor *) malloc(sizeof(XColor) * ncolors)))
		return 0;

	for (i = 0; i < ncolors; i++)
		(*colors)[i].pixel = i;

	XQueryColors (display, win_info->colormap, *colors, ncolors);

	return (ncolors);
    }



