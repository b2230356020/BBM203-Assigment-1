#include "ClassificationYard.h"
#include <iostream>

ClassificationYard::ClassificationYard() {}
ClassificationYard::~ClassificationYard() { clear(); }

WagonList &ClassificationYard::getBlockTrain(int destination, int cargoType)
{
    return blockTrains[destination][cargoType];
}

WagonList *ClassificationYard::getBlocksFor(Destination dest)
{
    return blockTrains[static_cast<int>(dest)];
}

// Inserts vagon to the corract place at the yard
void ClassificationYard::insertWagon(Wagon *w)
{
    if (!w)
        return;
    int dest = static_cast<int>(w->getDestination());
    int cargo = static_cast<int>(w->getCargoType());
    blockTrains[dest][cargo].insertSorted(w);
}

// Merges multiple blocks into a train while keeping blocks grouped
Train *ClassificationYard::assembleTrain(Destination dest, const std::string &trainName) // look at that later
{
    // TODO: Collect wagons of the same destination and assemble them into a single Train.

    /**
     * - Blocks of the same cargo type must remain grouped together.
     * - These groups must be appended to the train in descending order
     *   based on their heaviest wagon.
     * - Hazardous cargo (e.g., OIL) must always be placed at the very end of the train,
     *   and only one hazardous block can be included per train.*/

    int destIdx = static_cast<int>(dest);
    bool hasAnyWagon = false;

    for (int j = 0; j < NUM_CARGOTYPES_INT; ++j)
    {
        if (!blockTrains[destIdx][j].isEmpty())
        {
            hasAnyWagon = true;
            break;
        }
    }

    if (!hasAnyWagon)
        return nullptr;

    Train *train = new Train(trainName, dest);

    int indices[NUM_CARGOTYPES_INT];
    int count = 0;

    for (int j = 0; j < NUM_CARGOTYPES_INT; ++j)
    {
        CargoType c = static_cast<CargoType>(j);
        bool isHazardousCargo = (c == CargoType::HAZARDOUS);

        if (isHazardousCargo)
            continue;

        if (!blockTrains[destIdx][j].isEmpty())
        {
            indices[count++] = j;
        }
    }

    for (int i = 0; i < count; ++i)
    {
        int best = i;
        for (int k = i + 1; k < count; ++k)
        {
            Wagon *frontBest = blockTrains[destIdx][indices[best]].getFront();
            Wagon *frontK    = blockTrains[destIdx][indices[k]].getFront();

            int wBest = frontBest ? frontBest->getWeight() : 0;
            int wK    = frontK    ? frontK->getWeight()    : 0;

            if (wK > wBest)
                best = k;
        }

        if (best != i)
        {
            int tmp = indices[i];
            indices[i] = indices[best];
            indices[best] = tmp;
        }
    }

    for (int i = 0; i < count; ++i)
    {
        WagonList &block = blockTrains[destIdx][indices[i]];
        train->appendWagonList(block);
    }

    Wagon *chosenHazard = nullptr;
    int chosenHazardCargoIndex = -1;
    int chosenHazardWeight = -1;

    for (int j = 0; j < NUM_CARGOTYPES_INT; ++j)
    {
        CargoType c = static_cast<CargoType>(j);
        bool isHazardousCargo = (c == CargoType::HAZARDOUS);
        if (!isHazardousCargo)
            continue;

        WagonList &hazList = blockTrains[destIdx][j];
        Wagon *frontHaz = hazList.getFront();

        if (frontHaz && frontHaz->getWeight() > chosenHazardWeight)
        {
            chosenHazardWeight = frontHaz->getWeight();
            chosenHazard = frontHaz;
            chosenHazardCargoIndex = j;
        }
    }

    if (chosenHazard)
    {
        WagonList &hazList = blockTrains[destIdx][chosenHazardCargoIndex];
        Wagon *hazWagon = hazList.detachById(chosenHazard->getID());
        if (hazWagon)
        {
            train->addWagonToRear(hazWagon);
        }
    }

    return train;
}

bool ClassificationYard::isEmpty() const // it's done
{
    /** TODO: Check if the entire classification yard is empty.
     *
     * The yard is empty if every blockTrain list for all destination-cargo pairs is empty.
     */

    for (int i = 0; i < NUM_DESTINATIONS_INT; ++i)
    {
        for (int j = 0; j < NUM_CARGOTYPES_INT; ++j)
        {
            if (!blockTrains[i][j].isEmpty())
            {
                return false;
            }
        }
    }
    return true;
}

void ClassificationYard::clear() // it's done
{
    /** TODO: Clear all wagons from the classification yard.
     *
     * Used when resetting or ending the simulation.
     */

    for (int i = 0; i < NUM_DESTINATIONS_INT; ++i)
    {
        for (int j = 0; j < NUM_CARGOTYPES_INT; ++j)
        {
            blockTrains[i][j].clear();
        }
    }
}

// Print function is already implemented to keep output uniform
void ClassificationYard::print() const
{
    for (int i = 0; i < static_cast<int>(Destination::NUM_DESTINATIONS); ++i)
    {
        auto dest = destinationToString(static_cast<Destination>(i));
        std::cout << "Destination " << dest << ":\n";
        for (int j = 0; j < static_cast<int>(CargoType::NUM_CARGOTYPES); ++j)
        {
            if (!blockTrains[i][j].isEmpty())
            {
                auto type = cargoTypeToString(static_cast<CargoType>(j));
                std::cout << "  CargoType " << type << ": ";
                blockTrains[i][j].print();
            }
        }
    }
}