#define NUM_CONTROLS    (sizeof(ControlInfo)/sizeof(ControlInfo[0]))

/* List of controls with hot/indicator and property name to store value */
struct ctrlInfo {
    int serverCtrl;    /* must be on SERVER */
    int clientCtrl;    /* must be on CLIENT */

    char *propName;

} ControlInfo[] = {
/* NOTE: You can add controls by adding a hot control to the
 *       Controller panel and an indicator control to the Controllee
 *       panel in the UIR file "proptst2.uir".  They must both have the
 *       same data type.  Then, update this
 *       table with the correct constants.  Use an arbitrary string
 *       for the property name which will be used to transfer the
 *       control value.
 */
    {  SERVER_SLIDE,  CLIENT_INDICATOR, "SlideVal" },
    {  SERVER_SWITCH, CLIENT_LED,       "SwitchVal"}
};

PropertyHandleX ControlPropHandles[NUM_CONTROLS];
