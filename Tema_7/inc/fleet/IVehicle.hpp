#ifndef FLEET_IVEHICLE_HPP
#define FLEET_IVEHICLE_HPP

#include <ostream>
#include <string>

// [CERINTA 3 - Namespaces]: Definirea spatiului de nume principal "fleet"
namespace fleet {

// [CERINTA 2 - Interfata & Functii pur virtuale]:
// In C++ nu exista cuvantul cheie "interface"; o interfata este o clasa abstracta
// cu exclusiv functii pur virtuale (= 0) si un destructor virtual (Item 7).
class IVehicle {
public:
    // Destructor virtual: garanteaza eliberarea corecta prin pointer la interfata (Item 7)
    virtual ~IVehicle() = default;

    // Functii pur virtuale (= 0): impun contractul pe care subclasele trebuie sa il implementeze
    virtual std::string getType() const = 0;
    virtual double computeTax() const = 0;
    virtual void describe(std::ostream& os) const = 0;
};

} // namespace fleet

#endif // FLEET_IVEHICLE_HPP