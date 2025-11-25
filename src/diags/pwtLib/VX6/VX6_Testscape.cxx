//******************************************************************************
//
//  Module : Testscape.cxx
//  Purpose: Source file for Testscape
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "Testscape.hxx"
#include <dlfcn.h>

void runTestscape(Vx6DiagContext& pwtctx)
                            {Testscape fxtest(pwtctx);    fxtest.Execute();}

Testscape::Testscape(Vx6DiagContext& Pwtctx) :
                        Vx6DiagTestObjectBase(Pwtctx), 
                        result(-1)
                        {
                           strcpy(DiagName, *Pwtctx.columnName);
                           ltxhome = getenv("LTXHOME");
                        };
typedef enum
{
  CCV_CHECKER = 0,
  CCV_CALIBRATION,
  CCV_VERIFY,
  CCV_TEST,
  CCV_NC
} VERIFY_TYPE;

typedef int (*STARTDIAG) (char *,int,VERIFY_TYPE,unsigned long *);


//------------------------------------------------------------------------------

void Testscape::Execute( void )
{
  int pex, slot;
  char   attr[100];
  void* handle;
  unsigned long  addr = 0;
  STARTDIAG StartDiag;
  
  Criteria.set(HexFormat);
  Criteria.setAttributeColumnTitle("Board Status");
  sprintf(attr, "Test: %s", DiagName) ;

  getwrapper();
  
  handle = dlopen(ck_path,RTLD_NOW | RTLD_NOLOAD );
  if (handle)
    {
       StartDiag = (STARTDIAG)dlsym(handle,"StartDiag"); 
       if (StartDiag)
       {
          for (pex = 0; pex < MaxPEC; pex++)
          {
             if(((boolean)(ev_ts->GetBdStatus(EVb_PECFX, ~0, pex) != INSTALLED)) ||
                (!pinInfo.isAvailable(pex*PINS_PER_PE)) || (tr_sp->reset_flag != EVs_RUN_MODE))
                continue;

             slot = (GenericInt_1 >= TR_NO_INT) ?  getslot(pex) : GenericInt_1;// Hack for now. Per slot check is not working for pecfx yet.
             switch (genericEnum)
             {
                case ts_checker:
                result = (*StartDiag)(DiagName,slot,CCV_CHECKER,NULL);
                break;
                case ts_calibration:
                result = (*StartDiag)(DiagName,slot,CCV_CALIBRATION,NULL);
                break;
                case ts_verify:
                result = (*StartDiag)(DiagName,slot,CCV_VERIFY,NULL);
                break;
                case ts_test:
                result = (*StartDiag)(DiagName,slot,CCV_TEST,NULL);
                break;
                case ts_nc:
                result = (*StartDiag)(DiagName,slot,CCV_NC,NULL);
                break;
                default:
                printf("Wrong execution type\n");
                return;
             }
             
             if (!Criteria.equal(pex,addr, attr, result,1))
                NumberOfFails++;
             NumberOfTests++;
             if (slot ==  GenericInt_1) return;
          }
       }
       else
       {
          printf("StartDiag fail.\n");
          NumberOfFails++;
          dlclose (handle);
       }
  
    }
  dlclose (handle);
  
} // Testscape::Execute */


Testscape::~Testscape(){};

void Testscape::getwrapper()
{
   if (ltxhome!=0)
      sprintf(ck_path,"%s/extm/cx/lib/extm_wrappers",ltxhome);
   else
      sprintf(ck_path,"/ltx/extm/cx/lib/extm_wrappers",ltxhome);
}

int getslot(int pec)
{
   int firstslot = 16;
   int slot      = 0;
   int range     = 8;
   int temp      = 0;
   temp = pec%range;
   switch (temp)
   {
      case 0:
      slot = firstslot;
      break;
      case 1:
      slot = firstslot + 2;
      break;
      case 2:
      slot = firstslot - 1;
      break;
      case 3:
      slot = firstslot + 3;
      break;
      case 4:
      slot = firstslot - 2;
      break;
      case 5:
      slot = firstslot + 4;
      break;
      case 6:
      slot = firstslot - 3;
      break;
      case 7:
      slot = firstslot + 5;
      break;
      default:
      slot = 16;
      break;
   }
   
   if ((24 <= pec) && (pec < 32))
   {slot = slot + 96;}
   else if ((16 <= pec) && (pec < 24))
   {slot = slot + 64;}
   else if ((8 <= pec ) && (pec < 16))
   {slot = slot + 32;}
   else if(( 0 <= pec) && (pec <8))
   {slot = slot;}

   
   return slot;
}
