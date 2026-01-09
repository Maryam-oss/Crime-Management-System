#include <algorithm>
#include <cctype>
#include <queue>
#include <vector>
#include <iostream>
#include <string>
using namespace std;

// --------------------- MODULE 1: Crime Logging System ---------------------
struct Crime {
    string id;
    string type;
    string region;
    string date;
    string description;
    vector<string> criminalNames;
    vector<string> witnessTips;
    Crime* next;
};

struct PublicInfo {
    string crimeId;
    string brief;
    bool isPublic;
};

string trim(const string& str) {
    size_t first = str.find_first_not_of(' ');
    if (first == string::npos) return "";
    size_t last = str.find_last_not_of(' ');
    return str.substr(first, (last - first + 1));
}

bool equalsIgnoreCase(const string& a, const string& b) {
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); ++i) {
        if (tolower(a[i]) != tolower(b[i])) return false;
    }
    return true;
}

class CrimeLog {
    Crime* head;
    vector<PublicInfo> publicInfo;
public:
    CrimeLog() { head = NULL; }

    void logCrime(const Crime& c) {
        Crime* newCrime = new Crime;
        *newCrime = c;
        newCrime->next = head;
        head = newCrime;
    }

    void displayCrimes() {
        Crime* current = head;
        while (current != NULL) {
            cout << "ID: " << current->id
                 << ", Type: " << current->type
                 << ", Region: " << current->region
                 << ", Date: " << current->date
                 << ", Desc: " << current->description
                 << ", Criminals: ";
            for (const auto& criminal : current->criminalNames) {
                cout << criminal << "; ";
            }
            cout << "\nWitness Tips: ";
            for (const auto& tip : current->witnessTips) {
                cout << tip << "; ";
            }
            cout << endl;
            current = current->next;
        }
    }

    Crime* findCrime(const string& id) {
        Crime* current = head;
        while (current != NULL) {
            if (current->id == id) return current;
            current = current->next;
        }
        return nullptr;
    }

    void addPublicInfo(const PublicInfo& info) {
        publicInfo.push_back(info);
    }

    void displayPublicInfo() {
        cout << "\nPublic Information:\n";
        for (const auto& info : publicInfo) {
            if (info.isPublic) {
                cout << "Crime ID: " << info.crimeId 
                     << ", Brief: " << info.brief << endl;
            }
        }
    }

    Crime* getHead() { return head; }
    void setHead(Crime* h) { head = h; }
};

// --------------------- MODULE 2: Crime Categorization/Search ---------------------
#define MAX_CRIMES 100

class CrimeDatabase {
    Crime crimes[MAX_CRIMES];
    int count;
public:
    CrimeDatabase() { count = 0; }

    void addCrime(const Crime& c) {
        if (count < MAX_CRIMES) {
            crimes[count++] = c;
        }
    }

    void searchByRegion(const string& region) {
        bool found = false;
        for (int i = 0; i < count; i++) {
            if (equalsIgnoreCase(crimes[i].region, region)) {
                cout << "Crime ID: " << crimes[i].id << " in " << region << endl;
                found = true;
            }
        }
        if (!found) cout << "No crimes found in region: " << region << endl;
    }

    void searchByType(const string& type) {
        bool found = false;
        for (int i = 0; i < count; i++) {
            if (equalsIgnoreCase(crimes[i].type, type)) {
                cout << "Crime ID: " << crimes[i].id << " of type " << type << endl;
                found = true;
            }
        }
        if (!found) cout << "No crimes found of type: " << type << endl;
    }
};

// --------------------- MODULE 3: Criminal Profile Management ---------------------
struct CriminalProfile {
    string id;
    string name;
    int age;
    vector<string> crimeIds;
};

class CriminalDB {
    CriminalProfile profiles[MAX_CRIMES];
    int count;
public:
    CriminalDB() { count = 0; }

    void addProfile(const CriminalProfile& cp) {
        if (count < MAX_CRIMES) {
            profiles[count++] = cp;
        }
    }

    CriminalProfile* findProfile(const string& id) {
        for (int i = 0; i < count; i++) {
            if (profiles[i].id == id) return &profiles[i];
        }
        return nullptr;
    }

    void viewProfile(const string& id) {
        CriminalProfile* profile = findProfile(id);
        if (profile) {
            cout << "ID: " << profile->id
                 << "\nName: " << profile->name
                 << "\nAge: " << profile->age
                 << "\nCrimes: ";
            for (const auto& crime : profile->crimeIds) {
                cout << crime << "; ";
            }
            cout << endl;
        } else {
            cout << "Profile not found.\n";
        }
    }
};

// --------------------- MODULE 4: Undo Functionality ---------------------
#define MAX_UNDO 50

class UndoManager {
    string history[MAX_UNDO];
    int top;
public:
    UndoManager() { top = -1; }

    void pushAction(const string& action) {
        if (top < MAX_UNDO - 1) {
            history[++top] = action;
        }
    }

    void undo() {
        if (top >= 0) {
            cout << "Undoing: " << history[top--] << endl;
        } else {
            cout << "No actions to undo.\n";
        }
    }
};

// --------------------- MODULE 5: Case Prioritization ---------------------
struct CaseInfo {
    string caseId;
    int severity;
    bool operator<(const CaseInfo& other) const {
        return severity < other.severity;
    }
};

class CasePriority {
    priority_queue<CaseInfo> cases;
public:
    void addCase(const CaseInfo& c) { cases.push(c); }
    void handleNext() {
        if (cases.empty()) {
            cout << "No cases to handle.\n";
        } else {
            CaseInfo next = cases.top();
            cases.pop();
            cout << "Handling case: " << next.caseId
                 << " with severity " << next.severity << endl;
        }
    }
};

// --------------------- MODULE 6: Criminal Network Analyzer ---------------------
#define MAX_CONNECTIONS 10

class CriminalNetwork {
    string criminals[MAX_CRIMES];
    int count;
    int adjList[MAX_CRIMES][MAX_CONNECTIONS];
    int adjCount[MAX_CRIMES];

    int findIndex(const string& id) {
        for (int i = 0; i < count; i++) {
            if (criminals[i] == id) return i;
        }
        return -1;
    }

public:
    CriminalNetwork() {
        count = 0;
        for (int i = 0; i < MAX_CRIMES; i++) adjCount[i] = 0;
    }

    void addCriminal(const string& id) {
        if (count < MAX_CRIMES) {
            criminals[count] = id;
            adjCount[count++] = 0;
        }
    }

    void linkCriminals(const string& a, const string& b) {
        int idxA = findIndex(a);
        if (idxA == -1) { addCriminal(a); idxA = count - 1; }
        int idxB = findIndex(b);
        if (idxB == -1) { addCriminal(b); idxB = count - 1; }
        if (adjCount[idxA] < MAX_CONNECTIONS) adjList[idxA][adjCount[idxA]++] = idxB;
        if (adjCount[idxB] < MAX_CONNECTIONS) adjList[idxB][adjCount[idxB]++] = idxA;
    }

    void showConnections(const string& id) {
        int idx = findIndex(id);
        if (idx == -1) {
            cout << "No criminal found with ID " << id << endl;
            return;
        }
        cout << "Connections for " << id << ": ";
        for (int i = 0; i < adjCount[idx]; i++) {
            cout << criminals[adjList[idx][i]] << " ";
        }
        cout << endl;
    }
};

// --------------------- MODULE 7-10 ---------------------
struct Witness { 
    string name; 
    string statement;
    string crimeId;
};

class WitnessManager {
    Witness witnesses[MAX_CRIMES]; 
    int count;
public:
    WitnessManager() { count = 0; }
    
    void addWitness(const Witness& w) { 
        if (count < MAX_CRIMES) witnesses[count++] = w; 
    }
    
    void listWitnesses() {
        for (int i = 0; i < count; i++)
            cout << witnesses[i].name << " (Crime: " << witnesses[i].crimeId 
                 << "): " << witnesses[i].statement << endl;
    }
    
    vector<Witness> getWitnessesForCrime(const string& crimeId) {
        vector<Witness> result;
        for (int i = 0; i < count; i++) {
            if (witnesses[i].crimeId == crimeId) {
                result.push_back(witnesses[i]);
            }
        }
        return result;
    }
};

class RiskCalculator {
public:
    int calculateRisk(const vector<string>& crimeHistory) { 
        return crimeHistory.size() * 10;
    }
};

// Watchlist without std::map
class Watchlist {
    struct Suspect {
        string name;
        vector<string> crimeIds;
    };
    Suspect suspects[MAX_CRIMES];
    int count;
public:
    Watchlist() { count = 0; }
    
    void addSuspect(const string& name, const string& crimeId = "") {
        // Check if suspect already exists
        for (int i = 0; i < count; i++) {
            if (suspects[i].name == name) {
                if (!crimeId.empty()) {
                    suspects[i].crimeIds.push_back(crimeId);
                }
                return;
            }
        }
        
        // Add new suspect
        if (count < MAX_CRIMES) {
            suspects[count].name = name;
            if (!crimeId.empty()) {
                suspects[count].crimeIds.push_back(crimeId);
            }
            count++;
        }
    }
    
    void showWatchlist() {
        for (int i = 0; i < count; i++) {
            cout << "Suspect: " << suspects[i].name << " (Crimes: ";
            for (const auto& crime : suspects[i].crimeIds) {
                cout << crime << "; ";
            }
            cout << ")" << endl;
        }
    }
};

class TipBox {
    struct Tip {
        string content;
        string crimeId;
    };
    Tip tips[MAX_CRIMES];
    int count;
public:
    TipBox() { count = 0; }
    
    void submitTip(const string& t, const string& crimeId = "") { 
        if (count < MAX_CRIMES) {
            tips[count].content = t;
            tips[count].crimeId = crimeId;
            count++;
        }
    }
    
    void viewTips() {
        for (int i = 0; i < count; i++) {
            cout << "Tip: " << tips[i].content;
            if (!tips[i].crimeId.empty()) {
                cout << " (Related to crime: " << tips[i].crimeId << ")";
            }
            cout << endl;
        }
    }
    
    vector<string> getTipsForCrime(const string& crimeId) {
        vector<string> result;
        for (int i = 0; i < count; i++) {
            if (tips[i].crimeId == crimeId) {
                result.push_back(tips[i].content);
            }
        }
        return result;
    }
};

// --------------------- MAIN ---------------------
int main() {
    CrimeLog log;
    CrimeDatabase db;
    CriminalDB criminalDB;
    UndoManager undo;
    CasePriority priority;
    CriminalNetwork network;
    WitnessManager wm;
    RiskCalculator rc;
    Watchlist watchlist;
    TipBox tipbox;

    // Preload example data
    Crime c1 = {"C001", "Theft", "Zone A", "2025-06-10", "Shoplifting", {}, {}, nullptr};
    Crime c2 = {"C002", "Robbery", "Zone B", "2025-06-11", "Bank heist", {}, {}, nullptr};
    log.logCrime(c1); db.addCrime(c1);
    log.logCrime(c2); db.addCrime(c2);

    // Example public info
    log.addPublicInfo({"C001", "Shoplifting at mall", true});
    log.addPublicInfo({"C002", "Bank robbery downtown", true});

    int choice;
    while (true) {
        cout << "\n=== CRIME MANAGEMENT SYSTEM MENU ===\n";
        cout << "1. Log New Crime\n";
        cout << "2. Display Crimes\n";
        cout << "3. Search Crime by Region\n";
        cout << "4. Search Crime by Type\n";
        cout << "5. Create/Update Criminal Profile\n";
        cout << "6. View Criminal Profile\n";
        cout << "7. Undo Last Action\n";
        cout << "8. Add Case with Priority\n";
        cout << "9. Handle Next Priority Case\n";
        cout << "10. Add Criminal to Network\n";
        cout << "11. Link Two Criminals\n";
        cout << "12. Show Criminal Network Connections\n";
        cout << "13. Add Witness Statement\n";
        cout << "14. List Witness Statements\n";
        cout << "15. Calculate Risk Level\n";
        cout << "16. Add Suspect to Watchlist\n";
        cout << "17. Show Watchlist\n";
        cout << "18. Submit Tip\n";
        cout << "19. View Public Information\n";
        cout << "20. Associate Criminal with Crime\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore();

        if (choice == 0) break;

        switch (choice) {
            case 1: {
                Crime c;
                cout << "ID: "; getline(cin, c.id);
                cout << "Type: "; getline(cin, c.type);
                cout << "Region: "; getline(cin, c.region);
                cout << "Date: "; getline(cin, c.date);
                cout << "Desc: "; getline(cin, c.description);
                c.next = nullptr;
                log.logCrime(c);
                db.addCrime(c);
                undo.pushAction("Logged crime ID " + c.id);
                
                cout << "Add public information for this crime? (y/n): ";
                char answer;
                cin >> answer;
                cin.ignore();
                if (answer == 'y' || answer == 'Y') {
                    PublicInfo info;
                    info.crimeId = c.id;
                    cout << "Brief description for public: ";
                    getline(cin, info.brief);
                    cout << "Make this public? (y/n): ";
                    cin >> answer;
                    cin.ignore();
                    info.isPublic = (answer == 'y' || answer == 'Y');
                    log.addPublicInfo(info);
                }
                break;
            }
            case 2:
                log.displayCrimes();
                break;

            case 3: {
                cout << "Enter region: ";
                string region;
                getline(cin, region);
                db.searchByRegion(region);
                break;
            }

            case 4: {
                cout << "Enter type: ";
                string type;
                getline(cin, type);
                db.searchByType(type);
                break;
            }

            case 5: {
                CriminalProfile cp;
                cout << "Enter criminal ID: ";
                getline(cin, cp.id);
                cout << "Enter name: ";
                getline(cin, cp.name);
                cout << "Enter age: ";
                cin >> cp.age;
                cin.ignore();
                
                CriminalProfile* existing = criminalDB.findProfile(cp.id);
                if (existing) {
                    *existing = cp;
                    cout << "Updated existing profile.\n";
                } else {
                    criminalDB.addProfile(cp);
                    cout << "Created new criminal profile.\n";
                }
                undo.pushAction("Updated criminal profile " + cp.id);
                break;
            }

            case 6: {
                cout << "Enter criminal ID: ";
                string id;
                getline(cin, id);
                criminalDB.viewProfile(id);
                break;
            }

            case 7:
                undo.undo();
                break;

            case 8: {
                CaseInfo ci;
                cout << "Case ID: "; getline(cin, ci.caseId);
                cout << "Severity: "; cin >> ci.severity; cin.ignore();
                priority.addCase(ci);
                undo.pushAction("Added case ID " + ci.caseId);
                break;
            }

            case 9:
                priority.handleNext();
                break;

            case 10: {
                cout << "Enter criminal ID: ";
                string id;
                getline(cin, id);
                network.addCriminal(id);
                undo.pushAction("Added criminal to network: " + id);
                break;
            }

            case 11: {
                cout << "Enter first ID: ";
                string a; getline(cin, a);
                cout << "Enter second ID: ";
                string b; getline(cin, b);
                network.linkCriminals(a, b);
                undo.pushAction("Linked " + a + " and " + b);
                break;
            }

            case 12: {
                cout << "Enter criminal ID: ";
                string id;
                getline(cin, id);
                network.showConnections(id);
                break;
            }

            case 13: {
                Witness w;
                cout << "Name: "; getline(cin, w.name);
                cout << "Statement: "; getline(cin, w.statement);
                cout << "Associated Crime ID (leave empty if none): ";
                getline(cin, w.crimeId);
                wm.addWitness(w);
                
                if (!w.crimeId.empty()) {
                    Crime* crime = log.findCrime(w.crimeId);
                    if (crime) {
                        crime->witnessTips.push_back(w.statement);
                    }
                }
                
                undo.pushAction("Added witness " + w.name);
                break;
            }

            case 14:
                wm.listWitnesses();
                break;

            case 15: {
                cout << "Enter criminal ID to calculate risk: ";
                string id;
                getline(cin, id);
                CriminalProfile* profile = criminalDB.findProfile(id);
                if (profile) {
                    int risk = rc.calculateRisk(profile->crimeIds);
                    cout << "Risk level for " << profile->name << ": " << risk << "/100\n";
                } else {
                    cout << "Criminal not found.\n";
                }
                break;
            }

            case 16: {
                cout << "Enter suspect name: ";
                string s;
                getline(cin, s);
                cout << "Associated Crime ID (leave empty if none): ";
                string crimeId;
                getline(cin, crimeId);
                watchlist.addSuspect(s, crimeId);
                undo.pushAction("Added suspect to watchlist: " + s);
                break;
            }

            case 17:
                watchlist.showWatchlist();
                break;

            case 18: {
                cout << "Enter tip: ";
                string t;
                getline(cin, t);
                cout << "Associated Crime ID (leave empty if none): ";
                string crimeId;
                getline(cin, crimeId);
                tipbox.submitTip(t, crimeId);
                
                if (!crimeId.empty()) {
                    Crime* crime = log.findCrime(crimeId);
                    if (crime) {
                        crime->witnessTips.push_back(t);
                    }
                }
                
                undo.pushAction("Submitted tip");
                break;
            }

            case 19:
                log.displayPublicInfo();
                break;

            case 20: {
                cout << "Enter crime ID: ";
                string crimeId;
                getline(cin, crimeId);
                Crime* crime = log.findCrime(crimeId);
                if (!crime) {
                    cout << "Crime not found.\n";
                    break;
                }

                cout << "Enter criminal ID: ";
                string criminalId;
                getline(cin, criminalId);
                
                crime->criminalNames.push_back(criminalId);
                
                CriminalProfile* profile = criminalDB.findProfile(criminalId);
                if (profile) {
                    profile->crimeIds.push_back(crimeId);
                } else {
                    cout << "Criminal profile not found. Creating new profile...\n";
                    CriminalProfile newProfile;
                    newProfile.id = criminalId;
                    cout << "Enter criminal name: ";
                    getline(cin, newProfile.name);
                    cout << "Enter age: ";
                    cin >> newProfile.age;
                    cin.ignore();
                    newProfile.crimeIds.push_back(crimeId);
                    criminalDB.addProfile(newProfile);
                }
                
                watchlist.addSuspect(criminalId, crimeId);
                
                cout << "Associated criminal " << criminalId << " with crime " << crimeId << endl;
                undo.pushAction("Linked criminal " + criminalId + " to crime " + crimeId);
                break;
            }

            default:
                cout << "Invalid option.\n";
        }
    }

    cout << "Goodbye!\n";
    return 0;
}