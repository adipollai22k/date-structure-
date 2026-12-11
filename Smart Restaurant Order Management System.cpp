
#include <iostream>
#include <queue>
#include <stack>
#include <string>
using namespace std;

struct Order {
    int id;
    string customer, item;
};

struct VIPOrder {
    int priority;
    Order order;

    bool operator<(const VIPOrder& other) const {
        return priority < other.priority;
    }
};

// Recursive menu function
void recursiveMenu() {
    int option;

    cout << "\nMenu: 1. Starters  2. Main Course";
    cout << "  3. Desserts  0. Back\n";
    cin >> option;

    if (option == 0)
        return;

    cout << "You selected menu category " << option << ".\n";

    recursiveMenu();
}

int main() {
    queue<Order> regularOrders;
    priority_queue<VIPOrder> vipOrders;
    stack<Order> cancelledOrders;

    int choice, nextId = 1;

    do {
        cout << "\n1. Place regular order  2. Place VIP order";
        cout << "\n3. Prepare next order  4. Cancel regular order";
        cout << "\n5. Show cancelled orders  6. Recursive menu";
        cout << "\n0. Exit\nChoice: ";

        cin >> choice;

        if (choice == 1 || choice == 2) {
            Order o;
            o.id = nextId++;

            cout << "Customer name: ";
            cin >> o.customer;

            cout << "Food item: ";
            cin >> o.item;

            if (choice == 1)
                regularOrders.push(o);
            else
                vipOrders.push({1, o});

            cout << "Order number: " << o.id << '\n';
        }

        else if (choice == 3) {
            Order o;

            if (!vipOrders.empty()) {
                o = vipOrders.top().order;
                vipOrders.pop();
            }
            else if (!regularOrders.empty()) {
                o = regularOrders.front();
                regularOrders.pop();
            }
            else {
                cout << "No pending orders.\n";
                continue;
            }

            cout << "Preparing order " << o.id << ": "
                 << o.item << " for " << o.customer << '\n';
        }

        else if (choice == 4) {
            if (regularOrders.empty()) {
                cout << "No regular order available to cancel.\n";
            }
            else {
                Order o = regularOrders.front();
                regularOrders.pop();

                cancelledOrders.push(o);

                cout << "Cancelled order " << o.id << ".\n";
            }
        }

        else if (choice == 5) {
            if (cancelledOrders.empty()) {
                cout << "No cancelled orders.\n";
            }
            else {
                stack<Order> copy = cancelledOrders;

                while (!copy.empty()) {
                    Order o = copy.top();
                    copy.pop();

                    cout << o.id << " "
                         << o.customer << " "
                         << o.item << '\n';
                }
            }
        }

        else if (choice == 6) {
            recursiveMenu();
        }

    } while (choice != 0);

    return 0;
}
