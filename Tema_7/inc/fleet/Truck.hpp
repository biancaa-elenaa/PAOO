#ifndef FLEET_TRUCK_HPP
#define FLEET_TRUCK_HPP

#include <fleet/Vehicle.hpp>
#include <ostream>
#include <string>

namespace fleet {

// [CERINTA 2 - Subclasa 2]: A doua subclasa concreta din ierarhia IVehicle -> Vehicle
class Truck : public Vehicle {
private:
    double* axleLoads_;    // Tablou alocat dinamic cu new[] (necesita delete[])
    int axles_;
    double maxPayloadTons_;

public:
    Truck(const char* brand, int mileage, int axles, double maxPayloadTons);
    ~Truck() override;

    // Copy & Move Constructor (Rule of Five)
    Truck(const Truck& other);
    Truck(Truck&& other) noexcept;

    // [CERINTA 1 - Copy & Move Assignment in a doua subclasa]
    Truck& operator=(const Truck& rhs);
    Truck& operator=(Truck&& rhs) noexcept;

    int getAxles() const noexcept { return axles_; }
    double getMaxPayload() const noexcept { return maxPayloadTons_; }

    // [CERINTA 2 - Override pe functii pur virtuale si virtuale]
    std::string getType() const override;
    double computeTax() const override;
    double fuelEfficiency() const override;
    void describe(std::ostream& os) const override;

    // [CERINTA 1 - Operatori suplimentari: operator+= si operator[] (const & non-const)]
    Truck& operator+=(double extraTons); // Respecta Item 10 (returneaza Truck&)
    double& operator[](int index);
    const double& operator[](int index) const;
};

} // namespace fleet

#endif // FLEET_TRUCK_HPP