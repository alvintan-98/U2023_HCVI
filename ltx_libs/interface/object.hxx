#ifndef OBJECT_HXX
#define OBJECT_HXX


class OBJECT {
public:
    virtual const char *class_name() = 0;
    virtual void   print ();

    /*  NOTE: Since the functionality to be implemented in the non-virtual
        'print' functions should use proper indentation, we include 'indentation.hxx'
        here.  It's not used here, but we expect that all classes derived
        from OBJECT will want to include 'indentation.hxx' anyway.
     */
};

#endif /* OBJECT_HXX */
