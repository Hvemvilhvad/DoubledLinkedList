#include "ListElement.h"

ListElement::ListElement(int value, ListElement* next, ListElement* previous) {
	this->Next = next;
	this->Previous = previous;
	this->Value = value;
}

ListElement::~ListElement() {
}

