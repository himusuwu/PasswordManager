#ifndef ADD_H
#define ADD_H

#include <string>
#include <vector>

struct Input
{
    std::string login;
    std::string pass;
};

std::string genPass();

std::string xorCipher( const std::string& data, const std::string& key );

void saveToFile( const std::vector<Input>& entries, const std::string& masterKey );
std::vector<Input> loadFromFile( const std::string& masterKey );

std::vector<Input> addNewEntry();

#endif