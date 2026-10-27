#include "node.hpp"

template<typename Key, typename Value>

class avl_map
{
    public:
        //constructor
        avl_map()
        {
            root = nullptr;
        }
        //big five

        //destructor
        ~avl_map()
        {
            destroyMap(root);
        }

        //copy constructor
        avl_map(const avl_map& other)
        {
            root = copyTree(other.root);
        }

        //copy assignment
        avl_map& operator=(const avl_map& other)
        {
            if(this != &other)
            {
                destroyMap(root);
                root = copyTree(other.root);
            }
            return *this;
        }

        //move constructor
        avl_map(avl_map&& other)
        {
            root = other.root;
            other.root = nullptr;
        }

        //move assignment
        avl_map& operator=(avl_map&& other)
        {
            if(this != &other)
            {
                destroyMap(root);
                root = other.root;
                other.root = nullptr;
            }
            return *this;
        }

        // Inserts a key-value pair
        void insert(const Key& key, const Value& value)
        {
            root = insert(root,key, value);
        }
        // Removes a key-value pair
        void erase(const Key& key)
        {
            root = erase(root, key);
        }
        // Returns a pointer to the value, or nullptr if absent
        Value* find(const Key& key)
        {
            return find(root, key);
        }     
        
    private:
        Node<Key, Value>*  root;
        void destroyMap(Node<Key,Value>* node)
        {
            if(node == nullptr)
            {
                return;
            }
            destroyMap(node->getLeftPtr());
            destroyMap(node->getRightPtr());

            delete node;
        }
        Node<Key, Value>* copyTree(Node<Key,Value>* node)
        {
            if(node == nullptr)
            {
                return nullptr;
            }

            Node<Key, Value>* newNode = new Node<Key, Value>(node->getKey(), node->getValue());
            newNode->setLeftPtr(copyTree(node->getLeftPtr()));
            newNode->setRightPtr(copyTree(node->getRightPtr()));
            newNode->setHeight(node->getHeight());

            return newNode;
        }
        int getHeight(Node<Key,Value>* node)
        {
            if(node == nullptr)
            {
                return -1;
            }
            return node->getHeight();
        }
        int getBalance(Node<Key,Value>* node)
        {
            if(node == nullptr)
            {
                return 0;
            }
            return getHeight(node->getLeftPtr()) - getHeight(node->getRightPtr());
        }
        Node<Key, Value>* rotateRight(Node<Key,Value>* node)
        {
            Node<Key, Value>* A = node->getLeftPtr();
            Node<Key, Value> * B = A->getRightPtr();

            A->setRightPtr(node);
            node->setLeftPtr(B);

            int leftHeight = getHeight(node->getLeftPtr());
            int rightHeight = getHeight(node->getRightPtr());

            if(leftHeight > rightHeight)
            {
                node->setHeight(leftHeight + 1);
            }
            else
            {
                node->setHeight(rightHeight + 1);
            }

            leftHeight = getHeight(A->getLeftPtr());
            rightHeight = getHeight(A->getRightPtr());

            if(leftHeight > rightHeight)
            {
                A->setHeight(leftHeight + 1);
            }
            else
            {
                A->setHeight(rightHeight + 1);
            }

            return A;
        }
        Node<Key, Value>* rotateLeft(Node<Key, Value>* node)
        {
            Node<Key, Value>* A = node->getRightPtr();
            Node<Key, Value> * B = A->getLeftPtr();

            A->setLeftPtr(node);
            node->setRightPtr(B);

            int leftHeight = getHeight(node->getLeftPtr());
            int rightHeight = getHeight(node->getRightPtr());

            if(leftHeight > rightHeight)
            {
                node->setHeight(leftHeight + 1);
            }
            else
            {
                node->setHeight(rightHeight + 1);
            }

            leftHeight = getHeight(A->getLeftPtr());
            rightHeight = getHeight(A->getRightPtr());

            if(leftHeight > rightHeight)
            {
                A->setHeight(leftHeight + 1);
            }
            else
            {
                A->setHeight(rightHeight + 1);
            }

            return A;
        }

        Node<Key, Value>* insert(Node<Key,Value>* node, const Key& key, const Value& value)
        {
            if(node == nullptr)
            {
                return new Node<Key, Value>(key, value);
            }
            else if(key < node->getKey())
            {
                node->setLeftPtr(insert(node->getLeftPtr(), key, value));
            }
            else if(key > node->getKey())
            {
                node->setRightPtr(insert(node->getRightPtr(), key, value));
            }

            int leftHeight = getHeight(node->getLeftPtr());
            int rightHeight = getHeight(node->getRightPtr());

            if(leftHeight > rightHeight)
            {
                node->setHeight(leftHeight + 1);
            }
            else
            {
                node->setHeight(rightHeight + 1);
            }

            int balance = getBalance(node);

            if(balance > 1)
            {
                if(getBalance(node->getLeftPtr()) >= 0) //LL
                {
                    node = rotateRight(node);
                }
                else{ //LR
                    node->setLeftPtr(rotateLeft(node->getLeftPtr()));
                    node = rotateRight(node);
                }
            }
            else if(balance < -1)
            {
                if(getBalance(node->getRightPtr()) <= 0) //RR
                {
                    node = rotateLeft(node);
                }
                else{ //RL
                    node->setRightPtr(rotateRight(node->getRightPtr()));
                    node = rotateLeft(node);
                }
            }
            return node;
        }

        Value* find(Node<Key, Value>* node, const Key& key)
        {
            if(node == nullptr)
            {
                return nullptr;
            }

            if(key < node->getKey())
            {
                return find(node->getLeftPtr(), key);
            }
            if(key > node->getKey())
            {
                return find(node->getRightPtr(), key);
            }
            return node->getValuePtr();
        }

        Node<Key, Value>* erase(Node<Key, Value>* node, const Key& key)
        {
            if(node == nullptr)
            {
                return nullptr;
            }

            else if(key < node->getKey())
            {
                node->setLeftPtr(erase(node->getLeftPtr(), key));
            }
            else if(key > node->getKey())
            {
                node->setRightPtr(erase(node->getRightPtr(), key));
            }
            else
            {
                //if node has no children
                if(node->getLeftPtr() == nullptr && node->getRightPtr() == nullptr)
                {
                    delete node;
                    return nullptr;
                }

                //if node has 1 child
                if(node->getLeftPtr() != nullptr && node->getRightPtr() == nullptr)
                {
                    Node<Key,Value>* temp = node->getLeftPtr();
                    delete node;
                    return temp;
                }
                else if(node->getRightPtr() != nullptr && node->getLeftPtr() == nullptr)
                {
                    Node<Key,Value>* temp = node->getRightPtr();
                    delete node;
                    return temp;
                }
                else
                {
                    Node<Key, Value>* rightChild = node->getRightPtr();
                    while(rightChild->getLeftPtr() != nullptr)
                    {
                        rightChild = rightChild->getLeftPtr();
                    }
                    node->setValue(rightChild->getValue());
                    node->setKey(rightChild->getKey());

                    node->setRightPtr(erase(node->getRightPtr(),rightChild->getKey()));
                }

            }
            int leftHeight = getHeight(node->getLeftPtr());
            int rightHeight = getHeight(node->getRightPtr());

            if(leftHeight > rightHeight)
            {
                node->setHeight(leftHeight + 1);
            }
            else
            {
                node->setHeight(rightHeight + 1);
            }

            int balance = getBalance(node);

            if(balance > 1)
            {
                if(getBalance(node->getLeftPtr()) >= 0) //LL
                {
                    node = rotateRight(node);
                }
                else{ //LR
                    node->setLeftPtr(rotateLeft(node->getLeftPtr()));
                    node = rotateRight(node);
                }
            }
            else if(balance < -1)
            {
                if(getBalance(node->getRightPtr()) <= 0) //RR
                {
                    node = rotateLeft(node);
                }
                else{ //RL
                    node->setRightPtr(rotateRight(node->getRightPtr()));
                    node = rotateLeft(node);
                }
            }
            return node;
        }
};