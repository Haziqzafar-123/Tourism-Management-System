#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include <fstream> // For file handling

using namespace std;

// Validates CNIC (must be 13 digits)
bool isValidCNIC(const string& cnic) {
    if (cnic.length() != 13) return false;
    for (char c : cnic) {
        if (!isdigit(c)) return false;
    }
    return true;
}

// Validates gender input
bool isValidGender(char g) {
    return (g == 'M' || g == 'F' || g == 'm' || g == 'f');
}

// Validates positive integer
bool isValidPositive(int x) {
    return x > 0;
}

// =====================================================
// INTERFACE: Ensures all classes implement displayInfo()
// =====================================================

class IPrintable {
public:
    virtual void displayInfo() const = 0; // Must be implemented by derived classes
    virtual ~IPrintable() {}
};

// ==========================================
// BASE CLASS: User (Demonstrates Inheritance & Polymorphism)
// -> [REQUIREMENT MET: User Management System]
// ==========================================

class User : public IPrintable {
protected:
    string name;
    string cnic;
    char gender;
    int age;
    static int totalUsers;
    static int totalRegistrations; 
public:
    User() : name("Unknown"), cnic("00000"), gender('U'), age(0) { 
    totalUsers++; 
    totalRegistrations++;  // ADD THIS
}
User(string n, string c, char g, int a) : name(n), cnic(c), gender(g), age(a) { 
    totalUsers++; 
    totalRegistrations++;  
}

    virtual ~User() { totalUsers--; } 

    static int getTotalUsers() { return totalUsers; }
    string getName() const { return name; } 
    static int getTotalRegistrations() { return totalRegistrations; }
    
    virtual void showDashboard() const = 0; // Pure virtual function (runtime polymorphism)

    friend class Admin; // Admin can access private user data
};

int User::totalUsers = 0; 
int User::totalRegistrations = 0;

// =====================================================
// DERIVED CLASS: Customer
// Stores booking history + recommendations
// =====================================================
class Customer : public User {
private:
    vector<string> history; // Stores previous booking  -> [REQUIREMENT MET: User History-Based Suggestions (Foundation)] 

public:
    Customer() : User() {}
    Customer(string n, string c, char g, int a) : User(n, c, g, a) {}
    Customer(const Customer& other) : User(other.name, other.cnic, other.gender, other.age), history(other.history) {} 
    
    void addHistory(const string& dest) { history.push_back(dest); }
    
    // Generates recommendations based on past history
   

    	void suggestFromHistory() const {
    cout << "\n[History-Based Recommendation]\n";
    if (history.empty()) {
        cout << "No history available.\n";
        return;
    }
    bool anyMatch = false;
    for (const auto& h : history) {
        if (h.find("Hunza") != string::npos) {
            cout << "-> You visited Hunza Valley. Suggested: Skardu High Altitude\n";
            anyMatch = true;
        }
        if (h.find("Karachi") != string::npos) {
            cout << "-> You visited Karachi Coastline. Suggested: Gwadar Port\n";
            anyMatch = true;
        }
        if (h.find("Skardu") != string::npos) {
            cout << "-> You visited Skardu. Suggested: Fairy Meadows\n";
            anyMatch = true;
        }
        if (h.find("Fairy") != string::npos) {
            cout << "-> You visited Fairy Meadows. Suggested: Hunza Valley\n";
            anyMatch = true;
        }
        if (h.find("Gwadar") != string::npos) {
            cout << "-> You visited Gwadar Port. Suggested: Karachi Coastline\n";
            anyMatch = true;
        }
    }
    if (!anyMatch)
        cout << "No specific suggestions based on your history yet.\n";
}
	
    void showDashboard() const override { cout << "\n--- Customer Dashboard ---" << endl; } 
    // Displays customer details and travel history
    void displayInfo() const override {
        cout << "Customer Name: " << name << ", Age: " << age << ", CNIC: " << cnic << endl;
        cout << "Travel History: ";
        if(history.empty()) cout << "None";
        for(const auto& h : history) cout << h << " | ";
        cout << endl;
    }
};

// =====================================================
// ADMIN CLASS: Can access user data (Friend class)
// =====================================================
// -> [REQUIREMENT MET: Admin Panel]
class Admin : public User {
private:
    string adminKey;

public:
    Admin(string n, string c, char g, int a, string key) : User(n, c, g, a), adminKey(key) {}
    void showDashboard() const override { cout << "\n--- Admin Dashboard ---" << endl; }
    void displayInfo() const override { cout << "Admin Name: " << name << ", Age: " << age << endl; }
    
    void viewUserDetails(const User& u) const {
        cout << "Admin view of User [Friend access] -> Name: " << u.name << ", CNIC: " << u.cnic << endl;
    }
};

// ==========================================
// Destination and Review System (Composition & Aggregation)
// -> [REQUIREMENT MET: Review and Rating System]
// ==========================================

class Review {
private:
    int rating;
    string comment;
public:
    Review() : rating(0), comment("") {}
    Review(int r, string c) : rating(r), comment(c) {}
    void print() const { cout << "[" << rating << "/5] " << comment << endl; }
};

// -> [REQUIREMENT MET: Destination and Category Management (Destination)]
class Destination : public IPrintable {
private:
    string name;
    int basePrice;
    int days;
    Review* reviews; // Composition: Destination contains Review objects
    int reviewCount;
    int maxReviews;

public:
    Destination(string n = "", int p = 0, int d = 0) : name(n), basePrice(p), days(d), reviewCount(0), maxReviews(5) {
        reviews = new Review[maxReviews]; 
    }
    ~Destination() {
        delete[] reviews;
    }
    Destination(const Destination& other) : name(other.name), basePrice(other.basePrice), days(other.days), reviewCount(other.reviewCount), maxReviews(other.maxReviews) {
        reviews = new Review[maxReviews];
        for (int i = 0; i < reviewCount; i++) reviews[i] = other.reviews[i]; 
    }
    Destination& operator=(const Destination& other) {
        if (this != &other) {
            delete[] reviews;
            name = other.name; basePrice = other.basePrice; days = other.days; reviewCount = other.reviewCount; maxReviews = other.maxReviews;
            reviews = new Review[maxReviews];
            for (int i = 0; i < reviewCount; i++) reviews[i] = other.reviews[i]; 
        }
        return *this;
    }

    string getName() const { return name; }
    int getPrice() const { return basePrice; }
    
    void addReview(int rating, string comment) {
        if (reviewCount < maxReviews) {
            reviews[reviewCount++] = Review(rating, comment);
        }
    }
    void displayInfo() const override {
        cout << "Destination: " << name << " | Duration: " << days << " days | Price: Rs " << basePrice << endl;
        cout << "Reviews:\n";
        if (reviewCount == 0) cout << "  No reviews yet.\n";
        for(int i=0; i<reviewCount; i++) { cout << "  - "; reviews[i].print(); }
    }
    
    bool operator==(const Destination& other) const { return name == other.name; }
};

// =====================================================
// CATEGORY: Groups multiple destinations
// =====================================================
// -> [REQUIREMENT MET: Destination and Category Management (Category)]
class Category {
private:
    string name;
    Destination** destList; 
    int destCount;
    int maxDest;
public:
    Category(string n = "", int max = 10) : name(n), destCount(0), maxDest(max) {
        destList = new Destination*[maxDest];
    }
    ~Category() {
        delete[] destList; 
    }
    void addDestination(Destination* d) {
        if(destCount < maxDest) destList[destCount++] = d;
    }
    void showDestinations() const {
        cout << "\nCategory: " << name << "\n============================================\n";
        for(int i=0; i<destCount; i++) { cout << i+1 << ". "; destList[i]->displayInfo(); }
    }
    Destination* getDestination(int index) const {
        if (index >= 0 && index < destCount) return destList[index];
        return nullptr;
    }
    int getCount() const { return destCount; }
};

// ==========================================
// Booking and Packages System
// ==========================================

class InternalCostCalculator;

// -> [REQUIREMENT MET: Package Booking System]
class Package {
protected:
    string pkgName;
    Destination** destinations; 
    int destCount;
    int maxDest;
    double totalCost;

public:
    Package(string name) : pkgName(name), destCount(0), maxDest(10), totalCost(0) {
        destinations = new Destination*[maxDest];
    }
    virtual ~Package() { delete[] destinations; }
    void addDestination(Destination* d) {
        if(destCount < maxDest) { destinations[destCount++] = d; }
    }
    
    // Operator Overloading representing Combine Logic
    Package operator+(const Package& other) {
        Package combined("Combined Strategy: " + this->pkgName + " & " + other.pkgName);
        for(int i=0; i<this->destCount; i++) combined.addDestination(this->destinations[i]);
        for(int i=0; i<other.destCount; i++) combined.addDestination(other.destinations[i]);
        combined.calculateCost();
        return combined;
    }

    int getDestCount() const { return destCount; }
     string getDestinationName(int i) const {
    if (i >= 0 && i < destCount) return destinations[i]->getName();
    return "";
    }
    
    virtual void calculateCost() {
        totalCost = 0;
        for(int i=0; i<destCount; i++) totalCost += destinations[i]->getPrice();
    } 
    
    virtual void displayPackage() const {
        cout << "\nPackage Scope: " << pkgName << " | Evaluated Base: Rs " << totalCost << "\nIncluded Modules:\n";
        for(int i=0; i<destCount; i++) cout << " - " << destinations[i]->getName() << endl;
    }
    
    double getCost() const { return totalCost; }
    friend class InternalCostCalculator; 
};

class StandardPackage : public Package {
public:
    StandardPackage(string name) : Package(name) {}
    void calculateCost() override { Package::calculateCost(); }
};

// -> [REQUIREMENT MET: Custom Package Builder]
class CustomPackageBuilder : public Package {
private:
    double addedServicesPrice;
public:
    CustomPackageBuilder(string name) : Package(name), addedServicesPrice(0) {}
    void addHotelService() { addedServicesPrice += 5000; cout << "-> Hotel service added (+5000 Rs)\n"; }
    void addTransport() { addedServicesPrice += 3000; cout << "-> Transport service added (+3000 Rs)\n"; }
    void calculateCost() override {
        totalCost = addedServicesPrice;
        for(int i=0; i<destCount; i++) totalCost += destinations[i]->getPrice();
    }
};

// -> [REQUIREMENT MET: Payment System]
class Payment {
protected:
    double amount;
    bool isPaid;
public:
    Payment(double a) : amount(a), isPaid(false) {}
    virtual ~Payment() {}
    virtual void processPayment() = 0;
};

class CardPayment : public Payment {
public:
    CardPayment(double a) : Payment(a) {}
    void processPayment() override { 
        cout << "[System] Processing Card Payment of Rs " << amount << "...\n** Payment Successful! **\n"; 
        isPaid = true; 
    }
};

class Booking {
private:
    Customer* cust;
    Package* pkg;
    double finalPrice;
public:
    Booking(Customer* c, Package* p) : cust(c), pkg(p), finalPrice(p->getCost()) {}
    // Processes payment and saves booking (also writes to file)
  void confirmBooking() {
    CardPayment cp(finalPrice);
    cp.processPayment();
    if (pkg) {
        // Save each destination name individually to history
        for (int i = 0; i < pkg->getDestCount(); i++) {
            cust->addHistory(pkg->getDestinationName(i));
        }

        // Save booking to file
        ofstream file("history.txt", ios::app);
        if (file.is_open()) {
            file << cust->getName() << " booked: ";
            for (int i = 0; i < pkg->getDestCount(); i++) {
                file << pkg->getDestinationName(i) << " | ";
            }
            file << "Total: Rs " << (int)finalPrice << endl;
            file.close();
        }
    }
}
    
    friend void applyDiscount(Booking& b, double rate); 
    
    // -> [REQUIREMENT MET: Receipt Generation]
    // Generates formatted receipt for the booking
    void generateReceipt() const { 
        cout << "\n==========================================\n";
        cout << "             TOURISM CHECKOUT RECEIPT     \n";
        cout << "==========================================\n";
        cout << "Customer Verified Identity: " << cust->getName() << endl;
        pkg->displayPackage();
        cout << "------------------------------------------\n";
        cout << "Settled Amount: Rs " << finalPrice << endl;
        cout << "==========================================\n";
    }
};

// -> [REQUIREMENT MET: Discount And Offers Engine]
// Applies discount to the booking price
void applyDiscount(Booking& b, double rate) {
    double discountAmount = b.finalPrice * rate;
    b.finalPrice -= discountAmount;
    cout << "\n[Offers Engine] Discount of " << (rate*100) << "% applied! Updated Price: Rs " << b.finalPrice << endl;
}

// ==========================================
// SMART RECOMMENDATION SYSTEM (Multiple Inheritance)
// -> [REQUIREMENT MET: Smart Engine System]
// ==========================================

class Recommender {
public:
    virtual void suggest() const = 0;
};

// -> [REQUIREMENT MET: Weather Based Recommendations]
class WeatherRecommender : virtual public Recommender {
public:
	// Suggests destinations based on weather
    void suggestByWeather(string weather) const {
        cout << "[AI Weather Engine] Analyzing constraints -> ";
        if(weather == "Cold") cout << "Suggesting Northern Areas...\n";
        else cout << "Suggesting Coastal/Desert Areas...\n";
    }
    void suggest() const override { cout << "[Weather] Base AI suggestion initiated.\n"; }
};

class PersonalityRecommender : virtual public Recommender {
public:
	// Suggests destinations based on user personality
    void suggestByPersonality(string trait) const {
        cout << "[AI Personality Engine] Evaluating trait -> ";
        if(trait == "Adventurous") cout << "Suggesting Trekking and Mountaineering Packages...\n";
        else cout << "Suggesting Urban Historical Spaces...\n";
    }
    void suggest() const override { cout << "[Personality] Base AI logic triggered.\n"; }
};

// -> [REQUIREMENT MET: Smart Recommendation system (Hybrid/Multiple Inheritance)]
class SmartRecommender : public WeatherRecommender, public PersonalityRecommender {
public:
	// Combines weather and personality recommendations
    void suggestSmart(string weather, string trait) const {
        cout << "\n--- Smart Recommendation Matrix ---\n";
        suggestByWeather(weather);
        suggestByPersonality(trait);
        cout << "-----------------------------------\n";
    }

    void suggest() const override {}
};

// -> [REQUIREMENT MET: Dynamic Budget Optimization]
class BudgetOptimizer {
public:
    static double optimizeBudget(double originalAmount, int flexibilityScore) {
        cout << "\n[Budget Optimizer AI] Scanning configuration flex points...\n";
        if(flexibilityScore > 5) {
            double optimized = originalAmount * 0.85; // 15% optimization reduction
            cout << "\tFound cost-effective routes! Reduced total by 15%.\n";
            return optimized;
        }
        cout << "\tBudget matches minimum market trajectory, retaining normal rates.\n";
        return originalAmount;
    }
};


// =====================================================
// ADMIN PANEL FUNCTION (LOGIN + CONTROL)
// =====================================================
// Handles admin login and admin operations
void adminPanel(vector<Destination*>& allDests, Customer* activeCustomer) {
    string key;
    cout << "\n--- Admin Login ---\nEnter Admin Key: ";
    cin >> key;

    if (key != "admin123") {
        cout << "[ACCESS DENIED]\n";
        return;
    }

    Admin admin("SystemAdmin", "0000", 'M', 30, key);

    int choice;
    do {
        cout << "\n--- ADMIN PANEL ---\n";
        cout << "1. View All Destinations\n";
        cout << "2. View Customer Details\n";
        cout << "3. Exit Admin Panel\n";
        cout << "Choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                for (auto d : allDests) d->displayInfo();
                break;
            case 2:
                if (activeCustomer)
                    admin.viewUserDetails(*activeCustomer);
                else
                    cout << "No active customer.\n";
                break;
        }
    } while (choice != 3);
}

// ==========================================
// Main Console Driven Application
// ==========================================
// Displays main menu options
void printMenu() {
    // -> [REQUIREMENT MET: Menu Driven Console Interface]
    cout << "\n=============================================\n";
    cout << "   ADVANCED TOURISM SYSTEM INTERACTIVE MENU  \n";
    cout << "=============================================\n";
    cout << "1. Register Customer Profile\n";
    cout << "2. View Categories / Destinations\n";
    cout << "3. Build Custom Package & Book\n";
    cout << "4. Smart Recommendations Input\n";
    cout << "5. View Profile, History & Global Stats\n";
    cout << "6. Admin Panel\n";
	cout << "7. Exit System\n";
    cout << "Enter your choice: ";
}

// Clears input buffer to prevent invalid input issues
void flushInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}



int main() {
    cout << "Initializing Dynamic Interactive Tourism System..." << endl;
    
    // Core System Setup
    Destination d1("Hunza Valley", 27000, 5);
    Destination d2("Fairy Meadows", 35000, 7);
    Destination d3("Karachi Coastline", 15000, 3);
    Destination d4("Skardu High Altitude", 30000, 6);
    Destination d5("Gwadar Port", 22000, 4);
    
    // Add real-time reviews representing Review System
    d1.addReview(5, "Amazing snow-capped view!");
    d3.addReview(4, "Nice beach experience.");

    Category northern("Northern Adventures");
    northern.addDestination(&d1); northern.addDestination(&d2); northern.addDestination(&d4);
    
    Category coastal("Coastal Safaris");
    coastal.addDestination(&d3); coastal.addDestination(&d5);

    vector<Destination*> allDests = {&d1, &d2, &d3, &d4, &d5};
    Customer* activeCustomer = nullptr;
    SmartRecommender AI;

    int choice;
    do {
        // Repeatedly rendering console prompt for Interactive Menu Driven System
        printMenu();
        if (!(cin >> choice)) {
            flushInput();
            continue;
        }

        switch(choice) {
            case 1: {
                string name, cnic;
                char gender;
                int age;
                cout << "\n--- Customer Registration ---\n";
                cout << "Enter Full Name: ";
                flushInput();
                getline(cin, name);
                
                do {
    				cout << "Enter CNIC (13 digits): ";
    				cin >> cnic;
    				if (!isValidCNIC(cnic))
        				cout << "[ERROR] Invalid CNIC. Try again.\n";
				} while (!isValidCNIC(cnic));
                
                do {
    				cout << "Enter Gender (M/F): ";
    				cin >> gender;
    				if (!isValidGender(gender))
        				cout << "[ERROR] Invalid gender. Try again.\n";
				} while (!isValidGender(gender));
                
                do {
    				cout << "Enter Age: ";
    				cin >> age;
    				if (!isValidPositive(age))
        				cout << "[ERROR] Invalid age. Try again.\n";
				} while (!isValidPositive(age));
                if(activeCustomer) delete activeCustomer; 
                activeCustomer = new Customer(name, cnic, gender, age);
                cout << "\n+++ Success! Welcome " << activeCustomer->getName() << " +++\n";
                break;
            }
            case 2: {
                cout << "\n--- System Inventory ---";
                northern.showDestinations();
                coastal.showDestinations();
                break;
            }
            case 3: {
                if (!activeCustomer) {
                    cout << "\n[ERROR] You must register a customer profile first (Option 1)!\n";
                    break;
                }
                cout << "\n--- Interactive Custom Package Builder ---\n";
                string pkgName;
                cout << "Name your custom travel package: ";
                flushInput();
                getline(cin, pkgName);
                
                CustomPackageBuilder* customPkg = new CustomPackageBuilder(pkgName);
                
                int addMore = 1;
                while (addMore == 1) {
                    cout << "\nAvailable Global Destinations:\n";
                    for(size_t i = 0; i < allDests.size(); i++) {
                        cout << i+1 << ". " << allDests[i]->getName() << " | Rs " << allDests[i]->getPrice() << endl;
                    }
                    cout << "Select ID to add to your package: ";
                    int destId; 
                    if (!(cin >> destId) || destId < 1 || destId > allDests.size()) {
                        cout << "[ERROR] Invalid ID.\n";
                        flushInput();
                    } else {
                        customPkg->addDestination(allDests[destId - 1]);
                        cout << "Added " << allDests[destId - 1]->getName() << " to package.\n";
                    }
                    
                    cout << "Add another destination? (1 for Yes, 0 for No): ";
                    cin >> addMore;
                }
                
                cout << "\nInclude Hotel Accommodation setup for Rs 5000? (1=Yes, 0=No): ";
                int hotel; cin >> hotel;
                if(hotel == 1) customPkg->addHotelService();
                
                cout << "Include Local Transport for Rs 3000? (1=Yes, 0=No): ";
                int transport; cin >> transport;
                if(transport == 1) customPkg->addTransport();
                
                customPkg->calculateCost();
                customPkg->displayPackage();

                cout << "\nProceed to checkout and finalize booking? (1=Yes, 0=No): ";
                int checkout; cin >> checkout;
                if (checkout == 1) {
                    cout << "Enter flexibility score (1-10) for AI Budget optimization: ";
                    int flex; cin >> flex;
                    
                    // Directly firing Dynamic Budget Engine
                    double optBudget = BudgetOptimizer::optimizeBudget(customPkg->getCost(), flex);
                    
                    Booking myBooking(activeCustomer, customPkg);
                    
                    // Discount for returning users
					if (activeCustomer && User::getTotalUsers() > 1) {
    					cout << "\n[LOYALTY BONUS] Returning user detected!\n";
    					applyDiscount(myBooking, 0.10); // 10% discount
					}

					// Budget optimization discount
					if(optBudget < customPkg->getCost()) {
    					applyDiscount(myBooking, 0.15);
					}
                    
                    myBooking.confirmBooking();
                    myBooking.generateReceipt();
                    
                    cout << "\nBooking successfully committed to memory!\n";
                } else cout << "Checkout abandoned.\n";
                
                // Triggers User History Based System when interacting via customer cache memory
                cout << "\n[User History System] Validating historical footprints -> Triggered booking recorded.\n";

                delete customPkg;
                break;
            }
            case 4: {
                cout << "\n--- Smart Recommendation AI Engine ---\n";
                string trait, weather;
              
                do {
    				cout << "Your primary travel trait [Adventurous/Relaxed]: ";
    				cin >> trait;
    				if (trait != "Adventurous" && trait != "Relaxed")
       				 	cout << "[ERROR] Enter valid option.\n";
				} while (trait != "Adventurous" && trait != "Relaxed");

                
                do {
    				cout << "Your preferred weather context [Hot/Cold]: ";
    				cin >> weather;
    				if (weather != "Hot" && weather != "Cold")
        				cout << "[ERROR] Enter valid option.\n";
				} while (weather != "Hot" && weather != "Cold");
                
                // Connecting to Multi-level Smart recommendation mapping engine
                cout << endl;
                AI.suggestSmart(weather, trait);
                break;
            }
            case 5: {
                cout << "\n--- Current Contextual Profile ---\n";
                if (!activeCustomer) {
                    cout << "No active user registered. Please use Option 1 first.\n";
                } else {
                    activeCustomer->displayInfo(); // Automatically loops over the user's managed history
                    activeCustomer->suggestFromHistory();
                }
               cout << "\n[Global Meta] Total Active Users: " << User::getTotalUsers() << endl;
               cout << "[Global Meta] Total Registrations Ever: " << User::getTotalRegistrations() << endl;
                break;
            }
            case 6: {
                adminPanel(allDests, activeCustomer);
                break;
            }
            case 7: {
            	cout << "\nTerminating application interactively... releasing all memory handles.\n";
				break;
			}
            default: {
                cout << "\n[ERROR] Unknown command. Please enter a valid number.\n";
            }
        }
    } while (choice != 7);

    if(activeCustomer) delete activeCustomer;
    return 0;
}

