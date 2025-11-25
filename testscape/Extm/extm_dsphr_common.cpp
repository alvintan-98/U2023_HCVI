//--------------------------------------------------------------------------------------------------------------------
// extm_dsphr_common.c
//--------------------------------------------------------------------------------------------------------------------
// 
// 2004-05-05 jvf   SPR 81994      - created
//--------------------------------------------------------------------------------------------------------------------



//--------------------------------------------------------------------------------------------------------------------
// INCLUDES
//--------------------------------------------------------------------------------------------------------------------
// C library
#include <ctype.h>

// wrapper
//#include "extm_dsphr_common.h"

// driver
#include "SystemInit.h"
#include "IDriver.h"                // for CHANNEL_MAP



//--------------------------------------------------------------------------------------------------------------------
// LoadBoardList
//--------------------------------------------------------------------------------------------------------------------
unsigned short LoadBoardList(const char *driverId, CHANNEL_MAP **map)
{
  // local variables
  FILE            *pf = NULL;
  unsigned short  bp;
  unsigned short  pnpb;
  unsigned short  board[128];
  unsigned short  bnum;
  unsigned short  b,p,l;
  char            driverID[10];
  char            string[1024];
  char            buffer[64];
  char            dir[1024];
  char            cfgname[2048];
  char            *ltx_extmlib;

	
  EnvisionGetLtxDir (dir);
//  ltx_extmlib=getenv ("LTX_EXTMLIB");
//  if (ltx_extmlib == 0)
    //sprintf(dir,"%s/extm/cx/bin/",ltx_path);
    //sprintf(dir,"/ltx/extm/cx/bin/");
//  else
//    sprintf(dir,"%s/cx/bin/",ltx_extmlib);

  // define config file based on tester type
  SYS_TYPE sys_type = StiIDriver::GetSysType();
  switch (sys_type)
  {
    case SYS_DMX:   sprintf (cfgname, "%s/cx/bin/ExtmStiDMX.cfg", dir); break;
    case SYS_COBRA: sprintf (cfgname, "%s/cx/bin/ExtmStiCXE.cfg", dir); break;
    case SYS_AMX:   sprintf (cfgname, "%s/cx/bin/ExtmStiAMX.cfg", dir); break;
    case SYS_MX:    sprintf (cfgname, "%s/cx/bin/ExtmStiMX.cfg", dir); break;
    case SYS_MX20C:    sprintf (cfgname, "%s/cx/bin/ExtmStiMX20C.cfg", dir); break;
    default:        sprintf (cfgname, "%s/cx/bin/ExtmSti.cfg", dir);    break;
  }

  // check for file
  if (( pf = fopen (cfgname, "r") ) == NULL)
  {
    printf ("EXTM FATAL ERROR: Unable to open config file (%s).\n", cfgname);
    return 0;
  }

  // parses file
  while (!feof(pf))
  {
    if (fgets (string, 1024, pf) == NULL)
    {
      printf ("EXTM FATAL ERROR: Unable to read config file.\n");
      fclose (pf);
      return 0;
    }

    bp = 0;
    while (driverId[bp] != '\0')
    {
      if (toupper(string[bp]) != toupper(driverId[bp]))
        break;
      bp++;
    }
    if (driverId[bp] != '\0')
      continue;

    /* Driver configuration found... */
    while (! isdigit(string[bp]))
      bp++;

    pnpb = 0;
    while (isdigit(string[bp]))
    {
      pnpb *= 10; pnpb += (string[bp] - '0');
      bp++;
    }

    if (pnpb == 0 || pnpb > 64)
    {
      printf ("EXTM FATAL ERROR: Unable to load \"pins per board\" value for \"%s\".\n", driverId);
      fclose (pf);
      return 0;
    }

     // printf ("DEBUG: Got PNPB Number for %s - %d.\n", driverId, pnpb);

    /* Load board list */
    bnum = 0;
    while (true)
    {
      while (! isdigit(string[bp]))
      {
        if (string[bp] == '\0')
        {
          /* Ok, let's finish this one... */

          (*map) = (CHANNEL_MAP *) malloc (sizeof(CHANNEL_MAP) * bnum * pnpb);

          l = 0;

          for (b = 0; b < bnum; b++)
            for (p = 0; p < pnpb; p++)
            {
              (*map)[l].slot = board[b];
              (*map)[l].pin = p+1;
              l++;
            }
      fclose (pf);
          return(l);
        }

        bp++;
      }

      board[bnum] = 0;

      while (isdigit(string[bp]))
      {
        board[bnum] *= 10; board[bnum] += (string[bp] - '0');
        bp++;
      }

      if (board[bnum] == 0 || board[bnum] > 128)
      {
        printf ("EXTM FATAL ERROR: Invalid board number (%d) found for \"%s\".\n", board[bnum], driverId);
        fclose (pf);
        return 0;
      }

     // printf ("DEBUG: Got board number %d for %s.\n", board[bnum], driverId );

      bnum++;
    }

    printf ("***************** YOU SHOULD NOT BE HERE!!!! ***************************\n");
    fclose (pf);
    return 0;
  }

  printf ("EXTM FATAL ERROR: Unable to locate configuration for \"%s\".\n", driverId);
  fclose (pf);

  return 0;
}

