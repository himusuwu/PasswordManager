#include <iostream>
#include <fstream>
#include <string>
#include <vector>

#include "add.h"


int main()
{    
    std::string masterKey{};

    std::cout << "Master key: ";
    std::cin >> masterKey;
    std::cout << std::endl;

    std::vector<Input> allEntries = loadFromFile( masterKey );

    int choice;

    std::cout << "1. Add new login \n2. Delete existing login" << std::endl;

    std::cin >> choice;

    switch(choice)
    {
        case 1:
            {
                std::vector<Input> newEntry = addNewEntry();
                allEntries.insert( allEntries.end(), newEntry.begin(), newEntry.end() );
                saveToFile( allEntries, masterKey );
                break;
            }

        case 2:
            {
                for( const auto& entry : allEntries )
                {
                    std::cout << entry.login << " : " << entry.pass << std::endl;
                }
                break;
            }
    }

    return 0;
}