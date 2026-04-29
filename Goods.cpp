#include "Goods.h"

void Goods::validateName(const std::string& n) const {
    if (n.empty() || n.size() > 100)
        throw std::invalid_argument("Invalid name.");
}

void Goods::validateWeight(float w) const {
    if (w <= 0.0f || w > 1000.0f)
        throw std::out_of_range("Weight must be between 0 and 1000 kg.");
}

Goods::Goods(const std::string& n, CargoType t, float w) {
    validateName(n);
    validateWeight(w);
    name = n; type = t; weight = w;
}

std::string Goods::getName()   const { return name; }
CargoType   Goods::getType()   const { return type; }
float       Goods::getWeight() const { return weight; }

void Goods::updateWeight(float w) {
    validateWeight(w);
    weight = w;
}

std::string Goods::toString() const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(1);
    oss << "[" << name << " | " << cargoTypeToString(type) << " | " << weight << " kg]";
    return oss.str();
}