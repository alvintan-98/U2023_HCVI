#ifndef UTL_DATALOG_ATTRIBUTE_H
#define UTL_DATALOG_ATTRIBUTE_H


/**
 * Unison Internal class for DatalogAttribute
 *
 */
class UTLDatalogAttribute
{
public:
    //! Constructor
    UTLDatalogAttribute();

    //! Set attribute value
    void SetValue(bool _value);
         
    //! Get attribute value
    bool GetValue() const;

    //! Increment refcount when register 
    void IncRefCount();
        
    //! Decrement refcount when unregister 
    void DecRefCount();

private:
    //! Destructor 
    ~UTLDatalogAttribute();

    UTLDatalogAttribute(const UTLDatalogAttribute &);	//< Not implemented.
    UTLDatalogAttribute &operator=(const UTLDatalogAttribute &);	//< Not implemented.

    //! attribute value
    bool value;

    //! Keep count how many attributes attached to this internal object
    int refCount;
};

#endif // UTL_DATALOG_ATTRIBUTE_H

