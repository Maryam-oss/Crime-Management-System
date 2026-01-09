#include <algorithm>
#include <cctype>
#include <queue>
#include <vector>
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
using namespace std;

// --------------------- Crime Logging System ---------------------

enum Role { ADMIN, OFFICER, PUBLIC };

struct User {
    string username;
    string password;
    Role role;
};

struct Officer {
    string id;
    string name;
    vector<string> assignedCases;
};

struct Victim {
    string name;
    string contact;
    string crimeId;
};

struct Evidence {
    string id;
    string type;
    string description;
    string crimeId;
};

struct CourtInfo {
    string firNumber;
    string courtCaseNumber;
    string verdict;
    string crimeId;
};


struct Crime {
    string id;
    string type;
    string region;
    string date;
    string description;
    string assignedOfficer = "Unassigned";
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
    if (str.empty()) return "";
    int start = 0;
    while (start < str.length() && str[start] == ' ') {
        start++;
    }
    int end = str.length() - 1;
    while (end >= 0 && str[end] == ' ') {
        end--;
    }
    if (start > end) return "";
    return str.substr(start, end - start + 1);
}

bool equalsIgnoreCase(const string& a, const string& b) {
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); ++i) {
        if (tolower(a[i]) != tolower(b[i])) return false;
    }
    return true;
}

bool containsIgnoreCase(const string& full, const string& sub) {
    if (sub.empty()) return true;
    if (full.length() < sub.length()) return false;

    for (size_t i = 0; i <= full.length() - sub.length(); ++i) {
        bool match = true;
        for (size_t j = 0; j < sub.length(); ++j) {
            if (tolower(full[i + j]) != tolower(sub[j])) {
                match = false;
                break;
            }
        }
        if (match) return true;
    }
    return false;
}

class CrimeLog {
    Crime* head;
public:
    vector<PublicInfo> publicInfo; 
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
                 << ", Assigned Officer: " << current->assignedOfficer
                 << ", Criminals: ";
            for (size_t i = 0; i < current->criminalNames.size(); ++i) {
                cout << current->criminalNames[i] << "; ";
            }
            cout << "\nWitness Tips: ";
            for (size_t i = 0; i < current->witnessTips.size(); ++i) {
                cout << current->witnessTips[i] << "; ";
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
        for (size_t i = 0; i < publicInfo.size(); ++i) {
            if (publicInfo[i].isPublic) {
                cout << "Crime ID: " << publicInfo[i].crimeId 
                     << ", Brief: " << publicInfo[i].brief << endl;
            }
        }
    }

    Crime* getHead() { return head; }
    void setHead(Crime* h) { head = h; }
};

// --------------------- Crime Categorization/Search ---------------------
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
            if (containsIgnoreCase(crimes[i].region, region)) {
                cout << "Crime ID: " << crimes[i].id << " in " << crimes[i].region << endl;
                found = true;
            }
        }
        if (!found) cout << "No crimes found matching region: " << region << endl;
    }

    void searchByType(const string& type) {
        bool found = false;
        for (int i = 0; i < count; i++) {
            if (containsIgnoreCase(crimes[i].type, type)) {
                cout << "Crime ID: " << crimes[i].id << " of type " << crimes[i].type << endl;
                found = true;
            }
        }
        if (!found) cout << "No crimes found matching type: " << type << endl;
    }
};

// --------------------- Criminal Profile Management ---------------------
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
    
    int getCount() { 
        return count; 
    }

    CriminalProfile* getProfileAt(int index) { 
        if (index >= 0 && index < count) {
            return &profiles[index];
        }
        return nullptr;
    }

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
            for (size_t i = 0; i < profile->crimeIds.size(); ++i) {
                cout << profile->crimeIds[i] << "; ";
            }
            cout << endl;
        } else {
            cout << "Profile not found.\n";
        }
    }
};

// --------------------- Undo Functionality ---------------------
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

// --------------------- Case Prioritization ---------------------
struct CaseInfo {
    string caseId;
    int severity;
    int sequence; 


    bool operator<(const CaseInfo& other) const {
        if (severity != other.severity) {
            return severity < other.severity; // Lower severity = "smaller"
        }
        return sequence > other.sequence; // Higher sequence (newer) = "smaller"
    }
};

class CasePriority {
    priority_queue<CaseInfo> cases;
    int sequenceCounter;
public:
    CasePriority() { sequenceCounter = 0; }
    
    void addCase(CaseInfo c) { 
        c.sequence = sequenceCounter++;
        cases.push(c); 
    }
    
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

    vector<CaseInfo> getCases() {
        vector<CaseInfo> result;
        priority_queue<CaseInfo> temp = cases;
        while(!temp.empty()) {
            result.push_back(temp.top());
            temp.pop();
        }
        return result;
    }
};

// --------------------- Criminal Network Analyzer ---------------------
#define MAX_CONNECTIONS 10

class CriminalNetwork {
public:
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
        if (idxA == -1) { 
            if(count >= MAX_CRIMES) { cout << "Network full, cannot add " << a << endl; return; }
            addCriminal(a); idxA = count - 1; 
        }
        int idxB = findIndex(b);
        if (idxB == -1) { 
            if(count >= MAX_CRIMES) { cout << "Network full, cannot add " << b << endl; return; }
            addCriminal(b); idxB = count - 1; 
        }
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

    // BFS 
    void findConnection(const string& startId, const string& endId) {
        int startIdx = findIndex(startId);
        int endIdx = findIndex(endId);

        if (startIdx == -1 || endIdx == -1) {
            cout << "One or both criminals not found in network.\n";
            return;
        }

        int parent[MAX_CRIMES];
        bool visited[MAX_CRIMES];
        for(int i=0; i<MAX_CRIMES; ++i) {
            parent[i] = -1;
            visited[i] = false;
        }

        queue<int> q;
        q.push(startIdx);
        visited[startIdx] = true;
        bool found = false;

        while(!q.empty()) {
            int u = q.front();
            q.pop();

            if (u == endIdx) {
                found = true;
                break;
            }

            for(int i=0; i<adjCount[u]; ++i) {
                int v = adjList[u][i];
                if(!visited[v]) {
                    visited[v] = true;
                    parent[v] = u;
                    q.push(v);
                }
            }
        }

        if(found) {
            cout << "Connection Found: ";
            // Reconstruct path
            vector<string> path;
            int curr = endIdx;
            while(curr != -1) {
                path.push_back(criminals[curr]);
                curr = parent[curr];
            }
            for(int i = path.size() - 1; i >= 0; --i) {
                cout << path[i];
                if (i != 0) {
                    cout << " -> ";
                }
            }
            cout << endl;
        } else {
            cout << "No connection found between " << startId << " and " << endId << ".\n";
        }
    }
};

// ------------------------------------------
struct Witness { 
    string name; 
    string statement;
    string crimeId;
};

class WitnessManager {
public:
    Witness witnesses[MAX_CRIMES]; 
    int count;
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

// Watchlist 
class Watchlist {
public: 
    struct Suspect {
        string name;
        vector<string> crimeIds;
    };
    Suspect suspects[MAX_CRIMES];
    int count;

    Watchlist() { count = 0; }
    
    void addSuspect(const string& name, const string& crimeId = "") {
        
        for (int i = 0; i < count; i++) {
            if (suspects[i].name == name) {
                if (!crimeId.empty()) {
                    suspects[i].crimeIds.push_back(crimeId);
                }
                return;
            }
        }
        
        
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
            for (size_t j = 0; j < suspects[i].crimeIds.size(); ++j) {
                cout << suspects[i].crimeIds[j] << "; ";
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

// --------------------- Officer Management ---------------------
class OfficerManager {
public:
    Officer officers[50];
    int count;

    OfficerManager() { 
        count = 0; 
    }

    void addOfficer(const Officer& o) { 
        if (count < 50) {
            officers[count++] = o; 
        }
    }

    Officer* findOfficer(const string& id) {
        for (int i = 0; i < count; ++i) {
            if (officers[i].id == id) {
                return &officers[i];
            }
        }
        return nullptr;
    }

    void listOfficers() {
        for (int i = 0; i < count; ++i) {
            cout << "ID: " << officers[i].id << ", Name: " << officers[i].name << endl;
        }
    }
};

// --------------------- Victim & Evidence Management ---------------------
class VictimManager {
public:
    vector<Victim> victims;
    void addVictim(const Victim& v) { victims.push_back(v); }
    void showVictimsForCrime(const string& crimeId) {
        bool found = false;
        for(size_t i = 0; i < victims.size(); ++i) {
            if(victims[i].crimeId == crimeId) {
                cout << "Victim: " << victims[i].name << ", Contact: " << victims[i].contact << endl;
                found = true;
            }
        }
        if(!found) cout << "No victims recorded for this crime.\n";
    }
};

class EvidenceManager {
public:
    vector<Evidence> evidenceList;
    void addEvidence(const Evidence& e) { evidenceList.push_back(e); }
    void showEvidenceForCrime(const string& crimeId) {
        bool found = false;
        for(size_t i = 0; i < evidenceList.size(); ++i) {
            if(evidenceList[i].crimeId == crimeId) {
                cout << "Evidence [" << evidenceList[i].type << "]: " << evidenceList[i].description << " (ID: " << evidenceList[i].id << ")\n";
                found = true;
            }
        }
        if(!found) cout << "No evidence recorded for this crime.\n";
    }
};

// --------------------- Legal Case Management ---------------------
class LegalCaseManager {
public:
    vector<CourtInfo> courtCases;
    void addCourtCase(const CourtInfo& c) { courtCases.push_back(c); }
    void showLegalInfo(const string& crimeId) {
        for(size_t i=0; i < courtCases.size(); ++i) {
            if(courtCases[i].crimeId == crimeId) {
                cout << "FIR: " << courtCases[i].firNumber << ", Court Case: " << courtCases[i].courtCaseNumber 
                     << ", Verdict: " << courtCases[i].verdict << endl;
                return;
            }
        }
        cout << "No legal records found.\n";
    }
};

// --------------------- User & Security Management ---------------------
class UserManager {
public:
    vector<User> users;
    UserManager() {
        users.push_back({"admin", "admin123", ADMIN});
        users.push_back({"officer", "officer123", OFFICER});
        users.push_back({"public", "", PUBLIC});
    }
    
    User* login(string u, string p) {
        for (size_t i = 0; i < users.size(); ++i) {
            // Check username match
            if (users[i].username == u) {
                // Public users don't need password, others do
                if (users[i].role == PUBLIC || users[i].password == p) {
                    return &users[i];
                }
            }
        }
        return nullptr;
    }
    
    void addUser(const User& u) { users.push_back(u); }
};

// --------------------- Notes & Notifications ---------------------
struct Note {
    string crimeId;
    string content;
    string author;
};

class InvestigationNotes {
public:
    vector<Note> notes;
    void addNote(const Note& n) { notes.push_back(n); }
    void showNotes(const string& crimeId) {
        cout << "Investigation Notes:\n";
        for(size_t i = 0; i < notes.size(); ++i) {
            if(notes[i].crimeId == crimeId) {
                cout << "[" << notes[i].author << "]: " << notes[i].content << endl;
            }
        }
    }
};



// ---------------------Case Status Management ---------------------
struct CaseStatus {
    string crimeId;
    string status; // Open, Closed, Under Investigation
};

class CaseStatusManager {
public:
    vector<CaseStatus> statuses;
    void updateStatus(string crimeId, string status) {
        for(size_t i=0; i<statuses.size(); ++i) {
            if(statuses[i].crimeId == crimeId) {
                statuses[i].status = status;
                return;
            }
        }
        statuses.push_back({crimeId, status});
    }
    
    string getStatus(string crimeId) {
        for(size_t i=0; i<statuses.size(); ++i) {
            if(statuses[i].crimeId == crimeId) return statuses[i].status;
        }
        return "Open"; // Default
    }
};

// --------------------- City Heatmap (2D Array) ---------------------
class CityHeatmap {
    int cityGrid[5][5]; // 5x5 Grid
public:
    CityHeatmap() {
        for(int i=0; i<5; ++i)
            for(int j=0; j<5; ++j)
                cityGrid[i][j] = 0;
    }

    void buildMap(CrimeLog& log) {
        // Reset
        for(int i=0; i<5; ++i)
            for(int j=0; j<5; ++j)
                cityGrid[i][j] = 0;

        Crime* current = log.getHead();
        while(current) {

            char zone = 'A';
            if(current->region.length() >= 6) zone = current->region[5]; 

            else if(!current->region.empty()) zone = current->region[0];

            int x = (zone - 'A') % 5;
            int y = (zone - 'A') / 5;
            if(x < 0) x = 0; if(x > 4) x = 4;
            if(y < 0) y = 0; if(y > 4) y = 4;
            
            cityGrid[y][x]++;
            current = current->next;
        }
    }

    void viewHeatmap() {
        cout << "\n=== CITY CRIME HEATMAP ===\n";
        cout << "   0 1 2 3 4 (Sectors)\n";
        for(int i=0; i<5; ++i) {
            cout << i << " [";
            for(int j=0; j<5; ++j) {
                int c = cityGrid[i][j];
                if(c == 0) cout << " ";      // Safe
                else if(c < 3) cout << "!";  // Caution
                else cout << "#";            // Danger
                if(j < 4) cout << "|";
            }
            cout << "]\n";
        }
        cout << "Key: ' ' Safe, '!' Caution, '#' Danger\n";
    }
};

// --------------------- Persistence ---------------------
class PersistenceManager {
public:
    void saveCrimes(Crime* head) {
        ofstream file("crimes_data.txt");
        Crime* current = head;
        while (current) {
            file << current->id << "|" << current->type << "|" << current->region 
                 << "|" << current->date << "|" << current->description << "|" << current->assignedOfficer;
            // Link criminals
            file << "|";
            for(size_t i=0; i<current->criminalNames.size(); ++i) {
                file << current->criminalNames[i];
                if(i < current->criminalNames.size() - 1) file << ",";
            }
            // Link tips
            file << "|";
            for(size_t i=0; i<current->witnessTips.size(); ++i) {
                file << current->witnessTips[i];
                if(i < current->witnessTips.size() - 1) file << ",";
            }
            file << endl;
            current = current->next;
        }
        file.close();
    }

    void loadCrimes(CrimeLog& log, CrimeDatabase& db) {
        ifstream file("crimes_data.txt");
        if(!file.is_open()) return;
        string line;
        while (getline(file, line)) {
            if(line.empty()) continue;
            stringstream ss(line);
            string segment;
            vector<string> parts;
            while(getline(ss, segment, '|')) parts.push_back(trim(segment));
            
            if(parts.size() >= 5) {
                Crime c;
                c.id = parts[0];
                c.type = parts[1];
                c.region = parts[2];
                c.date = parts[3];
                c.description = parts[4];
                if(parts.size() >= 6) c.assignedOfficer = parts[5];
                else c.assignedOfficer = "Unassigned";

                c.next = nullptr;
                
                // Index 6: Criminal List
                if(parts.size() > 6 && !parts[6].empty()) {
                    stringstream ss2(parts[6]);
                    string name;
                    while(getline(ss2, name, ',')) c.criminalNames.push_back(name);
                }
                
                // Index 7: Witness Tips
                if(parts.size() > 7 && !parts[7].empty()) {
                    stringstream ss3(parts[7]);
                    string tip;
                    while(getline(ss3, tip, ',')) c.witnessTips.push_back(tip);
                }
                log.logCrime(c);
                db.addCrime(c);
            }
        }
        file.close();
    }
    
    void saveCriminals(CriminalDB& db) {
        ofstream file("criminals_data.txt");
        int count = db.getCount();
        for(int i=0; i<count; ++i) {
             CriminalProfile* cp = db.getProfileAt(i);
             if(cp) {
                 file << cp->id << "|" << cp->name << "|" << cp->age << "|";
                 for(size_t j=0; j<cp->crimeIds.size(); ++j) {
                     file << cp->crimeIds[j];
                     if(j < cp->crimeIds.size() - 1) file << ",";
                 }
                 file << endl;
             }
        }
        file.close();
    }
    
    void loadCriminals(CriminalDB& db) {
        ifstream file("criminals_data.txt");
        if(!file.is_open()) return;
        string line;
        while(getline(file, line)) {
            if(line.empty()) continue;
            stringstream ss(line);
            string segment;
            vector<string> parts;
            while(getline(ss, segment, '|')) parts.push_back(segment);
            
            if(parts.size() >= 3) {
                 CriminalProfile cp;
                 cp.id = parts[0];
                 cp.name = parts[1];
                
                 stringstream ageStream(parts[2]);
                 ageStream >> cp.age;

                 if(parts.size() > 3 && !parts[3].empty()) {
                    stringstream ss2(parts[3]);
                    string cid;
                    while(getline(ss2, cid, ',')) cp.crimeIds.push_back(cid);
                 }
                 db.addProfile(cp);
            }
        }
        file.close();
    }


    void saveUsers(UserManager& um) {
        ofstream file("users_data.txt");
        for(size_t i = 0; i < um.users.size(); ++i) {
            file << um.users[i].username << "|" << um.users[i].password << "|" << um.users[i].role << endl;
        }
        file.close();
    }
    
    void loadUsers(UserManager& um) {
        ifstream file("users_data.txt");
        vector<User> validLoadedUsers;

        if (file.is_open()) {
            string line;
            while (getline(file, line)) {
                if (line.empty()) continue;

                stringstream ss(line);
                string segment;
                vector<string> parts;
                
                while (getline(ss, segment, '|')) {
                

                    parts.push_back(trim(segment)); 
                }

                
                if (parts.size() == 3) {
                    string uName = parts[0];
                    string uPass = parts[1];
                    string uRoleStr = parts[2];

                    if (uName.empty()) continue; // Skip allow empty usernames

                    int roleVal = -1;
                    stringstream roleStream(uRoleStr);
                    roleStream >> roleVal;
                    if(roleStream.fail()) continue;

                    // Check if role is within valid Enum range (0=ADMIN, 1=OFFICER, 2=PUBLIC)
                    if (roleVal >= 0 && roleVal <= 2) {
                        User u;
                        u.username = uName;
                        u.password = uPass;
                        u.role = (Role)roleVal;
                        validLoadedUsers.push_back(u);
                    }
                }
            }
            file.close();
        }

        
        um.users.clear();

        
        for (size_t i = 0; i < validLoadedUsers.size(); ++i) {
            um.addUser(validLoadedUsers[i]);
        }

        bool adminExists = false;
        bool officerExists = false;
        bool publicExists = false;

        for (size_t i = 0; i < um.users.size(); ++i) {
            if (um.users[i].username == "admin") adminExists = true;
            if (um.users[i].username == "officer") officerExists = true;
            if (um.users[i].username == "public") publicExists = true;
        }

        if (!adminExists) um.addUser({"admin", "admin123", ADMIN});
        if (!officerExists) um.addUser({"officer", "officer123", OFFICER});
        if (!publicExists) um.addUser({"public", "", PUBLIC});
    }

    void saveOfficers(OfficerManager& om) {
        ofstream file("officers_data.txt");
        for(int i=0; i<om.count; ++i) {
            file << om.officers[i].id << "|" << om.officers[i].name << endl;
        }
        file.close();
    }
    
    void loadOfficers(OfficerManager& om) {
        ifstream file("officers_data.txt");
        if(!file.is_open()) return;
        string line;
        om.count = 0; // Reset
        while(getline(file, line)) {
            stringstream ss(line);
            string segment;
            vector<string> parts;
            while(getline(ss, segment, '|')) parts.push_back(segment);
            if(parts.size() >= 2) {
                Officer o;
                o.id = parts[0];
                o.name = parts[1];
                om.addOfficer(o);
            }
        }
        file.close();
    }

    void savePublicInfo(CrimeLog& log) {
        ofstream file("public_data.txt");
    
        for(size_t i=0; i<log.publicInfo.size(); ++i) {
            file << log.publicInfo[i].crimeId << "|" << log.publicInfo[i].brief << "|" << log.publicInfo[i].isPublic << endl;
        }
        file.close();
    }

    void loadPublicInfo(CrimeLog& log) {
        ifstream file("public_data.txt");
        if(!file.is_open()) return;
        string line;
        while(getline(file, line)) {
             stringstream ss(line);
             string segment;
             vector<string> parts;
             while(getline(ss, segment, '|')) parts.push_back(segment);
             if(parts.size() >= 3) {
                 bool isPublicVal = false;
                 stringstream boolStream(parts[2]);
                 boolStream >> isPublicVal;
                 log.addPublicInfo({parts[0], parts[1], isPublicVal});
             }
        }
        file.close();
    }
    void saveVictims(VictimManager& vm) {
        ofstream file("victims_data.txt");
        for(size_t i = 0; i < vm.victims.size(); ++i) {
            file << vm.victims[i].name << "|" << vm.victims[i].contact << "|" << vm.victims[i].crimeId << endl;
        }
        file.close();
    }
    
    void loadVictims(VictimManager& vm) {
        ifstream file("victims_data.txt");
        if(!file.is_open()) return;
        string line;
        while(getline(file, line)) {
             stringstream ss(line);
             string segment;
             vector<string> parts;
             while(getline(ss, segment, '|')) parts.push_back(segment);
             if(parts.size() >= 3) {
                 Victim v; v.name = parts[0]; v.contact = parts[1]; v.crimeId = parts[2];
                 vm.addVictim(v);
             }
        }
        file.close();
    }

    void saveEvidence(EvidenceManager& em) {
        ofstream file("evidence_data.txt");
        for(size_t i = 0; i < em.evidenceList.size(); ++i) {
            file << em.evidenceList[i].id << "|" << em.evidenceList[i].type << "|" << em.evidenceList[i].description << "|" << em.evidenceList[i].crimeId << endl;
        }
        file.close();
    }

    void loadEvidence(EvidenceManager& em) {
        ifstream file("evidence_data.txt");
        if(!file.is_open()) return;
        string line;
        while(getline(file, line)) {
             stringstream ss(line);
             string segment;
             vector<string> parts;
             while(getline(ss, segment, '|')) parts.push_back(segment);
             if(parts.size() >= 4) {
                 Evidence e; 
                 e.id = parts[0]; e.type = parts[1]; 
                 e.description = parts[2]; e.crimeId = parts[3];
                 em.addEvidence(e);
             }
        }
        file.close();
    }

    void saveCourtInfo(LegalCaseManager& lcm) {
        ofstream file("court_data.txt");
        for(size_t i = 0; i < lcm.courtCases.size(); ++i) {
            file << lcm.courtCases[i].crimeId << "|" << lcm.courtCases[i].firNumber << "|" << lcm.courtCases[i].courtCaseNumber << "|" << lcm.courtCases[i].verdict << endl;
        }
        file.close();
    }

    void loadCourtInfo(LegalCaseManager& lcm) {
        ifstream file("court_data.txt");
        if(!file.is_open()) return;
        string line;
        while(getline(file, line)) {
             stringstream ss(line);
             string segment;
             vector<string> parts;
             while(getline(ss, segment, '|')) parts.push_back(segment);
             if(parts.size() >= 4) {
                 CourtInfo c;
                 c.crimeId = parts[0]; c.firNumber = parts[1];
                 c.courtCaseNumber = parts[2]; c.verdict = parts[3];
                 lcm.addCourtCase(c);
             }
        }
        file.close();
    }

    void saveNotes(InvestigationNotes& in) {
        ofstream file("notes_data.txt");
        for(size_t i = 0; i < in.notes.size(); ++i) {
            file << in.notes[i].crimeId << "|" << in.notes[i].author << "|" << in.notes[i].content << endl;
        }
        file.close();
    }

    void loadNotes(InvestigationNotes& in) {
        ifstream file("notes_data.txt");
        if(!file.is_open()) return;
        string line;
        while(getline(file, line)) {
             stringstream ss(line);
             string segment;
             vector<string> parts;
             while(getline(ss, segment, '|')) parts.push_back(segment);
             if(parts.size() >= 3) {
                 Note n;
                 n.crimeId = parts[0]; n.author = parts[1]; n.content = parts[2];
                 in.addNote(n);
             }
        }
        file.close();
    }

    void saveNetwork(CriminalNetwork& cn) {
        ofstream file("network_data.txt");
        for(int i=0; i<cn.count; ++i) {
             for(int j=0; j<cn.adjCount[i]; ++j) {
                 int neighborIdx = cn.adjList[i][j];
                 if(i < neighborIdx) { 
                     file << cn.criminals[i] << "|" << cn.criminals[neighborIdx] << endl;
                 }
             }
        }
        file.close();
    }

    void loadNetwork(CriminalNetwork& cn) {
        ifstream file("network_data.txt");
        if(!file.is_open()) return;
        string line;
        while(getline(file, line)) {
            stringstream ss(line);
            string u, v;
            if(getline(ss, u, '|') && getline(ss, v)) {
                 cn.linkCriminals(u, v);
            }
        }
        file.close();
    }

    void saveStatus(CaseStatusManager& csm) {
        ofstream file("status_data.txt");
        for(size_t i=0; i<csm.statuses.size(); ++i) {
             file << csm.statuses[i].crimeId << "|" << csm.statuses[i].status << endl;
        }
        file.close();
    }

    void loadStatus(CaseStatusManager& csm) {
         ifstream file("status_data.txt");
         if(!file.is_open()) return;
         string line;
         csm.statuses.clear();
         while(getline(file, line)) {
             stringstream ss(line);
             string id, st;
             if(getline(ss, id, '|') && getline(ss, st)) {
                 CaseStatus cs; 
                 cs.crimeId = id; cs.status = st;
                 csm.statuses.push_back(cs);
             }
         }
         file.close();
    }

    void saveWitnesses(WitnessManager& wm) {
         ofstream file("witness_data.txt");
         for(int i=0; i<wm.count; ++i) {
             file << wm.witnesses[i].name << "|" << wm.witnesses[i].crimeId << "|" << wm.witnesses[i].statement << endl;
         }
         file.close();
    }

    void loadWitnesses(WitnessManager& wm) {
         ifstream file("witness_data.txt");
         if(!file.is_open()) return;
         string line;
         wm.count = 0;
         while(getline(file, line)) {
             stringstream ss(line);
             string segment;
             vector<string> parts;
             while(getline(ss, segment, '|')) parts.push_back(segment);
             if(parts.size() >= 3) {
                 Witness w;
                 w.name = parts[0];
                 w.crimeId = parts[1];
                 w.statement = parts[2];
                 wm.addWitness(w);
             }
         }
         file.close();
    }

    void saveWatchlist(Watchlist& wl) {
         ofstream file("watchlist_data.txt");
         for(int i=0; i<wl.count; ++i) {
             file << wl.suspects[i].name << "|";
             for(size_t j=0; j<wl.suspects[i].crimeIds.size(); ++j) {
                 file << wl.suspects[i].crimeIds[j];
                 if(j < wl.suspects[i].crimeIds.size()-1) file << ",";
             }
             file << endl;
         }
         file.close();
    }

    void loadWatchlist(Watchlist& wl) {
         ifstream file("watchlist_data.txt");
         if(!file.is_open()) return;
         string line;
         while(getline(file, line)) {
             stringstream ss(line);
             string name, crimes;
             if(getline(ss, name, '|') && getline(ss, crimes)) {
                 wl.addSuspect(name); // Add name
                 // Link crimes
                 stringstream ss2(crimes);
                 string cid;
                 while(getline(ss2, cid, ',')) {
                     
                     wl.addSuspect(name, cid);
                 }
             } else if (!name.empty()) {
                  // Case where name exists but no crimes
                  wl.addSuspect(name);
             }
         }
         file.close();
         file.close();
    }

    void savePriority(CasePriority& cp) {
         ofstream file("priority_data.txt");
         vector<CaseInfo> cases = cp.getCases();
         for(size_t i=0; i<cases.size(); ++i) {
             file << cases[i].caseId << "|" << cases[i].severity << endl;
         }
         file.close();
    }

    void loadPriority(CasePriority& cp) {
         ifstream file("priority_data.txt");
         if(!file.is_open()) return;
         string line;
         while(getline(file, line)) {
             stringstream ss(line);
             string id, sevStr;
             if(getline(ss, id, '|') && getline(ss, sevStr)) {
                     CaseInfo c; c.caseId = id; 
                     stringstream sevStream(sevStr);
                     sevStream >> c.severity;
                     if(!sevStream.fail()) cp.addCase(c);
             }
         }
         file.close();
    }
};

// Helper for safe integer input
int getSafeInt(const string& prompt, int min, int max) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            if (value >= min && value <= max) {
                cin.ignore(1000, '\n'); // Clear buffer
                return value;
            } else {
                cout << "Invalid input. Please enter a number between " << min << " and " << max << ".\n";
            }
        } else {
            cout << "Invalid input. Please enter a valid number.\n";
            cin.clear();
            cin.ignore(1000, '\n');
        }
    }
}

string getValidID(const string& prompt, const string& prefix) {
    string id;
    while(true) {
        cout << prompt << " (Format " << prefix << "...): ";
        getline(cin, id);
        id = trim(id); // Clean input
        if(id.length() > prefix.length() && id.substr(0, prefix.length()) == prefix) {
             return id;
        }
        cout << "Invalid Format! ID must start with '" << prefix << "'\n";
    }
}

string getValidString(const string& prompt) {
    string input;
    while (true) {
        cout << prompt << ": ";
        getline(cin, input);
        input = trim(input);
        if (!input.empty()) return input;
        cout << "Input cannot be empty. Please try again.\n";
    }
}

string getValidDate(const string& prompt) {
    string input;
    while (true) {
        cout << prompt << " (YYYY-MM-DD): ";
        getline(cin, input);
        input = trim(input);
        if (input.length() >= 8) return input; // Basic length check
        cout << "Invalid date format. Please use YYYY-MM-DD.\n";
    }
}

string getValidContact(const string& prompt) {
    string input;
    while(true) {
        cout << prompt << ": ";
        getline(cin, input);
        input = trim(input);
        
        // Basic Phone Validation: At least 10 chars, allowed: digits, +, -, space
        bool isValid = true;
        if(input.length() < 10) isValid = false;
        else {
            for(size_t i=0; i<input.length(); ++i) {
                char c = input[i];
                if(!isdigit(c) && c != '+' && c != '-' && c != ' ') {
                    isValid = false; 
                    break;
                }
            }
        }
        
        if (isValid) return input;
        cout << "Invalid Contact! Enter at least 10 characters (digits, +, -).\n";
    }
}

// --------------------- MAIN ---------------------


int main() {
    //Initialize Managers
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
    UserManager userManager;
    OfficerManager officerManager;
    VictimManager victimManager;
    EvidenceManager evidenceManager;
    LegalCaseManager legalManager;
    InvestigationNotes notesManager;
    CaseStatusManager statusManager;
    PersistenceManager pm;

    // Load Data
    cout << "Loading system data...\n";
    pm.loadCrimes(log, db);
    pm.loadCriminals(criminalDB);
    pm.loadUsers(userManager);
    pm.loadOfficers(officerManager);
    pm.loadVictims(victimManager);
    pm.loadEvidence(evidenceManager);
    pm.loadCourtInfo(legalManager);
    pm.loadNotes(notesManager);
    pm.loadNetwork(network);
    pm.loadStatus(statusManager);
    pm.loadWitnesses(wm);
    pm.loadWitnesses(wm);
    pm.loadPublicInfo(log); 
    pm.loadWatchlist(watchlist); 
    pm.loadPriority(priority); 

    
    
    if(log.getHead() == nullptr) {
        Crime c1 = {"C001", "Theft", "Zone A", "2025-06-10", "Shoplifting", "Unassigned", {}, {}, nullptr};
        Crime c2 = {"C002", "Robbery", "Zone B", "2025-06-11", "Bank heist", "Unassigned", {}, {}, nullptr};
        log.logCrime(c1); db.addCrime(c1);
        log.logCrime(c2); db.addCrime(c2);
        log.addPublicInfo({"C001", "Shoplifting at mall", true});
        log.addPublicInfo({"C002", "Bank robbery downtown", true});
    }

    User* currentUser = nullptr;

    // MAIN LOOP
    while (true) {
        // Login Loop
        if (currentUser == nullptr) {
            cout << "\n============================================\n";
            cout << "      CRIME MANAGEMENT SYSTEM LOGIN\n";
            cout << "============================================\n";
            cout << "Enter username (admin, officer or public): ";
            string u; 
            getline(cin, u);
            u = trim(u); 
            
            string p = "";
            if (u != "public") {
                cout << "Enter password: ";
                getline(cin, p);
                p = trim(p); 
            }
            
            currentUser = userManager.login(u, p);
            if (!currentUser) {
                cout << "Invalid credentials! Please try again.\n";
            } else {
                cout << "\nLogin Successful! Verified as ";
                if(currentUser->role == ADMIN) cout << "ADMIN";
                else if(currentUser->role == OFFICER) cout << "OFFICER";
                else cout << "PUBLIC";
                cout << endl;
            }
            continue;
        }

        // Menu
        cout << "\n=== CRIME MANAGEMENT SYSTEM MENU (" << currentUser->username << ") ===\n";
        cout << "--- General ---\n";
        cout << "1. Log New Crime\n";
        cout << "2. Display All Crimes\n";
        cout << "3. Search Crime by Region\n";
        cout << "4. Search Crime by Type\n";
        cout << "--- Criminals & Suspects ---\n";
        cout << "5. Create/Update Criminal Profile\n";
        cout << "6. View Criminal Profile\n";
        cout << "10. Add Criminal to Network\n";
        cout << "11. Link Two Criminals\n";
        cout << "12. Show Network Connections\n";
        cout << "15. Calculate Risk Level\n";
        cout << "16. Suspect Watchlist Add\n";
        cout << "17. Show Watchlist\n";
        cout << "20. Associate Criminal with Crime\n";
        cout << "--- Investigation & Tips ---\n";
        cout << "8. Add Case to Priority Queue\n";
        cout << "9. Handle Next Priority Case\n";
        cout << "13. Add Witness Statement\n";
        cout << "14. List Witness Statements\n";
        cout << "18. Submit Public Tip\n";
        cout << "19. View Public Information\n";
        cout << "21. Admin Add New Officer\n";
        cout << "22. Add Victim Details\n";
        cout << "23. Add Evidence to Crime\n";
        cout << "24. Add Legal/Court Info\n";
        cout << "25. Add Investigation Note\n";
        cout << "26. View Investigation Notes\n";
        cout << "27. Update Case Status\n";
        cout << "29. Generate Reports\n";
        cout << "30. Find Criminal Connection \n";
        cout << "31. View City Heatmap \n";
        cout << "32. Add Public Alert\n";
        cout << "33. View Case Status\n";
        cout << "34. Assign Officer to Case\n";
        cout << "35. View Case Details\n";
        cout << "--- System ---\n";
        cout << "7. Undo Last Action\n";
        cout << "99. Logout\n";
        cout << "0. Save Data & Exit\n";
        
        int choice = getSafeInt("Enter your choice: ", 0, 99);

        if (choice == 0) {
            pm.saveCrimes(log.getHead());
            pm.saveCriminals(criminalDB);
            pm.saveUsers(userManager);
            pm.saveOfficers(officerManager);
            pm.saveVictims(victimManager);
            pm.saveEvidence(evidenceManager);
            pm.saveCourtInfo(legalManager);
            pm.saveNotes(notesManager);
            pm.saveNetwork(network);
            pm.saveStatus(statusManager);
            pm.saveWitnesses(wm);
            pm.savePublicInfo(log); 
            pm.saveWatchlist(watchlist);
            pm.savePriority(priority); 
            cout << "System data saved. Exiting application.\n";
            break;
        }
        
        if (choice == 99) {
            currentUser = nullptr;
            cout << "Logged out.\n";
            continue;
        }
        
 

        // Public restriction check
        if (currentUser->role == PUBLIC) {
            if (choice != 18 && choice != 19 && choice != 99 && choice != 0) {
                cout << "Access Denied: Public users can only Submit Tips and View Public Info.\n";
                continue;
            }
        }

        switch (choice) {
            case 1: { 
                Crime c;
                while(true) {
                     c.id = getValidID("ID", "CR");
                     if(log.findCrime(c.id)) cout << "Error: Crime ID already exists!\n";
                     else break;
                }
                c.type = getValidString("Type");
                c.region = getValidString("Region");
                c.date = getValidDate("Date");
                c.description = getValidString("Desc");
                c.next = nullptr;
                log.logCrime(c);
                db.addCrime(c);
                undo.pushAction("Logged crime ID " + c.id);
                
                cout << "Add public info? (y/n): ";
                string ansStr; getline(cin, ansStr);
                if(!ansStr.empty() && (ansStr[0]=='y' || ansStr[0]=='Y')) {
                    PublicInfo info; info.crimeId = c.id;
                    cout << "Brief: "; getline(cin, info.brief);
                    info.isPublic = true;
                    log.addPublicInfo(info);
                }
                break;
            }
            case 2: log.displayCrimes(); break;
            case 3: {
                cout << "Enter region (e.g. Zone A): "; string r; getline(cin, r);
                db.searchByRegion(trim(r));
                break;
            }
            case 4: {
                cout << "Enter type (e.g. Theft): "; string t; getline(cin, t);
                db.searchByType(trim(t));
                break;
            }
            case 5: { 
                CriminalProfile cp;
                cp.id = getValidID("ID", "CRIM");
                cp.name = getValidString("Name");
                cp.age = getSafeInt("Age: ", 0, 150);
                
                CriminalProfile* ex = criminalDB.findProfile(cp.id);
                if (ex) *ex = cp;
                else criminalDB.addProfile(cp);
                
                undo.pushAction("Updated/Added Profile " + cp.id);
                break;
            }
            case 6: {
                string id = getValidString("Criminal ID");
                criminalDB.viewProfile(id);
                break;
            }
            case 7: undo.undo(); break;
            case 8: {
                CaseInfo ci;
                ci.caseId = getValidID("Case ID", "CR");
                ci.severity = getSafeInt("Severity (1-10): ", 1, 10);
                priority.addCase(ci);
                undo.pushAction("Added Case Priority " + ci.caseId);
                break;
            }
            case 9: priority.handleNext(); break;
            case 10: {
                string id = getValidString("Criminal ID");
                network.addCriminal(id);
                undo.pushAction("Added criminal to network");
                break;
            }
            case 11: {
                string a = getValidID("Criminal 1 ID", "CRIM");
                string b = getValidID("Criminal 2 ID", "CRIM");
                network.linkCriminals(a, b);
                break;
            }
            case 12: {
                 string id = getValidID("Criminal ID", "CRIM");
                 network.showConnections(id);
                 break;
            }
            case 13: {
                Witness w;
                w.name = getValidString("Name");
                w.statement = getValidString("Statement");
                w.crimeId = getValidID("Crime ID", "CR");
                wm.addWitness(w);
                if(!w.crimeId.empty()) {
                    Crime* c = log.findCrime(w.crimeId);
                    if(c) c->witnessTips.push_back(w.statement);
                }
                undo.pushAction("Added witness");
                break;
            }
            case 14: wm.listWitnesses(); break;
            case 15: {
                string id = getValidID("Criminal ID", "CRIM");
                CriminalProfile* p = criminalDB.findProfile(id);
                if(p) cout << "Risk: " << rc.calculateRisk(p->crimeIds) << endl;
                else cout << "Not found.\n";
                break;
            }
            case 16: {
                string s = getValidString("Suspect Name");
                string cid = getValidID("Crime ID", "CR");
                watchlist.addSuspect(s, cid);
                undo.pushAction("Added to watchlist " + s);
                break;
            }
            case 17: watchlist.showWatchlist(); break;
            case 18: {
                string t = getValidString("Tip Content");
                string cid = getValidID("Crime ID", "CR");
                tipbox.submitTip(t, cid);
                if(!cid.empty()) {
                    Crime* c = log.findCrime(cid);
                    if(c) c->witnessTips.push_back(t); // Also add to crime tips
                }
                cout << "Tip submitted successfully.\n";
                break;
            }
            case 19: log.displayPublicInfo(); break;
            case 20: {
                string cid = getValidID("Crime ID", "CR");
                string crid = getValidID("Criminal ID", "CRIM");
                Crime* c = log.findCrime(cid);
                if(c) {
                    c->criminalNames.push_back(crid);
                    CriminalProfile* p = criminalDB.findProfile(crid);
                    if(p) p->crimeIds.push_back(cid);
                    else {
                        // Create brief profile
                        CriminalProfile np; np.id = crid; np.name = "Unknown"; np.age = 0;
                        np.crimeIds.push_back(cid);
                        criminalDB.addProfile(np);
                    }
                    cout << "Linked.\n";
                } else cout << "Crime not found.\n";
                break;
            }
            case 21: { // Add Officer
                if(currentUser->role != ADMIN) {
                    cout << "Permission Denied: Admin Only.\n"; break;
                }
                Officer o;
                while(true) {
                    o.id = getValidID("New Officer ID", "OFF");
                    if(officerManager.findOfficer(o.id)) cout << "Error: Officer ID already exists!\n";
                    else break;
                }
                o.name = getValidString("Name");
                officerManager.addOfficer(o);
                
                User u; 
                u.username = o.id; 
                u.password = "pass123"; 
                u.role = OFFICER;
                userManager.addUser(u);
                
                cout << "Officer added. Default Login -> User: " << o.id << ", Pass: pass123\n";
                undo.pushAction("Added Officer " + o.id);
                break;
            }
            case 22: { // Add Victim
                Victim v;
                v.name = getValidString("Victim Name");
                v.contact = getValidContact("Contact (Phone)");
                v.crimeId = getValidID("Crime ID", "CR");
                victimManager.addVictim(v);
                cout << "Victim recorded.\n";
                break;
            }
            case 23: { // Add Evidence
                Evidence e;
                e.id = getValidID("Evidence ID", "EV");
                cout << "Select Evidence Type (0=Physical, 1=Forensic, 2=Digital, 3=Video, 4=Document, 5=Chemical, 6=Other): ";
                int eChoice = getSafeInt("Choice (0-6): ", 0, 6);
                string types[] = {"Physical", "Forensic", "Digital", "Video", "Document", "Chemical", "Other"};
                e.type = types[eChoice];
                e.description = getValidString("Desc");
                e.crimeId = getValidID("Crime ID", "CR");
                evidenceManager.addEvidence(e);
                cout << "Evidence recorded.\n";
                break;
            }
            case 24: { // Legal Info
                CourtInfo ci;
                ci.crimeId = getValidID("Crime ID", "CR");
                ci.firNumber = getValidID("FIR No", "FIR");
                ci.courtCaseNumber = getValidID("Court Case No", "CASENO");
                
                cout << "Select Verdict (0=Pending, 1=Guilty, 2=Not Guilty, 3=Dismissed): ";
                int vChoice = getSafeInt("Choice (0-3): ", 0, 3);
                if(vChoice == 0) ci.verdict = "Pending";
                else if(vChoice == 1) ci.verdict = "Guilty";
                else if(vChoice == 2) ci.verdict = "Not Guilty";
                else ci.verdict = "Dismissed";

                legalManager.addCourtCase(ci);
                cout << "Legal info added.\n";
                break;
            }
            case 25: { // Add Note
                Note n;
                n.crimeId = getValidID("Crime ID", "CR");
                n.content = getValidString("Note Content");
                n.author = currentUser->username;
                notesManager.addNote(n);
                cout << "Note added.\n";
                break;
            }
            case 26: { // View Notes
                string id = getValidID("Crime ID", "CR");
                notesManager.showNotes(id);
                break;
            }
            case 27: { // Update Status
                string id = getValidID("Crime ID", "CR");
                cout << "Select Status (1=Open, 0=Closed, 2=Under Investigation): ";
                int sVal;
                if(cin >> sVal) {
                    cin.ignore(1000, '\n');
                    string st;
                    if(sVal == 1) st = "Open";
                    else if(sVal == 0) st = "Closed";
                    else if(sVal == 2) st = "Under Investigation";
                    else st = "Open"; // Default
                    
                    statusManager.updateStatus(id, st);
                    cout << "Status updated to: " << st << endl;
                } else {
                    cout << "Invalid input.\n";
                    cin.clear(); cin.ignore(1000, '\n');
                }
                break;
            }
            case 29: { // Reports
                cout << "\n=== CRIME SYSTEM REPORT ===\n";
                // Count Crimes
                int crimeCount = 0;
                Crime* temp = log.getHead();
                while(temp != nullptr) {
                    crimeCount++;
                    temp = temp->next;
                }
                cout << "Total Crimes Recorded: " << crimeCount << endl;
                cout << "Total Criminals profiled: " << criminalDB.getCount() << endl;
                cout << "Active Officers: " << officerManager.count << endl;
                cout << "Witnesses Interviewed: " << wm.count << endl;
                cout << "=============================\n";
                break;
            }
            case 30: { // BFS
                 string u, v;
                 u = getValidID("Enter Criminal 1 ID", "CRIM");
                 v = getValidID("Enter Criminal 2 ID", "CRIM");
                 network.findConnection(u, v);
                 break;
            }
            case 31: { // Heatmap
                 CityHeatmap heatmap;
                 heatmap.buildMap(log);
                 heatmap.viewHeatmap();
                 break;
            }
            case 32: { // Add Public Alert
                 if(currentUser->role == PUBLIC) { cout << "Access Denied.\n"; break; }
                 string cid, brief;
                 cid = getValidID("Crime ID", "CR");
                 brief = getValidString("Alert Message");
                 log.addPublicInfo({cid, brief, true});
                 cout << "Public Alert Published.\n";
                 break;
            }
            case 33: { // View Case Status
                 string cid;
                 cid = getValidID("Enter Crime ID to check status", "CR");
                 cout << "Current Status: " << statusManager.getStatus(cid) << endl;
                 break;
            }
            case 34: { // Assign Officer
                 if(currentUser->role != ADMIN) { cout << "Access Denied: Admin Only.\n"; break; }
                 string cid = getValidID("Crime ID", "CR");
                 Crime* c = log.findCrime(cid);
                 if(!c) { cout << "Crime not found.\n"; break; }
                 
                 cout << "\n--- Available Officers ---\n";
                 officerManager.listOfficers();
                 cout << "--------------------------\n";

                 string oid = getValidID("Officer ID", "OFF");
                 if(!officerManager.findOfficer(oid)) { cout << "Officer not found.\n"; break; }
                 
                 c->assignedOfficer = oid;
                 cout << "Officer " << oid << " assigned to case " << cid << ".\n";
                 undo.pushAction("Assigned Officer " + oid + " to " + cid);
                 break;
            }
            case 35: { // View Case Details
                 string cid = getValidID("Crime ID", "CR");
                 Crime* c = log.findCrime(cid);
                 if(!c) { cout << "Crime not found.\n"; break; }
                 
                 cout << "\n=== CASE DETAILS: " << c->id << " ===\n";
                 cout << "Type: " << c->type << "\nRegion: " << c->region << "\nDate: " << c->date << endl;
                 cout << "Description: " << c->description << endl;
                 cout << "Assigned Officer: " << c->assignedOfficer << endl;
                 
                 cout << "\n--- VICTIMS ---\n";
                 victimManager.showVictimsForCrime(cid);
                 
                 cout << "\n--- EVIDENCE ---\n";
                 evidenceManager.showEvidenceForCrime(cid);
                 
                 cout << "\n--- LEGAL INFO ---\n";
                 legalManager.showLegalInfo(cid);

                 cout << "\n--- INVESTIGATION NOTES ---\n";
                 notesManager.showNotes(cid);
                 
                 cout << "\n--- WITNESS TIPS ---\n";
                 for(const string& tip : c->witnessTips) cout << "- " << tip << endl;
                 
                 cout << "=================================\n";
                 break;
            }
            default: cout << "Invalid Option.\n";
        }
    }
    return 0;
}