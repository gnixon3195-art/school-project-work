#include <iostream>
#include <iomanip>
#include <string>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <limits>

using namespace std;

// Function prototypes
void displayStats(string names[], double prices[], int count);
double applyDiscount(int index, double prices[], int count);
void saveInventory(string names[], double prices[], int count);
void loadInventory(string names[], double prices[], int& count);

int main()
{
    const int MAX_ITEMS = 10;

    string itemNames[MAX_ITEMS];
    double prices[MAX_ITEMS];
    int itemCount = 0;
    int choice;

    srand(time(0)); // Initialize random seed

    do
    {
        cout << "\nInventory Tracker Menu:" << endl;
        cout << "1. Add an inventory item" << endl;
        cout << "2. Display inventory statistics" << endl;
        cout << "3. Apply random discount" << endl;
        cout << "4. Save inventory to file" << endl;
        cout << "5. Load inventory from file" << endl;
        cout << "6. Exit" << endl;
        cout << "Enter your choice: ";

        while (!(cin >> choice))
        {
            cout << "Error: Please enter a valid number." << endl;

            cin.clear();
            cin.ignore(10000, '\n');

            cout << "Enter your choice: ";
        }

        cin.ignore(10000, '\n');

        if (choice < 1 || choice > 6)
        {
            cout << "Error: Choice must be 1, 2, 3, 4, 5, or 6." << endl;
            continue;
        }

        switch (choice)
        {
        case 1:
        {
            if (itemCount >= MAX_ITEMS)
            {
                cout << "Error: Inventory is full." << endl;
                break;
            }

            string name;
            double price;

            cout << "Enter item name: ";
            getline(cin, name);

            if (name.empty())
            {
                cout << "Error: Name cannot be empty." << endl;
                break;
            }

            cout << "Enter price (0-1000): ";

            while (!(cin >> price))
            {
                cout << "Error: Please enter a valid number." << endl;

                cin.clear();
                cin.ignore(10000, '\n');

                cout << "Enter price (0-1000): ";
            }

            cin.ignore(10000, '\n');

            if (price < 0 || price > 1000)
            {
                cout << "Error: Price must be between 0 and 1000." << endl;
                break;
            }

            itemNames[itemCount] = name;
            prices[itemCount] = price;
            itemCount++;

            cout << "Item added (" << itemCount << "/10)." << endl;
            break;
        }

        case 2:
            displayStats(itemNames, prices, itemCount);
            break;

        case 3:
        {
            if (itemCount == 0)
            {
                cout << "Error: No items available." << endl;
                break;
            }

            int index;

            cout << "Enter item index (0-" << itemCount - 1 << "): ";

            while (!(cin >> index))
            {
                cout << "Error: Please enter a valid number." << endl;

                cin.clear();
                cin.ignore(10000, '\n');

                cout << "Enter item index (0-" << itemCount - 1 << "): ";
            }

            cin.ignore(10000, '\n');

            double discount = applyDiscount(index, prices, itemCount);

            if (discount > 0 || (index >= 0 && index < itemCount))
            {
                cout << fixed << setprecision(2);
                cout << "Discount of $" << discount
                    << " applied to " << itemNames[index] << "." << endl;
                cout << "New price: $" << prices[index] << endl;
            }
            else
            {
                cout << "Error: Invalid item index." << endl;
            }

            break;
        }

        case 4:
            saveInventory(itemNames, prices, itemCount);
            break;

        case 5:
            loadInventory(itemNames, prices, itemCount);
            break;

        case 6:
            cout << "Program ended." << endl;
            break;
        }

    } while (choice != 6);

    return 0;
}

// Display inventory statistics
void displayStats(string names[], double prices[], int count)
{
    if (count == 0)
    {
        cout << "\nInventory Statistics:" << endl;
        cout << "No items recorded." << endl;
        return;
    }

    double total = 0;
    double mostExpensive = prices[0];

    for (int i = 0; i < count; i++)
    {
        total += prices[i];

        if (prices[i] > mostExpensive)
        {
            mostExpensive = prices[i];
        }
    }

    cout << "\nInventory Statistics:" << endl;
    cout << left << setw(15) << "Name"
        << setw(10) << "Price" << endl;

    cout << fixed << setprecision(2);

    for (int i = 0; i < count; i++)
    {
        cout << left << setw(15) << names[i]
            << setw(10) << prices[i] << endl;
    }

    cout << "\nTotal: $" << total << endl;
    cout << "Most Expensive: $" << mostExpensive << endl;
}

// Apply random discount between 0% and 20%
double applyDiscount(int index, double prices[], int count)
{
    if (index < 0 || index >= count)
    {
        return 0.0;
    }

    double percent = (rand() % 21) / 100.0; // 0.00 to 0.20
    double discount = prices[index] * percent;

    prices[index] -= discount;

    if (prices[index] < 0)
    {
        prices[index] = 0;
    }

    return discount;
}

// Save inventory to file
void saveInventory(string names[], double prices[], int count)
{
    ofstream outFile("inventory.txt");

    if (!outFile)
    {
        cout << "Error: Could not open file." << endl;
        return;
    }

    outFile << count << endl;

    for (int i = 0; i < count; i++)
    {
        outFile << names[i] << endl;
        outFile << prices[i] << endl;
    }

    outFile.close();

    cout << "Inventory saved to inventory.txt." << endl;
}

// Load inventory from file
void loadInventory(string names[], double prices[], int& count)
{
    ifstream inFile("inventory.txt");

    if (!inFile)
    {
        cout << "Error: Could not open inventory.txt." << endl;
        return;
    }

    count = 0;

    int loadedCount;
    inFile >> loadedCount;
    inFile.ignore(10000, '\n');

    for (int i = 0; i < loadedCount && i < 10; i++)
    {
        getline(inFile, names[i]);
        inFile >> prices[i];
        inFile.ignore(10000, '\n');

        if (prices[i] >= 0 && prices[i] <= 1000)
        {
            count++;
        }
    }

    inFile.close();

    cout << "Inventory loaded from inventory.txt." << endl;
}