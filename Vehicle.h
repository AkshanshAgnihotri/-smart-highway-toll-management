
#ifndef VEHICLE_H
#define VEHICLE_H

#include <iostream>
#include <string>

class Vehicle {
private:
    std::string registrationNumber;
    std::string ownerName;
    std::string vehicleType;

public:
    Vehicle() = default;

    Vehicle(const std::string& reg, const std::string& owner,
            const std::string& type)
        : registrationNumber(reg), ownerName(owner), vehicleType(type) {}

    const std::string& getRegistrationNumber() const {
        return registrationNumber;
    }

    const std::string& getOwnerName() const {
        return ownerName;
    }

    const std::string& getVehicleType() const {
        return vehicleType;
    }

    void displayDetails() const {
        std::cout << "\n----- VEHICLE DETAILS -----\n";
        std::cout << "Registration: " << registrationNumber << '\n';
        std::cout << "Owner: " << ownerName << '\n';
        std::cout << "Type: " << vehicleType << '\n';
        std::cout << "---------------------------\n";
    }
};

#endif
