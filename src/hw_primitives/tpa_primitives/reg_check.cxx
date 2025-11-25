/*******************************************************************************
 *  Copyright (C) LTX 2001.  All rights reserved.
 *
 *  Routine     : reg_check 
 *
 *  Created     : Jerry Wang 
 *
 *  Date        : July 18, 2001 
 *
 *  Purpose     : Execute register name and index checking. 
 ******************************************************************************/


#include <stdio.h>
#include <mtplib/ev_iostream.hxx>
#include <HWT_Primitives.hxx>
#include <primitives.h>

int element[LAST_REG];
boolean reg_check(int &dup_num)
{
 boolean found = FALSE;
  for (int ii = 1; evH_reg_info[ii-1].name != NULL; ii++)
     {
      if (evH_reg_info[ii-1].reg_enum > LAST_REG)
         found = TRUE;
      element[ii] = evH_reg_info[ii-1].reg_enum; 
      if (ii > 1)
         {
          for ( int jj = 1; jj<ii; jj++)
              {
                if (evH_reg_info[ii-1].reg_enum == element[jj]) 
                   {
                   if (evH_reg_info[jj-1].name == evH_reg_info[ii-1].name)
                      {
                        fprintf(stdout, "Register %s is duplicted.\n", evH_reg_info[jj-1].name);
                        dup_num++; 
                      } 
                   }
              } 
         }
     }
  return (found);
}

