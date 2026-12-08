#ifndef FLEET_DIAGNOSTICS_HPP
#define FLEET_DIAGNOSTICS_HPP

#include <fleet/IVehicle.hpp>
#include <memory>
#include <string>
#include <vector>

// [CERINTA 3 - Namespaces]: Al doilea namespace distinct, separat de "fleet"
namespace diagnostics {

void printSection(const std::string& title);

// Functie polimorfica: primeste vector de pointeri la interfata IVehicle (Item 13 - RAII)
void printFleetReport(const std::vector<std::unique_ptr<fleet::IVehicle>>& vehicles);

} // namespace diagnostics

#endif // FLEET_DIAGNOSTICS_HPP