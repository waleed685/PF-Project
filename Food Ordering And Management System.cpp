// Header Files
#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
// Namespace
using namespace std;
// Structures
struct Food {
    int id;
    string name;
    int price;
};
struct Order {
    int id;
    string customer;
    string food;
    string status;
};
// Clear Screen
void clearScreen() {
    system("cls");
}
// Pause Execution
void pauseScreen() {
    cout<<"\nPress Enter to continue...";
    cin.ignore();
    cin.get();
}
// ID Generator
int generateID() {
    return time(0);
}
// Main Admin Account Creation
void createMainAdmin() {
    ifstream in("users.txt");
    string u,p,r;
    while (in>>u>>p>>r) {
        if (r == "mainadmin") {
            in.close();
            return;
        }
    }
    in.close();
    ofstream out("users.txt", ios::app);
    out<<"mainadmin admin123 mainadmin\n";
    out.close();
}
// Customer Registration
void registerCustomer() {
    ifstream in("users.txt");
    string u,p,r;
    string newUser, newPass;
    bool exists = false;
    cout<<"Enter username: ";
    cin>>newUser;
    cout<<"Enter password: ";
    cin>>newPass;
    while (in>>u>>p>>r) {
        if (u == newUser && p == newPass) {
            exists = true;
            break;
        }
    }
    in.close();
    if (exists) {
        cout<<"Account already exists.\n";
        pauseScreen();
		clearScreen();
        return;
    }
    ofstream out("users.txt", ios::app);
    out<<newUser<<" "<<newPass<<" customer\n";
    out.close();
    cout<<"Customer registered successfully.\n";
    pauseScreen();
	clearScreen();
}
// Login
string login(string &user) {
    ifstream file("users.txt");
    string u,p,r,iu,ip;
    bool found = false;
    cout<<"Username: ";
    cin>>iu;
    cout<<"Password: ";
    cin>>ip;
    while (file>>u>>p>>r) {
        if (u == iu && p == ip) {
            cout<<"Login Successful.\n";
            user = u;
            pauseScreen();
			clearScreen();
            return r;
        }
    }
    cout<<"Wrong username or password.\n";
    pauseScreen();
	clearScreen();
    return "Invalid";
}
// Add New Users
void addUser(string role) {
    ifstream in("users.txt");
    string u,p,r;
    string nu,np;
    bool exists = false;
    cout<<"Enter username: ";
    cin>>nu;
    cout<<"Enter password: ";
    cin>>np;
    while (in>>u>>p>>r) {
        if (u == nu && p == np && r == role) {
            exists = true;
            break;
        }
    }
    in.close();
    if (exists) {
        cout<<"Account already exists.\n";
        pauseScreen();
		clearScreen();
        return;
    }
    ofstream out("users.txt", ios::app);
    out<<nu<<" "<<np<<" "<<role<<endl;
    out.close();
    cout<<"New "<<role<<" added successfully.\n";
    pauseScreen();
	clearScreen();
}
// Remove Existing User
void removeUser(string role) {
    ifstream in("users.txt");
    ofstream out("temp.txt");
    string u,p,r,target;
    bool found = false;
    cout<<"Enter username to remove: ";
    cin>>target;
    while (in>>u>>p>>r) {
        if (u == "mainadmin") {
            out<<u<<" "<<p<<" "<<r<<endl;
        }
        else if (u == target && r == role) {
            found = true;
        }
        else {
            out<<u<<" "<<p<<" "<<r<<endl;
        }
    }
    in.close();
    out.close();
    remove("users.txt");
    rename("temp.txt", "users.txt");
    if (found) {
        cout<<"User removed successfully.\n";
        pauseScreen();
		clearScreen();
	}
    else {
        cout<<"User does not exist.\n";
        pauseScreen();
		clearScreen();
	}
}
// View Users
void viewUsersByRole(string role) {
    ifstream in("users.txt");
    string u,p,r;
    bool found = false;
    if (!in) {
        cout<<"User file not found.\n";
        pauseScreen();
        clearScreen();
        return;
    }
    cout<<"\n----- LIST OF "<<role<<"s -----\n";
    while (in>>u>>p>>r) {
        if (r == role) {
            cout<<"Username: "<<u<<endl;
            found = true;
        }
    }
    in.close();
    if (!found) {
        cout<<"No "<<role<<" found.\n";
    }
    pauseScreen();
    clearScreen();
}
// Delete Your Own Account
void deleteOwnAccount(string user) {
    ifstream in("users.txt");
    ofstream out("temp.txt");
    string u,p,r;
    while (in>>u>>p>>r) {
        if (u != user) {
            out<<u<<" "<<p<<" "<<r<<endl;
        }
    }
    in.close();
    out.close();
    remove("users.txt");
    rename("temp.txt", "users.txt");
    cout<<"Account deleted.\n";
    pauseScreen();
	clearScreen();
}
// Add New Food Item
void addFood() {
    ifstream in("food.txt");
    Food f;
    string fname;
    int price;
    bool exists = false;
    cout<<"Food name: ";
    cin>>fname;
    while (in>>f.id>>f.name>>f.price) {
        if (f.name == fname) {
            exists = true;
            break;
        }
    }
    in.close();
    if (exists) {
        cout<<"Food already exists.\n";
        pauseScreen();
		clearScreen();
        return;
    }
    do {
    	cout<<"Price: ";
    	cin>>price;
    	bool valid=false;
	    do {
	        if(cin.fail()) {
	            cout<<"Invalid Input! Please Enter an Integer.\n";
	            cin.clear();
	            cin.ignore(1000,'\n');
	            cout<<"Price: ";
    			cin>>price;
	        } else {
	            valid = true;
	        }
	    } while (!valid);
	} while (price<0);
    ofstream out("food.txt", ios::app);
    out<<generateID()<<" "<<fname<<" "<<price<<endl;
    out.close();
    cout<<"Food added successfully.\n";
    pauseScreen();
	clearScreen();
}
// Remove Existing Food
void removeFood() {
    ifstream in("food.txt");
    ofstream out("temp.txt");
    Food f;
    int id;
    bool found = false;
    bool valid=false;
    cout<<"Enter food ID: ";
    cin>>id;
	do {
	    if(cin.fail()) {
	        cout<<"Invalid Input! Please Enter an Integer.\n";
	        cin.clear();
	        cin.ignore(1000,'\n');
	        cout<<"Enter food ID: ";
    		cin>>id;
	    } else {
	        valid = true;
	    }
	} while (!valid);
    while (in>>f.id>>f.name>>f.price) {
        if (f.id == id) {
            found = true;
        } else {
            out<<f.id<<" "<<f.name<<" "<<f.price<<endl;
        }
    }
    in.close();
    out.close();
    remove("food.txt");
    rename("temp.txt", "food.txt");
    if (found) {
        cout<<"Food removed successfully.\n";
        pauseScreen();
		clearScreen();
	}
    else
        cout<<"Food does not exist.\n";
        pauseScreen();
		clearScreen();
}
// View All Food Items
void viewFood() {
    ifstream file("food.txt");
    Food f;
    cout<<"\n--- FOOD MENU ---\n";
    while (file>>f.id>>f.name>>f.price) {
        cout<<f.id<<" | "<<f.name<<" | Rs."<<f.price<<endl;
    }
    file.close();
    pauseScreen();
	clearScreen();
}
// Place An Order
void placeOrder(string customer) {
    ifstream fin("food.txt");
    string fname;
    Food f;
    bool found = false;
    cout<<"Food name: ";
    cin>>fname;
    while (fin>>f.id>>f.name>>f.price) {
        if (f.name == fname) {
            found = true;
            break;
        }
    }
    fin.close();
    if (!found) {
        cout<<"Food does not exist.\n";
        pauseScreen();
		clearScreen();
        return;
    }
    ofstream out("orders.txt", ios::app);
    out<<generateID()<<" "<<customer<<" "<<fname<<" Preparing\n";
    out.close();
    cout<<"Order placed successfully.\n";
    pauseScreen();
	clearScreen();
}
// View Total Bill
void viewTotalBill(string username) {
    ifstream orders("orders.txt");
    ifstream food("food.txt");
    if (!orders || !food) {
        cout<<"Required files not found.\n";
        pauseScreen();
        clearScreen();
        return;
    }
    Order o;
    Food f;
    int total = 0;
    bool hasOrders = false;
    while (orders>>o.id>>o.customer>>o.food>>o.status) {
        if (o.customer == username) {
            hasOrders = true;
            food.clear();
            food.seekg(0);
            while (food>>f.id>>f.name>>f.price) {
                if (f.name == o.food) {
                    total += f.price;
                    break;
                }
            }
        }
    }
    orders.close();
    food.close();
    if (!hasOrders) {
        cout<<"No orders found for user: "<<username<<endl;
    } else {
        cout<<"Total bill for "<<username<<" is Rs. "<<total<<endl;
    }
    pauseScreen();
    clearScreen();
}
// View All Orders
void viewOrders() {
    ifstream file("orders.txt");
    Order o;
    cout<<"\n--- ORDERS ---\n";
    while (file>>o.id>>o.customer>>o.food>>o.status) {
        cout<<o.id<<" | "<<o.customer<<" | "
             <<o.food<<" | "<<o.status<<endl;
    }
    file.close();
    pauseScreen();
	clearScreen();
}
// Change Order Status
void changeOrderStatus() {
    ifstream in("orders.txt");
    ofstream out("temp.txt");
    Order o;
    int id;
    string status;
    bool found = false;
    cout<<"Order ID: ";
    cin>>id;
    bool valid=false;
	do {
	    if(cin.fail()) {
	        cout<<"Invalid Input! Please Enter an Integer.\n";
	        cin.clear();
	        cin.ignore(1000,'\n');
	        cout<<"Order ID: ";
    		cin>>id;
	    } else {
	        valid = true;
	    }
	} while (!valid);
    cout<<"Enter status (Preparing / Ready): ";
    cin>>status;
    if (status != "Preparing" && status != "Ready") {
        cout<<"Invalid status.\n";
        pauseScreen();
		clearScreen();
        return;
    }
    while (in>>o.id>>o.customer>>o.food>>o.status) {
        if (o.id == id) {
            o.status = status;
            found = true;
        }
        out<<o.id<<" "<<o.customer<<" "<<o.food<<" "<<o.status<<endl;
    }
    in.close();
    out.close();
    remove("orders.txt");
    rename("temp.txt", "orders.txt");
    if (found) {
        cout<<"Order status updated.\n";
        pauseScreen();
		clearScreen();
	}
    else {
        cout<<"Order not found.\n";
        pauseScreen();
		clearScreen();
	}
}
// Cancel An Order
void cancelOrder() {
    ifstream in("orders.txt");
    ofstream out("temp.txt");
    Order o;
    int id;
    bool found = false;
    bool valid=false;
    cout<<"Order ID: ";
    cin>>id;
	do {
	    if(cin.fail()) {
	        cout<<"Invalid Input! Please Enter an Integer.\n";
	        cin.clear();
	        cin.ignore(1000,'\n');
	        cout<<"Order ID: ";
    		cin>>id;
	    } else {
	        valid = true;
	    }
	} while (!valid);
    while (in>>o.id>>o.customer>>o.food>>o.status) {
        if (o.id == id) {
            found = true;
        } else {
            out<<o.id<<" "<<o.customer<<" "<<o.food<<" "<<o.status<<endl;
        }
    }
    in.close();
    out.close();
    remove("orders.txt");
    rename("temp.txt", "orders.txt");
    if (found) {
        cout<<"Order cancelled successfully.\n";
        pauseScreen();
		clearScreen();
	}
    else
        cout<<"Order does not exist.\n";
        pauseScreen();
		clearScreen();
}
// Customer Menu
void customerMenu(string user) {
    int c;
    do {
    	clearScreen();
    	cout<<"\n\n";
    	cout << " ________________________________________________________________________________________________________________________ " << endl;
	    cout << " ||____________________________________________________________________________________________________________________|| " << endl;
	    cout << " || __        _______ _     ____ ___  __  __ _____    ____ _   _ ____ _____ ___  __  __ _____ ____                     ||" << endl;
	    cout << " || \\ \\      / / ____| |   / ___/ _ \\|  \\/  | ____|  / ___| | | / ___|_   _/ _ \\|  \\/  | ____|  _ \\                    ||" << endl;
	    cout << " ||  \\ \\ /\\ / /|  _| | |  | |  | | | | |\\/| |  _|   | |   | | | \\___ \\ | || | | | |\\/| |  _| | |_) |                   ||" << endl;
	    cout << " ||   \\ V  V / | |___| |__| |__| |_| | |  | | |___  | |___| |_| |___) || || |_| | |  | | |___|  _ <                    ||" << endl;
	    cout << " ||    \\_ /\\_/ |_____|_____\\____\\___/|_|  |_|_____|  \\____\\___/ |____/ |_| \\___/|_|  |_|_____|_| \\_\\                   ||" << endl;
	    cout << " ||____________________________________________________________________________________________________________________|| " << endl;
	    cout << " ||____________________________________________________________________________________________________________________|| " << endl;
        cout<<"\n1.View Food\n2.Place Order\n3.View Orders\n"
     		<<"4.Cancel Order\n5.View Total Bill\n"
			<<"6.Delete Account\n0.Logout\nChoice: ";
        cin>>c;
        if (c == 1)
			viewFood();
        else if (c == 2)
			placeOrder(user);
        else if (c == 3)
			viewOrders();
        else if (c == 4)
			cancelOrder();
        else if (c == 5)
    		viewTotalBill(user);
		else if (c == 6) {
    		deleteOwnAccount(user);
    		break;
		} else if (c != 0)
			cout<<"Invalid choice\n";
    } while (c != 0);
	clearScreen();
}
// Manager Menu
void managerMenu(string user) {
    int c;
    do {
    	clearScreen();
    	cout<<"\n\n";
    	cout << " ______________________________________________________________________________________________________ " << endl;
	    cout << " ||__________________________________________________________________________________________________|| " << endl;
	    cout << " || __        _______ _     ____ ___  __  __ _____   __  __    _    _   _    _    ____ _____ ____    ||" << endl;
	    cout << " || \\ \\      / / ____| |   / ___/ _ \\|  \\/  | ____| |  \\/  |  / \\  | \\ | |  / \\  / ___| ____|  _ \\   ||" << endl;
	    cout << " ||  \\ \\ /\\ / /|  _| | |  | |  | | | | |\\/| |  _|   | |\\/| | / _ \\ |  \\| | / _ \\| |  _|  _| | |_) |  ||" << endl;
	    cout << " ||   \\ V  V / | |___| |__| |__| |_| | |  | | |___  | |  | |/ ___ \\| |\\  |/ ___ \\ |_| | |___|  _ <   ||" << endl;
	    cout << " ||    \\_/\\_/  |_____|_____\\____\\___/|_|  |_|_____| |_|  |_/_/   \\_\\_| \\_/_/   \\_\\____|_____|_| \\_\\  ||" << endl;
	    cout << " ||__________________________________________________________________________________________________|| " << endl;
	    cout << " ||__________________________________________________________________________________________________|| " << endl;
        cout<<"\n1.Add Customer\n2.Remove Customer\n3.View Customers\n4.Add Food\n";
        cout<<"5.Remove Food\n6.View Food\n7.View Orders\n8.Change Order Status\n";
        cout<<"9.Cancel Order\n10.View Customer Bill\n11.Delete Account\n0.Logout\nChoice: ";
        cin>>c;
        if (c == 1)
			addUser("customer");
        else if (c == 2)
			removeUser("customer");
		else if (c == 3)
			viewUsersByRole("customer");
        else if (c == 4)
			addFood();
        else if (c == 5)
			removeFood();
        else if (c == 6)
			viewFood();
        else if (c == 7)
			viewOrders();
        else if (c == 8)
			changeOrderStatus();
        else if (c == 9)
			cancelOrder();
		else if (c == 10) {
    		string uname;
    		cout<<"Enter customer username: ";
    		cin>>uname;
    		viewTotalBill(uname);
			}
		else if (c == 11) {
			deleteOwnAccount(user);
			break;
			}
        else if (c != 0)
			cout<<"Invalid choice\n";
    } while (c != 0);
	clearScreen();
}
// Admin Menu
void adminMenu(string user, bool mainAdmin) {
    int c;
    do {
    	clearScreen();
        if (mainAdmin) {
        	cout<<"\n\n";
        	cout << " ___________________________________________________________________________________________________________________________________________________________________ " << endl;
		    cout << " ||_______________________________________________________________________________________________________________________________________________________________|| " << endl;
		    cout << " || __        _______ _     ____ ___  __  __ _____       _    ____  __  __ ___ _   _ ___ ____ _____ ____     _    _____ ___  ____                                 ||" << endl;
		    cout << " || \\ \\      / / ____| |   / ___/ _ \\|  \\/  | ____|     / \\  |  _ \\|  \\/  |_ _| \\ | |_ _/ ___|_   _|  _ \\   / \\  |_   _/ _ \\|  _ \\                                ||" << endl;
		    cout << " ||  \\ \\ /\\ / /|  _| | |  | |  | | | | |\\/| |  _|      / _ \\ | | | | |\\/| || ||  \\| || |\\___ \\ | | | |_) | / _ \\   | || | | | |_) |                               ||" << endl;
		    cout << " ||   \\ V  V / | |___| |__| |__| |_| | |  | | |___    / ___ \\| |_| | |  | || || |\\  || | ___) || | |  _ < / ___ \\  | || |_| |  _ <                                ||" << endl;
		    cout << " ||    \\_/\\_/  |_____|_____\\____\\___/|_|  |_|_____|  /_/   \\_\\____/|_|  |_|___|_| \\_|___|____/ |_| |_| \\_/_/   \\_\\ |_| \\___/|_| \\_\\                               ||" << endl;
		    cout << " ||_______________________________________________________________________________________________________________________________________________________________|| " << endl;
		    cout << " ||_______________________________________________________________________________________________________________________________________________________________|| " << endl;
			cout<<"\n1.Add Admin\n2.Remove Admin\n3.View Admins\n4.Add Manager\n"
				<<"5.Remove Manager\n6.View Managers\n7.Add Customer\n8.Remove Customer\n"
				<<"9.View Customers\n10.Add Food\n11.Remove Food\n12.View Food\n"
				<<"13.View Orders\n14.Change Order Status\n15.Cancel Order\n"
				<<"16.View User Bill\n0.Logout\nChoice: ";
        } else {
        	cout<<"\n\n";
        	cout << " _____________________________________________________________________________________________ " << endl;
		    cout << " ||_________________________________________________________________________________________|| " << endl;
		    cout << " || __        _______ _     ____ ___  __  __ _____       _    ____  __  __ ___ _   _        ||" << endl;
		    cout << " || \\ \\      / / ____| |   / ___/ _ \\|  \\/  | ____|     / \\  |  _ \\|  \\/  |_ _| \\ | |       ||" << endl;
		    cout << " ||  \\ \\ /\\ / /|  _| | |  | |  | | | | |\\/| |  _|      / _ \\ | | | | |\\/| || ||  \\| |       ||" << endl;
		    cout << " ||   \\ V  V / | |___| |__| |__| |_| | |  | | |___    / ___ \\| |_| | |  | || || |\\  |       ||" << endl;
		    cout << " ||    \\_/\\_/  |_____|_____\\____\\___/|_|  |_|_____|  /_/   \\_\\____/|_|  |_|___|_| \\_|       ||" << endl;
		    cout << " ||_________________________________________________________________________________________|| " << endl;
		    cout << " ||_________________________________________________________________________________________|| " << endl;
            cout<<"\n1.Add Manager\n2.Remove Manager\n3.View Managers\n4.Add Customer\n"
				<<"5.Remove Customer\n6.View Customers\n7.Add Food\n8.Remove Food\n"
				<<"9.View Food\n10.View Orders\n11.Change Order Status\n12.Cancel Order\n"
				<<"13.View User Bill\n14.Delete Account\n0.Logout\nChoice: ";
        }
        cin>>c;
        if (mainAdmin) {
            if (c == 1)
				addUser("admin");
            else if (c == 2)
				removeUser("admin");
			else if (c == 3)
				viewUsersByRole("admin");
			else if (c == 4)
				addUser("manager");
            else if (c == 5)
				removeUser("manager");
			else if (c == 6)
				viewUsersByRole("manager");
            else if (c == 7)
				addUser("customer");
            else if (c == 8)
				removeUser("customer");
			else if (c == 9)
				viewUsersByRole("customer");
            else if (c == 10)
				addFood();
            else if (c == 11)
				removeFood();
            else if (c == 12)
				viewFood();
            else if (c == 13)
				viewOrders();
            else if (c == 14)
				changeOrderStatus();
            else if (c == 15)
				cancelOrder();
			else if (c==16){
    			string uname;
    			cout<<"Enter customer username: ";
    			cin>>uname;
    			viewTotalBill(uname);
				}
            else if (c != 0)
				cout<<"Invalid choice\n";
        } else {
            if (c == 1)
				addUser("manager");
            else if (c == 2)
				removeUser("manager");
			else if (c == 3)
				viewUsersByRole("manager");
            else if (c == 4)
				addUser("customer");
            else if (c == 5)
				removeUser("customer");
			else if (c == 6)
				viewUsersByRole("customer");
            else if (c == 7)
				addFood();
            else if (c == 8)
				removeFood();
            else if (c == 9)
				viewFood();
            else if (c == 10)
				viewOrders();
            else if (c == 11)
				changeOrderStatus();
            else if (c == 12)
				cancelOrder();
			else if (c == 13) {
    			string uname;
    			cout<<"Enter customer username: ";
    			cin>>uname;
    			viewTotalBill(uname);
				}
            else if (c == 14) {
				deleteOwnAccount(user);
				break;
				}
            else if (c != 0)
				cout<<"\nInvalid choice\n";
        }
    } while (c != 0);
	clearScreen();
}
// Main Function
int main() {
    createMainAdmin();
    int choice;
    string role,user;
    do {
    	cout<<" ____________________________________________________________________________________________" << endl;
	    cout<<" ||________________________________________________________________________________________||" << endl;
	    cout<<" ||                                                                                        ||" << endl;
	    cout<<" ||  ______ ___   ___  ____      ___  ____  ____  _____ ____  ___ _   _  ____              ||" << endl;
	    cout<<" || |  ____/ _ \\ / _ \\|  _ \\    / _ \\|  _ \\|  _ \\| ____|  _ \\|_ _| \\ | |/ ___|             ||" << endl;
	    cout<<" || | |_  | | | | | | | | | |  | | | | |_) | | | |  _| | |_) || ||  \\| | |  _              ||" << endl;
	    cout<<" || |  _| | |_| | |_| | |_| |  | |_| |  _ <| |_| | |___|  _ < | || |\\  | |_| |             ||" << endl;
	    cout<<" || |_|    \\___/ \\___/|____/    \\___/|_| \\_\\____/|_____|_| \\_\\___|_| \\_|\\____|             ||" << endl;
	    cout<<" ||                                                                                        ||" << endl;
	    cout<<" ||      _   _   _ ____     __  __    _    _   _    _    ____ _____ __  __ _____ _   _     ||" << endl;
	    cout<<" ||     / \\ | \\ | |  _ \\   |  \\/  |  / \\  | \\ | |  / \\  / ___| ____|  \\/  | ____| \\ | |    ||" << endl;
	    cout<<" ||    / _ \\|  \\| | | | |  | |\\/| | / _ \\ |  \\| | / _ \\| |  _|  _| | |\\/| |  _| |  \\| | T  ||" << endl;
	    cout<<" ||   / ___ \\ |\\  | |_| |  | |  | |/ ___ \\| |\\  |/ ___ \\ |_| | |___| |  | | |___| |\\  |    ||" << endl;
	    cout<<" ||  /_/   \\_\\_| \\_|____/  |_|  |_/_/   \\_\\_| \\_/_/   \\_\\____|_____|_|  |_|_____|_| \\_|    ||" << endl;
	    cout<<" ||                                                                                        ||" << endl;
	    cout<<" ||                    ____ __   __ ____ _____ _____ __  __                                ||" << endl;
	    cout<<" ||                   / ___|\\ \\ / // ___|_   _| ____|  \\/  |                               ||" << endl;
	    cout<<" ||                   \\___ \\ \\ V / \\___ \\ | | |  _| | |\\/| |                               ||" << endl;
	    cout<<" ||                    ___) | | |   ___) || | | |___| |  | |                               ||" << endl;
	    cout<<" ||                   |____/  |_|  |____/ |_| |_____|_|  |_|                               ||" << endl;
	    cout<<" ||                                                                                        ||" << endl;
	    cout<<" ||________________________________________________________________________________________|| " << endl;
	    cout<<" ||________________________________________________________________________________________|| " << endl;
    	cout<<"\n1. Login\n2. Register (As Customer)\n0. Exit\nChoice: ";
        cin>>choice;
        bool valid=false;
	    do {
	        if(cin.fail()) {
	            cout<<"\nInvalid Input! Please Enter an Integer.\n";
	            cin.clear();
	            cin.ignore(1000,'\n');
	            pauseScreen();
				clearScreen();
				cout<<" ____________________________________________________________________________________________" << endl;
			    cout<<" ||________________________________________________________________________________________||" << endl;
			    cout<<" ||                                                                                        ||" << endl;
			    cout<<" ||  ______ ___   ___  ____      ___  ____  ____  _____ ____  ___ _   _  ____              ||" << endl;
			    cout<<" || |  ____/ _ \\ / _ \\|  _ \\    / _ \\|  _ \\|  _ \\| ____|  _ \\|_ _| \\ | |/ ___|             ||" << endl;
			    cout<<" || | |_  | | | | | | | | | |  | | | | |_) | | | |  _| | |_) || ||  \\| | |  _              ||" << endl;
			    cout<<" || |  _| | |_| | |_| | |_| |  | |_| |  _ <| |_| | |___|  _ < | || |\\  | |_| |             ||" << endl;
			    cout<<" || |_|    \\___/ \\___/|____/    \\___/|_| \\_\\____/|_____|_| \\_\\___|_| \\_|\\____|             ||" << endl;
			    cout<<" ||                                                                                        ||" << endl;
			    cout<<" ||      _   _   _ ____     __  __    _    _   _    _    ____ _____ __  __ _____ _   _     ||" << endl;
			    cout<<" ||     / \\ | \\ | |  _ \\   |  \\/  |  / \\  | \\ | |  / \\  / ___| ____|  \\/  | ____| \\ | |    ||" << endl;
			    cout<<" ||    / _ \\|  \\| | | | |  | |\\/| | / _ \\ |  \\| | / _ \\| |  _|  _| | |\\/| |  _| |  \\| | T  ||" << endl;
			    cout<<" ||   / ___ \\ |\\  | |_| |  | |  | |/ ___ \\| |\\  |/ ___ \\ |_| | |___| |  | | |___| |\\  |    ||" << endl;
			    cout<<" ||  /_/   \\_\\_| \\_|____/  |_|  |_/_/   \\_\\_| \\_/_/   \\_\\____|_____|_|  |_|_____|_| \\_|    ||" << endl;
			    cout<<" ||                                                                                        ||" << endl;
			    cout<<" ||                    ____ __   __ ____ _____ _____ __  __                                ||" << endl;
			    cout<<" ||                   / ___|\\ \\ / // ___|_   _| ____|  \\/  |                               ||" << endl;
			    cout<<" ||                   \\___ \\ \\ V / \\___ \\ | | |  _| | |\\/| |                               ||" << endl;
			    cout<<" ||                    ___) | | |   ___) || | | |___| |  | |                               ||" << endl;
			    cout<<" ||                   |____/  |_|  |____/ |_| |_____|_|  |_|                               ||" << endl;
			    cout<<" ||                                                                                        ||" << endl;
			    cout<<" ||________________________________________________________________________________________|| " << endl;
			    cout<<" ||________________________________________________________________________________________|| " << endl;
	            cout<<"\n1. Login\n2. Register (As Customer)\n0. Exit\nChoice: ";
    			cin>>choice;
	        } else {
	            valid = true;
	        }
	    } while (!valid);
        if (choice == 2)
			registerCustomer();
        else if (choice == 1) {
            role = login(user);
            if (role == "customer")
				customerMenu(user);
            else if (role == "manager")
				managerMenu(user);
            else if (role == "admin")
				adminMenu(user, false);
            else if (role == "mainadmin")
				adminMenu(user, true);
            else 
				cout<<"Invalid login\n";
        }
        else if (choice != 0) {
            cout<<"\nInvalid choice\n";
            pauseScreen();
			clearScreen();
        }
    } while (choice != 0);
    return 0;
}