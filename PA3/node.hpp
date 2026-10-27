#include "product.hpp"

template <typename Key, typename Value>

class Node
{
    public:

        Node(const Key& key, const Value& value)
        {
            this->height = 0;
            this->key = key;
            this->value = value;
            this->left = nullptr;
            this->right = nullptr;
        }


        Key getKey()
        {
            return this->key;
        }

        Value getValue()
        {
            return this->value;
        }

        int getHeight()
        {
            return this->height;
        }

        Node* getLeftPtr()
        {
            return this->left;
        }

        Node* getRightPtr()
        {
            return this->right;
        }

        Value* getValuePtr()
        {
            return &this->value;
        }


        void setKey(Key key)
        {
            this->key = key;
        }

        void setValue(Value value)
        {
            this->value = value;
        }

        void setHeight(int height)
        {
            this->height = height;
        }

        void setLeftPtr(Node* left)
        {
            this->left = left;
        }

        void setRightPtr(Node* right)
        {
            this->right = right;
        }
    private:
        Key key;
        Value value;
        int height;

        Node* left;
        Node * right;
};