FPL Changes from V1.2.2 to V1.2.3
=================================

(1) Added PRIMARY_ALTERNATE_CONNECTION flag to make the initial primary connection

(2) Now using redundant BAR's when requesting alternate connections

(3) Fixed Multicast error flows 



FPL Changes from V1.2.1 to V1.2.2
=================================

(1) Significant stack usage reduction.
    Better parameter usage and structure allocation for recursive and other 
    general routines

(2) Hot plug of parallel fabrics now supported.
    Overall parallel fabric support has been greatly improved.
    
(3) Alternate connection now removed when primary connection removed.
    Previous version required that caller remove alternate connection
    prior to primary connection removal. If an alternate connection
    exists, it will be removed automatically now when the primary is removed.

(4) Multicast now supports specifying a path for each destination.
    In order to support separate links for multiple multicast groups,
    the caller can dictate the path used for each destination node in the
    mulicast group.

(5) Much more efficient handling of hot add and removal of fabric components.
    Reduced the amount of recursion used and now more efficient in detecting,
    initializing and incorporating hot inserted components. Removal of components
    is also much more efficient.

(6) Error flows more efficient.
    Error handling in the FPL has been revamped to use a standard flow of
    reporting and returning. A few error cases were status was not properly 
    returned was found and fixed.

(7) Differential pair state is now used to determine link state. 
    This allows the links to be detected and reinitialized when held in call-state.

(8) Write Message Events can now use CoS other than provisioning on 255 connection
    creation. 
    


