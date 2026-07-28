#include <iostream>
#include <fstream>
#include <string>

using namespace std;

class temp {
    string userName, Email, password;
    fstream file;

public:
    void login() {
        string searchName, searchPass;
        bool found = false;

        cout << "-----LOGIN-----" << endl;
        cout << "Enter your Username: ";
        cin >> searchName;
        cout << "Enter your password: ";
        cin >> searchPass;

        file.open("loginData.txt", ios::in);
        if (!file) {
            cout << "No existing accounts found. Please sign up first." << endl;
            return;
        }

        // Standard, robust way to read formatted file data
        while (getline(file, userName, '*') &&
               getline(file, Email, '*') &&
               getline(file, password, '\n')) {
            
            if (userName == searchName) {
                found = true;
                if (password == searchPass) {
                    cout << "\nAccount Login successful...!" << endl;
                    cout << "Username : " << userName << endl;
                    cout << "Email    : " << Email << endl;
                } else {
                    cout << "Password is incorrect.." << endl;
                }
                break; // Stop loop once user is found
            }
        }

        if (!found) {
            cout << "Username not found.." << endl;
        }

        file.close();
    }

    void signUp() {
        cout << "Enter your Username : ";
        cin >> userName;
        cout << "Enter your Email id : ";
        cin >> Email;
        cout << "Enter your password : ";
        cin >> password;

        file.open("loginData.txt", ios::out | ios::app);
        file << userName << "*" << Email << "*" << password << endl;
        file.close();

        cout << "Sign-up successful!" << endl;
    }

    void forgetPassword() {
        string searchName, searchEmail, newPassword;
        bool found = false;

        cout << "Enter your Username : ";
        cin >> searchName;
        cout << "Enter email : ";
        cin >> searchEmail;

        file.open("loginData.txt", ios::in);
        if (!file) {
            cout << "No file found." << endl;
            return;
        }

        fstream tempFile;
        tempFile.open("temp.txt", ios::out);

        while (getline(file, userName, '*') &&
               getline(file, Email, '*') &&
               getline(file, password, '\n')) {

            if (userName == searchName && Email == searchEmail) {
                found = true;
                cout << "Account found!!" << endl;
                cout << "Enter your new password: ";
                cin >> newPassword;

                // Write the updated password to the temp file
                tempFile << userName << "*" << Email << "*" << newPassword << endl;
            } else {
                // Keep existing user records intact
                tempFile << userName << "*" << Email << "*" << password << endl;
            }
        }

        file.close();
        tempFile.close();

        // Replace original database file with updated temporary file
        remove("loginData.txt");
        rename("temp.txt", "loginData.txt");

        if (found) {
            cout << "Password updated successfully!" << endl;
        } else {
            cout << "Account not found or email mismatch.." << endl;
        }
    }
};

int main() {
    char choice;
    temp t1;

    do {
        cout << "\n1. Login" << endl;
        cout << "2. Sign-up" << endl;
        cout << "3. Forgot Password" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case '1':
                t1.login();
                break;
            case '2':
                t1.signUp();
                break;
            case '3':
                t1.forgetPassword();
                break;
            case '4':
                return 0;
            default:
                cout << "Invalid selection." << endl;
        }
    } while (choice != '4');

    return 0;
}