#ifndef HP3458A_HXX
#define HP3458A_HXX

#ifndef GPIB_HXX
#include <gpib.hxx>
#endif

/* ###############################################################################################################

   file: hp3458a.hxx  

   author: Ken Friesen

   purpose: Include file to supply the interface into the HP3458A: the D50/D100/D200 analog Calibrator.

   note: This class is designed for internal use only. At this time it is not intended that it be made available
         for customer access.

   history: 1/24/94  Initial release 

#################################################################################################################*/
const float autorange                          = - 10.0;         // Autoranging identifier.
const float use_previous_value                 = - 20.0;         // Use existing value indentifier.
const float default_dcvolts_integ              =   10.0e-3;      // Default dc voltage integration.
const float default_resist_integ               =   20.0e-3;      // Default resistance integration.
const int16 default_hp3458a_address            =   22;           // Default meter address.
const int16 hp3458a_output_string_max_length   =   50;           // Maximum length of returned string from meter.

/*  The following are error messages that are returned in the "last_request_was_not_valid" variable.  */
//const int16 request_is_valid                   =    0;           // Alls well. No error.
//const int16 measurement_out_of_range           =   10;           // Last measurement exceeded the set range. 
//const int16 illegal_range_requested            =   11;           // Attempt to use illegal range. 
//const int16 gpib_timeout                       =   20;           // GPIB bus timeout. No respone from meter.


class hp3458a
  {
  public:

     /*  The following are error messages that are returned in the "last_request_was_not_valid" variable.  */
     int16 request_is_valid;                     // Alls well. No error.
     int16 measurement_out_of_range;             // Last measurement exceeded the set range. 
     int16 illegal_range_requested;              // Attempt to use illegal range. 
     int16 gpib_timeout;                         // GPIB bus timeout. No respone from meter.

     /* The following integer is used to signify if the last request was invalid. When an object is created this
        variable will signify if the meter was successfully acquired. Interrogation after an "initialize" or
        "calibrate" will tell if the action was successfull. Interrogation after any "setup" or "measure" method
        will insure that all input parameters were legal and that the requested action was correctly performed.
        Please see the error codes above for the legal values.  */
 
     int16                                     // Zero if last measurement was valid.
        last_request_was_not_valid;            // Variable that stores request validity.



     /* The following two methods are the constructor and the destructor. The constructor is called to acquire an
        hp3458a meter object on which to make measurements.  The destructor is called to release this meter object.
        */

        hp3458a                                // Constructor to acquire, open and initialize the meter.
           (int16 device_address               // Device address of meter.
              = default_hp3458a_address);      // Defaults to usual number.           
        ~hp3458a                               // Destructor to close meter.
           (void);                             // No input arguments.



     /* Get id returns the ID of the meter object. */

     char*                                     // Reserved string pointer for output.
        get_id                                 // Return the ID of the meter.
           (void);                             // No input arguments.



     /* Initialize will get the meter ready for use. This method initializes the meter and loads the stored states for
        the various measurements. It is automatically called by the constructor but is also made available for direct
        access. */
                                          
     void                                      // No output parameter.
        initialize                             // Initialize meter.
           (void);                             // No input arguments.


                                                                                
     /* Calibrate will perform the internal auto calibration for the meter. This process takes about 11minutes. This
        method generates new calibration offsets that are loaded into the calibrator's continuous memory.  */

     void                                      // No output parameter.
        calibrate                              // Calibrates all meter measurements.
           (void);                             // No input arguments.
   /* Private members and methods for class.    */
   private:
     int16         actual_meter_address;      // The actual meters address that is being used.
     float         last_range;                // The last range that the meter was using.

     eVt_gpib*     gpib_object_ptr;           // Pointer interface into the GPIB object.
   };
#endif
    


