#include <iostream>
#include <fstream>
#include <vector>

using namespace std;


class UserRecord {
public:
    int accountNumber;
    string clientName;
    string secureCode;
    double moneyAmount;


    UserRecord(int num, string name, string pin, double cash) {
        accountNumber = num;
        clientName = name;
        secureCode = pin;
        moneyAmount = cash;
    }

 
    		void showFunds() {
        		cout << "\nAvailable Funds: $" << moneyAmount << endl;
    	}
    

    		void addCash(double amount) {
        		moneyAmount += amount;
      		  	cout << "Success: Money added to profile." << endl;
    	}

    		void takeCash(double amount) {
        		if (amount > moneyAmount) {
            	cout << "Error: Not enough funds available!" << endl;
        } 	
				else {
            	moneyAmount -= amount;
            	cout << "Success: Withdrawal complete." << endl;
        }
    }

    void updateCode(string newPin) {
        secureCode = newPin;
        cout << "Success: Security code altered." << endl;
    }
};

// Simplified standalone function to rewrite the database
void updateDatabase(vector<UserRecord> list) {
    ofstream fileWriter("accounts.txt");
    
    for (int k = 0; k < list.size(); k++) {
        fileWriter << list[k].accountNumber << " "
                   << list[k].clientName << " "
                   << list[k].secureCode << " "
                   << list[k].moneyAmount << endl;
    }
    fileWriter.close();
}

int main() {
    vector<UserRecord> customerList;
    ifstream fileReader("accounts.txt");

    int tempId;
    string tempName, tempPin;
    double tempBal;

    // Pull database data safely
    while (fileReader >> tempId >> tempName >> tempPin >> tempBal) {
        UserRecord temporaryProfile(tempId, tempName, tempPin, tempBal);
        customerList.push_back(temporaryProfile);
    }
    fileReader.close();

    string typedName, typedPin;
    int targetIndex = -1;

    cout << "--- BANKING PORTAL ---" << endl;
    cout << "User ID Name: ";
    cin >> typedName;
    cout << "Security Pin: ";
    cin >> typedPin;

    // Simple index lookup loop
    for (int idx = 0; idx < customerList.size(); idx++) {
        if (customerList[idx].clientName == typedName && customerList[idx].secureCode == typedPin) {
            targetIndex = idx;
            break; 
        }
    }

    // Kill program if matching index isn't found
    if (targetIndex == -1) {
        cout << "Login Mismatch. Shutting down system link." << endl;
        return 0;
    }

    cout << "\nWelcome back, " << customerList[targetIndex].clientName << "!" << endl;

    int actionSelection = 0;
    double cashValue = 0.0;
    string alteredPin;

    while (actionSelection != 5) {
        cout << "\n--- OPTIONS MENU ---" << endl;
        cout << "1. View Balance" << endl;
        cout << "2. Make Deposit" << endl;
        cout << "3. Make Withdrawal" << endl;
        cout << "4. Modify Security Pin" << endl;
        cout << "5. Exit" << endl;
        cout << "Select: ";
        cin >> actionSelection;

        switch (actionSelection) {
            case 1:
                customerList[targetIndex].showFunds();
                break;

            case 2:
                cout << "Enter deposit amount: ";
                cin >> cashValue;
                customerList[targetIndex].addCash(cashValue);
                updateDatabase(customerList);
                break;

            case 3:
                cout << "Enter withdrawal amount: ";
                cin >> cashValue;
                customerList[targetIndex].takeCash(cashValue);
                updateDatabase(customerList);
                break;

            case 4:
                cout << "Type new pin structure: ";
                cin >> alteredPin;
                customerList[targetIndex].updateCode(alteredPin);
                updateDatabase(customerList);
                break;

            case 5:
                cout << "Exiting. Thank you for choosing us." << endl;
                break;

            default:
                cout << "Invalid code entered. Try again." << endl;
                break;
        }
    }

    return 0;
}