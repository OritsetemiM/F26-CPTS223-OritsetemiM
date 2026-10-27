#ifndef CSV_PARSER_H_
#define CSV_PARSER_H_

#include <string>
#include <vector>
#include <sstream>
using namespace std;

// Splits one line of CSV text into its fields.
//
// Follows the standard CSV quoting rules:
//   - Fields are separated by commas.
//   - A field wrapped in double quotes may contain commas.
//   - Inside a quoted field, a doubled quote ("") stands for one quote (").
//   - An empty field is returned as an empty string.
//
// Assumes the line holds one complete record (no line breaks inside fields),
// which is true for amazon_products.csv. A trailing '\r' is ignored.
std::vector<std::string> ParseCsvLine(const std::string &line);
std::vector<std::string> splitCategories(const std::string& category);
void replaceEmptyStrings(std::vector<std::string>& line);



#endif  // CSV_PARSER_H_
