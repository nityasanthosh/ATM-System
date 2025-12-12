#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <ctime>
#include <windows.h>

using namespace std;

// =========================================================
//                ATM USER CLASS (One User)
// =========================================================
class ATMUser {
public:
    long accountNo;
    string name;
    int pin;
    double balance;
    string mobile;
    bool locked;
    int pinAttempts;
    vector<string> history;

    ATMUser() {
        accountNo = 0;
        pin = 0;
        balance = 0;
        mobile = "";
        locked = false;
        pinAttempts = 0;
    }

    void addHistory(string event) {
        history.push_back(event);
    }
};

// =========================================================
//                ATM SYSTEM CLASS (Bank System)
// =========================================================
class ATMSystem {
private:
    vector<ATMUser> users;

public:

    // ---------------- Timestamps ----------------
    string timestamp() {
        time_t now = time(0);
        tm* t = localtime(&now);
        char buffer[40];
        strftime(buffer, sizeof(buffer), "[%Y-%m-%d %H:%M]", t);
        return string(buffer);
    }

    // ---------------- Load Users ----------------
    void loadUsers() {
        ifstream in("users.dat", ios::binary);
        if (!in) return;

        users.clear();
        size_t count;
        in.read((char*)&count, sizeof(count));

        for (size_t i = 0; i < count; i++) {
            ATMUser u;

            // Read basic data
            in.read((char*)&u.accountNo, sizeof(u.accountNo));

            size_t len;

            // name
            in.read((char*)&len, sizeof(len));
            u.name.resize(len);
            in.read(&u.name[0], len);

            in.read((char*)&u.pin, sizeof(u.pin));
            in.read((char*)&u.balance, sizeof(u.balance));

            // mobile
            in.read((char*)&len, sizeof(len));
            u.mobile.resize(len);
            in.read(&u.mobile[0], len);

            in.read((char*)&u.locked, sizeof(u.locked));
            in.read((char*)&u.pinAttempts, sizeof(u.pinAttempts));

            // history
            size_t hcount;
            in.read((char*)&hcount, sizeof(hcount));
            for (size_t j = 0; j < hcount; j++) {
                in.read((char*)&len, sizeof(len));
                string entry;
                entry.resize(len);
                in.read(&entry[0], len);
                u.history.push_back(entry);
            }

            users.push_back(u);
        }
    }

    // ---------------- Save Users ----------------
    void saveUsers() {
        ofstream out("users.dat", ios::binary);
        if (!out) return;

        size_t count = users.size();
        out.write((char*)&count, sizeof(count));

        for (auto& u : users) {
            out.write((char*)&u.accountNo, sizeof(u.accountNo));

            size_t len;

            // name
            len = u.name.size();
            out.write((char*)&len, sizeof(len));
            out.write(u.name.c_str(), len);

            out.write((char*)&u.pin, sizeof(u.pin));
            out.write((char*)&u.balance, sizeof(u.balance));

            // mobile
            len = u.mobile.size();
            out.write((char*)&len, sizeof(len));
            out.write(u.mobile.c_str(), len);

            out.write((char*)&u.locked, sizeof(u.locked));
            out.write((char*)&u.pinAttempts, sizeof(u.pinAttempts));

            // history
            size_t hcount = u.history.size();
            out.write((char*)&hcount, sizeof(hcount));

            for (auto& h : u.history) {
                len = h.size();
                out.write((char*)&len, sizeof(len));
                out.write(h.c_str(), len);
            }
        }
    }

    // ---------------- Find User ----------------
    ATMUser* findUser(long acc) {
        for (auto& u : users) {
            if (u.accountNo == acc)
                return &u;
        }
        return nullptr;
    }

    // ---------------- Create User ----------------
    void createUser(long acc, string name, int pin, double bal, string mobile) {
        ATMUser u;
        u.accountNo = acc;
        u.name = name;
        u.pin = pin;
        u.balance = bal;
        u.mobile = mobile;
        users.push_back(u);
    }

    // ---------------- Login ----------------
    ATMUser* login(long acc, int pin) {
        ATMUser* u = findUser(acc);

        if (!u) return nullptr;

        if (u->locked) return u;

        if (u->pin == pin) {
            u->pinAttempts = 0;
            return u;
        }

        u->pinAttempts++;
        if (u->pinAttempts >= 3) {
            u->locked = true;
            u->addHistory(timestamp() + " Account locked due to wrong PIN attempts");
        }

        return nullptr;
    }

    // ---------------- Banking Operations ----------------
    void withdraw(ATMUser* u, double amt) {
        if (amt <= 0 || amt > u->balance) return;
        u->balance -= amt;
        u->addHistory(timestamp() + " Withdraw ₹" + to_string((int)amt));
    }

    void deposit(ATMUser* u, double amt) {
        if (amt <= 0) return;
        u->balance += amt;
        u->addHistory(timestamp() + " Deposit ₹" + to_string((int)amt));
    }

    void transfer(ATMUser* from, long toAcc, double amt) {
        ATMUser* to = findUser(toAcc);
        if (!to || amt <= 0 || amt > from->balance) return;

        from->balance -= amt;
        to->balance += amt;

        from->addHistory(timestamp() + " Transfer to " + to->name + " ₹" + to_string((int)amt));
        to->addHistory(timestamp() + " Transfer from " + from->name + " ₹" + to_string((int)amt));
    }

    void changePIN(ATMUser* u, int oldPin, int newPin) {
        if (oldPin != u->pin) return;
        u->pin = newPin;
        u->addHistory(timestamp() + " PIN changed");
    }

    void changeMobile(ATMUser* u, string oldMob, string newMob) {
        if (oldMob != u->mobile) return;
        u->mobile = newMob;
        u->addHistory(timestamp() + " Mobile updated");
    }

    void unlockUser(ATMUser* u) {
        u->locked = false;
        u->pinAttempts = 0;
        u->addHistory(timestamp() + " Account unlocked");
    }
};

// =========================================================
//                        MAIN PROGRAM
// =========================================================

int main() {
    ATMSystem bank;

    bank.loadUsers();

    // Preload one user if file empty
    if (bank.findUser(987654321) == nullptr) {
        bank.createUser(987654321, "Hardik", 1234, 50000, "9370054900");
        bank.saveUsers();
    }

    while (true) {
        system("cls");
        long acc;
        int pin;

        cout << "===== ATM LOGIN =====\n";
        cout << "Enter Account No: ";
        cin >> acc;

        cout << "Enter PIN: ";
        cin >> pin;

        ATMUser* user = bank.login(acc, pin);

        if (!user) {
            cout << "\nInvalid credentials!\n";
            Sleep(1500);
            continue;
        }

        if (user->locked) {
            cout << "\nAccount locked. Waiting 30 seconds...\n";
            Sleep(30000);
            bank.unlockUser(user);
            continue;
        }

        // AUTHENTICATED MENU
        while (true) {
            system("cls");
            cout << "===== ATM MENU =====\n";
            cout << "1. Check Balance\n";
            cout << "2. Withdraw\n";
            cout << "3. Deposit\n";
            cout << "4. Transfer\n";
            cout << "5. Change PIN\n";
            cout << "6. Update Mobile\n";
            cout << "7. Transaction History\n";
            cout << "8. Logout\n";

            int ch;
            cin >> ch;

            if (ch == 1) {
                cout << "\nBalance: ₹" << user->balance;
                Sleep(2000);
            }
            else if (ch == 2) {
                double amt;
                cout << "\nAmount: ";
                cin >> amt;
                bank.withdraw(user, amt);
            }
            else if (ch == 3) {
                double amt;
                cout << "\nAmount: ";
                cin >> amt;
                bank.deposit(user, amt);
            }
            else if (ch == 4) {
                double amt;
                long toAcc;
                cout << "\nReceiver Account No: ";
                cin >> toAcc;
                cout << "Amount: ";
                cin >> amt;
                bank.transfer(user, toAcc, amt);
            }
            else if (ch == 5) {
                int oldPin, newPin;
                cout << "\nOld PIN: ";
                cin >> oldPin;
                cout << "New PIN: ";
                cin >> newPin;
                bank.changePIN(user, oldPin, newPin);
            }
            else if (ch == 6) {
                string oldMob, newMob;
                cout << "\nOld Mobile: ";
                cin >> oldMob;
                cout << "New Mobile: ";
                cin >> newMob;
                bank.changeMobile(user, oldMob, newMob);
            }
            else if (ch == 7) {
                system("cls");
                cout << "===== Transaction History =====\n";
                for (auto& h : user->history) {
                    cout << h << endl;
                }
                system("pause");
            }
            else if (ch == 8) {
                bank.saveUsers();
                break;
            }
        }
    }

    return 0;
}
