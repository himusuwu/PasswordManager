#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <random>
#include <fstream>
#include <sstream>

#include "add.h"

const std::vector<char> lcase = 
{
    'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j', 'k', 'l', 'm', 'n', 'o', 'p', 'r', 's', 't', 'u', 'w', 'x', 'q', 'v', 'y', 'z'
};

const std::vector<char> ucase = 
{
    'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M', 'N', 'O', 'P', 'R', 'S', 'T', 'U', 'W', 'X', 'Q', 'V', 'Y', 'Z'
};

const std::vector<char> special = 
{
    '!', '@', '#', '$', '%', '^', '&', '&', '*', '(', ')', '-', '_', '=', '+', '[', ']', '{', '}', ';', ':', ',', '<', '.',
    '>', '/', '?', '|'
};

std::string xorCipher( const std::string& data, const std::string& key )
{
    std::string result = data;

    for( size_t i = 0; i < data.size(); i++ )
    {
        result[ i ] = data[ i ] ^ key[ i % key.size() ];
    }

    return result;
}

void saveToFile( const std::vector<Input>& entries, const std::string& masterKey )
{
    std::ifstream infile("data.txt");

    int lineCount = 0;

    std::string tempLine;

    while( std::getline( infile, tempLine ) )
    {
        lineCount++;
    }

    infile.close();

    std::ofstream file( "data.txt", std::ios::app );

    int i = lineCount + 1;

    for(const auto& entry : entries)
    {
        std::string line = entry.login + "|" + entry.pass;

        std::string encrypted = xorCipher( line, masterKey );

        file << i << ". ";

        for( unsigned char c : encrypted )
        {
            file << std::hex << (int)c << " ";
        }

        file << std::endl;
        i++;
    }

    file.close();
}

std::vector<Input> loadFromFile( const std::string& masterKey )
{
    std::vector<Input> entries;
    std::ifstream file("data.txt");

    if(!file.is_open())
    {
        return entries;
    }

    std::string line{};

    while(getline( file, line ))
    {
        size_t dotPos = line.find(". ");

        if( dotPos != std::string::npos )
        {
            line = line.substr( dotPos + 2 );
        }

        std::string encrypted;
        std::istringstream iss(line);
        int hexVal{};

        while(iss >> std::hex >> hexVal)
        {
            encrypted += (char)hexVal;
        }

        std::string decrypted = xorCipher( encrypted, masterKey );

        size_t pos = decrypted.find( '|' );

        if( pos != std::string::npos )
        {
            Input entry;
            entry.login = decrypted.substr( 0, pos );
            entry.pass = decrypted.substr( pos + 1 );
            entries.push_back( entry );
        }
    }

    file.close();

    return entries;
}

std::string genPass()
{
    std::random_device rd;
    std::mt19937 gen( rd() );

    std::uniform_int_distribution<> passSize_dist( 15, 20 );
    std::uniform_int_distribution<> ulcase_dist( 0, lcase.size() - 1 );
    std::uniform_int_distribution<> special_dist( 0, special.size() - 1 );
    std::uniform_int_distribution<> coin_flip( 0, 1 );

    std::vector<char> CHpass;

    int passSize = passSize_dist( gen );

    for( size_t j = 0; j < 3; j++)
    {
        int randomSpecial = special_dist( gen );
        CHpass.push_back( special[ randomSpecial ] );
    }

    for( size_t i = 0; i < passSize - 3; i++ )
    {
        int randomNumCase = ulcase_dist( gen );

        int randomVec = coin_flip( gen );

        if( randomVec == 0 )
        {
            CHpass.push_back( lcase[ randomNumCase ] );
        }
        else
        {
            CHpass.push_back( ucase[ randomNumCase ] );
        }
    }

    std::shuffle( CHpass.begin(), CHpass.end(), gen );

    return std::string( CHpass.begin(), CHpass.end() );
}

std::vector<Input> addNewEntry()
{
    std::vector<Input> input;

    std::string login;

    std::cout << "Login: ";
    std::cin >> login;

    std::string pass = genPass();

    Input i = { login, pass };
    input.push_back( i );

    for(const auto& x : input)
    {
        std::cout << x.login << " " << x.pass << std::endl;
    }

    return input;
}