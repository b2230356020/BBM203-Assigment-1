#include "WagonList.h"

#include <iostream>

WagonList::~WagonList() { clear(); }

void WagonList::clear() // it's done
{
    // TODO: Delete all Wagon objects in this list and reset pointers.

    if (front == nullptr) {
        return;
    }

    Wagon* temp = front;

    while (temp != nullptr) {
        Wagon* temp2 = temp->getNext();
        delete temp;
        temp = temp2;
    }

    front = nullptr;
    rear = nullptr;
    totalWeight = 0;
}

WagonList::WagonList(WagonList &&other) noexcept
{
    // TODO: Implement move constructor.
    // Transfer ownership of 'other' list’s nodes into this list
    // and leave 'other' in an empty but valid state.

    front = other.front;
    rear = other.rear;
    totalWeight = other.totalWeight;

    other.front = nullptr;
    other.rear = nullptr;
    other.totalWeight = 0;
}

WagonList &WagonList::operator=(WagonList &&other) noexcept
{
    // Operation version of the move constructor.
    // TODO: Implement it.

    if (this != &other) {
        clear();  // mevcut içeriği sil

        front = other.front;
        rear = other.rear;
        totalWeight = other.totalWeight;

        other.front = nullptr;
        other.rear = nullptr;
        other.totalWeight = 0;
    }
    return *this;
}

Wagon *WagonList::findById(int id) // it's done'
{
    // TODO: Find and return the Wagon with given ID.
    // Return nullptr if not found.

    if (front == nullptr) {
        return nullptr;
    }

    Wagon* temp = front;

    while (temp != nullptr && temp->getID() != id) {
        temp = temp->getNext();
    }

    return temp;
}

void WagonList::addWagonToRear(Wagon *w) // it's done
{
    // TODO: Add a Wagon to the rear (end) of the list.
    // This function does not respect the weight order
    // it inserts to end regardless of the weight

    if (front == nullptr) {
        front = w;
        rear = w;
        w->setNext(nullptr);
        w->setPrev(nullptr);
    }
    else {
        rear->setNext(w);
        w->setPrev(rear);
        w->setNext(nullptr);
        rear = w;
    }

    totalWeight += w->getWeight();
}

void WagonList::addWagonToFront(Wagon *w) {

    // This function does not respect the weight order
    // it inserts to head regardless of the weight

    if (front == nullptr) {
        front = w;
        rear = w;
        w->setNext(nullptr);
        w->setPrev(nullptr);
    }
    else {
        front->setPrev(w);
        w->setNext(front);
        w->setPrev(nullptr);
        front = w;
    }

    totalWeight += w->getWeight();
}

int WagonList::getTotalWeight() const { return totalWeight; }

bool WagonList::isEmpty() const // it's done
{
    // TODO: Return true if the list has no wagons.

    if (front == nullptr) {
        return true;
    }
    return false;
}

void WagonList::insertSorted(Wagon *wagon) // it's done
{
    // TODO: Insert wagon into this list in descending order of weight.

    if (front == nullptr) {
        addWagonToRear(wagon);
        return;
    }

    if (wagon->getWeight() > front->getWeight()) {
        addWagonToFront(wagon);
        return;
    }

    Wagon* temp = front;

    while (temp != nullptr && temp->getWeight() >= wagon->getWeight()) {
        temp = temp->getNext();
    }

    if (temp == nullptr) {
        addWagonToRear(wagon);
        return;
    }

    wagon->setNext(temp);
    wagon->setPrev(temp->getPrev());
    temp->getPrev()->setNext(wagon);
    temp->setPrev(wagon);

    totalWeight += wagon->getWeight();
}

void WagonList::appendList(WagonList &&other) // it's done
{
   // TODO: Append another WagonList to this one (merge them).
   // Use move semantics to avoid deep copies. (Double && at the parameter already makes it so)
   // 'other' should end up empty after this operation
   // At merge lists (blocks) will be protected 
   // But the one with heavier wagon at the front will be before the other list

    if (other.front == nullptr) {
        return;
    }

    if (front == nullptr) {
        front = other.front;
        rear = other.rear;
        totalWeight = other.getTotalWeight();
    }
    else {
        if (front->getWeight() > other.front->getWeight()) {
            rear->setNext(other.front);
            other.front->setPrev(rear);
            rear = other.rear;
        }
        else {
            front->setPrev(other.rear);
            other.rear->setNext(front);
            front = other.front;
        }

        totalWeight += other.getTotalWeight();
    }

    other.front = nullptr;
    other.rear = nullptr;
    other.totalWeight = 0;
}

Wagon *WagonList::detachById(int id) // it's done
{
    // TODO: Remove a specific wagon (by ID) from this list and return it.
    // Use: std::cout << "Wagon " << toRemove->id << " detached from Wagon List. " << std::endl;
    // Return nullptr if wagon not found.

    if (front == nullptr) {
        return nullptr;
    }

    Wagon* temp = front;

    while (temp != nullptr && id != temp->getID()) {
        temp = temp->getNext();
    }

    Wagon* toRemove = temp;

    if (toRemove == nullptr) {
        return nullptr;
    }

    if (toRemove == front) {
        front = toRemove->getNext();

        if (front != nullptr) {
            front->setPrev(nullptr);
        }
        else {
            rear = nullptr;
        }
    }
    else if (toRemove == rear) {
        rear = toRemove->getPrev();

        if (rear != nullptr) {
            rear->setNext(nullptr);
        }
        else {
            front = nullptr;
        }
    }
    else {
        toRemove->getPrev()->setNext(toRemove->getNext());
        toRemove->getNext()->setPrev(toRemove->getPrev());
    }

    toRemove->setPrev(nullptr);
    toRemove->setNext(nullptr);

    totalWeight -= toRemove->getWeight();

    std::cout << "Wagon " << toRemove->id << " detached from Wagon List. " << std::endl;

    return toRemove;
}

WagonList WagonList::splitAtById(int id) // it's done
{
    WagonList newList; // return-by-value (will be moved automatically)

    // TODO: Split this list into two lists at the wagon with given ID.
    // The wagon with 'id' becomes the start of the new list.
    // Return the new WagonList (move return).
    // If 'id' not found, return an empty list.

    if (front == nullptr) {
        return newList;
    }

    Wagon* temp = front;

    while (temp != nullptr && id != temp->getID()) {
        temp = temp->getNext();
    }

    if (temp == nullptr) {
        return newList;
    }

    newList.front = temp;
    newList.rear = rear;

    if (temp == front) {
        front = nullptr;
        rear = nullptr;
        totalWeight = 0;
    }
    else {
        Wagon* prev = temp->getPrev();

        if (prev != nullptr) {
            prev->setNext(nullptr);
            temp->setPrev(nullptr);
        }

        rear = prev;
    }

    Wagon* temp2 = newList.front;

    while (temp2 != nullptr) {
        newList.totalWeight += temp2->getWeight();
        totalWeight -= temp2->getWeight();
        temp2 = temp2->getNext();
    }

    return newList; // moved, not copied
}

// Print is already implemented
void WagonList::print() const
{

    std::cout << *this << std::endl;
    return;
}

// << operator is already implemented
std::ostream &operator<<(std::ostream &os, const WagonList &list)
{
    if (list.isEmpty())
        return os;

    Wagon *current = list.front;

    while (current)
    {
        os << "W" << current->getID() << "(" << current->getWeight() << "ton)";
        if (current->getNext())
            os << " - ";
        current = current->getNext();
    }
    return os;
}
