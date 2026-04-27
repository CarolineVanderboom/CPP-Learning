//20616645 Yihan Zhang
// AI / External Source Declaration
// Tool: ChatGPT, accessed April 2026
// Purpose: To understand std::sort with custom comparator, std::find_if syntax, and lambda expressions.
// Used in: findById(), showSortedByName()
#include <algorithm>
#include <cctype>
#include <iomanip>
#include <iostream>
#include <limits>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

class Resource {
protected:
    string id;
    string name;
    string owner;
    bool available;

public:
    Resource(string newId, string newName, string newOwner)
        : id(newId), name(newName), owner(newOwner), available(true) {}

    virtual ~Resource() {}

    string getId() const { return id; }
    string getName() const { return name; }
    string getOwner() const { return owner; }
    bool isAvailable() const { return available; }

    void borrowItem() { available = false; }
    void returnItem() { available = true; }

    virtual string getType() const = 0;
    virtual int maxBorrowDays() const = 0;
    virtual double penaltyPerDay() const = 0;
    virtual void display() const = 0;
};

class Laptop : public Resource {
public:
    Laptop(string id, string name, string owner) : Resource(id, name, owner) {}
    string getType() const override { return "Laptop"; }
    int maxBorrowDays() const override { return 7; }
    double penaltyPerDay() const override { return 20.0; }
    void display() const override {
        cout << "[Laptop] ID: " << id << " Name: " << name
             << " Owner: " << owner << " Available: " << (available ? "Yes" : "No") << "\n";
    }
};

class Camera : public Resource {
public:
    Camera(string id, string name, string owner) : Resource(id, name, owner) {}
    string getType() const override { return "Camera"; }
    int maxBorrowDays() const override { return 3; }
    double penaltyPerDay() const override { return 15.0; }
    void display() const override {
        cout << "[Camera] ID: " << id << " Name: " << name
             << " Owner: " << owner << " Available: " << (available ? "Yes" : "No") << "\n";
    }
};

class Projector : public Resource {
public:
    Projector(string id, string name, string owner) : Resource(id, name, owner) {}
    string getType() const override { return "Projector"; }
    int maxBorrowDays() const override { return 1; }
    double penaltyPerDay() const override { return 50.0; }
    void display() const override {
        cout << "[Projector] ID: " << id << " Name: " << name
             << " Owner: " << owner << " Available: " << (available ? "Yes" : "No") << "\n";
    }
};

class Ebike : public Resource {
public:
    Ebike(string id, string name, string owner) : Resource(id, name, owner) {}
    string getType() const override { return "Ebike"; }
    int maxBorrowDays() const override { return 1; }
    double penaltyPerDay() const override { return 30.0; }
    void display() const override {
        cout << "[Ebike] ID: " << id << " Name: " << name
             << " Owner: " << owner << " Available: " << (available ? "Yes" : "No") << "\n";
    }
};

class CampusResourceSystem {
private:
    vector<unique_ptr<Resource>> resources;

    void printMenu() const {
        cout << "Campus Resource Management System\n";
        cout << "1. Add Resource\n";
        cout << "2. Remove Resource\n";
        cout << "3. Borrow Resource\n";
        cout << "4. Return Resource\n";
        cout << "5. Display All Resources\n";
        cout << "6. Filter by Availability\n";
        cout << "7. Display Sorted by Name\n";
        cout << "8. Total Penalty for Owner\n";
        cout << "9. Exit\n";
        cout << "Enter your choice: ";
    }

    Resource* findById(const string& id) const {
        auto it = find_if(resources.begin(), resources.end(),
            [&id](const unique_ptr<Resource>& res) {
                return res->getId() == id;
            });
        return (it != resources.end()) ? it->get() : nullptr;
    }

    bool validType(const string& type) const {
        return type == "Laptop" || type == "Camera" ||
               type == "Projector" || type == "Ebike";
    }

    char typePrefix(const string& type) const {
        if (type == "Laptop") return 'L';
        if (type == "Camera") return 'C';
        if (type == "Projector") return 'P';
        return 'E';
    }

    bool validId(const string& id, const string& type) const {
        if (id.length() != 4) return false;
        if (id[0] != typePrefix(type)) return false;
        for (size_t i = 1; i < 4; ++i) {
            if (!isdigit(static_cast<unsigned char>(id[i]))) return false;
        }
        return true;
    }

    bool isValidNameOrOwner(const string& str) const {
        if (str.empty()) return false;
        // First character must be a letter
        if (!isalpha(static_cast<unsigned char>(str[0]))) return false;
        // Subsequent characters can be letters, digits, or hyphens
        for (size_t i = 1; i < str.length(); ++i) {
            char c = str[i];
            if (!isalnum(static_cast<unsigned char>(c)) && c != '-') {
                return false;
            }
        }
        return true;
    }

    unique_ptr<Resource> createResource(const string& type,
                                        const string& id,
                                        const string& name,
                                        const string& owner) const {
        if (type == "Laptop") return make_unique<Laptop>(id, name, owner);
        if (type == "Camera") return make_unique<Camera>(id, name, owner);
        if (type == "Projector") return make_unique<Projector>(id, name, owner);
        return make_unique<Ebike>(id, name, owner);
    }

    void addResource() {
        string type, id, name, owner;
        while (true) {
            cout << "Enter resource type (Laptop/Camera/Projector/Ebike): ";
            if (!(cin >> type)) return;
            
            if (!validType(type)) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input. Try again.\n";
                continue;
            }
            
            cout << "Enter ID, Name, Owner: ";
            
            if (!(cin >> id >> name >> owner)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input. Try again.\n";
                continue;
            }
            
            // Check for extra input
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            
            if (!isValidNameOrOwner(name) || !isValidNameOrOwner(owner)) {
                cout << "Invalid input. Try again.\n";
                continue;
            }
            
            if (!validId(id, type)) {
                cout << "Invalid input. Try again.\n";
                continue;
            }
            if (findById(id) != nullptr) {
                cout << "Invalid input. Try again.\n";
                continue;
            }
            
            auto ptr = createResource(type, id, name, owner);
            resources.push_back(move(ptr));
            cout << "Resource " << id << " added.\n";
            break;
        }
    }

    void removeResource() {
        string id;
        cout << "Enter resource ID to remove: ";
        if (!(cin >> id)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Try again.\n";
            return;
        }
        
        Resource* item = findById(id);
        if (!item || !item->isAvailable()) {
            cout << "Invalid input. Try again.\n";
            return;
        }
        
        for (auto it = resources.begin(); it != resources.end(); ++it) {
            if ((*it)->getId() == id) {
                resources.erase(it);
                cout << "Resource " << id << " removed.\n";
                return;
            }
        }
    }

    void borrowResource() {
        string id;
        cout << "Enter resource ID to borrow: ";
        if (!(cin >> id)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Try again.\n";
            return;
        }
        
        Resource* item = findById(id);
        if (!item || !item->isAvailable()) {
            cout << "Invalid input. Try again.\n";
            return;
        }
        item->borrowItem();
        cout << "Resource " << id << " borrowed.\n";
    }

    void returnResource() {
        string id;
        int days;
        
        cout << "Enter resource ID and days overdue: ";
        
        if (!(cin >> id)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Try again.\n";
            return;
        }
        
        // Check if days is a valid integer
        if (!(cin >> days)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Try again.\n";
            return;
        }
        
        // Check for extra input
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        
        Resource* item = findById(id);
        if (!item || item->isAvailable() || days < 0) {
            cout << "Invalid input. Try again.\n";
            return;
        }
        
        item->returnItem();
        double penalty = days * item->penaltyPerDay();
        if (days == 0) {
            cout << "No penalty.\n";
        } else {
            cout << "Penalty for " << id << ": CNY "
                 << fixed << setprecision(2) << penalty << "\n";
        }
    }

    void showAll() const {
        for (const auto& item : resources) {
            item->display();
        }
    }

    void filterByAvailability() const {
        int option;
        cout << "Filter available (1) or unavailable (0): ";
        if (!(cin >> option)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Try again.\n";
            return;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        
        if (option != 0 && option != 1) {
            cout << "Invalid input. Try again.\n";
            return;
        }
        
        for (const auto& item : resources) {
            if (item->isAvailable() == (option == 1)) {
                item->display();
            }
        }
    }

    void showSortedByName() const {
        if (resources.empty()) {
            return;
        }
        vector<const Resource*> sorted;
        for (const auto& item : resources) {
            sorted.push_back(item.get());
        }
        sort(sorted.begin(), sorted.end(),
             [](const Resource* a, const Resource* b) {
                 return a->getName() < b->getName();
             });
        for (const auto* item : sorted) {
            item->display();
        }
    }

    void ownerDailyPenalty() const {
        string owner;
        cout << "Enter owner name: ";
        if (!(cin >> owner)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        
        double total = 0.0;
        for (const auto& item : resources) {
            if (!item->isAvailable() && item->getOwner() == owner) {
                total += item->penaltyPerDay();
            }
        }
        cout << "Total penalty rate for " << owner << ": CNY "
             << fixed << setprecision(2) << total << "/day\n";
    }

public:
    void run() {
        int choice;
        while (true) {
            printMenu();
            if (!(cin >> choice)) {
                if (cin.eof()) break;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input. Try again.\n";
                continue;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            
            switch (choice) {
                case 1: addResource(); break;
                case 2: removeResource(); break;
                case 3: borrowResource(); break;
                case 4: returnResource(); break;
                case 5: showAll(); break;
                case 6: filterByAvailability(); break;
                case 7: showSortedByName(); break;
                case 8: ownerDailyPenalty(); break;
                case 9: cout << "Goodbye.\n"; return;
                default: cout << "Invalid input. Try again.\n"; break;
            }
        }
    }
};

int main() {
    CampusResourceSystem system;
    system.run();
    return 0;
}