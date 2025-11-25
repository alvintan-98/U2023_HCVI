// ****************************** Unison ***************************************
// 3pdi directory unit test. If this fails, you probably included an include file
// into an existing 3pdi (3rd Party Driver Interface) include file. If you have,
// you either need to rethink your change or you need to work with one of the senior
// Unison software designers to figure out how to make the include file that you
// added compliant to the 3pdi interface.
//
// The 3pdi strucuture is used to allow 3rd party (vendors such as Solland) to 
// create Plugin drivers for Unison. It can also be used for customers. Only portions
// of our include files are exported for this functionality. Though these include
// files are stored in our builds, we do not ship them to customers. The 3pdi package
// is shipped independently to our partners. 
// ****************************** Unison ***************************************

#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <dirent.h>
#include <unit_test/LtxSutMacros.h>
#include <string>
#include <map>


// ***************************************************************************** 

static std::string customer_dir;
static std::string tp_include;
static std::string utl_include;
static std::string top_include;

static bool gen_paths()
{
    char *cusdir = getenv("CUSTOMER_DIR");
    if (cusdir == NULL)
        return false;

    customer_dir = cusdir;
    // 3pdi compile paths (-I directive in makefiles) are represented 
    // by the following include file paths
    tp_include = customer_dir + "/../3pdi/include";
    utl_include = customer_dir + "/unison/ltx/include";
    top_include = customer_dir + "/include";
    return true;
}

//              include file            path         path & file
typedef std::map<std::string, std::pair<std::string, std::string> > inc_data;

static void gen_include_files(const std::string &fpath, const std::string &rpath, inc_data &data)
{
    DIR *dir = opendir(fpath.c_str());
    if (dir != NULL) {
        struct dirent *ent;
        while ((ent = readdir (dir)) != NULL) {
            std::string fname = ent -> d_name;
            if ((fname != ".") && (fname != "..")) {
                auto loc = fname.rfind(".h");
                if (loc != std::string::npos) { 		// include file 
                    data[rpath + fname] = std::pair<std::string, std::string>(fpath, fpath + "/" + fname);
                }
                else {		// must be a subdir
                    std::string nfpath = fpath + "/" + fname;
                    std::string nrpath = rpath + fname + "/";
                    gen_include_files(nfpath, nrpath, data);
                }
            }
        }
        closedir(dir);
    }
}

static void test_usage(inc_data &data, const inc_data &ref, inc_data &missed)
{
    for (auto it1 = data.begin(); it1 != data.end(); ++it1) {
        std::string file = it1 -> second.second;
        FILE *fp = fopen(file.c_str(), "r");
        if (fp != NULL) {
            char buff[16384];
            while(fgets(buff, sizeof(buff), fp) != NULL) {
                std::string ln = buff;
                if (ln.find("#include") == 0) {
                    auto start = ln.find("\"");
                    if (start != std::string::npos) {
                        auto end = ln.find("\"", start + 1);
                        if (end != std::string::npos) {
                            std::string inc_file = ln.substr(start + 1, end - (start + 1));
                            auto it2 = data.find(inc_file);
                            if (it2 == data.end()) {
                                auto it3 = ref.find(inc_file);
                                if (it3 == ref.end()) {
                                    if (missed.find(inc_file) == missed.end()) {
                                        std::string dot_file = it1 -> second.first + "/" + inc_file;
                                        struct stat st;
                                        if (lstat(dot_file.c_str(), &st) != 0) {
                                            missed[inc_file] = std::pair<std::string, std::string>(it1 -> second.first, file);
                                            fprintf(stdout, "ERROR: Non-3pdi include \"%s\" found in include file \"%s\"\n", inc_file.c_str(), file.c_str());
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            fclose(fp);
        }
    }
}


TEST(TestIncludeFiles)
{
   CHECK(gen_paths());
   inc_data inc_info, ref_info, missed_includes;
   // We only test the inc_info data, not the reference data.
   gen_include_files(tp_include, "", inc_info);
   // The reference data (ref_info) is there to resolve 3pdi include files. They represent the user Unison files
   gen_include_files(top_include, "", ref_info);
   gen_include_files(utl_include, "", ref_info);
   test_usage(inc_info, ref_info, missed_includes);
   CHECK(missed_includes.size() == 0);
}

bool PreSetup(void)
{
    return true;
}

bool SetupSites()
{
    return true;
}

SIMPLE_RUN_ALL_WITH_PRE_AND_POST_SETUP(PreSetup, SetupSites);

