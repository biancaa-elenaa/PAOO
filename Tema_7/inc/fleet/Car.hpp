#ifndef FLEET_CAR_HPP
#define FLEET_CAR_HPP

#include <fleet/Vehicle.hpp>
#include <ostream>
#include <string>

namespace fleet {

// [CERINTA 2 - Subclasa 1]: Mostenire publica din clasa abstracta Vehicle
class Car : public Vehicle {
private:
    char* fuelType_; // Resursa proprie pe heap (demonstreaza Item 12 in derivata)
    int seats_;

public:
    Car(const char* brand, int mileage, const char* fuelType, int seats);
    ~Car() override;

    // Copy & Move Constructor (Rule of Five)
    Car(const Car& other);
    Car(Car&& other) noexcept;

    // [CERINTA 1 - Copy & Move Assignment in subclasa]:
    // Copiaza/muta atat partea din clasa de baza (Item 12), cat si resursele proprii.
    Car& operator=(const Car& rhs);
    Car& operator=(Car&& rhs) noexcept;

    const char* getFuelType() const noexcept;
    int getSeats() const noexcept { return seats_; }

    // [CERINTA 2 - Implementarea functiilor pur virtuale + override pe functie virtuala]
    std::string getType() const override;
    double computeTax() const override;
    double fuelEfficiency() const override;
    void describe(std::ostream& os) const override;

    // [CERINTA 1 - Supraincarcarea operatorilor (membru vs. friend)]:
    // Operator binar membru: car + 150 (operandul stang este *this)
    Car operator+(int extraKm) const;

    // Operator binar friend: 150 + car (operandul stang NU este Car -> necesita functie libera friend)
    friend Car operator+(int extraKm, const Car& c);

    // Operator de comparatie
    bool operator==(const Car& rhs) const;
};

} // namespace fleet

#endif // FLEET_CAR_HPP