// liang_barsky_multi.cpp
// Compile (Linux / MinGW):
// g++ liang_barsky_multi.cpp -o liang -lGL -lGLU -lglut
// macOS (example):
// g++ liang_barsky_multi.cpp -o liang -framework OpenGL -framework GLUT

#include <GL/glut.h>
#include <vector>
#include <cstdio>
#include <cmath>
#include <iostream>

struct Line {
    float x1, y1, x2, y2;
    // clipped coordinates (valid if clipped == true)
    float cx1, cy1, cx2, cy2;
    bool clipped; // true if there exists a clipped segment (including fully inside)
};

float xmin = 100.0f, ymin = 100.0f, xmax = 400.0f, ymax = 300.0f;
std::vector<Line> lines;

// Liang-Barsky implementation
// Returns true if line (x0,y0)-(x1,y1) is (partially or fully) inside the clip rectangle;
// clipped segment is returned in cx0,cy0,cx1,cy1.
bool liangBarsky(float x0, float y0, float x1, float y1,
                  float xmin, float ymin, float xmax, float ymax,
                  float &cx0, float &cy0, float &cx1, float &cy1)
{
    const float EPS = 1e-6f;
    float dx = x1 - x0;
    float dy = y1 - y0;

    float p[4] = { -dx, dx, -dy, dy };
    float q[4] = { x0 - xmin, xmax - x0, y0 - ymin, ymax - y0 };

    float tE = 0.0f; // maximum entering segment parameter
    float tL = 1.0f; // minimum leaving segment parameter

    for (int i = 0; i < 4; ++i) {
        if (fabs(p[i]) < EPS) {
            // Line is parallel to this clipping edge
            if (q[i] < 0.0f) {
                // Parallel and outside — reject
                return false;
            } else {
                // Parallel and inside (or touching) — no effect
                continue;
            }
        }
        float t = q[i] / p[i];
        if (p[i] < 0.0f) {
            // potential entering
            if (t > tE) tE = t;
        } else { // p[i] > 0
            // potential leaving
            if (t < tL) tL = t;
        }
        if (tE > tL) return false; // trivially outside
    }

    // Compute clipped coords
    cx0 = x0 + tE * dx;
    cy0 = y0 + tE * dy;
    cx1 = x0 + tL * dx;
    cy1 = y0 + tL * dy;
    return true;
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    // Draw clipping rectangle (blue)
    glColor3f(0.0f, 0.4f, 1.0f);
    glLineWidth(2.0f);
    glBegin(GL_LINE_LOOP);
        glVertex2f(xmin, ymin);
        glVertex2f(xmax, ymin);
        glVertex2f(xmax, ymax);
        glVertex2f(xmin, ymax);
    glEnd();

    // Draw original lines in red
    glColor3f(1.0f, 0.0f, 0.0f);
    glLineWidth(1.0f);
    for (const auto &L : lines) {
        glBegin(GL_LINES);
            glVertex2f(L.x1, L.y1);
            glVertex2f(L.x2, L.y2);
        glEnd();
    }

    // Draw clipped portions in green (if any)
    glColor3f(0.0f, 0.7f, 0.2f);
    glLineWidth(3.0f);
    for (const auto &L : lines) {
        if (L.clipped) {
            glBegin(GL_LINES);
                glVertex2f(L.cx1, L.cy1);
                glVertex2f(L.cx2, L.cy2);
            glEnd();
        }
    }

    glFlush();
    glutSwapBuffers();
}

void reshape(int w, int h) {
    glViewport(0,0,w,h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    // Keep 0..width, 0..height coordinate system like input space
    gluOrtho2D(0.0, (double)w, 0.0, (double)h);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

int main(int argc, char** argv) {
    std::cout << "Liang-Barsky Line Clipping \n\n";
    std::cout << "Default clipping rectangle: xmin=" << xmin
              << " ymin=" << ymin << " xmax=" << xmax << " ymax=" << ymax << "\n\n";

    int n;
    std::cout << "Enter number of line segments: ";
    if (!(std::cin >> n) || n <= 0) {
        std::cerr << "Invalid number, exiting.\n";
        return 1;
    }

    lines.resize(n);
    std::cout << "Enter each line as: x1 y1 x2 y2 (space separated). Coordinates in window space.\n";
    for (int i = 0; i < n; ++i) {
        std::cout << "Line " << i+1 << ": ";
        std::cin >> lines[i].x1 >> lines[i].y1 >> lines[i].x2 >> lines[i].y2;
    }

    // Optionally allow user to set clipping rectangle bounds
    char changeRect = 'n';
    std::cout << "Use default clipping rectangle? (y/n): ";
    std::cin >> changeRect;
    if (changeRect == 'n' || changeRect == 'N') {
        std::cout << "Enter xmin ymin xmax ymax: ";
        std::cin >> xmin >> ymin >> xmax >> ymax;
        if (xmin > xmax) std::swap(xmin, xmax);
        if (ymin > ymax) std::swap(ymin, ymax);
    }

    // Compute clipping for each line
    for (auto &L : lines) {
        float cx0, cy0, cx1, cy1;
        bool ok = liangBarsky(L.x1, L.y1, L.x2, L.y2, xmin, ymin, xmax, ymax, cx0, cy0, cx1, cy1);
        if (ok) {
            L.clipped = true;
            L.cx1 = cx0; L.cy1 = cy0; L.cx2 = cx1; L.cy2 = cy1;
        } else {
            L.clipped = false;
        }
    }

    // Initialize GLUT and show result
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    int winW = 600, winH = 450;
    glutInitWindowSize(winW, winH);
    glutCreateWindow("Task 03: Liang-Barsky Line Clipping");
    glClearColor(1.0f,1.0f,1.0f,1.0f);
    reshape(winW, winH);
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutMainLoop();
    return 0;
}
