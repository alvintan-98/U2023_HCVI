////////////////////////////////////////////////////////////////////////////////////
//     Confidential and Proprietary.  Copyright 1989 by LTX/Trillium,             //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. // 
//                         All Rights Reserved.                                   //
//                                                                                // 
//  LTX/Trillium reserves all rights, title and interest with respect to copying, //
//   modification or the distribution of such software programs and associated    //
//   documentation.                                                               //
////////////////////////////////////////////////////////////////////////////////////
// photo - the next generation  6-4-90 VG
// Stipple class 7-11-90 VG

#include <stdlib.h>
#include <string.h>
#include "stipple.hxx"                   



Stipple::Stipple (const char *disk_file, Display *displayP, Window swid ) /* constructor */
{          
   if ( !disk_file ) return;   /* just instance a Photo object ... load later */
   if ( disk_file && ( strlen (disk_file) == 0 ) ) return; 
   load ( disk_file, displayP, swid );  
}  

Stipple::~Stipple () /* destructor */
{                       
  if ( dP )
    if ( stipple_pixmap )                     
      XFreePixmap ( dP, stipple_pixmap );  // dump bitmap 
}  

//Pixmap* Stipple::get_stipple()
//{ 
// return ( &stipple_pixmap ); 
//}

int Stipple::load (const char *disk_file, Display *displayP, Window swid ) /* parse spawner */
{
   int ret = 0;
   int hotx = 0, hoty = 0;

   dP = displayP;
   const char *real_disk_file = tr_find_file ( getenv ( "BITMAP_PATH" ), disk_file );
   if ( real_disk_file == NULL )  
   {
      fprintf ( stderr, "Stipple::load() cant find file %s ...do you have a BITMAP_PATH set ?\n",
          EV_NS(disk_file) );
      return ( False ); 
   }

   ret = XReadBitmapFile ( dP, swid, real_disk_file,
     &stipple_w, &stipple_h, &stipple_pixmap,  &hotx, & hoty );

   if ( ret != BitmapSuccess )
   {
      fprintf ( stderr, "Stipple::load(%s) had loading errors\n", EV_NS(disk_file) );
      return ( False ); 
   }  
   else 
   {
//      fprintf ( stderr, "Stipple::load(%s) ok, w= %d, h=%d\n",
//           EV_NS(disk_file), stipple_w, stipple_h );
      return ( True ); 
   }
}
                              










