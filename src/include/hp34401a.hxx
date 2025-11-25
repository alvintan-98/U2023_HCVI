#ifndef HP34401A_HXX
#define HP34401A_HXX

#ifndef GPIB_HXX
#include <gpib.hxx>
#endif

/* ###############################################################################################################

   file: hp34401a.hxx  

   purpose: Include file to supply the interface into the HP34401A.


   history: 4/20/05  Initial release 

#################################################################################################################*/
 const float hp34401a_autorange                          = - 10.0;         // Autoranging identifier.
 const float hp34401a_use_previous_value                 = - 20.0;         // Use existing value indentifier.
 const float hp34401a_default_dcvolts_integ              =   10.0e-3;      // Default dc voltage integration.
 const float hp34401a_default_resist_integ               =   20.0e-3;      // Default resistance integration.
 const int16 default_hp34401a_address            =   22;           // Default meter address.
 const int16 hp34401a_output_string_max_length   =   50;           // Maximum length of returned string from meter.

// /*  The following are error messages that are returned in the "last_request_was_not_valid" variable.  */
// const int16 request_is_valid                   =    0;           // Alls well. No error.
// const int16 measurement_out_of_range           =   10;           // Last measurement exceeded the set range. 
// const int16 illegal_range_requested            =   11;           // Attempt to use illegal range. 
// const int16 gpib_timeout                       =   20;           // GPIB bus timeout. No respone from meter.


class hp34401a
  {
  public:
//        float autorange;                             // Autoranging identifier.
// float use_previous_value;                      // Use existing value indentifier.
// float default_dcvolts_integ;              // Default dc voltage integration.
// float default_resist_integ;               // Default resistance integration.

char  hp34401a_debug;  
char  error_string  [hp34401a_output_string_max_length];
int32 code;

/*  The following are error messages that are returned in the "last_request_was_not_valid" variable.  */
int16 request_is_valid;               // Alls well. No error.
int16 measurement_out_of_range;             // Last measurement exceeded the set range. 
int16 illegal_range_requested;                 // Attempt to use illegal range. 
int16 gpib_timeout;                        // GPIB bus timeout. No respone from meter.


     /* The following integer is used to signify if the last request was invalid. When an object is created this
        variable will signify if the meter was successfully acquired. Interrogation after an "initialize" or
        "calibrate" will tell if the action was successfull. Interrogation after any "setup" or "measure" method
        will insure that all input parameters were legal and that the requested action was correctly performed.
        Please see the error codes above for the legal values.  */
 
     int16                                     // Zero if last measurement was valid.
        last_request_was_not_valid;            // Variable that stores request validity.



     /* The following two methods are the constructor and the destructor. The constructor is called to acquire an
        hp34401a meter object on which to make measurements.  The destructor is called to release this meter object.
        */

        hp34401a                                // Constructor to acquire, open and initialize the meter.
           (int16 device_address               // Device address of meter.
              = default_hp34401a_address);      // Defaults to usual number.           
        ~hp34401a                               // Destructor to close meter.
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


 
     /* The following two methods deal with dc voltage measurements. The "range" value is any legal positive
        voltage value within the limits of the meter or a predefined identifier. If the range value is a voltage
        within the limits of the meter, the actual range selected will be the lowest physical range which will
        accomodate the value desired. The hp34401a's physical voltage ranges are: 120.00mv, 1.2000v, 12.000v,
        120.00v, 1200.0v.  If the range value is set to "autorange", the meter will select the best fit range for you.
        If it is set to "use_previous_range" the meter will not change the range and use the existing range already
        specified by the last "setup_dcvoltage" or "measure_voltage" method.
        The integration time value is a float number from 500ns to 10.0sec. The meter uses this value to determine the
        resolution of the measurement and also how long the measurement will take to perform.  Any value below 500ns
        will use the minimum resolution of 500ns. Any value above 10.0sec will use the maximum value of 10.0sec.  */

      /* Measure_voltage performs a voltage measurement and returns the value. */                        
                                                                
     double                                   // Measured value in volts.
        measure_dcvoltage                     // Measure dc voltage. 
           (float range                       // Range value. See above.
               = hp34401a_use_previous_value,          // Defaults to existing range.
            float integration_time            // Measurement integration time. See above.
               = hp34401a_use_previous_value);         // Defaults to using the existing value.


   /* Private members and methods for class.    */
   private:
     int16         actual_meter_address;      // The actual meters address that is being used.
     float         last_range;                // The last range that the meter was using.

     eVt_gpib*     gpib_object_ptr;           // Pointer interface into the GPIB object.

     void   
                   set_integration_time       // Sets the integration time given the user desired time.
                      (float time);           // user requested time.
   };
#endif
    


