/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
%                 EEEEE  N   N   CCCC   OOO   DDDD    EEEEE                   %
%                 E      NN  N  C      O   O  D   D   E                       %
%                 EEE    N N N  C      O   O  D   D   EEES                    %
%                 E      N  NN  C      O   O  D   D   E                       %
%                 EEEEE  N   N   CCCC   OOO   DDDD    EEEEE                   %
%                                                                             %
%                                                                             %
%                  Encode or Decode Color Runlength Packets                   %
%                                                                             %
%                                                                             %
%                                                                             %
%                           Software Design                                   %
%                             John Cristy                                     %
%                            January  1990                                    %
%                                                                             %
%                                                                             %
%  Copyright 1990 E. I. Dupont de Nemours & Company                           %
%                                                                             %
%  Permission to use, copy, modify, distribute, and sell this software and    %
%  its documentation for any purpose is hereby granted without fee,           %
%  provided that the above copyright notice appear in all copies and that     %
%  both that copyright notice and this permission notice appear in            %
%  supporting documentation, and that the name of E. I. Dupont de Nemours     %
%  & Company not be used in advertising or publicity pertaining to            %
%  distribution of the software without specific, written prior               %
%  permission.  E. I. Dupont de Nemours & Company makes no representations    %
%  about the suitability of this software for any purpose.  It is provided    %
%  "as is" without express or implied warranty.                               %
%                                                                             %
%  E. I. Dupont de Nemours & Company disclaims all warranties with regard     %
%  to this software, including all implied warranties of merchantability      %
%  and fitness, in no event shall E. I. Dupont de Nemours & Company be        %
%  liable for any special, indirect or consequential damages or any           %
%  damages whatsoever resulting from loss of use, data or profits, whether    %
%  in an action of contract, negligence or other tortious action, arising     %
%  out of or in connection with the use or performance of this software.      %
%                                                                             %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%
%
*/

/* History: 09/16/93 Modified for C++ - Neela */


#include "XtoPS_display.h"
#include <ctype.h>
#include <math.h>

/*
  Define declarations.
*/

#define MaxChannels  8

/*
  Typedef declarations.
*/

typedef struct ChannelDescriptor
{
  RunlengthPacket
    color,
    *packet;

  unsigned int
    color_count,
    runlength;
} ChannelDescriptor;

/*
  Global variables.
*/

static ChannelDescriptor
  channels[MaxChannels];

/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
%  I n i t i a l i z e C h a n n e l                                          %
%                                                                             %
%                                                                             %
%                                                                             %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  Function InitializeChannel allocates a global buffer to help keep track
%  of reading or writing runlength packets into image memory.  An integer
%  value is returned that specifies the channel number to read or write the
%  run-length encoded image.
%
%  The format of the InitializeChannel routine is:
%
%      channel_number=InitializeChannel(image);
%
%  A description of each parameter follows.
%
%    o channel_number:  The InitializeChannel routine returns this integer
%      value.  Use it as the channel parameter when invoking the ReadPacket
%      or WritePacket routines.
%
%    o image:  The address of a byte (8 bits) array of the run-length
%      encoded image.
%
%
*/
unsigned int InitializeChannel(RunlengthPacket *image)
{
  static unsigned char
    channel_number = 0;

  channel_number++;
  channel_number%=MaxChannels;
  channels[channel_number].packet=image;
  channels[channel_number].color_count=image->length+1;
  channels[channel_number].runlength=0;
  return(channel_number);
}

/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
%  W r i t e P a c k e t                                                      %
%                                                                             %
%                                                                             %
%                                                                             %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  Function WritePacket encodes RBG values into run-length packets.  The
%  function writes the packets on the specified channel and returns the
%  number of packets encoded.
%
%  The format of the WritePacket routine is:
%
%      number_packets=WritePacket(channel_number,red,green,blue,index,count)
%
%  A description of each parameter follows.
%
%    o number_packets:  An integer value that indicates the number of
%      packets encoded.  Note, this value may be zero is if the current
%      packet is only partially complete.
%
%    o channel_number:  An integer value that specifies the channel to
%      write the run-length encoded image.  This value is assigned by the
%      InitializeChannel routine.
%
%    o red:  A byte value representing the measure of the red
%      contribution.
%
%    o green:  A byte value representing the measure of the green
%      contribution.
%
%    o blue:  A byte value representing the measure of the blue
%      contribution.
%
%    o index:  A byte value representing the colormap index of the 
%      red, green, and blue contribution.
%
%    o count:  An integer value that is the number of pixels to write to
%      image memory of this combination of red, green, and blue.
%
%
*/
unsigned int WritePacket(unsigned int channel_number,
                         unsigned char red,
                         unsigned char green,
                         unsigned char blue,
                         unsigned short index,
                         unsigned int count)
{
  ChannelDescriptor
    *c;

  unsigned int
    packets;

  packets=0;
  c=channels+channel_number;
  if (c->runlength == 0)
    {
      /*
        Runlength is zero so copy pixels now.
      */
      c->runlength=count;
      c->packet->red=red;
      c->packet->green=green;
      c->packet->blue=blue;
      c->packet->index=index;
      packets++;
    }
  else
    if ((red == c->packet->red) &&
        (green == c->packet->green) &&
        (blue == c->packet->blue))
      c->runlength+=count;
    else
      {
        /*
          Transfer new group of pixels.
        */
        c->packet->length=(c->runlength-1);
        c->packet++;
        c->runlength=count;
        c->packet->red=red;
        c->packet->green=green;
        c->packet->blue=blue;
        c->packet->index=index;
        packets++;
      }
  if (c->runlength > MaxRgb)
    {
      /*
        Split up pixels if the runlength exceeds MaxRgb.
      */
      do
      {
        c->runlength-=(MaxRgb+1);
        c->packet->length=MaxRgb;
        c->packet++;
        c->packet->red=red;
        c->packet->green=green;
        c->packet->blue=blue;
        c->packet->index=index;
        packets++;
      }
      while (c->runlength > MaxRgb);
      if (c->runlength == 0)
        packets--;
  }
  c->packet->length=c->runlength-1;
  return(packets);
}
