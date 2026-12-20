#include <stdio.h>
#include <GL/glut.h>

double xmin = 100, ymin = 200, xmax = 400, ymax = 300;
float x0, y0, x1, y1;

const int LEFT = 1, RIGHT = 2, BOTTOM = 4, TOP = 8;

int computeCode(double x, double y) {
    int code = 0;
    if (x < xmin) code |= LEFT;
    if (x > xmax) code |= RIGHT;
    if (y < ymin) code |= BOTTOM;
    if (y > ymax) code |= TOP;
    return code;
}

void clipAndDraw(double x0, double y0, double x1, double y1) {
    int c0 = computeCode(x0, y0), c1 = computeCode(x1, y1);
    int accept = 0, done = 0;
    while (!done) {
        if (!(c0 | c1)) { accept = 1; done = 1; }      // inside
        else if (c0 & c1) { done = 1; }                // outside
        else {
            double x, y, m = (y1 - y0) / (x1 - x0);
            int cOut = c0 ? c0 : c1;
            if (cOut & LEFT)        { x = xmin; y = y0 + (xmin - x0) * m; }
            else if (cOut & RIGHT)  { x = xmax; y = y0 + (xmax - x0) * m; }
            else if (cOut & BOTTOM) { y = ymin; x = x0 + (ymin - y0) / m; }
            else                    { y = ymax; x = x0 + (ymax - y0) / m; }
            if (cOut == c0) { x0 = x; y0 = y; c0 = computeCode(x0, y0); }
            else            { x1 = x; y1 = y; c1 = computeCode(x1, y1); }
        }
    }
    if (accept) {
        glColor3f(1, 0, 0);
        glLineWidth(4.0);
        glBegin(GL_LINES);
        glVertex2d(x0, y0); glVertex2d(x1, y1);
        glEnd();
    }
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(0.5, 0.5, 0.5); glLineWidth(1.0);        // original line
    glBegin(GL_LINES); glVertex2d(x0, y0); glVertex2d(x1, y1); glEnd();
    glColor3f(0, 0, 1);                                // blue clipping window
    glBegin(GL_LINE_LOOP);
    glVertex2d(xmin, ymin); glVertex2d(xmax, ymin);
    glVertex2d(xmax, ymax); glVertex2d(xmin, ymax);
    glEnd();
    clipAndDraw(x0, y0, x1, y1);
    glFlush();
}

void init() {
    glClearColor(1, 1, 1, 1);
    glMatrixMode(GL_PROJECTION);
    gluOrtho2D(0, 500, 0, 500);
}

int main(int argc, char **argv) {
    printf("Enter (x0 y0 x1 y1): ");
    scanf("%f %f %f %f", &x0, &y0, &x1, &y1);
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutCreateWindow("Cohen-Sutherland Line Clipping");
    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
