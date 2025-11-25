#ifndef CSC_SPEC_BLOCK_INTERFACE_H
#define CSC_SPEC_BLOCK_INTERFACE_H

#include "CSCSpecCategoryInterface.h"
#include <string>

/**
   Description:
   \n The Spec interface class defines the interfaces allowing users to access 
   the Spec APIs. It is a pure abstract interface class which gets exposed 
   and included in the end user's test program to enable access to the Spec API's.
 */

class CSCSpecInterface 
{
public:
    virtual ~CSCSpecInterface() {}

    /**
       Retrieves the Spec Category object pointer where you can access the 
       CSCSpecCategoryInterface API's.
       \par Synopsis cscExec->Spec()->Category(const * std::string &name)
       \param[in] name the category name.
       \return CSCSpecCategoryInterface *
       \par Example
       \code
       CSCSpecCategoryInterface *specCat;
       // Access the categories under a specific Spec Block
       specCat = cscExec->Spec("mySpec")->Category("myCat");

       // Or Access all categories under all Spec Blocks
       specCat = cscExec->Spec()->Category("myCat");
       \endcode
    */
    virtual CSCSpecCategoryInterface *Category(const std::string &name)=0;

    /**
       Evaluate all the category's spec variables in specified spec name 
       \par Synopsis cscExec->Spec()->eval()
       \return void
       \par Example
       \code
       ...... 
       cscExec->Spec("mySpec")->eval();
       ......
       \endcode
    */
    virtual void eval()=0;
};

#endif
