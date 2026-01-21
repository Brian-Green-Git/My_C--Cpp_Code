#include <iostream>
#include <set>
#include <map>
#include <string>
#include <ctime>
#include <cstdlib>
#include <iomanip>
using namespace std;

class Bank
{
private:
	struct Defaultuser
	{
		string username;
		int pin;
	};
	map<string, int> Clientuserdetails;
	map<string, int> Clientbalance;
	float constructBalance = 0.0;
public:
	Bank(string Default = "Defaultuser", int Defaultpin = 12345);
	void setdetails(string, int);
	bool checkdefaultuser(string, int);
	Defaultuser user;
	bool checkexistinguser();
	int getclientpin(string);
	bool checkpin(string, int);
	void setclientbalance(string);
	long int getclientbalance(string);
	long int updateclientbalance(int, string, int);
	void getclientuserdetails();
	bool editclientpin(int, string, int);
};

Bank a;
void maindisplay(int);
int randompin();
void dis()
{
	cout << "Hello and welcome to ABC Banking!" << endl;
	cout << "Please select user status:" << endl;
	cout << "\tSelect 1. for Client." << endl;
	cout << "\tSelect 2. for Private access. " << endl;
	cout << "\tSelect 3. to terminate system." << endl;
}
void dis1()
{
	cout << "Welcome to ABC banking's client user interface." << endl;
	cout << "Please select: " << endl;
	cout << "\t1. login to existing account. " << endl;
	cout << "\t2. create new account. " << endl;
	cout << "\t3. to exit." << endl;
}

int main()
{
	int input;
	do {
		dis();
		cin >> input;
		if (input < 3)
			maindisplay(input);
	} while (input < 3);
	
}

Bank::Bank(string Default, int Defaultpin)
{
	user.username = Default;
	user.pin = Defaultpin;
}
void Bank::setdetails(string username, int pin)
{
	Clientuserdetails.insert({ username, pin });
}
bool Bank::checkdefaultuser(string userin, int pin)
{
	if (userin != user.username && pin != user.pin) return false;
	else return true;
}
bool Bank::checkexistinguser()
{
	return Clientuserdetails.empty();
}
int Bank::getclientpin(string input)
{
	return Clientuserdetails[input];
}
bool Bank::checkpin(string input, int pin)
{
	if (Clientuserdetails[input] == pin) return true;
	else return false;
}
void Bank::setclientbalance(string input)
{
	Clientbalance.insert({ input, constructBalance });
}
long int Bank::getclientbalance(string input)
{
	return Clientbalance[input];
}
long int Bank::updateclientbalance(int a, string input, int amount)
{
	int existingamount, newamount;
	if (a == 2)
		Clientbalance[input] = Clientbalance[input] + amount;
	if (a == 1)
	{
		existingamount = Clientbalance[input];
		newamount = existingamount - amount;
		Clientbalance[input] = newamount;
	}
	return Clientbalance[input];
}
void Bank::getclientuserdetails()
{
	for (map<string, int>::iterator it = Clientuserdetails.begin(); it != Clientuserdetails.end(); it++)
	{
		int i = 0;
		cout << fixed << "Username: " << it->first << setw(10) <<" ### Pin: " << it->second << endl;
		for (map<string, int>::iterator ite = Clientbalance.begin(); ite != Clientbalance.end(); ite++)
		{
			while (i < 1)
			{
				cout << setprecision(2) << "Balance: R " << ite->second << endl;
				i++;
			}
		}
	}
}
bool Bank::editclientpin(int inputpin, string user , int newpin)
{
	if (Clientuserdetails[user] != inputpin) return false;
	else if (Clientuserdetails[user] == inputpin)
	{
		return true;
		if (newpin != NULL)
			Clientuserdetails[user] = newpin;
	}
}
void maindisplay(int input)
{
	string user, username;
	int pin, choice, accchoice, amount;
	switch (input)
	{
	case 1:
		do {
			dis1();
			cin >> choice;
			if (choice == 1)
			{
				if (a.checkexistinguser() == true)
					cout << "There are no existing users in the system! " << endl << endl;
				else
				{
					printf("Welcome back to ABC Banking, to access your account please enter your username: ");
					cin >> username;
					printf("Enter your pin: ");
					cin >> pin;
					if (a.checkpin(username, pin) == true)
					{
						cout << "\nWelcome, " << username << endl;
						cout << "How can we help you today!" << endl;
						do {
							cout << endl << "\t1. Balance check.\n\t2.Withdrawal.\n\t3.Deposit.\n\t4.Change pin.\n\t5.Exit\n";
							cin >> accchoice;
							switch (accchoice)
							{
							case 1:
								cout << "Your balance is: " << a.getclientbalance(username) << endl;
								break;
							case 2:
								if (a.getclientbalance(username) == 0)
									cout << "Your balance is: R 0.00\n\tYou cannot withdraw any cash at the moment.\n";
								else
								{
									cout << "How much would you like to withdraw today?\n";
									cin >> amount;
									a.updateclientbalance(1, username, amount);
									cout << "You have successfully Withdrawn: R " << amount << endl;
								}
								break;
							case 3:
								cout << "How much would you like to deposit?\n";
								cin >> amount;
								a.updateclientbalance(2, username, amount);
								cout << "You have successfully deposited: R " << amount << endl;
								break;
							case 4:
								int confirm_pin;
								cout << "You have chosen to edit your pin.\nPlease enter your username: ";
								cin >> username;
								cout << "To change your pin please confirm your existing pin : \n";
								cin >> confirm_pin;
								if (a.editclientpin(confirm_pin, username, NULL) == false)
									cout << "Pin cannot be confirmed! " << endl;
								else if (a.editclientpin(confirm_pin, username, NULL) == true)
								{
									int newpin, confnewpin;
									cout << "Please input your new pin: ";
									cin >> newpin;
									cout << "please confirm your new pin: ";
									cin >> confnewpin;
									if (newpin != confnewpin)
										cout << "Entered pins are not the same. " << endl;
									else
									{
										cout << "Your pin as been successfully updated. " << endl;
										cout << "New pin: " << a.editclientpin(confirm_pin, username, confnewpin);
									}
								}
							}
						} while (accchoice < 5);
					}
					else
						cout << "Incorrect username or pin. Please try again." << endl << endl;
				}
			}
			else if (choice == 2)
			{
				cout << "To create a new account. Please create a unique Username: ";
				cin >> username;
				a.setdetails(username, randompin());
				a.setclientbalance(username);
				cout << "Account successfully created!" << endl << "Username: " << username;
				cout << endl << "Pin: " << a.getclientpin(username) << endl;
			}
		} while (choice < 3);
		break;
	case 2:
		cout << "Private access requires default access granted to only inhouse personnel." << endl;
		do {
			cout << "Enter Default user name: ";
			cin >> user;
			cout << endl << "Enter your pin: ";
			cin >> pin;
			if (a.checkdefaultuser(user, pin) == true)
			{
				int choice;
				cout << "direct system access granted!" << endl;
				cout << "Select 1. to access existing user accounts." << endl;
				cout << "Select 2. to exit" << endl;
				cin >> choice;
				if (choice == 1)
				{
					if (a.checkexistinguser() == true)
						cout << "There are no existing users in the system! " << endl << endl;
					else if (a.checkexistinguser() == false)
					{
						cout << "Existing users in the system are as follows: " << endl;
						a.getclientuserdetails();
					}
					cout << endl << endl;
				}
				else break;
			}
			else if (a.checkdefaultuser(user, pin) == false)
				cout << "Incorrect details.";
		} while (a.checkdefaultuser(user, pin) == false);
		break;
	}
}

int randompin()
{
	int randompin;
	srand(time(NULL));
	do
	{
		randompin = rand() % 10000 + 1;
	} while (randompin < 1000);
	return (randompin);
}