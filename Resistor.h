//Resistor.h - concrete component for a resistor

#ifndef _RESISTOR_H_
#define _RESISTOR_H_

#include "Component.h"
#include "AnalogCircuit.h"

class Resistor : public Component {
    double resistanceOhms;
public:
    Resistor(double resistance, float r, float g, float b, const std::string &_name)
        : resistanceOhms(resistance) {
        Red = r; Green = g; Blue = b; name = _name;
    }

    std::string GetName() const override { return name; }

    void Update() override { /* no internal state to update */ }

    double GetVoltage(double _current, double /*timestep*/) override {
        return _current * resistanceOhms;
    }

    void Display() override {
        AnalogCircuit::display(Red, Green, Blue);
    }
};

#endif// _RESISTOR_H_


