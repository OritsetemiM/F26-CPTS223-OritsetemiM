#include <iostream>
#include <string>
#include <vector>

using namespace std;

template<typename T, typename Comparator>

class QuickSort
{
    public:
        int partition(vector<T>& data, int low, int high, Comparator comp)
        {
            //making the pivot at the middle
            int mid = (low + high)/2;
            swap(data[mid], data[high]);
            T pivot = data[high];
            int i = low;
            int j = high - 1;

            while (true)
            {
                while (i < high && comp(data[i], pivot))
                {
                    i++;
                }

                while (j > low && comp(pivot, data[j]))
                {
                    j--;
                }

                if (i >= j)
                {
                    break;
                }

                swap(data[i], data[j]);
                i++;
                j--;
            }
            swap(data[i], data[high]);
            return i;
        }

        void quickSort(vector<T>& data, int low, int high, Comparator comp)
        {
            if (low >= high)
            {
                return;
            }

            int p = partition(data, low, high, comp);

            quickSort(data, low, p - 1, comp);
            quickSort(data, p + 1, high, comp);
        }
    private:
};