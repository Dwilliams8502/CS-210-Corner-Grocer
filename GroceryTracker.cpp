#include "GroceryTracker.h"
#include <fstream>
#include <iostream>
#include <iomanip>
#include <cctype>

// Normalize spelling case so searches do not depend on capitalization.
std::string GroceryTracker::Normalize(const std::string& item) {
    std::string result = item;
    for (char& ch : result) {
        ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    }
    if (!result.empty()) {
        result[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(result[0])));
    }
    return result;
}

bool GroceryTracker::LoadPurchases(const std::string& filename) {
    std::ifstream input(filename);
    if (!input) return false;
    std::map<std::string, int> counts;
    std::string item;
    // Each word in the purchase file represents one purchase.
    while (input >> item) {
        ++counts[Normalize(item)];
    }
    if (input.bad() || !input.eof() || counts.empty()) return false;
    frequencies.swap(counts);
    return true;
}

bool GroceryTracker::SaveBackup(const std::string& filename) const {
    std::ofstream output(filename);
    if (!output) return false;
    for (const auto& entry : frequencies) {
        output << entry.first << ' ' << entry.second << '\n';
    }
    output.close();
    return !output.fail();
}

int GroceryTracker::GetFrequency(const std::string& item) const {
    // find() avoids adding nonexistent items to the map.
    const auto found = frequencies.find(Normalize(item));
    return found == frequencies.end() ? 0 : found->second;
}

void GroceryTracker::PrintFrequencies() const {
    std::cout << "\nPurchase frequencies\n";
    for (const auto& entry : frequencies) {
        std::cout << std::left << std::setw(18) << entry.first << entry.second << '\n';
    }
}

void GroceryTracker::PrintHistogram() const {
    std::cout << "\nPurchase histogram (one * = one purchase)\n";
    for (const auto& entry : frequencies) {
        std::cout << std::left << std::setw(18) << entry.first
                  << std::string(entry.second, '*') << '\n';
    }
}
