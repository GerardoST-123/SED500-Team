//AnalogCircuitMain.cpp - main function for the analog circuit simulation
//                        Generate graphs with the OpenGL graphics library
// 
// https://content.byui.edu/file/2315e65e-a34a-48d3-814d-4175a2b74ed5/1/intro/165-opengl-visualStudio2017.html
// Create a project
// Right-click on "References", then click on Manage Nuget Packages
// Select Package Manager Console
// Click on the prompt (where it says PM>), and type: Install-Package nupengl.core Then press enter.
//
// The manual pages for OpenGL can be found at:
// https://www.opengl.org/Documentation/Specs.html
// https://www.opengl.org/resources/libraries/glut/spec3/spec3.html
// https://learn.microsoft.com/en-us/windows/win32/opengl/opengl-reference
// 
// 23-May-22  M. Watler         Created.
// 27-May-22  M. Watler         Added graphical display.

#include <iostream>
#include "AnalogCircuit.h"

using namespace std;

int main(int argc, char** argv) {
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE);
	if (argc >= 4) {
		windowWidth = atoi(argv[1]);
		windowHeight = atoi(argv[2]);
		scalingFactor = atof(argv[3]);
		cout << "Using args -> width=" << windowWidth << ", height=" << windowHeight << ", scale=" << scalingFactor << endl;
	}
	else {
		cout << "Enter the width of the window: ";
		if (!(cin >> windowWidth)) windowWidth = 1000;
		cout << "Enter the height of the window: ";
		if (!(cin >> windowHeight)) windowHeight = 500;
		cout << "Enter the height scaling factor: ";
		if (!(cin >> scalingFactor)) scalingFactor = 1.2;
		cout << "Using -> width=" << windowWidth << ", height=" << windowHeight << ", scale=" << scalingFactor << endl;
	}
	glutInitWindowSize(windowWidth, scalingFactor * windowHeight);
	glutInitWindowPosition(0, 0);
	glutCreateWindow("ANASIM");
	
	// macOS-specific OpenGL setup
	glClearColor(1.0, 1.0, 1.0, 1.0);
	glClear(GL_COLOR_BUFFER_BIT);
	glColor3f(0.0, 0.0, 0.0);
	glPointSize(2.0);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluOrtho2D(0.0, windowWidth, 0.0, scalingFactor * windowHeight);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	
	glutDisplayFunc(start);
	glutMainLoop();

	return 0;
}