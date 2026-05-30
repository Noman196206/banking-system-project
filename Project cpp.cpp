#include <iostream>
#include <stack>
#include <queue>
#include <fstream>

using namespace std;

class Transaction {
public:
    int id;
    string type;
    double amount;

    Transaction() {}

    Transaction(int i, string t, double a) {
        id = i;
        type = t;
        amount = a;
    }
};

class Account {
public:
    double balance;
    stack<Transaction> history;

    Account() {
        balance = 0;
    }

    void deposit(double amount) {
        balance += amount;
        history.push(Transaction(1, "Deposit", amount));
        cout << "Deposit Successful\n";
    }

    void withdraw(double amount) {
        if (amount > balance) {
            cout << "Insufficient Balance\n";
            return;
        }

        balance -= amount;
        history.push(Transaction(2, "Withdraw", amount));
        cout << "Withdraw Successful\n";
    }

    void showHistory() {
        stack<Transaction> temp = history;

        cout << "\nTransaction History:\n";
        while (!temp.empty()) {
            Transaction t = temp.top();
            cout << t.type << " : " << t.amount << endl;
            temp.pop();
        }
    }
};

class Customer {
public:
    int customerID;
    string name;
    Account account;

    Customer() {}

    Customer(int id, string n) {
        customerID = id;
        name = n;
    }
};

struct Node {
    Customer customer;
    Node* left;
    Node* right;

    Node(Customer c) {
        customer = c;
        left = right = NULL;
    }
};

class BST {
public:
    Node* root;

    BST() {
        root = NULL;
    }

    Node* insert(Node* root, Customer c) {
        if (root == NULL)
            return new Node(c);

        if (c.customerID < root->customer.customerID)
            root->left = insert(root->left, c);
        else
            root->right = insert(root->right, c);

        return root;
    }

    void inorder(Node* root) {
        if (root == NULL) return;

        inorder(root->left);
        cout << root->customer.customerID << " " << root->customer.name << endl;
        inorder(root->right);
    }

    Node* search(Node* root, int id) {
        if (root == NULL || root->customer.customerID == id)
            return root;

        if (id < root->customer.customerID)
            return search(root->left, id);

        return search(root->right, id);
    }
};

class FraudDetector {
public:
    bool detectFraud(double amount) {
        return amount > 100000;
    }
};

class Logger {
public:
    void save(string text) {
        ofstream file("transactions.txt", ios::app);
        file << text << endl;
        file.close();
    }
};

class BankingSystem {
public:
    queue<Transaction> pending;

    void addTransaction(Transaction t) {
        pending.push(t);
        cout << "Added to queue\n";
    }

    void processTransaction() {
        if (pending.empty()) {
            cout << "No pending transactions\n";
            return;
        }

        Transaction t = pending.front();
        cout << "Processing: " << t.type << " " << t.amount << endl;
        pending.pop();
    }
};

int main() {
    BST tree;
    BankingSystem bank;
    FraudDetector fraud;
    Logger logger;
    Account acc;

    int choice;

    do {
        cout << "\nBANK MENU\n";
        cout << "1 Add Customer\n";
        cout << "2 Show Customers\n";
        cout << "3 Deposit\n";
        cout << "4 Withdraw\n";
        cout << "5 History\n";
        cout << "6 Add Queue Transaction\n";
        cout << "7 Process Queue\n";
        cout << "8 Fraud Check\n";
        cout << "9 Exit\n";
        cout << "Choice: ";
        cin >> choice;

        if (choice == 1) {
            int id;
            string name;

            cout << "ID: ";
            cin >> id;
            cout << "Name: ";
            cin >> name;

            tree.root = tree.insert(tree.root, Customer(id, name));
            cout << "Added\n";
        }

        else if (choice == 2) {
            tree.inorder(tree.root);
        }

        else if (choice == 3) {
            double amount;
            cout << "Deposit: ";
            cin >> amount;

            acc.deposit(amount);
            logger.save("Deposit: " + to_string(amount));
        }

        else if (choice == 4) {
            double amount;
            cout << "Withdraw: ";
            cin >> amount;

            acc.withdraw(amount);
            logger.save("Withdraw: " + to_string(amount));
        }

        else if (choice == 5) {
            acc.showHistory();
        }

        else if (choice == 6) {
            int id;
            string type;
            double amount;

            cout << "Trans ID: ";
            cin >> id;
            cout << "Type: ";
            cin >> type;
            cout << "Amount: ";
            cin >> amount;

            bank.addTransaction(Transaction(id, type, amount));
        }

        else if (choice == 7) {
            bank.processTransaction();
        }

        else if (choice == 8) {
            double amount;
            cout << "Amount: ";
            cin >> amount;

            if (fraud.detectFraud(amount))
                cout << "Fraud Detected\n";
            else
                cout << "Safe\n";
        }

    } while (choice != 9);

    cout << "Program Ended\n";
    return 0;
}