#include <sstream>
#include <tuple>

namespace LTXC
{
    namespace Cosmos
    {
        // Expects a revision string in the form of "C.Y.DOY" and split it into numbers.
        // For exmaple, return (1, 19, 124) for "1.19.124".
        //  C  : century - 20                     (e.g. 1 for 21st century)
        //  Y  : year without the century portion (e.g. 19 for 2019)
        //  DOY: day of the year (1 - 366)
        //
        // If the old form of "N1.N2" is passed in, set the century to 0 and split it
        // into (0, N1, N2) so the old form is always less than the new when compared.
        //   e.g. return (0, 5, 2) for "5.2"

        inline std::tuple<int, int, int> SplitPluginRevision(const std::string &rev)
        {
            // check invalid characters
            if (rev.find_first_not_of(".0123456789") != rev.npos)
                return std::make_tuple(-1, -1, -1);

            // split to numbers
            std::vector<int>  arr;
            std::stringstream strm(rev);
            int               num;
            while (strm >> num) {
                arr.push_back(num);
                if (strm.peek() == '.')
                    strm.ignore();
            }

            if (arr.size() == 3) // new format
                return std::make_tuple(arr[0], arr[1], arr[2]);

            if (arr.size() == 2) // old format
                return std::make_tuple(0, arr[0], arr[1]);

            return std::make_tuple(-1, -1, -1);
        }
    }
}
