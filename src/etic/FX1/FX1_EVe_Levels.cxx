/***************************************************************************

     Created:  Rajshri Kumar
     
     Module:   FX1_EVe_Levels.cxx

     Description:

     History:

*****************************************************************************/

#if TPA
#include <rtts_macros.h>
#include <tpa_context.h>
#endif
#include <FX1_tester_specific.hxx>
#include <etic/EVe_Levels.hxx>
#include <math.h>
#include <param_limits.h>
#include <tpa_stage3.h>

#define EVt_DUT_PINS  (const ev_RTLS_pin_type_flags)(PT_NORM | PT_HIGHVOLTAGE | PT_DCREF |  PT_MUX | PT_ANALOG)
  
#if !defined(EVX_TYPES_HXX)
#endif
extern float GetMinDVHDVLseparation (const EV_Pgid &pin_def);
extern float GetMinTCHTCLClampseparation (const EV_Pgid &pin_def);
#if TPA

static float EVe_get_VREF_val( const EV_Pgid &curPinDef)
{
    if( ev_conf.HasPinAttr(curPinDef, evAttr_PECHS)== TRUE || 
	ev_conf.HasPinAttr(curPinDef, evAttr_PECHD )== TRUE  ) {
	int Pin, ii= 0;
	int32 dummyRange= 0;
	float curVterm  = TR_NO_FLOAT;
	float firstVal  = TR_NO_FLOAT;
	float EpsilonValVTRM = reg_info[PEVTRM].rd_default_cal.cal_data1 * 2;
	float EpsilonValHVTRM = reg_info[PEHVTRM].rd_default_cal.cal_data1 * 2;
	bool firstValType = false; // false = VTERM, true = HVTRM
	bool currentValType = false; // false = VTERM, true = HVTRM

	evTestCh testCh;
	TPAPinIterator PinLoop(curPinDef );
	ii = 0;
	while ((Pin = PinLoop.Next()) != TR_NULL_PIN) {
	    TPASinglePinIterator SLoop(Pin);
	    while(( testCh = SLoop.Next()) != TR_NULL_PIN) {
		int chan = testCh.Get();
		if(( chan >= 0) && ( chan < MAX_TESTER_PINS)) {
		    if( tpa_dpr->GetCachedTermMode( chan ) == 0 ) {
			// Not in HVTERM mode
			evRead(PEVTRM, testCh, curVterm, dummyRange);
			currentValType = false;
			if( ii == 0 ) {
			    firstVal = curVterm;
			    firstValType = false;
			}
			ii++;
		    } 
		    else {
			//In HVTERM mode
			evRead(PEHVTRM, testCh, curVterm, dummyRange);
			currentValType = true;
			if( ii == 0 ) {
			    firstVal = curVterm;
			    firstValType = true;
			}
			ii++;
		    }
		    float diffVal = firstVal - curVterm;
		    if( diffVal < 0.0 ) 
			diffVal = -diffVal;

		    // If the firstValType is HVTT, we have to use HVTT Epsilon
		    if (firstValType == true) {
			if( diffVal > EpsilonValHVTRM ) {
			    curVterm = TR_MULTI_FLOAT;
			    return curVterm;
			}
		    }
		    else {
			// Else based on the currentValType, use appropriate Epsilon
			float Epsilon = (currentValType == true) ? EpsilonValHVTRM : EpsilonValVTRM;
			if( diffVal > Epsilon ) {
			    curVterm = TR_MULTI_FLOAT;
			    return curVterm;
			}
		    }
		}
	    }
	}
	return curVterm;
    }
    int32 dummy_range = 0; 
    float curVterm    = 0.0;
    return (evRead((reg_names)EVp_VREF, curPinDef, curVterm, dummy_range));
}

tr_error_codes_t EVe_Levels::
GetLevels()
{
    Region_Timer rt( "GetLevels", __FILE__, __LINE__, this );
    int32 dummy_range = 0; 

    TR_DEBUG12(TR_GET_LEVELS,BIT_0,0,
	       "EVe_Levels::GetLevels(%d, 0x%x, 0x%x, 0x%x, 0x%x, 0x%x, 0x%x, 0x%x, 0x%x, 0x%x, 0x%x, 0x%x)",
	       (int)PinDef, &Vil, &Vih, &Vol, &Voh, &Iol, &IolRange, &Ioh, &IohRange, &Vref, &Tcl, &Tch);
    TR_DEBUG2(TR_GET_LEVELS,BIT_0,0," head = %d type = %d",
	      cxt->test_head, ev_conf.GetHeadType(cxt->test_head));

    if (&Vil != NULL)           /* if requested */
	Vil = evRead((reg_names)EVp_VIL, PinDef, Vil, dummy_range);

    if (&Vih != NULL)           /* if requested */
	Vih = evRead((reg_names)EVp_VIH, PinDef, Vih, dummy_range);

    if (&Vol != NULL)           /* if requested */
        Vol = evRead((reg_names)EVp_VOL, PinDef, Vol, dummy_range);

    if (&Voh != NULL)           /* if requested */
        Voh = evRead((reg_names)EVp_VOH, PinDef, Voh, dummy_range);

    if (&Iol != NULL)           /* if requested */
	Iol = evRead((reg_names)EVp_IOL, PinDef, Iol, dummy_range);

    if (&Ioh != NULL)           /* if requested */
	Ioh = evRead((reg_names)EVp_IOH, PinDef, Ioh, dummy_range);

    if (&Vref != NULL)          /* if requested */
        Vref = EVe_get_VREF_val( PinDef );

    if (&Vterm != NULL) 
        Vterm = evRead(PEVTRM, PinDef, Vterm, dummy_range);
    
    if (&IohRange != NULL)        /* if requested */ 
	IohRange = reg_info[(int)EVp_IOH].min_limit;

    if (&IolRange != NULL)         /* if requested */
        IolRange = reg_info[(int)EVp_IOL].max_limit;

    if (&Tch != NULL)           // if requested 
	Tch = evRead((reg_names)EVp_TCHI, PinDef, Tch, dummy_range);

    if (&Tcl != NULL)           // if requested 
	Tcl = evRead((reg_names)EVp_TCLO, PinDef, Tcl, dummy_range);

    TR_DEBUG0(TR_GET_LEVELS,BIT_0,0,"EVe_Levels::GetLevels complete");

    if (Vil == TR_MULTI_FLOAT || Vih == TR_MULTI_FLOAT || Vol == TR_MULTI_FLOAT
	|| Voh == TR_MULTI_FLOAT || Iol == TR_MULTI_FLOAT || IolRange == TR_MULTI_FLOAT
	|| Ioh == TR_MULTI_FLOAT || IohRange == TR_MULTI_FLOAT || Vref == TR_MULTI_FLOAT
	|| Tcl == TR_MULTI_FLOAT || Tch == TR_MULTI_FLOAT
	|| Vterm == TR_MULTI_FLOAT
	)
        return (EVe_MULTI_VALUES);
    else
        return (EVe_NO_ERROR);
}


void EVe_Levels::
SetLevels()
{

   Region_Timer rt( "SetLevels", __FILE__, __LINE__, this );
    TR_DEBUG12(TR_LEVELS,BIT_0,0,"EVe_Levels::SetLevels(%d, %f, %f, %f, %f, %f, %f, %f, %f, %f, %f, %f)",
                (int)PinDef, Vil, Vih, Vol, Voh, Iol, IolRange, Ioh, IohRange, Vref, Tcl, Tch);
    TR_DEBUG2(TR_LEVELS,BIT_0,0,"  head = %d type = %d",
                cxt->test_head, ev_conf.GetHeadType(cxt->test_head));

    int32 dummy_range = 0; 

    if (ev_conf.HasPinAttr(PinDef, evAttr_PECHV) && IsDiagFlagSet()){    
    if ((F_SPECIFIED(Tch)) || (F_SPECIFIED(Tcl)))
	evWrite(DCLCR, PinDef, EVr_TERMINTAION_CLAMP_ENABLE);
    }
	
    if (F_SPECIFIED(Tch)){
	evWrite((reg_names)EVp_TCHI, PinDef, Tch, dummy_range);
    }	
    
    if (F_SPECIFIED(Tcl)){
	evWrite((reg_names)EVp_TCLO, PinDef, Tcl, dummy_range);
    }
    
    if (F_SPECIFIED(Vil)){
	evWrite((reg_names)EVp_VIL, PinDef, Vil, dummy_range);
	evWrite(PEVPDN, PinDef, Vil, dummy_range);
    }
    
    if (F_SPECIFIED(Vih)){
	evWrite((reg_names)EVp_VIH, PinDef, Vih, dummy_range);
	evWrite(PEVPUP, PinDef, Vih, dummy_range);	
    }

    if (F_SPECIFIED(Vol))	  
	evWrite((reg_names)EVp_VOL, PinDef, Vol, dummy_range);
	
    if (F_SPECIFIED(Voh))
	evWrite((reg_names)EVp_VOH, PinDef, Voh, dummy_range);
    
    if (F_SPECIFIED(Ioh)) {
	if (Ioh > 0.0)
	    Ioh *= -1;
	evWrite((reg_names)EVp_IOH, PinDef, Ioh, dummy_range);
    }

    if (F_SPECIFIED(Iol)) {
	if (Iol < 0.0)
	    Iol *= -1;
	evWrite((reg_names)EVp_IOL, PinDef, Iol, dummy_range);
    }
	
    if (F_SPECIFIED(Vref)){
      if (F_SPECIFIED(Vterm)){       
	evWrite((reg_names)EVp_VREF, PinDef, Vref, dummy_range);
        evWrite(PEVTRM, PinDef, Vterm, dummy_range);
        evWrite(PEHVTRM, PinDef, Vterm, dummy_range);
      }
      else{
	evWrite((reg_names)EVp_VREF, PinDef, Vref, dummy_range);
        evWrite(PEVTRM, PinDef, Vref, dummy_range);
        evWrite(PEHVTRM, PinDef, Vref, dummy_range);
      }
      
    }
    
    if (F_SPECIFIED(Vterm)){
      evWrite(PEVTRM, PinDef, Vterm, dummy_range);
      evWrite(PEHVTRM, PinDef, Vterm, dummy_range);
    }     
 
    TR_DEBUG0(TR_LEVELS,BIT_0,0,"EVe_Levels::SetLevels complete");
}

void EVe_Levels::
Execute()
{
    if (Action == SET)
	SetLevels();
    else
	return_val = GetLevels();
}
#endif

#if !defined(TPA)

float check_VREF_constraint(float value, const EV_Pgid& unit) {
    if ((value == EV_MIN_CONSTRAINT) || (value == EV_MAX_CONSTRAINT)) {

     if ( (EV_CURTP -> HasPinAttr (unit, evAttr_PECHD) == TRUE) || (EV_CURTP -> HasPinAttr (unit, evAttr_PECHS) == TRUE) ){

       if( evFloatGT(reg_limits[EVp_VREF].max_limit, value) ){ //if greater than 6.5V then make sure pins are in HVTERM mode
	  EV_Pgid pin;
	  int ii = 0, pinTC = 0;
	  for( ii = 0; ii < unit.NumPins(); ii++ ){
	     pin = unit.GetPgid(ii);
	     pinTC = pin.GetTCNum();
	     if( tr_tpa[0].tpa_dpr->GetCachedTermMode(pinTC) == 0 ){//found tch not in HVTERM mode therefore using VREF constraints
		return(EVe_BaseEtic::GetConstraint((reg_names)EVp_VREF,value,unit));
	     }
	  }       
	  return(EVe_BaseEtic::GetConstraint((reg_names)EVp_HVTRM,value,unit));
       }
     }
     return(EVe_BaseEtic::GetConstraint((reg_names)EVp_VREF,value,unit));
    }
    return(value);
}


boolean EVe_Levels::
ParamCheck() const
{
  float sepration_dvh = GetMinDVHDVLseparation (PinDef);
  float sepration_tch = GetMinTCHTCLClampseparation (PinDef);

  if (ETIC_NEED_PARAM_CHECK() && Action==GET)
        if (BadParameter((reg_names)EVp_PIN_DEF,(int)PinDef,PinDef))
            return(FALSE);
  if (ETIC_NEED_PARAM_CHECK() && Action==SET){
      if (BadParameter((reg_names)EVp_PIN_DEF,(int)PinDef,PinDef))
	  return(FALSE);
      
      if (BadParameter((reg_names)EVp_VOL,Vol,PinDef) ||
	  BadParameter((reg_names)EVp_VOH,Voh,PinDef) ||
	  BadParameter((reg_names)EVp_IOH,Ioh,PinDef) ||
	  BadParameter((reg_names)EVp_IOL,Iol,PinDef) ||
	  BadParameter((reg_names)EVp_TCHI, Tch,(reg_names)EVp_TCLO, Tcl,evFloatFloor(sepration_tch),PinDef,EVp_GREATER_THAN) || 
	  BadParameter((reg_names)EVp_VIH,Vih,(reg_names)EVp_VIL,Vil,evFloatFloor(sepration_dvh),PinDef,EVp_GREATER_THAN) ||
	  BadParameter((reg_names)EVp_VREF,Vref,PinDef)||
	  BadParameter((reg_names)EVp_VTRM,Vterm,PinDef)
	  )
	  return(FALSE);
  }
  return(TRUE);
}

#endif //!TPA
