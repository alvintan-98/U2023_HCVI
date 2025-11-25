#ifndef DATALOG_ATTRIBUTE_H
#define DATALOG_ATTRIBUTE_H

// DatalogAttribute.h

class UTLDatalogAttribute;
class UTLDatalogMethod;


    /** @file
    @brief Defines @ref DatalogAttributeAPIs "DatalogAttribute" object APIs */
    /** @defgroup DatalogAttributeAPIs DatalogAttribute
    @{
    @ingroup DatalogSystem

    For each Datalog Method and Format, the user is allowed to enable/disable
    different attributes in order to manage how data should be collected 
    or displayed.

    The user is not allowed to change the name or value of an attribute.
    The name and value can only be set during registration.

    Note: No copy or assignment of this object is allowed.
 */

namespace UTL {

/** @brief %Object used for datalog attributes */
class DatalogAttribute
{
    friend class ::UTLDatalogMethod;	// The UTLDatalogMethod needs to access the utlAttribute.

public:
    //! Constructor
    DatalogAttribute();

    //! virtual Destructor
    virtual ~DatalogAttribute();

    //! Get attribute value (true/false)
    /**
    @par Synopsis
    
    - enabled = GetValue();
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ O }
         @cell{ bool true is the attribute is enabled.}
      @endrow
    @endtable
    
    @par Description
    
    The GetValue method returns the value of the datalog attribute.
        
    @par Errors
    
    - ERR0010 - Invalid object
    
    @par Examples
    
    @code
bool LTXC_DatalogData::
GetAppendPinName() const
{
	if (Parent != NULL)
		return Parent -> AppendPinName.GetValue();
	return true;
}
    @endcode
    
    */
    bool GetValue() const;

    /** This cast to bool allows an instance of DatalogAttribute to be 
    used inside an if() statement. */
    operator bool() const;

private:
    DatalogAttribute(const DatalogAttribute &);
    DatalogAttribute &operator=(const DatalogAttribute &);

    //! Unison internal attribute object that does the real work.
    UTLDatalogAttribute *utlAttribute;
};
	/** @} */

}
#endif // DATALOG_ATTRIBUTE_H

