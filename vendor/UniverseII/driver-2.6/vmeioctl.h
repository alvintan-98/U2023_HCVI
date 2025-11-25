/*
    Some defines for ioctl calls used by universeII.c and vmelib.cpp
    Copyright (C) 2002 Andreas Ehmanns <ehmanns@iskp.uni-bonn.de>
 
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
    Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
*/

#define IOCTL_SET_CTL      0xF001
#define IOCTL_SET_BS       0xF002
#define IOCTL_SET_BD       0xF003
#define IOCTL_SET_TO       0xF004
#define IOCTL_PCI_SIZE     0xF005
#define IOCTL_SET_WINT     0xF007
#define IOCTL_GET_ADDR     0xF008
#define IOCTL_GET_IMAGE    0xF009
#define IOCTL_SET_SLAVE_TO 0xF00A
#define IOCTL_SET_IRQ      0xF00B
#define IOCTL_WAIT_IRQ     0xF00C
#define IOCTL_SET_OPT      0xF00D
#define IOCTL_TEST_ADDR    0xF00E
#define IOCTL_TEST_BERR    0xF00F
#define IOCTL_NEW_DCP      0xF010
#define IOCTL_ADD_DCP      0xF011
#define IOCTL_EXEC_DCP     0xF012
#define IOCTL_DEL_DCL      0xF013
#define IOCTL_REQUEST_DMA  0xF020
#define IOCTL_RELEASE_DMA  0xF021

#define IOCTL_RESET_ALL    0xF023
#define IOCTL_VMESYSRST    0xF024

#define IOCTL_SET_MBX      0xF100
#define IOCTL_WAIT_MBX     0xF101
#define IOCTL_RELEASE_MBX  0xF102
