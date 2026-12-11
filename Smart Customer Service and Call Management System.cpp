#include <iostream>
#include <queue>
#include <stack>
#include <string>

using namespace std;

struct Call {
    int id;
    string customer, issue;
};

void showMenu(int level) {
    if (level == 0) {
        cout << "1. Account help  2. Technical help  3. Billing help\n";
        return;
    }
    cout << "Selected option " << level << ". An agent will assist you.\n";
}

struct UrgentCall {
    int priority;
    Call call;

    bool operator<(const UrgentCall& other) const {
        return priority < other.priority;
    }
};

int main() {
    queue<Call> normalCalls;
    priority_queue<UrgentCall> urgentCalls;
    stack<Call> resolved;
    int choice, nextId = 1;

    do {
        cout << "\n1. Register normal call  2. Register urgent call";
        cout << "\n3. Serve next call  4. View resolved history";
        cout << "\n5. IVR menu  0. Exit\nChoice: ";
        cin >> choice;

        if (choice == 1 || choice == 2) {
            Call c;
            c.id = nextId++;
            cout << "Customer name: ";
            cin >> c.customer;
            cout << "Issue: ";
            cin >> c.issue;
            if (choice == 1) {
                normalCalls.push(c);
            } else {
                int priority;
                cout << "Priority (1 to 5, 5 is highest): ";
                cin >> priority;
                if (priority < 1) priority = 1;
                if (priority > 5) priority = 5;
                urgentCalls.push({priority, c});
            }
            cout << "Call registered. Token: " << c.id << '\n';
        } else if (choice == 3) {
            Call c;
            if (!urgentCalls.empty()) {
                c = urgentCalls.top().call;
                urgentCalls.pop();
            } else if (!normalCalls.empty()) {
                c = normalCalls.front();
                normalCalls.pop();
            } else {
                cout << "No pending calls.\n";
                continue;
            }
            cout << "Serving " << c.customer << " (Token " << c.id << ")\n";
            resolved.push(c);
        } else if (choice == 4) {
            if (resolved.empty()) {
                cout << "No resolved calls yet.\n";
            } else {
                stack<Call> copy = resolved;
                while (!copy.empty()) {
                    Call c = copy.top();
                    copy.pop();
                    cout << c.id << " " << c.customer << " - " << c.issue << '\n';
                }
            }
        } else if (choice == 5) {
            int option;
            showMenu(0);
            cout << "Choose an option: ";
            cin >> option;
            showMenu(option);
        }
    } while (choice != 0);

    return 0;
}
