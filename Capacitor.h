//Capacitor.h - concrete component for a capacitor

#ifndef _CAPACITOR_H_
#define _CAPACITOR_H_

#include "Component.h"
#include "AnalogCircuit.h"

class Capacitor : public Component {
    double capacitanceFarads;
    double voltagePrev; // stored capacitor voltage from previous step
    double voltageCurr; // new capacitor voltage after applying current
public:
    Capacitor(double capacitance, float r, float g, float b, const std::string &_name)
        : capacitanceFarads(capacitance), voltagePrev(0.0), voltageCurr(0.0) {
        Red = r; Green = g; Blue = b; name = _name;
    }

    std::string GetName() const override { return name; }

    void Update() override {
        // After convergence, commit the new voltage for the next step
        voltagePrev = voltageCurr;
    }

    double GetVoltage(double _current, double timestep) override {
        // v1 = v0 + i * dt / C
        voltageCurr = voltagePrev + _current * timestep / capacitanceFarads;
        return voltageCurr;
    }

    void Display() override {
        AnalogCircuit::display(Red, Green, Blue);
    }
};

#endif// _CAPACITOR_H_


