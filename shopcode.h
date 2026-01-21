#include <iostream>
#include <ostream>
#include <sstream>
#include <cstdlib>
#include <string>
#include <iomanip>
#include <array>
#include <map>
#include <thread>
#include <chrono>
#include <cctype> 
#include <algorithm>
using namespace std;



void clear()
{
#ifdef _WIN32
	system("cls");
#endif
}

void time(int in)
{	
	this_thread::sleep_for(chrono::seconds(in));  // Delay for (in) seconds
}

class shop
{
private:
	map<string, int>pricelist;
protected:
	struct user
	{
		string usern;
		int pin;
	};
public:
	shop(string = "Defaultuser", int = 12345);
	user structset;
	void setprices(string, int);
	void getprices();
	auto checkuser(string, int);
};

int settime;
shop set;
string prod;
int price;
void management(char);
void display();
void mainsys(char);
void mainaccess();
void menu();

shop::shop(string name, int pinin)
{
	structset.usern = name;
	structset.pin = pinin;
}
void shop::setprices(string product, int price)
{
	transform(product.begin(), product.end(), product.begin(),::tolower);
	pricelist.insert({ product,price });
	cout << "Prices have been set for: " << product << ", as R " << price << endl;
}
void shop::getprices()
{
	int i{ 1 };
	char nothing;
	for (map<string, int>::iterator it = pricelist.begin(); it != pricelist.end(); it++)
	{
		cout << fixed << i << ". Product: " << it->first << setw(10) << setfill(' ') << "R: " << it->second << endl;
		i++;
	}
	cout << "To clear enter, (C/c): "; cin >> nothing;
	nothing = tolower(static_cast<unsigned char> (nothing));
	if (nothing == 'c')
	{time(settime = 2); clear();}
	else cout << endl;
}
auto shop::checkuser(string username, int pinin)
{	return (structset.usern == username && structset.pin == pinin) ? true : false;	}

int main()
{
	char choice;
	bool quit;
	do {
		system("color a");
		display();
		cin >> uppercase >> choice;
		clear();
		choice = tolower(static_cast<unsigned char>(choice));
		mainsys(choice);
		time(settime = 3); clear();
		quit = (choice == 'q') ? true : false;
	} while (quit == false);
}

void mainsys(char in)
{
	string username; int pin;
	switch (in) 
	{
	case 'e':
		menu();
		break;
	case 'm':
		cout << "Welcome to the main system access: " << endl;
		cout << "To get access please login first: " << endl;
		cout << "enter your username : ";
		cin >> username;
		cout << "enter your pin: ";
		cin >> pin;
		if (set.checkuser(username, pin) == true)
			mainaccess();
		else
			cout << "Error: access denied!" << endl;
		break;
	case 'q':
		cout << "Goodbye!" <<endl;
		break;
	default:
		cout << "Error. invalid choice!" << endl;
		break;
	}
}
void mainaccess()
{
	char choice1;
	cout << "To set new prices enter, (p/p): " << endl;
	cout << "To access money management system enter, (M/m): " << endl;
	cout << "To see current products and prices enter, (C/c): " << endl;
	cin >> choice1;
	choice1 = tolower(static_cast<unsigned char>(choice1));
	management(choice1);
}
void display()
{
	cout << "Welcome to ABC restaurant." << endl;
	settime = 2; time(settime); clear();
	cout << "Enter (E/e) to continue." << endl;
	cout << "Enter (Q/q) to quit." << endl;
	cout << "Enter (M/m) for system management." << endl;
}
void menu()
{
	cout << "Welcome to ABC restaurant's menu." << endl;
}
void management(char in)
{
	char ch ='y';
	do {
		if (in == 'p')
		{
			cout << "enter a product. ";
			cin >> prod;
			cout << "enter its price: ";
			cin >> price;
			set.setprices(prod, price); settime = 1;
			time(settime);
			clear();
			cout << "Enter another product (Y/y)? ";
			cin >> ch;
			ch = tolower(static_cast<unsigned char>(ch));
			ch = (ch == 'y') ? ch : 'q';
		}
		else if (in == 'c')
		{
			cout << "Current available products and their prices: " << endl;
			set.getprices();
			ch = 'q';
		}
		else if (in == 'm')
		{
			char mm;
			do {
				cout << "Welcome to the money management system." << endl;
				cout << "To edit product prices enter, (P/p) " << endl;
				cout << "To see financial information enter, (F/f) " << endl;
				cout << "To quit enter, (Q/q) " << endl;
				cin >> mm;
				mm = tolower(static_cast<unsigned char> (mm));
				switch (mm)
				{
				case 'p':

					break;
				case 'f':

					break;
				case 'q':
					cout << "Quit successful." << endl;
					break;
				default:
					cout << "Error. invalid input!" << endl;
					break;
				}
			} while (mm != 'q');
			ch = 'q';
		}
		else ch = 'q';
	} while (ch == 'y');
	
} 