//Inductor.h - concrete component for an inductor

#ifndef _INDUCTOR_H_
#define _INDUCTOR_H_

#include "Component.h"
#include "AnalogCircuit.h"

class Inductor : public Component {
    double inductanceHenries;
    double currentPrev; // previous current for Euler di/dt
    double pendingCurrent; // current to commit after convergence
public:
    Inductor(double inductance, float r, float g, float b, const std::string &_name)
        : inductanceHenries(inductance), currentPrev(0.0), pendingCurrent(0.0) {
        Red = r; Green = g; Blue = b; name = _name;
    }

    std::string GetName() const override { return name; }

    void Update() override { currentPrev = pendingCurrent; }

    double GetVoltage(double _current, double timestep) override {
        // V = L * (i1 - i0) / dt using previous committed current
        double v = inductanceHenries * (_current - currentPrev) / timestep;
        // Stash current to be committed after convergence in Update()
        pendingCurrent = _current;
        return v;
    }

    void Display() override {
        AnalogCircuit::display(Red, Green, Blue);
    }
};

#endif// _INDUCTOR_H_


