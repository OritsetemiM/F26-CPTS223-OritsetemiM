#include "uscity.hpp"
class Key
{
    public:
        int getZipcode();
        Uscity getValue();
        void setZipcode(int zipcode);
        bool parseLine(std::ifstream& file);
    private:
        int zipcode;
        Uscity value;
};
