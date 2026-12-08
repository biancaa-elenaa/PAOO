#include <fleet/Car.hpp>
#include <cstring>
#include <iostream>
#include <utility>

namespace {

char* duplicateString(const char* src) {
    if (!src) {
        return nullptr;
    }
    char* copy = new char[std::strlen(src) + 1];
    std::strcpy(copy, src);
    return copy;
}

bool safeStrEqual(const char* a, const char* b) {
    if (a == b) {
        return true;
    }
    if (!a || !b) {
        return false;
    }
    return std::strcmp(a, b) == 0;
}

} // namespace

namespace fleet {

// [CERINTA 2]: Pasarea argumentelor catre constructorul bazei prin lista de initializare
Car::Car(const char* brand, int mileage, const char* fuelType, int seats)
    : Vehicle(brand, mileage),
      fuelType_(duplicateString(fuelType)),
      seats_(seats) {}

Car::~Car() {
    delete[] fuelType_;
}

// [Item 12]: Apelam explicit constructorul de copiere al clasei de baza (: Vehicle(other))
Car::Car(const Car& other)
    : Vehicle(other),
      fuelType_(duplicateString(other.fuelType_)),
      seats_(other.seats_) {
    std::cout << "  [Car::CopyCtor] Copiat: " << getBrand() << "\n";
}

// Apelam explicit constructorul de mutare al clasei de baza (: Vehicle(std::move(other)))
Car::Car(Car&& other) noexcept
    : Vehicle(std::move(other)),
      fuelType_(other.fuelType_),
      seats_(other.seats_) {
    other.fuelType_ = nullptr;
    other.seats_ = 0;
    std::cout << "  [Car::MoveCtor] Mutat: " << getBrand() << "\n";
}

// [CERINTA 1 - Copy Assignment in subclasa]:
// Trateaza auto-atribuirea (Item 11), copiaza partea bazei (Item 12) si returneaza *this (Item 10).
Car& Car::operator=(const Car& rhs) {
    std::cout << "  [Car::CopyAssign] Apelat\n";
    if (this == &rhs) {
        return *this;
    }

    char* newFuel = duplicateString(rhs.fuelType_);
    try {
        Vehicle::operator=(rhs); // OBLIGATORIU: copierea membrilor mosteniti din Vehicle
    } catch (...) {
        delete[] newFuel;
        throw;
    }

    delete[] fuelType_;
    fuelType_ = newFuel;
    seats_ = rhs.seats_;
    return *this;
}

// [CERINTA 1 - Move Assignment in subclasa]:
// Muta partea bazei (Item 12), elibereaza resursa veche proprie si preia pointerul din rhs.
Car& Car::operator=(Car&& rhs) noexcept {
    std::cout << "  [Car::MoveAssign] Apelat\n";
    if (this != &rhs) {
        Vehicle::operator=(std::move(rhs)); // Mutarea partii din clasa de baza
        delete[] fuelType_;                 // Eliberarea vechii resurse proprii
        fuelType_ = rhs.fuelType_;
        seats_ = rhs.seats_;
        rhs.fuelType_ = nullptr;
        rhs.seats_ = 0;
    }
    return *this;
}

const char* Car::getFuelType() const noexcept {
    return fuelType_ ? fuelType_ : "<mutat/gol>";
}

std::string Car::getType() const {
    return "Car";
}

double Car::computeTax() const {
    // Exemplu simplu: masinile electrice au taxa redusa
    if (fuelType_ && std::strcmp(fuelType_, "Electric") == 0) {
        return 50.0;
    }
    return 150.0 + seats_ * 20.0;
}

double Car::fuelEfficiency() const {
    return (fuelType_ && std::strcmp(fuelType_, "Electric") == 0) ? 0.0 : 6.5;
}

void Car::describe(std::ostream& os) const {
    Vehicle::describe(os);
    os << ", Combustibil: " << getFuelType()
       << ", Locuri: " << seats_
       << ", Consum: " << fuelEfficiency() << " L/100km";
}

// [CERINTA 1 - Operator binar membru]: car + extraKm
Car Car::operator+(int extraKm) const {
    Car result(*this);
    result.mileage_ += extraKm; // Acces direct la membrul protected mileage_
    return result;
}

// [CERINTA 1 - Operator binar friend]: extraKm + car (simetrie)
Car operator+(int extraKm, const Car& c) {
    Car result(c);
    result.mileage_ += extraKm; // Acces direct datorita declaratiei friend
    return result;
}

// [CERINTA 1 - Operator ==]
bool Car::operator==(const Car& rhs) const {
    return mileage_ == rhs.mileage_ &&
           seats_ == rhs.seats_ &&
           safeStrEqual(rawBrand(), rhs.rawBrand()) &&
           safeStrEqual(fuelType_, rhs.fuelType_);
}

} // namespace fleet