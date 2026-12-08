#include <fleet/Truck.hpp>
#include <iostream>
#include <stdexcept>
#include <utility>

namespace {

double* allocateAxles(int axles, double initialLoad) {
    if (axles <= 0) {
        return nullptr;
    }
    double* arr = new double[axles];
    for (int i = 0; i < axles; ++i) {
        arr[i] = initialLoad;
    }
    return arr;
}

double* copyAxles(const double* src, int axles) {
    if (!src || axles <= 0) {
        return nullptr;
    }
    double* arr = new double[axles];
    for (int i = 0; i < axles; ++i) {
        arr[i] = src[i];
    }
    return arr;
}

} // namespace

namespace fleet {

Truck::Truck(const char* brand, int mileage, int axles, double maxPayloadTons)
    : Vehicle(brand, mileage),
      axleLoads_(allocateAxles(axles, axles > 0 ? maxPayloadTons / axles : 0.0)),
      axles_(axles > 0 ? axles : 0),
      maxPayloadTons_(maxPayloadTons) {}

Truck::~Truck() {
    delete[] axleLoads_; // Alocat cu new[] => eliberat cu delete[]
}

Truck::Truck(const Truck& other)
    : Vehicle(other),
      axleLoads_(copyAxles(other.axleLoads_, other.axles_)),
      axles_(other.axles_),
      maxPayloadTons_(other.maxPayloadTons_) {
    std::cout << "  [Truck::CopyCtor] Copiat: " << getBrand() << "\n";
}

Truck::Truck(Truck&& other) noexcept
    : Vehicle(std::move(other)),
      axleLoads_(other.axleLoads_),
      axles_(other.axles_),
      maxPayloadTons_(other.maxPayloadTons_) {
    other.axleLoads_ = nullptr;
    other.axles_ = 0;
    other.maxPayloadTons_ = 0.0;
    std::cout << "  [Truck::MoveCtor] Mutat: " << getBrand() << "\n";
}

// [CERINTA 1 - Copy Assignment in Truck]:
// Aloca copia tabloului inainte de delete[], copiaza baza (Item 12), returneaza *this (Item 10).
Truck& Truck::operator=(const Truck& rhs) {
    std::cout << "  [Truck::CopyAssign] Apelat\n";
    if (this == &rhs) {
        return *this;
    }

    double* newLoads = copyAxles(rhs.axleLoads_, rhs.axles_);
    try {
        Vehicle::operator=(rhs);
    } catch (...) {
        delete[] newLoads;
        throw;
    }

    delete[] axleLoads_;
    axleLoads_ = newLoads;
    axles_ = rhs.axles_;
    maxPayloadTons_ = rhs.maxPayloadTons_;
    return *this;
}

// [CERINTA 1 - Move Assignment in Truck]
Truck& Truck::operator=(Truck&& rhs) noexcept {
    std::cout << "  [Truck::MoveAssign] Apelat\n";
    if (this != &rhs) {
        Vehicle::operator=(std::move(rhs));
        delete[] axleLoads_;
        axleLoads_ = rhs.axleLoads_;
        axles_ = rhs.axles_;
        maxPayloadTons_ = rhs.maxPayloadTons_;
        rhs.axleLoads_ = nullptr;
        rhs.axles_ = 0;
        rhs.maxPayloadTons_ = 0.0;
    }
    return *this;
}

std::string Truck::getType() const {
    return "Truck";
}

double Truck::computeTax() const {
    return 400.0 + maxPayloadTons_ * 35.0;
}

double Truck::fuelEfficiency() const {
    return 24.5 + maxPayloadTons_ * 0.4;
}

void Truck::describe(std::ostream& os) const {
    Vehicle::describe(os);
    os << ", Axe: " << axles_
       << ", Sarcina max: " << maxPayloadTons_ << "t"
       << ", Consum: " << fuelEfficiency() << " L/100km";
}

// [CERINTA 1 - Operator compus +=]: returneaza referinta la *this (Item 10)
Truck& Truck::operator+=(double extraTons) {
    maxPayloadTons_ += extraTons;
    return *this;
}

// [CERINTA 1 - Operator de indexare [] (non-const & const)]
double& Truck::operator[](int index) {
    if (index < 0 || index >= axles_) {
        throw std::out_of_range("Index axa invalid in Truck::operator[]");
    }
    return axleLoads_[index];
}

const double& Truck::operator[](int index) const {
    if (index < 0 || index >= axles_) {
        throw std::out_of_range("Index axa invalid in Truck::operator[] const");
    }
    return axleLoads_[index];
}

} // namespace fleet