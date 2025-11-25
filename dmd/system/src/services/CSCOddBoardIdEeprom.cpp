//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CSCOddBoardIdEeprom.cpp $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2008 Credence Systems Corporation
//
// Version: 1.0
// 
// Date:	
// Author:  Cheng-Wei Lee 
//
// Description: 
//             
//
// 04/14/07 CWL: Created
//

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include "DIBUCardImp.h"
#include "CSCOddBoardIdEeprom.h"

#define	PRINT_DEBUG_ENABLE	0
#define	UNIT_TEST_DEBUG_ENABLE	0

using namespace CSC;
using namespace CSC::Services;
using namespace CSC::Services::Dibu;

//********************************************************************
//*
//********************************************************************
#if (PRINT_DEBUG_ENABLE)
#define	PRINT(x)	do { printf x ; } while (0)
#else
#define	PRINT(x)	do ; while (0)
#endif

//**************************************************************************
//*
//**************************************************************************
CSCOddBrdEepromInterface::CSCOddBrdEepromInterface(void)
{

   m_dibu      = 0;
   m_spi_iface = 0;

}  // end CSCOddBrdEepromInterface

//**************************************************************************
//*
//**************************************************************************
CSCOddBrdEepromInterface:: ~CSCOddBrdEepromInterface(void)
{

   if (m_dibu) delete m_dibu;

}  // end ~CSCOddBrdEepromInterface


#if (UNIT_TEST_DEBUG_ENABLE)
//**************************************************************************
//* This main program is purely used for debugging, the code will be
//* controlled by compiling flag UNIT_TEST_DEBUG_ENABLE.
//*
//* If you intend to compile this program to be stand alone program, please
//* follow the following instructions.
//*   0. Open file makefile under same directory of this file for editing.
//*   1. Search the word ID_EEPROM_TEST.
//*   2. Read the comments of that section
//*   3. Uncomment that section
//*   4. Save the file.
//*   5. Type command line "make id_test" to generate executable.
//*   6. Type command line "$DMD/bin/id_eeprom_test" to run this program.
//**************************************************************************
int
main(int argc, char *argv[])
{

   CSCOddBrdEepromInterface *p = new CSCOddBrdEepromInterface();

   char 	     buffer1[64];
   char 	     buffer2[64];

   strcpy(buffer1, "this is the seri@al number test");
   memset(buffer2, 0, sizeof(buffer2)/2);

   if (p->setSerialNumber(0, buffer1)) {
      printf("***************************************************\n");
      if (p->getSerialNumber(0, buffer2)) {
         for (int i = 0; i < 32; i++) {
            printf("%c", buffer2[i]);
         }
         printf("\n");
      }
      else {
         printf("Fail to get serial number\n");
      }
   }
   else {
      printf("Fail to set serial number\n");
   }

   strcpy(buffer1, "this is the part@number test");
   memset(buffer2, 0, sizeof(buffer2)/2);

   if (p->setPartNumber(0, buffer1)) {
      printf("***************************************************\n");
      if (p->getPartNumber(0, buffer2)) {
         for (int i = 0; i < 32; i++) {
            printf("%c", buffer2[i]);
         }
         printf("\n");
      }
      else {
         printf("Fail to get part number\n");
      }
   }
   else {
      printf("Fail to set part number\n");
   }

   unsigned int ver1 = 8989;
   unsigned int ver2;

   if (p->setVersionNumber(0, ver1)) {
      printf("***************************************************\n");
      if (p->getVersionNumber(0, ver2)) {
         printf("ver=%u\n",ver2);
      }
      else {
         printf("Fail to get version number\n");
      }
   }
   else {
      printf("Fail to set version number\n");
   }

   unsigned int	rev1 = 5656;
   unsigned int rev2;

   if (p->setRevisionNumber(0, rev1)) {
      printf("***************************************************\n");
      if (p->getRevisionNumber(0, rev2)) {
         printf("rev=%u\n", rev2);
      }
      else {
         printf("Fail to set revision number\n");
      }
   }
   else {
      printf("Fail to set revision number\n");
   }

   unsigned int	 type1 = 123;
   unsigned int  type2;

   if (p->setBoardType(0, type1)) {
      printf("***************************************************\n");
      if (p->getBoardType(0, type2)) {
         printf("type=%u\n", type2);
      }
      else {
         printf("Fail to set board type\n");
      }
   }
   else {
      printf("Fail to set board type\n");
   }

   delete p;

   return 0;

} // end main
#endif  //  UNIT_TEST_DEBUG_ENABLE
