#include <iostream>
#include <string>
using std::cout;
using std::cin;
using std::string;
using std::endl;

template <typename T>
class Node
{
public:
    Node(T data) : data(data)
    {
        this->pNext = nullptr;
    }

    Node<T>* getpNext()
    {
        return this->pNext;
    }

    void setpNext(Node<T>* pNext)
    {
        this->pNext = pNext;
    }

    T& getData()
    {
        return this->data;
    }

    void setData(T data)
    {
        this->data = data;
    }
private:
    T data;
    Node<T>* pNext;

};