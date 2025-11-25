/************************************************************************************************************************************/
/*  (c) Copyright 2014, LTX-Credence Corporation.                                                                                              */
/*  This computer program includes Confidential, Proprietary Information and is a trade secret of LTX-Credence.          */
/*  You are free to use this example code in your own programs however you wish.  This code must not be disclosed  */
/*  outside your company unless with other LTX-Credence customers for legitimate business or educational purposes. */  
/*  All Rights Reserved.                                                                                                                                    */
/************************************************************************************************************************************/

#include <QtWidgets/QApplication>
#include "include/mainWindow.h"

MainWindow * mainWin = NULL;
QApplication * myApp = NULL;

#include <glib.h>
// Suppress GTK warnings
static void my_gnome_warnings  ( const gchar *, GLogLevelFlags, const gchar * /*message */, gpointer )
{
  // fprintf ( stderr, "Got domain`%s` message `%s`\n", doma?doma:"NULL", messa?messa:"NULL" );
}

int main(int argc, char *argv[])
{
    // Suppress GTK warnings
    g_log_set_handler("Gtk", G_LOG_LEVEL_WARNING, (GLogFunc)my_gnome_warnings, NULL);

    myApp = new QApplication(argc, argv);
    myApp->setOrganizationName("LTX-Credence");
    myApp->setApplicationName("Loadboard Example");
    mainWin = new MainWindow();
    mainWin->show();
    return myApp->exec();

}
