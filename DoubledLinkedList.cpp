// DoubledLinkedList.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <random>
#include <string>
#include "LinkedList.h"
#include "ListElement.h"

void LeakTest()
{
	//makes, fills, alters and deletes lists on repeat, to magnify any memory leaks.
	//if assigned memory has increased by the end of the test, there is a memory leak.
	for (size_t i = 0; i < 1000000; i++)
	{
		LinkedList* linkedList = new LinkedList(7);
		for (int j = 0; j < 10; j++) {
			unsigned int num = rand();
			linkedList->AddFirst(num);
		}
		linkedList->AddLast(582);
		linkedList->Remove(linkedList->First->Next);

		ListElement* element;
		if (linkedList->Find(582, &element)) {
			linkedList->AddBefore(element, 9738);
		}
		linkedList->RemoveFirst();
		linkedList->SwitchPlace(element, linkedList->First);

		delete linkedList;

	}
}

void PrintList(LinkedList* linkedList) {
	std::cout << "List:\n";
	ListElement* item = linkedList->First;
	for (unsigned int i = 0; i < linkedList->GetLength(); i++)
	{
		//makes a prefix based on if it's the first, last or inbetween element
		std::string prefix = (item == linkedList->First ? "Frst" : (item == linkedList->Last ? "Last" : "    "));

		//prints value
		std::cout << prefix << " | " << item->Value << '\n';

		//cycles element
		item = item->Next;
	}
	std::cout << '\n';
}

int main()
{
	std::cout << "Makes a double linked list containing a 41\n";
	LinkedList* linkedList = new LinkedList(41);
	PrintList(linkedList);

	std::cout << "Adds 4 numbers as first\n";
	int numbers[4]{ 42,7962,5389,2077 };
	for (int i = 0; i < 4; i++) {
		linkedList->AddFirst(numbers[i]);
	}
	PrintList(linkedList);


	std::cout << "Remembers the value of the last element as: \'robert\'\n";
	int robert = linkedList->Last->Value;
	std::cout << "robert: " << robert << "\n\n";

	std::cout << "Adds 582 as the last element\n";
	linkedList->AddLast(582);
	PrintList(linkedList);


	std::cout << "Removes the element after the first\n";
	linkedList->Remove(linkedList->First->Next);
	PrintList(linkedList);


	std::cout << "Finds \'robert\' and prints the number before him: \'robertsFriend\'\n";
	ListElement* robertsElement;
	int robertsFriend = 0;
	if (linkedList->Find(robert, &robertsElement)) {
		robertsFriend = robertsElement->Previous->Value;
		std::cout << "robertsFriend: " << robertsFriend << "\n\n";
	}

	std::cout << "Adds 9738 before robertsFriend\n";
	ListElement* robertsFriendsElement;
	if (linkedList->Find(robertsFriend, &robertsFriendsElement)) {
		linkedList->AddBefore(robertsFriendsElement, 9738);
	}
	PrintList(linkedList);


	std::cout << "Removes the first element\n";
	linkedList->RemoveFirst();
	PrintList(linkedList);

	std::cout << "Removes the first element\n";
	linkedList->RemoveFirst();
	PrintList(linkedList);

	std::cout << "robert: \"It's getting closer...\"\n\n";

	std::cout << "Removes the first element\n";
	linkedList->RemoveFirst();
	PrintList(linkedList);

	std::cout << "robert: \"I gotta do something!\"\n\n";

	std::cout << "robert switches place with robertsFriend\n";
	linkedList->SwitchPlace(robertsElement, robertsFriendsElement);
	PrintList(linkedList);

	std::cout << "Removes the first element\n";
	linkedList->RemoveFirst();
	PrintList(linkedList);

	std::cout << "\"Saving one life always comes at the price of another\" - Robert Linder.\nOr something like that, idk.\n\n\n";


	//disposes of the list
	delete linkedList;


	//makes, fills, alters and deletes lists on repeat, to magnify any memory leaks.
	//if assigned memory has increased by the end of the test, there is a memory leak.
	std::cout << "press enter to run memory leak test\n";
	getchar();
	LeakTest();
	std::cout << "Done\n";

	getchar();
}

