#ifndef DATALOG_ATTRIBUTE_H
#define DATALOG_ATTRIBUTE_H

// DatalogAttribute.h

class UTLDatalogAttribute;
class UTLDatalogMethod;





namespace UTL {

class DatalogAttribute
{
    friend class ::UTLDatalogMethod;	// The UTLDatalogMethod needs to access the utlAttribute.

public:
    //! Constructor
    DatalogAttribute();

    //! virtual Destructor
    virtual ~DatalogAttribute();

    //! Get attribute value (true/false)

    bool GetValue() const;


    operator bool() const;

private:
    DatalogAttribute(const DatalogAttribute &);
    DatalogAttribute &operator=(const DatalogAttribute &);

    //! Unison internal attribute object that does the real work.
    UTLDatalogAttribute *utlAttribute;
};

}
#endif // DATALOG_ATTRIBUTE_H

