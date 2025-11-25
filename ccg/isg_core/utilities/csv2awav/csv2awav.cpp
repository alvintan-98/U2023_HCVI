// csv2awav.cpp : Defines the class behaviors for the application.
//

#include "stdafx.h"
#include "csv2awav.h"
#include "csv2awavDlg.h"

#include <stdio.h>
#include <string.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


int process_csv_file(const char *csv_file);

/////////////////////////////////////////////////////////////////////////////
// CCsv2awavApp

BEGIN_MESSAGE_MAP(CCsv2awavApp, CWinApp)
	//{{AFX_MSG_MAP(CCsv2awavApp)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code!
	//}}AFX_MSG
	ON_COMMAND(ID_HELP, CWinApp::OnHelp)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCsv2awavApp construction

CCsv2awavApp::CCsv2awavApp()
{
	// TODO: add construction code here,
	// Place all significant initialization in InitInstance
}

/////////////////////////////////////////////////////////////////////////////
// The one and only CCsv2awavApp object

CCsv2awavApp theApp;

/////////////////////////////////////////////////////////////////////////////
// CCsv2awavApp initialization

BOOL CCsv2awavApp::InitInstance()
{
	// Standard initialization
	// If you are not using these features and wish to reduce the size
	//  of your final executable, you should remove from the following
	//  the specific initialization routines you do not need.

#ifdef _AFXDLL
	Enable3dControls();			// Call this when using MFC in a shared DLL
#else
	Enable3dControlsStatic();	// Call this when linking to MFC statically
#endif


//    CCsv2awavDlg dlg;
//    m_pMainWnd = &dlg;

    static char BASED_CODE szFilter[] = "Comma Seperated Files (*.csv)|*.csv||";
    CFileDialog cfile(TRUE, "*.csv", NULL, NULL, szFilter);



	int nResponse;
    CString csv_file;


    while ((nResponse = cfile.DoModal()) != IDCANCEL) {
        if (nResponse == IDOK) {
            csv_file = cfile.GetPathName();

            process_csv_file((LPCTSTR) csv_file);
        }
	}

	// Since the dialog has been closed, return FALSE so that we exit the
	//  application, rather than start the application's message pump.
	return FALSE;
}


int process_csv_file(const char *csv_file)
{
    FILE *fp;
    int n, i;
    FILE *ch[10];
    double v[10];
    char buf[2048];
    char scan_str[128];
    char base_dir[2048];
    char out_file[2048];
    char base_name[2048];
    char *p;

    if ((fp = fopen(csv_file, "r")) == NULL) return 0;


    strcpy(base_dir, csv_file);
    p = strrchr(base_dir, '.');
    if (p) {
        //p++;
        *p = '\0';
    }

    p = strrchr(base_dir, '\\');
    if (p) {
        p++;
        strcpy(base_name, p);
    }
    else strcpy(base_name, base_dir);


    for (n = 0; n < 10; n++) {
        ch[n] = NULL;
    }

//    n = fscanf(fp, "%s,%s,%s,%s,%s", ch[0], ch[1], ch[2], ch[3], ch[4]);

    // get the first header line:
    
    if (fgets(buf, 2048, fp) == NULL) {
        fclose(fp);
        return 0;
    }

    char seps[] = " ,\t\n\"";


    strcpy(scan_str, "%*lf");

    p = strtok(buf, seps);
    n = 0;

    if (p) { // Have a valid file...

        do {
            if (strcmp(p, "TIME") != 0) {

                strcat(scan_str, ",%lf");
                sprintf(out_file, "%s_%s.awav", base_dir, p);
                ch[n] = fopen(out_file, "w+");
                if (ch[n]) { // Write awav header
                    fprintf(ch[n], "/*\n *\n *   AWAV File Created by csv2awav utility\n */\n\n");
                    fprintf(ch[n], "version awav 0 2 0;\n");
                    time_t ct;
                    char tb[128];
                    time(&ct);

                    strftime(tb, 128, "%m %d %Y", localtime(&ct));
                    fprintf(ch[n], "date %s;\n", tb);

                    strftime(tb, 128, "%H %M %S", localtime(&ct));
                    fprintf(ch[n], "time %s;\n", tb);

                    fprintf(ch[n], "name = \"%s_%s\";\n", base_name, p);
                    fprintf(ch[n], "type = rrect;\n");
                }
                n++;
            }

            p = strtok(NULL, seps);
        } while (p);
    }


    double ti = 0.0, tif = 0.0;
    int tic = 0;
    int first = 1;
    while (fgets(buf, 2048, fp)) {
        if ((strlen(buf) > 0) && (sscanf(buf, "%lf", &ti))) {
            if (first) {
                tif = ti;
                first = 0;
            }
            tic++;
        }
    }

    if (tic) ti = ((ti-tif)/(tic-1));

    // Add sample count and time to headers.
    for (i = 0; i < 10; i++) {
        if (ch[i]) {
            fprintf(ch[i], "size = %d;\n", tic);
            fprintf(ch[i], "sample_interval = %.6le;\n", ti);
            fprintf(ch[i], "offset = 0.000000e+000;\n");
            fprintf(ch[i], "x_units = \"s \";\n");
            fprintf(ch[i], "y_units = \"V \";\n");
            fprintf(ch[i], "pattern;\n");
            fprintf(ch[i], "  !Value\n");
        }
    }



    rewind(fp);
    fgets(buf, 2048, fp); // Skip first line again.
    int sc;


    tic = 0;
    while ((sc = fscanf(fp, scan_str, &v[0], &v[1], &v[2], &v[3], &v[4], &v[5], &v[6], &v[7], &v[8], &v[9])) != EOF) {

        if (sc) {
            for (i = 0; i < n; i++) {
                if (ch[i]) {
                    fprintf(ch[i], "%+.8e; !%d\n", v[i], tic);
                }
            }
            tic++;
        }
    
    }

    for (i = 0; i < 10; i++) {
        if (ch[i]) {
            fprintf(ch[i], "pattern_end;\n");
            fclose(ch[i]);
        }
    }

    fclose(fp);

    return 1;
}
