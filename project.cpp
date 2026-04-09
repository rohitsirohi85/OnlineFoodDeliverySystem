#include <iostream>
#include <queue>
#include <stack>
#include <unordered_map>
#include <set>
#include <vector>
using namespace std;

// Order structure
struct Order {
    int id;
    string user;
    string item;
    int priority; // 1 = VIP, 0 = normal

    // for priority_queue
    bool operator<(const Order &other) const {
        return priority < other.priority;
    }
};

class FoodDelivery {
private:
    unordered_map<int, string> menu;
    unordered_map<string, bool> users; // user -> VIP or not

    queue<Order> normalQueue;
    priority_queue<Order> vipQueue;

    set<int> activeOrders;
    vector<Order> deliveredOrders;

    int orderId = 1;

public:
    // Add user
    void addUser(string name, bool isVIP) {
        users[name] = isVIP;
    }

    // Add menu item
    void addMenuItem(int id, string name) {
        menu[id] = name;
    }

    void showMenu() {
        cout << "\n--- MENU ---\n";
        for (auto &item : menu) {
            cout << item.first << ". " << item.second << endl;
        }
    }

    void placeOrder(string user, int itemId) {
        if (menu.find(itemId) == menu.end()) {
            cout << "Invalid item!\n";
            return;
        }

        if (users.find(user) == users.end()) {
            cout << "User not found!\n";
            return;
        }

        Order newOrder = {
            orderId++, user, menu[itemId], users[user] ? 1 : 0
        };

        if (newOrder.priority == 1) {
            vipQueue.push(newOrder);
        } else {
            normalQueue.push(newOrder);
        }

        activeOrders.insert(newOrder.id);

        cout << "Order placed: " << newOrder.item
             << " by " << user
             << " (ID: " << newOrder.id << ")\n";
    }

    void cancelOrder(int id) {
        if (activeOrders.find(id) == activeOrders.end()) {
            cout << "Order not found or already processed!\n";
            return;
        }

        activeOrders.erase(id);
        cout << "Order " << id << " cancelled successfully!\n";
    }

    void processOrder() {
        Order current;

        if (!vipQueue.empty()) {
            current = vipQueue.top();
            vipQueue.pop();
        } else if (!normalQueue.empty()) {
            current = normalQueue.front();
            normalQueue.pop();
        } else {
            cout << "No orders to process!\n";
            return;
        }

        // Skip cancelled orders
        if (activeOrders.find(current.id) == activeOrders.end()) {
            processOrder();
            return;
        }

        activeOrders.erase(current.id);
        deliveredOrders.push_back(current);

        cout << "Delivered: " << current.item
             << " to " << current.user
             << " (ID: " << current.id << ")\n";
    }

    void showDeliveredOrders() {
        cout << "\n--- Delivered Orders ---\n";
        for (auto &o : deliveredOrders) {
            cout << o.id << " | " << o.user << " | " << o.item << endl;
        }
    }
};

int main() {
    FoodDelivery system;

    // Add users
    system.addUser("Rohit", true);   // VIP
    system.addUser("Aman", false);

    // Add menu
    system.addMenuItem(1, "Burger");
    system.addMenuItem(2, "Pizza");
    system.addMenuItem(3, "Pasta");

    int choice, itemId, orderId;
    string user;

    while (true) {
        cout << "\n1. Show Menu\n2. Place Order\n3. Cancel Order\n4. Process Order\n5. Show Delivered\n6. Exit\nChoice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                system.showMenu();
                break;

            case 2:
                cout << "Enter user name: ";
                cin >> user;
                cout << "Enter item ID: ";
                cin >> itemId;
                system.placeOrder(user, itemId);
                break;

            case 3:
                cout << "Enter Order ID to cancel: ";
                cin >> orderId;
                system.cancelOrder(orderId);
                break;

            case 4:
                system.processOrder();
                break;

            case 5:
                system.showDeliveredOrders();
                break;

            case 6:
                return 0;

            default:
                cout << "Invalid choice!\n";
        }
    }
}
