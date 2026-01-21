#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

int main()
{
	// stack memory 
	string name;
	printf("please enter a sentence: ");
	getline(cin, name);

	cout << "the sentence is: " << name << endl;
	string* namepointer = nullptr;
	cout << "a pointer has been cerated to null " << namepointer << endl;
	cout << "pointer holds NULL. " << endl;
	// heap memory creation
	namepointer = new string;
	cout << "heap memory has been created to namepointer, namepointer heap memory is: " << namepointer << endl;
	cout << "checking contents of heap namepointer, contains: " << *namepointer << endl;
	// pointer has now been created to heap memory 
	// 
	// allocating stack memory to heap memory using dereferencing
	*namepointer = name;
	cout << "namepointer has been dereferenced and given information contained in string type variable called name." << endl;
	cout << "dereferenced namepointer contains: " << *namepointer << endl;
	cout << "checking heap memory of namepointer: " << namepointer << endl;
	// deleting dynamic memory allocation, from heap 
	delete namepointer;
	// initializing namepointer to null 
	namepointer = nullptr;
	cout << "namepointer has been deleted from heap memory and initialized as NULL. " << endl;
	cout << "namepointer has memory reference in stack as: " << namepointer << endl;
	cout << "namepointer now contains Null " << endl;
	cout << endl << setw(25) << right << "END." << endl;
	return 0;

}