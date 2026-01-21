#include <iostream>
#include <ostream>
#include <cstdlib>
#include <ctime>

using namespace std;


int randomnum()
{
	srand(time(NULL));
	return (rand() & 100 + 1);
}

int main()
{


    std::cout << "Hello World!\n";
	cout << "Welcome to C++ programming." << endl;
	cout << "This is a simple console application." << endl;
	
	int randomnumber = randomnum();

	cout << "Random generated numebr is: " << randomnumber << endl;
	return 0;

}
