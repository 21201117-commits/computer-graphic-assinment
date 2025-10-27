// concentric_circles_gradient.cpp
#ifdef __APPLE__
  #include <GLUT/glut.h>
#else
  #include <GL/glut.h>
#endif

#include <cmath>

// -----------------------------------------------------
// Plot 8-way symmetric points
void plot8(int xc, int yc, int x, int y) {
    glVertex2i(xc + x, yc + y);
    glVertex2i(xc - x, yc + y);
    glVertex2i(xc + x, yc - y);
    glVertex2i(xc - x, yc - y);
    glVertex2i(xc + y, yc + x);
    glVertex2i(xc - y, yc + x);
    glVertex2i(xc + y, yc - x);
    glVertex2i(xc - y, yc - x);
}

// -----------------------------------------------------
// Midpoint circle algorithm with thickness
void drawThickCircle(int xc, int yc, int r, int thickness) {
    int inner = r - thickness / 2;
    int outer = r + thickness / 2;

    for (int radius = inner; radius <= outer; ++radius) {
        int x = 0;
        int y = radius;
        int d = 1 - radius;
        while (x <= y) {
            plot8(xc, yc, x, y);
            if (d < 0)
                d += 2 * x + 3;
            else {
                d += 2 * (x - y) + 5;
                y--;
            }
            x++;
        }
    }
}

// -----------------------------------------------------
// Function to interpolate color between two colors
void setGradientColor(float t) {
    // Start color: Red (1, 0, 0)
    // End color: Blue (0, 0, 1)
    float r = (1 - t);
    float g = 0.2f * t; // slight green tint mid-way
    float b = t;
    glColor3f(r, g, b);
}

// -----------------------------------------------------
void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glBegin(GL_POINTS);

    int xc = 0, yc = 0;       // Center
    int numCircles = 10;      // Total circles
    int startR = 30;          // Starting radius
    int gap = 15;             // Gap between circles
    int thickness = 5;        // Circle thickness

    for (int i = 0; i < numCircles; ++i) {
        float t = (float)i / (numCircles - 1); // gradient fraction
        setGradientColor(t);
        drawThickCircle(xc, yc, startR + i * gap, thickness);
    }

    glEnd();
    glutSwapBuffers();
}

// -----------------------------------------------------
void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-w/2, w/2, -h/2, h/2, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

// -----------------------------------------------------
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Task 2: Concentric Circles with Gradient");
    glClearColor(1, 1, 1, 1); // white background
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutMainLoop();
    return 0;
}
