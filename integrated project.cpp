#include <iostream>
#include <fstream>
using namespace std;
struct Flight {
    int id;
    char source[30];
    char destination[30];
    char airline[30];
    char departure[10];
    char arrival[10];
    double duration;
    int price;
    char status[20];
    int delay;
    int priority;
};

struct Node {
    Flight f;
    Node* left;
    Node* right;
};

struct Heap {
    Flight a[100];
    int size;
};

struct Airport {
    char name[30];
};

struct Edge {
    int from;
    int to;
    int flightID;
};

struct Graph {
    Airport airports[100];
    Edge edges[100];
    int airportCount;
    int edgeCount;
};

bool sameText(const char a[], const char b[]) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) return false;
        i++;
    }
    return a[i] == b[i];
}

int timeMinutes(char t[]) {
    int h = (t[0] - '0') * 10 + (t[1] - '0');
    int m = (t[3] - '0') * 10 + (t[4] - '0');
    return h * 60 + m;
}

void printTime(int n) {
    n = n % 1440;
    int h = n / 60;
    int m = n % 60;
    if (h < 10) cout << '0';
    cout << h << ':';
    if (m < 10) cout << '0';
    cout << m;
}

int getPriority(Flight f) {
    if (sameText(f.status, "Emergency")) return 300 + f.delay;
    if (sameText(f.status, "Delayed")) return 200 + f.delay;
    return 100;
}

bool better(Flight a, Flight b) {
    if (a.priority != b.priority) return a.priority > b.priority;
    if (timeMinutes(a.departure) != timeMinutes(b.departure))
        return timeMinutes(a.departure) < timeMinutes(b.departure);
    return a.id < b.id;
}

void showFlight(Flight f) {
    cout << "\nFlight ID: " << f.id;
    cout << "\nSource: " << f.source;
    cout << "\nDestination: " << f.destination;
    cout << "\nAirline: " << f.airline;
    cout << "\nDeparture: " << f.departure;
    cout << "\nArrival: " << f.arrival;
    cout << "\nDuration: " << f.duration;
    cout << "\nTicket Price: " << f.price;
    cout << "\nStatus: " << f.status;
    cout << "\nDelay: " << f.delay;
    cout << "\nPriority: " << f.priority << "\n";
}

Node* searchBST(Node* root, int id) {
    if (root == NULL) return NULL;
    if (root->f.id == id) return root;
    if (id < root->f.id) return searchBST(root->left, id);
    return searchBST(root->right, id);
}

Node* insertBST(Node* root, Flight f) {
    if (root == NULL) {
        Node* n = new Node;
        n->f = f;
        n->left = NULL;
        n->right = NULL;
        return n;
    }
    if (f.id < root->f.id) root->left = insertBST(root->left, f);
    else if (f.id > root->f.id) root->right = insertBST(root->right, f);
    return root;
}

Node* smallest(Node* root) {
    while (root->left != NULL) root = root->left;
    return root;
}

Node* deleteBST(Node* root, int id) {
    if (root == NULL) return NULL;
    if (id < root->f.id) root->left = deleteBST(root->left, id);
    else if (id > root->f.id) root->right = deleteBST(root->right, id);
    else {
        if (root->left == NULL) {
            Node* temp = root->right;
            delete root;
            return temp;
        }
        if (root->right == NULL) {
            Node* temp = root->left;
            delete root;
            return temp;
        }
        Node* temp = smallest(root->right);
        root->f = temp->f;
        root->right = deleteBST(root->right, temp->f.id);
    }
    return root;
}

void displayBST(Node* root) {
    if (root == NULL) return;
    displayBST(root->left);
    showFlight(root->f);
    displayBST(root->right);
}

int countBST(Node* root) {
    if (root == NULL) return 0;
    return 1 + countBST(root->left) + countBST(root->right);
}

void showETA(Node* root) {
    if (root == NULL) return;
    showETA(root->left);
    int eta = (timeMinutes(root->f.departure) + (int)(root->f.duration * 60 + 0.5)) % 1440;
    int arrival = timeMinutes(root->f.arrival);
    cout << "\nFlight " << root->f.id << " ETA: ";
    printTime(eta);
    if (eta == arrival) cout << " On-Time\n";
    else if (eta < arrival) cout << " Early\n";
    else cout << " Delayed\n";
    showETA(root->right);
}

void addFlight(Node*& root) {
    Flight f;
    cout << "Flight ID: "; cin >> f.id;
    if (searchBST(root, f.id) != NULL) {
        cout << "This ID already exists.\n";
        return;
    }
    cout << "Source: "; cin >> f.source;
    cout << "Destination: "; cin >> f.destination;
    cout << "Airline: "; cin >> f.airline;
    cout << "Departure (HH:MM): "; cin >> f.departure;
    cout << "Arrival (HH:MM): "; cin >> f.arrival;
    int mins = timeMinutes(f.arrival) - timeMinutes(f.departure);
    if (mins < 0) mins += 1440;
    f.duration = mins / 60.0;
    cout << "Duration is " << f.duration << " hours.\n";
    cout << "Ticket price: "; cin >> f.price;
    cout << "Status (Scheduled/Delayed): "; cin >> f.status;
    if (sameText(f.status, "Scheduled")) f.delay = 0;
    else if (sameText(f.status, "Delayed")) {
        cout << "Delay minutes (1-99): "; cin >> f.delay;
        if (f.delay < 1 || f.delay > 99) {
            cout << "Invalid delay.\n";
            return;
        }
    }
    else {
        cout << "Invalid status.\n";
        return;
    }
    f.priority = getPriority(f);
    root = insertBST(root, f);
    cout << "Flight added to BST. ";
}

int findHeap(Heap& h, int id) {
    for (int i = 0; i < h.size; i++)
        if (h.a[i].id == id) return i;
    return -1;
}

void swapFlight(Flight& a, Flight& b) {
    Flight temp = a;
    a = b;
    b = temp;
}

void upHeap(Heap& h, int i) {
    while (i > 0) {
        int p = (i - 1) / 2;
        if (better(h.a[i], h.a[p])) {
            swapFlight(h.a[i], h.a[p]);
            i = p;
        }
        else break;
    }
}

void downHeap(Heap& h, int i) {
    while (true) {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int best = i;
        if (left < h.size && better(h.a[left], h.a[best])) best = left;
        if (right < h.size && better(h.a[right], h.a[best])) best = right;
        if (best == i) break;
        swapFlight(h.a[i], h.a[best]);
        i = best;
    }
}

void addHeap(Heap& h, Flight f) {
    if (h.size == 100 || findHeap(h, f.id) != -1) return;
    f.priority = getPriority(f);
    h.a[h.size] = f;
    upHeap(h, h.size);
    h.size++;
}

void removeHeap(Heap& h, int id) {
    int i = findHeap(h, id);
    if (i == -1) return;

    h.a[i] = h.a[h.size - 1];
    h.size--;

    if (i < h.size) {
        if (i > 0 && better(h.a[i], h.a[(i - 1) / 2]))
            upHeap(h, i);
        else
            downHeap(h, i);
    }
}

void updateHeap(Heap& h, Flight f) {
    int i = findHeap(h, f.id);
    if (i == -1) return;
    h.a[i] = f;
    h.a[i].priority = getPriority(f);
    upHeap(h, i);
    downHeap(h, i);
}

void registerFlight(Node* root, Heap& h) {
    int id;
    cout << "Flight ID to register: "; cin >> id;
    Node* n = searchBST(root, id);
    if (n == NULL) {
        cout << "Flight does not exist in BST.\n";
        return;
    }
    if (findHeap(h, id) != -1) {
        cout << "Flight is already waiting.\n";
        return;
    }
    addHeap(h, n->f);
    cout << "Flight registered in runway queue.\n";
}

void viewNext(Heap& h) {
    if (h.size == 0) {
        cout << "No flights waiting.\n";
        return;
    }
    cout << "Next flight:";
    showFlight(h.a[0]);
}

void clearNext(Heap& h) {
    if (h.size == 0) {
        cout << "No flights waiting.\n";
        return;
    }
    cout << "Flight " << h.a[0].id << " has taken off.\n";
    removeHeap(h, h.a[0].id);
}

// Clear a selected flight from the heap. Its BST record is kept,
// so the flight can be registered again later using Option 7.
void clearFlightByID(Heap& h) {
    int id;
    cout << "Enter Flight ID to clear: ";
    cin >> id;

    int position = findHeap(h, id);
    if (position == -1) {
        cout << "Flight is not waiting in the runway queue.\n";
        return;
    }

    removeHeap(h, id);
    cout << "Flight " << id << " has taken off and was removed from the heap.\n";
}

void declareEmergency(Node* root, Heap& h) {
    int id;
    cout << "Flight ID: "; cin >> id;
    Node* n = searchBST(root, id);
    if (n == NULL || findHeap(h, id) == -1) {
        cout << "Flight is not waiting in the queue.\n";
        return;
    }
    if (sameText(n->f.status, "Emergency")) {
        cout << "This flight is already an Emergency.\n";
        return;
    }
    for (int i = 0; i < h.size; i++) {
        if (h.a[i].id == id) {
            n->f.status[0] = 'E'; n->f.status[1] = 'm'; n->f.status[2] = 'e';
            n->f.status[3] = 'r'; n->f.status[4] = 'g'; n->f.status[5] = 'e';
            n->f.status[6] = 'n'; n->f.status[7] = 'c'; n->f.status[8] = 'y'; n->f.status[9] = '\0';
            h.a[i].status[0] = 'E'; h.a[i].status[1] = 'm'; h.a[i].status[2] = 'e';
            h.a[i].status[3] = 'r'; h.a[i].status[4] = 'g'; h.a[i].status[5] = 'e';
            h.a[i].status[6] = 'n'; h.a[i].status[7] = 'c'; h.a[i].status[8] = 'y'; h.a[i].status[9] = '\0';
            n->f.priority = getPriority(n->f);
            h.a[i].priority = getPriority(h.a[i]);
            break;
        }
    }
    for (int i = h.size / 2; i >= 0; i--) downHeap(h, i);
    cout << "Emergency declared.\n";
}

void reportDelay(Node* root, Heap& h) {
    int id, mins;
    cout << "Flight ID: "; cin >> id;
    Node* n = searchBST(root, id);
    if (n == NULL || findHeap(h, id) == -1) {
        cout << "Flight is not waiting in the queue.\n";
        return;
    }
    cout << "Additional delay minutes: "; cin >> mins;
    if (mins < 1 || n->f.delay + mins > 99) {
        cout << "Delay must be at least 1 and total delay cannot exceed 99.\n";
        return;
    }
    n->f.delay += mins;
    if (sameText(n->f.status, "Scheduled")) {
        n->f.status[0] = 'D'; n->f.status[1] = 'e'; n->f.status[2] = 'l';
        n->f.status[3] = 'a'; n->f.status[4] = 'y'; n->f.status[5] = 'e';
        n->f.status[6] = 'd'; n->f.status[7] = '\0';
    }
    int i = findHeap(h, id);
    h.a[i] = n->f;
    h.a[i].priority = getPriority(h.a[i]);
    n->f.priority = h.a[i].priority;
    for (int j = h.size / 2; j >= 0; j--) downHeap(h, j);
    cout << "Delay updated. New priority: " << n->f.priority << "\n";
}

void displayBoard(Heap h) {
    if (h.size == 0) {
        cout << "No flights waiting.\n";
        return;
    }
    int pos = 1;
    while (h.size > 0) {
        cout << "\nPosition " << pos << ": ";
        cout << "Flight " << h.a[0].id << " | " << h.a[0].destination
            << " | " << h.a[0].airline << " | " << h.a[0].status
            << " | Score " << h.a[0].priority << "\n";
        removeHeap(h, h.a[0].id);
        pos++;
    }
}

int findAirport(Graph& g, char name[]) {
    for (int i = 0; i < g.airportCount; i++)
        if (sameText(g.airports[i].name, name)) return i;
    return -1;
}

int addAirport(Graph& g, char name[]) {
    int old = findAirport(g, name);
    if (old != -1) return old;
    int i = g.airportCount;
    int j = 0;
    while (name[j] != '\0') { g.airports[i].name[j] = name[j]; j++; }
    g.airports[i].name[j] = '\0';
    g.airportCount++;
    return i;
}

void buildGraph(Graph& g, Heap& h) {
    g.airportCount = 0;
    g.edgeCount = 0;
    for (int i = 0; i < h.size; i++) {
        int a = addAirport(g, h.a[i].source);
        int b = addAirport(g, h.a[i].destination);
        g.edges[g.edgeCount].from = a;
        g.edges[g.edgeCount].to = b;
        g.edges[g.edgeCount].flightID = h.a[i].id;
        g.edgeCount++;
    }

    for (int i = 0; i < g.edgeCount; i++) {
        for (int j = i + 1; j < g.edgeCount; j++) {
            if (g.edges[i].flightID > g.edges[j].flightID) {
                Edge t = g.edges[i];
                g.edges[i] = g.edges[j];
                g.edges[j] = t;
            }
        }
    }
}

Flight getFlight(Node* root, int id) {
    Node* n = searchBST(root, id);
    Flight f;
    if (n != NULL) return n->f;
    f.id = -1;
    return f;
}

void displayNetwork(Graph& g, Node* root) {
    cout << "\nAIRPORT NETWORK\n";
    for (int i = 0; i < g.airportCount; i++) {
        cout << g.airports[i].name << ":\n";
        for (int j = 0; j < g.edgeCount; j++) {
            if (g.edges[j].from == i) {
                Flight f = getFlight(root, g.edges[j].flightID);
                cout << "  Flight " << f.id << " -> " << g.airports[g.edges[j].to].name << "\n";
            }
        }
    }
}

void reachable(Graph& g) {
    char source[30];
    cout << "Starting airport: "; cin >> source;
    int s = findAirport(g, source);
    if (s == -1) { cout << "Airport not found.\n"; return; }
    bool seen[100] = { false };
    int q[100], front = 0, back = 0;
    q[back++] = s; seen[s] = true;
    while (front < back) {
        int u = q[front++];
        for (int i = 0; i < g.edgeCount; i++) {
            if (g.edges[i].from == u && !seen[g.edges[i].to]) {
                seen[g.edges[i].to] = true;
                q[back++] = g.edges[i].to;
            }
        }
    }
    cout << "Reachable airports: ";
    for (int i = 0; i < back; i++) if (q[i] != s) cout << g.airports[q[i]].name << " ";
    cout << "\n";
}

void fewestRoute(Graph& g, Node* root) {
    char source[30], destination[30];
    cout << "Source airport: "; cin >> source;
    cout << "Destination airport: "; cin >> destination;
    int s = findAirport(g, source), d = findAirport(g, destination);
    if (s == -1 || d == -1) { cout << "Airport not found.\n"; return; }
    int parent[100], distance[100], parentFlight[100];
    for (int i = 0; i < 100; i++) { parent[i] = -1; distance[i] = -1; parentFlight[i] = -1; }
    int q[100], front = 0, back = 0;
    q[back++] = s; distance[s] = 0;
    while (front < back) {
        int u = q[front++];
        for (int i = 0; i < g.edgeCount; i++) {
            int v = g.edges[i].to;
            if (g.edges[i].from == u && distance[v] == -1) {
                distance[v] = distance[u] + 1;
                parent[v] = u;
                parentFlight[v] = g.edges[i].flightID;
                q[back++] = v;
            }
        }
    }
    if (distance[d] == -1) { cout << "No route exists.\n"; return; }
    int path[100], ids[100], count = 0, fare = 0;
    int v = d;
    while (v != s) {
        path[count] = v;
        ids[count] = parentFlight[v];
        Flight f = getFlight(root, parentFlight[v]);
        fare += f.price;
        count++;
        v = parent[v];
    }
    path[count] = s;
    cout << "Route: ";
    for (int i = count; i >= 0; i--) {
        cout << g.airports[path[i]].name;
        if (i > 0) cout << " -> ";
    }
    cout << "\nFlight IDs: ";
    for (int i = count - 1; i >= 0; i--) cout << ids[i] << " ";
    cout << "\nLegs: " << distance[d] << "\nTotal fare: " << fare << "\n";
}

int usedAirport[100];
int routeAirports[10];
int routeFlights[10];
int routeCount;
int lowestFare;
int bestFlights[10];
int bestAirports[10];
int bestCount;

void dfsRoutes(Graph& g, Node* root, int current, int destination, int legs, int fare) {
    if (current == destination) {
        routeCount++;
        cout << "\nRoute " << routeCount << ": ";
        for (int i = 0; i <= legs; i++) {
            cout << g.airports[routeAirports[i]].name;
            if (i < legs) cout << " -> ";
        }
        cout << "\nFlights: ";
        for (int i = 0; i < legs; i++) cout << routeFlights[i] << " ";
        cout << "\nLegs: " << legs << " Fare: " << fare << "\n";
        if (fare < lowestFare) {
            lowestFare = fare;
            bestCount = legs;
            for (int i = 0; i <= legs; i++) bestAirports[i] = routeAirports[i];
            for (int i = 0; i < legs; i++) bestFlights[i] = routeFlights[i];
        }
        return;
    }
    if (legs == 4) return;
    for (int i = 0; i < g.edgeCount; i++) {
        if (g.edges[i].from == current && usedAirport[g.edges[i].to] == 0) {
            int next = g.edges[i].to;
            Flight f = getFlight(root, g.edges[i].flightID);
            usedAirport[next] = 1;
            routeAirports[legs + 1] = next;
            routeFlights[legs] = f.id;
            dfsRoutes(g, root, next, destination, legs + 1, fare + f.price);
            usedAirport[next] = 0;
        }
    }
}

void allRoutes(Graph& g, Node* root) {
    char source[30], destination[30];
    cout << "Source airport: "; cin >> source;
    cout << "Destination airport: "; cin >> destination;
    int s = findAirport(g, source), d = findAirport(g, destination);
    if (s == -1 || d == -1) { cout << "Airport not found.\n"; return; }
    for (int i = 0; i < 100; i++) usedAirport[i] = 0;
    routeCount = 0;
    lowestFare = 2147483647;
    bestCount = 0;
    usedAirport[s] = 1;
    routeAirports[0] = s;
    dfsRoutes(g, root, s, d, 0, 0);
    if (routeCount == 0) { cout << "No route exists.\n"; return; }
    cout << "\nLowest fare route: ";
    for (int i = 0; i <= bestCount; i++) {
        cout << g.airports[bestAirports[i]].name;
        if (i < bestCount) cout << " -> ";
    }
    cout << "\nFlights: ";
    for (int i = 0; i < bestCount; i++) cout << bestFlights[i] << " ";
    cout << "\nLowest fare: " << lowestFare << "\n";
}


void saveBSTRecords(Node* root, ofstream& file) {
    if (root == NULL) return;
    saveBSTRecords(root->left, file);
    Flight f = root->f;
    file << f.id << "," << f.source << "," << f.destination << "," << f.airline
        << "," << f.departure << "," << f.arrival << "," << f.duration
        << "," << f.price << "," << f.status << "," << f.delay << "," << f.priority << "\n";
    saveBSTRecords(root->right, file);
}

void saveBST(Node* root) {
    ofstream file("flights.txt");
    saveBSTRecords(root, file);
    file.close();
}

void saveHeap(Heap& h) {
    ofstream file("priority_flights.txt");
    for (int i = 0; i < h.size; i++) {
        Flight f = h.a[i];
        file << f.id << "," << f.source << "," << f.destination << "," << f.airline
            << "," << f.departure << "," << f.arrival << "," << f.duration
            << "," << f.price << "," << f.status << "," << f.delay << "," << f.priority << "\n";
    }
    file.close();
}

void loadBST(Node*& root) {
    ifstream file("flights.txt");
    if (!file) return;
    while (file) {
        Flight f;
        file >> f.id;
        if (!file) break;
        file.ignore(100, ',');
        file.getline(f.source, 30, ',');
        file.getline(f.destination, 30, ',');
        file.getline(f.airline, 30, ',');
        file.getline(f.departure, 10, ',');
        file.getline(f.arrival, 10, ',');
        file >> f.duration; file.ignore(100, ',');
        file >> f.price; file.ignore(100, ',');
        file.getline(f.status, 20, ',');
        file >> f.delay; file.ignore(100, ',');
        file >> f.priority;
        if (searchBST(root, f.id) == NULL) root = insertBST(root, f);
    }
    file.close();
}

void loadHeap(Heap& h, Node* root) {
    ifstream file("priority_flights.txt");
    if (!file) return;
    while (file) {
        Flight f;
        file >> f.id;
        if (!file) break;
        file.ignore(100, ',');
        file.getline(f.source, 30, ',');
        file.getline(f.destination, 30, ',');
        file.getline(f.airline, 30, ',');
        file.getline(f.departure, 10, ',');
        file.getline(f.arrival, 10, ',');
        file >> f.duration; file.ignore(100, ',');
        file >> f.price; file.ignore(100, ',');
        file.getline(f.status, 20, ',');
        file >> f.delay; file.ignore(100, ',');
        file >> f.priority;
        Node* n = searchBST(root, f.id);
        if (n != NULL && findHeap(h, f.id) == -1) {

            n->f.status[0] = f.status[0];
            int j = 1;
            while (f.status[j] != '\0') { n->f.status[j] = f.status[j]; j++; }
            n->f.status[j] = '\0';
            n->f.delay = f.delay;
            n->f.priority = getPriority(n->f);
            f.priority = getPriority(f);
            addHeap(h, f);
        }
    }
    file.close();
}

void saveEverything(Node* root, Heap& h) {
    saveBST(root);
    saveHeap(h);
}

int main() {
    Node* root = NULL;
    Heap h;
    h.size = 0;
    Graph g;
    g.airportCount = 0;
    g.edgeCount = 0;

    loadBST(root);
    loadHeap(h, root);
    buildGraph(g, h);

    int choice;
    do {
        cout << "\n====== FLIGHT MANAGEMENT SYSTEM ======\n";

        cout << "1. Add Flight" << endl;
        cout << "2. Search Flight" << endl;
        cout << "3.Delete Flight" << endl;
        cout << " 4.Display Flights" << endl;
        cout << " 5.Calculate ETA" << endl;
        cout << "6.Count Flights(surprise feature)" << endl;

        cout << "7. Register Flight in Heap" << endl;
        cout << "8. View Next Flight" << endl;
        cout << " 9.Clear Flight for Takeoff" << endl;
        cout << "10.Declare Emergency" << endl;
        cout << "11.Report Delay" << endl;
        cout << "12.Display Departure Board" << endl;

        cout << "13. Display Airport Network" << endl;
        cout << "14. Reachable Airports" << endl;
        cout << "15.Fewest - Leg Route" << endl;
        cout << "16.All Routes" << endl;
        cout << "17. Save Files" << endl;
        cout << "18. Clear Flight by ID" << endl;
        cout << "0. Save and Exit" << endl;
        cout << "  Choice: " << endl;
        cin >> choice;

        if (choice == 1) {
            addFlight(root);
            saveBST(root);
        }
        else if (choice == 2) {
            int id; cout << "Flight ID: "; cin >> id;
            Node* n = searchBST(root, id);
            if (n == NULL) cout << "Flight not found.\n";
            else showFlight(n->f);
        }
        else if (choice == 3) {
            int id; cout << "Flight ID to delete: "; cin >> id;
            if (searchBST(root, id) == NULL) cout << "Flight not found.\n";
            else {
                removeHeap(h, id);
                root = deleteBST(root, id);
                cout << "Flight deleted from BST, heap and graph.\n";
                saveEverything(root, h);
            }
        }
        else if (choice == 4) displayBST(root);
        else if (choice == 5) showETA(root);
        else if (choice == 6) cout << "Total flights: " << countBST(root) << "\n";
        else if (choice == 7) { registerFlight(root, h); saveHeap(h); }
        else if (choice == 8) viewNext(h);
        else if (choice == 9) { clearNext(h); saveHeap(h); }
        else if (choice == 10) { declareEmergency(root, h); saveEverything(root, h); }
        else if (choice == 11) { reportDelay(root, h); saveEverything(root, h); }
        else if (choice == 12) displayBoard(h);
        else if (choice == 13) displayNetwork(g, root);
        else if (choice == 14) reachable(g);
        else if (choice == 15) fewestRoute(g, root);
        else if (choice == 16) allRoutes(g, root);
        else if (choice == 17) { saveEverything(root, h); cout << "Files saved.\n"; }
        else if (choice == 18) { clearFlightByID(h); saveHeap(h); }
        else if (choice == 0) { saveEverything(root, h); cout << "Goodbye.\n"; }
        else cout << "Wrong choice.\n";

        buildGraph(g, h);
    } while (choice != 0);
    return 0;
}
