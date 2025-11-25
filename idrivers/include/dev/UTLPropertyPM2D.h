#pragma once
/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

/** @file 
    @brief Property base classes for M2D-type values and pin-based properties. 
    @ingroup Drivers */

#include "dev/UTLProperty.h"


/// Base property class for M2D values and pin-based properties without cache.
template <typename Tvalue, typename Tvalid>
class UTL_PROPERTY_PM2D: public UTL_PROPERTY_PIN_BASE<Tvalue, Tvalid>
// Tvalue M1D/M2D
// Tvalid M/M1D   (hardware type validation)
{
  public:
    /// Constructor - saves the arguments.
    UTL_PROPERTY_PM2D (int property_id, UTL_PROPERTY_VALUE_TYPE value_type, UTL_PROPERTY_DESCRIPTION description) :
    UTL_PROPERTY_PIN_BASE<Tvalue, Tvalid> (property_id, value_type, description) 
    {
    }
};



/// Base property class for numeric M2D values and pin-based properties without cache.
template <typename Tvalue, typename Tvalid, typename Tfund>
class UTL_PROPERTY_NUM_PM2D : public UTL_PROPERTY_PM2D<Tvalue,Tvalid>
// Tvalue   M2D
// Tvalid   M1D (hardware type validation and constraints)
// Tfund    f   (constant constraints and single value)
{
  protected:
// @cond INTERNAL
    static const UTL::SV_TYPE ITER_SVTYPE = Tvalue::TYPE;
// @endcond
  public:
    /// Constructor - saves the arguments.
    UTL_PROPERTY_NUM_PM2D (int property_id, UTL_PROPERTY_VALUE_TYPE value_type, UTL_PROPERTY_DESCRIPTION description) :
    UTL_PROPERTY_PM2D<Tvalue,Tvalid> (property_id, value_type, description) 
    {
    }

    /// Validates the value using a GetConstraints method for the given pins. Returns true on success.
    /** For performance reasons it's recommended that M2D values are validated 
        in the Write method instead and this method is derived and set to return
        true. */
    virtual bool Validate(const utl_IPinML& pins, const Tvalue& value) const
    {
      // if has constant constraints
      if (this->HasConstantConstraints())
      {
        // get constraints as fundamental variables
        Tfund mini, maxi;
        GetConstraints(mini, maxi);

        // check for single value
        if (value.GetDataConfig() == UTL::SV_SCALAR_S)
        {
          // get single value
          Tfund single_value = value.GetScalarValue();

          // check value against constraints and return false if not valid
          if (single_value < mini || single_value > maxi)
          {
            this->SetUnitsIfUndefined((Tvalue&)value, this->GetUnits());
            Tvalue minisv; minisv = mini;
            Tvalue maxisv; maxisv = maxi;
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Out of range", UTL::UTL_VOID, UTL::NO_SITES, "Property", this->GetName(), "Value", value, "Min", minisv, "Max", maxisv, __FILE__, __LINE__);
            return false;
          }
        }

        // if not single value
        else
        {
          // check value against constraints and return false if not valid
          utl_IPinMLIter pin_iter;
          utl_IRDataM2DIter<ITER_SVTYPE> value_iter((Tvalue&)value, pin_iter);
          for (pin_iter = pins.Begin() ; !pin_iter.End() ; pin_iter++)
            if (*value_iter < mini || *value_iter > maxi)
            {
              this->SetUnitsIfUndefined((Tvalue&)value, this->GetUnits());
              Tvalue minisv; minisv = mini;
              Tvalue maxisv; maxisv = maxi;
              UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Out of range", (*pin_iter), "Property", this->GetName(), "Value", value, "Min", minisv, "Max", maxisv, __FILE__, __LINE__);
              return false;
            }
        }
      }

      else
      {
        // get constraints
        Tvalid mini(pins.GetNumPins()), maxi(pins.GetNumPins());
        GetConstraints(pins, mini, maxi);

        // check value against constraints and return false if not valid
        for (utl_IPinMLIter i = pins.Begin() ; !i.End() ; i++)
        {
          UTL::SITE site = (*i).GetSite();
          int index = (*i).GetPinIndex();
          if (value[site][index] < mini[site][index] || value[site][index] > maxi[site][index])
          {
            this->SetUnitsIfUndefined((Tvalue&)value, this->GetUnits());
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Out of range", *i, "Property", this->GetName(), "Value", value, "Min", mini, "Max", maxi, __FILE__, __LINE__);
            return false;
          }
        }
      }

      // if good value
      return true;
    }

    /// Validates the value using the GetConstraints method for the hardware type. 
    /** Returns true on success.
        This method is used for extended validation against instruments that are not
        installed. */
    virtual bool Validate(int hardware_type_id, const Tvalid& value) const
    {
      // get constraints
      Tfund mini, maxi;
      GetConstraints(hardware_type_id, mini, maxi);

      // check value against constraints for each site
      for (UTL::SiteIter site = UTL::ActiveSites.Begin() ; !site.End() ; ++site)
        if (value[*site] < mini || value[*site] > maxi)
        {
          //Tvalue valuesv; valuesv = value;
          //this->SetUnitsIfUndefined(value, this->GetUnits());
          Tvalue minisv(1, 1, mini);
          Tvalue maxisv(1, 1, maxi);
          UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Out of range", UTL::UTL_VOID, *site, "Property", this->GetName(), "Value", value[*site], "Min", minisv, "Max", maxisv, __FILE__, __LINE__);
          return false;
        }

      // if good value
      return true;
    }

    /// Returns min and max constraint values for the given pins. 
    /** Needs to be implemented in case the constraints are not constant, i.e.
        they are dependent on the mode the instrument is in. */
  	virtual void GetConstraints(const utl_IPinML& pins, Tvalid& min, Tvalid& max) const
    { 
      this->NeedImplementation("GetConstraints"); 
    }

    /// Returns min and max constraint values in case the constraints are constant. 
    /** Needs to be implemented in derived properties with constant constraints. */
    virtual void GetConstraints(Tfund& min, Tfund& max) const
    { 
      this->NeedImplementation("GetConstraints"); 
    }

    /// Returns min and max constraint values for the given hardware type. 
    /** Needs to be implemented in case the constraints are not constant, i.e.
        they are dependent on the mode the instrument is in. 
        This specific method is used for extended validation against instruments
        that are not installed. The widest possible constraints should be returned
        since the instrument mode cannot be known. */
    virtual void GetConstraints(int hardware_type_id, Tfund& min, Tfund& max) const
    { 
      this->NeedImplementation("GetConstraints"); 
    }
};



/// Base property class for BoolM2D values and pin-based properties without cache.
class UTL_PROPERTY_BOOL_PM2D : public UTL_PROPERTY_PM2D<UTL::BoolM2D, UTL::BoolM1D>
{
  public:
    /// Constructor - saves the arguments.
  	UTL_PROPERTY_BOOL_PM2D (int property_id, UTL_PROPERTY_DESCRIPTION description) :
    UTL_PROPERTY_PM2D<UTL::BoolM2D, UTL::BoolM1D> (property_id, UTL_PROPERTY_VALUE_BOOL_PM2D, description) 
    {
    }
};

/// Base property class for StringM2D values and pin-based properties without cache.
class UTL_PROPERTY_STRING_PM2D : public UTL_PROPERTY_PM2D<UTL::StringM2D, UTL::StringM1D>
{
  public:
    /// Constructor - saves the arguments.
  	UTL_PROPERTY_STRING_PM2D (int property_id, UTL_PROPERTY_DESCRIPTION description) :
    UTL_PROPERTY_PM2D<UTL::StringM2D, UTL::StringM1D> (property_id, UTL_PROPERTY_VALUE_STRING_PM2D, description) 
    {
    }
};



/// Base property class for IntM2D values and pin-based properties without cache.
class UTL_PROPERTY_INT_PM2D : public UTL_PROPERTY_NUM_PM2D<UTL::IntM2D, UTL::IntM1D, int>
{
  public:
    /// Constructor - saves the arguments.
  	UTL_PROPERTY_INT_PM2D (int property_id, UTL_PROPERTY_DESCRIPTION description) :
    UTL_PROPERTY_NUM_PM2D<UTL::IntM2D, UTL::IntM1D, int> (property_id, UTL_PROPERTY_VALUE_INT_PM2D, description) 
    {
    }
};

/// Base property class for UnsignedM2D values and pin-based properties without cache.
class UTL_PROPERTY_UNSIGNED_PM2D : public UTL_PROPERTY_NUM_PM2D<UTL::UnsignedM2D, UTL::UnsignedM1D, unsigned int>
{
  public:
    /// Constructor - saves the arguments.
  	UTL_PROPERTY_UNSIGNED_PM2D (int property_id, UTL_PROPERTY_DESCRIPTION description) :
    UTL_PROPERTY_NUM_PM2D<UTL::UnsignedM2D, UTL::UnsignedM1D, unsigned int> (property_id, UTL_PROPERTY_VALUE_UNSIGNED_PM2D, description) 
    {
    }
};

/// Base property class for UnsignedM2D values and pin-based properties without cache.
class UTL_PROPERTY_FLOAT_PM2D : public UTL_PROPERTY_NUM_PM2D<UTL::FloatM2D, UTL::FloatM1D, double>
{
  public:
    /// Constructor - saves the arguments.
  	UTL_PROPERTY_FLOAT_PM2D (int property_id, UTL_PROPERTY_DESCRIPTION description) :
    UTL_PROPERTY_NUM_PM2D<UTL::FloatM2D, UTL::FloatM1D, double> (property_id, UTL_PROPERTY_VALUE_FLOAT_PM2D, description) 
    {
    }
};

/// Base property class for UnsignedM2D values and pin-based properties without cache.
template <typename Tenum>
class UTL_PROPERTY_ENUM_PM2D : public UTL_PROPERTY_NUM_PM2D<UTL::EnumM2D<Tenum>, UTL::EnumM1D<Tenum>, Tenum>
{
  public:
    /// Constructor - saves the arguments.
  	UTL_PROPERTY_ENUM_PM2D (int property_id, UTL_PROPERTY_DESCRIPTION description) :
    UTL_PROPERTY_NUM_PM2D<UTL::EnumM2D<Tenum>, UTL::EnumM1D<Tenum>, Tenum> (property_id, UTL_PROPERTY_VALUE_ENUM_PM2D, description)
    {
    }
};
