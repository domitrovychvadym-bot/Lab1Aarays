// Lab1Aarays.cpp : This file contains the 'main' function. Program execution begins and ends there.
//
#include <iostream>
#include <cstdlib>
using namespace std;

void showMenu()
{
    cout << "\n===== MENU =====\n";
    cout << "1. Task 1\n";
    cout << "2. Task 2\n";
    cout << "0. Exit\n";
    cout << "Choose: ";
}

int main()
{
    int choice;

    do
    {
        showMenu();
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "Task 1 works\n";
            system("pause");
            break;

        case 2:
            cout << "Task 2 works\n";
            system("pause");
            break;

        case 0:
            cout << "Exit...\n";
            break;

        default:
            cout << "Wrong menu item\n";
            system("pause");
        }

    } while (choice != 0);

    return 0;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
