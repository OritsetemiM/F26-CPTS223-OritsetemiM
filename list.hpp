#include "node.hpp"
#include <iostream>
#include <fstream>
using namespace std;

template <typename T>

class List
{
    public:

        //constructor
        List()
        {
            pHead = nullptr;
        }
        //destructor
        ~List()
        {
            Node<T>*pCur = pHead;
            while(pCur != nullptr)
            {
                Node<T>*pTemp = pCur;
                pCur = pCur->getpNext();
                delete pTemp;
            }
        }

        Node<T>* getpHead()
        {
            return this->pHead;
        }

        void setpHead(Node<T>* pHead)
        {
            this->pHead = pHead;
        }

        //copy constructor
        List(List& other)
        {
            pHead = nullptr;

            Node<T>*pCur = other.pHead;
            while(pCur != nullptr)
            {
                Node<T>*pNew = new Node<T>(pCur->getData());
                pNew->setData(pCur->getData());
                pNew->setpNext(pHead);
                pHead = pNew;
                pCur = pCur->getpNext();
            }
            
        }

        //copy assignment
        List& operator=(List& other)
        {
            if(this != &other)
            {
                pHead = nullptr;

                Node<T>*pCur = other.pHead;
                while(pCur != nullptr)
                {
                    Node<T>*pNew = new Node<T>(pCur->getData());
                    pNew->setData(pCur->getData());
                    pNew->setpNext(pHead);
                    pHead = pNew;
                    pCur = pCur->getpNext();
                }
            }
            return *this;
        }

        //move constructor
        List(List&& other)
        {
            this->pHead = other.pHead;
            other.pHead = nullptr;
        }

        //move assignemnt
        List<T>& operator=(List&& other)
        {
            if(this != &other)
            {
                this->pHead = other.pHead;
                other.pHead = nullptr;
            }
            return *this;
        }

        //insert (front or back)
        bool insertAtFront(T& data)
        {  
            Node<T>* pNew = new Node<T>(data);
            pNew->setData(data);

            if(pNew == nullptr)
            {
                cout << "inserting command failed! " << endl;
                return false;
            }
            
            pNew->setpNext(pHead);
            pHead = pNew;
            return true;

        }

        //remove command
        bool deleteNode(int number)
        {
            Node<T>*pCur = pHead;
            Node<T>*pPrev = nullptr;
            for(int i = 0; i < number && pCur != nullptr; i++)
            {
                pPrev = pCur;
                pCur = pCur->getpNext();
            }
            if(pCur == nullptr)
            {
                return false;
            }
            if(pPrev == nullptr)
            {
                pHead = pCur->getpNext();
                delete pCur;
                return true;
            }
            else
            {
                pPrev->setpNext(pCur->getpNext());
            }
            delete pCur;
            return true;
        }
        
        //print list
        void printList()
        {
            Node<T>*pCur = pHead;
            int i = 0;
            while(pCur != nullptr)
            {
                cout << i + 1 << ". " << pCur->getData() << endl;
                pCur = pCur->getpNext();
                i++;
            }
        }

        //upload list to csv
        void printListToCSV()
        {
            std::ofstream outFile("commands.csv");
            Node<T>*pCur = pHead;
            while(pCur != nullptr)
            {
                outFile << pCur->getData() << endl;
                pCur = pCur->getpNext();
            }
            outFile.close();
        }

        //extract csv to list
        void extractCSVToList()
        {
            std::ifstream infile("commands.csv");
            T data;
            while(infile >> data)
            {
                insertAtFront(data);
            }
            infile.close();
        }
        //checks if a node contains the same data
        bool contains(T& data)
        {
            Node<T>* pCur = pHead;
            while(pCur!= nullptr)
            {
                if(pCur->getData() == data)
                {
                    return true;
                }
                pCur = pCur->getpNext();
            }
            return false;
        }
        //returns how many nodes are in the list
        int nodesInList()
        {
            int num = 0;
            Node<T>* pCur = pHead;
            while(pCur != nullptr)
            {
                num++;
                pCur = pCur->getpNext();
            }
            return num;
        }

    private:
        Node<T>* pHead;

};