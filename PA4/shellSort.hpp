#include <iostream>
#include <string>
#include <vector>

using namespace std;

template<typename T, typename Comparator>

class ShellSort
{
    public:
        void shellSort(std::vector<T>& data, const std::vector<std::size_t>& gaps, Comparator comp)
        {
            for(std::size_t gap : gaps)
            {
                for(std::size_t i = gap; i < data.size(); i++)
                {
                    T temp = data[i];
                    std::size_t j = i;
                    while(j >= gap && comp(temp, data[j - gap]))
                    {
                        data[j] = data[j-gap];
                        j-=gap;
                    }
                    data[j] = temp;
                }
            }
        }
    private:
};
