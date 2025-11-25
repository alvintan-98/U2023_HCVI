/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1998, LTX Corporation.
 */

/* tc_ioctl.h ioctl calls for tc driver
 *
 * Revision History:
 *
 * 98-02-01 ctucker Created
 *
 */
#define	TC_MAX_MMAPSIZE	0x2000000	/* currenty 32 Meg */

#define TCIOC   ('P' << 8)
#define TCIOC_INTERRUPT  TCIOC | 1
#define TCIOC_RESET    TCIOC | 2
#define TCIOC_GET_TCIF_CMD  TCIOC | 3
#define TCIOC_CLEAR_TCIF_MSG_RDY TCIOC | 4
#define TCIOC_SET_TC_MSG_RDY TCIOC | 5
#define TCIOC_SEND_TC_CMD TCIOC | 6
#define TCIOC_GET_LBIF_TYPE TCIOC | 7
#define TCIOC_GET_NIC_TYPE TCIOC | 8
#define TCIOC_GET_ROM_REVISION TCIOC | 9
#define TCIOC_GET_ROM_VERSION TCIOC | 10
#define TCIOC_GET_BUILD_DATE TCIOC | 11
#define TCIOC_GET_BUILD_VERSION TCIOC | 12
#define TCIOC_SET_NIC_TYPE TCIOC | 13
#define TCIOC_GET_INTR_STATUS TCIOC | 15
#define TCIOC_GET_DEVICE_TYPE TCIOC | 16  /* see below */

#define TCIOC_GET_ROM_VME_PROT_LEV TCIOC | 18
#define TCIOC_GET_TCOS_VME_PROT_LEV TCIOC | 19
#define TCIOC_GET_TC_VME_PROT_LEV TCIOC | 20
#define TCIOC_SET_VME_PROT_LEV TCIOC | 21
#define TCIOC_GET_INT_VECTOR TCIOC | 22
#define TCIOC_ENABLE_SUNTC_SIG TCIOC | 23

/*LBIF and NIC type are taken from tc/get_nic_type.h*/
#ifndef XSNIC

/*LBIF type*/
#define NO_LBIF 0
#define LBIF 1
#define GLBIF 2

/*NIC type*/
#define NO_NIC  0 
#define APOLLO_NIC  1 
#define SNIC 2 
#define APOLLO_SNIC 3 
#define XSNIC   4 

#endif
/* Added this in fix to allow tc to accept/reject the first packet of a DSP
   message from the TCIF which was required for two headed operation.

   The changes made in the driver to support this fix require changes in the
   TCOS code as well as the TC driver. This means that if the new tc driver is
   installed in a tester, that it would not work with an older 5.8 release,
   and more importantly, would not work with old TC_ROM's.

   In addition, if the TCOS version of 5.8 with the accept/reject fix was
   running on a tester that did not have the latest version of the TC driver
   installed, we would still have the same bug.

   To resolve these problems which are actually changes to the VME Protocol;
   and to support future changes to the VME Protocol, we implemented the
   following:

   -----------------------------------------------------------------------
   We created the #define VME_PROTOCOL_LEVEL below. Currently defined as 1.
   
   The tcif/tc/tc_rom and tcvme/tc will be compiled with a vme_protocol_level
   (BYTE) varible that will be equal to the current VME_PROTOCOL_LEVEL.

   The current level of operation before the accept/reject change was made
   is defined as VME Protocol level 0.
   
   The TC driver will provide new IOCTL's that allow the TCIF to read the
   VME Protocol level that the tc/tc_rom/ and tc driver were compiled with.
   If the IOCTL fails, the TCIF will know that it is talking to a TC driver
   that supports only VME_Protocol Level 0. In this case, the TCIF should
   fault and report that the wrong TC driver is installed on the tester.

   The TC driver will support both VME Protocol level 0 and 1 (and all future
   protocol levels) as follows:

       When the driver is installed, it will come up in level 0. That is, it
       will work as originally designed. This means a new driver running with
       current TC_ROMS and a version of 5.8 previous to this fix will work fine,
       they simply will have the bug which this change fixes.

       When the IOCTL_GET_LBIF_TYPE is executed, the tc driver will revert to
       level 0 regardless of which level it was at before. This means that
       if the user switched from a new tcif (one that could control the tc
       driver level (see below) to an old version, that the tc driver would
       be forced back to level 0 when the TCIF requests the lbif type which
       is always done when the tcif is started.

   STS1 in the vme_control structure will be used to store the VME_Protocol
   level of the TC_ROM/TCOS. They will initialize this parameter as part of
   their start-up procedure.

   The new IOCTL TCIOC_GET_ROM_VME_PROT_LEV will first look at the ROM's version.
   If it is below the current level, it will return a value of zero since these
   roms do not support VME Protocol levels. If the version is above the current
   level, then the tc driver will return the value in STS1.

   The new IOCTL TCIOC_GET_TCOS_VME_PROT_LEV will return the value in STS1. We relie
   on STS1 being initialized to zero for versions of the TC that do not have the
   vme_protocol_level variable.

   The new IOCTL TCIOC_GET_TC_VME_PROT_LEV will return the value of VME_PROTOCOL_LEVEL
   that the TC driver was compiled with.

   The new IOCTL TCIOC_SET_VME_PROT_LEV will cause the tc driver to assume the
   level specified in the ioctl. If the level specified is beyond it's
   VME_PROTOCOL_LEVEL, the ioctl will fault.

   If either the TC_PROM or TCOS vme Protocol Level is higher than either the
   TC drivers maximum or the TCIF's maximum, the TCIF will log this as an error
   and die. The TC and TC_ROM will not adapt to a protocol level lower than that
   which they were compiled.
   
   When the TCIF is about to load the TCOS, it will get the TC_ROM protocol
   level and set the TC driver and itself to the same level. After the TCOS
   has been loaded, the TCIF will get its protocol level and set the tc driver
   and itself to match. Typically the TC and TCIF protocol level will always
   be the same, however the tc specified in sys_pwr_up may be from a different
   build or the TCIF may be started from a shell.

   NOTE: I need to look into the tc_boot program which actually loads the TCOS.
   
   */
#define VME_PROTOCOL_LEVEL 1

#define TC_STS2_NULL     0
#define TC_ACCEPT_NEEDED 1
#define TC_MSG_ACCEPT    2
#define TC_MSG_REJECT    3

/* Device types.
 *
 *  When /dev directory is built, it typically would be as follows:
 *
 *     /dev/tc0  is instance 0 of TC driver and is TC space
 *     /dev/tc1  is instance 1 of the driver and is A16 address space
 *     /dev/tc2  is either instance 2 or 3 of the driver depending upon whether
 *                there is an LBIF or GLBIF in the system
 *
 *  If, however, someone does a boot -r without a TC in the system, then the
 *  /dev assignments may come out as follows, depending upon /etc/path_to_inst:
 *
 *     /dev/tc0  is instance 1 of the driver and is A16 address space
 *     /dev/tc1  is either instance 2 or 3 of the driver depending upon whether
 *                there is an LBIF or GLBIF in the system
 *
 *  This would cause the SUNTC to try and open up the wrong driver (typically it would
 *  open /dev/tc2) to talk to the LBIF/GLBIF.
 *
 *  So, I have added an ioctl call (TCIOC_GET_DEVICE_TYPE) that the SUNTC can call
 *  and it will return the instance number which is associated with the entries in
 *  /usr/kernel/drv/tc.conf. The first entry is always 0, the second 1, etc.... and
 *  will never change.
 *
 *  The following defines will be returned to the ioctl call. When the SUNTC wants
 *  to open the LBIF/GLBIF, it will start with /dev/tc0 and see if it's the LBIF/GLBIF.
 *  It will continue with /dev/tc1, etc.... until it finds the LBIF/GLBIF (IS_LBIF or
 *  IS_GLBIF is returned).
 *
 *  RJN
 */

#define IS_A_TC   0
#define IS_A16    1
#define IS_LBIF   2
#define IS_GLBIF  3
