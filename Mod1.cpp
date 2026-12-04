#include <iostream>
#include <fstream>
using namespace std;
struct Flight
{
    int id;
    char source[30];
    char destination[30];
    char airline[30];
    char depTime[10];
    char arrTime[10];
    int duration;
    int price;
    char status[20];
    int delay;
    int priority;
};

struct Node
{
    Flight data;
    Node* left;
    Node* right;
};

struct Heap
{
    Flight a[100];
    int size;
};

Node* root = NULL;

// SIMPLE TEXT COMPARISON
bool sameText(char a[], char b[])
{
    int i = 0;

    while (a[i] != '\0' && b[i] != '\0')
    {
        if (a[i] != b[i])
            return false;
        i++;
    }

    if (a[i] == '\0' && b[i] == '\0')
        return true;

    return false;
}

// CHANGE HH:MM INTO MINUTES
int timeToMinutes(char t[])
{
    int hour = (t[0] - '0') * 10 + (t[1] - '0');
    int minute = (t[3] - '0') * 10 + (t[4] - '0');

    return hour * 60 + minute;
}

// SHOW ONE FLIGHT
void showFlight(Flight f)
{
    cout << "\n-----------------------------\n";
    cout << "Flight ID    : " << f.id << endl;
    cout << "Source       : " << f.source << endl;
    cout << "Destination  : " << f.destination << endl;
    cout << "Airline      : " << f.airline << endl;
    cout << "Departure    : " << f.depTime << endl;
    cout << "Arrival      : " << f.arrTime << endl;
    cout << "Duration     : " << f.duration / 60 << " hours "
        << f.duration % 60 << " minutes\n";
    cout << "Price        : " << f.price << endl;
    cout << "Status       : " << f.status << endl;
    cout << "Delay        : " << f.delay << " minutes\n";
    cout << "Priority     : " << f.priority << endl;
    cout << "-----------------------------\n";
}

// MAKE PRIORITY SCORE
int getPriority(Flight f)
{
    if (sameText(f.status, (char*)"Emergency"))
        return 300 + f.delay;

    if (sameText(f.status, (char*)"Delayed"))
        return 200 + f.delay;

    return 100;
}

// CHECK WHICH FLIGHT HAS HIGHER PRIORITY
bool isHigher(Flight a, Flight b)
{
    if (a.priority > b.priority)
        return true;

    if (a.priority < b.priority)
        return false;

    if (timeToMinutes(a.depTime) < timeToMinutes(b.depTime))
        return true;

    if (timeToMinutes(a.depTime) > timeToMinutes(b.depTime))
        return false;

    return a.id < b.id;
}

// ================= MODULE 1: BST =================

// SEARCH FLIGHT IN BST
Node* searchFlight(Node* r, int id)
{
    if (r == NULL)
        return NULL;

    if (r->data.id == id)
        return r;

    if (id < r->data.id)
        return searchFlight(r->left, id);

    return searchFlight(r->right, id);
}

// ADD FLIGHT TO BST
Node* insertFlight(Node* r, Flight f)
{
    if (r == NULL)
    {
        Node* newNode = new Node;
        newNode->data = f;
        newNode->left = NULL;
        newNode->right = NULL;
        return newNode;
    }

    if (f.id < r->data.id)
        r->left = insertFlight(r->left, f);
    else if (f.id > r->data.id)
        r->right = insertFlight(r->right, f);

    return r;
}

// FIND SMALLEST FLIGHT ID
Node* findSmallest(Node* r)
{
    while (r->left != NULL)
        r = r->left;

    return r;
}

// DELETE FLIGHT FROM BST
Node* deleteFlight(Node* r, int id)
{
    if (r == NULL)
        return NULL;

    if (id < r->data.id)
        r->left = deleteFlight(r->left, id);

    else if (id > r->data.id)
        r->right = deleteFlight(r->right, id);

    else
    {
        if (r->left == NULL)
        {
            Node* temp = r->right;
            delete r;
            return temp;
        }

        if (r->right == NULL)
        {
            Node* temp = r->left;
            delete r;
            return temp;
        }

        Node* temp = findSmallest(r->right);
        r->data = temp->data;
        r->right = deleteFlight(r->right, temp->data.id);
    }

    return r;
}

// DISPLAY FLIGHTS IN ASCENDING ID ORDER
void displayFlights(Node* r)
{
    if (r == NULL)
        return;

    displayFlights(r->left);
    showFlight(r->data);
    displayFlights(r->right);
}

// COUNT FLIGHTS
int countFlights(Node* r)
{
    if (r == NULL)
        return 0;

    return 1 + countFlights(r->left) + countFlights(r->right);
}

// SEARCH FLIGHTS BY AIRLINE
void searchByAirline(Node* r, char name[])
{
    if (r == NULL)
        return;

    searchByAirline(r->left, name);

    if (sameText(r->data.airline, name))
        showFlight(r->data);

    searchByAirline(r->right, name);
}

// CALCULATE ETA
void showETA(Node* r)
{
    if (r == NULL)
        return;

    showETA(r->left);

    int eta = timeToMinutes(r->data.depTime) + r->data.duration;
    eta = eta % 1440;

    int hour = eta / 60;
    int minute = eta % 60;

    cout << "\nFlight ID: " << r->data.id;
    cout << "\nExpected Arrival: ";

    if (hour < 10) cout << "0";
    cout << hour << ":";

    if (minute < 10) cout << "0";
    cout << minute << endl;

    cout << "Scheduled Arrival: " << r->data.arrTime << endl;

    showETA(r->right);
}

// TAKE FLIGHT DETAILS FROM USER
Flight inputFlight()
{
    Flight f;

    cout << "Enter Flight ID: ";
    cin >> f.id;

    cout << "Enter Source: ";
    cin >> f.source;

    cout << "Enter Destination: ";
    cin >> f.destination;

    cout << "Enter Airline: ";
    cin >> f.airline;

    cout << "Enter Departure Time (HH:MM): ";
    cin >> f.depTime;

    cout << "Enter Arrival Time (HH:MM): ";
    cin >> f.arrTime;

    cout << "Enter Ticket Price: ";
    cin >> f.price;

    f.duration = timeToMinutes(f.arrTime) - timeToMinutes(f.depTime);

    if (f.duration < 0)
        f.duration = f.duration + 1440;

    cout << "Flight Duration: " << f.duration / 60
        << " hours " << f.duration % 60 << " minutes\n";

    f.delay = 0;
    f.priority = 100;

    // strcpy is not used. Copy the letters one by one.
    char statusText[] = "Scheduled";
    int i = 0;
    while (statusText[i] != '\0')
    {
        f.status[i] = statusText[i];
        i++;
    }
    f.status[i] = '\0';

    return f;
}

// ================= MODULE 2: MAX HEAP =================

// FIND FLIGHT IN HEAP
int findInHeap(Heap& h, int id)
{
    for (int i = 0; i < h.size; i++)
    {
        if (h.a[i].id == id)
            return i;
    }

    return -1;
}

// SWAP TWO FLIGHTS
void swapFlights(Flight& a, Flight& b)
{
    Flight temp = a;
    a = b;
    b = temp;
}

// MOVE FLIGHT UP IN HEAP
void moveUp(Heap& h, int i)
{
    while (i > 0)
    {
        int parent = (i - 1) / 2;

        if (isHigher(h.a[i], h.a[parent]))
        {
            swapFlights(h.a[i], h.a[parent]);
            i = parent;
        }
        else
            break;
    }
}

// MOVE FLIGHT DOWN IN HEAP
void moveDown(Heap& h, int i)
{
    int left;
    int right;
    int biggest;

    while (true)
    {
        left = 2 * i + 1;
        right = 2 * i + 2;
        biggest = i;

        if (left < h.size && isHigher(h.a[left], h.a[biggest]))
            biggest = left;

        if (right < h.size && isHigher(h.a[right], h.a[biggest]))
            biggest = right;

        if (biggest == i)
            break;

        swapFlights(h.a[i], h.a[biggest]);
        i = biggest;
    }
}

// ADD FLIGHT TO HEAP
void addToHeap(Heap& h, Flight f)
{
    if (h.size == 100)
    {
        cout << "Runway queue is full.\n";
        return;
    }

    if (findInHeap(h, f.id) != -1)
    {
        cout << "This flight is already in the runway queue.\n";
        return;
    }

    f.priority = getPriority(f);

    h.a[h.size] = f;
    moveUp(h, h.size);
    h.size++;

    cout << "Flight added to runway queue.\n";
}

// REMOVE FLIGHT FROM HEAP
void removeFromHeap(Heap& h, int id)
{
    int place = findInHeap(h, id);

    if (place == -1)
        return;

    h.a[place] = h.a[h.size - 1];
    h.size--;

    if (place < h.size)
    {
        if (place > 0 && isHigher(h.a[place], h.a[(place - 1) / 2]))
            moveUp(h, place);
        else
            moveDown(h, place);
    }
}

// FIX HEAP AFTER PRIORITY CHANGE
void fixHeap(Heap& h)
{
    for (int i = h.size / 2 - 1; i >= 0; i--)
        moveDown(h, i);
}

// REGISTER A BST FLIGHT IN THE HEAP
void registerFlight(Node* r, Heap& h)
{
    int id;

    cout << "Enter Flight ID to register: ";
    cin >> id;

    Node* found = searchFlight(r, id);

    if (found == NULL)
    {
        cout << "Flight not found in BST. Add the flight first.\n";
        return;
    }

    addToHeap(h, found->data);
}

// VIEW NEXT FLIGHT
void viewNextFlight(Heap& h)
{
    if (h.size == 0)
    {
        cout << "No flights in runway queue.\n";
        return;
    }

    cout << "\nNext flight for takeoff:\n";
    showFlight(h.a[0]);
}

// CLEAR NEXT FLIGHT FOR TAKEOFF
void clearNextFlight(Heap& h)
{
    if (h.size == 0)
    {
        cout << "No flights waiting.\n";
        return;
    }

    cout << "Flight " << h.a[0].id << " is cleared for takeoff.\n";
    removeFromHeap(h, h.a[0].id);
}

// DECLARE EMERGENCY
void declareEmergency(Node* r, Heap& h)
{
    int id;

    cout << "Enter Flight ID: ";
    cin >> id;

    Node* found = searchFlight(r, id);

    if (found == NULL || findInHeap(h, id) == -1)
    {
        cout << "Flight is not in the runway queue.\n";
        return;
    }

    char emergencyText[] = "Emergency";
    int i = 0;

    while (emergencyText[i] != '\0')
    {
        found->data.status[i] = emergencyText[i];
        i++;
    }
    found->data.status[i] = '\0';

    found->data.priority = getPriority(found->data);

    int place = findInHeap(h, id);
    h.a[place] = found->data;
    fixHeap(h);

    cout << "Emergency declared. Priority increased.\n";
}

// REPORT FLIGHT DELAY
void reportDelay(Node* r, Heap& h)
{
    int id;
    int minutes;

    cout << "Enter Flight ID: ";
    cin >> id;

    Node* found = searchFlight(r, id);

    if (found == NULL || findInHeap(h, id) == -1)
    {
        cout << "Flight is not in the runway queue.\n";
        return;
    }

    cout << "Enter extra delay minutes: ";
    cin >> minutes;

    if (minutes <= 0)
    {
        cout << "Enter a positive number.\n";
        return;
    }

    found->data.delay = found->data.delay + minutes;

    if (found->data.delay > 99)
        found->data.delay = 99;

    if (!sameText(found->data.status, (char*)"Emergency"))
    {
        char delayedText[] = "Delayed";
        int i = 0;

        while (delayedText[i] != '\0')
        {
            found->data.status[i] = delayedText[i];
            i++;
        }
        found->data.status[i] = '\0';
    }

    found->data.priority = getPriority(found->data);

    int place = findInHeap(h, id);
    h.a[place] = found->data;
    fixHeap(h);

    cout << "Delay and priority updated.\n";
}

// DISPLAY THE DEPARTURE BOARD IN PRIORITY ORDER
void displayBoard(Heap h)
{
    if (h.size == 0)
    {
        cout << "No flights in runway queue.\n";
        return;
    }

    int position = 1;

    cout << "\n========== DEPARTURE BOARD ==========\n";

    while (h.size > 0)
    {
        cout << "\nPosition: " << position << endl;
        showFlight(h.a[0]);

        removeFromHeap(h, h.a[0].id);
        position++;
    }
}

// ================= SAVE AND LOAD FILES =================

// SAVE BST FLIGHTS
void saveBST(Node* r, ofstream& file)
{
    if (r == NULL)
        return;

    saveBST(r->left, file);

    file << r->data.id << " "
        << r->data.source << " "
        << r->data.destination << " "
        << r->data.airline << " "
        << r->data.depTime << " "
        << r->data.arrTime << " "
        << r->data.duration << " "
        << r->data.price << " "
        << r->data.status << " "
        << r->data.delay << " "
        << r->data.priority << endl;

    saveBST(r->right, file);
}

// SAVE BOTH FILES
void saveEverything(Node* r, Heap& h)
{
    ofstream flightFile("flights.txt");

    if (flightFile)
    {
        saveBST(r, flightFile);
        flightFile.close();
    }

    ofstream heapFile("priority_flights.txt");

    if (heapFile)
    {
        for (int i = 0; i < h.size; i++)
        {
            heapFile << h.a[i].id << " "
                << h.a[i].source << " "
                << h.a[i].destination << " "
                << h.a[i].airline << " "
                << h.a[i].depTime << " "
                << h.a[i].arrTime << " "
                << h.a[i].duration << " "
                << h.a[i].price << " "
                << h.a[i].status << " "
                << h.a[i].delay << " "
                << h.a[i].priority << endl;
        }

        heapFile.close();
    }

    cout << "Files saved.\n";
}

// LOAD BST FLIGHTS
void loadBST()
{
    ifstream file("flights.txt");

    if (!file)
        return;

    Flight f;

    while (file >> f.id >> f.source >> f.destination
        >> f.airline >> f.depTime >> f.arrTime
        >> f.duration >> f.price >> f.status
        >> f.delay >> f.priority)
    {
        if (searchFlight(root, f.id) == NULL)
            root = insertFlight(root, f);
    }

    file.close();
}

// LOAD RUNWAY QUEUE
void loadHeap(Heap& h)
{
    ifstream file("priority_flights.txt");

    if (!file)
        return;

    Flight f;

    while (file >> f.id >> f.source >> f.destination
        >> f.airline >> f.depTime >> f.arrTime
        >> f.duration >> f.price >> f.status
        >> f.delay >> f.priority)
    {
        Node* found = searchFlight(root, f.id);

        if (found != NULL && findInHeap(h, f.id) == -1 && h.size < 100)
        {
            // Keep the same status and delay in BST and Heap.
            found->data.status[0] = '\0';

            int i = 0;
            while (f.status[i] != '\0')
            {
                found->data.status[i] = f.status[i];
                i++;
            }
            found->data.status[i] = '\0';

            found->data.delay = f.delay;
            found->data.priority = getPriority(found->data);

            f = found->data;
            h.a[h.size] = f;
            h.size++;
        }
    }

    file.close();
    fixHeap(h);
}

// ================= MAIN PROGRAM =================

int main()
{
    Heap h;
    h.size = 0;

    loadBST();
    loadHeap(h);

    int choice;
    int id;

    do
    {
        cout << "\n========================================\n";
        cout << "       FLIGHT MANAGEMENT SYSTEM\n";
        cout << "========================================\n";
        cout << "1. Add New Flight\n";
        cout << "2. Search Flight by ID\n";
        cout << "3. Delete Flight by ID\n";
        cout << "4. Display All Flights\n";
        cout << "5. Calculate Flight ETA\n";
        cout << "6. Search Flights by Airline\n";
        cout << "7. Register Flight in Runway Queue\n";
        cout << "8. View Next Flight\n";
        cout << "9. Clear Flight for Takeoff\n";
        cout << "10. Declare Emergency\n";
        cout << "11. Report Flight Delay\n";
        cout << "12. Display Departure Board\n";

        cout << "\n13. Save Files\n";
        cout << "0. Save and Exit\n";

        cout << "========================================\n";
        cout << "Enter your choice: ";
        cin >> choice;

        // MODULE 1

        if (choice == 1)
        {
            Flight f = inputFlight();

            if (searchFlight(root, f.id) != NULL)
            {
                cout << "This Flight ID already exists.\n";
            }
            else
            {
                root = insertFlight(root, f);
                cout << "Flight added to BST successfully.\n";
                saveEverything(root, h);
            }
        }

        else if (choice == 2)
        {
            cout << "Enter Flight ID: ";
            cin >> id;

            Node* found = searchFlight(root, id);

            if (found == NULL)
                cout << "Flight not found.\n";
            else
                showFlight(found->data);
        }

        else if (choice == 3)
        {
            cout << "Enter Flight ID to delete: ";
            cin >> id;

            if (searchFlight(root, id) == NULL)
            {
                cout << "Flight not found.\n";
            }
            else
            {
                removeFromHeap(h, id);
                root = deleteFlight(root, id);
                cout << "Flight deleted from BST and Heap.\n";
                saveEverything(root, h);
            }
        }

        else if (choice == 4)
        {
            if (root == NULL)
                cout << "No flights available.\n";
            else
                displayFlights(root);
        }

        else if (choice == 5)
        {
            if (root == NULL)
                cout << "No flights available.\n";
            else
                showETA(root);
        }

        else if (choice == 6)
        {
            char name[30];

            cout << "Enter Airline Name: ";
            cin >> name;

            searchByAirline(root, name);
        }

        // MODULE 2

        else if (choice == 7)
        {
            registerFlight(root, h);
            saveEverything(root, h);
        }

        else if (choice == 8)
        {
            viewNextFlight(h);
        }

        else if (choice == 9)
        {
            clearNextFlight(h);
            saveEverything(root, h);
        }

        else if (choice == 10)
        {
            declareEmergency(root, h);
            saveEverything(root, h);
        }

        else if (choice == 11)
        {
            reportDelay(root, h);
            saveEverything(root, h);
        }

        else if (choice == 12)
        {
            displayBoard(h);
        }

        else if (choice == 13)
        {
            saveEverything(root, h);
        }

        else if (choice == 0)
        {
            saveEverything(root, h);
            cout << "Program ended. Goodbye!\n";
        }

        else
        {
            cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 0);

    return 0;
}
