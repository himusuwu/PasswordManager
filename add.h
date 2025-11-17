#ifndef ADD_H
#define ADD_H

#include <string>
#include <vector>

std::string genPass();

struct Input
{
    std::string login;
    std::string pass;
};

std::vector<Input> addNewEntry();

#endif