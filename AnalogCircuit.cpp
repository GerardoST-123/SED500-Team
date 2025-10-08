//AnalogCircuit.cpp - function definitions for the analog circuit
//
// 20-May-22  M. Watler         Created.
// 27-May-22  M. Watler         Added graphical display.

#include <iomanip>//setw
#include <iostream>
#define _USE_MATH_DEFINES
#include <math.h>//M_PI
#include <stdlib.h>//abs
#include <unistd.h>//usleep

#include "AnalogCircuit.h"
#include "Capacitor.h"
#include "Inductor.h"
#include "Resistor.h"

using namespace std;

int xpos, ypos;
int windowWidth, windowHeight;
double scalingFactor;

void start() {
	glClear(GL_COLOR_BUFFER_BIT);
	cout << "BEGIN" << endl;
	
	// Draw axes first to ensure something is visible
	glColor3f(0.0, 0.0, 0.0); // Black
	glBegin(GL_LINES);
	// Horizontal axis
	glVertex2f(50, scalingFactor * windowHeight / 2.0);
	glVertex2f(windowWidth - 50, scalingFactor * windowHeight / 2.0);
	// Vertical axis  
	glVertex2f(50, 0);
	glVertex2f(50, scalingFactor * windowHeight);
	glEnd();
	glFlush();
	
	AnalogCircuit circuit("RLC.dat");
	circuit.run();
	cout << "Press any key + ENTER to end..." << endl;
	char key;
	cin >> key;
#if defined(FREEGLUT)
	glutLeaveMainLoop();
#endif
	cout << "DONE!" << endl;
}

void AnalogCircuit::display(float R, float G, float B) {//draw a point on the screen
	glColor3f(R, G, B);//RGB
	glBegin(GL_POINTS);
	glVertex2f(xpos, ypos);
	glEnd();
	glFlush();
	glutSwapBuffers();
}

AnalogCircuit::AnalogCircuit(string filename) {//dump data to filename, initialize variables
	I = 0.0;
	xpos = 0;
	ypos = 0;
	fout.open(filename.c_str());
	if (!fout.is_open()) {
		cerr << "Failed to open output file: " << filename << endl;
	}
}

void AnalogCircuit::run() {
	component.push_back(new Capacitor(0.000100, 0.0, 1.0, 0.0, "C1"));//100uF, Green
	component.push_back(new Inductor(0.020, 0.0, 0.0, 1.0, "L1"));//20mH, Blue
	component.push_back(new Resistor(10, 1.0, 0.0, 0.0, "R1"));//10ohm, Red

	//Horizontal line
	for (int x = xoffset; x < windowWidth - xoffset; ++x) {
		xpos = x;
		ypos = (int)(scalingFactor * windowHeight / 2.0);
		AnalogCircuit::display(0.0f, 0.0f, 0.0f);
	}
	//Vertical line
	for (int y = 0; y < (int)(scalingFactor * windowHeight); ++y) {
		xpos = xoffset;
		ypos = y;
		AnalogCircuit::display(0.0f, 0.0f, 0.0f);
	}
	//Horizontal line markers
	for (int y = 0; y < (int)(scalingFactor * windowHeight); y += 50) {
		for (int dx = -3; dx <= 3; ++dx) {
			xpos = xoffset + dx;
			ypos = y;
			AnalogCircuit::display(0.6f, 0.6f, 0.6f);
		}
	}
	//Vertical line markers
	for (int x = xoffset; x < windowWidth - xoffset; x += 50) {
		for (int dy = -3; dy <= 3; ++dy) {
			xpos = x;
			ypos = (int)(scalingFactor * windowHeight / 2.0) + dy;
			AnalogCircuit::display(0.6f, 0.6f, 0.6f);
		}
	}
    //Display each component's name and colour
    cout << "Components:" << endl;
    for (std::list<Component*>::iterator it = component.begin(); it != component.end(); ++it) {
        cout << "  " << (*it)->GetName() << endl;
    }

    // Write header for output file
    if (fout.is_open()) {
        fout << setw(12) << "I";
        for (std::list<Component*>::iterator it = component.begin(); it != component.end(); ++it) {
            fout << setw(12) << (*it)->GetName();
        }
        fout << endl;
    }
    //Run the simulation for the first 0.06 seconds (timeMax is 0.1 sec)
	//Dump data to a file as well as display on the screen
	for (double time = 0.0; time < 0.6*timeMax; time += T) {
		double V = Vpeak * sin(2.0 * M_PI * freq * time);

        // Plot source voltage in black
        xpos = xoffset + (int)(((windowWidth - 2 * xoffset) * (time / timeMax)));
        ypos = (int)((windowHeight * V / Vpeak) / 2.0 + scalingFactor * windowHeight / 2.0);
        AnalogCircuit::display(0.0f, 0.0f, 0.0f);

		CostFunctionV(I, V);
	}

	//Run the simulation to the end (timeMax is 0.1 sec)
	//Dump data to a file as well as display on the screen
	for (double time = 0.6*timeMax; time < timeMax; time += T) {
		double V = 0.0;

        // Plot source voltage in black (zero)
        xpos = xoffset + (int)(((windowWidth - 2 * xoffset) * (time / timeMax)));
        ypos = (int)((windowHeight * V / Vpeak) / 2.0 + scalingFactor * windowHeight / 2.0);
        AnalogCircuit::display(0.0f, 0.0f, 0.0f);

		CostFunctionV(I, V);
	}
}

void AnalogCircuit::CostFunctionV(double &current, double voltage) {
	double I1 = current;
    double J1 = 0.0;
	double J0 = 0.0;
	double alpha = 1.0;

	do {
		double sumVoltage = 0.0;
		list<Component*>::iterator it;
		for (it = component.begin(); it != component.end(); ++it) {
			double Vcomponent = (*it)->GetVoltage(I1, T);
			sumVoltage += Vcomponent;
		}
		J1 = sumVoltage - voltage;
        //Reduce alpha if J1 and J0 are of opposite signs or are equal to each other
		if ((abs(J0 - J1) != (J0 - J1)) || J0 == J1)alpha /= 2.0;

		if (abs(J1) > tolerance) {
			if (J1 < 0) {//increase the current
				I1 += alpha;
			}
			else {
				I1 -= alpha;
			}
			J0 = J1;
		}
		if(alpha<tolerance/1000000.0) {//reset alpha
			alpha = ((double)rand() / (RAND_MAX)) + 0.5;//between 0.5 and 1.5
		}
	} while (abs(J1) > tolerance);

	fout << setw(12) << I1;
	list<Component*>::iterator it;
	for (it = component.begin(); it != component.end(); ++it) {
		fout << setw(12) << (*it)->GetVoltage(I1, T);
		ypos = (windowHeight * (*it)->GetVoltage(I1, T) / Vpeak) / 2.0 + scalingFactor * windowHeight / 2.0;
		(*it)->Display();
		(*it)->Update();
	}
	fout << endl;

	current = I1;
}

AnalogCircuit::~AnalogCircuit() {//perform cleanup
	for (std::list<Component*>::iterator it = component.begin(); it != component.end(); ++it) {
		delete *it;
	}
	component.clear();
	if (fout.is_open()) {
		fout.close();
	}
}