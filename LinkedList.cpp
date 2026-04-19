#include "LinkedList.h"
#include "ListElement.h"

LinkedList::LinkedList(int firstitem) {
	this->First = new ListElement(firstitem);
	this->Last = this->First;
	length = 1;
}

LinkedList::~LinkedList() {
	//deletes all elements starting from the first
	ListElement* current;
	ListElement* next = this->First;
	while (next != this->Last)
	{
		//cycles to next element
		current = next;

		//aquires a reference for the next element
		next = current->Next;

		//delete current element
		delete current;
	}

	//last element is deleted manually
	delete this->Last;
}

/// <summary>
/// Adds a new element at the start of the list.
/// </summary>
/// <param name="item">The value of the new element</param>
void LinkedList::AddFirst(int item) {
	ListElement* ptr = new ListElement(item, this->First, nullptr);

	// update 'Previous' for the old First
	this->First->Previous = ptr;

	// sets the new First
	this->First = ptr;

	//increases length
	length++;
}

/// <summary>
/// Adds a new element at the end of the list.
/// </summary>
/// <param name="item">The value of the new element</param>
void LinkedList::AddLast(int item) {
	ListElement* ptr = new ListElement(item, nullptr, this->Last);

	// Updates 'Next' for the old Last
	this->Last->Next = ptr;

	// sets the new Last
	this->Last = ptr;

	//increases length
	length++;
}

/// <summary>
/// Adds a new element to the list before anohter.
/// </summary>
/// <param name="element">The new element will be placed before this one</param>
/// <param name="addedItem">The value of the new element</param>
void LinkedList::AddBefore(ListElement* element, int addedItem) {
	if (element == this->First) {
		AddFirst(addedItem);
	}
	else {
		//makes new element
		ListElement* newElement = new ListElement(addedItem);
		
		//assigns neighbours
		newElement->Next = element;
		newElement->Previous = element->Previous;

		//updates neighbours' connections
		element->Previous->Next = newElement;
		element->Previous = newElement;

		//increases length
		length++;
	}
}

/// <summary>
/// Adds a new element to the list after anohter.
/// </summary>
/// <param name="element">The new element will be placed after this one</param>
/// <param name="addedItem">The value of the new element</param>
void LinkedList::AddAfter(ListElement* element, int addedItem) {
	if (element == this->Last) {
		AddLast(addedItem);
	}
	else {
		//makes new element
		ListElement* newElement = new ListElement(addedItem);

		//assigns neighbours
		newElement->Next = element->Next;
		newElement->Previous = element;

		//updates neighbours' connections
		element->Next->Previous = newElement;
		element->Next = newElement;

		//increases length
		length++;
	}
}

/// <summary>
/// Removes an element from the list.
/// </summary>
/// <param name="element">The element to be removed.</param>
void LinkedList::Remove(ListElement* element) {
	if (element == this->First) {
		RemoveFirst();
	}
	else if (element == this->Last) {
		RemoveLast();
	}
	else {
		//gets references to neighbouring elements
		ListElement* previous = element->Previous;
		ListElement* next = element->Next;

		//connects the neighbouring elements
		previous->Next = next;
		next->Previous = previous;

		//removes the element
		delete element;

		//decreases length
		length--;
	}
}

/// <summary>
/// Removes the first element.
/// </summary>
void LinkedList::RemoveFirst() {
	ListElement* oldFirst = this->First;
	this->First = oldFirst->Next;
	this->First->Previous = nullptr;
	delete oldFirst;

	//decreases length
	length--;
}

/// <summary>
/// Removes the last element.
/// </summary>
void LinkedList::RemoveLast() {
	ListElement* oldLast = this->Last;
	this->Last = oldLast->Previous;
	this->Last->Next = nullptr;
	delete oldLast;

	//decreases length
	length--;
}

/// <summary>
/// Switches the placments of the two elements in the list.
/// </summary>
/// <param name="element1">Element 1</param>
/// <param name="element2">Element 2</param>
void LinkedList::SwitchPlace(ListElement* element1, ListElement* element2) {
	int tmpValue = element1->Value;
	element1->Value = element2->Value;
	element2->Value = tmpValue;
}

/// <summary>
/// Finds the first element in the list that matches the value.
/// </summary>
/// <param name="value">The value that is mathced</param>
/// <param name="foundElement">Points to the elements pointer, if found</param>
/// <returns>Returns true if the value was successfully found, otherwise false</returns>
bool LinkedList::Find(int value, ListElement** foundElement) {
	ListElement* current = this->First;
	while (current != this->Last) {
		//if value matches, set the found element
		if (current->Value == value) {
			(*foundElement) = current;
			return true;
		}

		//cycles to next element
		current = current->Next;
	}

	//check the last element manually
	if (this->Last->Value == value) {
		(*foundElement) = current;
		return true;
	}

	//no match was found, returns false
	return false;
}

unsigned int LinkedList::GetLength() {
	return length;
}
