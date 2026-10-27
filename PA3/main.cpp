#include <iostream>
#include <string>
#include <fstream>


#include "avlmap.hpp"

constexpr char kDataFile[] = "amazon_products.csv";

void PrintHelp()
{
    cout << "Supported list of commands: " << endl;
    cout << " 1. find <inventoryid> - Finds if the product exists. If it exists, prints its details. If not, prints 'Product not found'." << endl;
    cout << " 2. listInventory <category_string> - Lists the id and name of all products in the specified category. If the category doesn't exist, prints 'Invalid Category'.\n"
         << endl;
    cout << " Use :quit to quit the REPL" << endl;
}

// Removes spaces and tabs from both ends of s.
string Trim(const string &s)
{
    size_t start = s.find_first_not_of(" \t\r");
    if (start == string::npos)
    {
        return "";
    }
    size_t end = s.find_last_not_of(" \t\r");
    return s.substr(start, end - start + 1);
}

// Splits a line into the command word and the rest of the line (the argument).
// Example: "listInventory Toys & Games" gives command "listInventory"
// and argument "Toys & Games". Categories contain spaces, so the argument
// is everything after the first space, not just the next word.
void SplitCommand(const string &line, string &command, string &argument)
{
    string trimmed = Trim(line);
    size_t space = trimmed.find(' ');
    if (space == string::npos)
    {
        command = trimmed;
        argument = "";
    }
    else
    {
        command = trimmed.substr(0, space);
        argument = Trim(trimmed.substr(space + 1));
    }
}

bool IsValidCommand(const string &command, const string &argument)
{
    return (command == ":help" && argument.empty()) ||
           (command == "find" && !argument.empty()) ||
           (command == "listInventory" && !argument.empty());
}

void EvalCommand(const string &command, const string &argument, avl_map<string, Product>& map, avl_map<string, std::vector<string>>& categoryMap)
{
    if (command == ":help")
    {
        PrintHelp();
    }
    else if (command == "find")
    {
        Product* product = map.find(argument);
        if(product != nullptr)
        {
            cout << "Uniq Id: " << product->getUniqId() << endl;
            cout << "Product Name: " << product->getProductName()<< endl;
            cout << "Brand Name: " << product->getBrandName() << endl;
            cout << "Category: " << product->getCategories() <<endl;
            cout << "List Price: " << product->getListPrice() << endl;
            cout << "Selling Price: " << product->getSellingPrice() << endl;
            cout << "Model Number: " << product->GetModelNumber() << endl;
            cout << "Shipping Weight: " << product->getShippingWeight() << endl;
            cout << "Product Dimensions: " << product->getProductDimensions() << endl;
            cout << "Product Url: " << product->getProductUrl() << endl;
        }
        else
        {
            cout << "Product Not Found" << endl;
        }
        
    }
    else if (command == "listInventory")
    {
        // Look up your container to find all products in the category given as the argument
        std:: vector<string>* ids = categoryMap.find(argument);
        if(ids == nullptr)
        {
            cout << "Invalid Category" << endl;
        }
        else{
            for(int i = 0; i < ids->size(); i++)
            {
                Product* product2 = map.find((*ids)[i]);
                if(product2 != nullptr)
                {
                    cout << product2->getUniqId() << " " << product2->getProductName() << endl;
                }
            }
        }
        
    }
}


void addProductToCategory(avl_map<string, std::vector<string>>& categoryMap, const string& category, const string& productId)
{
    vector<string>* id = categoryMap.find(category);
    if(id != nullptr)
    {
        id->push_back(productId);
    }
    else
    {
        vector<string> newIds;
        newIds.push_back(productId);
        categoryMap.insert(category,newIds);
    }
}


void Bootstrap(avl_map<string, Product>& map, avl_map<string, std::vector<string>>& categoryMap)
{
    cout << "\n Welcome to Amazon Query Engine" << endl;
    cout << " enter :quit to exit. or :help to list supported commands." << endl;
    // TODO: Do all your bootstrap operations here, for example:
    string line = "";
    std::vector<std::string> fields;
    //   - open kDataFile and read it line by line, skipping the header row
    std::ifstream file(kDataFile);
    getline(file, line);
    while(getline(file,line))
    {
        //   - split each line into its fields with ParseCsvLine
        fields = ParseCsvLine(line);
        replaceEmptyStrings(fields);
        //   - build a Product from the fields and insert it into your container(s)
        Product product(fields[0],fields[1],fields[2],fields[3],fields[4],fields[5],fields[6],fields[7],fields[8],fields[9]);
        std::vector<string> categories = splitCategories(product.getCategories());

        for(int i = 0; i < categories.size(); i++)
        {
            addProductToCategory(categoryMap, categories[i], fields[0]);
        }
        //insert
        map.insert(fields[0],product);
    }

    // Don't dump all code into this single function
    // use proper programming practices.   
}

int main()
{
    string line;
    avl_map<string, Product> map;
    avl_map<string, std::vector<string>> categoryMap; //string = category, vector = ids
    std::vector<std::string> categories;
    Bootstrap(map, categoryMap);
    cout << "\n> ";
    while (getline(cin, line) && Trim(line) != ":quit")
    {
        string command, argument;
        SplitCommand(line, command, argument);
        if (IsValidCommand(command, argument))
        {
            EvalCommand(command, argument, map, categoryMap);
        }
        else
        {
            cout << "Command not supported. Enter :help for list of supported commands" << endl;
        }
        cout << "> ";
    }
    return 0;
}
