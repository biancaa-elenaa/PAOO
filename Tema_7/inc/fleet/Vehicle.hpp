#ifndef FLEET_VEHICLE_HPP
#define FLEET_VEHICLE_HPP

#include <fleet/IVehicle.hpp>
#include <ostream>
#include <string>

// [CERINTA 3 - Namespaces]: Split namespace — extensia aceluiasi namespace "fleet" in alt fisier
namespace fleet {

// [CERINTA 2 - Clasa abstracta de baza + Mostenire publica (IS-A)]:
// Vehicle implementeaza partial interfata IVehicle (ramane abstracta deoarece
// getType() si computeTax() raman pur virtuale).
class Vehicle : public IVehicle {
private:
    char* brand_; // Resursa gestionata dinamic pe heap (necesita Rule of Five)

protected:
    // [CERINTA 2 - Membru protected]: vizibil in subclase, dar inaccesibil din exterior
    int mileage_;

    // Acces protejat pentru subclase la pointerul brut (folosit la comparatii/operatii interne)
    const char* rawBrand() const noexcept { return brand_; }

public:
    explicit Vehicle(const char* brand = "Unknown", int mileage = 0);

    // [Rule of Five]: Destructor virtual, Copy/Move Constructor, Copy/Move Assignment
    ~Vehicle() override;
    Vehicle(const Vehicle& other);
    Vehicle(Vehicle&& other) noexcept;

    // [CERINTA 1 - Supraincarcarea operatorului de atribuire: Copy & Move Assignment]
    // Returneaza referinta la *this (Item 10) si trateaza auto-atribuirea (Item 11).
    Vehicle& operator=(const Vehicle& rhs);
    Vehicle& operator=(Vehicle&& rhs) noexcept;

    const char* getBrand() const noexcept;
    int getMileage() const noexcept { return mileage_; }
    void addMileage(int km);

    // [CERINTA 2 - Functie virtuala cu implementare implicita]:
    // Subclasele o pot mosteni ca atare sau o pot suprascrie cu override.
    virtual double fuelEfficiency() const;

    // Suprascriere partiala din interfata IVehicle (extinsa de subclase)
    void describe(std::ostream& os) const override;

    // [CERINTA 1 - Operator friend <<]:
    // Trebuie sa fie functie non-membra deoarece operandul stang este std::ostream.
    // Apeleaza polimorfic v.describe(os).
    friend std::ostream& operator<<(std::ostream& os, const Vehicle& v);
};

} // namespace fleet

#endif // FLEET_VEHICLE_HPP