#include "csv_parser.h"

std::vector<std::string> ParseCsvLine(const std::string &line)
{
    std::vector<std::string> fields;
    std::string current;
    bool in_quotes = false;

    size_t end = line.size();
    if (end > 0 && line[end - 1] == '\r')
    {
        end--; // ignore Windows line ending
    }

    for (size_t i = 0; i < end; i++)
    {
        char c = line[i];
        if (in_quotes)
        {
            if (c == '"')
            {
                if (i + 1 < end && line[i + 1] == '"')
                {
                    current += '"'; // "" inside quotes is a literal quote
                    i++;
                }
                else
                {
                    in_quotes = false; // closing quote
                }
            }
            else
            {
                current += c;
            }
        }
        else
        {
            if (c == '"')
            {
                in_quotes = true; // opening quote
            }
            else if (c == ',')
            {
                fields.push_back(current);
                current.clear();
            }
            else
            {
                current += c;
            }
        }
    }
    fields.push_back(current); // the last field has no comma after it
    return fields;
}

std::vector<std::string> splitCategories(const std::string& category)
{
    std::vector<std::string> categories;
    std::stringstream ss(category);
    string line = "";

    while(getline(ss, line, '|'))
    {
        categories.push_back(line);
    }
    return categories;
}

void replaceEmptyStrings(std::vector<std::string>& line)
{
    for(int i = 0; i < line.size(); i++)
    {
        if(line[i].empty())
        {
            line[i] = "NA";
        }
    }
}
