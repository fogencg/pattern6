#ifndef INPUT_H
#define INPUT_H
#include <string>
int readInt(const std::string&, int, int);
double readDouble(const std::string&, double, double);
std::string readText(const std::string&);
std::string readDate(const std::string&);
bool readYesNo(const std::string&);
#endif
