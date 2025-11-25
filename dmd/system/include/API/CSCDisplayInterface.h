#ifndef _CSC_DISPLAY_INCLUDE_
#define _CSC_DISPLAY_INCLUDE_

class CSCDisplayInterface {
public:
    virtual ~CSCDisplayInterface() {}

    /** 
    Sets the display width of the exec window output device. 
    \par Synopsis cscExec->Display()->setWidth(unsigned int width)          
    \param[in] width: The display width of exec window output device 
    \return void -   The return is void. 
    \par Example 
    \n cscExec->Display()->setWidth(80);
    */
    virtual void setWidth(unsigned int width) = 0;
    /** 
    Returns the display width of the exec window output device. 
    \par Synopsis unsigned int cscExec->Display()->getWidth() 
    \return unsigned long - The width of the exec window output device. 
    \par Example 
    \n unsigned int width = cscExec->Display()->getWidth(); 
    */
    virtual unsigned int getWidth() const = 0;
};

#endif
