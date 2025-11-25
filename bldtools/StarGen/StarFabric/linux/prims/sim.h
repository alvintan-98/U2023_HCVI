#ifndef __PRIM_SIM_H__
#define __PRIM_SIM_H__

/*
 *  This program is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU General Public License
 *  as published by the Free Software Foundation; either version 2
 *  of the License, or (at your option) any later version.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA  
 *  02111-1307, USA.
 */
/*
 * @(#)$RCSfile: sim.h,v $ $Revision: 1.2 $ (StarGen) $Date: 2001/04/20 01:43:19 $
 */

U32 SIM_OpenSocket(PS8 server, S32 socket);
void SIM_CloseSocket();
S8 SIM_ReadCfg8(U32 u32Tag,U8 u8Offset, PU8 u8Data);
S8 SIM_ReadCfg16(U32 u32Tag,U8 u8Offset,PU16 u16Data);
S8 SIM_ReadCfg32(U32 u32Tag,U8 u8Offset,PU32 u32Data);
S8 SIM_WriteCfg8(U32 u32Tag,U8 u8Offset,PU8 u8Data);
S8 SIM_WriteCfg16(U32 u32Tag,U8 u8Offset,PU16 u16Data);
S8 SIM_WriteCfg32(U32 u32Tag,U8 u8Offset,PU32 u32Data);
S8 SIM_ReadMem8(U32 address, PU8 pu8Data);
S8 SIM_ReadMem16(U32 address, PU16 pu16Data);
S8 SIM_ReadMem32(U32 address, PU32 pu32Data);
S8 SIM_WriteMem8(U32 address, PU8 pu8Data);
S8 SIM_WriteMem16(U32 address, PU16 pu16Data);
S8 SIM_WriteMem32(U32 address, PU32 pu32Data);
S8 SIM_ReadIO8(U32 address, PU8 pu8Data);
S8 SIM_ReadIO16(U32 address, PU16 pu16Data);
S8 SIM_ReadIO32(U32 address, PU32 pu32Data);
S8 SIM_WriteIO8(U32 address, PU8 pu8Data);
S8 SIM_WriteIO16(U32 address, PU16 pu16Data);
S8 SIM_WriteIO32(U32 address, PU32 pu32Data);
U32 SIM_AllocatePhysicalMemory(U32, PU32, S32);
S8 SIM_FreePhysicalMemory(U32);
S8 SIM_Access(U8 cmd, U32 address, U16 byteEnables, U32 dwords, PU32 pu32Data);
U32 SIM_mkCfgAddress(U8 BusNum, U8 DevNum, U8 FuncNum, U8 RegisterOffset);
S8 SIM_FindDevice(U16 vendor, U16 device, PU32 returnData, PS32 status);
void SIM_SetLogging(U32);

/*
 */

#endif
