/*
    The GTKWave electronic waveform viewer
    Copyright (C) 2000-2002 AMULET Group, Department of Computer Science
    The University of Manchester, Oxford Road, Manchester, M13 9PL, UK

    This program is free software; you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation; either version 2 of the License, or
    (at your option) any later version.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program; if not, write to the Free Software
    Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA

    `fonts.h'
    Defaults for fonts

    $Id: fonts.h,v 1.2 2002/02/03 01:48:28 bardslea Exp $
*/

#ifndef WAVE_FONTS_H
#define WAVE_FONTS_H

#define WAVE_FONT_FOUNDRY "adobe"
#ifndef _MSC_VER
#define WAVE_FONT(family,size) \
	"-" WAVE_FONT_FOUNDRY "-" family "-*-r-*-*-" size "-*"
#else
#  define WAVE_FONT(family,size) \
	"-" WAVE_FONT_FOUNDRY "-" family "-medium-r-normal-*-" size "-*-*-*-*-*-*-*"
#endif


#define WAVE_FONT_SIGNAL_LARGE_PROP WAVE_FONT("times","15")
#define WAVE_FONT_SIGNAL_LARGE_MONO WAVE_FONT("courier","15")
#define WAVE_FONT_SIGNAL_SMALL_MONO WAVE_FONT("courier","14")
#define WAVE_FONT_WAVE_LARGE WAVE_FONT("courier","14")
#ifndef _MSC_VER
#  define WAVE_FONT_WAVE_SMALL WAVE_FONT("courier","10")
#else
#  define WAVE_FONT_WAVE_SMALL WAVE_FONT("courier","12")
#endif

#endif
