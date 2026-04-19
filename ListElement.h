#pragma once
class ListElement
{
private:
public:
	ListElement* Next;
	ListElement* Previous;
	int Value;
	ListElement(int value, ListElement* next = nullptr, ListElement* previous = nullptr);
	~ListElement();
};

