#include <fleet/Vehicle.hpp>
#include <cstring>
#include <iostream>
#include <utility>

// [CERINTA 3 - Namespace anonim]: vizibil doar in aceasta unitate de compilare (Vehicle.cpp)
namespace {

char* duplicateString(const char* src) {
    if (!src) {
        return nullptr;
    }
    char* copy = new char[std::strlen(src) + 1];
    std::strcpy(copy, src);
    return copy;
}

} // namespace

namespace fleet {

Vehicle::Vehicle(const char* brand, int mileage)
    : brand_(duplicateString(brand)), mileage_(mileage) {}

Vehicle::~Vehicle() {
    delete[] brand_;
}

Vehicle::Vehicle(const Vehicle& other)
    : brand_(duplicateString(other.brand_)), mileage_(other.mileage_) {
    std::cout << "  [Vehicle::CopyCtor] Copiat: " << getBrand() << "\n";
}

Vehicle::Vehicle(Vehicle&& other) noexcept
    : brand_(other.brand_), mileage_(other.mileage_) {
    other.brand_ = nullptr;
    other.mileage_ = 0;
    std::cout << "  [Vehicle::MoveCtor] Mutat: " << getBrand() << "\n";
}

// [CERINTA 1 - Copy Assignment Operator]:
// Trateaza auto-atribuirea (Item 11), este exception-safe (aloca inainte de delete[])
// si returneaza referinta la *this (Item 10).
Vehicle& Vehicle::operator=(const Vehicle& rhs) {
    std::cout << "  [Vehicle::CopyAssign] Apelat pentru: " << getBrand() << "\n";
    if (this == &rhs) {
        return *this;
    }

    char* newBrand = duplicateString(rhs.brand_); // Daca new arunca, brand_ ramane intact
    delete[] brand_;
    brand_ = newBrand;
    mileage_ = rhs.mileage_;
    return *this;
}

// [CERINTA 1 - Move Assignment Operator]:
// Marcat noexcept; elibereaza vechea resursa inainte sa preia pointerul sursei (altfel leak!).
Vehicle& Vehicle::operator=(Vehicle&& rhs) noexcept {
    std::cout << "  [Vehicle::MoveAssign] Apelat\n";
    if (this != &rhs) {
        delete[] brand_;          // Eliberam vechea alocare
        brand_ = rhs.brand_;      // Preluam resursa fara alocare noua
        mileage_ = rhs.mileage_;
        rhs.brand_ = nullptr;     // Lasam sursa intr-o stare valida, goala
        rhs.mileage_ = 0;
    }
    return *this;
}

const char* Vehicle::getBrand() const noexcept {
    return brand_ ? brand_ : "<mutat/gol>";
}

void Vehicle::addMileage(int km) {
    if (km > 0) {
        mileage_ += km;
    }
}

double Vehicle::fuelEfficiency() const {
    return 10.0; // Valoare implicita generica (L/100km), suprascrisa de subclase
}

void Vehicle::describe(std::ostream& os) const {
    os << "[" << getType() << "] Brand: " << getBrand()
       << ", Km: " << mileage_;
}

// [CERINTA 1 - Operator friend <<]
std::ostream& operator<<(std::ostream& os, const Vehicle& v) {
    v.describe(os); // Apel polimorfic (late binding la run-time)
    return os;
}

} // namespace fleet