#pragma once
#include <map>
#include <string>

class GroceryTracker {
public:
    bool LoadPurchases(const std::string& filename);
    bool SaveBackup(const std::string& filename) const;
    int GetFrequency(const std::string& item) const;
    void PrintFrequencies() const;
    void PrintHistogram() const;
private:
    std::map<std::string, int> frequencies;
    static std::string Normalize(const std::string& item);
};
