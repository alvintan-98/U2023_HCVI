
#include <VarSupport.h>
#include "cpmu_x.h"
#include "dev/UTLDigitalSupport.h"
#include "dev/UTL_LevelsSupport.h"
#include "target_name.h"

using namespace std;

extern bool LtxSoftwareUnitTest;

static CPMU_X_DRIVER *CPMU_XDriver = NULL;

static UTL_PROPERTY_MANAGER* cpmuPropertyManager = NULL;
static UTL_PROPERTY_MANAGER* oviPropertyManager = NULL;
static UTL_PROPERTY_MANAGER* digPropertyManager = NULL;
static UTL_PROPERTY_MANAGER* sysPropertyManager = NULL;

static UTL_DELAY_MANAGER*  cpmuDelayManager = UTL_DELAY_MANAGER::GetDelayManager();

//////////////////// Start Measure Stuff ////////////////////////////////////
std::vector<cpmu_x_meas_element*> MeasElementVector;
FloatM1D      StartMeasureResultM1D(1, 0.0);    // Gets resized before use.
FloatM2D      StartMeasureResultM2D(1,1, 0.0);  // Gets resized before use.
utl_IPinML    StartMeasurePins;
int           StartMeasureValidResult = 0;  // 0 - Invalid, 1 - M1D valid, 2 - M2D valid
UnsignedM1D   StartMeasureSamples(1,1);

static PINTYPE_TYPE CArrNullAndDSPTypes[] = { PINTYPE_DSP_PIN, PINTYPE_NULL_PIN };
static PINTYPE_TYPE CArrNullAndDigitalTypes[] = { PINTYPE_DIGITAL_PIN, PINTYPE_NULL_PIN };

static PintypeTypeS1D NullAndDSPTypes = CArrNullAndDSPTypes;
static PintypeTypeS1D NullAndDigitalTypes = CArrNullAndDigitalTypes;

#define DEBUG_FLAG false
#define OVI_VCLAMP_SEPARATION	(16 * 0.04)

const int CPMU_PINMAP_INDEX = 1;

const int MAX_CPMU = 8; //OVI1,OVI2, OVI65, OVI66, OVI129, OVI130, OVI193 and OVI194
const int FX_MAX_TESTER_PINS = 1024;
const int FX_PINS_PER_QUAD   = 256;
const int MAX_CAGE_SLOTS     = 32;

static int OVI1_index[4];
static int OVI2_index[4];

// When a cpmu_x_meas_element is deleted, all the dynamic pins need to be released first
cpmu_x_meas_element::~cpmu_x_meas_element()
    {
    PinMLIter          piter;
    bool               release_ok = true;
    utl_IPinML OviIPins = UTL_GetInternalPinML(OviPinML);
    utl_IPinML DigIPins = UTL_GetInternalPinML(DigPinML);
    
    for (piter = OviPinML.Begin(); !piter.End(); ++piter)
        {
        if (UTL_IsDynamicPin(*piter))
            {
            release_ok = UTL_DeallocDynamicPin(*piter);
            if (!release_ok)
                {
                const PinML errorPin(*piter);
                UTL_ReportError(UTL_ERR_DELETE_NOT_ALLOWED, "Error releasing dynamic pin",
                                errorPin, UTL::NO_SITES, UTL_VOID, __FILE__, __LINE__);
                }
            }
        }

    for (piter = DigPinML.Begin(); !piter.End(); ++piter)
        {
        if (UTL_IsDynamicPin(*piter))
            {
            release_ok = UTL_DeallocDynamicPin(*piter);
            if (!release_ok)
                {
                const PinML errorPin(*piter);
                UTL_ReportError(UTL_ERR_DELETE_NOT_ALLOWED, "Error releasing dynamic pin",
                                errorPin, UTL::NO_SITES, UTL_VOID, __FILE__, __LINE__);
                }
            }
        }
    }
cpmu_x_meas_element::cpmu_x_meas_element (PinM& opin, PinM& dpin, int omask, bool serial)
        {
        OviPinML = opin;
        DigPinML = dpin;
        oviMask = omask;
        siteSerialize =serial;
        }

cpmu_x_meas_element::cpmu_x_meas_element (const cpmu_x_meas_element& me) 
        {
        OviPinML = me.OviPinML;
        DigPinML = me.DigPinML;
        oviMask = me.oviMask;
        siteSerialize = me.siteSerialize;
        }

cpmu_x_meas_element::cpmu_x_meas_element () 
        {
        oviMask = 0;
        siteSerialize = false;
        }

cpmu_x_meas_element::cpmu_x_meas_element (int omask, bool serial)
        {
        oviMask = omask;
        siteSerialize = serial;
        }

// Need to delete the cpmu_x_meas_elements the vector points to in order to
// deallocate the dynamic pins it contains

void release_MeasElementVector()
    {
    std::vector<cpmu_x_meas_element*>::iterator me_ptr;

    for (me_ptr = MeasElementVector.begin(); me_ptr != MeasElementVector.end(); me_ptr++)
        delete *me_ptr;
    }


void dump_cpmu_measure_setup_struct( UTL_CPMU_MEASURE_SETUP_STRUCT val )
    {
    /*
    UTL_CPMU_MEASURE_SETUP_TASK Task;
    const VIForceMeasureTypeS1D& ForceMeasureType; 
    const MeasureMethodS& MeasureMethod;
    const FloatM1D& ForceValue;
    const FloatM1D& ClampMaxValue;
    const FloatM1D& ClampMinValue;
    const VIConnectSequenceS1D& ConnectSequence;
    const FloatS& SettlingDelay;
    const FloatM1D& MeasureRange;
    const VIMeasureModeS1D& MeasureMode;
    const UnsignedM1D& Samples;
    const FloatM1D& MeasureDelay;	
    */
    printf("\n\n---------- Measure Setup Struct ---------------\n");
    printf("\tTask: \t %d\n", val.Task);
    cout << "Meas Method: " << val.ForceMeasureType << endl;
    cout << "Meas Method : " << val.MeasureMethod << endl;
    cout << "Meas Force Value : " << val.ForceValue << endl;
    cout << "Meas ClampMaxValue : " << val.ClampMaxValue << endl;
    cout << "Meas ClampMinValue : " << val.ClampMinValue << endl;
    cout << "Meas Connect Sequence : " << val.ConnectSequence << endl;
    cout << "Meas Settling Delay : " << val.SettlingDelay << endl;
    cout << "Meas Range : " << val.MeasureRange << endl;
    cout << "Meas Mode : " << val.MeasureMode << endl;
    cout << "Meas Samples : " << val.Samples << endl;
    cout << "Meas Delay : " << val.MeasureDelay << endl;
    printf("\n---------- Measure Setup Struct ---------------\n\n");
    }

void dump_cpmu_measure_element_array()
    {
    std::vector<cpmu_x_meas_element*>::iterator me_ptr;

    int i = 0;

    for (me_ptr = MeasElementVector.begin(); me_ptr != MeasElementVector.end(); me_ptr++)
        {
        cout << "Measure Vector[" << i++ << "]" << endl;
        cout << "    Ovi    " << (*me_ptr)->OviPinML << endl;
        cout << "    Dig    " << (*me_ptr)->DigPinML << endl;
        cout << "    mask   " << hex <<(*me_ptr)->oviMask << endl;
        cout << "    serial " << (*me_ptr)->siteSerialize << endl;
        }
    }

void dump_cpmu_measure_answer_array()
    {
    // //////////////////// Start Measure Stuff ////////////////////////////////////
    // std::vector<cpmu_x_meas_element> MeasElementVector;
    // FloatM1D      StartMeasureResultM1D(1, 0.0);    // Gets resized before use.
    // FloatM2D      StartMeasureResultM2D(1,1, 0.0);  // Gets resized before use.
    // utl_IPinML    StartMeasurePins;
    // int           StartMeasureValidResult = 0;  // 0 - Invalid, 1 - M1D valid, 2 - M2D valid
    // UnsignedM1D   StartMeasureSamples(1,1);
    
    cout << "\n=============== Measure Result Globals =====================" << endl;
    if (StartMeasureValidResult == 1)
        {
        cout << "Single dimension array result\n" << StartMeasureResultM1D << endl;
        }
    else if (StartMeasureValidResult == 2)
        {
        cout << "Double dimension array result\nSamples\n" << StartMeasureSamples << endl;
        cout << "Results\n" << StartMeasureResultM2D << endl;
        }
    else
        cout << "No valid measure result" << endl;
    }

////////////////////////////////////////////////////////////////////////////////
// Copy function to copy one FloatM2D to another using pin indexes
//
// Pulled out so it can be optimized later
//   There is a utl_IRWFloatM2DIter defined, but I can't find any usage info
////////////////////////////////////////////////////////////////////////////////
void pin_copy_M2D(const FloatM2D& src,  FloatM2D& dst, const utl_IPinML& pins)
    {
    utl_IPinMLIter    piter;

    for (piter = pins.Begin() ; !piter.End() ; piter++)
        {
        SITE site    = (*piter).GetSite();
        int  pindex  = (*piter).GetPinIndex();

        // Try straight copy once site and pin are taken into account
        // Should be FloatS1D = FloatS1D
        dst[site][pindex] = src[site][pindex];
        }
    }

////////////////////////////////////////////////////////////////////////////////
// Copy function to copy one FloatM1D to another using pin indexes
//
// Pulled out so it can be optimized later
////////////////////////////////////////////////////////////////////////////////
void pin_copy_M1D(FloatM1D& src,  FloatM1D& dst, const utl_IPinML& pins)
    {
    utl_IPinMLIter    piter;
    utl_IRWFloatM1DIter srcIter(src, piter);
    utl_IRWFloatM1DIter dstIter(dst, piter);

    for (piter = pins.Begin(); !piter.End(); piter++) 
        {
        *dstIter = *srcIter;
        }
    }

////////////////////////////////////////////////////////////////////////////////
// Average function to average the samples in an FloatM2D into an FloatM1D because
// the MATH.Average bif returns a FloatM
//
// Pulled out so it can be optimized later
////////////////////////////////////////////////////////////////////////////////
void pin_avg_M2D(const FloatM2D& src,  FloatM1D& dst, const utl_IPinML& pins)
    {
    utl_IPinMLIter    piter;

    for (piter = pins.Begin() ; !piter.End() ; piter++)
        {
        SITE site    = (*piter).GetSite();
        int  pindex  = (*piter).GetPinIndex();

        dst[site][pindex] = MATH.Average(src[site][pindex]);
        }
    }

////////////////////////////////////////////////////////////////////////////////
//   VALIDATE OVI VCLAMP SEPARATION
////////////////////////////////////////////////////////////////////////////////
// Need a 4% (0.64V) separation between the two voltage clamps

bool ValidateOviVClamps(const PinML& pins, FloatM1D Vclampmin, FloatM1D Vclampmax)
    {
    utl_IPinML ovi_pins = UTL_GetInternalPinML (pins);
    
    // Let's say we have interdependent clamps. First check if they are single-valued for improved performance:
    if ( Vclampmin.GetDataConfig() == SV_SCALAR_S && Vclampmax. GetDataConfig() == SV_SCALAR_S )
        {
        //printf("inside ValidateVClamps  SV_SCALAR_S \n");
        
        if ( (Vclampmax.GetScalarValue() - Vclampmin.GetScalarValue()) < OVI_VCLAMP_SEPARATION )
            {
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,                             
                            "Voltage Clamp separation out of range.", 
                            UTL_VOID,						// no pin
                            NO_SITES,						// no sites
                            oviPropertyManager->GetPropertyName(VI_PR_VCLAMP_MIN),
                            Vclampmin,
                            oviPropertyManager->GetPropertyName(VI_PR_VCLAMP_MAX),
                            Vclampmax,
                            "Min constraint",
                            FloatS(OVI_VCLAMP_SEPARATION),
                            __FILE__, __LINE__);
            return false;                   
            }
        }
    else
        {		// The clamps are not single valued, we have to iterate:
        utl_IPinMLIter      piter;
        utl_IRFloatM1DIter  maxiter (Vclampmax, piter), miniter (Vclampmin, piter);
        for ( piter = ovi_pins.Begin(); !piter.End(); piter++ )
            {
            if ( (*maxiter - *miniter) < OVI_VCLAMP_SEPARATION )
                {
                UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,                                                         
                                 "Voltage clamp separation too small.", 
                                     *piter,         
                                 "Value",        FloatS(fabs(*maxiter - *miniter)),
                                 "Constraint",   FloatS(OVI_VCLAMP_SEPARATION),
                                 __FILE__, __LINE__);
                return false;
                }		 //if *maxiter - *miniter   
            }
        
        }
    return true;
    }



bool ValidateUserConstraints(const utl_IPinML& pins, PINTYPE_CONSTRAINT_TYPE ctype, const FloatM1D& value)
    {
    utl_IPinMLIter piter;
    utl_IRFloatM1DIter valueIter (value, piter);

    for (piter = pins.Begin(); !piter.End(); piter++)
        {
        unsigned pin_type_id 	= (*piter).GetPinTypeID();    
	if (pin_type_id == utl_PinSRec::MaxPinTypeID)  // Happens if pin not from adaptor board.
            continue;       
        UTLPinType PT (pin_type_id);
        if (PT.Valid())
            {
            FloatS csmin, csmax;
            if (PT.GetUserConstraints (ctype, csmin, csmax))
         	{
                if (csmax != UTL_VOID)  //There is a value
                    {
                    if (csmax < *valueIter)
                        {
                        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, 
                                        "Value out of pin type constraints range",
                                        *(cpmuPropertyManager->GetCurrentPins()), 
                                        UTL::NO_SITES, "Value", value, 
                                        "Min", csmin, "Max", csmax, __FILE__, __LINE__);
                        return (false);
                        }
                    }
                if (csmin != UTL_VOID)  //There is a value
                    {
                    if (csmin > *valueIter)
                        {
                        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, 
                                        "Value out of pin type constraints range",
                                        *(cpmuPropertyManager->GetCurrentPins()), 
                                        UTL::NO_SITES, "Value", value, 
                                        "Min", csmin, "Max", csmax, __FILE__, __LINE__);
                        return(false);
                        }
                    }
                }
            }
        }
    return (true);
    }

void CheckUserConstraints(const utl_IPinML& pins, PINTYPE_CONSTRAINT_TYPE ctype, FloatS1D& minConstraint, FloatS1D& maxConstraint )
    {
    utl_IPinMLIter piter;
    utl_IRWFloatS1DIter maxConstraintIter(maxConstraint, piter);
    utl_IRWFloatS1DIter minConstraintIter(minConstraint, piter);

    for (piter = pins.Begin(NO_SITES); !piter.End(); piter++)
        {
        unsigned pin_type_id 	= (*piter).GetPinTypeID();    
	if (pin_type_id == utl_PinSRec::MaxPinTypeID)  // Happens if pin not from adaptor board.
            continue;       
        UTLPinType PT (pin_type_id);
        if (PT.Valid())
            {
            FloatS csmin, csmax;
            if (PT.GetUserConstraints (ctype, csmin, csmax))
         	{
                if (csmax != UTL_VOID)  //There is a value
                    {
                    if (csmax < *maxConstraintIter)
                        *maxConstraintIter = csmax;
                    }
                if (csmin != UTL_VOID)  //There is a value
                    {
                    if (csmin > *minConstraintIter)
                        *minConstraintIter = csmin;
                    }
                }
            }
        }
    }


PinML CPMU_X_DRIVER::GetOviPins(const utl_IPinML& pins)
    {
    std::string pinName;
    int numpins = pins.GetNumPins();
    PinML returnPins;
    PinM  oPin;
    char pinchar[255];
    unsigned int slot;
    SITE site;

    int nsites = LoadedSites.GetLargestSite();
    int instance = 0;
    std::vector<int> cpmuIPinsV(nsites + 1, -1);
    const PinML *tmpPinML = cpmuPropertyManager->GetCurrentPins();

    bool found_dig_pins = tmpPinML->VerifyBasicTypes(NullAndDigitalTypes);
    bool found_dsp_pins = tmpPinML->VerifyBasicTypes(NullAndDSPTypes);

    // Error for them both to be defined.
    if (found_dig_pins && found_dsp_pins)
        {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        "Mixing digital and DSP pins is not allowed in CPMU statements",
                        NO_SITES, UTL_VOID,
                        __FILE__, __LINE__                          );
        }

    for (int pindex = 0; pindex < numpins; pindex++)
        {
        StringS tmpName = (*tmpPinML)[pindex].GetName();
        const char *thisPinName = tmpName;
        sprintf(pinchar, "%s_CPMU", thisPinName); 
        cpmuIPinsV.assign(nsites + 1, -1);  // New set of resources
        pinName.assign(pinchar);

        if (found_dsp_pins)
            {
            for (utl_IPinMLIter piter = pins.Begin(pindex); !piter.End(); piter++)
                {
                instance = (*piter).GetInstance();
                slot     = (*piter).GetBoardSlot();
                site     = (*piter).GetSite();
                int cage = (slot / (MAX_CAGE_SLOTS + 1));
                int ochan = ((instance % 2) == 1) ? OVI2_index[cage] : OVI1_index[cage];

#if 0
                cout << "DSP pin - slot: " << slot << " instance: " << instance << " site: " << site << " cage: " << cage << " Ovi chan: " << ochan << endl;
#endif
                
                cpmuIPinsV[site] = ochan;
                }
            }
        else 
            {
            for (utl_IPinMLIter piter = pins.Begin(pindex); !piter.End(); piter++)
                {
                slot = (*piter).GetBoardSlot();
                site = (*piter).GetSite();
                int cage = (slot / (MAX_CAGE_SLOTS + 1));

                cpmuIPinsV[site] = OVI1_index[cage];
                }
            }
            

        oPin = UTL_AllocateDynamicPin(pinName, cpmuIPinsV);
        returnPins += oPin;

#if 0
        cout << "Creating pin: " << pinchar << " : " << oPin << endl;
#endif
        }
    return ((numpins == 1) ? oPin : returnPins);  // If only a single pin let system promote it
    }

bool CPMU_X_DRIVER::ReleaseOviPins(const PinML& pins)
    {
    bool release_ok = true;

    for (PinMLIter pi1 = pins.Begin(); !pi1.End(); ++pi1) 
        {
        bool local_release_ok = UTL_DeallocDynamicPin(*pi1);
        if (!local_release_ok)
            release_ok = false;   // Can put a fault here if necessary
        }
    return (release_ok);
    }

PinM GetNewNullPin(int& null_idx, int size)
    {
    // Create the null pin to be used when nothing should happen in the hardware.
    std::vector<int> NullPinsV(size, -1);
    return UTL_AllocateDynamicPin("CPMU_NULL_PIN", NullPinsV);
    }

////////////////////////////////////////////////////////////////////////////////////
//
// GetParallelOviPins fills the std::vector<cpmu_x_meas_element*> MeasElementVector
//
// Each cpmu_x_meas_element has a pinML for the ovi pins, a pinML for the digital pins
// and an ovi mask to indicate which cages are used by this element.  In addition it 
// contains a site serialization flag to indicate that because of ovi conflicts within 
// a pin the measurements must be made within a site loop
//
////////////////////////////////////////////////////////////////////////////////////

bool CPMU_X_DRIVER::GetParallelOviPins(const utl_IPinML& pins, bool serialMeas)
    {
    std::string pinName;
    int numpins = pins.GetNumPins();
    PinML returnPins;
    PinM  oPin, dPin, nullPin;
    char pinchar[255];
    unsigned int slot, cage, omask;
    SITE site;
    bool added_to_array = false;

    // Release the existing pins
    CPMU_XDriver->ReleaseParallelOviPins();
    
    // If the nullPin isn't used it won't be deallocated when the 
    // array is cleared.  If this remains false the nullPin should be released
    // before we exit.
    int null_pin_index = 0;

    int nsites = LoadedSites.GetLargestSite();
    int instance = 0;
    std::vector<int> NullPinsV (nsites + 1, -1);
    std::vector<int> cpmuIPinsV(nsites + 1, -1);
    const PinML& usrPins = *(cpmuPropertyManager->GetCurrentPins());

    // Keeping only one array of measure elements to support a read it should
    // always be empty when it gets here, but just in case
    if (!MeasElementVector.empty())
        {
        release_MeasElementVector();
        MeasElementVector.clear();
        StartMeasureValidResult = 0;
        }

    std::vector<cpmu_x_meas_element*>::iterator me_ptr;

    bool found_dig_pins = usrPins.VerifyBasicTypes(NullAndDigitalTypes);
    bool found_dsp_pins = usrPins.VerifyBasicTypes(NullAndDSPTypes);
	UTL_RESOURCE_MANAGER* rm = UTL_RESOURCE_MANAGER::GetResourceManager();

    // For every digital pin in the input utl_IPinML
    for (int pindex = 0; pindex < numpins; pindex++)
        {
        dPin = usrPins[pindex];
        // Create the OVI Pin. Use the pin index in the name since we'll be creating several
        StringS tmpName = dPin.GetName();
        const char *thisPinName = tmpName;
        sprintf(pinchar, "%s_CPMU", thisPinName); 
        cpmuIPinsV.assign(nsites + 1, -1);  // New set of resources
        pinName.assign(pinchar);

        // Components for an cpmu_x_meas_element
        int temp_mask = 0;
        bool serialize = false;
        added_to_array = false;
		bool valid_pin = false;
        
        // For all sites of this pin
        for (utl_IPinMLIter piter = pins.Begin(pindex); !piter.End(); piter++)
            {
            instance = (*piter).GetInstance();
            slot = (*piter).GetBoardSlot();
            site = (*piter).GetSite();
            cage = (slot / (MAX_CAGE_SLOTS + 1));
            omask = 1 << cage;

            if (DEBUG_FLAG && found_dig_pins)
                cout << "Dig pin slot # is " << slot << endl;
            if (DEBUG_FLAG && found_dsp_pins)
                cout << "Dsp pin slot # is " << slot << endl;

            // Check OviMask, if conflict then set siteSerialize to true.
            if (temp_mask & omask)
                serialize = true;

            temp_mask |= omask;

			// TKP: I modified this code to not check for the digital pin type
            // for two reasons: 1) The CPMU should also work on digital pins
            // with the VI pin type, and 2) There is a bug at this point that
            // causes the pin type info to get lost while copying pins.
            if (rm->GetLegacyResourceType((*piter).GetResource()) == EVc_LogicPin)
                cpmuIPinsV[site] = OVI1_index[cage]; 
            else    
                cpmuIPinsV[site] = ((instance % 2) == 1) ? OVI2_index[cage] : OVI1_index[cage];
            
            valid_pin = true;    
            }

		if (valid_pin)
        	{
        	// Create the dynamic OVI PinM
        	oPin = UTL_AllocateDynamicPin(pinName, cpmuIPinsV);
            }
        else
        	{
           	// We get here if the pin group has pins that are to be handled by other
            // drivers and we need to skip them.
            nullPin = GetNewNullPin (pindex, nsites + 1);
            oPin = nullPin;
            dPin = nullPin;
            }    

        // See if this measurement can be combined with any existing one.

        // First see if the vector is empty and this is the first element
        if (MeasElementVector.empty())  
            {
        	cpmu_x_meas_element* new_me = new cpmu_x_meas_element(oPin, dPin, temp_mask, serialize);
            MeasElementVector.push_back(new_me);
            added_to_array = true;
            }

        // Otherwise check to see if the current measurement element can be combined 
        // with an existing one in the vector if we're not doing a serial measurement
        else if (!serialMeas)
            {
            for (me_ptr = MeasElementVector.begin(); me_ptr != MeasElementVector.end(); me_ptr++)
                {
                // If no ovi collision then OR into previous measurement
                if ((((*me_ptr)->oviMask & temp_mask) == 0) && !added_to_array)  
                    {
                    (*me_ptr)->OviPinML += oPin;
                    (*me_ptr)->DigPinML += dPin;
                    (*me_ptr)->oviMask |= temp_mask;
                    (*me_ptr)->siteSerialize |= serialize;
                    added_to_array = true;
                    }
                // Otherwise add a null pin at the end of the pinMLs.  This keeps all the pinMLs
                // at the pindex size 
                else
                    {
                    nullPin = GetNewNullPin (null_pin_index, nsites + 1);
                    (*me_ptr)->OviPinML += nullPin;
                    (*me_ptr)->DigPinML += nullPin;
                    }
                }
            }

        // If it wasn't combined, add it to the end of the vector and update all existing pinMLs
        if (!added_to_array)  
            {
            cpmu_x_meas_element* tmp_me = new cpmu_x_meas_element (temp_mask, serialize);

            // Both pinMLs need to be prefixed with null pins up to the current index
            for (int i = 0 ; i < pindex ; i++)
                {
                nullPin = GetNewNullPin (null_pin_index, nsites + 1);
                tmp_me->OviPinML += nullPin;
                tmp_me->DigPinML += nullPin;
                }
            tmp_me->OviPinML += oPin;
            tmp_me->DigPinML += dPin;
            
            MeasElementVector.push_back(tmp_me);
            }
        }

    if (DEBUG_FLAG)
        dump_cpmu_measure_element_array();

    return true;  // No error conditions not caught by validate.
    }

bool CPMU_X_DRIVER::ReleaseParallelOviPins()
    {
    bool release_ok = true;

    if (!MeasElementVector.empty())
        {
        release_MeasElementVector();
        MeasElementVector.clear();
        }

    return (release_ok);
    }


// constructor creates single object 
CPMU_X_DRIVER::CPMU_X_DRIVER() 
    : UTL_DRIVER(CPMU_X_NAME, CPMU_X_GENERIC_NAME, CPMU_X_VERSION, UTL_DRIVER_TYPE_PHYSICAL)
    {
    // register all supported hardware types
    HWTypeFX1        = RegisterHardwareType("FX1");
    HWTypeFXHV       = RegisterHardwareType("FXHV");
    HWTypeFX2        = RegisterHardwareType("FX2");
    HWTypeFXHS       = RegisterHardwareType("FXHS");
    HWTypeAWGHSB     = RegisterHardwareType("AWGHSB");
    HWTypeAWGHSB_BL2 = RegisterHardwareType("AWGHSB_BASELINE_2");
    HWTypeAWGHSB_BL3 = RegisterHardwareType("AWGHSB_BASELINE_3");
    HWTypeSWGHSB     = RegisterHardwareType("SWGHSB");
    HWTypeDIGHSB     = RegisterHardwareType("DIGHSB");
    HWTypeDIGHSB_BL3 = RegisterHardwareType("DIGHSB_BASELINE_3");
    }                     


/////////////////////////////////////////////////////////////
//   Connect
/////////////////////////////////////////////////////////////
class CPMU_X_PR_CONNECT_STATE: public UTL_PROPERTY_ENUM_PM1D<UTL::CONNECT_STATE>
    {
    public:
        CPMU_X_PR_CONNECT_STATE(): UTL_PROPERTY_ENUM_PM1D<UTL::CONNECT_STATE>(UTL::CPMU_PR_CONNECT_STATE_PM1D,
                                (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_VALIDATE|
                                                           UTL_PROPERTY_WITHOUT_CACHE|
                                                           UTL_PROPERTY_WITHOUT_GLOBAL_SS), // no sequencer support!
                                    FX_MAX_TESTER_PINS, CONNECT_OFF) {}
        void Read     (const utl_IPinML& pins,       ConnectStateM1D& value);
        //        void Write    (const utl_IPinML& pins, const ConnectStateM1D& value);
        void Write    (const utl_IPinML& pins, const ConnectStateM1D& value);
    };


void CPMU_X_PR_CONNECT_STATE::Write(const utl_IPinML& pins, const ConnectStateM1D& value)
    {
    PinML OviPins = CPMU_XDriver->GetOviPins(pins);
    const PinML& usrPins = *(cpmuPropertyManager->GetCurrentPins());

    SYSConnectPathS OVIPath, PinPath;
    SYSConnectModeS OVIMode, PinMode;
    SYSTEM_CONNECT_PIN_SETUP_TASK task;
    
    utl_IPinMLIter piter = pins.Begin();
    utl_IREnumM1DIter viter (value, piter);

    switch( *viter )
    {
    case CONNECT_ON:
        task = SYSTEM_CONNECT_CPMU_PIN_TASK;
    	break;
    case CONNECT_OFF:
        task = SYSTEM_DISCONNECT_CPMU_PIN_TASK;
    	break;
    default:
    	UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
			"Incorrect Connect state passed to CPMU",
			NO_SITES, ConnectStateS(*viter), __FILE__, __LINE__);
    	break;
    }

    // Assign Path values
    OVIPath = SYS_PATH_INSTRUMENT;
    PinPath = SYS_PATH_DUT;
    
    if (usrPins.VerifyBasicTypes(NullAndDSPTypes))
        {
        // Assign Mode values
        OVIMode = SYS_VI_MODE_REMOTE;
        PinMode = SYS_DSP_MODE_SE_SHORTED;
        }
    else 
    	{
        // Assign Mode values
        OVIMode = SYS_VI_MODE_LOCAL;
        PinMode = SYS_DIGITAL_MODE_SE_SHORTED;
        }

    // Call the system abus connect driver.
    // Note:  It is important that the pins sequence (ovi then dig) is kept the same, or the code 
    //        that compares a connection for disconnect needs to change in system_x.cpp.  
    SYSTEM_CONNECT_PIN_SETUP_STRUCT connectStruct(task, OviPins, usrPins, OVIPath, PinPath, OVIMode, PinMode);
    sysPropertyManager->WriteProperty(SYSTEM_PR_CONNECT_PIN_SETUP, connectStruct);

    CPMU_XDriver->ReleaseOviPins(OviPins);
    }


void CPMU_X_PR_CONNECT_STATE::Read(const utl_IPinML& pins, ConnectStateM1D& value)
    {
    PinML OviPins = CPMU_XDriver->GetOviPins(pins);

    int numpins = OviPins.GetNumPins();
    VIConnectPathM1D pathM1D (numpins, VI_DISCONNECTED);
    
    UTL_PROPERTY_MANAGER::StuffContext stuffer
        (oviPropertyManager, VI_PR_CONNECT_PATH, CPMU_XDriver->HWTypeOVI,
         cpmuPropertyManager->GetCurrentPins());;
    oviPropertyManager->GetProperty(VI_PR_CONNECT_PATH, OviPins, pathM1D);

    // Overwrite the value if the corresponding OVI is disconnected:
    utl_IPinMLIter    piter;
    utl_IRWEnumM1DIter ValueIter(value, piter);
    utl_IRWEnumM1DIter PathIter(pathM1D, piter);

    for (piter = pins.Begin(); !piter.End(); piter++) 
        {
        if (*PathIter != VI_TO_ABUS)
            *ValueIter = CONNECT_OFF;
        else
            *ValueIter = CONNECT_ON;
        }
    CPMU_XDriver->ReleaseOviPins(OviPins);
    } 

/////////////////////////////////////////////////////////////
//   Gate
/////////////////////////////////////////////////////////////
class CPMU_X_PR_GATE_STATE : public  UTL_PROPERTY_ENUM_PM1D<UTL::VI_GATE_STATE>
{
public:
    CPMU_X_PR_GATE_STATE () 
        :UTL_PROPERTY_ENUM_PM1D<UTL::VI_GATE_STATE> (CPMU_PR_GATE_STATE_PM1D, 
                                (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_GLOBAL_SS), // no sequencer support!
                                FX_MAX_TESTER_PINS, VI_GATE_OFF_LOZ) {
        AddConstraint(VI_GATE_ON);
        AddConstraint(VI_GATE_OFF_LOZ);
        //AddConstraint(VI_GATE_OFF_HIZ); Not valid for OVI according to ovi.cpp
        } 
    void Read     (const utl_IPinML& pins,       VIGateStateM1D& gate);
    void Write    (const utl_IPinML& pins, const VIGateStateM1D& gate);
};


void CPMU_X_PR_GATE_STATE::Write(const utl_IPinML& pins, const VIGateStateM1D& gate)
    {
    PinML OviPins = CPMU_XDriver->GetOviPins(pins);
    
    UTL_PROPERTY_MANAGER::StuffContext stuffer
        (oviPropertyManager, VI_PR_GATE_STATE, CPMU_XDriver->HWTypeOVI,
         cpmuPropertyManager->GetCurrentPins());
    oviPropertyManager->WriteProperty(VI_PR_GATE_STATE, OviPins, gate);

    CPMU_XDriver->ReleaseOviPins(OviPins);
    }


void CPMU_X_PR_GATE_STATE::Read(const utl_IPinML& pins, VIGateStateM1D& gate)
    {
    PinML OviPins = CPMU_XDriver->GetOviPins(pins);
    
    UTL_PROPERTY_MANAGER::StuffContext stuffer
        (oviPropertyManager, VI_PR_GATE_STATE, CPMU_XDriver->HWTypeOVI,
         cpmuPropertyManager->GetCurrentPins());
    oviPropertyManager->GetProperty(VI_PR_GATE_STATE, OviPins, gate);

    CPMU_XDriver->ReleaseOviPins(OviPins);
    } 


/////////////////////////////////////////////////////////////
//   Switch
/////////////////////////////////////////////////////////////
//###########################################################
//# Switch get set seem to work, but the ovi doesn't seem to 
//# actually set the switch so the get fails
//###########################################################

class CPMU_X_PR_SWITCH_MODE : public  UTL_PROPERTY_ENUM_PM1D<UTL::VI_SWITCH_MODE>
{
public:
    CPMU_X_PR_SWITCH_MODE () 
        : UTL_PROPERTY_ENUM_PM1D<UTL::VI_SWITCH_MODE> (UTL::CPMU_PR_SWITCH_MODE_PM1D, 
                       (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE), // no sequencer support!
                       FX_MAX_TESTER_PINS, UTL::VI_SWITCH_AUTO) {
        AddConstraint(VI_SWITCH_AUTO);
        AddConstraint(VI_SWITCH_HOT);
    } 
    void Read     (const utl_IPinML& pins,       VISwitchModeM1D& swMode);
    void Write    (const utl_IPinML& pins, const VISwitchModeM1D& swMode);
};


void CPMU_X_PR_SWITCH_MODE::Write(const utl_IPinML& pins, const VISwitchModeM1D& swMode)
    {
    PinML OviPins = CPMU_XDriver->GetOviPins(pins);

    UTL_PROPERTY_MANAGER::StuffContext stuffer
        (oviPropertyManager, VI_PR_SWITCH_MODE, CPMU_XDriver->HWTypeOVI,
         cpmuPropertyManager->GetCurrentPins());
    oviPropertyManager->WriteProperty(VI_PR_SWITCH_MODE, OviPins, swMode);

    CPMU_XDriver->ReleaseOviPins(OviPins);
    }


void CPMU_X_PR_SWITCH_MODE::Read(const utl_IPinML& pins, VISwitchModeM1D& swMode)
    {
    PinML OviPins = CPMU_XDriver->GetOviPins(pins);
    
    UTL_PROPERTY_MANAGER::StuffContext stuffer
        (oviPropertyManager, VI_PR_SWITCH_MODE, CPMU_XDriver->HWTypeOVI,
         cpmuPropertyManager->GetCurrentPins());
    oviPropertyManager->GetProperty(VI_PR_SWITCH_MODE, OviPins, swMode);

    CPMU_XDriver->ReleaseOviPins(OviPins);
    } 



/////////////////////////////////////////////////////////////
//
//  FORCE SETUP
//
/////////////////////////////////////////////////////////////
// This property implements the force setup  The structure-based properties have no
// cache unless the developer implements one. The description needs also
// UTL_PROPERTY_WITHOUT_GLOBAL_SS if the system  features a bus sequencer (X-series) and for 
// some reason this particular instrument does  not support it (X-series digital) or this 
// property does read-modify-write.

class CPMU_X_PR_FORCE_SETUP: public UTL_PROPERTY_STRUCT_PINML
    {
    public:    
        CPMU_X_PR_FORCE_SETUP () 
            : UTL_PROPERTY_STRUCT_PINML (UTL::CPMU_PR_FORCE_SETUP, 
                                        (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|
                                         UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS)) {}

    // Validation against pins. The structure-based properties
    // need to have this, because the system does not know to which
    // properties the structure members correspond.
    // This validate is called during the validate mode
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
        {
        const UTL_CPMU_FORCE_SETUP_STRUCT& st =(const UTL_CPMU_FORCE_SETUP_STRUCT&) value;
        PinML OviPins = CPMU_XDriver->GetOviPins(pins);
        
        UTL_PROPERTY_MANAGER::StuffContext stuffer
            (oviPropertyManager, VI_PR_SWITCH_MODE, CPMU_XDriver->HWTypeOVI,
             cpmuPropertyManager->GetCurrentPins());

        // Call the validate methods of the atomic properties. Note that
        // this should be done through the Property Manager so that it
        // can save the values into the property cache in the  event of
        // data entry when the Write method will not be called.
        
        //Validate the Force and Range
        if (st.Task == UTL_CPMU_FORCEV_TASK)
            {
            if ((!oviPropertyManager->ValidateProperty(VI_PR_VFORCE, OviPins, st.Force)) ||
                (!ValidateUserConstraints(pins, PINTYPE_VOLTAGE, st.Force)))
                {
                CPMU_XDriver->ReleaseOviPins(OviPins);
                return false;
                }
            }
        else if (st.Task == UTL_CPMU_FORCEV_RANGE_TASK)
            {
            if (!oviPropertyManager->ValidateProperty(VI_PR_VFORCE, OviPins, st.Force))
                {
                CPMU_XDriver->ReleaseOviPins(OviPins);
                return false;
                }
            if ((!oviPropertyManager->ValidateProperty(VI_PR_VFORCE_RANGE, OviPins, st.Range)) ||
                (!ValidateUserConstraints(pins, PINTYPE_VOLTAGE, st.Range)))
                {
                CPMU_XDriver->ReleaseOviPins(OviPins);
                return false;
                }
            }
        else if (st.Task == UTL_CPMU_SET_VCLAMPS_TASK)
            {
            if ((!oviPropertyManager->ValidateProperty(VI_PR_VCLAMP_MAX, OviPins, st.ClampMax)) ||
                (!ValidateUserConstraints(pins, PINTYPE_VOLTAGE, st.ClampMax)))
                {
                CPMU_XDriver->ReleaseOviPins(OviPins);
                return false;
                }
            if ((!oviPropertyManager->ValidateProperty(VI_PR_VCLAMP_MIN, OviPins, st.ClampMin)) ||
                (!ValidateUserConstraints(pins, PINTYPE_VOLTAGE, st.ClampMin)))
                {
                CPMU_XDriver->ReleaseOviPins(OviPins);
                return false;
                }
            if (!ValidateOviVClamps (OviPins, st.ClampMin, st.ClampMax))
                {
                CPMU_XDriver->ReleaseOviPins(OviPins);
                return false;
                }
            }
        else if ((st.Task == UTL_CPMU_FORCEV_SETUP_TASK) || (st.Task == UTL_CPMU_FORCEV_MEAS_SETUP_TASK))
            {
            if (!oviPropertyManager->ValidateProperty(VI_PR_VFORCE, OviPins, st.Force))
                {
                CPMU_XDriver->ReleaseOviPins(OviPins);
                return false;
                }
            if ((!oviPropertyManager->ValidateProperty(VI_PR_VFORCE_RANGE, OviPins, st.Range)) ||
                (!ValidateUserConstraints(pins, PINTYPE_VOLTAGE, st.Range)))
                {
                CPMU_XDriver->ReleaseOviPins(OviPins);
                return false;
                }
            if ((!oviPropertyManager->ValidateProperty(VI_PR_ICLAMP_MAX, OviPins, st.ClampMax)) ||
                (!ValidateUserConstraints(pins, PINTYPE_VOLTAGE, st.ClampMax)))
                {
                CPMU_XDriver->ReleaseOviPins(OviPins);
                return false;
                }
            if ((!oviPropertyManager->ValidateProperty(VI_PR_ICLAMP_MIN, OviPins, st.ClampMin)) ||
                (!ValidateUserConstraints(pins, PINTYPE_VOLTAGE, st.ClampMin)))
                {
                CPMU_XDriver->ReleaseOviPins(OviPins);
                return false;
                }
            }
        //Validate the Force and Range
        else if (st.Task == UTL_CPMU_FORCEI_TASK)
            {
            if ((!oviPropertyManager->ValidateProperty(VI_PR_IFORCE, OviPins, st.Force)) ||
                (!ValidateUserConstraints(pins, PINTYPE_CURRENT, st.Force)))
                {
                CPMU_XDriver->ReleaseOviPins(OviPins);
                return false;
                }
            }
        else if (st.Task == UTL_CPMU_FORCEI_RANGE_TASK)
            {
            if (!oviPropertyManager->ValidateProperty(VI_PR_IFORCE, OviPins, st.Force))
                {
                CPMU_XDriver->ReleaseOviPins(OviPins);
                return false;
                }
            if ((!oviPropertyManager->ValidateProperty(VI_PR_IFORCE_RANGE, OviPins, st.Range)) ||
                (!ValidateUserConstraints(pins, PINTYPE_CURRENT, st.Range)))
                {
                CPMU_XDriver->ReleaseOviPins(OviPins);
                return false;
                }
            }
        else if (st.Task == UTL_CPMU_SET_ICLAMPS_TASK)
            {
            if ((!oviPropertyManager->ValidateProperty(VI_PR_ICLAMP_MAX, OviPins, st.ClampMax)) ||
                (!ValidateUserConstraints(pins, PINTYPE_CURRENT, st.ClampMax)))
                {
                CPMU_XDriver->ReleaseOviPins(OviPins);
                return false;
                }
            if ((!oviPropertyManager->ValidateProperty(VI_PR_ICLAMP_MIN, OviPins, st.ClampMin)) ||
                (!ValidateUserConstraints(pins, PINTYPE_CURRENT, st.ClampMin)))
                {
                CPMU_XDriver->ReleaseOviPins(OviPins);
                return false;
                }
            }
        else if ((st.Task == UTL_CPMU_FORCEI_SETUP_TASK) || (st.Task == UTL_CPMU_FORCEI_MEAS_SETUP_TASK))
            {
            if (!oviPropertyManager->ValidateProperty(VI_PR_IFORCE, OviPins, st.Force))
                {
                CPMU_XDriver->ReleaseOviPins(OviPins);
                return false;
                }
            if ((!oviPropertyManager->ValidateProperty(VI_PR_IFORCE_RANGE, OviPins, st.Range)) ||
                (!ValidateUserConstraints(pins, PINTYPE_CURRENT, st.Range)))
                {
                CPMU_XDriver->ReleaseOviPins(OviPins);
                return false;
                }
            if ((!oviPropertyManager->ValidateProperty(VI_PR_VCLAMP_MAX, OviPins, st.ClampMax)) ||
                (!ValidateUserConstraints(pins, PINTYPE_CURRENT, st.ClampMax)))
                {
                CPMU_XDriver->ReleaseOviPins(OviPins);
                return false;
                }
            if ((!oviPropertyManager->ValidateProperty(VI_PR_VCLAMP_MIN, OviPins, st.ClampMin)) ||
                (!ValidateUserConstraints(pins, PINTYPE_CURRENT, st.ClampMin)) ||
                (!ValidateOviVClamps (OviPins, st.ClampMin, st.ClampMax)))
                {
                CPMU_XDriver->ReleaseOviPins(OviPins);
                return false;
                }
            }
        CPMU_XDriver->ReleaseOviPins(OviPins);
        return true;
        }
    // Validation against hardware types. The structure-based properties
    // need to have this, because the system does not know to which
    // properties the structure members correspond.
    
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
        {
        UTL_PROPERTY_MANAGER::StuffContext stuffer
            (oviPropertyManager, VI_PR_SWITCH_MODE, CPMU_XDriver->HWTypeOVI,
             cpmuPropertyManager->GetCurrentPins());

        const UTL_CPMU_FORCE_SETUP_STRUCT& st = (const UTL_CPMU_FORCE_SETUP_STRUCT&)value;
        // Call the validate methods of the atomic properties, for which 
        // there have to be global references:
        if ((st.Task == UTL_CPMU_FORCEV_TASK) || (st.Task == UTL_CPMU_FORCEV_RANGE_TASK))
            {
            UTL_PROPERTY_FLOAT_PM1D *oviForce =  (UTL_PROPERTY_FLOAT_PM1D *)(oviPropertyManager->GetPropertyInstance(VI_PR_VFORCE));
            UTL_PROPERTY_FLOAT_PM1D *oviRange =  (UTL_PROPERTY_FLOAT_PM1D *)(oviPropertyManager->GetPropertyInstance(VI_PR_VFORCE_RANGE));
            if (!oviForce->Validate(0, st.Force[pin_index]) || !oviRange->Validate(0, st.Range[pin_index]))
                return false;
            }
        else if (st.Task == UTL_CPMU_SET_VCLAMPS_TASK)
            {
            UTL_PROPERTY_FLOAT_PM1D *oviClampMin =  (UTL_PROPERTY_FLOAT_PM1D *)(oviPropertyManager->GetPropertyInstance(VI_PR_VCLAMP_MIN));
            UTL_PROPERTY_FLOAT_PM1D *oviClampMax =  (UTL_PROPERTY_FLOAT_PM1D *)(oviPropertyManager->GetPropertyInstance(VI_PR_VCLAMP_MAX));
            //Ovi Supports only 1 hardware type, pass hw_type as 0 to validate function
            if (!oviClampMax->Validate(0, st.ClampMax[pin_index]) || !oviClampMin->Validate(0, st.ClampMin[pin_index]))
                return false;
            }
        else if ((st.Task == UTL_CPMU_FORCEI_TASK) || (st.Task == UTL_CPMU_FORCEI_RANGE_TASK))
            {
            UTL_PROPERTY_FLOAT_PM1D *oviForce =  (UTL_PROPERTY_FLOAT_PM1D *)(oviPropertyManager->GetPropertyInstance(VI_PR_IFORCE));
            UTL_PROPERTY_FLOAT_PM1D *oviRange =  (UTL_PROPERTY_FLOAT_PM1D *)(oviPropertyManager->GetPropertyInstance(VI_PR_IFORCE_RANGE));
            if (!oviForce->Validate(0, st.Force[pin_index]) || !oviRange->Validate(0, st.Range[pin_index]))
                return false;
            }
        else if (st.Task == UTL_CPMU_SET_ICLAMPS_TASK)
            {
            UTL_PROPERTY_FLOAT_PM1D *oviClampMin =  (UTL_PROPERTY_FLOAT_PM1D *)(oviPropertyManager->GetPropertyInstance(VI_PR_ICLAMP_MIN));
            UTL_PROPERTY_FLOAT_PM1D *oviClampMax =  (UTL_PROPERTY_FLOAT_PM1D *)(oviPropertyManager->GetPropertyInstance(VI_PR_ICLAMP_MAX));
            //Ovi Supports only 1 hardware type, pass hw_type as 0 to validate function
            if (!oviClampMax->Validate(0, st.ClampMax[pin_index]) || !oviClampMin->Validate(0, st.ClampMin[pin_index]))
                return false;
        }

        return true;       
    }
      
    // This is the Do-It! method. This function may end up very long so
    // please implement the separate tasks (if too many or too long) in
    // separate functions.
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
        {
        const UTL_CPMU_FORCE_SETUP_STRUCT& st = (const UTL_CPMU_FORCE_SETUP_STRUCT&)value;
        PinML OviPins = CPMU_XDriver->GetOviPins(pins);
        
        UTL_PROPERTY_MANAGER::StuffContext stuffer
            (oviPropertyManager, VI_PR_SWITCH_MODE, CPMU_XDriver->HWTypeOVI,
             cpmuPropertyManager->GetCurrentPins());
        
	// Turns off the property validation, because we just did it in the Validate 
        // method:
        UTL_PROPERTY_MANAGER::SetPropertyValidation (false);
        switch (st.Task)
            {
            // We do this if the HW cannot broadcast (X-series or Diamond for multisite/array data)
            // Don't pull the data iterator constructors outside of  this block on Diamond, 
            // because they will slow down  the singe-valued scenario above.
            
            case UTL_CPMU_FORCEV_TASK:
                oviPropertyManager->WriteProperty( VI_PR_FORCEV_SETUP, OviPins,  UTL_VI_FORCEV_SETUP_STRUCT (UTL_VI_FORCEV_TASK, st.Force, st.Force ));
                break;
            case UTL_CPMU_FORCEV_RANGE_TASK:
                oviPropertyManager->WriteProperty( VI_PR_FORCEV_SETUP, OviPins,  UTL_VI_FORCEV_SETUP_STRUCT (UTL_VI_FORCEV_WITH_RANGE_TASK, st.Force, st.Range ));
                break;
                // No constructor for just the clamps, so assign force & range to UTL_VOID
            case UTL_CPMU_SET_VCLAMPS_TASK:
                oviPropertyManager->WriteProperty( VI_PR_FORCEI_SETUP, OviPins,  UTL_VI_FORCEI_SETUP_STRUCT (UTL_VI_SET_VCLAMPS_TASK, UTL_VOID, UTL_VOID, st.ClampMax, st.ClampMin ));
                break;
            case UTL_CPMU_FORCEV_MEAS_SETUP_TASK:
            case UTL_CPMU_FORCEV_SETUP_TASK:
                oviPropertyManager->WriteProperty( VI_PR_FORCEV_SETUP, OviPins,  UTL_VI_FORCEV_SETUP_STRUCT (UTL_VI_FORCEV_WITH_CLAMPS_TASK, st.Force, st.Range, st.ClampMax, st.ClampMin ));
                break;
            case UTL_CPMU_FORCEI_TASK:
                oviPropertyManager->WriteProperty( VI_PR_FORCEI_SETUP, OviPins,  UTL_VI_FORCEI_SETUP_STRUCT (UTL_VI_FORCEI_TASK, st.Force, st.Force ));
                break;    
            case UTL_CPMU_FORCEI_RANGE_TASK:
                oviPropertyManager->WriteProperty( VI_PR_FORCEI_SETUP, OviPins,  UTL_VI_FORCEI_SETUP_STRUCT (UTL_VI_FORCEI_WITH_RANGE_TASK, st.Force, st.Range ));
                break;    
                // No constructor for just the clamps, so assign force & range to UTL_VOID
            case UTL_CPMU_SET_ICLAMPS_TASK:
                oviPropertyManager->WriteProperty( VI_PR_FORCEV_SETUP, OviPins,  UTL_VI_FORCEV_SETUP_STRUCT (UTL_VI_SET_ICLAMPS_TASK, UTL_VOID, UTL_VOID, st.ClampMax, st.ClampMin ));
                break;    
            case UTL_CPMU_FORCEI_MEAS_SETUP_TASK:
            case UTL_CPMU_FORCEI_SETUP_TASK:
                oviPropertyManager->WriteProperty( VI_PR_FORCEI_SETUP, OviPins,  UTL_VI_FORCEI_SETUP_STRUCT (UTL_VI_FORCEI_WITH_CLAMPS_TASK, st.Force, st.Range, st.ClampMax, st.ClampMin ));
                break;    
            default:
                break;
            }
        UTL_PROPERTY_MANAGER::SetPropertyValidation (true);
        CPMU_XDriver->ReleaseOviPins(OviPins);
        }
    
    };

/////////////////////////////////////////////////////////////
//   VFORCE
/////////////////////////////////////////////////////////////
class  CPMU_X_PR_VFORCE  : public UTL_PROPERTY_FLOAT_PM1D 
    {
    public:
        CPMU_X_PR_VFORCE () 
            :  UTL_PROPERTY_FLOAT_PM1D(UTL::CPMU_PR_VFORCE_PM1D, 
                            (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), 
                                       FX_MAX_TESTER_PINS, 0.0) {}
        void Read     (const utl_IPinML& pins,       FloatM1D& value);
};

void CPMU_X_PR_VFORCE::Read(const utl_IPinML& pins, FloatM1D& value)
    {
    PinML OviPins = CPMU_XDriver->GetOviPins(pins);

    UTL_PROPERTY_MANAGER::StuffContext stuffer
        (oviPropertyManager, VI_PR_VFORCE, CPMU_XDriver->HWTypeOVI,
         cpmuPropertyManager->GetCurrentPins());
    oviPropertyManager->GetProperty(VI_PR_VFORCE, OviPins, value);

    CPMU_XDriver->ReleaseOviPins(OviPins);
    } 


/////////////////////////////////////////////////////////////
//   VRANGE
/////////////////////////////////////////////////////////////
class  CPMU_X_PR_VRANGE  : public UTL_PROPERTY_FLOAT_PM1D 
    {
    public:
        CPMU_X_PR_VRANGE () 
            :  UTL_PROPERTY_FLOAT_PM1D(UTL::CPMU_PR_VRANGE_PM1D, 
                                 (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), 
                                 FX_MAX_TESTER_PINS, 0.0) {}
//         void GetConstraints (FloatM1D& min, FloatM1D& max) const;
        void GetConstraints (const utl_IPinML& p, FloatM1D& min, FloatM1D& max) const;
        void Read     (const utl_IPinML& pins,       FloatM1D& value);
};

void CPMU_X_PR_VRANGE::Read(const utl_IPinML& pins, FloatM1D& value)
    {
    PinML OviPins = CPMU_XDriver->GetOviPins(pins);

    UTL_PROPERTY_MANAGER::StuffContext stuffer
        (oviPropertyManager, VI_PR_VFORCE_RANGE, CPMU_XDriver->HWTypeOVI, 
         cpmuPropertyManager->GetCurrentPins());
    oviPropertyManager->GetProperty(VI_PR_VFORCE_RANGE, OviPins, value);

    CPMU_XDriver->ReleaseOviPins(OviPins);
    }


void CPMU_X_PR_VRANGE::GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const
    {
    PinML OviPins = CPMU_XDriver->GetOviPins(pins);

    int numpins = OviPins.GetNumPins();
    FloatS1D minConstraint(numpins);
    FloatS1D maxConstraint(numpins);

    UTL_PROPERTY_MANAGER::StuffContext stuffer
        (oviPropertyManager, VI_PR_VFORCE_RANGE, CPMU_XDriver->HWTypeOVI,
         cpmuPropertyManager->GetCurrentPins());
    oviPropertyManager->GetPropertyConstraints (VI_PR_VFORCE_RANGE, OviPins, minConstraint, maxConstraint);

    CheckUserConstraints(pins, PINTYPE_VOLTAGE, minConstraint, maxConstraint);

    min = minConstraint;
    max = maxConstraint;

    CPMU_XDriver->ReleaseOviPins(OviPins);
    }


/////////////////////////////////////////////////////////////
//   IFORCE
/////////////////////////////////////////////////////////////
class  CPMU_X_PR_IFORCE  : public UTL_PROPERTY_FLOAT_PM1D 
    {
    public:
        CPMU_X_PR_IFORCE () 
            :  UTL_PROPERTY_FLOAT_PM1D (CPMU_PR_IFORCE_PM1D, 
                                        (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|
                                         UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS),
                                        FX_MAX_TESTER_PINS, 0.0) {}
        void Read     (const utl_IPinML& pins,       FloatM1D& value);
};


void CPMU_X_PR_IFORCE::Read(const utl_IPinML& pins, FloatM1D& value)
    {
    PinML OviPins = CPMU_XDriver->GetOviPins(pins);

    UTL_PROPERTY_MANAGER::StuffContext stuffer
        (oviPropertyManager, VI_PR_IFORCE, CPMU_XDriver->HWTypeOVI, 
         cpmuPropertyManager->GetCurrentPins());
    oviPropertyManager->GetProperty(VI_PR_IFORCE, OviPins, value);

    CPMU_XDriver->ReleaseOviPins(OviPins);
    }


/////////////////////////////////////////////////////////////
//   IRANGE
/////////////////////////////////////////////////////////////
class  CPMU_X_PR_IRANGE  : public UTL_PROPERTY_FLOAT_PM1D 
{
public:
    CPMU_X_PR_IRANGE () 
        :  UTL_PROPERTY_FLOAT_PM1D(CPMU_PR_IRANGE_PM1D, 
                                 (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), 
                                 FX_MAX_TESTER_PINS, 0.0) {}
    void GetConstraints (const utl_IPinML& p, FloatM1D& min, FloatM1D& max) const;
    void Read     (const utl_IPinML& pins,       FloatM1D& value);
};

void CPMU_X_PR_IRANGE::Read(const utl_IPinML& pins, FloatM1D& value)
    {
    PinML OviPins = CPMU_XDriver->GetOviPins(pins);

    UTL_PROPERTY_MANAGER::StuffContext stuffer
        (oviPropertyManager, VI_PR_IFORCE_RANGE, CPMU_XDriver->HWTypeOVI,
         cpmuPropertyManager->GetCurrentPins());
    oviPropertyManager->GetProperty(VI_PR_IFORCE_RANGE, OviPins, value);

    CPMU_XDriver->ReleaseOviPins(OviPins);
    } 


//    void CPMU_X_PR_IRANGE::GetConstraints (double& min, double& max) const { min = -DBL_MAX; max = DBL_MAX; }

void CPMU_X_PR_IRANGE::GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const
    {
    PinML OviPins = CPMU_XDriver->GetOviPins(pins);

    int numpins = OviPins.GetNumPins();
    FloatS1D minConstraint(numpins);
    FloatS1D maxConstraint(numpins);

    UTL_PROPERTY_MANAGER::StuffContext stuffer
        (oviPropertyManager, VI_PR_IFORCE_RANGE, CPMU_XDriver->HWTypeOVI,
         cpmuPropertyManager->GetCurrentPins());
    oviPropertyManager->GetPropertyConstraints (VI_PR_IFORCE_RANGE, OviPins, minConstraint, maxConstraint);

    CheckUserConstraints(pins, PINTYPE_CURRENT, minConstraint, maxConstraint);

    min = minConstraint;
    max = maxConstraint;

    CPMU_XDriver->ReleaseOviPins(OviPins);
    }


/////////////////////////////////////////////////////////////
//   FORCE TYPE
/////////////////////////////////////////////////////////////
class  CPMU_X_PR_FORCE_TYPE  : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_FORCE_TYPE> 
{
public:
    CPMU_X_PR_FORCE_TYPE () 
        :  UTL_PROPERTY_ENUM_PM1D<UTL::VI_FORCE_TYPE> (CPMU_PR_FORCE_TYPE_PM1D, 
                                 (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), 
                                 FX_MAX_TESTER_PINS, UTL::VI_FORCE_V) {}
    void Read     (const utl_IPinML& pins,       VIForceTypeM1D& value);
};

void CPMU_X_PR_FORCE_TYPE::Read(const utl_IPinML& pins, VIForceTypeM1D& value)
    {
    PinML OviPins = CPMU_XDriver->GetOviPins(pins);

    UTL_PROPERTY_MANAGER::StuffContext stuffer
        (oviPropertyManager, VI_PR_FORCE_TYPE, CPMU_XDriver->HWTypeOVI,
         cpmuPropertyManager->GetCurrentPins());
    oviPropertyManager->GetProperty(VI_PR_FORCE_TYPE, OviPins, value);

    CPMU_XDriver->ReleaseOviPins(OviPins);
    } 


/////////////////////////////////////////////////////////////
//   VCLAMP MAX
/////////////////////////////////////////////////////////////
class  CPMU_X_PR_VCLAMP_MAX  : public UTL_PROPERTY_FLOAT_PM1D 
{
public:
    CPMU_X_PR_VCLAMP_MAX () 
        :  UTL_PROPERTY_FLOAT_PM1D(CPMU_PR_VCLAMP_MAX_PM1D, 
                                 (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), 
                                 FX_MAX_TESTER_PINS, 0.0) {}
    void GetConstraints (const utl_IPinML& p, FloatM1D& min, FloatM1D& max) const;
    void Read     (const utl_IPinML& pins,       FloatM1D& value);
};

void CPMU_X_PR_VCLAMP_MAX::Read(const utl_IPinML& pins, FloatM1D& value)
    {
    PinML OviPins = CPMU_XDriver->GetOviPins(pins);

    UTL_PROPERTY_MANAGER::StuffContext stuffer
        (oviPropertyManager, VI_PR_VCLAMP_MAX, CPMU_XDriver->HWTypeOVI,
         cpmuPropertyManager->GetCurrentPins());
    oviPropertyManager->GetProperty(VI_PR_VCLAMP_MAX, OviPins, value);

    CPMU_XDriver->ReleaseOviPins(OviPins);
    } 

void CPMU_X_PR_VCLAMP_MAX::GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const
    {
    PinML OviPins = CPMU_XDriver->GetOviPins(pins);

    int numpins = pins.GetNumPins();
    FloatS1D minConstraint(numpins);
    FloatS1D maxConstraint(numpins);

    UTL_PROPERTY_MANAGER::StuffContext stuffer
        (oviPropertyManager, VI_PR_VCLAMP_MAX, CPMU_XDriver->HWTypeOVI,
         cpmuPropertyManager->GetCurrentPins());
    oviPropertyManager->GetPropertyConstraints (VI_PR_VCLAMP_MAX, OviPins, minConstraint, maxConstraint);

    CheckUserConstraints(pins, PINTYPE_VOLTAGE, minConstraint, maxConstraint);

    min = minConstraint;
    max = maxConstraint;

    CPMU_XDriver->ReleaseOviPins(OviPins);
    }



/////////////////////////////////////////////////////////////
//   VCLAMP MIN
/////////////////////////////////////////////////////////////
class  CPMU_X_PR_VCLAMP_MIN  : public UTL_PROPERTY_FLOAT_PM1D 
{
public:
    CPMU_X_PR_VCLAMP_MIN () 
        :  UTL_PROPERTY_FLOAT_PM1D(CPMU_PR_VCLAMP_MIN_PM1D, 
                                 (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), 
                                 FX_MAX_TESTER_PINS, 0.0) {}
    void GetConstraints (const utl_IPinML& p, FloatM1D& min, FloatM1D& max) const;
    void Read     (const utl_IPinML& pins,       FloatM1D& value);
};

void CPMU_X_PR_VCLAMP_MIN::Read(const utl_IPinML& pins, FloatM1D& value)
    {
    PinML OviPins = CPMU_XDriver->GetOviPins(pins);

    UTL_PROPERTY_MANAGER::StuffContext stuffer
        (oviPropertyManager, VI_PR_VCLAMP_MIN, CPMU_XDriver->HWTypeOVI,
         cpmuPropertyManager->GetCurrentPins());
    oviPropertyManager->GetProperty(VI_PR_VCLAMP_MIN, OviPins, value);

    CPMU_XDriver->ReleaseOviPins(OviPins);
    } 


void CPMU_X_PR_VCLAMP_MIN::GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const
    {
    PinML OviPins = CPMU_XDriver->GetOviPins(pins);

    int numpins = pins.GetNumPins();
    FloatS1D minConstraint(numpins);
    FloatS1D maxConstraint(numpins);

    UTL_PROPERTY_MANAGER::StuffContext stuffer
        (oviPropertyManager, VI_PR_VCLAMP_MIN, CPMU_XDriver->HWTypeOVI,
         cpmuPropertyManager->GetCurrentPins());
    oviPropertyManager->GetPropertyConstraints (VI_PR_VCLAMP_MIN, OviPins, minConstraint, maxConstraint);

    CheckUserConstraints(pins, PINTYPE_VOLTAGE, minConstraint, maxConstraint);

    min = minConstraint;
    max = maxConstraint;

    CPMU_XDriver->ReleaseOviPins(OviPins);
    }


/////////////////////////////////////////////////////////////
//   ICLAMP MAX
/////////////////////////////////////////////////////////////
class  CPMU_X_PR_ICLAMP_MAX  : public UTL_PROPERTY_FLOAT_PM1D 
{
public:
    CPMU_X_PR_ICLAMP_MAX () 
        :  UTL_PROPERTY_FLOAT_PM1D(CPMU_PR_ICLAMP_MAX_PM1D, 
                                 (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), 
                                 FX_MAX_TESTER_PINS, 0.0) {}
    void GetConstraints (const utl_IPinML& p, FloatM1D& min, FloatM1D& max) const;
    void Read     (const utl_IPinML& pins,       FloatM1D& value);
};

void CPMU_X_PR_ICLAMP_MAX::Read(const utl_IPinML& pins, FloatM1D& value)
    {
    PinML OviPins = CPMU_XDriver->GetOviPins(pins);

    UTL_PROPERTY_MANAGER::StuffContext stuffer
        (oviPropertyManager, VI_PR_ICLAMP_MAX, CPMU_XDriver->HWTypeOVI,
         cpmuPropertyManager->GetCurrentPins());
    oviPropertyManager->GetProperty(VI_PR_ICLAMP_MAX, OviPins, value);

    CPMU_XDriver->ReleaseOviPins(OviPins);
    } 


void CPMU_X_PR_ICLAMP_MAX::GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const
    {
    PinML OviPins = CPMU_XDriver->GetOviPins(pins);

    int numpins = pins.GetNumPins();
    FloatS1D minConstraint(numpins);
    FloatS1D maxConstraint(numpins);

    UTL_PROPERTY_MANAGER::StuffContext stuffer
        (oviPropertyManager, VI_PR_ICLAMP_MAX, CPMU_XDriver->HWTypeOVI, 
         cpmuPropertyManager->GetCurrentPins());
    oviPropertyManager->GetPropertyConstraints (VI_PR_ICLAMP_MAX, OviPins, minConstraint, maxConstraint);

    CheckUserConstraints(pins, PINTYPE_CURRENT, minConstraint, maxConstraint);

    min = minConstraint;
    max = maxConstraint;

    CPMU_XDriver->ReleaseOviPins(OviPins);
    }


/////////////////////////////////////////////////////////////
//   ICLAMP MIN
/////////////////////////////////////////////////////////////


class  CPMU_X_PR_ICLAMP_MIN  : public UTL_PROPERTY_FLOAT_PM1D 
{
public:
    CPMU_X_PR_ICLAMP_MIN () 
        :  UTL_PROPERTY_FLOAT_PM1D(CPMU_PR_ICLAMP_MIN_PM1D, 
                                 (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), 
                                 FX_MAX_TESTER_PINS, 0.0) {}
    void GetConstraints (const utl_IPinML& p, FloatM1D& minS, FloatM1D& maxS) const;
    void Read     (const utl_IPinML& pins,       FloatM1D& value);
};

void CPMU_X_PR_ICLAMP_MIN::Read(const utl_IPinML& pins, FloatM1D& value)
    {
    PinML OviPins = CPMU_XDriver->GetOviPins(pins);

    UTL_PROPERTY_MANAGER::StuffContext stuffer
        (oviPropertyManager, VI_PR_VFORCE, CPMU_XDriver->HWTypeOVI,
         cpmuPropertyManager->GetCurrentPins());
    oviPropertyManager->GetProperty(VI_PR_ICLAMP_MIN, OviPins, value);

    CPMU_XDriver->ReleaseOviPins(OviPins);
    } 


void CPMU_X_PR_ICLAMP_MIN::GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const
    {
    PinML OviPins = CPMU_XDriver->GetOviPins(pins);

    int numpins = pins.GetNumPins();
    FloatS1D minConstraint(numpins);
    FloatS1D maxConstraint(numpins);

    UTL_PROPERTY_MANAGER::StuffContext stuffer
        (oviPropertyManager, VI_PR_ICLAMP_MIN, CPMU_XDriver->HWTypeOVI, 
         cpmuPropertyManager->GetCurrentPins());
    oviPropertyManager->GetPropertyConstraints (VI_PR_ICLAMP_MIN, OviPins, minConstraint, maxConstraint);

    CheckUserConstraints(pins, PINTYPE_CURRENT, minConstraint, maxConstraint);

    min = minConstraint;
    max = maxConstraint;

    CPMU_XDriver->ReleaseOviPins(OviPins);
    }


/////////////////////////////////////////////////////////////
//   START MEASURE CONNECT
/////////////////////////////////////////////////////////////
bool IsNullPin (PinML& pin)
    {
    utl_IPinML ITPins = UTL_GetInternalPinML(pin);
    utl_IPinMLIter tpiter = ITPins.Begin();
    int res = (*tpiter).GetResource();

    bool result = (res < 0);
    
    return (result);
    }


void StartMeasure_CpmuConnection (const PinML& dpins, const PinML& opins, SYSTEM_CONNECT_PIN_SETUP_TASK task)
    {
    int             numpins = dpins.GetNumPins();
    SYSConnectPathS OVIPath, PinPath;
    SYSConnectModeS OVIMode, PinMode;
    PinM dp, op;

    // Assign Path values
    OVIPath = SYS_PATH_INSTRUMENT;
    PinPath = SYS_PATH_DUT;
    
    if (dpins.VerifyBasicTypes(NullAndDSPTypes))
        {
        // Assign Mode values
        OVIMode = SYS_VI_MODE_REMOTE;
        PinMode = SYS_DSP_MODE_SE_SHORTED;
        }
    else
        {
        // Assign Mode values
        OVIMode = SYS_VI_MODE_LOCAL;
        PinMode = SYS_DIGITAL_MODE_SE_SHORTED;
        }

    // The system connect driver does not work with more than one pin, so if the
    // number of pins is > 1 then put it in a pin loop
    if (numpins > 1)
        {
        for (int pindex = 0; pindex < numpins; pindex++)
            {
            PinML tmp_opin(opins[pindex]);

            if (!IsNullPin(tmp_opin))
                {
	            PinML tmp_dpin(dpins[pindex]);
                // Call the system abus connect driver.
                // Note:  It is important that the pins sequence (ovi then dig) is kept the same, or the code 
                //        that compares a connection for disconnect needs to change in system_x.cpp.  
                SYSTEM_CONNECT_PIN_SETUP_STRUCT connectStruct(task, tmp_opin, tmp_dpin, 
                                                              OVIPath, PinPath, OVIMode, PinMode);
                sysPropertyManager->WriteProperty(SYSTEM_PR_CONNECT_PIN_SETUP, connectStruct);
                
                //             //////////////////////////////////////////////////////////////////////
                //             ///// Temporary  Call it a second time with the indexed values
                //             //////////////////////////////////////////////////////////////////////
                //             SYSTEM_CONNECT_PIN_SETUP_STRUCT connectStructTEMP(task, opins[pindex], dpins[pindex], 
                //                                                           OVIPath, PinPath, OVIMode, PinMode);
                //             if (TEMP_FLAG != 0)
                //                 sysPropertyManager->WriteProperty(SYSTEM_PR_CONNECT_PIN_SETUP, connectStructTEMP);
                //             //////////////////////////////////////////////////////////////////////
                //             //////////////////////////////////////////////////////////////////////
                }
//            else
//                cout << "Found a null pin " << endl;
            }
        }
    else
        {
        // Call the system abus connect driver.
        // Note:  It is important that the pins sequence (ovi then dig) is kept the same, or the code 
        //        that compares a connection for disconnect needs to change in system_x.cpp.  
        SYSTEM_CONNECT_PIN_SETUP_STRUCT connectStruct(task, opins, dpins, 
                                                      OVIPath, PinPath, OVIMode, PinMode);
        sysPropertyManager->WriteProperty(SYSTEM_PR_CONNECT_PIN_SETUP, connectStruct);
        }
    }


/////////////////////////////////////////////////////////////
//   START MEASURE TASK
/////////////////////////////////////////////////////////////

void StartMeasureTask(const utl_IPinML& pins, const UTL_CPMU_MEASURE_SETUP_STRUCT& st)
    {
    int                numpins = pins.GetNumPins();
    PinMLIter          oviPiter, digPiter;
    VIMeasureTypeM1D   MeasItypeM1D    (numpins, VI_MEASURE_I);
    VIMeasureTypeM1D   MeasVtypeM1D    (numpins, VI_MEASURE_V);
    Sites              saved_sites;

    ConnectStateM1D    ConnectState(numpins, CONNECT_ON);

    const PinML& usrPins = *(cpmuPropertyManager->GetCurrentPins());
    bool         found_dig_pins = !usrPins.VerifyBasicTypes(NullAndDSPTypes);
    bool         site_loop_done = false;
    int largest = 0;

    std::vector<cpmu_x_meas_element*>::iterator me_ptr;
    
    UTL_PROPERTY_MANAGER::StuffContext stuffer
        (oviPropertyManager, VI_PR_SWITCH_MODE, CPMU_XDriver->HWTypeOVI, &usrPins);
    
    // Initialize and resize the global results
    if (st.MeasureMode == VI_MEASURE_AVERAGE)
        StartMeasureResultM1D.Resize(numpins, 0.0, SV_CONTENT_LOSE);
    else // Samples
        {
        UnsignedM largestM = MATH.Max(st.Samples);
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
            {
            if (largestM[*siter] > largest)
                largest = largestM[*siter];
            }
        StartMeasureResultM2D.Resize(numpins, largest, 0.0, SV_CONTENT_LOSE);
        StartMeasureSamples.Resize(numpins, 0, SV_CONTENT_LOSE);
        StartMeasureSamples = st.Samples; // Only way to do average later
        }

    // Turns off the property validation, because we just did it in the Validate 
    // method:
    UTL_PROPERTY_MANAGER::SetPropertyValidation (false);
    
    if (DEBUG_FLAG)
    {
        dump_cpmu_measure_setup_struct(st);
        dump_cpmu_measure_element_array();
        dump_cpmu_measure_answer_array();
	}
    bool serialMeas = (st.MeasureMethod == MEASURE_SERIAL);
    CPMU_XDriver->GetParallelOviPins(pins, serialMeas);
    StartMeasurePins = pins;

    // For each entry in the Measurement element vector
    for (me_ptr = MeasElementVector.begin(); me_ptr != MeasElementVector.end(); me_ptr++)
        {
        // The next entry on the board said pin loop, but I don't think there is a pin
        // loop since the vector of measurement elements is composed of independent 
        // measurements

        // In case utl_IPinMLs are required  
        utl_IPinML OviIPins = UTL_GetInternalPinML((*me_ptr)->OviPinML);
        utl_IPinML DigIPins = UTL_GetInternalPinML((*me_ptr)->DigPinML);

        OviIPins.SetFilter(utl_HWAttr(CPMU_XDriver->HWTypeOVI));

		VIGateStateM1D gate_state ((*me_ptr)->OviPinML.GetNumPins());
         
        site_loop_done = false;

        // Site loop if site_serialize
        if ((*me_ptr)->siteSerialize)
            saved_sites = ActiveSites; 

        for (SiteIter siter = ActiveSites.Begin(); !siter.End() && !site_loop_done; ++siter)
            {
            
            if ((*me_ptr)->siteSerialize)
                RunTime.SetActiveSites (*siter);
            
            // Communicate the setup block to the current Shmoo if any:
            { SetupContext cxt;

			// Gate off the CPMU to prevent glitches while setting it up:
            gate_state = VI_GATE_OFF_LOZ;
        	oviPropertyManager->WriteProperty(VI_PR_GATE_STATE, (*me_ptr)->OviPinML, gate_state);
	    
        	// Wait for the queued delays        
    		cpmuDelayManager->WaitForSystem();

            //-------------------------------------------------------------------------
            // Do the setup -----------------------------------------------------------
            //-------------------------------------------------------------------------
            // Set the measure range. We have to temporary enable the 
            // validation, since we could not validate the measure range 
            // before the force range was set.
            if (st.ForceMeasureType == VI_FORCE_V_MEASURE_I)
                {
                oviPropertyManager->WriteProperty (VI_PR_FORCEV_SETUP, (*me_ptr)->OviPinML, 
                                    UTL_VI_FORCEV_SETUP_STRUCT ((st.Task == UTL_CPMU_MEASURE_START_WITHOUT_CLAMPS_TASK) ? 
                        			UTL_VI_FORCEV_WITH_RANGE_TASK: UTL_VI_FORCEV_WITH_CLAMPS_TASK, 
                                    st.ForceValue, st.ForceValue, st.ClampMaxValue,
                                    st.ClampMinValue));
                UTL_PROPERTY_MANAGER::SetPropertyValidation (true);
                oviPropertyManager->WriteProperty (VI_PR_MEASURE_SETUP, (*me_ptr)->OviPinML,
                                    UTL_VI_MEASURE_SETUP_STRUCT (UTL_VI_MEASURE_IRANGE_TASK, 
                                    st.MeasureRange));
                UTL_PROPERTY_MANAGER::SetPropertyValidation (false);
                }
            else if (st.ForceMeasureType == VI_FORCE_V_MEASURE_V)
                {
                oviPropertyManager->WriteProperty (VI_PR_FORCEV_SETUP, (*me_ptr)->OviPinML, 
                                    UTL_VI_FORCEV_SETUP_STRUCT ((st.Task == UTL_CPMU_MEASURE_START_WITHOUT_CLAMPS_TASK) ? 
                        			UTL_VI_FORCEV_WITH_RANGE_TASK: UTL_VI_FORCEV_WITH_CLAMPS_TASK, 
                                    st.ForceValue, st.ForceValue, st.ClampMaxValue,
                                    st.ClampMinValue));
                // Open up the current range to let the current flow:
                oviPropertyManager->WriteProperty (VI_PR_MEASURE_SETUP, (*me_ptr)->OviPinML,
                                    UTL_VI_MEASURE_SETUP_STRUCT (UTL_VI_MEASURE_IRANGE_TASK, 
                                    FloatM1D(numpins, 1)));
                UTL_PROPERTY_MANAGER::SetPropertyValidation (true);
                oviPropertyManager->WriteProperty (VI_PR_MEASURE_SETUP, (*me_ptr)->OviPinML,
                                    UTL_VI_MEASURE_SETUP_STRUCT (UTL_VI_MEASURE_VRANGE_TASK, 
                                    st.MeasureRange));
                UTL_PROPERTY_MANAGER::SetPropertyValidation (false);
                }
            else if (st.ForceMeasureType == VI_FORCE_I_MEASURE_V)
            {
                oviPropertyManager->WriteProperty (VI_PR_FORCEI_SETUP, (*me_ptr)->OviPinML, 
                                    UTL_VI_FORCEI_SETUP_STRUCT ((st.Task == UTL_CPMU_MEASURE_START_WITHOUT_CLAMPS_TASK) ? 
                        			UTL_VI_FORCEI_WITH_RANGE_TASK: UTL_VI_FORCEI_WITH_CLAMPS_TASK, 
                                    st.ForceValue, st.ForceValue, st.ClampMaxValue,
                                    st.ClampMinValue));
                UTL_PROPERTY_MANAGER::SetPropertyValidation (true);
                oviPropertyManager->WriteProperty (VI_PR_MEASURE_SETUP, (*me_ptr)->OviPinML,
                                    UTL_VI_MEASURE_SETUP_STRUCT (UTL_VI_MEASURE_VRANGE_TASK, 
                                    st.MeasureRange));
                UTL_PROPERTY_MANAGER::SetPropertyValidation (false);
            }
            else  // Forcing I, Measuring I
                {
                oviPropertyManager->WriteProperty (VI_PR_FORCEI_SETUP, (*me_ptr)->OviPinML, 
                                    UTL_VI_FORCEI_SETUP_STRUCT ((st.Task == UTL_CPMU_MEASURE_START_WITHOUT_CLAMPS_TASK) ? 
                        			UTL_VI_FORCEI_WITH_RANGE_TASK: UTL_VI_FORCEI_WITH_CLAMPS_TASK, 
                                    st.ForceValue, st.ForceValue, st.ClampMaxValue,
                                    st.ClampMinValue));
                UTL_PROPERTY_MANAGER::SetPropertyValidation (true);
                oviPropertyManager->WriteProperty (VI_PR_MEASURE_SETUP, (*me_ptr)->OviPinML,
                                    UTL_VI_MEASURE_SETUP_STRUCT (UTL_VI_MEASURE_IRANGE_TASK, 
                                    st.MeasureRange));
                UTL_PROPERTY_MANAGER::SetPropertyValidation (false);
                }

            //-------------------------------------------------------------------------
            // Process the connect sequence -------------------------------------------
            //-------------------------------------------------------------------------
            // We are connecting after the force setup in order to prevent any previous 
            // setup from damaging the DUT. 
            if (found_dig_pins && (st.ConnectSequence == VI_MAKE_BEFORE_BREAK))
                {
                // Connect CPMU and wait for system queued delays
                StartMeasure_CpmuConnection ((*me_ptr)->DigPinML, (*me_ptr)->OviPinML, SYSTEM_CONNECT_CPMU_PIN_TASK);
                
                // Wait for the queued delays        
                cpmuDelayManager->WaitForSystem();
                
                // Disconnect Digital
                ConnectState = CONNECT_OFF;
                digPropertyManager->WriteProperty(DIGITAL_PR_DCL_PATH, (*me_ptr)->DigPinML, ConnectState);
                }
            else if (found_dig_pins && (st.ConnectSequence == VI_BREAK_BEFORE_MAKE))
                {
                // Disconnect Digital
                ConnectState = CONNECT_OFF;
                digPropertyManager->WriteProperty(DIGITAL_PR_DCL_PATH, (*me_ptr)->DigPinML, ConnectState);
                
                // Wait for the queued delays        
                cpmuDelayManager->WaitForSystem();
                
                // Connect CPMU and wait for system queued delays
                StartMeasure_CpmuConnection ((*me_ptr)->DigPinML, (*me_ptr)->OviPinML, SYSTEM_CONNECT_CPMU_PIN_TASK);
                }
            
            else  // NO BREAK
                {
                // Connect CPMU and wait for system queued delays
                StartMeasure_CpmuConnection ((*me_ptr)->DigPinML, (*me_ptr)->OviPinML, SYSTEM_CONNECT_CPMU_PIN_TASK);
                }
            
			// Gate on the CPMU
            gate_state = VI_GATE_ON;
        	oviPropertyManager->WriteProperty(VI_PR_GATE_STATE, (*me_ptr)->OviPinML, gate_state);

            //-------------------------------------------------------------------------
            // Do the Measure -----------cpmu_x.cpp----------------------------------------------
            //-------------------------------------------------------------------------
            
            // Set the inter-sample delay:
            oviPropertyManager->WriteProperty (VI_PR_MEASURE_SETUP, (*me_ptr)->OviPinML,
                                               UTL_VI_MEASURE_SETUP_STRUCT (UTL_VI_MEASURE_DELAY_TASK, 
                                               UTL_VOID, UTL_VOID, UTL_VOID,  UTL_VOID, st.MeasureDelay));  
            
            // Set the number of samples:
            oviPropertyManager->WriteProperty (VI_PR_MEASURE_SETUP, (*me_ptr)->OviPinML,
                                               UTL_VI_MEASURE_SETUP_STRUCT (UTL_VI_MEASURE_SAMPLES_TASK, 
                                                st.Samples));
            
            } // End of setup block
        	
            // Wait for the queued system delays and the settling time. Waiting for
    	    // the latter will do both.
	        cpmuDelayManager->Wait(st.SettlingDelay);
            
            RunTime.Breakpoint("AfterDriverSetup",(StringS)"After setup in UTL_CPMU::Measure");

            if ((st.ForceMeasureType == VI_FORCE_I_MEASURE_V) ||
                (st.ForceMeasureType == VI_FORCE_V_MEASURE_V))
                {
                if (st.MeasureMode == VI_MEASURE_AVERAGE)
                    oviPropertyManager->WriteProperty (VI_PR_MEASURE_SETUP, (*me_ptr)->OviPinML,
                                      UTL_VI_MEASURE_SETUP_STRUCT (UTL_VI_MEASURE_VAVERAGE_TASK));
                
                else  // st.MeasureMode == VI_MEASURE_SAMPLES
                    oviPropertyManager->WriteProperty (VI_PR_MEASURE_SETUP, (*me_ptr)->OviPinML,
                                      UTL_VI_MEASURE_SETUP_STRUCT (UTL_VI_MEASURE_VSAMPLES_TASK));
                }
            else // Measure I
                {
                if (st.MeasureMode == VI_MEASURE_AVERAGE)
                    oviPropertyManager->WriteProperty (VI_PR_MEASURE_SETUP, (*me_ptr)->OviPinML,
                                      UTL_VI_MEASURE_SETUP_STRUCT (UTL_VI_MEASURE_IAVERAGE_TASK));
                
                else  // st.MeasureMode == VI_MEASURE_SAMPLES
                    oviPropertyManager->WriteProperty (VI_PR_MEASURE_SETUP, (*me_ptr)->OviPinML,
                                      UTL_VI_MEASURE_SETUP_STRUCT (UTL_VI_MEASURE_ISAMPLES_TASK));
                }
            
            //-------------------------------------------------------------------------
            // Read the results  ------------------------------------------------------
            //-------------------------------------------------------------------------
            if (st.MeasureMode == VI_MEASURE_AVERAGE)
                {
//                 oviPropertyManager->ReadProperty(VI_PR_READ_MEASURE_AVERAGE, OviIPins, StartMeasureResultM1D);
//                 StartMeasureValidResult = 1;
                FloatM1D SimVals(numpins, 0);
                oviPropertyManager->ReadProperty(VI_PR_READ_MEASURE_AVERAGE, (*me_ptr)->OviPinML, StartMeasureResultM1D, SimVals);
                StartMeasureValidResult = 1;
                }
            else // (st.MeasureMode == VI_MEASURE_SAMPLES)
                {
//                 oviPropertyManager->ReadProperty(VI_PR_READ_MEASURE_SAMPLES, OviIPins, StartMeasureResultM2D);
//                 StartMeasureValidResult = 2;

                // If the SimVal argument is a UT_VOID then the call will go to
                // the driver
                FloatM2D SimVals(numpins, largest, 0);
                oviPropertyManager->ReadProperty(VI_PR_READ_MEASURE_SAMPLES, (*me_ptr)->OviPinML, StartMeasureResultM2D, SimVals);
                StartMeasureValidResult = 2;
                }
            
            // Communicate the setup block to the current Shmoo if any:
            { SetupContext cxt;

            //-------------------------------------------------------------------------
            // Process the disconnect sequence ----------------------------------------
            //-------------------------------------------------------------------------
            if (found_dig_pins && (st.ConnectSequence == VI_MAKE_BEFORE_BREAK))
                {
                // Connect Digital
                ConnectState = CONNECT_ON;
                digPropertyManager->WriteProperty(DIGITAL_PR_DCL_PATH, (*me_ptr)->DigPinML, ConnectState);
                
                // Wait for the queued delays        
                cpmuDelayManager->WaitForSystem();
                
                // Disconnect CPMU and wait for system queued delays
                StartMeasure_CpmuConnection ((*me_ptr)->DigPinML, (*me_ptr)->OviPinML, SYSTEM_DISCONNECT_CPMU_PIN_TASK);
                }
            
            else if (found_dig_pins && (st.ConnectSequence == VI_BREAK_BEFORE_MAKE))
                {
                // Disconnect CPMU and wait for system queued delays
                StartMeasure_CpmuConnection ((*me_ptr)->DigPinML, (*me_ptr)->OviPinML, SYSTEM_DISCONNECT_CPMU_PIN_TASK);
                
                // Wait for the queued delays        
                cpmuDelayManager->WaitForSystem();
                
                // Connect Digital
                ConnectState = CONNECT_ON;
                digPropertyManager->WriteProperty(DIGITAL_PR_DCL_PATH, (*me_ptr)->DigPinML, ConnectState);
                }
            else  // NO BREAK
                {
                // Disconnect CPMU and wait for system queued delays
                StartMeasure_CpmuConnection ((*me_ptr)->DigPinML, (*me_ptr)->OviPinML, SYSTEM_DISCONNECT_CPMU_PIN_TASK);
                }

            } // End of setup block
            
            // Wait for the queued delays        
            cpmuDelayManager->WaitForSystem();

            // Terminate site loop if not site_serialize
            if (!(*me_ptr)->siteSerialize)
                site_loop_done = true;

            }  // End of for (SiteIter siter = ActiveSites.Begin()...

        if ((*me_ptr)->siteSerialize)
            RunTime.SetActiveSites(saved_sites);    

        }  // End of     for (me_ptr = MeasElementVector.begin()...

        CPMU_XDriver->ReleaseParallelOviPins();

    if (DEBUG_FLAG)
    {
        dump_cpmu_measure_setup_struct(st);
        dump_cpmu_measure_element_array();
        dump_cpmu_measure_answer_array();
	}
    }


////////////////////////////////////////////////////////////////////////////////
//
//     MEASURE SETUP
//
////////////////////////////////////////////////////////////////////////////////

class CPMU_X_PR_MEASURE_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:    
    CPMU_X_PR_MEASURE_SETUP () 
        : UTL_PROPERTY_STRUCT_PINML (UTL::CPMU_PR_MEASURE_SETUP, 
                                (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|
                                                           UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS)) {}

    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
        {
        const UTL_CPMU_MEASURE_SETUP_STRUCT& st =(const UTL_CPMU_MEASURE_SETUP_STRUCT&) value;
        PinML OviPins = CPMU_XDriver->GetOviPins(pins);
        const PinML *tmpPinML = cpmuPropertyManager->GetCurrentPins();
        
        UTL_PROPERTY_MANAGER::StuffContext stuffer
            (oviPropertyManager, VI_PR_MEASURE_VRANGE, CPMU_XDriver->HWTypeOVI, tmpPinML);
        
        // Call the validate methods of the atomic properties. Note that
        // this should be done through the Property Manager so that it
        // can save the values into the property cache in the  event of
        // data entry when the Write method will not be called.
        
        //Validate the Measure setups
        if (st.Task == UTL_CPMU_MEASURE_VRANGE_TASK)
            {
            if (!oviPropertyManager->ValidateProperty(VI_PR_MEASURE_VRANGE, OviPins, st.MeasureRange))
                {
                CPMU_XDriver->ReleaseOviPins(OviPins);
                return false;
                }
            }
        else if (st.Task == UTL_CPMU_MEASURE_IRANGE_TASK)
            {
            if (!oviPropertyManager->ValidateProperty(VI_PR_MEASURE_IRANGE, OviPins, st.MeasureRange))
                {
                CPMU_XDriver->ReleaseOviPins(OviPins);
                return false;
                }
            }
        else if (st.Task == UTL_CPMU_MEASURE_SAMPLES_TASK)
            {
            if (!oviPropertyManager->ValidateProperty(VI_PR_MEASURE_SAMPLES, OviPins, st.Samples))
                {
                CPMU_XDriver->ReleaseOviPins(OviPins);
                return false;
                }
            }
        else if (st.Task == UTL_CPMU_MEASURE_DELAY_TASK)
            {
            if (!oviPropertyManager->ValidateProperty(VI_PR_MEASURE_DELAY, OviPins, st.MeasureDelay))
                {
                CPMU_XDriver->ReleaseOviPins(OviPins);
                return false;
                }
            }
        else if (st.Task == UTL_CPMU_MEASURE_START_TASK ||
        		 st.Task == UTL_CPMU_MEASURE_START_WITHOUT_CLAMPS_TASK)
            {
            bool found_dig_pins = tmpPinML->VerifyBasicTypes(NullAndDigitalTypes);
            bool found_dsp_pins = tmpPinML->VerifyBasicTypes(NullAndDSPTypes);
            
            // Error for them both to be defined.
            if (found_dig_pins && found_dsp_pins)
                {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                "Mixing digital and DSP pins is not allowed in CPMU measurements",
                                NO_SITES, UTL_VOID,
                                __FILE__, __LINE__                          );
                return false;
                }

            // Error if dsp pins and not no_break
            if (found_dsp_pins && (st.ConnectSequence != VI_NO_BREAK))
                {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                "Only VI_NO_BREAK allowed with DSP pins",
                                NO_SITES, UTL_VOID,
                                __FILE__, __LINE__                          );
                return false;
                }
            
            // Validate the FORCEV properties
            if ((st.ForceMeasureType == VI_FORCE_V_MEASURE_I) || 
                (st.ForceMeasureType == VI_FORCE_V_MEASURE_V))
                {
                if (!oviPropertyManager->ValidateProperty(VI_PR_VFORCE, OviPins, st.ForceValue))
                    {
                    CPMU_XDriver->ReleaseOviPins(OviPins);
                    return false;
                    }
                if (st.Task == UTL_CPMU_MEASURE_START_TASK)
                	{
                	if (!oviPropertyManager->ValidateProperty(VI_PR_ICLAMP_MIN, OviPins, st.ClampMinValue))
                    	{
                    	CPMU_XDriver->ReleaseOviPins(OviPins);
                    	return false;
                    	}
                	if (!oviPropertyManager->ValidateProperty(VI_PR_ICLAMP_MAX, OviPins, st.ClampMaxValue))
                    	{
                    	CPMU_XDriver->ReleaseOviPins(OviPins);
                    	return false;
                    	}
                    }    
                }
            // Validate the FORCEI properties
            if ((st.ForceMeasureType == VI_FORCE_I_MEASURE_I) || 
                (st.ForceMeasureType == VI_FORCE_I_MEASURE_V))
                {
                if (!oviPropertyManager->ValidateProperty(VI_PR_IFORCE, OviPins, st.ForceValue))
                    {
                    CPMU_XDriver->ReleaseOviPins(OviPins);
                    return false;
                    }
                if (st.Task == UTL_CPMU_MEASURE_START_TASK)
                	{
	                if (!oviPropertyManager->ValidateProperty(VI_PR_VCLAMP_MIN, OviPins, st.ClampMinValue))
    	                {
        	            CPMU_XDriver->ReleaseOviPins(OviPins);
            	        return false;
                	    }
        	        if (!oviPropertyManager->ValidateProperty(VI_PR_VCLAMP_MAX, OviPins, st.ClampMaxValue))
            	        {
                	    CPMU_XDriver->ReleaseOviPins(OviPins);
                    	return false;
                    	}
                    }    
                }

            // Validate the MEASUREI properties
            if ((st.ForceMeasureType == VI_FORCE_I_MEASURE_I) || 
                (st.ForceMeasureType == VI_FORCE_V_MEASURE_I))
                {
                if (!oviPropertyManager->ValidateProperty(VI_PR_MEASURE_IRANGE, OviPins, st.MeasureRange))
                    {
                    CPMU_XDriver->ReleaseOviPins(OviPins);
                    return false;
                    }
                }
            // Validate the MEASUREV properties
            if ((st.ForceMeasureType == VI_FORCE_V_MEASURE_V) || 
                (st.ForceMeasureType == VI_FORCE_I_MEASURE_V))
                {
                if (!oviPropertyManager->ValidateProperty(VI_PR_MEASURE_VRANGE, OviPins, st.MeasureRange))
                    {
                    CPMU_XDriver->ReleaseOviPins(OviPins);
                    return false;
                    }
                }
            
            if ((st.MeasureMethod != MEASURE_PARALLEL) && (st.MeasureMethod != MEASURE_SERIAL))
                {
                CPMU_XDriver->ReleaseOviPins(OviPins);
                return false;
                }
            
            if ((st.ConnectSequence != VI_MAKE_BEFORE_BREAK) && 
                (st.ConnectSequence != VI_BREAK_BEFORE_MAKE) && 
                (st.ConnectSequence != VI_NO_BREAK))
                {
                CPMU_XDriver->ReleaseOviPins(OviPins);
                return false;
                }
            
            if (!oviPropertyManager->ValidateProperty(VI_PR_MEASURE_SAMPLES, OviPins, st.Samples))
                {
                CPMU_XDriver->ReleaseOviPins(OviPins);
                return false;
                }
            
            if (st.MeasureDelay.Valid() &&  // Can come as UTL_VOID from DC_TEST
                !oviPropertyManager->ValidateProperty(VI_PR_MEASURE_DELAY, OviPins, st.MeasureDelay))
                {
                CPMU_XDriver->ReleaseOviPins(OviPins);
                return false;
                }
            }
        else if (st.Task == UTL_CPMU_MEASURE_METHOD_TASK)
            {
            if ((st.MeasureMethod != MEASURE_PARALLEL) && (st.MeasureMethod != MEASURE_SERIAL))
                {
                CPMU_XDriver->ReleaseOviPins(OviPins);
                return false;
                }
            }
        CPMU_XDriver->ReleaseOviPins(OviPins);
        return true;
        }
    
    
    // Validation against hardware types. The structure-based properties
    // need to have this, because the system does not know to which
    // properties the structure members correspond.
    
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
        {
        UTL_PROPERTY_MANAGER::StuffContext stuffer
            (oviPropertyManager, VI_PR_SWITCH_MODE, CPMU_XDriver->HWTypeOVI,
             cpmuPropertyManager->GetCurrentPins());

        const UTL_CPMU_MEASURE_SETUP_STRUCT& st = (const UTL_CPMU_MEASURE_SETUP_STRUCT&)value;
        // Call the validate methods of the atomic properties, for which 
        // there have to be global references:
        if (st.Task == UTL_CPMU_MEASURE_VRANGE_TASK)
            {
            UTL_PROPERTY_FLOAT_PM1D *oviMeasVRange =  (UTL_PROPERTY_FLOAT_PM1D *)(oviPropertyManager->GetPropertyInstance(VI_PR_MEASURE_VRANGE));
            if (!oviMeasVRange->Validate(0, st.MeasureRange[pin_index]))
                return false;
            }
        else if (st.Task == UTL_CPMU_MEASURE_IRANGE_TASK)
            {
            UTL_PROPERTY_FLOAT_PM1D *oviMeasIRange =  (UTL_PROPERTY_FLOAT_PM1D *)(oviPropertyManager->GetPropertyInstance(VI_PR_MEASURE_IRANGE));
            if (!oviMeasIRange->Validate(0, st.MeasureRange[pin_index]))
                return false;
            }
        else if (st.Task == UTL_CPMU_MEASURE_SAMPLES_TASK)
            {
            UTL_PROPERTY_FLOAT_PM1D *oviMeasSamples =  (UTL_PROPERTY_FLOAT_PM1D *)(oviPropertyManager->GetPropertyInstance(VI_PR_MEASURE_SAMPLES));
            if (!oviMeasSamples->Validate(0, st.Samples[pin_index]))
                return false;
            }
        else if (st.Task == UTL_CPMU_MEASURE_DELAY_TASK)
            {
            UTL_PROPERTY_FLOAT_PM1D *oviMeasDelay =  (UTL_PROPERTY_FLOAT_PM1D *)(oviPropertyManager->GetPropertyInstance(VI_PR_MEASURE_DELAY));
            if (!oviMeasDelay->Validate(0, st.MeasureDelay[pin_index]))
                return false;
            }
        if (st.Task == UTL_CPMU_MEASURE_START_TASK ||
        	st.Task == UTL_CPMU_MEASURE_START_WITHOUT_CLAMPS_TASK)
            {
            if ((st.MeasureMethod != MEASURE_PARALLEL) && (st.MeasureMethod != MEASURE_SERIAL))
                return false;
            
            // Validate the FORCEV properties
            if ((st.ForceMeasureType == VI_FORCE_V_MEASURE_I) || 
                (st.ForceMeasureType == VI_FORCE_V_MEASURE_V))
                {
                UTL_PROPERTY_FLOAT_PM1D *oviForce =  (UTL_PROPERTY_FLOAT_PM1D *)(oviPropertyManager->GetPropertyInstance(VI_PR_VFORCE));
                if (!oviForce->Validate(0, st.ForceValue[pin_index]))
                    return false;

                if (st.Task == UTL_CPMU_MEASURE_START_TASK)
                	{
                	UTL_PROPERTY_FLOAT_PM1D *oviClampMin =  (UTL_PROPERTY_FLOAT_PM1D *)(oviPropertyManager->GetPropertyInstance(VI_PR_ICLAMP_MIN));
                	if (!oviClampMin->Validate(0, st.ClampMinValue[pin_index]))
                   	 	return false;

                	UTL_PROPERTY_FLOAT_PM1D *oviClampMax =  (UTL_PROPERTY_FLOAT_PM1D *)(oviPropertyManager->GetPropertyInstance(VI_PR_ICLAMP_MAX));
                	if (!oviClampMax->Validate(0, st.ClampMaxValue[pin_index]))
                    	return false;
                    }    
                }
                
            // Validate the FORCEI properties
            if ((st.ForceMeasureType == VI_FORCE_I_MEASURE_I) || 
                (st.ForceMeasureType == VI_FORCE_I_MEASURE_V))
                {
                UTL_PROPERTY_FLOAT_PM1D *oviForce =  (UTL_PROPERTY_FLOAT_PM1D *)(oviPropertyManager->GetPropertyInstance(VI_PR_IFORCE));
                if (!oviForce->Validate(0, st.ForceValue[pin_index]))
                    return false;

                if (st.Task == UTL_CPMU_MEASURE_START_TASK)
                	{
                    UTL_PROPERTY_FLOAT_PM1D *oviClampMin =  (UTL_PROPERTY_FLOAT_PM1D *)(oviPropertyManager->GetPropertyInstance(VI_PR_VCLAMP_MIN));
                    if (!oviClampMin->Validate(0, st.ClampMinValue[pin_index]))
                        return false;
                    
                    UTL_PROPERTY_FLOAT_PM1D *oviClampMax =  (UTL_PROPERTY_FLOAT_PM1D *)(oviPropertyManager->GetPropertyInstance(VI_PR_VCLAMP_MAX));
                    if (!oviClampMax->Validate(0, st.ClampMaxValue[pin_index]))
                        return false;
                	}
                }
                
            // Validate the MEASURE I properties
            if ((st.ForceMeasureType == VI_FORCE_V_MEASURE_I) || 
                (st.ForceMeasureType == VI_FORCE_I_MEASURE_I))
                {
                UTL_PROPERTY_FLOAT_PM1D *oviMeasRange =  (UTL_PROPERTY_FLOAT_PM1D *)(oviPropertyManager->GetPropertyInstance(VI_PR_MEASURE_IRANGE));
                if (!oviMeasRange->Validate(0, st.MeasureRange[pin_index]))
                    return false;
                }
            // Validate the MEASURE V properties
            if ((st.ForceMeasureType == VI_FORCE_V_MEASURE_V) || 
                (st.ForceMeasureType == VI_FORCE_I_MEASURE_V))
                {
                UTL_PROPERTY_FLOAT_PM1D *oviMeasRange =  (UTL_PROPERTY_FLOAT_PM1D *)(oviPropertyManager->GetPropertyInstance(VI_PR_MEASURE_VRANGE));
                if (!oviMeasRange->Validate(0, st.MeasureRange[pin_index]))
                    return false;
                }
            
            UTL_PROPERTY_UNSIGNED_PM1D *oviMeasSamples =  (UTL_PROPERTY_UNSIGNED_PM1D *)(oviPropertyManager->GetPropertyInstance(VI_PR_MEASURE_SAMPLES));
            if (!oviMeasSamples->Validate(0, st.Samples[pin_index]))
                return false;

            if (st.MeasureDelay.Valid())
            	{            
            	UTL_PROPERTY_FLOAT_PM1D *oviMeasDelay =  (UTL_PROPERTY_FLOAT_PM1D *)(oviPropertyManager->GetPropertyInstance(VI_PR_MEASURE_DELAY));
            	if (!oviMeasDelay->Validate(0, st.MeasureDelay[pin_index]))
                    return false;
            	}
            }
        return true;       
        }
    
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
        {
        const UTL_CPMU_MEASURE_SETUP_STRUCT& st = (const UTL_CPMU_MEASURE_SETUP_STRUCT&)value;

        // Bail out early if it's the measure task
        if (st.Task == UTL_CPMU_MEASURE_START_TASK||
        	st.Task == UTL_CPMU_MEASURE_START_WITHOUT_CLAMPS_TASK)
            {
//             CPMU_XDriver->StartMeasureTask(pins, st);
            StartMeasureTask(pins, st);
            return;
            }

        PinML OviPins = CPMU_XDriver->GetOviPins(pins);

        UTL_PROPERTY_MANAGER::StuffContext stuffer
            (oviPropertyManager, VI_PR_SWITCH_MODE, CPMU_XDriver->HWTypeOVI, 
             cpmuPropertyManager->GetCurrentPins());
        
	// Turns off the property validation, because we just did it in the Validate 
        // method:
        UTL_PROPERTY_MANAGER::SetPropertyValidation (false);

        if (DEBUG_FLAG)
            dump_cpmu_measure_setup_struct(st);

        switch (st.Task)
            {
            // We do this if the HW cannot broadcast (X-series or Diamond for multisite/array data)
            // Don't pull the data iterator constructors outside of  this block on Diamond, 
            // because they will slow down  the singe-valued scenario above.
            
            case UTL_CPMU_MEASURE_VRANGE_TASK:
                oviPropertyManager->WriteProperty( VI_PR_MEASURE_SETUP, OviPins,  
                                                   UTL_VI_MEASURE_SETUP_STRUCT (UTL_VI_MEASURE_VRANGE_TASK, st.MeasureRange));
                break;
            case UTL_CPMU_MEASURE_IRANGE_TASK:
                oviPropertyManager->WriteProperty( VI_PR_MEASURE_SETUP, OviPins,  
                                                   UTL_VI_MEASURE_SETUP_STRUCT (UTL_VI_MEASURE_IRANGE_TASK, st.MeasureRange));
                break;
            case UTL_CPMU_MEASURE_SAMPLES_TASK:
                oviPropertyManager->WriteProperty( VI_PR_MEASURE_SETUP, OviPins,  
                                                   UTL_VI_MEASURE_SETUP_STRUCT (UTL_VI_MEASURE_SAMPLES_TASK, st.Samples));
                break;
            case UTL_CPMU_MEASURE_DELAY_TASK:
                oviPropertyManager->WriteProperty( VI_PR_MEASURE_SETUP, OviPins,  
                                                   UTL_VI_MEASURE_SETUP_STRUCT (UTL_VI_MEASURE_DELAY_TASK, UTL_VOID, UTL_VOID, 
                                                   UTL_VOID,  UTL_VOID, st.MeasureDelay ));
                break;

                // Note not part of the VI measure setup
            case UTL_CPMU_MEASURE_METHOD_TASK:
                oviPropertyManager->WriteProperty( VI_PR_MEASURE_METHOD, st.MeasureMethod);
                break;

            case UTL_CPMU_MEASURE_INITIALIZE_TASK:
                oviPropertyManager->WriteProperty( VI_PR_MEASURE_SETUP, OviPins,  
                                                   UTL_VI_MEASURE_SETUP_STRUCT (UTL_VI_MEASURE_VRANGE_TASK, FloatM1D(OviPins.GetNumPins(),16.0)));
                oviPropertyManager->WriteProperty( VI_PR_MEASURE_SETUP, OviPins,  
                                                   UTL_VI_MEASURE_SETUP_STRUCT (UTL_VI_MEASURE_IRANGE_TASK, FloatM1D(OviPins.GetNumPins(),1.0)));
                oviPropertyManager->WriteProperty( VI_PR_MEASURE_SETUP, OviPins,  
                                                   UTL_VI_MEASURE_SETUP_STRUCT (UTL_VI_MEASURE_SAMPLES_TASK, st.Samples));
                oviPropertyManager->WriteProperty( VI_PR_MEASURE_SETUP, OviPins,  
                                                   UTL_VI_MEASURE_SETUP_STRUCT (UTL_VI_MEASURE_DELAY_TASK, UTL_VOID, UTL_VOID, 
                                                   UTL_VOID,  UTL_VOID, st.MeasureDelay));
                oviPropertyManager->WriteProperty( VI_PR_MEASURE_METHOD, st.MeasureMethod);
                break;

            case UTL_CPMU_MEASURE_START_TASK:
                // Should never get here because we detect it and handle it earlier
//                 CPMU_XDriver->StartMeasureTask(pins, st);
                StartMeasureTask(pins, st);
                break;

            case UTL_CPMU_MEASURE_VAVERAGE_TASK:
                oviPropertyManager->WriteProperty (VI_PR_MEASURE_SETUP, OviPins, 
                                                   UTL_VI_MEASURE_SETUP_STRUCT(UTL_VI_MEASURE_VAVERAGE_TASK));
                break;

            case UTL_CPMU_MEASURE_VSAMPLES_TASK:
                oviPropertyManager->WriteProperty (VI_PR_MEASURE_SETUP, OviPins, 
                                                   UTL_VI_MEASURE_SETUP_STRUCT(UTL_VI_MEASURE_VSAMPLES_TASK));
                break;

            case UTL_CPMU_MEASURE_IAVERAGE_TASK:
                oviPropertyManager->WriteProperty (VI_PR_MEASURE_SETUP, OviPins,
                                                   UTL_VI_MEASURE_SETUP_STRUCT(UTL_VI_MEASURE_IAVERAGE_TASK));
                break;

            case UTL_CPMU_MEASURE_ISAMPLES_TASK:
                oviPropertyManager->WriteProperty (VI_PR_MEASURE_SETUP, OviPins,
                                                   UTL_VI_MEASURE_SETUP_STRUCT(UTL_VI_MEASURE_ISAMPLES_TASK));
                break;

            default:
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                "Unhandled CPMU Measure setup task",
                                NO_SITES, UTL_VOID,
                                __FILE__, __LINE__                          );
                break;
            }
        CPMU_XDriver->ReleaseOviPins(OviPins);
        UTL_PROPERTY_MANAGER::SetPropertyValidation (true);
        }
};




/////////////////////////////////////////////////////////////
//   INVALID MEASURE VALUE
/////////////////////////////////////////////////////////////
class CPMU_X_PR_INVALID_MEASURE_VALUE : public UTL_PROPERTY_FLOAT_PM1D
{
public:
     CPMU_X_PR_INVALID_MEASURE_VALUE() 
        :  UTL_PROPERTY_FLOAT_PM1D(CPMU_PR_INVALID_MEASURE_VALUE_PM1D, 
                                   (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_VALIDATE), 
                                   FX_MAX_TESTER_PINS, UTL_FAIL_VALUE) {}
    void Write    (const utl_IPinML& pins, const FloatM1D& value);
    void Read     (const utl_IPinML& pins,       FloatM1D& value);
};

void CPMU_X_PR_INVALID_MEASURE_VALUE::Write(const utl_IPinML& pins, const FloatM1D& value)
    {
    PinML OviPins = CPMU_XDriver->GetOviPins(pins);

    UTL_PROPERTY_MANAGER::StuffContext stuffer
        (oviPropertyManager, VI_PR_INVALID_MEASURE_VALUE, CPMU_XDriver->HWTypeOVI,
         cpmuPropertyManager->GetCurrentPins());
    oviPropertyManager->WriteProperty(VI_PR_INVALID_MEASURE_VALUE, OviPins, value); 

    CPMU_XDriver->ReleaseOviPins(OviPins);
    } 

void CPMU_X_PR_INVALID_MEASURE_VALUE::Read(const utl_IPinML& pins, FloatM1D& value)
    {
    PinML OviPins = CPMU_XDriver->GetOviPins(pins);

    UTL_PROPERTY_MANAGER::StuffContext stuffer
        (oviPropertyManager, VI_PR_INVALID_MEASURE_VALUE, CPMU_XDriver->HWTypeOVI,
         cpmuPropertyManager->GetCurrentPins());
    oviPropertyManager->GetProperty(VI_PR_INVALID_MEASURE_VALUE, OviPins, value);

    CPMU_XDriver->ReleaseOviPins(OviPins);
    } 


/////////////////////////////////////////////////////////////
//   MEASURE VRANGE
/////////////////////////////////////////////////////////////
class CPMU_X_PR_MEASURED_VRANGE : public UTL_PROPERTY_FLOAT_PM1D
{
public:
    CPMU_X_PR_MEASURED_VRANGE() 
        : UTL_PROPERTY_FLOAT_PM1D(CPMU_PR_VMEASURED_RANGE_PM1D, 
                                  (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), 
                                   FX_MAX_TESTER_PINS, 16.0) {}
    void GetConstraints (const utl_IPinML& p, FloatM1D& min, FloatM1D& max) const;
    void Read     (const utl_IPinML& pins, FloatM1D& value);
};

void CPMU_X_PR_MEASURED_VRANGE::Read (const utl_IPinML& pins, FloatM1D& value)
    {
    PinML OviPins = CPMU_XDriver->GetOviPins(pins);

    UTL_PROPERTY_MANAGER::StuffContext stuffer
        (oviPropertyManager, VI_PR_MEASURE_VRANGE, CPMU_XDriver->HWTypeOVI,
         cpmuPropertyManager->GetCurrentPins());
    oviPropertyManager->GetProperty(VI_PR_MEASURE_VRANGE, OviPins, value);

    CPMU_XDriver->ReleaseOviPins(OviPins);
    }


void CPMU_X_PR_MEASURED_VRANGE::GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const
    {
    PinML OviPins = CPMU_XDriver->GetOviPins(pins);

    int numpins = pins.GetNumPins();
    FloatS1D minConstraint(numpins);
    FloatS1D maxConstraint(numpins);

    UTL_PROPERTY_MANAGER::StuffContext stuffer
        (oviPropertyManager, VI_PR_MEASURE_VRANGE, CPMU_XDriver->HWTypeOVI,
         cpmuPropertyManager->GetCurrentPins());
    oviPropertyManager->GetPropertyConstraints (VI_PR_MEASURE_VRANGE, OviPins, minConstraint, maxConstraint);
    min = minConstraint;
    max = maxConstraint;

    CPMU_XDriver->ReleaseOviPins(OviPins);
    }


/////////////////////////////////////////////////////////////
//   MEASURE IRANGE
/////////////////////////////////////////////////////////////
class CPMU_X_PR_MEASURED_IRANGE : public UTL_PROPERTY_FLOAT_PM1D
{
public:
    CPMU_X_PR_MEASURED_IRANGE() 
        : UTL_PROPERTY_FLOAT_PM1D(CPMU_PR_IMEASURED_RANGE_PM1D, 
                                  (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), 
                                   FX_MAX_TESTER_PINS, 0.00005) {}
    void GetConstraints (const utl_IPinML& p, FloatM1D& min, FloatM1D& max) const;
    void Read     (const utl_IPinML& pins, FloatM1D& value);
};

void CPMU_X_PR_MEASURED_IRANGE::Read (const utl_IPinML& pins, FloatM1D& value)
    {
    PinML OviPins = CPMU_XDriver->GetOviPins(pins);

    UTL_PROPERTY_MANAGER::StuffContext stuffer
        (oviPropertyManager, VI_PR_MEASURE_IRANGE, CPMU_XDriver->HWTypeOVI, 
         cpmuPropertyManager->GetCurrentPins());
    oviPropertyManager->GetProperty(VI_PR_MEASURE_IRANGE, OviPins, value);

    CPMU_XDriver->ReleaseOviPins(OviPins);
    }


void CPMU_X_PR_MEASURED_IRANGE::GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const
    {
    PinML OviPins = CPMU_XDriver->GetOviPins(pins);

    int numpins = pins.GetNumPins();
    FloatS1D minConstraint(numpins);
    FloatS1D maxConstraint(numpins);

    UTL_PROPERTY_MANAGER::StuffContext stuffer
        (oviPropertyManager, VI_PR_MEASURE_IRANGE, CPMU_XDriver->HWTypeOVI,
         cpmuPropertyManager->GetCurrentPins());
    oviPropertyManager->GetPropertyConstraints (VI_PR_MEASURE_IRANGE, OviPins, minConstraint, maxConstraint);
    min = minConstraint;
    max = maxConstraint;

    CPMU_XDriver->ReleaseOviPins(OviPins);
    }


/////////////////////////////////////////////////////////////
//   MEASURE SAMPLES
/////////////////////////////////////////////////////////////
class CPMU_X_PR_MEASURE_SAMPLES : public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    CPMU_X_PR_MEASURE_SAMPLES() 
        : UTL_PROPERTY_UNSIGNED_PM1D(CPMU_PR_MEASURED_SAMPLES_PM1D, 
                                  (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), 
                                   FX_MAX_TESTER_PINS, 1) {}
    void GetConstraints (const utl_IPinML& p, UnsignedM1D& min, UnsignedM1D& max) const;
    void Read     (const utl_IPinML& pins, UnsignedM1D& value);
};

void CPMU_X_PR_MEASURE_SAMPLES::Read (const utl_IPinML& pins, UnsignedM1D& value)
    {
    PinML OviPins = CPMU_XDriver->GetOviPins(pins);

    UTL_PROPERTY_MANAGER::StuffContext stuffer
        (oviPropertyManager, VI_PR_MEASURE_SAMPLES, CPMU_XDriver->HWTypeOVI,
         cpmuPropertyManager->GetCurrentPins());
    oviPropertyManager->GetProperty(VI_PR_MEASURE_SAMPLES, OviPins, value);

    CPMU_XDriver->ReleaseOviPins(OviPins);
    }



//    void CPMU_X_PR_MEASURE_SAMPLES::GetConstraints (double& min, double& max) const { min = -DBL_MAX; max = DBL_MAX; }

void CPMU_X_PR_MEASURE_SAMPLES::GetConstraints (const utl_IPinML& pins, UnsignedM1D& min, UnsignedM1D& max) const
    {
    PinML OviPins = CPMU_XDriver->GetOviPins(pins);

    int numpins = pins.GetNumPins();
    UnsignedS1D minConstraint(numpins);
    UnsignedS1D maxConstraint(numpins);

    UTL_PROPERTY_MANAGER::StuffContext stuffer
        (oviPropertyManager, VI_PR_MEASURE_SAMPLES, CPMU_XDriver->HWTypeOVI,
         cpmuPropertyManager->GetCurrentPins());
    oviPropertyManager->GetPropertyConstraints (VI_PR_MEASURE_SAMPLES, OviPins, minConstraint, maxConstraint);
    min = minConstraint;
    max = maxConstraint;

    CPMU_XDriver->ReleaseOviPins(OviPins);
    }


/////////////////////////////////////////////////////////////
//   MEASURE DELAY
/////////////////////////////////////////////////////////////
class CPMU_X_PR_MEASURE_DELAY : public UTL_PROPERTY_FLOAT_PM1D
{
public:
    CPMU_X_PR_MEASURE_DELAY() 
        : UTL_PROPERTY_FLOAT_PM1D(CPMU_PR_MEASURE_DELAY_PM1D, 
                                  (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), 
                                   FX_MAX_TESTER_PINS, 0.00000012 * 42) {}
    void GetConstraints (const utl_IPinML& p, FloatM1D& min, FloatM1D& max) const;
    void Read     (const utl_IPinML& pins, FloatM1D& value);
};

void CPMU_X_PR_MEASURE_DELAY::Read (const utl_IPinML& pins, FloatM1D& value)
    {
    PinML OviPins = CPMU_XDriver->GetOviPins(pins);

    UTL_PROPERTY_MANAGER::StuffContext stuffer
        (oviPropertyManager, VI_PR_MEASURE_DELAY, CPMU_XDriver->HWTypeOVI,
         cpmuPropertyManager->GetCurrentPins());
    oviPropertyManager->GetProperty(VI_PR_MEASURE_DELAY, OviPins, value);

    CPMU_XDriver->ReleaseOviPins(OviPins);
    }

//    void CPMU_X_PR_MEASURE_DELAY::GetConstraints (double& min, double& max) const { min = -DBL_MAX; max = DBL_MAX; }

void CPMU_X_PR_MEASURE_DELAY::GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const
    {
    PinML OviPins = CPMU_XDriver->GetOviPins(pins);

    int numpins = pins.GetNumPins();
    FloatS1D minConstraint(numpins);
    FloatS1D maxConstraint(numpins);

    UTL_PROPERTY_MANAGER::StuffContext stuffer
        (oviPropertyManager, VI_PR_MEASURE_DELAY, CPMU_XDriver->HWTypeOVI,
         cpmuPropertyManager->GetCurrentPins());
    oviPropertyManager->GetPropertyConstraints (VI_PR_MEASURE_DELAY, OviPins, minConstraint, maxConstraint);
    min = minConstraint;
    max = maxConstraint;

    CPMU_XDriver->ReleaseOviPins(OviPins);
    }


/////////////////////////////////////////////////////////////
//   MEASURE METHOD
/////////////////////////////////////////////////////////////
class CPMU_X_PR_MEASURE_METHOD : public UTL_PROPERTY_ENUM_S<UTL::MEASURE_METHOD>
{
public:
    CPMU_X_PR_MEASURE_METHOD() 
        : UTL_PROPERTY_ENUM_S<UTL::MEASURE_METHOD>(CPMU_PR_MEASURE_METHOD_S, 
                                  (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), 
                                   MEASURE_PARALLEL) 
        {
        AddConstraint(MEASURE_PARALLEL);
        AddConstraint(MEASURE_SERIAL);
        }
    //void GetConstraints (const utl_IPinML& p, FloatM1D& min, FloatM1D& max) const;
    void Read (MeasureMethodS& value);
};
void CPMU_X_PR_MEASURE_METHOD::Read (MeasureMethodS& value)
{
    // Get connect path from OVI:
    UTL_PROPERTY_MANAGER::StuffContext stuffer
        (oviPropertyManager, VI_PR_MEASURE_METHOD, CPMU_XDriver->HWTypeOVI,
         cpmuPropertyManager->GetCurrentPins());
    oviPropertyManager->GetProperty(VI_PR_MEASURE_METHOD, value);
}


/////////////////////////////////////////////////////////////
//   MEASURE TYPE
/////////////////////////////////////////////////////////////
class  CPMU_X_PR_MEASURE_TYPE  : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_TYPE> 
{
public:
    CPMU_X_PR_MEASURE_TYPE () 
        :  UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_TYPE> (CPMU_PR_MEASURE_TYPE_PM1D, 
                                 (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE), 
                                 FX_MAX_TESTER_PINS, UTL::VI_MEASURE_V) {}
    //bool Validate (const utl_IPinML& pins, const IntM1D& value) const;
    void Read     (const utl_IPinML& pins,       VIMeasureTypeM1D& value);
};

void CPMU_X_PR_MEASURE_TYPE::Read(const utl_IPinML& pins, VIMeasureTypeM1D& value)
    {
    PinML OviPins = CPMU_XDriver->GetOviPins(pins);

    int numpins = OviPins.GetNumPins();
    VIMeasureTypeM1D measure_type(numpins);

    UTL_PROPERTY_MANAGER::StuffContext stuffer
        (oviPropertyManager, VI_PR_MEASURE_TYPE, CPMU_XDriver->HWTypeOVI,
         cpmuPropertyManager->GetCurrentPins());
    oviPropertyManager->GetProperty(VI_PR_MEASURE_TYPE, OviPins, measure_type);
    value = measure_type;
//     value = VI.GetMeasureType(cpmuPins);

    CPMU_XDriver->ReleaseOviPins(OviPins);
    } 


/////////////////////////////////////////////////////////////
//   MEASURE MODE
/////////////////////////////////////////////////////////////
class  CPMU_X_PR_MEASURE_MODE  : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_MODE> 
{
public:
    CPMU_X_PR_MEASURE_MODE () 
        :  UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_MODE> (CPMU_PR_MEASURE_MODE_PM1D, 
                                 (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE), 
                                 FX_MAX_TESTER_PINS, UTL::VI_MEASURE_SAMPLES) {}
    //bool Validate (const utl_IPinML& pins, const IntM1D& value) const;
    void Read     (const utl_IPinML& pins,       VIMeasureModeM1D& value);
};

void CPMU_X_PR_MEASURE_MODE::Read(const utl_IPinML& pins, VIMeasureModeM1D& value)
    {
    PinML OviPins = CPMU_XDriver->GetOviPins(pins);
    int numpins = OviPins.GetNumPins();
    VIMeasureModeM1D measure_mode(numpins);

    UTL_PROPERTY_MANAGER::StuffContext stuffer
        (oviPropertyManager, VI_PR_MEASURE_MODE, CPMU_XDriver->HWTypeOVI,
         cpmuPropertyManager->GetCurrentPins());
    oviPropertyManager->GetProperty(VI_PR_MEASURE_MODE, OviPins, measure_mode);
    value = measure_mode;
//     value = VI.GetMeasureMode(cpmuPins);

    CPMU_XDriver->ReleaseOviPins(OviPins);
    } 



/////////////////////////////////////////////////////////////
//   MEASURE CLEAR
/////////////////////////////////////////////////////////////
class CPMU_X_PR_MEASURE_CLEAR : public UTL_PROPERTY_INT_PINML
{
public:
    CPMU_X_PR_MEASURE_CLEAR() 
        : UTL_PROPERTY_INT_PINML (CPMU_PR_CLEAR_MEASUREMENTS_PM1D, 
                                  (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_VALIDATE))
        {}
    void Write (const utl_IPinML& pins, const int& value);
};
void CPMU_X_PR_MEASURE_CLEAR::Write (const utl_IPinML& pins, const int& value)
    {
    PinML OviPins = CPMU_XDriver->GetOviPins(pins);

    // Invalidate any Measure stored data regardless of pins
    StartMeasureValidResult = 0;

    UTL_PROPERTY_MANAGER::StuffContext stuffer
        (oviPropertyManager, VI_PR_READ_MEASURE_AVERAGE, CPMU_XDriver->HWTypeOVI,
         cpmuPropertyManager->GetCurrentPins());
    oviPropertyManager->WriteProperty(VI_PR_MEASURE_CLEAR, OviPins, value);

    CPMU_XDriver->ReleaseOviPins(OviPins);
    }



/////////////////////////////////////////////////////////////
//   MEASURE V AVERAGE
/////////////////////////////////////////////////////////////
class  CPMU_X_PR_MEASURED_V_AVERAGE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    CPMU_X_PR_MEASURED_V_AVERAGE() 
        : UTL_PROPERTY_FLOAT_PM1D(CPMU_PR_MEASURED_V_AVERAGE_PM1D, 
                                  (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE), 
                                   FX_MAX_TESTER_PINS, 0.0) {}
    void Read  (const utl_IPinML& pins, FloatM1D& value);
};

void CPMU_X_PR_MEASURED_V_AVERAGE::Read (const utl_IPinML& pins, FloatM1D& value)
    {
    PinML OviPins = CPMU_XDriver->GetOviPins(pins);
    utl_IPinML OviIPins = UTL_GetInternalPinML(OviPins);

    UTL_PROPERTY_MANAGER::StuffContext stuffer
        (oviPropertyManager, VI_PR_READ_MEASURE_AVERAGE, CPMU_XDriver->HWTypeOVI,
         cpmuPropertyManager->GetCurrentPins());
    oviPropertyManager->ReadProperty(VI_PR_READ_MEASURE_AVERAGE, OviIPins, value);

    CPMU_XDriver->ReleaseOviPins(OviPins);
    } 

/////////////////////////////////////////////////////////////
//   MEASURE V SAMPLE
/////////////////////////////////////////////////////////////
class  CPMU_X_PR_MEASURED_V_SAMPLE: public UTL_PROPERTY_FLOAT_PM2D
{
public:
    CPMU_X_PR_MEASURED_V_SAMPLE() 
        : UTL_PROPERTY_FLOAT_PM2D(CPMU_PR_MEASURED_V_SAMPLE_PM2D, 
                                  (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE)) {}
    void Read  (const utl_IPinML& pins, FloatM2D& value);
};

void CPMU_X_PR_MEASURED_V_SAMPLE::Read (const utl_IPinML& pins, FloatM2D& value)
    {
    PinML OviPins = CPMU_XDriver->GetOviPins(pins);
    utl_IPinML OviIPins = UTL_GetInternalPinML(OviPins);

    UTL_PROPERTY_MANAGER::StuffContext stuffer
        (oviPropertyManager, VI_PR_READ_MEASURE_SAMPLES, CPMU_XDriver->HWTypeOVI,
         cpmuPropertyManager->GetCurrentPins());
    oviPropertyManager->ReadProperty(VI_PR_READ_MEASURE_SAMPLES, OviIPins, value);

    CPMU_XDriver->ReleaseOviPins(OviPins);
    } 


/////////////////////////////////////////////////////////////
//   MEASURE I AVERAGE
/////////////////////////////////////////////////////////////
class  CPMU_X_PR_MEASURED_I_AVERAGE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    CPMU_X_PR_MEASURED_I_AVERAGE() 
        : UTL_PROPERTY_FLOAT_PM1D(CPMU_PR_MEASURED_I_AVERAGE_PM1D, 
                                  (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE), 
                                   FX_MAX_TESTER_PINS, 0.0) {}
    void Read  (const utl_IPinML& pins, FloatM1D& value);
};


void CPMU_X_PR_MEASURED_I_AVERAGE::Read (const utl_IPinML& pins, FloatM1D& value)
    {
    PinML OviPins = CPMU_XDriver->GetOviPins(pins);
    utl_IPinML OviIPins = UTL_GetInternalPinML(OviPins);

    UTL_PROPERTY_MANAGER::StuffContext stuffer
        (oviPropertyManager, VI_PR_READ_MEASURE_AVERAGE, CPMU_XDriver->HWTypeOVI,
         cpmuPropertyManager->GetCurrentPins());
    oviPropertyManager->ReadProperty(VI_PR_READ_MEASURE_AVERAGE, OviIPins, value);

    CPMU_XDriver->ReleaseOviPins(OviPins);
    } 

/////////////////////////////////////////////////////////////
//   MEASURE I SAMPLE
/////////////////////////////////////////////////////////////
class  CPMU_X_PR_MEASURED_I_SAMPLE: public UTL_PROPERTY_FLOAT_PM2D
{
public:
    CPMU_X_PR_MEASURED_I_SAMPLE() 
        : UTL_PROPERTY_FLOAT_PM2D(CPMU_PR_MEASURED_I_SAMPLE_PM2D, 
                                  (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE)) {}
    void Read  (const utl_IPinML& pins, FloatM2D& value);
};

void CPMU_X_PR_MEASURED_I_SAMPLE::Read (const utl_IPinML& pins, FloatM2D& value)
    {
    PinML OviPins = CPMU_XDriver->GetOviPins(pins);
    utl_IPinML OviIPins = UTL_GetInternalPinML(OviPins);

    UTL_PROPERTY_MANAGER::StuffContext stuffer
        (oviPropertyManager, VI_PR_READ_MEASURE_SAMPLES, CPMU_XDriver->HWTypeOVI,
         cpmuPropertyManager->GetCurrentPins());
    oviPropertyManager->ReadProperty(VI_PR_READ_MEASURE_SAMPLES, OviIPins, value);

    CPMU_XDriver->ReleaseOviPins(OviPins);
    } 


/////////////////////////////////////////////////////////////
//   MEASURE
//
//   This is the measure called from CPMU.ReadMeasureAverage and 
//                                   CPMU.ReadMeasureGanged
//
/////////////////////////////////////////////////////////////
class  CPMU_X_PR_MEASURED: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    CPMU_X_PR_MEASURED() 
        : UTL_PROPERTY_FLOAT_PM1D(CPMU_PR_MEASURED_PM1D, 
                                  (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE), 
                                  FX_MAX_TESTER_PINS, 0.0) {}
    void Read  (const utl_IPinML& pins, FloatM1D& value);
};
void CPMU_X_PR_MEASURED::Read (const utl_IPinML& pins, FloatM1D& value)
    {
    // Check to see if a Measure result is pending
    if (StartMeasureValidResult != 0)
        {
        if (DEBUG_FLAG)
            dump_cpmu_measure_answer_array();
        // Is  it a straight M1D copy?
        if ((StartMeasureValidResult == 1) && (pins == StartMeasurePins))
            {
            // Copy over the results read during the measure
            pin_copy_M1D (StartMeasureResultM1D, value, pins);
            }
        // Is it a samples that needs to be averaged?
        if ((StartMeasureValidResult == 2) && (pins == StartMeasurePins))
            {
            // Copy over the results read during the measure
            pin_avg_M2D (StartMeasureResultM2D, value, pins);
            }
        }
    
    else
        {
        PinML OviPins = CPMU_XDriver->GetOviPins(pins);
        utl_IPinML OviIPins = UTL_GetInternalPinML(OviPins);
        
        UTL_PROPERTY_MANAGER::StuffContext stuffer
            (oviPropertyManager, VI_PR_READ_MEASURE_AVERAGE, CPMU_XDriver->HWTypeOVI,
             cpmuPropertyManager->GetCurrentPins());
        oviPropertyManager->ReadProperty(VI_PR_READ_MEASURE_AVERAGE, OviIPins, value);
        
        CPMU_XDriver->ReleaseOviPins(OviPins);
        }
    } 

/////////////////////////////////////////////////////////////
//  MEASURE
//
//  This is the measure called from CPMU.ReadMeasureSamples
//
/////////////////////////////////////////////////////////////
class  CPMU_X_PR_MEASURED2D: public UTL_PROPERTY_FLOAT_PM2D
{
public:
    CPMU_X_PR_MEASURED2D() 
        : UTL_PROPERTY_FLOAT_PM2D(CPMU_PR_MEASURED_PM2D, 
                                  (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE)) {}
    void Read  (const utl_IPinML& pins, FloatM2D& value);
};
void CPMU_X_PR_MEASURED2D::Read (const utl_IPinML& pins, FloatM2D& value)
    {
    // Check to see if a Measure result is pending
    if ((StartMeasureValidResult == 2) && (pins == StartMeasurePins))
        {
        if (DEBUG_FLAG)
            dump_cpmu_measure_answer_array();
        // Copy over the results read during the measure
        pin_copy_M2D (StartMeasureResultM2D, value, pins);
        StartMeasureValidResult = 0;  // Clear valid result indicator
        }

    else  // Just read from the property.
        {
        PinML OviPins = CPMU_XDriver->GetOviPins(pins);
        utl_IPinML OviIPins = UTL_GetInternalPinML(OviPins);
        
        UTL_PROPERTY_MANAGER::StuffContext stuffer
            (oviPropertyManager, VI_PR_READ_MEASURE_SAMPLES, CPMU_XDriver->HWTypeOVI,
             cpmuPropertyManager->GetCurrentPins());
        oviPropertyManager->ReadProperty(VI_PR_READ_MEASURE_SAMPLES, OviIPins, value);
        
        CPMU_XDriver->ReleaseOviPins(OviPins);
        }
    } 



/////////////////////////////////////////////////////////////
//   INITIALIZE
/////////////////////////////////////////////////////////////
void CPMU_X_DRIVER::Initialize( UTL_DRIVER_MODE driver_mode )
    {
    RegisterProperty (new CPMU_X_PR_CONNECT_STATE());
    RegisterProperty (new CPMU_X_PR_SWITCH_MODE ());
    RegisterProperty (new CPMU_X_PR_GATE_STATE ());
    RegisterProperty (new CPMU_X_PR_VFORCE ());
    RegisterProperty (new CPMU_X_PR_VRANGE ());
    RegisterProperty (new CPMU_X_PR_IFORCE ());
    RegisterProperty (new CPMU_X_PR_IRANGE ());
    RegisterProperty (new CPMU_X_PR_FORCE_SETUP ());
    RegisterProperty (new CPMU_X_PR_FORCE_TYPE ());
    RegisterProperty (new CPMU_X_PR_VCLAMP_MAX());
    RegisterProperty (new CPMU_X_PR_VCLAMP_MIN());
    RegisterProperty (new CPMU_X_PR_ICLAMP_MAX());
    RegisterProperty (new CPMU_X_PR_ICLAMP_MIN());
    RegisterProperty (new CPMU_X_PR_INVALID_MEASURE_VALUE());
    RegisterProperty (new CPMU_X_PR_MEASURED_VRANGE());
    RegisterProperty (new CPMU_X_PR_MEASURED_IRANGE());
    RegisterProperty (new CPMU_X_PR_MEASURE_SAMPLES());
    RegisterProperty (new CPMU_X_PR_MEASURE_DELAY());
    RegisterProperty (new CPMU_X_PR_MEASURE_TYPE());
    RegisterProperty (new CPMU_X_PR_MEASURE_MODE());
    RegisterProperty (new CPMU_X_PR_MEASURE_CLEAR()); 
    RegisterProperty (new CPMU_X_PR_MEASURE_METHOD()); //ask Josue if this is needed - cached only
    RegisterProperty (new CPMU_X_PR_MEASURED_V_AVERAGE());
    RegisterProperty (new CPMU_X_PR_MEASURED_V_SAMPLE());
    RegisterProperty (new CPMU_X_PR_MEASURED_I_AVERAGE());
    RegisterProperty (new CPMU_X_PR_MEASURED_I_SAMPLE());
    RegisterProperty (new CPMU_X_PR_MEASURED());
    RegisterProperty (new CPMU_X_PR_MEASURED2D());
    RegisterProperty (new CPMU_X_PR_MEASURE_SETUP());

    // Get property manager we need to call other drivers:
    oviPropertyManager  = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("vi");
    digPropertyManager   = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("digital");
    sysPropertyManager  = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("system");
    cpmuPropertyManager  = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("cpmu");

    // Get the OVI HW type so we can set the driver to the property manager
    // and call it using utl_IPinMLs for a better performance.
    //    HWTypeOVI = UTL_RESOURCE_MANAGER::instance()->GetHardwareType(OVI1);        
    UTL_RESOURCE_MANAGER* mgr = UTL_RESOURCE_MANAGER::instance();
    HWTypeOVI = mgr->GetHardwareType("OVI");  

    //
    //	register the GDT panel for the hardware type
    //
    //	RegisterGDTPanel( HWTypeFX1, DIGITAL_GDT_PANEL_MAIN, "GDT_FX1_CPMU_Link", "CPMU_X1.xml", "CPMU_X1" );
    
    }





// this is called by the driver manager
// need to set OkayToUnload to false in the case of OVI boards
// the input value for OkayToUnload is true
void CPMU_X_DRIVER::SetBoardIDs( std::vector< UTL_BOARD_ENTRY >&crate_board_info, bool &OkayToUnload ) 
    {
    for ( int idx = 0; idx < crate_board_info.size(); idx++ )
        {
        if ( strcmp( (const char *)(crate_board_info[ idx ].brd_name), "OCTAL_VI" ) == 0 )
            {
            OkayToUnload = false;
            return; // can return as soon as there is a board of interest
            }
        }
    }

extern "C" UTL_DRIVER* get_cpmu_x_driver_instance()
{

    if ( CPMU_XDriver == NULL )
    {
        CPMU_XDriver = new CPMU_X_DRIVER();
    }

    return CPMU_XDriver;
}

void CPMU_X_DRIVER::InitializeEntirePropertyCache ()
{
    for (int i = 0 ; i < GetPropertiesNum() ; i++)
        if (GetProperty (i))
            GetProperty (i)->InitializeCache();
}

void CPMU_X_DRIVER::ProcessEvent( UTL_DRIVER_EVENT driver_event )
    {
    switch ( driver_event )
        {

    	case UTL_DRIVER_EVENT_POST_INITIALIZE:                                            
		    if (!LtxSoftwareUnitTest) 
            {
	        	// Report the CPMU constraints for the HSB HW types. We are doing
            	// this hear, because the system normaly gets those from the VI
            	// drivers and there are no VI drivers for the HSBs.
              
				UTLPinType::CreateHWTypeConstraintExpr (HWTypeDIGHSB, 		PINTYPE_VOLTAGE, -16, +16);            
				UTLPinType::CreateHWTypeConstraintExpr (HWTypeDIGHSB_BL3, 	PINTYPE_VOLTAGE, -16, +16);            
		    	UTLPinType::CreateHWTypeConstraintExpr (HWTypeAWGHSB,		PINTYPE_VOLTAGE, -16, +16);         
		    	UTLPinType::CreateHWTypeConstraintExpr (HWTypeAWGHSB_BL2,	PINTYPE_VOLTAGE, -16, +16);         
		    	UTLPinType::CreateHWTypeConstraintExpr (HWTypeAWGHSB_BL3,	PINTYPE_VOLTAGE, -16, +16);         
		    	UTLPinType::CreateHWTypeConstraintExpr (HWTypeSWGHSB,		PINTYPE_VOLTAGE, -16, +16);         

				UTLPinType::CreateHWTypeConstraintExpr (HWTypeDIGHSB,		PINTYPE_CURRENT, -1, +1);            
				UTLPinType::CreateHWTypeConstraintExpr (HWTypeDIGHSB_BL3,	PINTYPE_CURRENT, -1, +1);            
		    	UTLPinType::CreateHWTypeConstraintExpr (HWTypeAWGHSB,		PINTYPE_CURRENT, -1, +1);           
		    	UTLPinType::CreateHWTypeConstraintExpr (HWTypeAWGHSB_BL2,	PINTYPE_CURRENT, -1, +1);           
		    	UTLPinType::CreateHWTypeConstraintExpr (HWTypeAWGHSB_BL3,	PINTYPE_CURRENT, -1, +1);            
		    	UTLPinType::CreateHWTypeConstraintExpr (HWTypeSWGHSB,		PINTYPE_CURRENT, -1, +1);            
            }    
        	break;
        case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:  
            {
            // Load up the OVI resource arrays
            UTL_RESOURCE_MANAGER* mgr = UTL_RESOURCE_MANAGER::instance();
            int ResTypeOVI = mgr->GetResourceType("OVI");  
            int first_instance = mgr->GetFirstResource(ResTypeOVI);
            int nres = mgr->GetResourceNum(ResTypeOVI);
            int slot, chan;
            for (int idx = 0; idx < 4 ; idx++)
                {
                OVI1_index[idx] = 0;
                OVI2_index[idx] = 0;
                }
            mgr->GetSlotAndChannel(first_instance, slot, chan);
            int ovi_first = ((slot == UTL_INVALID_BOARD_SLOT) || (chan == UTL_INVALID_BOARD_CHANNEL)) ? 1 : chan;
            for (int ii = 0; ii < nres; ii++)
                {
                mgr->GetSlotAndChannel(first_instance + ii, slot, chan);
                for (int idx = 0; idx < 4 ; idx++)
                    {
                    int crate_start = idx * 32;
                    int crate_stop = crate_start + 31;
                    if ((chan == ovi_first) && (OVI1_index[idx] == 0) && (slot >= crate_start) && (slot <= crate_stop))
                        OVI1_index[idx] = first_instance + ii;
                    else if ((chan == (ovi_first + 1)) && (OVI2_index[idx] == 0) && (slot >= crate_start) && (slot <= crate_stop))
                        OVI2_index[idx] = first_instance + ii;
                    }
                }
            }
        case UTL_DRIVER_EVENT_POWER_CYCLED:
            InitializeEntirePropertyCache ();
        case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
            //            ovi->AllBoardInit();   // Should cpmu do this?  Or leave it for ovi
            break;
        case UTL_DRIVER_EVENT_PROGRAM_START:
            break;
        case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD: 
            break;
        case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
            break;  
        case UTL_DRIVER_EVENT_END_OF_TEST:
            break;
        case UTL_DRIVER_GLOBAL_STORED_STATE_OPENED:
            break;
        case UTL_DRIVER_GLOBAL_STORED_STATE_EXECUTED:
            break;
        case UTL_DRIVER_GLOBAL_STORED_STATE_CLOSED:
            break;
            
        default:
            break;
        }
    }





