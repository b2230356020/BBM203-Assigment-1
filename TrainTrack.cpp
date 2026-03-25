#include "TrainTrack.h"
#include <iostream>

bool TrainTrack::autoDispatch = false;

TrainTrack::TrainTrack()
    : firstLocomotive(nullptr),
      lastLocomotive(nullptr),
      destination(Destination::OTHERS),
      totalWeight(0), trainCounter(0)
{
}

TrainTrack::TrainTrack(Destination _dest)
    : firstLocomotive(nullptr),
      lastLocomotive(nullptr),
      destination(_dest),
      totalWeight(0), trainCounter(0)
{
}

TrainTrack::~TrainTrack() // it's done
{
    // TODO: If track is deconstucting, 
    // depart all of the trains
    // Handle pointers as necessary

    while (!isEmpty()) {
        Train* departed = departTrain();
        delete departed;
    }
}

// Given to you ready
std::string TrainTrack::generateTrainName()
{
    ++trainCounter;
    return "Train_" + destinationToString(destination) + "_" + std::to_string(trainCounter);
}

void TrainTrack::addTrain(Train *train) // it's done
{
    // TODO: Add a train to the end (rear) of this track

    // TODO: Hadle Auto-dispatch rule:
    //   If adding this train causes AUTO_DISPATCH_LIMIT to overflow
    //   and auto-dispatch is enabled, repeatedly dispatch (depart) trains
    //   from the front until there is enough capacity.
    //      use: std::cout << "Auto-dispatch: departing " << departed->getName() << " to make room.\n";

    if (train == nullptr) {
        return;
    }

    train->setNext(nullptr);

    if (firstLocomotive == nullptr) {
        firstLocomotive = train;
        lastLocomotive = train;
    }
    else {
        lastLocomotive->setNext(train);
        lastLocomotive = train;
    }

    totalWeight += train->getTotalWeight();

    if (autoDispatch) {
        while (!isEmpty() && totalWeight > AUTO_DISPATCH_LIMIT) {
            Train* departed = departTrain();

            if (departed != nullptr) {
                std::cout << "Auto-dispatch: departing " << departed->getName() << " to make room.\n";

                delete departed;
            }
        }
    }
}

Train *TrainTrack::departTrain() //it's done
{
    // TODO: Remove the first train (front of the track) and return it.
    // use: std::cout << "Train " << removed->name << " departed from Track " << destinationToString(destination) << "." << std::endl;

    if (isEmpty()) {
        return nullptr;
    }

    Train* removed = firstLocomotive;

    firstLocomotive = removed->getNext();

    if (firstLocomotive == nullptr) {
        lastLocomotive = nullptr;
    }

    removed->setNext(nullptr);

    totalWeight -= removed->getTotalWeight();

    std::cout << "Train " << removed->name << " departed from Track " << destinationToString(destination) << "." << std::endl;

    return removed;
}

bool TrainTrack::isEmpty() const //it's done
{
    // TODO: Return true if there are no trains on this track.

    if (firstLocomotive == nullptr) {
        return true;
    }

    return false;
}


Train *TrainTrack::findTrain(const std::string &name) const // it's done
{
    // TODO: Search for a train by name.
    // Return pointer to train if found, nullptr otherwise.

    Train* current = firstLocomotive;

    while (current != nullptr) {
        if (current->getName() == name) {
            return current;
        }

        current = current->getNext();
    }
    return nullptr;
}

// Given to you ready
void TrainTrack::printTrack() const
{

    if (isEmpty())
        return;

    Train *current = firstLocomotive;

    std::cout << "[Track " << static_cast<int>(firstLocomotive->destination) << "] ";
    while (current)
    {
        std::cout << current->getName() << "(" << current->getTotalWeight() << "ton)-" << current->wagons << " -> ";
        current = current->getNext();
    }
    std::cout << std::endl;
    return;
}