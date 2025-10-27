// bresenham_thick.cpp
// Compile: g++ bresenham_thick.cpp -o bresenham -lGL -lGLU -lglut

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

#include <cmath>
#include <iostream>
using namespace std;

int x1_in, y1_in, x2_in, y2_in, thickness;
int mode = 1; // 1 = Standard, 2 = Thick

void putPixel(int x, int y) {
    glVertex2i(x, y);
}

// Standard Bresenham
void bresenhamLine(int x0, int y0, int x1, int y1) {
    bool steep = abs(y1 - y0) > abs(x1 - x0);
    if (steep) swap(x0, y0), swap(x1, y1);
    if (x0 > x1) swap(x0, x1), swap(y0, y1);

    int dx = x1 - x0;
    int dy = abs(y1 - y0);
    int err = dx / 2;
    int ystep = (y0 < y1) ? 1 : -1;
    int y = y0;

    for (int x = x0; x <= x1; ++x) {
        if (steep) putPixel(y, x);
        else putPixel(x, y);
        err -= dy;
        if (err < 0) { y += ystep; err += dx; }
    }
}

// Bresenham for Thick Line
void bresenhamThickLine(int x0, int y0, int x1, int y1, int thickness) {
    bool steep = abs(y1 - y0) > abs(x1 - x0);
    if (steep) swap(x0, y0), swap(x1, y1);
    if (x0 > x1) swap(x0, x1), swap(y0, y1);

    int dx = x1 - x0;
    int dy = abs(y1 - y0);
    int err = dx / 2;
    int ystep = (y0 < y1) ? 1 : -1;
    int y = y0;

    // For each line pixel, draw parallel pixels to make it thick
    for (int x = x0; x <= x1; ++x) {
        for (int t = -thickness / 2; t <= thickness / 2; ++t) {
            if (steep)
                putPixel(y + t, x);
            else
                putPixel(x, y + t);
        }

        err -= dy;
        if (err < 0) { y += ystep; err += dx; }
    }
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glBegin(GL_POINTS);
    glColor3f(0, 0, 0);

    if (mode == 1)
        bresenhamLine(x1_in, y1_in, x2_in, y2_in);
    else
        bresenhamThickLine(x1_in, y1_in, x2_in, y2_in, thickness);

    glEnd();
    glFlush();
}

void myInit() {
    glClearColor(1, 1, 1, 1);
    glColor3f(0, 0, 0);
    glPointSize(1.0);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-400, 400, -300, 300);
}

int main(int argc, char** argv) {
    cout << "Enter x1 y1 x2 y2: ";
    cin >> x1_in >> y1_in >> x2_in >> y2_in;
    cout << "Enter mode (1 = Standard, 2 = Thick): ";
    cin >> mode;
    if (mode == 2) {
        cout << "Enter thickness: ";
        cin >> thickness;
    }

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Bresenham Line Drawing - Standard & Thick");
    myInit();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
