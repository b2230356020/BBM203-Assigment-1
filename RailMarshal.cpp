#include "RailMarshal.h"
#include <iostream>
#include <sstream>
#include <algorithm>
#include <cctype>

bool RailMarshal::parseDestinationStrict(const std::string &s, Destination &out) {
    Destination d = parseDestination(s);

    std::string up = s;
    for (std::size_t i = 0; i < up.size(); ++i) {
        up[i] = static_cast<char>(
            std::toupper(static_cast<unsigned char>(up[i])));
    }

    std::string norm = destinationToString(d);

    if (up != norm) {
        return false;
    }

    out = d;

    return true;
}

RailMarshal::RailMarshal()
{
    // TODO: Initialize each track in the departure yard.
    // Each TrainTrack corresponds to one Destination.

    for (int i = 0; i < NUM_DESTINATIONS_INT; ++i)
    {
        departureYard[i] = TrainTrack(static_cast<Destination>(i));
    }
}

RailMarshal::~RailMarshal()
{
    // TODO: Cleanup remaining trains, prevent memory leaks
}

// Getter (ready)
ClassificationYard &RailMarshal::getClassificationYard()
{
    return classificationYard;
}

// Getter (ready)
TrainTrack &RailMarshal::getDepartureYard(Destination dest)
{
    int idx = static_cast<int>(dest);
    return departureYard[idx];
}

void RailMarshal::processCommand(const std::string &line)
{
    // TODO: Parse user commands from input lines.

    // if ADD_WAGON
    // Use: std::cout << "Error: Invalid ADD_WAGON parameters.\n";
    // Use: std::cout << "Wagon " << *w << " added to yard." << std::endl;

    // if REMOVE_WAGON
    // Use: std::cout << "Error: Invalid REMOVE_WAGON parameters.\n";
    // Use: std::cout << "Wagon " << id << " removed." << std::endl;
    // Use: std::cout << "Error: Wagon " << id << " not found." << std::endl;

    // if ASSEMBLE_TRAIN
    //  Use: std::cout << "Error: Invalid ASSEMBLE_TRAIN parameters.\n";
    //  Use: std::cout << "No wagons to assemble for " << destStr << std::endl;
    //  verify couplers and possibly split (deterministic)
    //  Keep splitting the *front* train until no more overloaded couplers found
    //  create new train with same destination and name suffix
    //  use std::cout << "Train " << newTrain->getName() << " assembled after split with "
    //  << newTrain->getWagons()<< " wagons." << std::endl;
    // use std::cout << "Train " << t->getName() << " assembled with " << t->getWagons() << " wagons." << std::endl;

    // if DISPATCH_TRAIN
    //  use: std::cout << "Error: Invalid DISPATCH parameters.\n";
    //  use: std::cout << "Error: No trains to dispatch from track " << destStr << ".\n";
    //  use:  std::cout << "Dispatching " << train->getName() << " (" << t->getTotalWeight() << " tons)." << std::endl;

    // if PRINT_YARD
    //  use std::cout << "--- classification Yard ---\n";

    // if PRINT_TRACK
    //  use std::cout << "Error: Invalid PRINT_TRACK parameters.\n";

    // if AUTO_DISPATCH <ON/OFF>
    // Enable or disable automatic dispatch when weight exceeds limits.
    // std::cout << "Error: Invalid AUTO_DISPATCH parameters.\n";
    // print "Auto dispatch "enabled" / "disabled"

    // if CLEAR
    // Completely reset the system (yard + departure tracks).
    // std::cout << "System cleared." << std::endl;

    // else std::cout << "Error: Unknown command '" << cmd << "'" << std::endl;

    std::istringstream iss(line);
    std::string cmd;

    if (!(iss >> cmd))
        return;

    if (!cmd.empty() && cmd[0] == '#')
        return;

    std::string cmdUpper = cmd;
    for (char &ch : cmdUpper)
        ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));

    // ADD_WAGON
    if (cmdUpper == "ADD_WAGON")
    {
        int id, weight, maxCoupler;
        std::string cargoStr, destStr;


        if (!(iss >> id >> cargoStr >> destStr >> weight >> maxCoupler))
        {
            std::cout << "Error: Invalid ADD_WAGON parameters.\n";
            return;
        }

        CargoType cargo = parseCargo(cargoStr);
        Destination dest = parseDestination(destStr);

        std::string extra;
        if (iss >> extra)
        {
            std::cout << "Error: Invalid ADD_WAGON parameters.\n";
            return;
        }

        Wagon *w = new Wagon(id, cargo, dest, weight, maxCoupler);
        classificationYard.insertWagon(w);

        std::cout << "Wagon " << *w << " added to yard." << std::endl;
    }
    // REMOVE_WAGON
    else if (cmdUpper == "REMOVE_WAGON")
    {
        int id;
        if (!(iss >> id))
        {
            std::cout << "Error: Invalid REMOVE_WAGON parameters.\n";
            return;
        }
        std::string extra;
        if (iss >> extra)
        {
            std::cout << "Error: Invalid REMOVE_WAGON parameters.\n";
            return;
        }

        bool found = false;
        Wagon *removed = nullptr;

        for (int d = 0; d < NUM_DESTINATIONS_INT && !found; ++d)
        {
            WagonList *row = classificationYard.getBlocksFor(static_cast<Destination>(d));
            for (int c = 0; c < NUM_CARGOTYPES_INT; ++c)
            {
                removed = row[c].detachById(id);
                if (removed)
                {
                    found = true;
                    break;
                }
            }
        }

        if (!found)
        {
            std::cout << "Error: Wagon " << id << " not found." << std::endl;
            return;
        }

        std::cout << "Wagon " << id << " removed." << std::endl;
        delete removed;
    }
    // ASSEMBLE_TRAIN
    else if (cmdUpper == "ASSEMBLE_TRAIN")
    {
        std::string destStr;
        if (!(iss >> destStr))
        {
            std::cout << "Error: Invalid ASSEMBLE_TRAIN parameters.\n";
            return;
        }
        std::string extra;
        if (iss >> extra)
        {
            std::cout << "Error: Invalid ASSEMBLE_TRAIN parameters.\n";
            return;
        }

        Destination dest;

        if (!parseDestinationStrict(destStr, dest))
        {
            std::cout << "Error: Invalid ASSEMBLE_TRAIN parameters.\n";
            return;
        }

        WagonList *row = classificationYard.getBlocksFor(dest);
        bool hasWagon = false;

        for (int c = 0; c < NUM_CARGOTYPES_INT; ++c)
        {
            if (!row[c].isEmpty())
            {
                hasWagon = true;
                break;
            }
        }

        if (!hasWagon)
        {
            std::cout << "No wagons to assemble for " << destStr << std::endl;
            return;
        }

        TrainTrack &track = getDepartureYard(dest);
        std::string trainName = track.generateTrainName();

        Train *t = classificationYard.assembleTrain(dest, trainName);

        if (!t)
        {
            std::cout << "No wagons to assemble for " << destStr << std::endl;
            return;
        }

        int splitCounter = 1;

        while (true)
        {
            Train *newTrain = t->verifyCouplersAndSplit(splitCounter);

            if (!newTrain)
                break;

            track.addTrain(newTrain);

            std::cout << "Train " << newTrain->getName()
                      << " assembled after split with "
                      << newTrain->getWagons() << " wagons." << std::endl;

            ++splitCounter;
        }

        track.addTrain(t);
        std::cout << "Train " << t->getName()
                  << " assembled with " << t->getWagons() << " wagons." << std::endl;
    }
    // DISPATCH_TRAIN
    else if (cmdUpper == "DISPATCH_TRAIN")
    {
        std::string destStr;

        if (!(iss >> destStr))
        {
            std::cout << "Error: Invalid DISPATCH parameters.\n";
            return;
        }
        std::string extra;

        if (iss >> extra)
        {
            std::cout << "Error: Invalid DISPATCH parameters.\n";
            return;
        }

        Destination dest;

        if (!parseDestinationStrict(destStr, dest))
        {
            std::cout << "Error: Invalid DISPATCH parameters.\n";
            return;
        }

        dispatchFromTrack(dest);
    }
    // PRINT_YARD
    else if (cmdUpper == "PRINT_YARD")
    {
        std::cout << "--- classification Yard ---\n";
        classificationYard.print();
    }
    // PRINT_TRACK
    else if (cmdUpper == "PRINT_TRACK")
    {
        std::string destStr;

        if (!(iss >> destStr))
        {
            std::cout << "Error: Invalid PRINT_TRACK parameters.\n";
            return;
        }
        std::string extra;

        if (iss >> extra)
        {
            std::cout << "Error: Invalid PRINT_TRACK parameters.\n";
            return;
        }

        Destination dest;

        if (!parseDestinationStrict(destStr, dest))
        {
            std::cout << "Error: Invalid PRINT_TRACK parameters.\n";
            return;
        }

        int idx = static_cast<int>(dest);

        departureYard[idx].printTrack();
    }
    // AUTO_DISPATCH
    else if (cmdUpper == "AUTO_DISPATCH")
    {
        std::string arg;

        if (!(iss >> arg))
        {
            std::cout << "Error: Invalid AUTO_DISPATCH parameters.\n";
            return;
        }
        std::string extra;

        if (iss >> extra)
        {
            std::cout << "Error: Invalid AUTO_DISPATCH parameters.\n";
            return;
        }

        std::string up = arg;

        for (char &ch : up)
            ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));

        if (up == "ON")
        {
            TrainTrack::autoDispatch = true;
            std::cout << "Auto dispatch enabled" << std::endl;
        }

        else if (up == "OFF")
        {
            TrainTrack::autoDispatch = false;
            std::cout << "Auto dispatch disabled" << std::endl;
        }

        else
        {
            std::cout << "Error: Invalid AUTO_DISPATCH parameters.\n";
        }
    }
    // CLEAR
    else if (cmdUpper == "CLEAR")
    {
        classificationYard.clear();

        for (int i = 0; i < NUM_DESTINATIONS_INT; ++i)
        {
            TrainTrack &track = departureYard[i];

            while (!track.isEmpty())
            {
                Train *t = track.departTrain();

                if (t)
                    delete t;
            }
        }

        std::cout << "System cleared." << std::endl;
    }
    // UNKNOWN COMMAND
    else
    {
        std::cout << "Error: Unknown command '" << cmd << "'" << std::endl;
    }
}

void RailMarshal::dispatchFromTrack(Destination track) {
    // TODO: Dispatch the next train (frontmost) from the specified track.
    // std::cout << "Error: No trains to dispatch from Track " << destIndex << ".\n";
    /*std::cout << "Train " << t->getName()
              << " departed from Track " << destIndex
              << " (" << destinationToString(static_cast<Destination>(destIndex)) << ").\n";
     */

    TrainTrack &train_track = getDepartureYard(track);

    if (train_track.isEmpty())
    {
        std::cout << "Error: No trains to dispatch from track " << destinationToString(track) << ".\n";
        return;
    }

    Train *t = train_track.departTrain();

    if (t)
    {
        std::cout << "Dispatching " << t->getName() << " (" << t->getTotalWeight() << " tons)." << std::endl;
        delete t;

    }
}
void RailMarshal::printDepartureYard() const
{
    for (int i = 0; i < NUM_DESTINATIONS_INT; ++i)
    {
        std::cout << "Track " << i << " ("
                  << destinationToString(static_cast<Destination>(i)) << "):\n";
        departureYard[i].printTrack();
    }
}

// Debug helper functions
void RailMarshal::printStatus() const
{
    std::cout << "--- classification Yard ---\n";
    classificationYard.print();

    std::cout << "--- Departure Yard ---\n";
    for (int i = 0; i < static_cast<int>(Destination::NUM_DESTINATIONS); ++i)
    {
        departureYard[i].printTrack();
    }
}
