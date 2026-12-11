// CSCI 2350 - Assignment 4 - Tasks B and C
// Name: Joseph Baker
// findItem is supplied. You write loadStock, printStock, and applySales.
#include <cstddef>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
#include "inventory.h"

// Supplied. Returns the index of the item with this name.
// Throws a std::runtime_error when no item has that name.
std::size_t findItem(const std::vector<Item>& items, std::string name)
{
    for (std::size_t i = 0; i < items.size(); ++i)
    {
        if (items[i].getName() == name)
            return i;
    }
    throw std::runtime_error("No item named " + name);
}

// ---------- Task B ----------

std::vector<Item> loadStock(std::string fileName)
{
    // Open the file. If it did not open, stop with an exception.
    std::ifstream file(fileName);
    if (!file.is_open())
        throw std::runtime_error("Cannot open " + fileName);

    // This vector will hold the items we read.
    std::vector<Item> items;

    // Read the first line (the header) and do not use it.
    std::string line;
    std::getline(file, line);

    // Read the rest of the file, one line at a time.
    while (std::getline(file, line))
    {
        // Cut the line into fields. A line looks like: Granola Bar,24
        std::istringstream fields(line);
        std::string name;
        int stock = 0;
        std::getline(fields, name, ','); // everything before the comma
        fields >> stock;                 // the number after the comma

        // The Item constructor throws if the stock is below 0.
        // We do not catch it here. main catches it.
        items.push_back(Item(name, stock));
    }

    return items;
}

void printStock(const std::vector<Item>& items)
{
    int lowCount = 0;

    // Print every item. Count the ones that are low.
    for (std::size_t i = 0; i < items.size(); ++i)
    {
        items[i].print();
        if (items[i].isLow())
            ++lowCount;
    }

    std::cout << "Low items: " << lowCount << "\n";
}

// ---------- Task C ----------

int applySales(std::vector<Item>& items, std::string fileName)
{
    // Open the file. If it did not open, stop with an exception.
    std::ifstream file(fileName);
    if (!file.is_open())
        throw std::runtime_error("Cannot open " + fileName);

    // Skip the header line.
    std::string line;
    std::getline(file, line);

    // Count how many lines sold.
    int count = 0;

    while (std::getline(file, line))
    {
        // A line looks like: Tom,Chips,3
        std::istringstream fields(line);
        std::string buyer;
        std::string itemName;
        int quantity = 0;
        std::getline(fields, buyer, ',');
        std::getline(fields, itemName, ',');
        fields >> quantity;

        // findItem and sell can both throw. If one does, we skip this line.
        try
        {
            std::size_t index = findItem(items, itemName);
            items[index].sell(quantity);
            ++count; // only runs if nothing threw
        }
        catch (const std::runtime_error& e)
        {
            std::cout << "Skipped " << buyer << ": " << e.what() << "\n";
        }
    }

    return count;
}