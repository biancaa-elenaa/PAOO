#include <fleet/Car.hpp>
#include <fleet/Diagnostics.hpp>
#include <fleet/Truck.hpp>
#include <iostream>
#include <memory>
#include <utility>
#include <vector>

int main() {
    // [CERINTA 3 - Namespaces, Modul 1]: Calificare completa cu operatorul ::
    diagnostics::printSection("1. COPY & MOVE ASSIGNMENT (Car + Truck)");

    // [CERINTA 3 - Namespaces, Modul 2]: Declaratie using pentru un singur simbol
    using fleet::Car;

    Car c1("Dacia", 12000, "Benzina", 5);
    Car c2("Tesla", 5000, "Electric", 5);
    Car c3("BMW", 80000, "Diesel", 5);

    std::cout << "Initial:\n  c1: " << c1 << "\n  c2: " << c2 << "\n  c3: " << c3 << "\n";

    // [CERINTA 1]: Copy assignment inlantuit (Item 10: c3 = (c2 = c1))
    std::cout << "\n--- Copy assignment inlantuit: c3 = c2 = c1 ---\n";
    c3 = c2 = c1;
    std::cout << "  c2: " << c2 << "\n  c3: " << c3 << "\n";
    std::cout << "  Verificare operator== (c2 == c1): " << (c2 == c1 ? "EGALE" : "DIFERITE") << "\n";

    // [CERINTA 1]: Auto-atribuire sigura (Item 11)
    std::cout << "\n--- Auto-atribuire: c1 = c1 ---\n";
    c1 = c1;
    std::cout << "  c1 dupa auto-atribuire: " << c1 << "\n";

    // [CERINTA 1]: Move assignment (transfera resursele de pe heap, sursa devine goala)
    std::cout << "\n--- Move assignment: c3 = std::move(c2) ---\n";
    c3 = std::move(c2);
    std::cout << "  c3 (destinatie): " << c3 << "\n";
    std::cout << "  c2 (sursa mutata): " << c2 << "\n";

    // Copy & Move assignment si pe a doua subclasa (Truck — calificat cu fleet::)
    std::cout << "\n--- Copy & Move assignment pe Truck ---\n";
    fleet::Truck t1("Volvo", 250000, 3, 18.0);
    fleet::Truck t2("MAN", 100000, 2, 12.0);
    t2 = t1;                  // Copy assignment
    t2 += 2.5;                // Operator += (Item 10)
    t2[0] = 7.5;              // Operator [] non-const
    std::cout << "  t2 dupa copy + operator+= si t2[0]=7.5: " << t2
              << " | Sarcina axa 0: " << t2[0] << "t\n";

    fleet::Truck t3("Scania", 50000, 4, 24.0);
    t3 = std::move(t1);       // Move assignment
    std::cout << "  t3 (destinatie): " << t3 << "\n";
    std::cout << "  t1 (sursa mutata): " << t1 << "\n";

    // =========================================================================
    diagnostics::printSection("2. OPERATORI MEMBRU vs. FRIEND (Simetrie)");

    // [CERINTA 1]: Operator membru (c1 + 300) vs. operator friend (300 + c1)
    Car cPlusRight = c1 + 300;
    Car cPlusLeft = 300 + c1;
    std::cout << "  c1 + 300 : " << cPlusRight << "\n";
    std::cout << "  300 + c1 : " << cPlusLeft << "\n";
    std::cout << "  Simetrie (cPlusRight == cPlusLeft): "
              << (cPlusRight == cPlusLeft ? "DA" : "NU") << "\n";

    // =========================================================================
    // [CERINTA 3 - Namespaces, Modul 3]: Directiva using namespace intr-un bloc local
    {
        using namespace diagnostics;
        printSection("3. POLIMORFISM, INTERFATA IVehicle & DESTRUCTOR VIRTUAL");

        // Nota: Urmatoarele linii NU ar compila (clase abstracte):
        // fleet::IVehicle iv;
        // fleet::Vehicle v("Test", 0);

        // [CERINTA 2]: Colectie polimorfica de pointeri la interfata IVehicle (cu RAII)
        std::vector<std::unique_ptr<fleet::IVehicle>> garage;
        garage.push_back(std::make_unique<Car>("Toyota", 40000, "Hybrid", 5));
        garage.push_back(std::make_unique<Car>("Tesla", 15000, "Electric", 5));
        garage.push_back(std::make_unique<fleet::Truck>("Mercedes", 310000, 4, 20.0));

        printFleetReport(garage);

        // Demonstratie late binding prin pointer la clasa abstracta Vehicle
        fleet::Vehicle* polyPtr = new Car("Audi", 60000, "Benzina", 5);
        std::cout << "\n  Apel polimorfic prin Vehicle*: " << *polyPtr
                  << " | Eficienta: " << polyPtr->fuelEfficiency() << " L/100km\n";
        delete polyPtr; // Apel sigur ~Car() -> ~Vehicle() -> ~IVehicle() datorita destructorului virtual!
    }

    return 0;
}