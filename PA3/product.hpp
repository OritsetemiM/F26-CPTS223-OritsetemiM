#include "csv_parser.h"

class Product
{
    public:
    Product()
    {
        uniqId = "";
        productName = "";
        brandName = "";
        category = "";
        listPrice = "";
        sellingPrice = "";
        modelNumber = "";
        shippingWeight = "";
        productDimensions = "";
        productUrl = "";
    }

    Product(string ID, string pName, string bName, string cat, string lPrice, string sPrice, string num, string weight, string dimen, string url)
    {
        uniqId = ID;
        productName = pName;
        brandName = bName;
        category = cat;
        listPrice = lPrice;
        sellingPrice = sPrice;
        modelNumber = num;
        shippingWeight = weight;
        productDimensions = dimen;
        productUrl = url;
    }

    string getUniqId()
    {
        return this->uniqId;
    }

    string getCategories()
    {
        return this->category;
    }

    string getProductName()
    {
        return this->productName;
    }

    string getBrandName()
    {
        return this->brandName;
    }

    string getListPrice()
    {
        return this->listPrice;
    }

    string getSellingPrice()
    {
        return this->sellingPrice;
    }

    string GetModelNumber()
    {
        return this->modelNumber;
    }

    string getShippingWeight()
    {
        return this->shippingWeight;
    }

    string getProductDimensions()
    {
        return this->productDimensions;
    }
    
    string getProductUrl()
    {
        return this->productUrl;
    }

    private:
    string uniqId;
    string productName;
    string brandName;
    string category;
    string listPrice;
    string sellingPrice;
    string modelNumber;
    string shippingWeight;
    string productDimensions;
    string productUrl;
};