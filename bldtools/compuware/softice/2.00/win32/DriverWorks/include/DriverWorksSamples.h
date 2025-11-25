/* DriverWorksSamples.h - default resource compiler definitions for samples
/=============================================================================
/
/ Compuware Corporation
/ NuMega Lab
/ 9 Townsend West
/ Nashua, NH 03060  USA
/
/ Copyright (c) 2000 Compuware Corporation. All Rights Reserved.
/ Unpublished - rights reserved under the Copyright laws of the
/ United States.
/
/=============================================================================
*/

#define VER_FILEFLAGSMASK			VS_FFI_FILEFLAGSMASK
#define VER_FILEOS          		VOS_NT_WINDOWS32
#define VER_FILEFLAGS				0

#define VER_COMPANYNAME_STR 		"Compuware Corporation"
#define VER_PRODUCTNAME_STR 		"DriverStudio"
#define VER_LEGALCOPYRIGHT_YEARS    "2000"
#define VER_LEGALCOPYRIGHT_STR		"Copyright (C) Compuware Corporation" VER_LEGALCOPYRIGHT_YEARS
#define VER_LEGALTRADEMARKS_STR     ""
#define VER_PRODUCTVERSION			2,00,000,000
#define VER_PRODUCTVERSION_STR		"2.00"
#define VER_FILEVERSION				VER_PRODUCTVERSION
#define VER_FILEVERSION_STR			VER_PRODUCTVERSION_STR
#define VER_PRODUCTVERSION_DW       (0x01000000 | VER_PRODUCTBUILD)

#define VER_FILETYPE				VFT_DRV
#define VER_FILESUBTYPE				VFT2_DRV_SYSTEM
