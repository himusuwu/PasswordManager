#include <iostream>
#include <fstream>

#include "add.h"


int main()
{    
    std::ifstream plik("data.txt");

    int choice;

    std::cout << "1. Add new login \n2. Delete existing login" << std::endl;

    std::cin >> choice;

    switch(choice)
    {
        case 1:
            addNewEntry();
            break;

        case 2:
            break;
    }

    plik.close();

    return 0;
}