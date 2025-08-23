#include <iostream>
#include <string>
using namespace std;

// Node structure for station
struct Station {
    string name;
    Station* next;
    Station* prev;

    Station(string n) : name(n), next(nullptr), prev(nullptr) {}
};

// Train Route class
class TrainRoute {
private:
    Station* head;
    Station* current;
    bool isCircular;

public:
    // Constructor
    TrainRoute(bool circular = false) {
        head = nullptr;
        current = nullptr;
        isCircular = circular;
    }

    // Add station at end
    void addStation(const string& name) {
        Station* newStation = new Station(name);

        if (!head) {
            head = newStation;
            current = head;
            if (isCircular) {
                head->next = head;
                head->prev = head;
            }
        } else {
            if (isCircular) {
                Station* tail = head->prev;
                tail->next = newStation;
                newStation->prev = tail;
                newStation->next = head;
                head->prev = newStation;
            } else {
                Station* temp = head;
                while (temp->next) temp = temp->next;
                temp->next = newStation;
                newStation->prev = temp;
            }
        }
    }

    // Move forward
    void moveForward() {
        if (!current) {
            cout << "No stations available.\n";
            return;
        }
        if (current->next) {
            current = current->next;
        } else if (isCircular) {
            current = head;
        } else {
            cout << "Reached end of the route.\n";
            return;
        }
        cout << "Moved forward to: " << current->name << endl;
    }

    // Move backward
    void moveBackward() {
        if (!current) {
            cout << "No stations available.\n";
            return;
        }
        if (current->prev) {
            current = current->prev;
        } else if (isCircular) {
            // in circular, head->prev points to last
            current = head->prev;
        } else {
            cout << "Reached start of the route.\n";
            return;
        }
        cout << "Moved backward to: " << current->name << endl;
    }

    // Show current station
    void showCurrent() {
        if (!current) cout << "No current station.\n";
        else cout << "Current station: " << current->name << endl;
    }

    // Display entire route
    void displayRoute() {
        if (!head) {
            cout << "No stations in the route.\n";
            return;
        }

        cout << "Train Route: ";
        Station* temp = head;
        do {
            cout << temp->name << " ";
            temp = temp->next;
        } while (temp && temp != head);
        cout << endl;
    }
};

// Main program
int main() {
    cout << "Virtual Train Route Planner 🚆\n";

    // Example: Circular route
    TrainRoute circularRoute(true);
    circularRoute.addStation("A");
    circularRoute.addStation("B");
    circularRoute.addStation("C");
    circularRoute.addStation("D");

    circularRoute.displayRoute();
    circularRoute.showCurrent();

    circularRoute.moveForward();
    circularRoute.moveForward();
    circularRoute.moveBackward();
    circularRoute.moveForward();
    circularRoute.moveForward();
    circularRoute.moveForward();  // loops back to start

    cout << "\n";

    // Example: Linear route
    TrainRoute linearRoute(false);
    linearRoute.addStation("X");
    linearRoute.addStation("Y");
    linearRoute.addStation("Z");

    linearRoute.displayRoute();
    linearRoute.showCurrent();

    linearRoute.moveForward();
    linearRoute.moveForward();
    linearRoute.moveForward(); // end of route
    linearRoute.moveBackward();
}
