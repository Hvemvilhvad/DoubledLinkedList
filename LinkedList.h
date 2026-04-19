#include "ListElement.h"

#pragma once
class LinkedList
{
private:
	unsigned int length;
public:
	ListElement* First;
	ListElement* Last;
	LinkedList(int firstitem);
	~LinkedList();
	void AddFirst(int item);
	void AddLast(int item);
	void AddBefore(ListElement* element, int addedItem);
	void AddAfter(ListElement* element, int addedItem);
	void Remove(ListElement* element);
	void RemoveFirst();
	void RemoveLast();
	void SwitchPlace(ListElement* element1, ListElement* element2);
	bool Find(int value, ListElement** foundElement);
	unsigned int GetLength();
};

