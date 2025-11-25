/* ***************************************************************************** */
/* ***************************************************************************** */

typedef struct  {
    int     pin;
    boolean valid;
    signed int    serialNum;
    double  pathResistance;
} EVk_pathResistance_cal_t;

class evC_PathResistanceCalFile {
    public:
	evC_PathResistanceCalFile (int test_head = 1);
	~evC_PathResistanceCalFile ();

        int writePathResistanceFile (EVk_pathResistance_cal_t *cal_table, int max_elements);
        int readPathResistanceFile  (EVk_pathResistance_cal_t *cal_table, int max_elements);
		/* Open the file for save, create file or clear file, save out all header
		   information, and return TRUE if successful. */
	boolean OpenForWrite (const char *File, const char *Path);
		/* Save an array of data to the file */
	void SaveData (const EVk_pathResistance_cal_t *cal_table, int num_elements);
		/* Open the file for load, parse group templates, and return TRUE if successful. */
	boolean OpenForRead (const char *File, const char *Path);
		/* load contents of file into supplied array, return the number of elements. */
	int LoadData (EVk_pathResistance_cal_t *cal_table, int max_elements);
		/* Close off file to finish job. */
	void CloseFile ();
    private:
	evC_ASCIICalFile AF;
	int Head;
	boolean FileOpenForRead;
	boolean FileOpenForWrite;

	void GenHeader ();
};


