#include <fleet/Diagnostics.hpp>
#include <iomanip>
#include <iostream>

namespace diagnostics {

void printSection(const std::string& title) {
    std::cout << "\n========================================\n"
              << "  " << title << "\n"
              << "========================================\n";
}

// [CERINTA 2 - Polimorfism prin interfata IVehicle]:
// Late binding (run-time): apeleaza getType(), describe() si computeTax()
// corespunzatoare tipului real al fiecarui obiect (Car sau Truck).
void printFleetReport(const std::vector<std::unique_ptr<fleet::IVehicle>>& vehicles) {
    double totalTax = 0.0;
    std::cout << std::fixed << std::setprecision(2);

    for (std::size_t i = 0; i < vehicles.size(); ++i) {
        std::cout << "  #" << (i + 1) << " ";
        vehicles[i]->describe(std::cout);
        double tax = vehicles[i]->computeTax();
        std::cout << " | Taxa: " << tax << " RON\n";
        totalTax += tax;
    }
    std::cout << "  --> Taxa totala flota: " << totalTax << " RON\n";
}

} // namespace diagnostics