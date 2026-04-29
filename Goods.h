#ifndef GOODS_H
#define GOODS_H

#include <string>
#include <stdexcept>
#include <sstream>
#include <iomanip>

enum class CargoType { STANDARD, FRAGILE, PERISHABLE, HAZARDOUS };

inline std::string cargoTypeToString(CargoType t) {
    switch (t) {
        case CargoType::STANDARD:   return "STANDARD";
        case CargoType::FRAGILE:    return "FRAGILE";
        case CargoType::PERISHABLE: return "PERISHABLE";
        case CargoType::HAZARDOUS:  return "HAZARDOUS";
        default:                    return "UNKNOWN";
    }
}

class Goods {
private:
    std::string name;
    CargoType   type;
    float       weight;

    void validateName(const std::string& n) const;
    void validateWeight(float w) const;

public:
    Goods(const std::string& n, CargoType t, float w);

    std::string getName()   const;
    CargoType   getType()   const;
    float       getWeight() const;
    void        updateWeight(float w);
    std::string toString()  const;
};

#endif