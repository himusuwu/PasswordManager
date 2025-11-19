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

    std::cout << "1. Add new login \n2. Check password for login \n3. Delete existing login" << std::endl;

    std::cin >> choice;

    switch(choice)
    {
        case 1:
            {
                std::vector<Input> newEntry = addNewEntry();

                allEntries.insert( allEntries.end(), newEntry.begin(), newEntry.end() );
                saveToFile( newEntry, masterKey );

                break;
            }

        case 2:
            {
                std::string login{};

                std::cout << "Login: ";
                std::cin >> login;

                for(const auto& entries : allEntries)
                {
                    if(entries.login == login)
                    {
                        std::cout << "Password: " << entries.pass << std::endl;
                        break;
                    }
                }

                std::cout << std::endl;

                break;
            }

        case 3:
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